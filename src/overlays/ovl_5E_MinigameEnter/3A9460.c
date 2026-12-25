/*
 * The screen of a minigame in the Mini-Game Park, with its name and picture. mgEnter_Main is for games with several
 * variants (courses, stages, songs or types) and has a page for each, mgVariantSelNo keeps the choice;
 * mgEnter_MainSingle asks whether to play one of the others again. Mario Party 3 has the same screen (overlay mgenter).
 */
#include "common.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/mgmode.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/mgno.h"

/* most variants a mini-game has */
#define MGMODE_PAGE_MAX 6

extern s16 mgEnter_ArrowLeftX; // x of the left arrow
extern s16 mgEnter_ArrowRightX; // x of the right arrow
extern s16 mgEnter_ArrowLeftY; // y of the left arrow
extern s16 mgEnter_ArrowRightY; // y of the right arrow
extern s16 mgEnter_ArrowsMoveF; // the arrows get a new place
extern s16 mgEnter_ExitMode; // how the overlay is left: 0 back, 1 goto, 2 call
extern s16 mgEnter_NextOvl; // overlay that comes next
extern s16 mgEnter_NextEvent; // event of the next overlay
extern s16 mgEnter_CursorDispF; // is the cursor shown
extern s16 mgEnter_CursorSpr; // the cursor
extern s16 mgEnter_CursorX; // x of the cursor
extern CursorPlace *mgEnter_CursorPlaces; // places of the cursor
extern s16 mgEnter_CursorY; // y of the cursor
extern s16 mgEnter_CursorPlaceNo; // place of the cursor
extern s16 mgEnter_CursorSpeed; // frames of a move of the cursor
extern s16 mgEnter_PictureSpr; // sprite with this picture
extern void *mgEnter_PictureDataSave; // first data of the sprite, put back at the end
extern s16 mgEnter_PictureAnim; // picture of the minigame
extern u16 *mgEnter_PictureBuf[3]; // three buffers for pictures
extern s16 mgEnter_PictureBufNo; // buffer that is used next
extern s8 mgEnter_CameraFixF; // the camera doesn't move
extern Vec mgEnter_CameraPos; // position of the camera
extern Vec mgEnter_CameraAt; // what the camera looks at
extern s16 mgEnter_GameNo; // minigame, from 0
extern s16 mgEnter_NameStep; // order for the name: 0 come in, -1 nothing
extern s16 mgEnter_VariantCount; // number of variants of the minigame
extern s16 mgEnter_ControlPort; // controller that chooses
extern u16 mgEnter_ExitF; // the screen ends
extern s16 mgEnter_ExitReadyF; // can the screen be left
extern s16 mgEnter_ArrowsShowF; // shall the arrows come in
extern f32 mgEnter_CameraFov; // field of view
extern f32 mgEnter_CameraNear; // nearest distance that is drawn
extern f32 mgEnter_CameraFar; // farthest distance that is drawn
extern s16 mgEnter_GameMesNo[]; // kind of message for each minigame, or -1
extern s32 mgEnter_MesTbl[]; // text for the choice of the variant, by kind
extern s16 mgEnter_VariantMesTbl[]; // name of the variants, by kind
extern s16 mgEnter_VariantStep; // order for the page of the variant: 0 come in, -1 nothing
extern s16 mgEnter_VariantNo; // variant of the minigame that is shown
extern s16 mgEnter_VariantDir; // 1 or -1: go to the next or last variant

void mgEnter_VariantProc(void);
void mgEnter_ArrowsUpdate(void);
void mgEnter_Main(void);

void mgEnter_PictureKill(void);
void mgEnter_CursorFade(void);
void mgEnter_NameProc(void);
s16 mgEnter_PictureCreate(void);
void mgEnter_PictureLoad(s16 file);
void mgEnter_ArrowsPosSet(s16 leftX, s16 leftY, s16 rightX, s16 rightY);
void mgEnter_GroupsJoin(void);
void mgEnter_ControlCodesStrip(u8 *str);
void mgEnter_Exit(omObjData *obj);
void mgEnter_MainSingle(void);
void mgEnter_ExitCheck(omObjData *obj);
void mgEnter_CameraMain(void);

// Overlay entry: the screen before a minigame.
void mgEnter_OvlEntry0(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(51, 25);
    HuWinInit();
    omSysObjInit();
    omAddObj(10000, 0, 0, -1, mgEnter_ExitCheck);
    HmfLightMaxSet(1);
    mgEnter_CameraFar = 8000.0f;
    mgEnter_CameraFov = 17.0f;
    mgEnter_CameraNear = 500.0f;
    Hu3DCamSetPerspective(0, mgEnter_CameraFov, mgEnter_CameraNear, mgEnter_CameraFar);
    omPrcSetStatBit(omAddPrcObj(mgEnter_CameraMain, 0x1100, 0x800, 0), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    InitFadeIn(0, 16);
    Hu3DBackClearSet(1);
    Hu3DBGColorSet(255, 255, 255);
    mgEnter_ControlPort = HuBootPadNo;
    mgEnter_ExitMode = 1;
    mgEnter_NextOvl = MgExplanationOvlGet(GwSystem.chosenMinigameIndex);
    mgEnter_NextEvent = 0;
    mgEnter_GameNo = GwSystem.chosenMinigameIndex - 1;
    if (mgEnter_GameNo == MG_DRIVERS_ED) {
        PlayMusic(0x3A);
    } else {
        PlayMusic(0x16);
    }
    mgEnter_VariantCount = ((mgInfoTbl[mgEnter_GameNo].picture & 0x7FFF) >> 12) + 1;
    if (mgEnter_VariantCount != 1) {
        omAddPrcObj(mgEnter_Main, 0x3F00, 0x2000, 0);
    } else {
        omAddPrcObj(mgEnter_MainSingle, 0x3F00, 0x2000, 0);
    }
}

// Entry that starts the chosen minigame.
void mgEnter_OvlEntryStart(void) {
    s16 overlay;

    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(51, 25);
    omOvlHisChg(0, OVL_MINIGAME_ENTER, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_1);
    overlay = MgExplanationOvlGet(GwSystem.chosenMinigameIndex);
    omOvlCallEx(overlay, 0, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_1);
}

// Choice of the variant of a minigame: course, stage, song or type.
void mgEnter_Main(void) {
    s16 size[2];
    u16 spr;
    s16 win;

    mgEnter_VariantNo = mgVariantSelNo;
    if (mgEnter_VariantNo < 0) {
        mgEnter_VariantNo = 0;
    }
    if (mgEnter_GameNo != MG_DRIVERS_ED) {
        spr = InitEspriteSlot(espFileLoad(0xB0011), 0, 1);
        espPosSet(spr, 160, 120);
        espPriSet(spr, 0x7000);
    }
    mgEnter_VariantDir = 0;
    omAddPrcObj(mgEnter_ArrowsUpdate, 0x3F00, 0x800, 0);
    omAddPrcObj(mgEnter_NameProc, 0x3F00, 0x800, 0);
    omAddPrcObj(mgEnter_VariantProc, 0x3F00, 0x800, 0);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    mgEnter_ArrowsPosSet(60, 110, 260, 110);
    mgEnter_NameStep = 0;
    mgEnter_VariantStep = 0;
    HuPrcSleep(10);
    HuWinMesMaxSizeGet(1, size, mgEnter_MesTbl[mgEnter_GameMesNo[mgEnter_GameNo]]);
    win = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 180, size[0], size[1], 0);
    HuWinMesSpeedSet(win, 0);
    HuWinPortraitOpen(win);
    HuWinMesSet(win, mgEnter_MesTbl[mgEnter_GameMesNo[mgEnter_GameNo]], -1, -1);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    mgEnter_ArrowsShowF = 1;
    while (TRUE) {
        if (HuPadStkX[mgEnter_ControlPort] > 30 || (HuPadBtnDown[mgEnter_ControlPort] & R_CBUTTONS)) {
            HuAudFXPlay(1);
            mgEnter_VariantDir = 1;
            mgEnter_ArrowsShowF = 0;
            HuPrcSleep(10);
            mgEnter_ArrowsShowF = 1;
        } else if (HuPadStkX[mgEnter_ControlPort] < -30 || (HuPadBtnDown[mgEnter_ControlPort] & L_CBUTTONS)) {
            HuAudFXPlay(1);
            mgEnter_VariantDir = -1;
            mgEnter_ArrowsShowF = 0;
            HuPrcSleep(10);
            mgEnter_ArrowsShowF = 1;
        }
        if (HuPadBtnDown[mgEnter_ControlPort] & A_BUTTON) {
            HuAudFXPlay(2);
            mgVariantSelNo = mgEnter_VariantNo;
            break;
        }
        if (HuPadBtnDown[mgEnter_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            mgVariantSelNo = -1;
            mgEnter_ExitMode = 0;
            mgEnter_ExitF = 1;
            while (TRUE) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
    mgEnter_GroupsJoin();
    HuWinKill(win);
    mgEnter_ExitMode = 2;
    mgEnter_NextOvl = MgExplanationOvlGet(GwSystem.chosenMinigameIndex);
    mgEnter_NextEvent = 0;
    mgEnter_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// A minigame without variants: asks whether to play again.
void mgEnter_MainSingle(void) {
    s16 size[2];
    u16 spr;
    s16 win;
    s16 i;

    if (mgEnter_GameNo != MG_DRIVERS_ED) {
        spr = InitEspriteSlot(espFileLoad(0xB0011), 0, 1);
        espPosSet(spr, 160, 120);
        espPriSet(spr, 0x7000);
    }
    mgVariantSelNo = -1;
    omAddPrcObj(mgEnter_NameProc, 0x3F00, 0x800, 0);
    spr = mgEnter_PictureCreate();
    mgEnter_PictureLoad(mgInfoTbl[mgEnter_GameNo].picture & 0xFFF);
    espPosSet(spr, 0, -100);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    mgEnter_ArrowsPosSet(60, 110, 260, 110);
    mgEnter_NameStep = 0;
    for (i = 0; i < 11; i++) {
        espPosSet(spr, sindf(i * 9.0f) * 240.0f - 80.0f, 115);
        HuPrcVSleep();
    }
    HuWinMesMaxSizeGet(1, size, 0x52C);
    win = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 180, size[0], size[1], 0);
    HuWinMesSpeedSet(win, 0);
    HuWinPortraitOpen(win);
    HuWinMesSet(win, 0x52C, -1, -1);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    while (TRUE) {
        if (HuPadBtnDown[mgEnter_ControlPort] & A_BUTTON) {
            HuAudFXPlay(2);
            break;
        }
        if (HuPadBtnDown[mgEnter_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            mgEnter_ExitMode = 0;
            mgEnter_ExitF = 1;
            while (TRUE) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
    mgEnter_GroupsJoin();
    HuWinKill(win);
    mgEnter_ExitMode = 2;
    mgEnter_NextOvl = MgExplanationOvlGet(GwSystem.chosenMinigameIndex);
    mgEnter_NextEvent = 0;
    mgEnter_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Writes the name of the minigame.
void mgEnter_NameProc(void) {
    GAMEMES mes;
    u8 *str;
    s16 sel;
    s16 i;
    f32 y;

    str = HuStrRead(mgEnter_GameNo + 0x3D9);
    mgEnter_ControlCodesStrip(str);
    sel = GMesStrCreateFirst(&mes, (char *)str, 0, -1, -1);
    SprPosSet(mes.strGId[sel], 0, 0, -100);
    HuStrFree(str);
    mgEnter_NameStep = -1;
    y = (mgEnter_VariantCount != 1) ? 28.0f : 44.0f;
    while (TRUE) {
        if (mgEnter_NameStep == 0) {
            for (i = 0; i < 11; i++) {
                SprPosSet(mes.strGId[sel], 0, sindf(i * 9.0f) * 160.0f, y);
                HuPrcVSleep();
            }
            mgEnter_NameStep = -1;
        }
        HuPrcVSleep();
    }
}

// Removes control codes from a text.
void mgEnter_ControlCodesStrip(u8 *str) {
    u8 *src = str;

    while (*src != 0) {
        *str = *src;
        if (*src >= 0x20 || *src == 0x10 || *src == 0x20 || *src == 0x11) {
            str++;
        }
        src++;
    }
    *str = 0;
}

// Shows the picture and the name of the variant and changes it.
void mgEnter_VariantProc(void) {
    GAMEMES mes[MGMODE_PAGE_MAX];
    s16 sel[MGMODE_PAGE_MAX];
    u8 *str;
    u8 *c;
    u16 spr;
    s16 i;
    s16 x;
    f32 offset;

    for (i = 0; i < mgEnter_VariantCount; i++) {
        if (mgEnter_GameNo == MG_TOAD_BANDSTAND || mgEnter_GameNo == MG_MOVE_TO_THE_MUSIC) {
            str = c = HuStrRead(mgEnter_VariantMesTbl[mgEnter_GameMesNo[mgEnter_GameNo]] + i);
        } else {
            str = c = HuStrRead(mgEnter_VariantMesTbl[mgEnter_GameMesNo[mgEnter_GameNo]]);
        }
        mgEnter_ControlCodesStrip(str);
        while (*c != 0) {
            if (*c == 0x11) {
                *c = i + '1';
            }
            c++;
        }
        sel[i] = GMesStrCreateFirst(&mes[i], (char *)str, 0, -1, -1);
        SprPosSet(mes[i].strGId[sel[i]], 0, 0, -100);
        HuStrFree(str);
    }
    mgEnter_NameStep = -1;
    spr = mgEnter_PictureCreate();
    if (mgEnter_GameNo == MG_TOAD_BANDSTAND || mgEnter_GameNo == MG_MOVE_TO_THE_MUSIC) {
        mgEnter_PictureLoad(mgInfoTbl[mgEnter_GameNo].picture & 0xFFF);
    } else {
        mgEnter_PictureLoad((mgInfoTbl[mgEnter_GameNo].picture & 0xFFF) + mgEnter_VariantNo * 2);
    }
    espDispOff(spr);
    mgEnter_VariantStep = -1;
    while (TRUE) {
        if (mgEnter_VariantStep == 0) {
            espDispOn(spr);
            for (i = 0; i < 11; i++) {
                offset = sindf(i * 9.0f) * 240.0f - 80.0f;
                x = offset;
                espPosSet(spr, x, 115);
                SprPosSet(mes[mgEnter_VariantNo].strGId[sel[mgEnter_VariantNo]], 0, x, 47);
                HuPrcVSleep();
            }
            mgEnter_VariantStep = -1;
        }
        if (mgEnter_VariantDir != 0) {
            for (i = 1; i < 6; i++) {
                offset = (1.0f - cosdf(i * 18.0f)) * 240.0f * mgEnter_VariantDir + 160.0f;
                x = offset;
                espPosSet(spr, x, 115);
                SprPosSet(mes[mgEnter_VariantNo].strGId[sel[mgEnter_VariantNo]], 0, x, 50);
                HuPrcVSleep();
            }
            SprPosSet(mes[mgEnter_VariantNo].strGId[sel[mgEnter_VariantNo]], 0, 0, -100);
            mgEnter_VariantNo += mgEnter_VariantDir;
            if (mgEnter_VariantNo >= mgEnter_VariantCount) {
                mgEnter_VariantNo = 0;
            }
            if (mgEnter_VariantNo < 0) {
                mgEnter_VariantNo = mgEnter_VariantCount - 1;
            }
            if (mgEnter_GameNo == MG_TOAD_BANDSTAND || mgEnter_GameNo == MG_MOVE_TO_THE_MUSIC) {
                mgEnter_PictureLoad(mgInfoTbl[mgEnter_GameNo].picture & 0xFFF);
            } else {
                mgEnter_PictureLoad((mgInfoTbl[mgEnter_GameNo].picture & 0xFFF) + mgEnter_VariantNo * 2);
            }
            for (i = 1; i < 6; i++) {
                offset = -(1.0f - sindf(i * 18.0f)) * 240.0f * mgEnter_VariantDir + 160.0f;
                x = offset;
                espPosSet(spr, x, 115);
                SprPosSet(mes[mgEnter_VariantNo].strGId[sel[mgEnter_VariantNo]], 0, x, 50);
                HuPrcVSleep();
            }
            mgEnter_VariantDir = 0;
        }
        HuPrcVSleep();
    }
}

// Places the two arrows.
void mgEnter_ArrowsPosSet(s16 leftX, s16 leftY, s16 rightX, s16 rightY) {
    mgEnter_ArrowLeftX = leftX;
    mgEnter_ArrowRightX = rightX;
    mgEnter_ArrowLeftY = leftY;
    mgEnter_ArrowRightY = rightY;
    mgEnter_ArrowsMoveF = 1;
}

// Shows the two arrows.
void mgEnter_ArrowsUpdate(void) {
    s8 cur = 0;
    s16 active = 0;
    u16 spr1;
    u16 spr2;
    s16 alpha;
    s16 prev;
    s16 delta;
    s16 id1;
    s16 id2;

    mgEnter_ArrowsShowF = 0;
    mgEnter_ArrowsMoveF = 0;
    id1 = espFileLoad(0x900C7);
    id2 = espFileLoad(0x900C8);
    spr1 = InitEspriteSlot(id1, 0, 1);
    spr2 = InitEspriteSlot(id2, 0, 1);
    espPriSet(spr1, 0x4800);
    espPriSet(spr2, 0x4800);
    espPosSet(spr1, 160, 120);
    espPosSet(spr2, 160, 120);
    espDispOff(spr1);
    espDispOff(spr2);
    alpha = 0;
    delta = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (cur != mgEnter_ArrowsShowF) {
            cur = mgEnter_ArrowsShowF;
            active = 1;
            delta = (mgEnter_ArrowsShowF != 0) ? 63 : -63;
        }
        if (active) {
            prev = alpha;
            alpha += delta;
            if (alpha >= 255) {
                active = 0;
                alpha = 255;
            } else if (alpha <= 0) {
                active = 0;
                alpha = 0;
            }
            if (alpha != 0) {
                if (prev == 0) {
                    espDispOn(spr1);
                    espDispOn(spr2);
                }
                espTPLvlSet(spr1, alpha);
                espTPLvlSet(spr2, alpha);
            } else {
                espDispOff(spr1);
                espDispOff(spr2);
            }
        }
        if (mgEnter_ArrowsMoveF != 0) {
            espPosSet(spr1, mgEnter_ArrowLeftX, mgEnter_ArrowLeftY);
            espPosSet(spr2, mgEnter_ArrowRightX, mgEnter_ArrowRightY);
            mgEnter_ArrowsMoveF = 0;
        }
    }
}

// Makes two groups out of the four of a game for all, when the minigame needs two.
void mgEnter_GroupsJoin(void) {
    s16 type = mgInfoTbl[mgEnter_GameNo].type;
    s16 i;

    if (type == MG_TYPE_1VS3 || type == MG_TYPE_2VS2) {
        for (i = 0; i < 4; i++) {
            if (gPlayers[i].group >= 2) {
                break;
            }
        }
        if (i == 4) {
            return;
        }
        if (type == MG_TYPE_1VS3) {
            for (i = 0; i < 4; i++) {
                if (gPlayers[i].group != 0) {
                    gPlayers[i].group = 1;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (gPlayers[i].group < 2) {
                    gPlayers[i].group = 0;
                } else {
                    gPlayers[i].group = 1;
                }
            }
        }
    }
}

// Fades out when the screen ends.
void mgEnter_ExitCheck(omObjData *obj) {
    if (mgEnter_ExitF != 0 || omSysExitReq != 0) {
        if (mgEnter_ExitReadyF == 0) {
            InitFadeOut(0, 8);
            if (mgEnter_GameNo == MG_DRIVERS_ED || mgEnter_ExitMode == 0) {
                HuAudSeqFadeOut(60);
            }
        }
        obj->func = mgEnter_Exit;
    }
}

// Leaves the overlay or starts the chosen one.
void mgEnter_Exit(omObjData *obj) {
    if (WipeStatGet() == 0) {
        mgEnter_PictureKill();
        HuWinAllKill();
        switch (mgEnter_ExitMode) {
            case 0:
                omOvlReturnEx(1);
                break;
            case 2:
                omOvlCallEx(mgEnter_NextOvl, mgEnter_NextEvent, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_1);
                break;
            case 1:
                omOvlGotoEx(mgEnter_NextOvl, mgEnter_NextEvent, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_1);
                break;
        }
    }
}

// Moves the hand cursor to its place.
void mgEnter_CursorMain(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    mgEnter_CursorDispF = 0;
    mgEnter_CursorSpr = InitEspriteSlot(espFileLoad(0x900F8), 0, 1);
    espPriSet(mgEnter_CursorSpr, 1);
    espPosSet(mgEnter_CursorSpr, 160, 120);
    espDispOff(mgEnter_CursorSpr);
    mgEnter_CursorX = 160;
    mgEnter_CursorY = 120;
    mgEnter_CursorSpeed = 10;
    omAddPrcObj(mgEnter_CursorFade, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (mgEnter_CursorDispF != 0) {
            if (prev != mgEnter_CursorPlaceNo && mgEnter_CursorPlaceNo != -1) {
                x0 = mgEnter_CursorX;
                y0 = mgEnter_CursorY;
                dx = mgEnter_CursorPlaces[mgEnter_CursorPlaceNo].x - mgEnter_CursorX;
                dy = mgEnter_CursorPlaces[mgEnter_CursorPlaceNo].y - mgEnter_CursorY;
                for (i = 1; i <= mgEnter_CursorSpeed; i++) {
                    s = sindf(90.0f / mgEnter_CursorSpeed * i);
                    mgEnter_CursorX = x0 + dx * s;
                    mgEnter_CursorY = y0 + dy * s;
                    espPosSet(mgEnter_CursorSpr, mgEnter_CursorX, mgEnter_CursorY);
                    HuPrcVSleep();
                }
                prev = mgEnter_CursorPlaceNo;
            }
        } else {
            prev = mgEnter_CursorPlaceNo;
        }
        espPosSet(mgEnter_CursorSpr, mgEnter_CursorX, mgEnter_CursorY);
    }
}

// Shows and hides the hand cursor.
void mgEnter_CursorFade(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == mgEnter_CursorDispF) {
            continue;
        }
        if (mgEnter_CursorDispF != 0) {
            espDispOn(mgEnter_CursorSpr);
            for (i = 0; i < 5; i++) {
                espTPLvlSet(mgEnter_CursorSpr, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                espTPLvlSet(mgEnter_CursorSpr, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(mgEnter_CursorSpr);
        }
        prev = mgEnter_CursorDispF;
    }
}

// Puts the cursor to a place.
void mgEnter_CursorJump(s16 index) {
    mgEnter_CursorX = mgEnter_CursorPlaces[index].x;
    mgEnter_CursorY = mgEnter_CursorPlaces[index].y;
    mgEnter_CursorPlaceNo = index;
}

// Sets the list of places for the cursor.
void mgEnter_CursorTableSet(CursorPlace *points) {
    mgEnter_CursorPlaces = points;
}

// Frames for a move of the cursor.
void mgEnter_CursorSpeedSet(s16 time) {
    mgEnter_CursorSpeed = time;
}

// Chooses the place of the cursor.
void mgEnter_CursorSelect(s16 point) {
    mgEnter_CursorPlaceNo = point;
}

// Sets the camera each frame.
void mgEnter_CameraMain(void) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    while (TRUE) {
        if (mgEnter_CameraFixF == 0) {
            rx = CRot.x;
            ry = CRot.y;
            rz = CRot.z;
            pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
            pos.y = -sindf(rx) * CZoom + Center.y;
            pos.z = cosdf(ry) * cosdf(rx) * CZoom + Center.z;
            at.x = Center.x;
            at.y = Center.y;
            at.z = Center.z;
            ux = sindf(ry) * sindf(rx);
            uy = cosdf(rx);
            uz = cosdf(ry) * sindf(rx);
            dx = at.x - pos.x;
            dy = at.y - pos.y;
            dz = at.z - pos.z;
            len = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            dx /= len;
            dy /= len;
            dz /= len;
            up.x = MS_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MS_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MS_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = mgEnter_CameraPos;
            at = mgEnter_CameraAt;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
        }
        omOutViewDataSingle.x = pos.x;
        omOutViewDataSingle.z = pos.z;
        omOutViewDataSingle.rot = CRot.y;
        omOutViewDataSingle.fov = gCameraList->fov;
        omOutViewDataSingle.len = omOutViewDist;
        omOutViewDataSingle.dist = omOutViewBack;
        Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}

// Creates the picture and memory for it.
s16 mgEnter_PictureCreate(void) {
    s16 sprGrp;
    s16 i;

    mgEnter_PictureAnim = espFileLoad(0x900C9);
    sprGrp = InitEspriteSlot(mgEnter_PictureAnim, 0, 1);
    mgEnter_PictureSpr = sprGrp;
    for (i = 0; i < ARRAY_COUNT(mgEnter_PictureBuf); i++) {
        mgEnter_PictureBuf[i] = HuMemAllocTag(0x6000, OM_OBJ_TAG);
    }
    mgEnter_PictureDataSave = HuSprGet(espData[sprGrp].sprGrp, 0)->res->images->pixels;
    mgEnter_PictureBufNo = 0;
    espDispOff(sprGrp);
    return sprGrp;
}

// Loads and unpacks a picture.
void mgEnter_PictureLoad(s16 file) {
    HvqImageHeader *imageData;
    HvqFileHeader *decodeData;
    u8 *workBuffer;

    imageData = DataRead(file | 0xB0000);
    decodeData = DataRead((file + 1) | 0xB0000);
    hvqMpsInit1(0xFF);
    hvqMpsDecodeStart1(decodeData);
    workBuffer = HuMemMemoryAllocPerm(0xC00);
    hvqMpsDecode1(imageData, mgEnter_PictureBuf[mgEnter_PictureBufNo], 0x80, workBuffer);
    HuMemMemoryFreePerm(workBuffer);
    DataClose(imageData);
    DataClose(decodeData);
    HuSprGet(espData[mgEnter_PictureSpr].sprGrp, 0)->res->images->pixels =
        mgEnter_PictureBuf[mgEnter_PictureBufNo];
    mgEnter_PictureBufNo++;
    if (mgEnter_PictureBufNo >= ARRAY_COUNT(mgEnter_PictureBuf)) {
        mgEnter_PictureBufNo = 0;
    }
    espDispOn(mgEnter_PictureSpr);
}

// Removes the picture.
void mgEnter_PictureKill(void) {
    s16 i;

    HuSprGet(espData[mgEnter_PictureSpr].sprGrp, 0)->res->images->pixels = mgEnter_PictureDataSave;
    espKill(mgEnter_PictureSpr);
    SprAnimKill(mgEnter_PictureAnim);
    for (i = 0; i < ARRAY_COUNT(mgEnter_PictureBuf); i++) {
        HuMemFree(mgEnter_PictureBuf[i]);
    }
}
