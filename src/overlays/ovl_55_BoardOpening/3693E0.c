/*
 * The opening of Bowser Land (board 5): figures, costumes, running scene, and how the picture of Bowser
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

/* the Koopa Troopa, five random followers and Baby Bowser */
#define CROWD_MAX 7
#define FOLLOWER_MAX 6
#define VEC_SET(v, vx, vy, vz) \
    (v).x = vx; \
    (v).y = vy; \
    (v).z = (vz)
/* sprites 0 and 1 are the heads that hold the picture, 2 and 3 their chains, 4 to 23 the sparks */
#define SPARK_MAX 20
#define PICTURE_ROLLER 24
#define PICTURE_SHEET 25
#define PICTURE_SPRITE_MAX 26

typedef struct IntroCrowd {
    /* 0x00 */ Object *obj[8];
    /* 0x20 */ s16 order[8];
    /* 0x30 */ s16 pool[8];
} IntroCrowd; // sizeof 0x40

typedef struct IntroPicture {
    /* 0x00 */ s16 anim[8];
    /* 0x10 */ s16 sprite[PICTURE_SPRITE_MAX];
} IntroPicture; // sizeof 0x44

extern s32 *opBoard_BowserMotionTbl[]; // motions of each character
extern s32 opBoard_BowserBabyMotions[]; // motions of Baby Bowser, also of the one in the crowd
extern s32 opBoard_BowserMotions[]; // motions of Bowser
extern Vec opBoard_BowserCameraPos[2]; // places of the camera
extern Vec opBoard_BowserCrowdPos; // place of the Koopa Troopa, the first of the crowd
extern Vec opBoard_BowserCrowdGoalPos; // where it walks
extern s32 opBoard_BowserKoopaMotions[]; // motions of the Koopa Troopa
extern s32 opBoard_BowserCrowdDist[CROWD_MAX]; // distance of the others to the Koopa Troopa
extern s32 opBoard_BowserCrowdObjNo[FOLLOWER_MAX]; // models for the crowd

void opBoard_SparkCreate(s16 sprite, f32 x, f32 y, f32 speed);
void opBoard_SparkMain(omObjData *obj);
void opBoard_BowserInit(void);
void opBoard_BowserPlayer(s32 player);
void opBoard_BowserTitle(void);
void opBoard_BowserScene(void);
void opBoard_BowserPictureIn(void);
void opBoard_BowserPictureOut(void);

// Loads the figures of Bowser Land.
void opBoard_BowserInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj = MBModelCreate(gPlayers[i].character + 15, opBoard_BowserMotionTbl[gPlayers[i].character]);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        MBModelDispOff(gPlayers[i].player_obj);
    }
    opBoard_GuideObj = MBModelCreate(123, opBoard_BowserBabyMotions);
    MBModelDispOff(opBoard_GuideObj);
    opBoard_Run1GuideObj = MBModelFileCreate(0x80049, 13, 0.7f, 1.4f, opBoard_BowserMotions);
    MBModelDispOff(opBoard_Run1GuideObj);
}

// Dresses a player for Bowser Land.
void opBoard_BowserPlayer(s32 player) {
    MBPlayerModelCreate(player, opBoard_BowserMotionTbl[gPlayers[player].character], 2);
    gPlayers[player].flags |= 2;
    MBPlayerEyeMotionCreate(&gPlayers[player], 2, 0);
}

// The title of the board grows out of the middle of the screen.
void opBoard_BowserTitle(void) {
    f32 scale;
    s32 i;

    Hu3DBackClearSet(1);
    Hu3DBGColorSet(255, 255, 255);
    opBoard_TitleSpr = InitEspriteSlot(espFileLoad(0xA0223), 0, 1);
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

// A Koopa Troopa walks in front of a crowd with Baby Bowser at the end, sees it and walks faster.
// GOTO-REVIEW: the player can skip out of every loop, and every skip jumps to the one cleanup loop at the end. Tried: the cleanup loop and a
// return at every skip. The compiler does not merge the loops, so the function becomes longer.
// Also tried: the scene as an inline function that returns at a skip. The objects are then read through a pointer in a register.
void opBoard_BowserScene(void) {
    IntroCrowd crowd;
    s32 num;
    s32 i;
    s32 j;

    Hu3DBackClearSet(0);
    MBBackLoad(37);
    HuPrcSleep(3);
    MBCameraPos3DSet(opBoard_BowserCameraPos);
    for (i = 0; i < FOLLOWER_MAX; i++) {
        crowd.pool[i] = i;
    }
    for (j = 0; j < FOLLOWER_MAX - 1;) {
        num = rand8() % FOLLOWER_MAX;
        if (crowd.pool[num] != -1) {
            crowd.order[j] = crowd.pool[num];
            crowd.pool[num] = -1;
            j++;
        }
    }
    crowd.obj[0] = MBModelFileCreate(0x8008B, 13, 1.0f, 1.3f, opBoard_BowserKoopaMotions);
    MBMotionSet(crowd.obj[0], 0, 2);
    crowd.obj[0]->coords.x = opBoard_BowserCrowdPos.x;
    crowd.obj[0]->coords.y = opBoard_BowserCrowdPos.y;
    crowd.obj[0]->coords.z = opBoard_BowserCrowdPos.z;
    MBVecDirGet(&crowd.obj[0]->coords, &opBoard_BowserCrowdGoalPos, &crowd.obj[0]->rot);
    for (i = 1; i < CROWD_MAX - 1; i++) {
        crowd.obj[i] = MBModelCreate(opBoard_BowserCrowdObjNo[crowd.order[i - 1]], NULL);
        MBModelTempAllocFree(crowd.obj[i]);
    }
    crowd.obj[6] = MBModelCreate(123, opBoard_BowserBabyMotions);
    MBMotionSet(crowd.obj[6], 1, 2);
    for (i = 1; i < CROWD_MAX; i++) {
        crowd.obj[i]->coords.x = crowd.obj[0]->coords.x;
        crowd.obj[i]->coords.y = crowd.obj[0]->coords.y;
        crowd.obj[i]->coords.z = crowd.obj[0]->coords.z - opBoard_BowserCrowdDist[i] + -50.0f;
    }
    InitFadeIn(0, 16);
    for (i = 0; i < 36; i++) {
        VEC_SET(crowd.obj[0]->coords, crowd.obj[0]->coords.x, crowd.obj[0]->coords.y, crowd.obj[0]->coords.z + 0.5f);
        for (j = 0; j < CROWD_MAX; j++) {
            VEC_SET(crowd.obj[j]->coords, crowd.obj[j]->coords.x, crowd.obj[j]->coords.y, crowd.obj[j]->coords.z + 1.25f);
        }
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    while (MBModelTurnStep(crowd.obj[0], &crowd.obj[1]->coords, 15.0f) == 0) {
        for (j = 1; j < CROWD_MAX; j++) {
            VEC_SET(crowd.obj[j]->coords, crowd.obj[j]->coords.x, crowd.obj[j]->coords.y, crowd.obj[j]->coords.z + 1.25f);
        }
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(crowd.obj[0], -1, 0, 4, 2);
    for (i = 0; i < 30; i++) {
        for (j = 1; j < CROWD_MAX; j++) {
            VEC_SET(crowd.obj[j]->coords, crowd.obj[j]->coords.x, crowd.obj[j]->coords.y, crowd.obj[j]->coords.z + 1.25f);
        }
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(crowd.obj[0], 1, 0, 4, 2);
    while (MBModelTurnStep(crowd.obj[0], &opBoard_BowserCrowdGoalPos, 15.0f) == 0) {
        for (j = 1; j < CROWD_MAX; j++) {
            VEC_SET(crowd.obj[j]->coords, crowd.obj[j]->coords.x, crowd.obj[j]->coords.y, crowd.obj[j]->coords.z + 1.25f);
        }
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 30; i++) {
        for (j = 0; j < CROWD_MAX; j++) {
            VEC_SET(crowd.obj[j]->coords, crowd.obj[j]->coords.x, crowd.obj[j]->coords.y, crowd.obj[j]->coords.z + 1.25f);
        }
        if (opBoard_SkipObj->work[0] == 1) {
            goto end;
        }
        HuPrcVSleep();
    }
    if (opBoard_SkipObj->work[0] == 0) {
        MBBackDecodeSlow();
        num = MBCameraPosMoveStart(&opBoard_BowserCameraPos[0], &opBoard_BowserCameraPos[1], 2.5f) + 20;
        for (i = 0; i < num; i++) {
            for (j = 0; j < CROWD_MAX; j++) {
                VEC_SET(crowd.obj[j]->coords, crowd.obj[j]->coords.x, crowd.obj[j]->coords.y, crowd.obj[j]->coords.z + 1.0f);
            }
            if (opBoard_SkipObj->work[0] == 1) {
                break;
            }
            HuPrcVSleep();
        }
    }
end:
    for (i = 0; i < CROWD_MAX; i++) {
        MBModelKill(crowd.obj[i]);
    }
}

// Two Bowser heads on chains open with sparks and the picture of Bowser unrolls between them.
void opBoard_BowserPictureIn(void) {
    IntroPicture *picture;
    f32 rightAngle;
    f32 leftAngle;
    f32 width;
    f32 height;
    f32 step;
    s32 left; /* of the row of sparks */
    s32 no;
    s32 i;

    picture = opBoard_Picture = HuMemMemoryAllocPerm(sizeof(IntroPicture));
    picture->anim[0] = espFileLoad(0xA01BD);
    picture->anim[1] = espFileLoad(0xA01BE);
    picture->anim[2] = espFileLoad(0xA01BF);
    picture->anim[3] = espFileLoad(0xA01BC);
    picture->anim[4] = espFileLoad(0xA01C0);
    picture->anim[5] = espFileLoad(0xA01C1);
    picture->anim[6] = espFileLoad(0xA01C2);
    picture->anim[7] = espFileLoad(0xA01C3);
    picture->sprite[0] = InitEspriteSlot(picture->anim[0], 0, 1);
    picture->sprite[1] = InitEspriteSlot(picture->anim[1], 0, 1);
    picture->sprite[2] = InitEspriteSlot(picture->anim[2], 0, 1);
    picture->sprite[3] = InitEspriteSlot(picture->anim[2], 0, 1);
    picture->sprite[PICTURE_ROLLER] = InitEspriteSlot(picture->anim[4], 0, 1);
    picture->sprite[PICTURE_SHEET] = InitEspriteSlot(picture->anim[3], 0, 1);
    for (i = 0; i < SPARK_MAX; i++) {
        no = i % 3 + 5;
        picture->sprite[i + 4] = InitEspriteSlot(picture->anim[no], 0, 2);
        espDispOff(picture->sprite[i + 4]);
    }
    for (i = 0; i < PICTURE_SPRITE_MAX; i++) {
        espAttrSet(picture->sprite[i], 0x4008);
        espPriSet(picture->sprite[i], i * 10 + 0x1000);
    }
    espDispOff(picture->sprite[PICTURE_SHEET]);
    espDispOff(picture->sprite[PICTURE_ROLLER]);
    espAttrSet(picture->sprite[3], 1);
    for (i = 100; i >= 0; i -= 10) {
        espPosSet(picture->sprite[0], 132, 30 - i);
        espPosSet(picture->sprite[1], 187, 30 - i);
        espPosSet(picture->sprite[2], 135, 10 - i);
        espPosSet(picture->sprite[3], 184, 10 - i);
        HuPrcVSleep();
    }
    rightAngle = 0.0f;
    leftAngle = 0.0f;
    width = 0.6f;
    height = 0.0f;
    espDispOn(picture->sprite[PICTURE_SHEET]);
    espPosSet(picture->sprite[PICTURE_SHEET], 160, 50);
    espDispOn(picture->sprite[PICTURE_ROLLER]);
    espPosSet(picture->sprite[PICTURE_ROLLER], 160, 50);
    espScaleSet(picture->sprite[PICTURE_ROLLER], width, 1.0f);
    espScaleSet(picture->sprite[PICTURE_SHEET], width, height);
    for (i = 0; i < SPARK_MAX; i++) {
        left = 118;
        opBoard_SparkCreate(picture->sprite[i + 4], i * 4 + ((rand8() % 3) + left), (rand8() % 41) + 30, (rand8() % 20) + 20.0f);
    }
    HuAudFXPlay(1034);
    for (i = 0; i < 4; i++) {
        MBPlayerVibrateSet(i, 2);
    }
    for (i = 0; i < 8; i++) {
        leftAngle -= 8.0f;
        rightAngle += 8.0f;
        espZRotSet(picture->sprite[0], leftAngle);
        espZRotSet(picture->sprite[1], rightAngle);
        width += 0.05f;
        espScaleSet(picture->sprite[PICTURE_ROLLER], width, 1.0f);
        espScaleSet(picture->sprite[PICTURE_SHEET], width, height);
        HuPrcVSleep();
    }
    step = 0.2f;
    for (i = 0; i < 5; i++) {
        height += step;
        espScaleSet(picture->sprite[PICTURE_SHEET], 1.0f, height);
        espPosSet(picture->sprite[PICTURE_ROLLER], 160, height * 104.0f + 50.0f);
        HuPrcVSleep();
    }
}

// Removes the picture.
void opBoard_BowserPictureOut(void) {
    IntroPicture *picture;
    s32 i;

    if (opBoard_Picture != NULL) {
        picture = opBoard_Picture;
        for (i = 0; i < PICTURE_SPRITE_MAX; i++) {
            espKill(picture->sprite[i]);
        }
        for (i = 0; i < 8; i++) {
            SprAnimKill(picture->anim[i]);
        }
        HuMemMemoryFreePerm(opBoard_Picture);
        opBoard_Picture = NULL;
    }
}

// Creates a spark that falls down. trans.z is its speed.
void opBoard_SparkCreate(s16 sprite, f32 x, f32 y, f32 speed) {
    omObjData *obj;

    obj = omAddObj(500, 0, 0, -1, opBoard_SparkMain);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = speed / 10.0f;
    obj->signals = sprite;
    espPosSet(sprite, x, y);
    espDispOn(sprite);
}

// Moves the spark.
void opBoard_SparkMain(omObjData *obj) {
    s16 sprite = obj->signals;

    obj->trans.y += obj->trans.z;
    espPosSet(sprite, obj->trans.x, obj->trans.y);
    if (obj->trans.y >= 180.0f) {
        espDispOff(sprite);
        omDelObj(obj);
    }
}
