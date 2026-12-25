/*
 * The opening of Pirate Land (board 1): figures, costumes, running scene, and how the picture of Bowser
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
#include "game/effect.h"
#include "libfuncs.h"

#define PICTURE_PIECE_MAX 5
#define KOOPA_SPEED -1.0f

/* sprite 0 is the picture, 1 the rope, 2 to 6 the pieces of the picture and 7 the cannonball */
typedef struct IntroPicture {
    /* 0x00 */ s16 anim[8];
    /* 0x10 */ s16 sprite[8];
    /* 0x20 */ char unk20[0x20];
} IntroPicture; // sizeof 0x40

typedef struct IntroPiecePos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} IntroPiecePos; // sizeof 0x8

typedef struct SmokeWork {
    /* 0x00 */ f32 alpha;
    /* 0x04 */ f32 scaleStep;
    /* 0x08 */ f32 alphaStep;
    /* 0x0C */ Object *obj;
    /* 0x10 */ u16 autoDelete; // delete the object at the end
} SmokeWork;

extern s32 *opBoard_PirateMotionTbl[]; // motions of each character
extern s32 opBoard_PirateGuideMotions[]; // motions of the guide
extern Vec opBoard_PirateCameraPos[2]; // places of the camera
extern s32 opBoard_PirateKoopaMotions[]; // its motions
extern Vec opBoard_PirateBallPos; // where the cannonball starts
extern Vec opBoard_PirateKoopaOutPos; // where the Koopa Troopa is thrown
extern IntroPiecePos opBoard_PiratePiecePos[PICTURE_PIECE_MAX]; // places of the pieces of the picture
extern f32 opBoard_PiratePieceAngle[8]; // where each piece flies

void opBoard_PictureSwing(IntroPicture *picture, f32 angle);
omObjData *opBoard_SmokeCreate(Vec *pos, f32 scaleStep, f32 alphaStep, u16 autoDelete);
void opBoard_SmokeMain(omObjData *self);
void opBoard_PirateInit(void);
void opBoard_PiratePlayer(s32 player);
void opBoard_PirateTitle(void);
void opBoard_PirateScene(void);
void opBoard_PiratePictureIn(void);
void opBoard_PiratePictureOut(void);

// Loads the figures of Pirate Land.
void opBoard_PirateInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj = MBModelCreate(gPlayers[i].character + 15, opBoard_PirateMotionTbl[gPlayers[i].character]);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        MBModelDispOff(gPlayers[i].player_obj);
    }
    opBoard_GuideObj = MBModelFileCreate(0x80016, 13, 0.8f, 0.8f, opBoard_PirateGuideMotions);
    MBModelDispOff(opBoard_GuideObj);
    opBoard_Run1GuideObj = MBModelFileCreate(0x80016, 13, 0.8f, 0.8f, opBoard_PirateGuideMotions);
    MBGuideFaceCreate(opBoard_GuideObj, 2, 8, 0x80039);
    MBModelDispOff(opBoard_Run1GuideObj);
}

// Dresses a player for Pirate Land.
void opBoard_PiratePlayer(s32 player) {
    MBPlayerModelCreate(player, opBoard_PirateMotionTbl[gPlayers[player].character], 2);
    gPlayers[player].flags |= 2;
    MBPlayerEyeMotionCreate(&gPlayers[player], 2, 0);
}

// The title of the board grows out of the middle of the screen.
void opBoard_PirateTitle(void) {
    f32 scale;
    s32 i;

    Hu3DBackClearSet(1);
    Hu3DBGColorSet(255, 255, 255);
    opBoard_TitleSpr = InitEspriteSlot(espFileLoad(0xA01A6), 0, 1);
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

// A Koopa Troopa walks along and is hit by a cannonball.
void opBoard_PirateScene(void) {
    Vec target;
    Vec pos;
    Object *ball;
    Object *koopa;
    f32 x;
    f32 z;
    f32 angle;
    u16 time;
    s32 effect;
    s32 hit;
    s32 count;
    s32 i;

    ball = NULL;
    time = 0;
    Hu3DBackClearSet(0);
    MBBackLoad(10);
    HuPrcSleep(3);
    MBCameraPos3DSet(opBoard_PirateCameraPos);
    hit = FALSE;
    MBEffSlotInit();
    effect = MBEffSlotCreate(0xA015F, 4);
    koopa = MBModelFileCreate(0x8008B, 13, 1.0f, 1.3f, opBoard_PirateKoopaMotions);
    MBMotionSet(koopa, 0, 2);
    x = 22.0f;
    z = -120.0f;
    koopa->coords.x = x;
    koopa->coords.y = 0.0f;
    koopa->coords.z = z;
    target.x = x - 100.0f;
    target.y = 0.0f;
    target.z = z;
    MBVecDirGet(&koopa->coords, &target, &koopa->rot);
    angle = koopa->omObj1->rot.y;
    InitFadeIn(0, 16);
    for (i = 0; i < 66; i++) {
        time++;
        if (time == 26) {
            pos.x = -18.0f;
            pos.y = 0.0f;
            pos.z = -130.0f;
            opBoard_SmokeCreate(&opBoard_PirateBallPos, 0.3f, 12.0f, 1);
            ball = MBModelCreate(127, NULL);
            HuVecCopy3F(&ball->coords, &opBoard_PirateBallPos);
            MBPlayerPosMoveCreate(&ball->coords, &pos, &ball->coords, 10);
            ball->velocity.y = 10.0f;
            ball->velocity.z = -1.3f;
        }
        if (time == 36) {
            MBModelKill(ball);
            ball = NULL;
            MBEffSlotStart(effect, pos.x, pos.y, pos.z, 4);
            hit = TRUE;
        }
        koopa->flags |= 1;
        if (hit == TRUE) {
            angle += 40.0f;
            if (angle >= 360.0f) {
                angle -= 360.0f;
            }
            HuMtxRotXYZF(HmfModelData[koopa->omObj1->model[0]].mtx, 0.0f, angle, 0.0f);
            koopa->omObj1->rot.x = 20.0f;
            koopa->omObj1->rot.z = 20.0f;
            MBModelMoveStep(koopa, &opBoard_PirateKoopaOutPos, 7.0f);
        } else {
            x += KOOPA_SPEED;
            koopa->coords.x = x;
            koopa->coords.y = 0.0f;
            koopa->coords.z = z;
        }
        if (opBoard_SkipObj->work[0] == 1) {
            break;
        }
        HuPrcVSleep();
    }
    if (ball != NULL) {
        MBModelKill(ball);
    }
    if (opBoard_SkipObj->work[0] == 0) {
        MBBackDecodeSlow();
        count = MBCameraPosMoveStart(&opBoard_PirateCameraPos[0], &opBoard_PirateCameraPos[1], 3.0f) + 20;
        for (i = 0; i < count; i++) {
            if (hit == TRUE) {
                angle += 40.0f;
                if (angle >= 360.0f) {
                    angle -= 360.0f;
                }
                HuMtxRotXYZF(HmfModelData[koopa->omObj1->model[0]].mtx, 0.0f, angle, 0.0f);
                koopa->omObj1->rot.x = 20.0f;
                koopa->omObj1->rot.z = 20.0f;
                MBModelMoveStep(koopa, &opBoard_PirateKoopaOutPos, 7.0f);
            } else {
                x += KOOPA_SPEED;
                koopa->coords.x = x;
                koopa->coords.y = 0.0f;
                koopa->coords.z = z;
            }
            if (opBoard_SkipObj->work[0] == 1) {
                break;
            }
            HuPrcVSleep();
        }
    }
    MBEffSlotKill(effect);
    HmfSprClose();
    MBModelKill(koopa);
}

// The picture of Bowser swings in on a rope until it hangs still.
void opBoard_PiratePictureIn(void) {
    IntroPicture *picture;
    f32 speed;
    f32 angle;
    s32 i;

    picture = opBoard_Picture = HuMemMemoryAllocPerm(sizeof(IntroPicture));
    picture->anim[0] = espFileLoad(0xA01AD);
    picture->anim[1] = espFileLoad(0xA01AE);
    picture->anim[2] = espFileLoad(0xA01AF);
    picture->anim[3] = espFileLoad(0xA01B0);
    picture->anim[4] = espFileLoad(0xA01B1);
    picture->anim[5] = espFileLoad(0xA01B2);
    picture->anim[6] = espFileLoad(0xA01B3);
    picture->anim[7] = espFileLoad(0xA01B4);
    for (i = 0; i < 8; i++) {
        picture->sprite[i] = InitEspriteSlot(picture->anim[i], 0, 1);
        espAttrSet(picture->sprite[i], 0x4000);
        espPriSet(picture->sprite[i], 0x2000);
    }
    for (i = 2; i < 7; i++) {
        espDispOff(picture->sprite[i]);
    }
    espDispOff(picture->sprite[7]);
    espPriSet(picture->sprite[1], 0x3000);
    espPriSet(picture->sprite[7], 0x1000);
    speed = 0.0f;
    angle = -100.0f;
    HuAudFXPlay(952);
    while (TRUE) {
        opBoard_PictureSwing(picture, angle);
        speed -= sindf(angle);
        angle += speed;
        if (angle < 0.0f && speed < 0.0f) {
            speed += 0.4f;
        }
        if (angle > 0.0f && speed > 0.0f) {
            speed -= 0.4f;
        }
        if (fabs(angle) < 2.0 && fabs(speed) < 1.0) {
            break;
        }
        HuPrcVSleep();
    }
    opBoard_PictureSwing(picture, 0.0f);
}

// Places the swinging picture and its rope.
void opBoard_PictureSwing(IntroPicture *picture, f32 angle) {
    f32 x;
    f32 y;

    x = sindf(angle) * 76.0f + sindf(angle) * 32.0f + 160.0f;
    y = cosdf(angle) * 76.0f + cosdf(angle) * 32.0f;
    espPosSet(picture->sprite[0], x, y);
    x -= sindf(angle) * 32.0f;
    y = y - 76.0f - cosdf(angle) * 32.0f;
    espPosSet(picture->sprite[1], x, y);
    espZRotSet(picture->sprite[1], angle);
}

// A cannonball hits the picture and its pieces fly apart.
void opBoard_PiratePictureOut(void) {
    IntroPicture *picture;
    f32 scale;
    s16 x;
    s16 y;
    s32 i;
    s32 j;

    picture = opBoard_Picture;
    scale = 3.0f;
    x = 160;
    y = -60;
    espDispOn(picture->sprite[7]);
    for (i = 0; i < 7; i++) {
        espPosSet(picture->sprite[7], x, y);
        espScaleSet(picture->sprite[7], scale, scale);
        y += 24;
        scale -= 2.0f / 7.0f;
        HuPrcVSleep();
    }
    espDispOff(picture->sprite[1]);
    espDispOff(picture->sprite[0]);
    espDispOff(picture->sprite[7]);
    for (i = 0; i < 4; i++) {
        MBPlayerVibrateSet(i, 2);
    }
    scale = 1.0f;
    for (i = 0; i < PICTURE_PIECE_MAX; i++) {
        espDispOn(picture->sprite[i + 2]);
        espPosSet(picture->sprite[i + 2], opBoard_PiratePiecePos[i].x, opBoard_PiratePiecePos[i].y);
        espScaleSet(picture->sprite[i + 2], scale, scale);
    }
    HuAudFXPlay(938);
    for (i = 0; i < 15; i++) {
        for (j = 0; j < PICTURE_PIECE_MAX; j++) {
            opBoard_PiratePiecePos[j].x += cosdf(opBoard_PiratePieceAngle[j]) * 18.0f;
            opBoard_PiratePiecePos[j].y -= sindf(opBoard_PiratePieceAngle[j]) * 18.0f;
            espPosSet(picture->sprite[j + 2], opBoard_PiratePiecePos[j].x, opBoard_PiratePiecePos[j].y);
            espScaleSet(picture->sprite[j + 2], scale, scale);
            if (i == 2) {
                espAttrReset(picture->sprite[j + 2], 0x4000);
            }
        }
        scale += 0.2f;
        HuPrcVSleep();
    }
    for (i = 0; i < 8; i++) {
        espKill(picture->sprite[i]);
        SprAnimKill(picture->anim[i]);
    }
    HuMemMemoryFreePerm(opBoard_Picture);
    opBoard_Picture = NULL;
}

// Creates a puff of smoke that grows and fades.
omObjData *opBoard_SmokeCreate(Vec *pos, f32 scaleStep, f32 alphaStep, u16 autoDelete) {
    omObjData *self = omAddObj(500, 0, 0, -1, opBoard_SmokeMain);
    SmokeWork *work = self->data = HuMemAllocTag(sizeof(SmokeWork), OM_OBJ_TAG);
    Object *obj;

    work->alpha = 255.0f;
    work->scaleStep = scaleStep;
    work->alphaStep = alphaStep;
    obj = MBModelFileCreate(0xA015C, 0, 1.0f, 0.0f, NULL);
    obj->coords.x = pos->x;
    obj->coords.y = pos->y;
    obj->coords.z = pos->z;
    Hu3DModelColorChangeInit(obj->omObj1->model[0]);
    Hu3DModelTPLvlSet(obj->omObj1->model[0], 0xFF);
    work->obj = obj;
    work->autoDelete = autoDelete;
    return self;
}

// Lets the smoke grow and fade.
void opBoard_SmokeMain(omObjData *self) {
    SmokeWork *work = self->data;
    Object *obj = work->obj;
    f32 scale = obj->scale.z + work->scaleStep;

    obj->scale.z = scale;
    obj->scale.y = scale;
    obj->scale.x = scale;
    work->alpha -= work->alphaStep;
    if (work->alpha < 0.0f) {
        work->alpha = 0.0f;
        if (work->autoDelete != 0) {
            MBModelKill(work->obj);
            omDelObj(self);
            return;
        }
        omSetStatBit(self, OM_STAT_NO_FUNC);
    }
    Hu3DModelTPLvlSet(obj->omObj1->model[0], work->alpha);
}
