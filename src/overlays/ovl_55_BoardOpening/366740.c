/*
 * The opening of Horror Land (board 2): figures, costumes, running scene, and how the picture of Bowser
 * comes and goes.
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

/* offsets of the two bats from the middle of the picture */
#define BAT_LEFT -72.0f
#define BAT_RIGHT 72.0f
#define BAT_TOP -60.0f
#define DROP_TIME 60.0f

/* sprites 0 and 1 are the bats, 2 is the picture */
typedef struct IntroPicture {
    /* 0x00 */ s16 anim[2];
    /* 0x04 */ s16 sprite[3];
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 scale;
    /* 0x18 */ Process *process;
} IntroPicture; // sizeof 0x1C

extern s32 *opBoard_HorrorMotionTbl[]; // motions of each character
extern s32 opBoard_HorrorGuideMotions[]; // motions of the guide
extern Vec opBoard_HorrorCameraPos[2]; // places of the camera
extern Vec opBoard_HorrorKoopaPos; // place of the Koopa Troopa
extern Vec opBoard_HorrorKoopaGoalPos; // where it walks
extern s32 opBoard_HorrorKoopaMotions[]; // its motions

void opBoard_PictureFlutter(void);
void opBoard_HorrorInit(void);
void opBoard_HorrorPlayer(s32 player);
void opBoard_HorrorTitle(void);
void opBoard_HorrorScene(void);
void opBoard_HorrorPictureIn(void);
void opBoard_HorrorPictureOut(void);

// Loads the figures of Horror Land.
void opBoard_HorrorInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj = MBModelCreate(gPlayers[i].character + 15, opBoard_HorrorMotionTbl[gPlayers[i].character]);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        MBModelDispOff(gPlayers[i].player_obj);
    }
    opBoard_GuideObj = MBModelFileCreate(0x80028, 13, 0.8f, 0.8f, opBoard_HorrorGuideMotions);
    MBModelDispOff(opBoard_GuideObj);
    opBoard_Run1GuideObj = MBModelFileCreate(0x80028, 13, 0.8f, 0.8f, opBoard_HorrorGuideMotions);
    MBGuideFaceCreate(opBoard_GuideObj, 2, 8, 0x80039);
    MBModelDispOff(opBoard_Run1GuideObj);
}

// Dresses a player for Horror Land.
void opBoard_HorrorPlayer(s32 player) {
    MBPlayerModelCreate(player, opBoard_HorrorMotionTbl[gPlayers[player].character], 2);
    gPlayers[player].flags |= 2;
    MBPlayerEyeMotionCreate(&gPlayers[player], 2, 0);
}

// The title of the board grows out of the middle of the screen.
void opBoard_HorrorTitle(void) {
    f32 scale;
    s32 i;

    Hu3DBackClearSet(1);
    Hu3DBGColorSet(255, 255, 255);
    opBoard_TitleSpr = InitEspriteSlot(espFileLoad(0xA0245), 0, 1);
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

// A Koopa Troopa walks along and looks round, then the background changes.
void opBoard_HorrorScene(void) {
    Vec target;
    Object *koopa;
    s32 count;
    s32 i;

    Hu3DBackClearSet(0);
    MBBackLoad(16);
    HuPrcSleep(3);
    MBCameraPos3DSet(opBoard_HorrorCameraPos);
    koopa = MBModelFileCreate(0x8008B, 13, 1.0f, 1.3f, opBoard_HorrorKoopaMotions);
    MBMotionSet(koopa, 0, 2);
    koopa->coords.x = opBoard_HorrorKoopaPos.x;
    koopa->coords.y = opBoard_HorrorKoopaPos.y;
    koopa->coords.z = opBoard_HorrorKoopaPos.z;
    MBVecDirGet(&koopa->coords, &opBoard_HorrorKoopaGoalPos, &koopa->rot);
    InitFadeIn(0, 16);
    for (i = 0; i < 26; i++) {
        MBModelMoveStepKeep(koopa, &opBoard_HorrorKoopaGoalPos, 1.0f);
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            return;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 30; i++) {
        MBModelMoveStepKeep(koopa, &opBoard_HorrorKoopaGoalPos, 1.0f);
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            return;
        }
        HuPrcVSleep();
    }
    target.x = opBoard_HorrorKoopaGoalPos.x;
    target.y = opBoard_HorrorKoopaGoalPos.y;
    target.z = opBoard_HorrorKoopaGoalPos.z + 200.0f;
    while (MBModelTurnStep(koopa, &target, 16.0f) == 0) {
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            return;
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(koopa, -1, 0, 4, 2);
    HuPrcSleep(15);
    MBMotionShiftSet(koopa, 2, 0, 4, 2);
    HuPrcSleep(45);
    WipeColorSet(255, 255, 255);
    InitFadeOut(13, 20);
    for (i = 0; i < 21; i++) {
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            return;
        }
        HuPrcVSleep();
    }
    MBBackKill();
    MBBackLoad(21);
    HuPrcSleep(3);
    MBCameraPos3DSet(opBoard_HorrorCameraPos);
    MBMotionSet(koopa, 1, 2);
    WipeColorSet(0, 0, 0);
    InitFadeIn(14, 16);
    for (i = 0; i < 61; i++) {
        if (opBoard_SkipObj->work[0] == 1) {
            MBModelKill(koopa);
            return;
        }
        HuPrcVSleep();
    }
    if (opBoard_SkipObj->work[0] != 0) {
        MBModelKill(koopa);
        return;
    }
    MBBackDecodeSlow();
    count = MBCameraPosMoveStart(&opBoard_HorrorCameraPos[0], &opBoard_HorrorCameraPos[1], 3.0f) + 20;
    for (i = 0; i < count; i++) {
        if (opBoard_SkipObj->work[0] == 1) {
            break;
        }
        HuPrcVSleep();
    }
    MBModelKill(koopa);
}

// Two bats bring the picture of Bowser from the top while it grows.
void opBoard_HorrorPictureIn(void) {
    IntroPicture *picture;
    f32 angle;
    s32 i;
    s32 j;

    picture = opBoard_Picture = HuMemMemoryAllocPerm(sizeof(IntroPicture));
    picture->anim[1] = espFileLoad(0xA01B5);
    picture->anim[0] = espFileLoad(0xA01B6);
    picture->sprite[0] = InitEspriteSlot(picture->anim[0], 0, 2);
    picture->sprite[1] = InitEspriteSlot(picture->anim[0], 0, 2);
    picture->sprite[2] = InitEspriteSlot(picture->anim[1], 0, 1);
    for (i = 0; i < 3; i++) {
        espAttrSet(picture->sprite[i], 0x4000);
        espPriSet(picture->sprite[i], i * 10 + 0x1000);
        // original bug: scale is only set below
        espScaleSet(picture->sprite[i], picture->scale, picture->scale);
    }
    espAttrSet(picture->sprite[0], 1);
    picture->x = 160.0f;
    picture->y = -20.0f;
    picture->scale = 0.0f;
    espPosSet(picture->sprite[2], picture->x, picture->y);
    espPosSet(picture->sprite[0], picture->scale * BAT_LEFT + picture->x, picture->scale * BAT_TOP + picture->y);
    espPosSet(picture->sprite[1], picture->scale * BAT_RIGHT + picture->x, picture->scale * BAT_TOP + picture->y);
    picture->process = omAddPrcObj(opBoard_PictureFlutter, 0x4FFF, 0x2000, 0);
    picture->process->user_data = picture;
    angle = 0.0f;
    HuAudFXPlay(990);
    for (i = 0; i < DROP_TIME; i++) {
        picture->scale += 1.0f / DROP_TIME;
        angle += 6.0f;
        picture->x = sindf(angle) * 50.0f + 160.0f;
        picture->y += 130.0f / DROP_TIME;
        for (j = 0; j < 3; j++) {
            espScaleSet(picture->sprite[j], picture->scale, picture->scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBPlayerVibrateSet(i, 1);
    }
    HuAudFXPlay(991);
}

// The picture fades out and the bats fly away.
void opBoard_HorrorPictureOut(void) {
    IntroPicture *picture;
    f32 alpha;
    f32 leftX;
    f32 leftY;
    f32 rightX;
    f32 rightY;
    f32 speedX;
    f32 speedY;
    f32 angle;
    s32 i;

    picture = opBoard_Picture;
    alpha = 255.0f;
    for (i = 0; i < 30; i++) {
        alpha -= 8.0f;
        espTPLvlSet(picture->sprite[2], alpha);
        HuPrcVSleep();
    }
    espKill(picture->sprite[2]);
    omDelPrcObj(picture->process);
    espAttrSet(picture->sprite[1], 1);
    espAttrReset(picture->sprite[0], 1);
    speedX = 1.5f;
    speedY = -1.5f;
    leftX = picture->x + BAT_LEFT;
    rightX = picture->x + BAT_RIGHT;
    rightY = leftY = picture->y + BAT_TOP;
    angle = 0.0f;
    HuAudFXPlay(992);
    for (i = 0; i < 40; i++) {
        leftX -= speedX;
        rightX += speedX;
        leftY += speedY + sindf(angle) * 5.0f;
        rightY += speedY + sindf(angle) * 5.0f;
        angle += 16.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        espPosSet(picture->sprite[0], leftX, leftY);
        espPosSet(picture->sprite[1], rightX, rightY);
        HuPrcVSleep();
    }
    espKill(picture->sprite[0]);
    espKill(picture->sprite[1]);
    SprAnimKill(picture->anim[1]);
    SprAnimKill(picture->anim[0]);
    HuMemMemoryFreePerm(opBoard_Picture);
    opBoard_Picture = NULL;
}

// Lets the picture bob, with the bats beside it.
void opBoard_PictureFlutter(void) {
    IntroPicture *picture;
    s16 time;

    time = -2;
    picture = HuPrcCurrentGet()->user_data;
    while (TRUE) {
        if (time < 10) {
            picture->y -= 0.5f;
        } else {
            picture->y += 0.5f;
        }
        time++;
        if (time >= 20) {
            time = 0;
        }
        espPosSet(picture->sprite[2], picture->x, picture->y);
        espPosSet(picture->sprite[0], picture->scale * BAT_LEFT + picture->x, picture->scale * BAT_TOP + picture->y);
        espPosSet(picture->sprite[1], picture->scale * BAT_RIGHT + picture->x, picture->scale * BAT_TOP + picture->y);
        HuPrcVSleep();
    }
}
