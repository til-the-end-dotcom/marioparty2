/*
 * The opening of Western Land (board 0): figures, costumes, running scene, and how the picture of Bowser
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

/* the rear model follows the front one at this distance */
#define BACK_OFFSET -23.0f

typedef struct IntroPicture {
    /* 0x00 */ s16 sprite[2];
    /* 0x04 */ s16 anim[2];
    /* 0x08 */ s16 pos[2][2];
} IntroPicture; // sizeof 0x10

/* a tumbleweed */
typedef struct IntroWeed {
    /* 0x00 */ Object *obj;
    /* 0x04 */ IntroPath *path;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 rate;
    /* 0x10 */ f32 velocity;
    /* 0x14 */ f32 gravity;
    /* 0x18 */ u16 delay;
} IntroWeed; // sizeof 0x1C

typedef struct IntroWeeds {
    /* 0x00 */ IntroWeed *work[2];
    /* 0x08 */ omObjData *task[2];
    /* 0x10 */ Object *obj[2];
} IntroWeeds; // sizeof 0x18

typedef struct IntroCorners {
    /* 0x00 */ f32 x[4];
    /* 0x10 */ f32 y[4];
    /* 0x20 */ f32 bottom[4];
} IntroCorners; // sizeof 0x30

extern s32 *opBoard_WesternMotionTbl[]; // motions of each character
extern s32 opBoard_WesternGuideMotions[]; // motions of the guide
extern Vec opBoard_WesternCameraPos[2]; // places of the camera
extern s32 opBoard_WesternKoopaMotions[]; // its motions
extern IntroPath opBoard_WesternWeedPath[2]; // ways of the tumbleweeds

void opBoard_WeedMain(omObjData *task);
f32 opBoard_PictureLift(s16 anim, f32 angle, s16 y, s32 floor);
void opBoard_WesternInit(void);
void opBoard_WesternPlayer(s32 player);
void opBoard_WesternTitle(void);
void opBoard_WesternScene(void);
void opBoard_WesternPictureIn(void);
void opBoard_WesternPictureOut(void);

// Loads the figures of Western Land.
void opBoard_WesternInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj = MBModelCreate(gPlayers[i].character + 15, opBoard_WesternMotionTbl[gPlayers[i].character]);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        MBModelDispOff(gPlayers[i].player_obj);
    }
    opBoard_GuideObj = MBModelFileCreate(0x8000E, 13, 0.8f, 0.8f, opBoard_WesternGuideMotions);
    MBModelDispOff(opBoard_GuideObj);
    opBoard_Run1GuideObj = MBModelFileCreate(0x8000E, 13, 0.8f, 0.8f, opBoard_WesternGuideMotions);
    MBGuideFaceCreate(opBoard_GuideObj, 2, 8, 0x80039);
    MBModelDispOff(opBoard_Run1GuideObj);
}

// Dresses a player for Western Land.
void opBoard_WesternPlayer(s32 player) {
    MBPlayerModelCreate(player, opBoard_WesternMotionTbl[gPlayers[player].character], 2);
    gPlayers[player].flags |= 2;
    MBPlayerEyeMotionCreate(&gPlayers[player], 2, 0);
}

// The title of the board grows out of the middle of the screen.
void opBoard_WesternTitle(void) {
    f32 scale;
    s32 i;

    Hu3DBackClearSet(1);
    Hu3DBGColorSet(255, 255, 255);
    opBoard_TitleSpr = InitEspriteSlot(espFileLoad(0xA0196), 0, 1);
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

// A Koopa Troopa rides past on a train.
void opBoard_WesternScene(void) {
    Vec target;
    Object *front;
    Object *back;
    Object *koopa;
    f32 x;
    f32 z;
    f32 koopaX;
    f32 koopaY;
    f32 koopaZ;
    s32 count;
    s32 i;

    Hu3DBackClearSet(0);
    MBBackLoad(2);
    HuPrcSleep(3);
    MBCameraPos3DSet(opBoard_WesternCameraPos);
    front = MBModelCreate(116, NULL);
    MBModelTempAllocFree(front);
    back = MBModelCreate(117, NULL);
    MBModelTempAllocFree(back);
    x = -98.0f;
    z = -162.0f;
    front->coords.x = x;
    front->coords.y = 0.0f;
    front->coords.z = z;
    target.x = x + 100.0f;
    target.y = 0.0f;
    target.z = z;
    MBVecDirGet(&front->coords, &target, &front->rot);
    back->coords.x = x + BACK_OFFSET;
    back->coords.y = 0.0f;
    back->coords.z = z;
    // original bug: this should be the direction of the back model
    MBVecDirGet(&back->coords, &target, &front->rot);
    koopa = MBModelFileCreate(0x8008B, 13, 1.0f, 1.3f, opBoard_WesternKoopaMotions);
    MBMotionSet(koopa, 0, 2);
    koopaX = back->coords.x;
    koopaY = back->coords.y + 10.0f;
    koopaZ = back->coords.z;
    koopa->coords.x = koopaX;
    koopa->coords.y = koopaY;
    koopa->coords.z = koopaZ;
    target.x = koopaX + 100.0f;
    target.y = 0.0f;
    target.z = koopaZ;
    MBVecDirGet(&koopa->coords, &target, &koopa->rot);
    InitFadeIn(0, 16);
    for (i = 0; i < 46; i++) {
        x += 1.5f;
        koopaX += 1.5f;
        front->coords.x = x;
        front->coords.y = 0.0f;
        front->coords.z = z;
        back->coords.x = x + BACK_OFFSET;
        back->coords.y = 0.0f;
        back->coords.z = z;
        koopa->coords.x = koopaX;
        koopa->coords.y = koopaY;
        koopa->coords.z = koopaZ;
        if (opBoard_SkipObj->work[0] == 1) {
            break;
        }
        HuPrcVSleep();
    }
    if (opBoard_SkipObj->work[0] == 0) {
        MBBackDecodeSlow();
        count = MBCameraPosMoveStart(&opBoard_WesternCameraPos[0], &opBoard_WesternCameraPos[1], 3.0f) + 20;
        for (i = 0; i < count; i++) {
            if (opBoard_SkipObj->work[0] == 1) {
                break;
            }
            x += 1.5f;
            koopaX += 1.5f;
            front->coords.x = x;
            front->coords.y = 0.0f;
            front->coords.z = z;
            back->coords.x = x + BACK_OFFSET;
            back->coords.y = 0.0f;
            back->coords.z = z;
            koopa->coords.x = koopaX;
            koopa->coords.y = koopaY;
            koopa->coords.z = koopaZ;
            HuPrcVSleep();
        }
    }
    MBModelKill(front);
    MBModelKill(back);
    MBModelKill(koopa);
}

// A wanted poster of Bowser drops onto the ground and shakes.
void opBoard_WesternPictureIn(void) {
    IntroPicture *picture;
    f32 speed;
    f32 size;
    f32 angleX;
    f32 angleY;
    f32 scaleX;
    f32 scaleY;
    s32 i;
    s32 j;

    picture = opBoard_Picture = HuMemMemoryAllocPerm(sizeof(IntroPicture));
    picture->anim[0] = espFileLoad(0xA019A);
    picture->anim[1] = espFileLoad(0xA019B);
    picture->sprite[0] = InitEspriteSlot(picture->anim[0], 0, 1);
    picture->sprite[1] = InitEspriteSlot(picture->anim[1], 0, 1);
    espAttrSet(picture->sprite[0], 0x4000);
    espPriSet(picture->sprite[0], 0x2000);
    espAttrSet(picture->sprite[1], 0x4000);
    espPriSet(picture->sprite[1], 0x1000);
    picture->pos[0][0] = 160;
    picture->pos[0][1] = -80;
    espPosSet(picture->sprite[0], picture->pos[0][0], picture->pos[0][1]);
    espDispOff(picture->sprite[1]);
    speed = 2.0f;
    while (TRUE) {
        picture->pos[0][1] += speed;
        if (picture->pos[0][1] >= 175) {
            picture->pos[0][1] = 175;
        }
        speed *= 1.1f;
        espPosSet(picture->sprite[0], picture->pos[0][0], picture->pos[0][1]);
        if (picture->pos[0][1] >= 175) {
            break;
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(918);
    picture->pos[1][0] = 160;
    picture->pos[1][1] = 168;
    espPosSet(picture->sprite[1], picture->pos[1][0], picture->pos[1][1]);
    espDispOn(picture->sprite[1]);
    for (i = 0; i < 4; i++) {
        MBPlayerVibrateSet(i, 2);
    }
    size = 0.6f;
    angleX = 270.0f;
    angleY = 180.0f;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            scaleX = cosdf(angleX) * size + 1.0f;
            scaleY = sindf(angleY) * size + 1.0f;
            angleX += 45.0f;
            angleY += 45.0f;
            if (angleX >= 360.0f) {
                angleX -= 360.0f;
            }
            if (angleY >= 360.0f) {
                angleY -= 360.0f;
            }
            espScaleSet(picture->sprite[0], scaleX, scaleY);
            HuPrcVSleep();
        }
        size -= 0.15f;
    }
    espScaleSet(picture->sprite[0], 1.0f, 1.0f);
    HuPrcSleep(30);
}

// Two tumbleweeds roll past and the poster rolls away with them.
void opBoard_WesternPictureOut(void) {
    IntroWeeds weeds;
    IntroPicture *picture;
    HuSprBitmap *frame;
    omObjData *model;
    f32 angle;
    f32 y;
    u16 center;
    s32 i;

    picture = opBoard_Picture;
    HuAudFXPlay(919);
    for (i = 0; i < 2; i++) {
        weeds.obj[i] = MBModelFileCreate(0xA018C, -1, 0.5f, 0.0f, NULL);
        weeds.obj[i]->coords.x = opBoard_WesternWeedPath[i].start.x;
        weeds.obj[i]->coords.y = opBoard_WesternWeedPath[i].start.y;
        weeds.obj[i]->coords.z = opBoard_WesternWeedPath[i].start.z;
        model = weeds.obj[i]->omObj1;
        model->trans.x = weeds.obj[i]->coords.x;
        model->trans.y = weeds.obj[i]->coords.y;
        model->trans.z = weeds.obj[i]->coords.z;
        model->scale.x = weeds.obj[i]->scale.x;
        model->scale.y = weeds.obj[i]->scale.y;
        model->scale.z = weeds.obj[i]->scale.z;
        model->rot.x = weeds.obj[i]->rot.x;
        model->rot.y = weeds.obj[i]->rot.y;
        model->rot.z = weeds.obj[i]->rot.z;
    }
    frame = HuSprResTbl[picture->anim[0]]->images;
    center = frame->centerY;
    frame->centerY = frame->height / 2;
    picture->pos[0][1] -= center / 2;
    y = picture->pos[0][1];
    espPosSet(picture->sprite[0], picture->pos[0][0], picture->pos[0][1]);
    for (i = 0; i < 2; i++) {
        weeds.obj[i]->omObj1->func = NULL;
        weeds.task[i] = omAddObj(500, 0, 0, -1, opBoard_WeedMain);
        weeds.task[i]->data = HuMemAllocTag(sizeof(IntroWeed), OM_OBJ_TAG);
        weeds.work[i] = weeds.task[i]->data;
        weeds.work[i]->obj = weeds.obj[i];
        weeds.work[i]->path = &opBoard_WesternWeedPath[i];
        weeds.work[i]->speed = 15.0f;
        weeds.work[i]->rate = 1.0f;
        weeds.work[i]->velocity = 0.0f;
        weeds.work[i]->delay = 0;
    }
    HuPrcSleep(20);
    HuAudFXPlay(925);
    angle = 0.0f;
    do {
        picture->pos[0][0] -= 5.0f;
        angle += 10.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        espPosSet(picture->sprite[0], picture->pos[0][0], opBoard_PictureLift(picture->anim[0], angle, y, 175));
        espZRotSet(picture->sprite[0], angle);
        HuPrcVSleep();
    } while (picture->pos[0][0] >= -80);
    espKill(picture->sprite[0]);
    HuMemMemoryFreePerm(opBoard_Picture);
    opBoard_Picture = NULL;
}

// Returns the height at which the lowest corner of the turning picture stays above the floor.
f32 opBoard_PictureLift(s16 anim, f32 angle, s16 y, s32 floor) {
    IntroCorners corners;
    HuSprBitmap *frame;
    f32 result;
    f32 lowest;
    s16 width;
    s16 height;
    s16 centerX;
    s16 centerY;
    s16 space;
    s32 i;

    frame = HuSprResTbl[anim]->images;
    width = frame->width;
    height = frame->height;
    centerY = frame->centerY;
    space = floor - y;
    centerX = frame->centerX;
    corners.x[0] = corners.x[3] = -centerX;
    corners.x[1] = corners.x[2] = width - centerX;
    corners.y[0] = corners.y[1] = -centerY;
    corners.y[2] = corners.y[3] = height - centerY;
    for (i = 0; i < 4; i++) {
        corners.bottom[i] = sindf(angle) * corners.x[i] + cosdf(angle) * corners.y[i];
    }
    result = y;
    lowest = 0.0f;
    for (i = 0; i < 4; i++) {
        if (corners.bottom[i] > lowest) {
            lowest = corners.bottom[i];
        }
    }
    if (lowest > space) {
        result = y - (lowest - space);
    }
    return result;
}

// A tumbleweed rolls and jumps along its way.
void opBoard_WeedMain(omObjData *task) {
    IntroWeed *work = task->data;
    Object *obj = work->obj;
    omObjData *model = obj->omObj1;
    f32 dist;

    dist = HuVecDistance(&obj->coords, &work->path->end);
    MBVecDirGet(&obj->coords, &work->path->end, &obj->rot);
    if (work->delay != 0 && --work->delay == 0) {
        work->velocity = 3.5f;
        work->gravity = 1.0f;
    }
    if (work->velocity != 0.0f || model->trans.y != 0.0f) {
        model->trans.y += work->velocity * work->rate;
        work->velocity -= work->gravity * work->rate;
    }
    if (model->trans.y < 0.0f) {
        model->trans.y = work->velocity = 0.0f;
    }
    if (dist >= work->speed) {
        model->trans.x += obj->rot.x * work->speed * work->rate;
        model->trans.z += obj->rot.z * work->speed * work->rate;
        obj->coords.x = model->trans.x;
        obj->coords.y = model->trans.y;
        obj->coords.z = model->trans.z;
        model->rot.z += work->speed * 3.0f * work->rate;
        if (model->rot.z >= 360.0f) {
            model->rot.z -= 360.0f;
        }
    } else {
        model->trans.x = work->path->end.x;
        model->trans.y = work->path->end.y;
        model->trans.z = work->path->end.z;
        obj->coords.x = model->trans.x;
        obj->coords.y = model->trans.y;
        obj->coords.z = model->trans.z;
        MBModelKill(obj);
        omDelObj(task);
    }
}
