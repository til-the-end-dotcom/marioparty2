/*
 * The credits: the names move up while the figures cross the screen. START leaves them at the end, or at any time once
 * they have been seen.
 * Mario Party 3 has the same screen (overlay staff).
 */
#include "common.h"
#include "rom.h"
#include "types.h"
#include "game/board.h"
#include "game/gamemes.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"

#define MODEL(id) HmfModelData[id]

typedef struct CreditActor {
    /* 0x00 */ s32 model;
    /* 0x04 */ s32 motion;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s16 unk0C;
    /* 0x10 */ f32 startX;
    /* 0x14 */ f32 endX;
    /* 0x18 */ Vec rot;
    /* 0x24 */ f32 scale;
    /* 0x28 */ s16 frame;
} CreditActor;

typedef struct CreditActorWork {
    /* 0x00 */ u16 model;
    /* 0x02 */ u16 motionId;
    /* 0x04 */ u16 motion;
    /* 0x06 */ u16 motion2;
    /* 0x08 */ char pad[0x3C];
} CreditActorWork;

typedef struct CreditModel {
    /* 0x00 */ s16 used;
    /* 0x04 */ s32 file;
    /* 0x08 */ u16 model;
} CreditModel;

typedef struct CreditTextWork {
    /* 0x00 */ u16 len;
    /* 0x02 */ s16 group;
    /* 0x04 */ f32 y;
    /* 0x08 */ s16 next;
    /* 0x0A */ s16 gone;
    /* 0x0C */ s16 last;
} CreditTextWork;

typedef struct CreditSection {
    /* 0x00 */ s16 title;
    /* 0x04 */ s16 *names;
} CreditSection;

typedef struct CreditPart {
    /* 0x00 */ s16 title;
    /* 0x04 */ CreditSection *sections;
} CreditPart;

extern s32 staff_ActorNo; // the figure that is on the screen
extern s32 staff_ActorF; // a figure is on the screen
extern s32 staff_EndF; // all is over, start goes back to the title
extern s32 staff_ExitF; // the screen ends
extern s32 staff_PartEndF; // all parts were shown
extern s32 staff_SectionInF; // the names are on the screen
extern s32 staff_SectionOutF; // the names shall leave
extern s32 staff_SectionDoneF; // the names have left
extern s32 staff_ModelFile[]; // models of the figures, up to -1
extern s32 staff_StrNo; // text that is used next
extern CreditActor staff_ActorTbl[]; // figures in the order they appear
extern CreditPart staff_PartTbl[]; // parts of the credits
extern s32 staff_StarModelA; // the stars
extern s32 staff_StarModelB; // the stars
extern s32 staff_StarModelC; // the stars
extern CreditActorWork staff_ActorWork[]; // work area of the figures
extern s32 staff_LetterAnim; // picture of the letters
extern s32 staff_LineAnim; // picture of the lines
extern CreditModel staff_ModelList[]; // models that are loaded
extern CreditTextWork staff_TextWork[]; // lines of the names
extern CreditTextWork staff_TitleWork; // line of the title
extern GAMEMES staff_StrMes[]; // texts as sprites

void staff_TextSprKill(s16 group);
void staff_StarProc(void);
void staff_ActorProc(void);
void staff_PartProc(void);
void staff_NameProc(void);
void staff_SectionProc(void);
void staff_SectionMain(void);
void staff_Main(void);
s32 staff_StrLenGet(char *str);
s16 staff_TextSprCreate(u8 *str, s16 title, s16 x, s16 y);
s16 staff_LogoSprCreate(s16 x, s16 y);
void staff_ExitProc(void);
void staff_ModelInit(void);

// Entry of the credits.
void staff_OvlEntry(void) {
    omInitObjMan(30, 20);
    HuWinInit();
    MBBackDataInit(hvq_data_ROM_START);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 16, 16, 16);
    HmfLightDirSet(1, 0.0f, -100.0f, 65.0f);
    staff_ModelInit();
    omAddPrcObj(staff_Main, 0x1001, 0x800, 0);
    omAddPrcObj(staff_ExitProc, 0x1001, 0x800, 0);
    InitFadeIn(0, 90);
}

// START or the end leaves the credits.
void staff_ExitProc(void) {
    s32 i;

    while (TRUE) {
        if (_CheckFlag(FLAG_CREDITS_SEEN)) {
            for (i = 0; i < 4; i++) {
                if (HuPadBtnDown[i] & START_BUTTON) {
                    staff_ExitF = 1;
                }
            }
        }
        if (staff_EndF != 0) {
            for (i = 0; i < 4; i++) {
                if (HuPadBtnDown[i] & START_BUTTON) {
                    staff_ExitF = 1;
                }
            }
        }
        if (staff_ExitF != 0) {
            while (WipeStatGet()) {
                HuPrcVSleep();
            }
            WipeColorSet(0, 0, 0);
            InitFadeOut(0, 30);
            HuAudSeqFadeOut(60);
            while (WipeStatGet()) {
                HuPrcVSleep();
            }
            if (!_CheckFlag(FLAG_CREDITS_SEEN)) {
                _SetFlag(FLAG_CREDITS_SEEN);
                SLSaveCommonAll();
            }
            Hu3DBGColorSet(0, 0, 0);
            MBBackKill();
            MBBackClose();
            SprAnimKill(staff_LetterAnim);
            SprAnimKill(staff_LineAnim);
            GMesClose();
            HuWinAllKill();
            omOvlKill();
            if (_CheckFlag(FLAG_ENDING_REPLAY)) {
                omOvlReturnEx(1);
            } else {
                omovlhisidx = -1;
                omOvlCallEx(OVL_BOOT_LOGOS, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_FRAMEBUF_3);
            }
            while (TRUE) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
}

// Loads the pictures and models.
void staff_ModelInit(void) {
    CreditModel *entry;
    void *data;
    s32 count;
    s32 i;

    MBBackLoad(0x41);
    MBCameraNearFarSet(10.0f, 5000.0f);
    data = DataRead(0xB00E3);
    staff_LetterAnim = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0xB00E4);
    staff_LineAnim = SprAnimRead(data);
    DataClose(data);
    staff_StarModelA = ModelRead(0xA0227, 0xA9D);
    Hu3DMotionTimeSet(staff_StarModelA, Hu3DModelMotionMaxTimeGet(staff_StarModelA));
    staff_StarModelB = ModelRead(0xA0228, 0xA9D);
    Hu3DMotionTimeSet(staff_StarModelB, Hu3DModelMotionMaxTimeGet(staff_StarModelB));
    staff_StarModelC = ModelRead(0xA0229, 0xA9D);
    Hu3DMotionTimeSet(staff_StarModelC, Hu3DModelMotionMaxTimeGet(staff_StarModelC));
    i = 0;
    count = 0;
    while (staff_ModelFile[i] != -1) {
        entry = &staff_ModelList[count];
        count++;
        if (count >= 20) {
            break;
        }
        entry->used = 1;
        entry->file = staff_ModelFile[i];
        entry->model = ModelRead(entry->file, 0x16B9);
        Hu3DModelAttrChange(entry->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        i++;
    }
    GMesPreload((const s16 *)"\x82\x60", 0);
}

// Gives a loaded model of a file or loads it.
s32 staff_ModelGet(s32 file, s32 attr) {
    CreditModel *entry;
    s32 model;
    s32 i;

    model = -1;
    for (i = 0; i < 20; i++) {
        entry = &staff_ModelList[i];
        if (entry->file == file) {
            model = entry->model;
            Hu3DModelAttrChange(entry->model, HU3D_ATTR_DISPOFF, 0);
            break;
        }
    }
    if (i >= 20) {
        model = ModelRead(file, attr);
    }
    return model;
}

// Plays one of three models again and again at random places.
void staff_StarProc(void) {
    s32 *model = HuPrcCurrentGet()->user_data;
    f32 x;
    f32 y;
    f32 scale;

    HuPrcSleep(300);
    while (TRUE) {
        while (Hu3DMotionTimeGet(*model) < Hu3DModelMotionMaxTimeGet(*model)) {
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(*model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        HuPrcSleep((rand8() & 0xF) + 30);
        x = (rand8() % 200) * 3 + -300.0f;
        y = (rand8() & 0x7F) + 300.0f;
        Hu3DModelPosSet(*model, x, y, -1000.0f);
        scale = 9.0f - 3.0f / ((rand8() & 0xF) + 1);
        Hu3DModelScaleSet(*model, scale, scale, scale);
        Hu3DMotionTimeSet(*model, 0.0f);
        Hu3DModelAttrChange(*model, HU3D_ATTR_DISPOFF, 0);
        HuPrcVSleep();
    }
}

// The figures cross the screen, then the last one waves.
void staff_ActorProc(void) {
    CreditActor *actor;
    CreditActorWork *work;
    f32 x;
    f32 y;
    f32 z;
    f32 endX;
    f32 stepX;
    f32 stepY;
    f32 angle;
    f32 height;
    f32 rate;

    HuPrcSleep(1200);
    while (staff_PartEndF == 0) {
        HuPrcVSleep();
    }
    actor = staff_ActorTbl;
    while (actor->model != -1) {
        work = &staff_ActorWork[staff_ActorNo];
        work->model = staff_ModelGet(actor->model, 0x16B9);
        if (actor->model == 0x420015) {
            HmfModelObjAttrSet(work->model, 0x6000000, 0);
        }
        x = MBBackMdlScaleGet() * 650.0f + actor->startX;
        Hu3DModelPosSet(work->model, x, 0.0f, MBBackMdlScaleGet() * 11000.0f);
        Hu3DModelRotSet(work->model, actor->rot.x, actor->rot.y, actor->rot.z);
        actor->scale *= 1.1f;
        Hu3DModelScaleSet(work->model, MBBackMdlScaleGet() * actor->scale, MBBackMdlScaleGet() * actor->scale, MBBackMdlScaleGet() * actor->scale);
        HuPrcVSleep();
        work->motionId = MODEL(work->model).motionNo;
        if (actor->motion != -1) {
            work->motion = Hu3DMotionCreate(DataRead(actor->motion), 0x1D);
        }
        HuPrcVSleep();
        if (actor->motion != -1) {
            Hu3DMotionSet(work->model, work->motion);
        }
        switch (actor->frame) {
            case -1:
                Hu3DMotionTimeSet(work->model, 0.0f);
                break;
            case -2:
                Hu3DMotionTimeSet(work->model, Hu3DModelMotionMaxTimeGet(work->model));
                break;
            default:
                Hu3DMotionTimeSet(work->model, actor->frame);
                break;
        }
        Hu3DMotionAttrChange(work->model, 0, HU3D_MOTATTR_PAUSE);
        HuPrcVSleep();
        endX = MBBackMdlScaleGet() * -650.0f - actor->endX;
        if (endX < 0.0f) {
            stepX = (x - endX) / 270.0f;
        } else {
            stepX = (x + endX) / 270.0f;
        }
        y = MBBackMdlScaleGet() * 150.0f;
        stepY = MBBackMdlScaleGet() * 150.0f / 270.0f;
        while (TRUE) {
            x -= stepX;
            y += stepY;
            if (x <= endX) {
                break;
            }
            Hu3DModelPosSet(work->model, x, y, MBBackMdlScaleGet() * 11000.0f);
            HuPrcVSleep();
        }
        if (actor->motion != -1 && MODEL(work->model).motionNo != work->motion) {
            Hu3DMotionKill(work->motion);
        }
        Hu3DModelKill(work->model);
        actor++;
        HuPrcSleep(9);
    }
    HuPrcSleep(60);
    work = &staff_ActorWork[staff_ActorNo];
    work->model = ModelRead(0x80000, 0x16B9);
    work->motionId = MODEL(work->model).motionNo;
    work->motion = Hu3DMotionCreate(DataRead(0x80014), 0x1D);
    work->motion2 = Hu3DMotionCreate(DataRead(0x8002D), 0x1D);
    Hu3DMotionSet(work->model, work->motion);
    x = 0.0f;
    y = 0.0f;
    z = MBBackMdlScaleGet() * 11000.0f;
    Hu3DModelPosSet(work->model, x, y, z);
    Hu3DModelScaleSet(work->model, MBBackMdlScaleGet(), MBBackMdlScaleGet(), MBBackMdlScaleGet());
    Hu3DMotionAttrChange(work->model, 0, HU3D_MOTATTR_LOOP);
    angle = 90.0f;
    while (TRUE) {
        angle -= 1.0f;
        if (angle <= 0.0f) {
            break;
        }
        Hu3DModelPosSet(work->model, x, y, z - (1.0f - cosdf(angle)) * 1100.0f);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(work->model, x, y, z);
    Hu3DMotionShiftSet(work->model, work->motionId, 0, 10, 0);
    HuPrcSleep(30);
    Hu3DMotionShiftSet(work->model, work->motion2, 0, 10, 0);
    while (Hu3DMotionShiftTimeGet(work->model) != -1.0f) {
        HuPrcVSleep();
    }
    while (Hu3DMotionTimeGet(work->model) < Hu3DModelMotionMaxTimeGet(work->model)) {
        HuPrcVSleep();
    }
    work->motion = Hu3DMotionCreate(DataRead(0x80030), 0x1D);
    HuPrcSleep(30);
    Hu3DMotionShiftSet(work->model, work->motion, Hu3DMotionMaxTimeGet(work->motion), 10, 1);
    x = 0.0f;
    angle = 90.0f;
    endX = stepX = stepY = 0.0f;
    while (TRUE) {
        angle -= 0.4f;
        x -= 100.0f / 225.0f;
        if (angle <= 0.0f) {
            break;
        }
        height = cosdf(angle);
        rate = MBBackMdlScaleGet();
        Hu3DModelPosSet(work->model, x, y + height * 60.0f * 5.0f * rate, z);
        if (endX < 29.0f) {
            endX += 0.29f;
            stepX += 0.12f;
            stepY += 0.45f;
        } else {
            endX = 29.0f;
            stepX = 12.0f;
            stepY = 45.0f;
        }
        Hu3DModelRotSet(work->model, endX, stepX, stepY);
        HuPrcVSleep();
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Creates a line of text in the big font.
s32 staff_StrCreate(char *str, s32 x, s32 y, s32 color, s32 prio) {
    s16 len = staff_StrLenGet(str);
    s16 group;
    s16 i;
    f32 scale;

    staff_StrMes[staff_StrNo].step = group = GMesStrCreateFirst(&staff_StrMes[staff_StrNo], ++str, 0, color, prio);
    if (len * 15 > 270) {
        scale = 270.0f / (len * 15);
        for (i = 0; i < len; i++) {
            SprScaleSet(staff_StrMes[staff_StrNo].strGId[group], i + 1, scale, 1.0f);
        }
    }
    SprPosSet(staff_StrMes[staff_StrNo].strGId[group], 0, x, y);
    return staff_StrNo++;
}

// Removes it.
void staff_StrKill(GAMEMES *gMes) {
    GMesSprKill(gMes);
}

// Length without the first character.
s32 staff_StrLenGet(char *str) {
    s32 len = 0;

    while (*str != 0) {
        str++;
        len++;
    }
    return len - 1;
}

// Shows the title and the names of the parts.
void staff_PartProc(void) {
    s32 *done = HuPrcCurrentGet()->user_data;
    GAMEMES *gMes;
    char *str;
    s32 alpha = 0;
    s32 len;
    s32 no;
    s32 startX;
    s32 dist;
    s32 x;
    s32 y;
    s32 i;
    f32 angle;

    HuPrcSleep(30);
    str = HuStrRead(0x6EA);
    len = staff_StrLenGet(str);
    no = staff_StrCreate(str, 160, 140, -1, -1);
    HuStrFree(str);
    gMes = &staff_StrMes[no];
    SprPosSet(gMes->strGId[gMes->step], 0, 160, 140);
    for (i = 0; i < len; i++) {
        HuSprAlphaSet(gMes->strGId[gMes->step], i + 1, alpha);
    }
    for (HuPrcVSleep();; HuPrcVSleep()) {
        alpha += 8;
        if (alpha >= 255) {
            for (i = 0; i < len; i++) {
                HuSprAlphaSet(gMes->strGId[gMes->step], i + 1, 255);
            }
            break;
        }
        for (i = 0; i < len; i++) {
            HuSprAlphaSet(gMes->strGId[gMes->step], i + 1, alpha);
        }
    }
    PlayMusic(6);
    HuPrcSleep(60);
    while (TRUE) {
        alpha -= 8;
        if (alpha <= 0) {
            for (i = 0; i < len; i++) {
                HuSprAlphaSet(gMes->strGId[gMes->step], i + 1, 0);
            }
            break;
        }
        for (i = 0; i < len; i++) {
            HuSprAlphaSet(gMes->strGId[gMes->step], i + 1, alpha);
        }
        HuPrcVSleep();
    }
    staff_PartEndF = 1;
    for (i = 0; staff_PartTbl[i].title != -1; i++) {
        str = HuStrRead(staff_PartTbl[i].title);
        x = startX = -(staff_StrLenGet(str) * 15 + 8);
        y = 140;
        dist = 33 - x;
        no = staff_StrCreate(str, x, y, 0, 0);
        HuStrFree(str);
        gMes = &staff_StrMes[no];
        for (angle = 0.0f;; angle += 90.0f / 14.0f) {
            if (angle >= 90.0f) {
                angle = 90.0f;
            }
            x = startX + sindf(angle) * dist;
            SprPosSet(gMes->strGId[gMes->step], 0, x, y);
            if (angle >= 90.0f) {
                break;
            }
            HuPrcVSleep();
        }
        staff_ActorF = 1;
        do {
            HuPrcVSleep();
        } while (staff_ActorF != 0);
        HuPrcVSleep();
        startX = x;
        dist = 328 - x;
        for (angle = 0.0f;; angle += 90.0f / 14.0f) {
            if (angle >= 90.0f) {
                angle = 90.0f;
            }
            x = startX + (1.0f - cosdf(angle)) * dist;
            SprPosSet(gMes->strGId[gMes->step], 0, x, y);
            if (angle >= 90.0f) {
                break;
            }
            HuPrcVSleep();
        }
        staff_StrKill(gMes);
        HuPrcVSleep();
    }
    HuPrcSleep(180);
    str = HuStrRead(0x6F9);
    len = staff_StrLenGet(str);
    no = staff_StrCreate(str, 160, 170, -1, -1);
    HuStrFree(str);
    gMes = &staff_StrMes[no];
    SprPosSet(gMes->strGId[gMes->step], 0, 160, 170);
    alpha = 0;
    for (i = 0; i < len; i++) {
        HuSprAlphaSet(gMes->strGId[gMes->step], i + 1, alpha);
    }
    for (HuPrcVSleep();; HuPrcVSleep()) {
        alpha += 8;
        if (alpha >= 255) {
            for (i = 0; i < len; i++) {
                HuSprAlphaSet(gMes->strGId[gMes->step], i + 1, 255);
            }
            break;
        }
        for (i = 0; i < len; i++) {
            HuSprAlphaSet(gMes->strGId[gMes->step], i + 1, alpha);
        }
    }
    *done = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// A name moves up and vanishes.
void staff_NameProc(void) {
    CreditTextWork *work = HuPrcCurrentGet()->user_data;
    s32 alpha;
    s32 i;
    f32 x;
    f32 y;

    alpha = 0;
    x = 295 - work->len * 10;
    y = work->y + 220.0f;
    SprPosSet(work->group, 0, x, y);
    for (i = 0; i < work->len * 2;) {
        i++;
        HuSprAlphaSet(work->group, i, alpha);
    }
    while (TRUE) {
        y -= 0.4f;
        if (y <= 170.0f) {
            break;
        }
        if (y > 210.0f) {
            alpha += 10.0f;
            if (alpha >= 255) {
                alpha = 255;
            }
        }
        if (y < 180.0f) {
            alpha -= 10.0f;
            if (alpha <= 0) {
                alpha = 0;
            }
        }
        if (y < 205.0f) {
            work->y = y - (s32)y;
            work->next = 1;
        }
        for (i = 0; i < work->len * 2;) {
            i++;
            HuSprAlphaSet(work->group, i, alpha);
        }
        SprPosSet(work->group, 0, x, y);
        HuPrcVSleep();
    }
    work->gone = 1;
    staff_TextSprKill(work->group);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// A heading comes in and leaves.
void staff_SectionProc(void) {
    CreditTextWork *work = HuPrcCurrentGet()->user_data;
    f32 y;
    f32 startX = -(work->len * 10 + 8);
    f32 dist = 33.0f - startX;
    f32 angle;
    f32 x;

    y = 155.0f;
    for (angle = 0.0f;; angle += 90.0f / 14.0f) {
        if (angle >= 90.0f) {
            angle = 90.0f;
        }
        x = startX + sindf(angle) * dist;
        SprPosSet(work->group, 0, x, y);
        if (angle >= 90.0f) {
            break;
        }
        HuPrcVSleep();
    }
    staff_SectionInF = 1;
    while (staff_SectionOutF == 0) {
        HuPrcVSleep();
    }
    startX = x;
    dist = 328.0f - x;
    for (angle = 0.0f;; angle += 90.0f / 14.0f) {
        if (angle >= 90.0f) {
            angle = 90.0f;
        }
        x = startX + (1.0f - cosdf(angle)) * dist;
        SprPosSet(work->group, 0, x, y);
        if (angle >= 90.0f) {
            break;
        }
        HuPrcVSleep();
    }
    staff_SectionDoneF = 1;
    staff_TextSprKill(work->group);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

/* makes a group of sprites for a text: each letter and its shadow */
s16 staff_TextSprCreate(u8 *str, s16 title, s16 x, s16 y) {
    s16 width = 10;
    s16 len;
    s16 group;
    s16 posX;
    s16 pat;
    s16 posY; // NO-EFFECT-REVIEW: set, but never read. The ROM keeps y in a register for it. Tried: 8 forms without it.
    s16 member;

    str++;
    len = HuWinStrLen(str);
    group = SprCreate(len * 2 + 1, 5);
    if (x == -1) {
        posX = -(len * width / 2) + width / 2;
    } else {
        posX = -x;
    }
    if (y == -1) {
        posY = 0;
    } else {
        posY = -y;
    }
    for (member = 1; *str != 0; member++, str++) {
        if (*str >= '0' && *str <= '9') {
            pat = *str - '0';
        } else if (*str >= 'A' && *str <= 'Z') {
            pat = *str - 'A' + 16;
        } else if (*str == 0x10 || *str == ' ') {
            pat = 47;
        } else if (*str == 0x1A) {
            pat = 47;
        } else if (*str == '=') {
            pat = 13;
        } else {
            pat = 46;
        }
        SprAnimSet(group, member, staff_LetterAnim, pat);
        SprPosSet(group, member, posX, 0);
        HuSprAlphaSet(group, member, 255);
        if (title == 1) {
            HuSprColorSet(group, member, 255, 255, 0);
        } else {
            HuSprColorSet(group, member, 255, 255, 255);
        }
        SprPrioSet(group, member, 5);
        SprAttrReset(group, member, 0xFFFF);
        SprAttrSet(group, member, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU);
        HuSprParentSet(group, member, 0);
        member++;
        SprAnimSet(group, member, staff_LetterAnim, pat);
        SprPosSet(group, member, posX + 1, 1);
        HuSprAlphaSet(group, member, 255);
        if (title == 1) {
            HuSprColorSet(group, member, 255, 128, 0);
        } else {
            HuSprColorSet(group, member, 40, 200, 255);
        }
        SprPrioSet(group, member, 6);
        SprAttrReset(group, member, 0xFFFF);
        SprAttrSet(group, member, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU);
        HuSprParentSet(group, member, 0);
        posX = width + posX;
    }
    SprAnimSet(group, 0, staff_LetterAnim, 0);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 0, -1);
    return group;
}

// Creates a picture with a shadow in place of a text.
s16 staff_LogoSprCreate(s16 x, s16 y) {
    s16 group;

    group = SprCreate(3, 5);
    x = -x;
    y = -y;
    SprAnimSet(group, 1, staff_LineAnim, 0);
    SprPosSet(group, 1, x, y);
    SprPrioSet(group, 1, 5);
    HuSprAlphaSet(group, 1, 255);
    SprAttrReset(group, 1, 0xFFFF);
    SprAttrSet(group, 1, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU);
    HuSprParentSet(group, 1, 0);
    SprAnimSet(group, 2, staff_LineAnim, 0);
    SprPosSet(group, 2, x, y);
    SprPrioSet(group, 2, 5);
    HuSprAlphaSet(group, 2, 255);
    SprAttrReset(group, 2, 0xFFFF);
    SprAttrSet(group, 2, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU);
    HuSprParentSet(group, 2, 0);
    SprAnimSet(group, 0, staff_LineAnim, 0);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 0, -1);
    return group;
}

// Removes them.
void staff_TextSprKill(s16 group) {
    SprKill(group);
}

// Goes through the headings and names.
void staff_SectionMain(void) {
    s16 groups[8];
    Process *process;
    CreditSection *section;
    CreditTextWork *title;
    CreditTextWork *work;
    s16 *name;
    char *str;
    s32 part;
    s32 no;
    s16 group;
    f32 y;

    while (staff_PartEndF == 0) {
        HuPrcVSleep();
    }
    no = 0;
    for (part = 0; staff_PartTbl[part].title != -1; part++) {
        for (section = staff_PartTbl[part].sections; section->title != -1; section++) {
            staff_SectionInF = 0;
            staff_SectionOutF = 0;
            staff_SectionDoneF = 0;
            if (section->title == -2) {
                group = staff_LogoSprCreate(-29, -20);
            } else {
                str = HuStrRead(section->title);
                group = staff_TextSprCreate((u8 *)str, 1, 0, 0);
            }
            process = omAddPrcObj(staff_SectionProc, 0x1001, 0x800, 0);
            title = &staff_TitleWork;
            process->user_data = title;
            if (section->title == -2) {
                title->len = 1;
            } else {
                title->len = staff_StrLenGet(str);
            }
            title->y = 0.0f;
            title->next = 0;
            title->gone = 0;
            title->last = 0;
            title->group = group;
            if (section->title != -2) {
                HuStrFree(str);
            }
            while (staff_SectionInF == 0) {
                HuPrcVSleep();
            }
            name = section->names;
            y = 0.0f;
            for (; *name != -1; name++) {
                if (*name == -2) {
                    groups[no] = staff_LogoSprCreate(50, 0);
                } else {
                    str = HuStrRead(*name);
                    groups[no] = staff_TextSprCreate((u8 *)str, 0, 0, 0);
                }
                process = omAddPrcObj(staff_NameProc, 0x1001, 0x800, 0);
                work = &staff_TextWork[no];
                process->user_data = work;
                if (*name == -2) {
                    work->len = 1;
                } else {
                    work->len = staff_StrLenGet(str);
                }
                work->y = y;
                work->next = 0;
                work->gone = 0;
                work->last = 0;
                work->group = groups[no];
                no++;
                if (no >= 8) {
                    no = 0;
                }
                if (*name != -2) {
                    HuStrFree(str);
                }
                while (work->next == 0) {
                    HuPrcVSleep();
                }
                y = work->y;
            }
            work->last = 1;
            while (work->gone == 0) {
                HuPrcVSleep();
            }
            if (section[1].title == -1) {
                staff_ActorF = 0;
            }
            staff_SectionOutF = 1;
            while (staff_SectionDoneF == 0) {
                HuPrcVSleep();
            }
        }
        staff_ActorF = 0;
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Starts all parts of the credits.
void staff_Main(void) {
    s32 done = 0;

    staff_PartEndF = 0;
    omAddPrcObj(staff_ActorProc, 0x1001, 0x800, 0);
    omAddPrcObj(staff_PartProc, 0x1001, 0x1000, 0)->user_data = &done;
    omAddPrcObj(staff_SectionMain, 0x1001, 0x1000, 0);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    omAddPrcObj(staff_StarProc, 0x1001, 0x800, 0)->user_data = &staff_StarModelA;
    omAddPrcObj(staff_StarProc, 0x1001, 0x800, 0)->user_data = &staff_StarModelB;
    omAddPrcObj(staff_StarProc, 0x1001, 0x800, 0)->user_data = &staff_StarModelC;
    while (done == 0) {
        HuPrcVSleep();
    }
    staff_EndF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}
