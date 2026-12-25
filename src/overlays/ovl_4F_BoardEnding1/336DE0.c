/*
 * The ending of Western Land: Bowser the Brash makes a Koopa Troopa fetch the coins of the bank, and the hero, now a
 * deputy, beats him in a duel with popguns.
 * The hero is the winner of the board. Every scene is a function; they run one after the other.
 */
#include "common.h"
#include "types.h"
#include "game/audio.h"
#include "game/malloc.h"
#include "game/util.h"
#include "game/window.h"
#include "overlays/ovl_4F.h"
#include "libfuncs.h"

#define SQ(x) ((x) * (x))
/* this file was compiled without a prototype of the function, so its result is used as an int */
#define VEC_ANGLE_INT(dir) (((s32 (*)(Vec *))MBVecAngleGet)(dir))

/* the tumbleweed: rolls and jumps to a point */
typedef struct WeedWork {
    /* 0x00 */ Object *obj;
    /* 0x04 */ ScenePath *path;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 rate; /* 1.0 is normal time, less is slow motion */
    /* 0x10 */ f32 speedY;
    /* 0x14 */ f32 gravity;
    /* 0x18 */ u16 delay; /* frames until the jump */
} WeedWork; // sizeof 0x1C

/* a cork that is shot, hits the other one and falls down */
typedef struct CorkWork {
    /* 0x00 */ f32 speed;
    /* 0x04 */ Object *obj;
    /* 0x08 */ Object *shooter;
    /* 0x0C */ f32 dist;
    /* 0x10 */ f32 bounce;
    /* 0x14 */ f32 speedY;
    /* 0x18 */ f32 dirX;
    /* 0x1C */ f32 dirZ;
    /* 0x20 */ f32 friction;
    /* 0x24 */ f32 spin;
    /* 0x28 */ f32 angle;
} CorkWork; // sizeof 0x2C

typedef struct SmokeWork {
    /* 0x00 */ f32 alpha;
    /* 0x04 */ f32 scaleStep;
    /* 0x08 */ f32 alphaStep;
    /* 0x0C */ Object *obj;
    /* 0x10 */ u16 autoDelete;
} SmokeWork; // sizeof 0x14

extern s32 *boardEnding1_WesternMotionTbl[6]; // motions of each character
extern s32 boardEnding1_WesternGuideMotions[5]; // motions of the guide
extern s32 boardEnding1_WesternKoopaMotions[12]; // motions of the Koopa Troopa
extern s32 boardEnding1_WesternGuideFace1; // face of the guide
extern s32 boardEnding1_WesternGuideFace2; // face of the guide in the last scene
extern s32 boardEnding1_WesternKoopaFace; // face of the Koopa Troopa
extern s32 boardEnding1_WesternBowserMotions[5]; // motions of Bowser
extern Vec boardEnding1_WesternBowserPos; // place of Bowser
extern Vec boardEnding1_WesternKoopaPos; // place of the Koopa Troopa
extern Vec boardEnding1_WesternDoorPos[2]; // places of the two swing doors
extern ScenePath boardEnding1_WesternShadowPath; // way of the shadow of the winner
extern s32 boardEnding1_WesternBowserFace1; // a face of Bowser
extern s32 boardEnding1_WesternBowserFace2; // a face of Bowser
extern s32 boardEnding1_WesternBowserFace3; // a face of Bowser
extern ScenePath boardEnding1_WesternWeedPath; // way of the tumbleweed
extern Vec boardEnding1_WesternHeroPos; // place of the winner
extern Vec boardEnding1_WesternHeroFightPos; // place of the winner in the fight
extern Vec boardEnding1_WesternBowserFightPos; // place of Bowser in the fight
extern Vec boardEnding1_WesternCorkBowserPos; // where the cork of Bowser starts
extern Vec boardEnding1_WesternCorkHeroPos[6]; // where the cork of the winner starts, by character

void boardEnding1_WesternMain(void);
void boardEnding1_WesternInit(void);
void boardEnding1_WesternScene1(void);
void boardEnding1_WesternScene2(void);
void boardEnding1_WesternScene3(void);
void boardEnding1_WesternNop(void);
void boardEnding1_WesternScene4(void);
void boardEnding1_WesternScene5(void);
void boardEnding1_WeedMain(omObjData *self);
omObjData *boardEnding1_CorkCreate(Vec *pos, Object *shooter, f32 dist, f32 speed);
void boardEnding1_CorkMain(omObjData *obj);
void boardEnding1_CorkBounce(omObjData *obj);
void boardEnding1_CorkSpeedSet(omObjData *obj, f32 speed);
void boardEnding1_CorkKill(omObjData *obj);
omObjData *boardEnding1_SmokeCreate(Vec *pos, f32 scaleStep, f32 alphaStep, u16 autoDelete);
void boardEnding1_SmokeMain(omObjData *self);
void boardEnding1_SmokeStepSet(omObjData *obj, f32 scaleStep, f32 alphaStep);
void boardEnding1_SmokeKill(omObjData *obj);

// Runs the scenes of the ending of Western Land.
void boardEnding1_WesternMain(void) {
    boardEnding1_WesternScene1();
    boardEnding1_WesternScene2();
    boardEnding1_WesternScene3();
    boardEnding1_WesternNop();
    boardEnding1_WesternScene4();
    boardEnding1_WesternScene5();
}

// Loads the figures of the ending of Western Land.
void boardEnding1_WesternInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, boardEnding1_WesternMotionTbl[gPlayers[i].character], 2);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        MBModelTempAllocFree(gPlayers[i].player_obj);
        gPlayers[i].flags |= 2;
        MBModelDispOff(gPlayers[i].player_obj);
    }
    boardEnding1_GuideObj = MBModelFileCreate(0x8000E, 0xD, 0.8f, 0.8f, boardEnding1_WesternGuideMotions);
    MBGuideFaceCreate(boardEnding1_GuideObj, 2, 8, boardEnding1_WesternGuideFace1);
    MBModelTempAllocFree(boardEnding1_GuideObj);
    MBModelDispOff(boardEnding1_GuideObj);
}

// The Koopa Troopa has no more coins for Bowser; the shadow of the winner appears.
void boardEnding1_WesternScene1(void) {
    Object *models[2];
    s32 spoken[2]; // Unused in the game: the second one is set, but never read
    Object *model;
    Object *shadow;
    Object *shadow2;
    omObjData *obj;
    WeedWork *work;
    s32 window;
    s32 window2;
    s32 i;
    s32 count;
    s32 delay;
    s32 started;

    MBBackLoad(5);
    MBCameraNearFarSet(80.0f, 8000.0f);
    model = MBModelFileCreate(0xA018C, -1, 0.75f, 0.0f, NULL);
    model->coords.x = boardEnding1_WesternWeedPath.start.x;
    model->coords.y = boardEnding1_WesternWeedPath.start.y;
    model->coords.z = boardEnding1_WesternWeedPath.start.z;
    boardEnding1_BowserObj = MBModelFileCreate(0x8004C, 0xD, 1.0f, 3.0f, boardEnding1_WesternBowserMotions);
    MBGuideFaceCreate(boardEnding1_BowserObj, 2, 9, boardEnding1_WesternBowserFace3);
    MBModelTempAllocFree(boardEnding1_BowserObj);
    boardEnding1_BowserObj->coords.x = boardEnding1_WesternBowserPos.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_WesternBowserPos.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_WesternBowserPos.z;
    MBMotionSet(boardEnding1_BowserObj, 0, 2);
    MBVecDirGet(&boardEnding1_BowserObj->coords, &boardEnding1_WesternKoopaPos, &boardEnding1_BowserObj->rot);
    boardEnding1_BowserItemModel = ModelRead3(0xA0190, 0x689);
    MBModelHookSet(boardEnding1_BowserObj, "item_hook", boardEnding1_BowserItemModel);
    boardEnding1_KoopaObj = MBModelFileCreate(0x8008B, 0xD, 1.0f, 1.3f, boardEnding1_WesternKoopaMotions);
    MBGuideFaceCreate(boardEnding1_KoopaObj, 2, 7, boardEnding1_WesternKoopaFace);
    MBModelTempAllocFree(boardEnding1_KoopaObj);
    boardEnding1_KoopaObj->coords.x = boardEnding1_WesternKoopaPos.x;
    boardEnding1_KoopaObj->coords.y = boardEnding1_WesternKoopaPos.y;
    boardEnding1_KoopaObj->coords.z = boardEnding1_WesternKoopaPos.z;
    MBMotionSet(boardEnding1_KoopaObj, 3, 2);
    MBVecDirGet(&boardEnding1_KoopaObj->coords, &boardEnding1_WesternBowserPos, &boardEnding1_KoopaObj->rot);
    for (i = 0; i < 2; i++) {
        models[i] = MBModelFileCreate(0xA018D, 0xD, 1.0f, 1.4f, NULL);
        MBModelTempAllocFree(models[i]);
        models[i]->coords.x = boardEnding1_WesternDoorPos[i].x;
        models[i]->coords.y = boardEnding1_WesternDoorPos[i].y;
        models[i]->coords.z = boardEnding1_WesternDoorPos[i].z;
    }
    shadow = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow);
    shadow->coords.x = boardEnding1_WesternShadowPath.start.x;
    shadow->coords.y = boardEnding1_WesternShadowPath.start.y;
    shadow->coords.z = boardEnding1_WesternShadowPath.start.z;
    shadow->flags |= 4;
    shadow2 = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow2);
    shadow2->coords.x = boardEnding1_WesternShadowPath.start.x;
    shadow2->coords.y = boardEnding1_WesternShadowPath.start.y;
    shadow2->coords.z = boardEnding1_WesternShadowPath.start.z;
    shadow2->flags |= 4;
    InitFadeIn(3, 16);
    HuPrcSleep(16);
    PlayMusic(0x3C);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2BA);
    window = MBWinBlankCreate(130, 96, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2BA, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(25);
    model->omObj1->func = NULL;
    obj = omAddObj(500, 0, 0, -1, boardEnding1_WeedMain);
    work = obj->data = HuMemAllocTag(sizeof(WeedWork), OM_OBJ_TAG);
    work->obj = model;
    work->path = &boardEnding1_WesternWeedPath;
    work->speed = 6.75f;
    work->rate = 1.0f;
    work->speedY = 0.0f;
    work->delay = 45;
    HuPrcSleep(65);
    MBWinSpinClose(window);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2BB);
    window = MBWinBlankCreate(50, 50, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2BB, -1, -1);
    HuAudFXPlay(0x122);
    HuPrcSleep(90);
    MBWinSpinClose(window);
    while (MBModelMoveStepKeep(shadow, &boardEnding1_WesternShadowPath.end, 10.0f) == 0) {
        HuPrcVSleep();
    }
    MBModelMoveStepKeep(shadow2, &boardEnding1_WesternShadowPath.end, 10.0f);
    HuPrcSleep(20);
    delay = 30;
    spoken[0] = spoken[1] = 0;
    started = 0;
    MBGuideFaceSet(boardEnding1_BowserObj, boardEnding1_WesternBowserFace1);
    while (TRUE) {
        count = 0;
        if (MBModelTurnStep(boardEnding1_BowserObj, &shadow->coords, 6.0f) != 0) {
            count = 1;
            if (spoken[0] == 0) {
                spoken[0] = 1;
                HuAudFXPlay(0x125);
                HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2BC);
                window = MBWinBlankCreate(56, 50, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
                HuWinMesSet(window, 0x2BC, -1, -1);
            }
        }
        if (delay == 0) {
            if (started == 0) {
                started = 1;
                MBMotionShiftSet(boardEnding1_KoopaObj, 0, 0, 5, 2);
            }
            count += MBModelTurnStep(boardEnding1_KoopaObj, &shadow->coords, 10.0f) != 0;
        } else {
            delay--;
        }
        if (count == 2) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(18);
    HuAudSeqFadeOut(120);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2BD);
    window2 = MBWinBlankCreate(126, 90, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window2, 0x2BD, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(80);
    HuWinKill(window);
    HuWinKill(window2);
    MBBackKill();
    MBModelKill(boardEnding1_KoopaObj);
    for (i = 0; i < 2; i++) {
        MBModelKill(models[i]);
    }
    MBModelDispOff(boardEnding1_BowserObj);
    Hu3DModelAttrChange(boardEnding1_BowserItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    MBModelKill(shadow);
    MBModelKill(shadow2);
}

// The winner stands there: the deputy.
void boardEnding1_WesternScene2(void) {
    Vec pos;
    Object *hero;
    s16 window;

    MBBackLoad(7);
    MBCameraNearFarSet(80.0f, 8000.0f);
    hero = HERO.player_obj;
    MBMotionSet(hero, 0, 2);
    hero->coords.x = boardEnding1_WesternHeroPos.x;
    hero->coords.y = boardEnding1_WesternHeroPos.y;
    hero->coords.z = boardEnding1_WesternHeroPos.z;
    boardEnding1_HeroItemModel = ModelRead3(0xA0191, 0x699);
    MBPlayerEyeMotionSet(&HERO, 11);
    MBModelDispOn(hero);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    PlayMusic(0x3B);
    pos.x = 0.0f;
    pos.y = 105.0f;
    pos.z = 0.0f;
    MBCameraZoomPosMove(&pos, 3.0f, 1.0f, 8);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2BE);
    window = MBWinBlankCreate(45, 40, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2BE, -1, -1);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuAudFXPlay(0xE7);
    HuPrcSleep(6);
    HuAudFXPlay(0xE7);
    HuPrcSleep(54);
    HuWinKill(window);
    MBModelDispOff(hero);
    MBBackKill();
}

// Bowser says that it will cost the winner.
void boardEnding1_WesternScene3(void) {
    Object *models[2];
    s32 i;
    s16 window;

    MBBackLoad(5);
    MBCameraNearFarSet(80.0f, 8000.0f);
    for (i = 0; i < 2; i++) {
        models[i] = MBModelFileCreate(0xA018D, 0xD, 1.0f, 1.4f, NULL);
        MBModelTempAllocFree(models[i]);
        models[i]->coords.x = boardEnding1_WesternDoorPos[i].x;
        models[i]->coords.y = boardEnding1_WesternDoorPos[i].y;
        models[i]->coords.z = boardEnding1_WesternDoorPos[i].z;
    }
    boardEnding1_KoopaObj = MBModelFileCreate(0x8008B, 0xD, 1.0f, 1.3f, boardEnding1_WesternKoopaMotions);
    MBGuideFaceCreate(boardEnding1_KoopaObj, 2, 7, boardEnding1_WesternKoopaFace);
    MBModelTempAllocFree(boardEnding1_KoopaObj);
    boardEnding1_KoopaObj->coords.x = boardEnding1_WesternKoopaPos.x;
    boardEnding1_KoopaObj->coords.y = boardEnding1_WesternKoopaPos.y;
    boardEnding1_KoopaObj->coords.z = boardEnding1_WesternKoopaPos.z;
    MBMotionSet(boardEnding1_KoopaObj, -1, 2);
    MBVecDirGet(&boardEnding1_KoopaObj->coords, &boardEnding1_WesternShadowPath.end, &boardEnding1_KoopaObj->rot);
    MBModelDispOn(boardEnding1_BowserObj);
    Hu3DModelAttrChange(boardEnding1_BowserItemModel, HU3D_ATTR_DISPOFF, 0);
    HuPrcSleep(13);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2BF);
    window = MBWinBlankCreate(120, 45, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2BF, -1, -1);
    HuAudFXPlay(0x123);
    HuPrcSleep(90);
    HuWinKill(window);
    MBBackKill();
    for (i = 0; i < 2; i++) {
        MBModelKill(models[i]);
    }
}

// Empty function.
void boardEnding1_WesternNop(void) {
}

// The duel, in slow motion; the cork hits Bowser.
void boardEnding1_WesternScene4(void) {
    Object *models[2];
    Vec pos;
    Object *model;
    Object *hero;
    omObjData *obj;
    omObjData *smoke;
    omObjData *smoke2;
    omObjData *item;
    omObjData *item2;
    WeedWork *work;
    s32 window;
    s32 i;
    s16 volume;
    s16 volume2;
    s16 startVolume;
    s16 startVolume2;
    s32 count;

    startVolume2 = 110;
    MBBackLoad(5);
    MBCameraNearFarSet(80.0f, 8000.0f);
    model = MBModelFileCreate(0xA018C, -1, 0.75f, 0.0f, NULL);
    model->coords.x = boardEnding1_WesternWeedPath.start.x;
    model->coords.y = boardEnding1_WesternWeedPath.start.y;
    model->coords.z = boardEnding1_WesternWeedPath.start.z;
    hero = HERO.player_obj;
    hero->coords.x = boardEnding1_WesternHeroFightPos.x;
    hero->coords.y = boardEnding1_WesternHeroFightPos.y;
    hero->coords.z = boardEnding1_WesternHeroFightPos.z;
    boardEnding1_BowserObj->coords.x = boardEnding1_WesternBowserFightPos.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_WesternBowserFightPos.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_WesternBowserFightPos.z;
    MBVecDirGet(&hero->coords, &boardEnding1_BowserObj->coords, &hero->rot);
    MBVecDirGet(&boardEnding1_BowserObj->coords, &hero->coords, &boardEnding1_BowserObj->rot);
    MBMotionSet(boardEnding1_BowserObj, 0, 2);
    MBModelDispOn(hero);
    for (i = 0; i < 2; i++) {
        models[i] = MBModelFileCreate(0xA018D, 0xD, 1.0f, 1.4f, NULL);
        MBModelTempAllocFree(models[i]);
        models[i]->coords.x = boardEnding1_WesternDoorPos[i].x;
        models[i]->coords.y = boardEnding1_WesternDoorPos[i].y;
        models[i]->coords.z = boardEnding1_WesternDoorPos[i].z;
    }
    MBVecDirGet(&boardEnding1_KoopaObj->coords, &models[0]->coords, &boardEnding1_KoopaObj->rot);
    MBMotionShiftSet(boardEnding1_KoopaObj, 5, 0, 5, 2);
    pos.x = 80.0f;
    pos.y = 50.0f;
    pos.z = 438.0f;
    MBCameraZoomPosMove(&pos, 3.0f, 3.0f, 1);
    HuPrcSleep(25);
    MBCameraZoomPosMove(&pos, 3.0f, 1.0f, 30);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2C0);
    window = MBWinBlankCreate(180, 75, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2C0, -1, -1);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuAudFXPlay(0xE7);
    HuPrcSleep(35);
    MBWinSpinClose(window);
    HuPrcSleep(30);
    HuAudFXPlay(0x39F);
    MBMotionSet(boardEnding1_KoopaObj, 4, 0);
    HuPrcSleep(50);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2C4);
    window = MBWinBlankCreate(80, 45, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2C4, -1, -1);
    HuAudFXPlay(0x125);
    HuAudSeqFadeOut(45);
    MBModelDispOff(model);
    model->omObj1->func = NULL;
    obj = omAddObj(500, 0, 0, -1, boardEnding1_WeedMain);
    work = obj->data = HuMemAllocTag(sizeof(WeedWork), OM_OBJ_TAG);
    work->obj = model;
    work->path = &boardEnding1_WesternWeedPath;
    work->speed = 4.5f;
    work->rate = 1.0f;
    work->speedY = 0.0f;
    work->delay = 45;
    HuPrcSleep(27);
    MBWinSpinClose(window);
    MBBackKill();
    volume2 = startVolume2;
    MBBackLoad(9);
    MBCameraNearFarSet(80.0f, 8000.0f);
    MBGuideFaceStop(boardEnding1_BowserObj);
    work->rate = 0.1f;
    MBModelHookSet(hero, "item_hook", boardEnding1_HeroItemModel);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
    MBMotionShiftSet(hero, 5, 0, 5, 0);
    MBMotionShiftSet(boardEnding1_BowserObj, 1, 0, 5, 0);
    Hu3DMotionSpeedSet(hero->omObj1->model[0], 0.1f);
    Hu3DMotionSpeedSet(boardEnding1_BowserObj->omObj1->model[0], 0.1f);
    PlayMusic(0x3C);
    HuPrcVSleep();
    startVolume = HuSndMusVolGet(HuAudSeqId);
    volume = startVolume;
    for (i = 0; i < 230.0f; i++) {
        volume2 -= (startVolume2 - 45) / 30;
        if (volume2 < 45) {
            volume2 = 45;
        }
        volume -= (startVolume - 96) / 30;
        if (volume < 96) {
            volume = 96;
        }
        HuAudSeqVolSet(volume);
        HuAudSeqTempoSet(volume2);
        HuPrcVSleep();
    }
    HuAudFXPlay(0x3A0);
    pos = boardEnding1_WesternCorkBowserPos;
    smoke = boardEnding1_SmokeCreate(&pos, 0.05f * 0.1f, 4.25f * 0.1f, 0);
    pos = boardEnding1_WesternCorkHeroPos[HERO.character];
    smoke2 = boardEnding1_SmokeCreate(&pos, 0.05f * 0.1f, 4.25f * 0.1f, 0);
    MBModelDispOff(((SmokeWork *)smoke->data)->obj);
    MBModelDispOff(((SmokeWork *)smoke2->data)->obj);
    pos = boardEnding1_WesternCorkBowserPos;
    item = boardEnding1_CorkCreate(&pos, boardEnding1_BowserObj, 500.0f, 2.0f);
    item->work[0] = 0;
    pos = boardEnding1_WesternCorkHeroPos[HERO.character];
    item2 = boardEnding1_CorkCreate(&pos, hero, kmc_sqrtf(SQ(boardEnding1_BowserObj->coords.x - hero->coords.x) + SQ(boardEnding1_BowserObj->coords.z - hero->coords.z)) - 160.0f, 2.0f);
    item2->work[0] = 1;
    count = 0;
    while (TRUE) {
        if (MBMotionCheck(boardEnding1_BowserObj) & 1) {
            if (count == 40) {
                boardEnding1_SmokeStepSet(smoke, 0.05f, 4.25f);
                boardEnding1_SmokeStepSet(smoke2, 0.05f, 4.25f);
                count++;
                boardEnding1_CorkSpeedSet(item, 20.0f);
                boardEnding1_CorkSpeedSet(item2, 20.0f);
                work->rate = 1.0f;
                MBBackKill();
                MBBackLoad(5);
                MBCameraNearFarSet(80.0f, 8000.0f);
            } else {
                count++;
            }
        }
        if (smoke->stat & 8) {
            boardEnding1_SmokeKill(smoke);
            boardEnding1_SmokeKill(smoke2);
            break;
        }
        if (count >= 40) {
            volume2 += (startVolume2 - 45) / 10;
            if (volume2 > startVolume2) {
                volume2 = startVolume2;
            }
            volume += (startVolume - 96) / 10;
            if (volume > startVolume) {
                volume = startVolume;
            }
            HuAudSeqVolSet(volume);
            HuAudSeqTempoSet(volume2);
        }
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    MBGuideFaceSet(boardEnding1_BowserObj, boardEnding1_WesternBowserFace2);
    MBGuideFaceStart(boardEnding1_BowserObj);
    Hu3DMotionSpeedSet(boardEnding1_KoopaObj->omObj1->model[0], 1.0f);
    Hu3DMotionSpeedSet(hero->omObj1->model[0], 1.0f);
    Hu3DMotionSpeedSet(boardEnding1_BowserObj->omObj1->model[0], 1.0f);
    MBMotionShiftSet(boardEnding1_BowserObj, 2, 0, 6, 0);
    HuAudFXPlay(0x125);
    HuPrcSleep(40);
    pos.x = boardEnding1_BowserObj->coords.x;
    pos.y = boardEnding1_BowserObj->coords.y;
    pos.z = boardEnding1_BowserObj->coords.z + 60.0f;
    boardEnding1_SmokeCreate(&pos, 4.0f / 30.0f, 255.0f / 30.0f, 1);
    pos.x = boardEnding1_BowserObj->coords.x - 20.0f;
    pos.y = boardEnding1_BowserObj->coords.y;
    pos.z = boardEnding1_BowserObj->coords.z + 60.0f;
    boardEnding1_SmokeCreate(&pos, 4.0f / 28.0f, 255.0f / 28.0f, 1);
    pos.x = boardEnding1_BowserObj->coords.x + 90.0f;
    pos.y = boardEnding1_BowserObj->coords.y;
    pos.z = boardEnding1_BowserObj->coords.z + 80.0f;
    boardEnding1_SmokeCreate(&pos, 4.0f / 33.0f, 255.0f / 33.0f, 1);
    HuAudSeqTempoSet(110);
    HuAudSeqVolSet(startVolume);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2C1);
    window = MBWinBlankCreate(110, 50, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2C1, -1, -1);
    HuAudFXPlay(0x124);
    HuPrcSleep(46);
    HuAudSeqFadeOut(45);
    HuPrcSleep(44);
    HuWinKill(window);
    MBBackKill();
    for (i = 0; i < 2; i++) {
        MBModelKill(models[i]);
    }
    MBModelHookReset(boardEnding1_BowserItemModel);
    Hu3DModelKill(boardEnding1_BowserItemModel);
    MBModelKill(boardEnding1_BowserObj);
    MBModelDispOff(hero);
    MBModelDispOff(boardEnding1_KoopaObj);
    boardEnding1_CorkKill(item);
    boardEnding1_CorkKill(item2);
}

// The winner puts the popgun away.
void boardEnding1_WesternScene5(void) {
    Vec target;
    Object *hero;

    MBBackLoad(7);
    MBCameraNearFarSet(80.0f, 8000.0f);
    PlayMusic(0x10);
    boardEnding1_MusicNo = 0x10;
    boardEnding1_GuideObj = MBModelFileCreate(0x8000E, 0xD, 0.8f, 0.8f, boardEnding1_WesternGuideMotions);
    MBGuideFaceCreate(boardEnding1_GuideObj, 2, 8, boardEnding1_WesternGuideFace2);
    MBModelTempAllocFree(boardEnding1_GuideObj);
    MBModelDispOff(boardEnding1_GuideObj);
    hero = HERO.player_obj;
    target.x = target.y = 0.0f;
    target.z = 2500.0f;
    hero->coords.x = boardEnding1_HeroEndPos.x;
    hero->coords.y = boardEnding1_HeroEndPos.y;
    hero->coords.z = boardEnding1_HeroEndPos.z;
    MBVecDirGet(&hero->coords, &target, &hero->rot);
    MBModelDispOn(hero);
    HuPrcSleep(30);
    MBPlayerEyeMotionSet(&HERO, 0);
    MBMotionSet(hero, 6, 0);
    while (!(MBMotionCheck(hero) & 1)) {
        HuPrcVSleep();
    }
    MBModelHookReset(boardEnding1_HeroItemModel);
    Hu3DModelKill(boardEnding1_HeroItemModel);
    MBMotionSet(hero, 0, 2);
}

// Rolls the tumbleweed along its way.
void boardEnding1_WeedMain(omObjData *self) {
    WeedWork *work = self->data;
    Object *model = work->obj;
    omObjData *obj = model->omObj1;
    f32 dist;

    dist = HuVecDistance(&model->coords, &work->path->end);
    MBVecDirGet(&model->coords, &work->path->end, &model->rot);
    if (work->delay != 0 && --work->delay == 0) {
        work->speedY = 3.5f;
        work->gravity = 1.0f;
    }
    if (work->speedY != 0.0f || obj->trans.y != 0.0f) {
        obj->trans.y += work->speedY * work->rate;
        work->speedY -= work->gravity * work->rate;
    }
    if (obj->trans.y < 0.0f) {
        work->speedY = 0.0f;
        obj->trans.y = 0.0f;
    }
    if (work->speed <= dist) {
        obj->trans.x += model->rot.x * work->speed * work->rate;
        obj->trans.z += model->rot.z * work->speed * work->rate;
        model->coords.x = obj->trans.x;
        model->coords.y = obj->trans.y;
        model->coords.z = obj->trans.z;
        obj->rot.z += work->speed * 3.0f * work->rate;
        if (obj->rot.z >= 360.0f) {
            obj->rot.z -= 360.0f;
        }
    } else {
        obj->trans.x = work->path->end.x;
        obj->trans.y = work->path->end.y;
        obj->trans.z = work->path->end.z;
        model->coords.x = obj->trans.x;
        model->coords.y = obj->trans.y;
        model->coords.z = obj->trans.z;
        MBModelKill(model);
        omDelObj(self);
    }
}

// Shoots a cork from the popgun of a figure.
omObjData *boardEnding1_CorkCreate(Vec *pos, Object *shooter, f32 dist, f32 speed) {
    omObjData *self = omAddObj(500, 0, 0, -1, boardEnding1_CorkMain);
    CorkWork *work = self->data = HuMemAllocTag(sizeof(CorkWork), OM_OBJ_TAG);
    Object *obj;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    Vec unused;

    obj = MBModelFileCreate(0xA0194, 0xD, 1.0f, 0.4f, NULL);
    obj->velocity.x = pos->y;
    obj->coords.x = pos->x;
    obj->coords.y = 0.0f;
    obj->coords.z = pos->z;
    obj->rot = shooter->rot;
    work->speed = speed;
    work->dist = dist;
    work->shooter = shooter;
    work->obj = obj;
    return self;
}

// Flies until it has gone the distance; the cork that hits bounces off.
void boardEnding1_CorkMain(omObjData *obj) {
    CorkWork *work = obj->data;
    f32 step;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    Vec unused;

    step = (work->speed < work->dist) ? work->speed : work->dist;
    work->obj->coords.x += step * work->shooter->rot.x;
    work->obj->coords.z += step * work->shooter->rot.z;
    work->dist -= step;
    if (work->dist <= 0.0f) {
        if (obj->work[0] == 0) {
            MBModelKill(work->obj);
            work->obj = NULL;
            omSetStatBit(obj, OM_STAT_NO_FUNC);
            return;
        }
        work->bounce = work->speedY = 24.0f;
        work->friction = 0.55f;
        work->dirX = -work->shooter->rot.x;
        work->dirZ = -work->shooter->rot.z;
        work->spin = 10.0f;
        work->angle = 0.0f;
        HuAudFXPlay(0x3A5);
        obj->func = boardEnding1_CorkBounce;
    }
}

// Bounces back to the shooter, each time lower.
void boardEnding1_CorkBounce(omObjData *obj) {
    CorkWork *work = obj->data;
    f32 speed;
    f32 angle;

    speed = work->speed * work->friction;
    work->obj->coords.x += speed * work->dirX;
    work->obj->coords.z += speed * work->dirZ;
    work->obj->velocity.x += work->speedY;
    angle = VEC_ANGLE_INT(&work->obj->rot);
    work->obj->omObj1->rot.x = cosdf(angle) * work->angle;
    work->obj->omObj1->rot.z = sindf(angle) * work->angle;
    work->angle -= work->spin;
    if (work->angle >= 360.0f) {
        work->angle -= 360.0f;
    }
    work->speedY -= 2.5f;
    if (work->obj->velocity.x <= 0.0f) {
        work->obj->velocity.x = 0.0f;
        work->bounce -= 8.0f;
        work->spin = 30.0f;
        work->speedY = work->bounce;
        work->friction -= 0.1f;
        if (work->bounce == 0.0f) {
            work->obj->omObj1->rot.x = 0.0f;
            work->obj->omObj1->rot.z = 0.0f;
            omSetStatBit(obj, OM_STAT_NO_FUNC);
        }
    }
}

// Sets the speed of a cork.
void boardEnding1_CorkSpeedSet(omObjData *obj, f32 speed) {
    CorkWork *work = obj->data;

    work->speed = speed;
}

// Removes a cork.
void boardEnding1_CorkKill(omObjData *obj) {
    CorkWork *work = obj->data;

    if (work->obj != NULL) {
        MBModelKill(work->obj);
    }
    omDelObj(obj);
}

// Creates a puff of smoke that grows and fades.
omObjData *boardEnding1_SmokeCreate(Vec *pos, f32 scaleStep, f32 alphaStep, u16 autoDelete) {
    omObjData *self = omAddObj(500, 0, 0, -1, boardEnding1_SmokeMain);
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

// Grows and fades the smoke.
void boardEnding1_SmokeMain(omObjData *self) {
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

// Sets how fast the smoke grows and fades.
void boardEnding1_SmokeStepSet(omObjData *obj, f32 scaleStep, f32 alphaStep) {
    SmokeWork *work = obj->data;

    work->scaleStep = scaleStep;
    work->alphaStep = alphaStep;
}

// Removes the smoke.
void boardEnding1_SmokeKill(omObjData *obj) {
    SmokeWork *work = obj->data;

    MBModelKill(work->obj);
    omDelObj(obj);
}
