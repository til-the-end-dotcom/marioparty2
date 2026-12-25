/*
 * The ending of Pirate Land: Captain Bowser threatens a Koopa Troopa in the cave of the treasure and loses the fight
 * against the hero.
 * The hero is the winner of the board. Every scene is a function; they run one after the other.
 */
#include "common.h"
#include "types.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/util.h"
#include "game/window.h"
#include "overlays/ovl_4F.h"

extern s32 boardEnding1_PirateHitSe[4]; /* sounds of the hits */
extern s32 *boardEnding1_PirateMotionTbl[6]; // motions of each character
extern s32 boardEnding1_PirateGuideMotions[5]; // motions of the guide
extern s32 boardEnding1_PirateKoopaMotions[14]; // motions of the Koopa Troopa
extern s32 boardEnding1_PirateGuideFaceFile[2]; // faces of the guide
extern s32 boardEnding1_PirateKoopaFace; // face of the Koopa Troopa
extern s32 boardEnding1_PirateBowserFaceFile[2]; // faces of Bowser
extern s32 boardEnding1_PirateBowserFace3; // a face of Bowser
extern ScenePath boardEnding1_PirateKoopaPath; // way of the Koopa Troopa
extern ScenePath boardEnding1_PirateBowserPath; // way of Bowser
extern ScenePath boardEnding1_PirateShadowPath; // way of the shadow of the winner
extern Vec boardEnding1_PirateChestPos; // place of the chest
extern s32 boardEnding1_PirateBowserMotions[7]; // motions of Bowser
extern Vec boardEnding1_PirateHeroPos; // place of the winner
extern Vec boardEnding1_PirateKoopaOutPos; // where the Koopa Troopa leaves
extern ScenePath boardEnding1_PirateBowserPath5; // way of Bowser in scene 5
extern ScenePath boardEnding1_PirateHeroPath5; // way of the winner in scene 5
extern ScenePath boardEnding1_PirateBowserPath6; // way of Bowser in scene 6
extern ScenePath boardEnding1_PirateHeroPath6; // way of the winner in scene 6
extern Vec boardEnding1_PirateBowserPos7; // place of Bowser in scene 7
extern Vec boardEnding1_PirateHeroPos7; // place of the winner in scene 7
extern Vec boardEnding1_PirateBowserOutPos; // where Bowser leaves
extern Vec boardEnding1_PirateHitPos[4]; /* where the hits land */
extern f32 boardEnding1_PirateHitTime[4]; /* frames of the hits */
extern s32 boardEnding1_PirateHitF[4]; /* hits that are done */
extern s32 boardEnding1_PirateLightTimer; /* frames until the light goes off */
extern Object *boardEnding1_ChestObj; // the treasure chest
extern omObjData *boardEnding1_SparkObj; // object of the sparks

void boardEnding1_PirateMain(void);
void boardEnding1_PirateInit(void);
void boardEnding1_PirateScene1(void);
void boardEnding1_PirateScene2(void);
void boardEnding1_PirateScene3(void);
void boardEnding1_PirateScene4(void);
void boardEnding1_PirateScene5(void);
void boardEnding1_PirateScene6(void);
void boardEnding1_PirateScene7(void);
void boardEnding1_PirateScene8(void);
void boardEnding1_PirateSwordHit(void);

// Runs the scenes of the ending of Pirate Land.
void boardEnding1_PirateMain(void) {
    Hu3DMatColScale = 0.6f;
    Hu3DAmbColScale = 0.6f;
    MBPlayerModelKill(boardEnding1_HeroNo);
    boardEnding1_PirateScene1();
    boardEnding1_PirateScene2();
    boardEnding1_PirateScene3();
    boardEnding1_PirateScene4();
    boardEnding1_PirateScene5();
    boardEnding1_PirateScene6();
    boardEnding1_PirateScene7();
    boardEnding1_PirateScene8();
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
}

// Loads the figures of the ending of Pirate Land.
void boardEnding1_PirateInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, boardEnding1_PirateMotionTbl[gPlayers[i].character], 2);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        MBModelTempAllocFree(gPlayers[i].player_obj);
        gPlayers[i].flags |= 2;
        MBMotionSet(gPlayers[i].player_obj, 0, 2);
        if (boardEnding1_HeroNo == i) {
            Hu3DModelLightCreate(gPlayers[i].player_obj->omObj1->model[0], 1);
        }
        MBModelDispOff(gPlayers[i].player_obj);
    }
    boardEnding1_GuideObj = MBModelFileCreate(0x80016, 0xD, 0.8f, 0.8f, boardEnding1_PirateGuideMotions);
    MBGuideFaceCreate(boardEnding1_GuideObj, 2, 8, boardEnding1_PirateGuideFaceFile[0]);
    MBModelTempAllocFree(boardEnding1_GuideObj);
    MBModelDispOff(boardEnding1_GuideObj);
}

// The Koopa Troopa finds the treasure and Bowser threatens it; the shadow of the winner appears.
void boardEnding1_PirateScene1(void) {
    s32 spoken[2]; // Unused in the game: the second one is set, but never read
    Object *shadow;
    Object *shadow2;
    s32 window;
    s32 window2;
    s32 i;
    s32 count;
    s32 delay;
    s32 started;

    MBBackLoad(13);
    MBCameraNearFarSet(80.0f, 8000.0f);
    boardEnding1_KoopaObj = MBModelFileCreate(0x8008B, 0xD, 1.0f, 1.3f, boardEnding1_PirateKoopaMotions);
    MBGuideFaceCreate(boardEnding1_KoopaObj, 2, 7, boardEnding1_PirateKoopaFace);
    MBModelTempAllocFree(boardEnding1_KoopaObj);
    Hu3DModelLightCreate(boardEnding1_KoopaObj->omObj1->model[0], 1);
    boardEnding1_KoopaObj->coords.x = boardEnding1_PirateKoopaPath.start.x;
    boardEnding1_KoopaObj->coords.y = boardEnding1_PirateKoopaPath.start.y;
    boardEnding1_KoopaObj->coords.z = boardEnding1_PirateKoopaPath.start.z;
    MBVecDirGet(&boardEnding1_KoopaObj->coords, &boardEnding1_PirateChestPos, &boardEnding1_KoopaObj->rot);
    MBMotionSet(boardEnding1_KoopaObj, 9, 2);
    boardEnding1_BowserObj = MBModelFileCreate(0x80052, 0xD, 1.0f, 3.0f, boardEnding1_PirateBowserMotions);
    MBGuideFaceCreate(boardEnding1_BowserObj, 2, 9, boardEnding1_PirateBowserFaceFile[0]);
    MBMotionSet(boardEnding1_BowserObj, 5, 2);
    MBModelTempAllocFree(boardEnding1_BowserObj);
    Hu3DModelLightCreate(boardEnding1_BowserObj->omObj1->model[0], 1);
    boardEnding1_BowserItemModel = ModelRead3(0xA01A1, 0x489);
    Hu3DModelLightCreate(boardEnding1_BowserItemModel, 1);
    boardEnding1_BowserObj->coords.x = boardEnding1_PirateBowserPath.start.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_PirateBowserPath.start.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_PirateBowserPath.start.z;
    MBVecDirGet(&boardEnding1_BowserObj->coords, &boardEnding1_KoopaObj->coords, &boardEnding1_BowserObj->rot);
    MBModelHookSet(boardEnding1_BowserObj, "item_hook", boardEnding1_BowserItemModel);
    shadow = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow);
    shadow->coords.x = boardEnding1_PirateShadowPath.start.x;
    shadow->coords.y = boardEnding1_PirateShadowPath.start.y;
    shadow->coords.z = boardEnding1_PirateShadowPath.start.z;
    shadow->flags |= 4;
    shadow2 = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow2);
    shadow2->coords.x = boardEnding1_PirateShadowPath.start.x;
    shadow2->coords.y = boardEnding1_PirateShadowPath.start.y;
    shadow2->coords.z = boardEnding1_PirateShadowPath.start.z;
    shadow2->flags |= 4;
    boardEnding1_ChestObj = MBModelFileCreate(0xA01A0, -1, 1.0f, 1.0f, NULL);
    MBModelTempAllocFree(boardEnding1_ChestObj);
    Hu3DModelLightCreate(boardEnding1_ChestObj->omObj1->model[0], 1);
    Hu3DModelLightColorSet(boardEnding1_ChestObj->omObj1->model[0], 255, 245, 210);
    Hu3DModelLightDirSet(boardEnding1_ChestObj->omObj1->model[0], 0.0f, -100.0f, 0.0f);
    boardEnding1_ChestObj->coords.x = boardEnding1_PirateChestPos.x;
    boardEnding1_ChestObj->coords.y = boardEnding1_PirateChestPos.y;
    boardEnding1_ChestObj->coords.z = boardEnding1_PirateChestPos.z;
    Hu3DMotionAttrChange(boardEnding1_ChestObj->omObj1->model[0], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    HmfLightStatSet(1, 1, 1);
    HmfLightDirSet(1, 30.0f, 85.0f, -78.0f);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2CF);
    window = MBWinBlankCreate(100, 50, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2CF, -1, -1);
    InitFadeIn(3, 16);
    HuPrcSleep(16);
    HuAudFXPlay(0xE7);
    Hu3DMotionAttrChange(boardEnding1_KoopaObj->omObj1->model[0], HU3D_MOTATTR_LOOP, 0);
    while (Hu3DMotionTimeGet(boardEnding1_KoopaObj->omObj1->model[0]) != Hu3DModelMotionMaxTimeGet(boardEnding1_KoopaObj->omObj1->model[0])) {
        HuPrcVSleep();
    }
    MBMotionSet(boardEnding1_KoopaObj, 1, 2);
    while (MBModelMoveStepKeep(boardEnding1_KoopaObj, &boardEnding1_PirateKoopaPath.end, 15.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding1_KoopaObj, 0, 0, 5, 2);
    HuWinKill(window);
    Hu3DMotionAttrChange(boardEnding1_ChestObj->omObj1->model[0], HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionSpeedSet(boardEnding1_ChestObj->omObj1->model[0], 0.5f);
    MBMotionSet(boardEnding1_KoopaObj, 11, 0);
    while (!(MBMotionCheck(boardEnding1_ChestObj) & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    PlayMusic(0x3C);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D0);
    window = MBWinBlankCreate(60, 40, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2D0, -1, -1);
    HuAudFXPlay(0x125);
    HuPrcSleep(30);
    MBMotionShiftSet(boardEnding1_KoopaObj, 10, 0, 3, 0);
    for (i = 0; i < 40; i++) {
        MBModelTurnStep(boardEnding1_KoopaObj, &boardEnding1_BowserObj->coords, 1.6f);
        HuPrcVSleep();
    }
    i = 0;
    while (MBModelMoveStepKeep(boardEnding1_BowserObj, &boardEnding1_PirateBowserPath.end, 25.0f) == 0) {
        i++;
        if (i == 15) {
            i = 0;
            HuAudFXPlay(0x3B6);
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding1_BowserObj, -1, 0, 5, 2);
    HuPrcSleep(20);
    HuWinKill(window);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D1);
    window = MBWinBlankCreate(60, 40, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2D1, -1, -1);
    HuAudFXPlay(0x123);
    HuPrcSleep(75);
    MBMotionShiftSet(boardEnding1_KoopaObj, 3, 0, 5, 2);
    HuPrcSleep(15);
    HuWinKill(window);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D2);
    window = MBWinBlankCreate(150, 80, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2D2, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(90);
    HuWinKill(window);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D3);
    window = MBWinBlankCreate(70, 45, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2D3, -1, -1);
    HuAudFXPlay(0x122);
    HuPrcSleep(60);
    i = 0;
    while (MBModelMoveStepKeep(shadow, &boardEnding1_PirateShadowPath.end, 10.0f) == 0) {
        MBModelMoveStepKeep(shadow2, &boardEnding1_PirateShadowPath.end, 10.0f);
        i++;
        HuPrcVSleep();
    }
    HuPrcSleep(30 - i);
    HuWinKill(window);
    while (MBModelMoveStepKeep(shadow, &boardEnding1_PirateShadowPath.end, 10.0f) == 0) {
        MBModelMoveStepKeep(shadow2, &boardEnding1_PirateShadowPath.end, 10.0f);
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    delay = 30;
    spoken[0] = spoken[1] = 0;
    started = 0;
    while (TRUE) {
        count = 0;
        if (MBModelTurnStep(boardEnding1_BowserObj, &shadow->coords, 6.0f) != 0) {
            count = 1;
            if (spoken[0] == 0) {
                spoken[0] = 1;
                HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D4);
                window = MBWinBlankCreate(56, 50, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
                HuWinMesSet(window, 0x2D4, -1, -1);
                HuAudFXPlay(0x125);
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
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D5);
    window2 = MBWinBlankCreate(126, 90, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window2, 0x2D5, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(80);
    HuWinKill(window);
    HuWinKill(window2);
    MBBackKill();
    MBModelDispOff(boardEnding1_ChestObj);
    MBModelDispOff(boardEnding1_KoopaObj);
    MBModelDispOff(boardEnding1_BowserObj);
    Hu3DModelAttrChange(boardEnding1_BowserItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    MBModelKill(shadow);
    MBModelKill(shadow2);
}

// The winner stands there: the captain.
void boardEnding1_PirateScene2(void) {
    Vec pos;
    Object *hero;
    s32 window;

    MBBackLoad(14);
    MBCameraNearFarSet(80.0f, 8000.0f);
    MBPlayerModelCreate(boardEnding1_HeroNo, boardEnding1_PirateMotionTbl[HERO.character], 2);
    MBPlayerEyeMotionCreate(&HERO, 2, 11);
    MBModelTempAllocFree(HERO.player_obj);
    HERO.flags |= 2;
    MBMotionSet(HERO.player_obj, 0, 2);
    Hu3DModelLightCreate(HERO.player_obj->omObj1->model[0], 1);
    hero = HERO.player_obj;
    MBMotionSet(hero, 0, 2);
    hero->coords.x = boardEnding1_PirateHeroPos.x;
    hero->coords.y = boardEnding1_PirateHeroPos.y;
    hero->coords.z = boardEnding1_PirateHeroPos.z;
    boardEnding1_HeroItemModel = ModelRead3(0xA01A2, 0x499);
    Hu3DModelLightCreate(boardEnding1_HeroItemModel, 1);
    MBModelHookSet(hero, "item_hook", boardEnding1_HeroItemModel);
    MBModelDispOn(hero);
    HmfLightDirSet(1, 7.0f, -19.0f, 118.0f);
    PlayMusic(0x3B);
    pos.x = 0.0f;
    pos.y = 105.0f;
    pos.z = 0.0f;
    MBCameraZoomPosMove(&pos, 3.0f, 1.0f, 8);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D6);
    window = MBWinBlankCreate(45, 40, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, 0x2D6, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(6);
    HuAudFXPlay(0xE7);
    HuPrcSleep(54);
    HuWinKill(window);
    MBModelDispOff(hero);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    MBBackKill();
}

// Bowser comes closer.
void boardEnding1_PirateScene3(void) {
    s32 window;
    s32 i;
    s32 time;

    MBBackLoad(13);
    time = 0;
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(1, 30.0f, 85.0f, -78.0f);
    MBModelDispOn(boardEnding1_KoopaObj);
    MBModelDispOn(boardEnding1_BowserObj);
    MBModelDispOn(boardEnding1_ChestObj);
    Hu3DModelAttrChange(boardEnding1_BowserItemModel, HU3D_ATTR_DISPOFF, 0);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D7);
    window = MBWinBlankCreate(80, 40, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2D7, -1, -1);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuAudFXPlay(0x123);
    HuPrcSleep(50);
    MBMotionShiftSet(boardEnding1_BowserObj, 0, 0, 5, 2);
    MBVecDirGet(&boardEnding1_BowserObj->coords, &boardEnding1_PirateShadowPath.end, &boardEnding1_BowserObj->rot);
    i = 0;
    while (MBModelMoveStepKeep(boardEnding1_BowserObj, &boardEnding1_PirateShadowPath.end, 20.0f) == 0) {
        i++;
        if (i == 17) {
            HuAudFXPlay(0x3B6);
            i = 0;
        }
        time++;
        if (time == 10) {
            HuWinKill(window);
        }
        HuPrcVSleep();
    }
    MBModelDispOff(boardEnding1_BowserObj);
    MBModelDispOff(boardEnding1_KoopaObj);
    MBModelDispOff(boardEnding1_ChestObj);
    Hu3DModelAttrChange(boardEnding1_BowserItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    MBBackKill();
}

// The winner walks to Bowser.
void boardEnding1_PirateScene4(void) {
    Vec target;
    Object *hero;

    MBBackLoad(14);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(1, 77.0f, 46.0f, -79.0f);
    hero = HERO.player_obj;
    MBMotionSet(hero, 2, 2);
    MBModelDispOn(hero);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
    target.x = Hu3DCameraCur->pos.x;
    target.y = 0.0f;
    target.z = Hu3DCameraCur->pos.z - 100.0f;
    while (MBModelMoveStepKeep(hero, &target, 20.0f) == 0) {
        HuPrcVSleep();
    }
    MBModelDispOff(hero);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HuPrcVSleep();
    MBBackKill();
}

// They fight with swords and the Koopa Troopa leaves.
void boardEnding1_PirateScene5(void) {
    Object *hero;

    boardEnding1_SparkObj = boardEnding1_SparkDrawCreate();
    MBBackLoad(13);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(1, 30.0f, 85.0f, -78.0f);
    hero = HERO.player_obj;
    boardEnding1_BowserObj->coords.x = boardEnding1_PirateBowserPath5.start.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_PirateBowserPath5.start.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_PirateBowserPath5.start.z;
    hero->coords.x = boardEnding1_PirateHeroPath5.start.x;
    hero->coords.y = boardEnding1_PirateHeroPath5.start.y;
    hero->coords.z = boardEnding1_PirateHeroPath5.start.z;
    MBVecDirGet(&boardEnding1_BowserObj->coords, &hero->coords, &boardEnding1_BowserObj->rot);
    MBVecDirGet(&hero->coords, &boardEnding1_BowserObj->coords, &hero->rot);
    MBMotionSet(boardEnding1_KoopaObj, 2, 2);
    MBMotionSet(boardEnding1_BowserObj, 1, 2);
    MBMotionSet(hero, 4, 2);
    MBModelDispOn(boardEnding1_ChestObj);
    MBModelDispOn(hero);
    MBModelDispOn(boardEnding1_BowserObj);
    MBModelDispOn(boardEnding1_KoopaObj);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(boardEnding1_BowserItemModel, HU3D_ATTR_DISPOFF, 0);
    MBGuideFaceSet(boardEnding1_BowserObj, boardEnding1_PirateBowserFace3);
    while (TRUE) {
        boardEnding1_PirateSwordHit();
        MBModelMoveStepKeep(boardEnding1_KoopaObj, &boardEnding1_PirateKoopaOutPos, 20.0f);
        MBModelMoveStep(hero, &boardEnding1_PirateHeroPath5.end, 3.0f);
        if (MBModelMoveStep(boardEnding1_BowserObj, &boardEnding1_PirateBowserPath5.end, 4.0f) == 1) {
            break;
        }
        HuPrcVSleep();
    }
    MBModelDispOff(boardEnding1_KoopaObj);
}

// The fight from another side; Bowser speaks.
void boardEnding1_PirateScene6(void) {
    Vec pos;
    Object *hero;
    s32 i;
    s32 window;

    HmfLightDirSet(1, 30.0f, 85.0f, -78.0f);
    hero = HERO.player_obj;
    boardEnding1_BowserObj->coords.x = boardEnding1_PirateBowserPath6.start.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_PirateBowserPath6.start.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_PirateBowserPath6.start.z;
    hero->coords.x = boardEnding1_PirateHeroPath6.start.x;
    hero->coords.y = boardEnding1_PirateHeroPath6.start.y;
    hero->coords.z = boardEnding1_PirateHeroPath6.start.z;
    MBVecDirGet(&boardEnding1_BowserObj->coords, &hero->coords, &boardEnding1_BowserObj->rot);
    MBVecDirGet(&hero->coords, &boardEnding1_BowserObj->coords, &hero->rot);
    pos.x = 600.0f;
    pos.y = 160.0f;
    pos.z = 600.0f;
    MBCameraZoomPosMove(&pos, 1.0f, 1.9f, 1);
    i = 0;
    while (MBModelMoveStep(boardEnding1_BowserObj, &boardEnding1_PirateBowserPath6.end, 2.0f) == 0) {
        i++;
        boardEnding1_PirateSwordHit();
        MBModelMoveStep(hero, &boardEnding1_PirateHeroPath6.end, 2.0f);
        if (i == 25) {
            HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D8);
            window = MBWinBlankCreate(100, 40, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
            HuWinMesSet(window, 0x2D8, -1, -1);
            HuAudFXPlay(0x125);
        }
        HuPrcVSleep();
    }
    HuWinKill(window);
}

// The end of the fight: the winner hits Bowser.
void boardEnding1_PirateScene7(void) {
    Vec pos;
    Object *hero;
    s32 i;

    HmfLightDirSet(1, 6.0f, 40.0f, -112.0f);
    hero = HERO.player_obj;
    boardEnding1_BowserObj->coords.x = boardEnding1_PirateBowserPos7.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_PirateBowserPos7.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_PirateBowserPos7.z;
    hero->coords.x = boardEnding1_PirateHeroPos7.x;
    hero->coords.y = boardEnding1_PirateHeroPos7.y;
    hero->coords.z = boardEnding1_PirateHeroPos7.z;
    pos.x = 100.0f;
    pos.y = 160.0f;
    pos.z = 600.0f;
    MBCameraZoomPosMove(&pos, 1.0f, 1.9f, 1);
    for (i = 0; i < 90; i++) {
        boardEnding1_PirateSwordHit();
        HuPrcVSleep();
    }
    Hu3DModelLightColorSet(hero->omObj1->model[0], 0, 0, 0);
    Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 0, 0, 0);
    HuAudSeqFadeOut(120);
    MBMotionShiftSet(hero, 5, 0, 5, 0);
    MBMotionShiftSet(boardEnding1_BowserObj, 3, 0, 5, 0);
    i = 0;
    while (!(MBMotionCheck(hero) & 1)) {
        i++;
        if (i == 3) {
            HuAudFXPlay(boardEnding1_PirateHitSe[rand8() & 3]);
        }
        HuPrcVSleep();
    }
}

// Bowser runs away, then the winner puts the sword away.
void boardEnding1_PirateScene8(void) {
    Vec pos;
    Object *hero;
    s32 i;
    s32 window;

    HmfLightDirSet(1, 30.0f, 85.0f, -78.0f);
    pos.x = 600.0f;
    pos.y = 160.0f;
    pos.z = 600.0f;
    MBCameraZoomPosMove(&pos, 1.0f, 1.0f, 1);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x2D9);
    window = MBWinBlankCreate(70, 45, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x2D9, -1, -1);
    HuAudFXPlay(0x124);
    MBMotionSet(boardEnding1_BowserObj, 4, 0);
    while (!(MBMotionCheck(boardEnding1_BowserObj) & 1)) {
        HuPrcVSleep();
    }
    MBMotionSet(boardEnding1_BowserObj, 2, 2);
    i = 0;
    while (MBModelMoveStep(boardEnding1_BowserObj, &boardEnding1_PirateBowserOutPos, 15.0f) == 0) {
        i++;
        if (i == 16) {
            i = 0;
            HuAudFXPlay(0x3B6);
        }
        HuPrcVSleep();
    }
    HuWinKill(window);
    MBBackKill();
    MBModelHookReset(boardEnding1_BowserItemModel);
    MBModelKill(boardEnding1_BowserObj);
    Hu3DModelKill(boardEnding1_BowserItemModel);
    MBModelKill(boardEnding1_ChestObj);
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
    MBModelHookReset(boardEnding1_HeroItemModel);
    MBPlayerModelKill(boardEnding1_HeroNo);
    MBPlayerModelCreate(boardEnding1_HeroNo, boardEnding1_PirateMotionTbl[HERO.character], 2);
    MBPlayerEyeMotionCreate(&HERO, 2, 11);
    MBModelTempAllocFree(HERO.player_obj);
    HERO.flags |= 2;
    MBMotionSet(HERO.player_obj, 0, 2);
    Hu3DModelLightCreate(HERO.player_obj->omObj1->model[0], 1);
    hero = HERO.player_obj;
    MBModelHookSet(hero, "item_hook", boardEnding1_HeroItemModel);
    Hu3DMatColScale = 0.6f;
    Hu3DAmbColScale = 0.6f;
    MBMotionSet(hero, 5, 0);
    Hu3DMotionTimeSet(hero->omObj1->model[0], Hu3DModelMotionMaxTimeGet(hero->omObj1->model[0]));
    Hu3DModelLightColorSet(hero->omObj1->model[0], 0, 0, 0);
    MBBackLoad(14);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(1, -8.0f, 76.0f, 91.0f);
    hero->coords.x = boardEnding1_HeroEndPos.x;
    hero->coords.y = boardEnding1_HeroEndPos.y;
    hero->coords.z = boardEnding1_HeroEndPos.z;
    pos.x = boardEnding1_HeroEndPos.x;
    pos.y = boardEnding1_HeroEndPos.y;
    pos.z = boardEnding1_HeroEndPos.z + 500.0f;
    MBVecDirGet(&hero->coords, &pos, &hero->rot);
    HuPrcSleep(30);
    PlayMusic(0x10);
    boardEnding1_MusicNo = 0x10;
    MBPlayerEyeMotionSet(&HERO, 0);
    MBMotionSet(hero, 6, 0);
    while (!(MBMotionCheck(hero) & 1)) {
        HuPrcVSleep();
    }
    MBMotionSet(hero, 0, 2);
    boardEnding1_GuideObj = MBModelFileCreate(0x80016, 0xD, 0.8f, 0.8f, boardEnding1_PirateGuideMotions);
    MBGuideFaceCreate(boardEnding1_GuideObj, 2, 8, boardEnding1_PirateGuideFaceFile[0]);
    MBModelTempAllocFree(boardEnding1_GuideObj);
    MBModelDispOff(boardEnding1_GuideObj);
}

// Sound, sparks and light each time the swords hit each other.
void boardEnding1_PirateSwordHit(void) {
    Vec dir;
    Vec pos;
    Object *hero = HERO.player_obj;
    f32 frame;
    f32 angle;
    s32 hit = -1;
    s32 i;

    frame = Hu3DMotionTimeGet(boardEnding1_BowserObj->omObj1->model[0]);
    for (i = 0; i < 4; i++) {
        if (boardEnding1_PirateHitTime[i] <= frame && boardEnding1_PirateHitF[i] == 0) {
            hit = i;
            boardEnding1_PirateHitF[i] = 1;
        }
    }
    if (frame < boardEnding1_PirateHitTime[3] && boardEnding1_PirateHitF[3] == 1) {
        for (i = 0; i < 4; i++) {
            boardEnding1_PirateHitF[i] = 0;
        }
    }
    if (boardEnding1_PirateLightTimer == 0 && hit >= 0) {
        HuAudFXPlay(boardEnding1_PirateHitSe[rand8() & 3]);
        angle = MBVecAngleGet(&boardEnding1_BowserObj->rot);
        pos.x = boardEnding1_PirateHitPos[hit].x;
        pos.y = boardEnding1_PirateHitPos[hit].y;
        pos.z = boardEnding1_PirateHitPos[hit].z;
        MBVecRotateY(&pos, angle);
        pos.x += boardEnding1_BowserObj->coords.x;
        pos.y += boardEnding1_BowserObj->coords.y;
        pos.z += boardEnding1_BowserObj->coords.z;
        boardEnding1_SparkDrawStart(boardEnding1_SparkObj, pos.x, pos.y, pos.z, 9);
        boardEnding1_PirateLightTimer = 4;
        dir.x = boardEnding1_PirateHitPos[hit].x;
        dir.y = boardEnding1_PirateHitPos[hit].y;
        dir.z = boardEnding1_PirateHitPos[hit].z;
        MBVecNormalize(&dir);
        MBVecRotateY(&dir, angle);
        Hu3DModelLightDirSet(boardEnding1_BowserObj->omObj1->model[0], dir.x, dir.y, dir.z);
        Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 240, 150, 80);
        dir.x = boardEnding1_BowserObj->coords.x + boardEnding1_PirateHitPos[hit].x - hero->coords.x;
        dir.y = boardEnding1_BowserObj->coords.y + boardEnding1_PirateHitPos[hit].y - hero->coords.y;
        dir.z = boardEnding1_BowserObj->coords.z + boardEnding1_PirateHitPos[hit].z - hero->coords.z;
        MBVecNormalize(&dir);
        MBVecRotateY(&dir, MBVecAngleGet(&hero->rot) - 180.0f);
        Hu3DModelLightDirSet(hero->omObj1->model[0], dir.x, dir.y, dir.z);
        Hu3DModelLightColorSet(hero->omObj1->model[0], 240, 150, 80);
    }
    if (boardEnding1_PirateLightTimer != 0 && --boardEnding1_PirateLightTimer == 0) {
        Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 0, 0, 0);
        Hu3DModelLightColorSet(HERO.player_obj->omObj1->model[0], 0, 0, 0);
    }
}

