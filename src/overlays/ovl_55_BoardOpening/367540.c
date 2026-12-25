/*
 * The openings of Space Land (board 3) and Mystery Land (board 4): figures, costumes, running scene, and how the picture
 * of Bowser comes and goes.
 */
#include "common.h"
#include "types.h"
#include "engine/mallocblock.h"
#include "game/audio.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/sprite.h"
#include "game/util.h"
#include "overlays/ovl_55.h"
#include "libfuncs.h"

#define DUST_MAX 12

/* sprite 0 is the probe, 1 a line of light that moves over the picture and 2 the picture */
typedef struct IntroPicture {
    /* 0x00 */ s16 anim[3];
    /* 0x06 */ s16 sprite[3];
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ s16 lightY;
    /* 0x1C */ f32 scale;
    /* 0x20 */ Process *process;
} IntroPicture; // sizeof 0x24

/* sprite 0 is the picture that rises from behind the ground, sprite 1 */
typedef struct IntroRisingPicture {
    /* 0x00 */ s16 anim[2];
    /* 0x04 */ s16 sprite[2];
} IntroRisingPicture; // sizeof 0x8

typedef struct IntroDust {
    /* 0x00 */ u16 delay[DUST_MAX];
    /* 0x18 */ f32 scale[DUST_MAX];
} IntroDust; // sizeof 0x48

extern s32 *opBoard_SpaceMotionTbl[]; // motions of each character
extern s32 opBoard_SpaceGuideMotions[]; // motions of the guide
extern s32 *opBoard_MysteryMotionTbl[]; // motions of each character
extern s32 opBoard_MysteryGuideMotions[]; // motions of the guide
extern Vec opBoard_PipeGuideGoalPos; // where the guide walks
extern Vec opBoard_SpaceCameraPos[2]; // places of the camera
extern s32 opBoard_SpaceKoopaMotions[]; // its motions
extern Vec opBoard_MysteryCameraPos[2]; // places of the camera
extern Vec opBoard_MysteryKoopaPos; // place of the Koopa Troopa
extern Vec opBoard_MysteryKoopaGoalPos; // where it walks
extern Vec opBoard_MysteryUfoPos; // place of the ufo
extern s32 opBoard_MysteryKoopaMotions[]; // motions of the Koopa Troopa
extern f32 opBoard_MysteryDustPos[DUST_MAX + 1]; // places of the dust
extern omObjData *opBoard_DustObj; /* the dust */

void opBoard_PictureShine(void);
omObjData *opBoard_DustCreate(void);
void opBoard_DustMain(omObjData *obj);
void opBoard_SpaceInit(void);
void opBoard_SpacePlayer(s32 player);
void opBoard_SpaceTitle(void);
void opBoard_SpaceScene(void);
void opBoard_SpacePictureIn(void);
void opBoard_SpacePictureOut(void);
void opBoard_MysteryInit(void);
void opBoard_MysteryPlayer(s32 player);
void opBoard_MysteryTitle(void);
void opBoard_MysteryScene(void);
void opBoard_MysteryPictureIn(void);
void opBoard_MysteryPictureOut(void);

// Loads the figures of Space Land.
void opBoard_SpaceInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj = MBModelCreate(gPlayers[i].character + 15, opBoard_SpaceMotionTbl[gPlayers[i].character]);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        MBModelDispOff(gPlayers[i].player_obj);
    }
    opBoard_GuideObj = MBModelFileCreate(0x8001C, 13, 0.8f, 0.8f, opBoard_SpaceGuideMotions);
    MBModelDispOff(opBoard_GuideObj);
    opBoard_Run1GuideObj = MBModelFileCreate(0x8001C, 13, 0.8f, 0.8f, opBoard_SpaceGuideMotions);
    MBGuideFaceCreate(opBoard_GuideObj, 2, 8, 0x80039);
    MBModelDispOff(opBoard_Run1GuideObj);
}

// Dresses a player for Space Land.
void opBoard_SpacePlayer(s32 player) {
    MBPlayerModelCreate(player, opBoard_SpaceMotionTbl[gPlayers[player].character], 2);
    gPlayers[player].flags |= 2;
    MBPlayerEyeMotionCreate(&gPlayers[player], 2, 0);
}

// The title of the board grows out of the middle of the screen.
void opBoard_SpaceTitle(void) {
    f32 scale;
    s32 i;

    Hu3DBackClearSet(1);
    Hu3DBGColorSet(255, 255, 255);
    opBoard_TitleSpr = InitEspriteSlot(espFileLoad(0xA01F4), 0, 1);
    espPriSet(opBoard_TitleSpr, 0x2000);
    espPosSet(opBoard_TitleSpr, 160, 64);
    espScaleSet(opBoard_TitleSpr, 0.0f, 1.0f);
    WipeColorSet(255, 255, 255);
    InitFadeIn(0, 16);
    HuPrcSleep(16);
    scale = 0.0f;
    PlayMusic(89);
    for (i = 0; i < 15; i++) {
        if (i == 3) {
            opBoard_SkipF = 1;
        }
        espScaleSet(opBoard_TitleSpr, scale, 1.0f);
        scale += 1.0f / 15.0f;
        if (opBoard_SkipObj->work[0] == 1) {
            return;
        }
        HuPrcVSleep();
    }
    espScaleSet(opBoard_TitleSpr, 1.0f, 1.0f);
}

// A Koopa Troopa walks along and flees from a Thwomp that comes towards it.
void opBoard_SpaceScene(void) {
    Vec target;
    Object *koopa;
    Object *thwomp;
    f32 koopaX;
    f32 koopaY;
    f32 koopaZ;
    f32 x;
    f32 y;
    f32 z;
    s32 count;
    s32 i;

    Hu3DBackClearSet(0);
    MBBackLoad(24);
    HuPrcSleep(3);
    MBCameraPos3DSet(opBoard_SpaceCameraPos);
    koopa = MBModelFileCreate(0x8008B, 13, 1.0f, 1.3f, opBoard_SpaceKoopaMotions);
    MBMotionSet(koopa, 0, 2);
    koopaX = 0.0f;
    koopaY = 0.0f;
    koopaZ = -156.0f;
    koopa->coords.x = koopaX;
    koopa->coords.y = koopaY;
    koopa->coords.z = koopaZ;
    target.x = koopaX + 100.0f;
    target.y = koopaY;
    target.z = koopaZ;
    MBVecDirGet(&koopa->coords, &target, &koopa->rot);
    thwomp = MBModelCreate(133, NULL);
    thwomp->velocity.x = 5.0f;
    x = 150.0f;
    y = 0.0f;
    z = -156.0f;
    thwomp->coords.x = x;
    thwomp->coords.y = y;
    thwomp->coords.z = z;
    target.x = x - 100.0f;
    target.y = y;
    target.z = z;
    MBVecDirGet(&thwomp->coords, &target, &thwomp->rot);
    InitFadeIn(0, 16);
    for (i = 0; i < 16; i++) {
        koopaX += 2.0f;
        koopa->coords.x = koopaX;
        koopa->coords.y = koopaY;
        koopa->coords.z = koopaZ;
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            MBModelKill(thwomp);
            return;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        koopaX += 2.0f;
        koopa->coords.x = koopaX;
        koopa->coords.y = koopaY;
        koopa->coords.z = koopaZ;
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            MBModelKill(thwomp);
            return;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 6; i++) {
        koopaX += 2.0f;
        koopa->coords.x = koopaX;
        koopa->coords.y = koopaY;
        koopa->coords.z = koopaZ;
        x -= 4.0f;
        thwomp->coords.x = x;
        thwomp->coords.y = y;
        thwomp->coords.z = z;
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            MBModelKill(thwomp);
            return;
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(koopa, 1, 0, 5, 2);
    for (i = 0; i < 8; i++) {
        x -= 4.0f;
        thwomp->coords.x = x;
        thwomp->coords.y = y;
        thwomp->coords.z = z;
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            MBModelKill(thwomp);
            return;
        }
        HuPrcVSleep();
    }
    target.x = koopaX - 100.0f;
    target.y = koopaY;
    target.z = koopaZ;
    MBVecDirGet(&koopa->coords, &target, &koopa->rot);
    MBMotionShiftSet(koopa, 2, 0, 2, 2);
    for (i = 0; i < 23; i++) {
        koopaX -= 4.0f;
        koopa->coords.x = koopaX;
        koopa->coords.y = koopaY;
        koopa->coords.z = koopaZ;
        x -= 4.0f;
        thwomp->coords.x = x;
        thwomp->coords.y = y;
        thwomp->coords.z = z;
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            MBModelKill(thwomp);
            return;
        }
        HuPrcVSleep();
    }
    if (opBoard_SkipObj->work[0] == 0) {
        MBBackDecodeSlow();
        count = MBCameraPosMoveStart(&opBoard_SpaceCameraPos[0], &opBoard_SpaceCameraPos[1], 3.0f) + 20;
        for (i = 0; i < count; i++) {
            koopaX -= 4.0f;
            koopa->coords.x = koopaX;
            koopa->coords.y = koopaY;
            koopa->coords.z = koopaZ;
            x -= 4.0f;
            thwomp->coords.x = x;
            thwomp->coords.y = y;
            thwomp->coords.z = z;
            if (opBoard_SkipObj->work[0] == 1) {
                break;
            }
            HuPrcVSleep();
        }
    }
    MBModelKill(koopa);
    MBModelKill(thwomp);
}

// A probe flies in and shows the picture of Bowser over itself.
void opBoard_SpacePictureIn(void) {
    IntroPicture *picture;
    f32 x;
    f32 y;
    f32 speedX;
    f32 speedY;
    f32 angle;
    u16 arrived;
    s32 i;

    arrived = FALSE;
    picture = opBoard_Picture = HuMemMemoryAllocPerm(sizeof(IntroPicture));
    picture->scale = 0.0f;
    picture->lightY = 26;
    picture->anim[0] = espFileLoad(0xA01B8);
    picture->anim[1] = espFileLoad(0xA01B9);
    picture->anim[2] = espFileLoad(0xA01B7);
    for (i = 0; i < 3; i++) {
        picture->sprite[i] = InitEspriteSlot(picture->anim[i], 0, 1);
        espAttrSet(picture->sprite[i], 0x4000);
        espPriSet(picture->sprite[i], i * 0x1000 + 0x1000);
        espDispOff(picture->sprite[i]);
    }
    espTPLvlSet(picture->sprite[1], 178);
    x = 340.0f;
    y = -30.0f;
    espPosSet(picture->sprite[0], x, y);
    espDispOn(picture->sprite[0]);
    MBMotionShiftSet(opBoard_GuideObj, 2, 0, 5, 2);
    HuAudFXPlay(955);
    speedX = -3.0f;
    speedY = 3.0f;
    angle = 0.0f;
    for (i = 0; i < 60; i++) {
        x += speedX + sindf(angle) * 8.0f;
        y += speedY;
        angle -= 12.0f;
        if (angle <= -360.0f) {
            angle += 360.0f;
        }
        espPosSet(picture->sprite[0], x, y);
        if (MBModelMoveStepKeep(opBoard_GuideObj, &opBoard_PipeGuideGoalPos, 30.0f) == 1 &&
            MBModelTurnStep(opBoard_GuideObj, &Hu3DCameraCur->pos, 12.0f) == 1 && !arrived) {
            MBMotionShiftSet(opBoard_GuideObj, 1, 0, 5, 2);
            arrived = TRUE;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    espPosSet(picture->sprite[2], 160, 90);
    espScaleSet(picture->sprite[2], picture->scale, 1.0f);
    espDispOn(picture->sprite[2]);
    picture->process = omAddPrcObj(opBoard_PictureShine, 0x4FFF, 0x2000, 0);
    picture->process->user_data = picture;
    HuAudFXPlay(957);
    for (i = 0; i < 10; i++) {
        picture->scale += 0.1f;
        espScaleSet(picture->sprite[2], picture->scale, 1.0f);
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBPlayerVibrateSet(i, 1);
    }
    picture->scale = 1.0f;
    espScaleSet(picture->sprite[2], picture->scale, 1.0f);
}

// Moves a line of light down over the picture again and again.
void opBoard_PictureShine(void) {
    IntroPicture *picture = HuPrcCurrentGet()->user_data;

    espDispOn(picture->sprite[1]);
    while (TRUE) {
        espScaleSet(picture->sprite[1], picture->scale, 1.0f);
        espPosSet(picture->sprite[1], 160, picture->lightY);
        picture->lightY++;
        if (picture->lightY >= 122) {
            picture->lightY = 26;
        }
        HuPrcVSleep();
    }
}

// The picture closes and the probe flies away.
void opBoard_SpacePictureOut(void) {
    IntroPicture *picture;
    f32 x;
    f32 y;
    f32 speedX;
    f32 speedY;
    f32 angle;
    s32 i;

    picture = opBoard_Picture;
    HuAudFXPlay(958);
    for (i = 0; i < 10; i++) {
        picture->scale -= 0.1f;
        espScaleSet(picture->sprite[2], picture->scale, 1.0f);
        HuPrcVSleep();
    }
    picture->scale = 0.0f;
    espScaleSet(picture->sprite[2], picture->scale, 1.0f);
    HuPrcSleep(10);
    x = 160.0f;
    y = 150.0f;
    speedX = speedY = -12.0f;
    angle = 0.0f;
    HuAudFXPlay(956);
    for (i = 0; i < 15; i++) {
        x += speedX;
        y += speedY;
        angle += 53.8f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        espPosSet(picture->sprite[0], x, y);
        HuPrcVSleep();
    }
    omDelPrcObj(picture->process);
    for (i = 0; i < 3; i++) {
        espKill(picture->sprite[i]);
        SprAnimKill(picture->anim[i]);
    }
    HuMemMemoryFreePerm(opBoard_Picture);
    opBoard_Picture = NULL;
}

// Loads the figures of Mystery Land.
void opBoard_MysteryInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj = MBModelCreate(gPlayers[i].character + 15, opBoard_MysteryMotionTbl[gPlayers[i].character]);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        MBModelDispOff(gPlayers[i].player_obj);
    }
    opBoard_GuideObj = MBModelFileCreate(0x80023, 13, 0.8f, 0.8f, opBoard_MysteryGuideMotions);
    MBModelDispOff(opBoard_GuideObj);
    opBoard_Run1GuideObj = MBModelFileCreate(0x80023, 13, 0.8f, 0.8f, opBoard_MysteryGuideMotions);
    MBGuideFaceCreate(opBoard_GuideObj, 2, 8, 0x80039);
    MBModelDispOff(opBoard_Run1GuideObj);
}

// Dresses a player for Mystery Land.
void opBoard_MysteryPlayer(s32 player) {
    MBPlayerModelCreate(player, opBoard_MysteryMotionTbl[gPlayers[player].character], 2);
    gPlayers[player].flags |= 2;
    MBPlayerEyeMotionCreate(&gPlayers[player], 2, 0);
}

// The title of the board grows out of the middle of the screen.
void opBoard_MysteryTitle(void) {
    f32 scale;
    s32 i;

    Hu3DBackClearSet(1);
    Hu3DBGColorSet(255, 255, 255);
    opBoard_TitleSpr = InitEspriteSlot(espFileLoad(0xA01F6), 0, 1);
    espPriSet(opBoard_TitleSpr, 0x2000);
    espPosSet(opBoard_TitleSpr, 160, 64);
    espScaleSet(opBoard_TitleSpr, 0.0f, 1.0f);
    WipeColorSet(255, 255, 255);
    InitFadeIn(0, 16);
    HuPrcSleep(16);
    scale = 0.0f;
    PlayMusic(89);
    for (i = 0; i < 15; i++) {
        if (i == 3) {
            opBoard_SkipF = 1;
        }
        espScaleSet(opBoard_TitleSpr, scale, 1.0f);
        scale += 1.0f / 15.0f;
        if (opBoard_SkipObj->work[0] == 1) {
            return;
        }
        HuPrcVSleep();
    }
    espScaleSet(opBoard_TitleSpr, 1.0f, 1.0f);
}

// A Koopa Troopa is caught by the light of a UFO that takes it away.
// GOTO-REVIEW: the player can skip out of every loop, and every skip jumps to the one cleanup at the end. Tried: the cleanup and a return at
// every skip, at some skips only, and as an inline function. All give the same code, but light gets another register.
// Also tried: the scene as an inline function that returns light at a skip. That changes more registers.
void opBoard_MysteryScene(void) {
    Object *koopa;
    Object *ufo;
    Object *light;
    f32 scale;
    s32 count;
    s32 i;

    light = NULL;
    Hu3DBackClearSet(0);
    MBBackLoad(30);
    HuPrcSleep(3);
    MBCameraPos3DSet(opBoard_MysteryCameraPos);
    koopa = MBModelFileCreate(0x8008B, 13, 1.0f, 1.3f, opBoard_MysteryKoopaMotions);
    MBMotionSet(koopa, 0, 2);
    koopa->coords.x = opBoard_MysteryKoopaPos.x;
    koopa->coords.y = opBoard_MysteryKoopaPos.y;
    koopa->coords.z = opBoard_MysteryKoopaPos.z;
    MBVecDirGet(&koopa->coords, &opBoard_MysteryKoopaGoalPos, &koopa->rot);
    ufo = MBModelCreate(137, NULL);
    ufo->coords.x = opBoard_MysteryUfoPos.x;
    ufo->coords.y = opBoard_MysteryUfoPos.y;
    ufo->coords.z = opBoard_MysteryUfoPos.z;
    MBVecDirGet(&ufo->coords, &koopa->coords, &ufo->rot);
    ufo->rot.x = -ufo->rot.x;
    ufo->rot.y = -ufo->rot.y;
    ufo->rot.z = -ufo->rot.z;
    InitFadeIn(0, 16);
    for (i = 0; i < 26; i++) {
        MBModelMoveStepKeep(koopa, &opBoard_MysteryKoopaGoalPos, 1.0f);
        MBModelMoveStep(ufo, &koopa->coords, 6.0f);
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    while (MBModelTurnStep(koopa, &ufo->coords, 20.0f) != 1) {
        MBModelMoveStep(ufo, &koopa->coords, 6.0f);
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(koopa, -1, 0, 3, 2);
    while (MBModelMoveStep(ufo, &koopa->coords, 6.0f) != 1) {
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    light = MBModelCreate(139, NULL);
    HuVecCopy3F(&light->coords, &koopa->coords);
    HuVecCopyXYZ(&light->scale, 0.05f, 1.8f, 0.05f);
    for (i = 100; i >= 0; i -= 10) {
        light->velocity.x = i;
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    for (i = 2; i < 30; i++) {
        if (i == 10) {
            MBMotionShiftSet(koopa, 1, 0, 4, 2);
        }
        scale = i / 30.0f;
        HuVecCopyXYZ(&light->scale, scale, 1.8f, scale);
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&light->scale, 1.0f, 1.8f, 1.0f);
    for (i = 0; i < 15; i++) {
        scale = i / 15.0f;
        koopa->scale.x = 1.0f - scale;
        koopa->scale.y = 1.0f + scale;
        koopa->scale.z = 1.0f - scale;
        koopa->velocity.x += 6.0f;
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    MBModelDispOff(koopa);
    for (i = 30; i > 0; i--) {
        scale = i / 30.0f;
        HuVecCopyXYZ(&light->scale, scale, 1.8f, scale);
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    for (i = 0; i <= 100; i += 10) {
        light->velocity.x = i;
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 30; i++) {
        ufo->coords.x += -ufo->rot.x * 12.0f;
        ufo->coords.y += -ufo->rot.y * 12.0f;
        ufo->coords.z += -ufo->rot.z * 12.0f;
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    if (opBoard_SkipObj->work[0] == 0) {
        MBBackDecodeSlow();
        count = MBCameraPosMoveStart(&opBoard_MysteryCameraPos[0], &opBoard_MysteryCameraPos[1], 3.0f) + 20;
        for (i = 0; i < count; i++) {
            if (opBoard_SkipObj->work[0] == 1) {
                break;
            }
            HuPrcVSleep();
        }
    }
end:
    if (light != NULL) {
        MBModelKill(light);
    }
    MBModelKill(koopa);
    MBModelKill(ufo);
}

// A stone picture of Bowser rises out of the ground while the screen shakes.
void opBoard_MysteryPictureIn(void) {
    IntroRisingPicture *picture;
    Vec2f pos;
    Vec2f center;
    f32 power;
    f32 shift;
    s32 timer;
    s32 y;
    s32 i;
    s32 j;

    power = 1.0f;
    picture = opBoard_Picture = HuMemMemoryAllocPerm(sizeof(IntroRisingPicture));
    picture->anim[0] = espFileLoad(0xA01BA);
    picture->anim[1] = espFileLoad(0xA01BB);
    for (i = 0; i < 2; i++) {
        picture->sprite[i] = InitEspriteSlot(picture->anim[i], 0, 1);
        espAttrSet(picture->sprite[i], 0x4000);
        espPriSet(picture->sprite[i], 0x3000 - i * 0x1000);
        espDispOff(picture->sprite[i]);
    }
    SprAttrReset(espData[picture->sprite[1]].sprGrp, 0, HUSPR_ATTR_XLU);
    espDispOn(picture->sprite[1]);
    espDispOn(picture->sprite[0]);
    espPosSet(picture->sprite[1], 160, 196);
    espPosSet(picture->sprite[0], 160, 224);
    opBoard_DustObj = opBoard_DustCreate();
    MBCameraPos2DGet(&center);
    center.x = center.y = 0.0f;
    HuAudFXPlay(1004);
    timer = 0;
    for (y = 224; y > 96; y -= 2) {
        if (timer != 0) {
            timer--;
        } else {
            for (j = 0; j < 4; j++) {
                MBPlayerVibrateSet(j, 2);
            }
            timer = 15;
        }
        pos = center;
        if (power >= 0.0f) {
            shift = ((rand8() & 1) + 1) * power;
        } else {
            shift = -shift;
        }
        power = -power;
        pos.y -= shift;
        MBCameraScrPosSet(pos.x, pos.y);
        espPosSet(picture->sprite[0], 160, y + shift);
        espPosSet(picture->sprite[1], 160, 196.0f + shift);
        HuPrcVSleep();
    }
    espPosSet(picture->sprite[0], 160, 96);
    espPosSet(picture->sprite[1], 160, 196);
    MBCameraPos2DSet(&center);
    opBoard_DustObj->work[1] = 0;
    HuAudFXPlay(1022);
}

// Creates the dust along the ground. work[0] ends it, work[1] shows it.
omObjData *opBoard_DustCreate(void) {
    omObjData *obj;
    IntroDust *dust;
    s32 i;

    obj = omAddObj(500, DUST_MAX + 1, 0, -1, opBoard_DustMain);
    dust = obj->data = HuMemAllocTag(sizeof(IntroDust), OM_OBJ_TAG);
    obj->model[0] = -1;
    for (i = 1; i < DUST_MAX + 1; i++) {
        if (i == 1) {
            obj->model[1] = ModelRead3(0xA015C, 0x6B9);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[1]);
        }
    }
    for (i = 0; i < DUST_MAX; i++) {
        dust->delay[i] = 1;
        dust->scale[i] = 0.0f;
        Hu3DModelScaleSet(obj->model[i + 1], 0.0f, 0.0f, 1.0f);
    }
    obj->work[0] = 0;
    obj->work[1] = 1;
    return obj;
}

// Moves the dust.
void opBoard_DustMain(omObjData *obj) {
    IntroDust *dust;
    s32 count;
    s32 i;

    count = 0;
    dust = obj->data;
    for (i = 0; i < DUST_MAX; i++) {
        if (obj->work[1] == 1) {
            Hu3DModelAttrChange(obj->model[i + 1], HU3D_ATTR_DISPOFF, 0);
        }
        if (dust->delay[i] == 0) {
            dust->scale[i] += 0.25f;
            if (dust->scale[i] > 2.0f) {
                if (obj->work[0] == 0) {
                    dust->scale[i] = 0.0f;
                    dust->delay[i] = rand8() % 3;
                }
                if (obj->work[1] == 0 || obj->work[0] == 1) {
                    Hu3DModelAttrChange(obj->model[i + 1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    count++;
                }
            }
            Hu3DModelScaleSet(obj->model[i + 1], dust->scale[i], dust->scale[i], 1.0f);
        } else if (--dust->delay[i] == 0) {
            Hu3DModelPosSet(obj->model[i + 1], opBoard_MysteryDustPos[i] + ((rand8() % 20) - 10.0f), 0.0f, 1250.0f);
        }
    }
    if (obj->work[0] == 1 && count == DUST_MAX) {
        for (i = 0; i < DUST_MAX; i++) {
            Hu3DModelKill(obj->model[i + 1]);
        }
        omDelObj(obj);
    }
}

// The stone picture sinks into the ground again.
void opBoard_MysteryPictureOut(void) {
    IntroRisingPicture *picture;
    Vec2f pos;
    Vec2f center;
    f32 power;
    f32 shift;
    s32 timer;
    s32 y;
    s32 i;

    power = 1.0f;
    picture = opBoard_Picture;
    opBoard_DustObj->work[1] = 1;
    MBCameraPos2DGet(&center);
    HuAudFXPlay(1005);
    timer = 0;
    for (y = 96; y < 224; y += 2) {
        if (timer != 0) {
            timer--;
        } else {
            for (i = 0; i < 4; i++) {
                MBPlayerVibrateSet(i, 2);
            }
            timer = 15;
        }
        pos = center;
        if (power >= 0.0f) {
            shift = ((rand8() & 1) + 1) * power;
        } else {
            shift = -shift;
        }
        power = -power;
        pos.y += shift;
        MBCameraScrPosSet(pos.x, pos.y);
        espPosSet(picture->sprite[0], 160, y - shift);
        espPosSet(picture->sprite[1], 160, 196.0f - shift);
        HuPrcVSleep();
    }
    espPosSet(picture->sprite[0], 160, 224);
    espPosSet(picture->sprite[1], 160, 196);
    MBCameraPos2DSet(&center);
    opBoard_DustObj->work[0] = 1;
    HuAudFXPlay(1022);
    espKill(picture->sprite[0]);
    SprAnimKill(picture->anim[0]);
    HuMemMemoryFreePerm(opBoard_Picture);
    opBoard_Picture = NULL;
}
