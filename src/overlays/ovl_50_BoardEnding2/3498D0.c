/*
 * The ending of Mystery Land: the hero solves the shadow riddle of Bowser, and his curse is gone.
 * The hero is the winner of the board. Every scene is a function; they run one after the other.
 */
#include "common.h"
#include "types.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/window.h"
#include "overlays/ovl_50.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "libfuncs.h"

/* a cloud of smoke that grows and fades out */
typedef struct SmokeWork {
    /* 0x00 */ f32 alpha;
    /* 0x04 */ f32 scaleStep;
    /* 0x08 */ f32 alphaStep;
    /* 0x0C */ Object *obj;
} SmokeWork; // sizeof 0x10

extern s32 *boardEnding2_MysteryMotionTbl[6]; // motions of each character
extern s32 boardEnding2_MysteryGuideMotions[5]; // motions of the guide
extern s32 boardEnding2_MysteryKoopaMotions[12]; // motions of the Koopa Troopa
extern s32 boardEnding2_MysteryGuideFaceFile[2]; // faces of the guide
extern s32 boardEnding2_MysteryKoopaFace; // face of the Koopa Troopa
extern s32 boardEnding2_MysteryBowserFaceFile[3]; // faces of Bowser
extern s32 boardEnding2_MysteryFriendMotions[4]; // motions of the three figures of scene 6
extern Vec boardEnding2_MysteryStatuePos; // place of the golden statue
extern ScenePath boardEnding2_MysteryKoopaPath; // way of the Koopa Troopa
extern Vec boardEnding2_MysteryKoopaMidPos; // place on this way
extern ScenePath boardEnding2_MysteryBowserPath; // way of Bowser
extern ScenePath boardEnding2_MysteryShadowPath; // way of the shadow of the winner
extern s32 boardEnding2_MysteryBowserMotions[6]; // motions of Bowser
extern Vec boardEnding2_MysteryHeroPos; // place of the winner
extern Vec boardEnding2_MysteryKoopaPos3; // place of the Koopa Troopa in scene 3
extern Vec boardEnding2_MysteryKoopaOutPos; // where the Koopa Troopa leaves
extern Vec boardEnding2_MysteryHeroPos3; // place of the winner in scene 3
extern char *boardEnding2_MysteryHandName[6]; // name of the hand in the model of each character
extern s32 boardEnding2_MysteryItemFile[6]; // thing each character holds
extern Vec boardEnding2_MysteryHeroGoalPos; // where the winner runs in scene 5
extern Vec boardEnding2_MysteryFriendPos1; // place of the first figure of scene 6
extern Vec boardEnding2_MysteryFriendPos2[2]; // places of the other two
extern omObjData *boardEnding2_MysteryStarObj; // the glittering star
extern s16 boardEnding2_MysterySe; // sound that plays

omObjData *boardEnding2_SmokeCreate(Vec *pos, f32 scaleStep, f32 alphaStep);
omObjData *boardEnding2_StarCreate(f32 x, f32 y, f32 z);
void boardEnding2_MysteryMain(void);
void boardEnding2_MysteryInit(void);
void boardEnding2_MysteryScene1(void);
void boardEnding2_MysteryScene2(void);
void boardEnding2_MysteryScene3(void);
void boardEnding2_MysteryScene4(void);
void boardEnding2_MysteryScene5(void);
void boardEnding2_MysteryScene6(void);
void boardEnding2_SmokeMain(omObjData *self);
void boardEnding2_UfoMain(omObjData *obj);
void boardEnding2_StarMain(omObjData *obj);
void boardEnding2_StarKill(omObjData *obj);

// Runs the scenes of the ending of Mystery Land.
void boardEnding2_MysteryMain(void) {
    Hu3DMatColScale = 0.6f;
    Hu3DAmbColScale = 0.6f;
    MBPlayerModelKill(boardEnding2_HeroNo);
    HmfSprInit(4);
    boardEnding2_MysteryScene1();
    boardEnding2_MysteryScene2();
    boardEnding2_MysteryScene3();
    boardEnding2_MysteryScene4();
    boardEnding2_MysteryScene5();
    boardEnding2_MysteryScene6();
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
}

// Loads the figures of the ending of Mystery Land.
void boardEnding2_MysteryInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == boardEnding2_HeroNo) {
            MBPlayerModelCreate(i, boardEnding2_MysteryMotionTbl[gPlayers[i].character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
            MBModelTempAllocFree(gPlayers[i].player_obj);
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 0, 2);
            Hu3DModelLightCreate(gPlayers[i].player_obj->omObj1->model[0], 1);
            MBModelDispOff(gPlayers[i].player_obj);
        }
    }
    boardEnding2_GuideObj = MBModelFileCreate(0x80023, 0xD, 0.8f, 0.8f, boardEnding2_MysteryGuideMotions);
    MBGuideFaceCreate(boardEnding2_GuideObj, 2, 8, boardEnding2_MysteryGuideFaceFile[0]);
    Hu3DModelLightCreate(boardEnding2_GuideObj->omObj1->model[0], 1);
    MBModelDispOff(boardEnding2_GuideObj);
}

// The Koopa Troopa can't solve the riddle of Bowser and is put into a stone; the shadow of the winner appears.
void boardEnding2_MysteryScene1(void) {
    Vec pos;
    s16 spoken[2]; // Unused in the game: the second one is set, but never read
    Object *statue;
    Object *stone;
    Object *shadow;
    Object *shadow2;
    s16 anim1;
    s16 anim2;
    s16 anim3;
    s16 sprite1;
    s16 sprite2;
    s16 sprite3;
    s32 window;
    s32 window2;
    s32 window3;
    s32 time;
    s32 i;
    s32 isBack;
    s32 delay;
    s16 started;
    s32 count; /* first: 1 when the two have met */
    f32 speed;

    MBModelKill(boardEnding2_GuideObj);
    boardEnding2_GuideObj = MBModelFileCreate(0x80023, 0xD, 0.8f, 0.8f, boardEnding2_MysteryGuideMotions);
    MBGuideFaceCreate(boardEnding2_GuideObj, 2, 8, boardEnding2_MysteryGuideFaceFile[0]);
    Hu3DModelLightCreate(boardEnding2_GuideObj->omObj1->model[0], 1);
    MBModelDispOff(boardEnding2_GuideObj);
    MBBackLoad(33);
    MBCameraNearFarSet(80.0f, 8000.0f);
    statue = MBModelFileCreate(0xA0204, 0, 1.5f, 0.0f, NULL);
    statue->coords.x = boardEnding2_MysteryStatuePos.x;
    statue->coords.y = boardEnding2_MysteryStatuePos.y;
    statue->coords.z = boardEnding2_MysteryStatuePos.z;
    boardEnding2_MysteryStarObj = boardEnding2_StarCreate(boardEnding2_MysteryStatuePos.x + 15.0f, boardEnding2_MysteryStatuePos.y + 230.0f, boardEnding2_MysteryStatuePos.z + 100.0f);
    boardEnding2_KoopaObj = MBModelFileCreate(0x8008B, 0xD, 1.0f, 1.3f, boardEnding2_MysteryKoopaMotions);
    MBGuideFaceCreate(boardEnding2_KoopaObj, 2, 7, boardEnding2_MysteryKoopaFace);
    Hu3DModelLightCreate(boardEnding2_KoopaObj->omObj1->model[0], 1);
    boardEnding2_KoopaObj->coords.x = boardEnding2_MysteryKoopaPath.start.x;
    boardEnding2_KoopaObj->coords.y = boardEnding2_MysteryKoopaPath.start.y;
    boardEnding2_KoopaObj->coords.z = boardEnding2_MysteryKoopaPath.start.z;
    MBVecDirGet(&boardEnding2_KoopaObj->coords, &boardEnding2_MysteryKoopaPath.end, &boardEnding2_KoopaObj->rot);
    boardEnding2_BowserObj = MBModelFileCreate(0x80060, 0xD, 1.0f, 3.0f, boardEnding2_MysteryBowserMotions);
    MBGuideFaceCreate(boardEnding2_BowserObj, 2, 9, boardEnding2_MysteryBowserFaceFile[0]);
    MBMotionSet(boardEnding2_BowserObj, 0, 2);
    Hu3DModelLightCreate(boardEnding2_BowserObj->omObj1->model[0], 1);
    boardEnding2_BowserObj->coords.x = boardEnding2_MysteryBowserPath.start.x;
    boardEnding2_BowserObj->coords.y = boardEnding2_MysteryBowserPath.start.y;
    boardEnding2_BowserObj->coords.z = boardEnding2_MysteryBowserPath.start.z;
    MBVecDirGet(&boardEnding2_BowserObj->coords, &boardEnding2_KoopaObj->coords, &boardEnding2_BowserObj->rot);
    stone = MBModelFileCreate(0xA0205, 0, 1.0f, 0.0f, NULL);
    stone->coords.x = 0.0f;
    stone->coords.y = 2000.0f;
    stone->coords.z = 0.0f;
    shadow = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow);
    shadow->coords.x = boardEnding2_MysteryShadowPath.start.x;
    shadow->coords.y = boardEnding2_MysteryShadowPath.start.y;
    shadow->coords.z = boardEnding2_MysteryShadowPath.start.z;
    shadow->flags |= 4;
    shadow2 = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow2);
    shadow2->coords.x = boardEnding2_MysteryShadowPath.start.x;
    shadow2->coords.y = boardEnding2_MysteryShadowPath.start.y;
    shadow2->coords.z = boardEnding2_MysteryShadowPath.start.z;
    shadow2->flags |= 4;
    anim1 = espFileLoad(0xA01FA);
    anim2 = espFileLoad(0xA01FC);
    anim3 = espFileLoad(0xA01FE);
    sprite1 = InitEspriteSlot(anim1, 0, 1);
    sprite2 = InitEspriteSlot(anim2, 0, 1);
    sprite3 = InitEspriteSlot(anim3, 0, 1);
    espDispOff(sprite1);
    espDispOff(sprite2);
    espDispOff(sprite3);
    pos.x = boardEnding2_MysteryStatuePos.x;
    pos.y = 150.0f;
    pos.z = boardEnding2_MysteryStatuePos.z;
    MBCameraZoomPosMove(&pos, 3.0f, 3.0f, 1);
    boardEnding2_KoopaObj->coords.x = boardEnding2_MysteryKoopaPath.end.x;
    boardEnding2_KoopaObj->coords.y = boardEnding2_MysteryKoopaPath.end.y;
    boardEnding2_KoopaObj->coords.z = boardEnding2_MysteryKoopaPath.end.z;
    MBVecDirGet(&boardEnding2_KoopaObj->coords, &boardEnding2_MysteryStatuePos, &boardEnding2_KoopaObj->rot);
    InitFadeIn(3, 16);
    HuPrcSleep(16);
    HuPrcSleep(20);
    boardEnding2_MysteryStarObj->work[0] = 1;
    MBCameraZoomPosMove(&pos, 3.0f, 1.0f, 30);
    HuPrcSleep(30);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x321);
    window = MBWinBlankCreate(80, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x321, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(15);
    HuAudFXPlay(0xE7);
    HuPrcSleep(35);
    HuWinKill(window);
    isBack = 0;
    time = 0;
    count = 0;
    while (MBModelMoveStepKeep(boardEnding2_BowserObj, &boardEnding2_MysteryBowserPath.end, 18.0f) == 0) {
        if (time == 15) {
            PlayMusic(0x3C);
            HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x322);
            window = MBWinBlankCreate(40, 45, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
            HuWinMesSet(window, 0x322, -1, -1);
            HuAudFXPlay(0x123);
        }
        if (time >= 15) {
            MBModelTurnStep(boardEnding2_KoopaObj, &boardEnding2_BowserObj->coords, 10.0f);
        }
        if (time >= 35) {
            if (MBModelTurnStep(boardEnding2_KoopaObj, &boardEnding2_BowserObj->coords, 10.0f) == 1 && count == 0) {
                count = 1;
                MBMotionShiftSet(boardEnding2_KoopaObj, 4, 0, 4, 2);
                HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x323);
                window2 = MBWinBlankCreate(200, 70, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
                HuWinMesSet(window2, 0x323, -1, -1);
                HuAudFXPlay(0xE7);
            }
            if (count == 1) {
                if (MBModelMoveStep(boardEnding2_KoopaObj, &boardEnding2_MysteryKoopaMidPos, 10.0f) == 1 && isBack == 0) {
                    MBMotionShiftSet(boardEnding2_KoopaObj, 3, 0, 8, 2);
                    isBack = 1;
                }
            }
        }
        if (time == 65) {
            HuWinKill(window);
        }
        time++;
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 4, 2);
    MBGuideFaceSet(boardEnding2_BowserObj, boardEnding2_MysteryBowserFaceFile[2]);
    HuPrcSleep(15);
    HuWinKill(window2);
    HuPrcSleep(20);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x324);
    window = MBWinBlankCreate(50, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x324, -1, -1);
    HuAudFXPlay(0x125);
    HuPrcSleep(35);
    HuWinKill(window);
    MBGuideFaceSet(boardEnding2_BowserObj, boardEnding2_MysteryBowserFaceFile[0]);
    while (MBModelTurnStep(boardEnding2_BowserObj, &Hu3DCameraCur->pos, 8.0f) == 0) {
        HuPrcVSleep();
    }
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x326);
    window = MBWinBlankCreate(32, 170, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x326, -1, -1);
    HuAudFXPlay(0x123);
    HuPrcSleep(20);
    MBMotionShiftSet(boardEnding2_KoopaObj, -1, 0, 4, 2);
    window3 = MBWinBlankCreate(136, 40, 48, 48);
    espPosSet(sprite1, 160, 64);
    espDispOn(sprite1);
    HuAudFXPlay(0x3F7);
    boardEnding2_MysterySe = HuAudFXPlay(0x3F8);
    HuPrcSleep(10);
    while (MBModelTurnStep(boardEnding2_KoopaObj, &Hu3DCameraCur->pos, 15.0f) == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(50);
    HuAudFXStop(boardEnding2_MysterySe);
    MBMotionShiftSet(boardEnding2_KoopaObj, 5, 0, 4, 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x327);
    window2 = MBWinBlankCreate(200, 100, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window2, 0x327, -1, -1);
    HuAudFXPlay(0xE7);
    while (MBModelTurnStep(boardEnding2_BowserObj, &boardEnding2_KoopaObj->coords, 6.0f) == 0) {
        HuPrcVSleep();
    }
    MBGuideFaceSet(boardEnding2_BowserObj, boardEnding2_MysteryBowserFaceFile[2]);
    HuPrcSleep(25);
    HuWinKill(window2);
    MBMotionShiftSet(boardEnding2_KoopaObj, 6, 0, 4, 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x328);
    window2 = MBWinBlankCreate(200, 100, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window2, 0x328, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(20);
    for (i = 0; i < 5; i++) {
        espScaleSet(sprite1, 1.0f - i * 0.2f, 1.0f);
        HuPrcVSleep();
    }
    espDispOff(sprite1);
    espDispOn(sprite2);
    espPosSet(sprite2, 160, 64);
    for (i = 0; i < 5; i++) {
        espScaleSet(sprite2, i * 0.2f, 1.0f);
        HuPrcVSleep();
    }
    espScaleSet(sprite2, 1.0f, 1.0f);
    HuPrcSleep(25);
    espDispOn(sprite3);
    espPosSet(sprite3, 160, 64);
    HuAudFXPlay(0x3F3);
    HuPrcSleep(20);
    HuWinKill(window);
    HuWinKill(window2);
    HuWinKill(window3);
    espDispOff(sprite2);
    espDispOff(sprite3);
    MBMotionShiftSet(boardEnding2_KoopaObj, -1, 0, 2, 2);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x329);
    window = MBWinBlankCreate(28, 40, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x329, -1, -1);
    MBMotionShiftSet(boardEnding2_BowserObj, 1, 0, 4, 0);
    stone->coords.x = boardEnding2_KoopaObj->coords.x;
    stone->coords.y = 500.0f;
    stone->coords.z = boardEnding2_KoopaObj->coords.z;
    HuAudFXPlay(0x123);
    HuPrcSleep(25);
    stone->rot = boardEnding2_KoopaObj->rot;
    speed = 1.3f;
    while (TRUE) {
        stone->coords.y -= speed;
        speed *= 1.2f;
        if (stone->coords.y <= 0.0f) {
            break;
        }
        HuPrcVSleep();
    }
    MBMotionSet(boardEnding2_KoopaObj, 0, 1);
    stone->coords.y = 0.0f;
    HuAudFXPlay(0x3F6);
    HuPrcSleep(15);
    MBMotionShiftSet(boardEnding2_BowserObj, 4, 0, 4, 2);
    HuPrcSleep(25);
    HuWinKill(window);
    while (MBModelMoveStepKeep(shadow, &boardEnding2_MysteryShadowPath.end, 10.0f) == 0) {
        MBModelMoveStepKeep(shadow2, &boardEnding2_MysteryShadowPath.end, 10.0f);
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    delay = 30;
    spoken[0] = spoken[1] = 0;
    started = 0;
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 12, 2);
    MBGuideFaceSet(boardEnding2_BowserObj, boardEnding2_MysteryBowserFaceFile[0]);
    while (TRUE) {
        count = 0;
        if (MBModelTurnStep(boardEnding2_BowserObj, &shadow->coords, 6.0f) != 0) {
            count = 1;
            if (spoken[0] == 0) {
                spoken[0] = 1;
                HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x32A);
                window = MBWinBlankCreate(120, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
                HuWinMesSet(window, 0x32A, -1, -1);
                HuAudFXPlay(0x125);
            }
        }
        if (delay == 0) {
            if (started == 0) {
                started = 1;
            }
            count += MBModelTurnStep(boardEnding2_KoopaObj, &shadow->coords, 10.0f) != 0;
            stone->rot = boardEnding2_KoopaObj->rot;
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
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x32B);
    window2 = MBWinBlankCreate(126, 90, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window2, 0x32B, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(80);
    HuWinKill(window);
    HuWinKill(window2);
    MBModelKill(statue);
    MBModelDispOff(boardEnding2_BowserObj);
    MBModelDispOff(boardEnding2_KoopaObj);
    MBModelKill(stone);
    MBModelKill(shadow2);
    MBModelKill(shadow);
    espKill(sprite1);
    espKill(sprite2);
    espKill(sprite3);
    SprAnimKill(anim1);
    SprAnimKill(anim2);
    SprAnimKill(anim3);
    MBBackKill();
}

// The winner stands there.
void boardEnding2_MysteryScene2(void) {
    Vec shift;
    Object *hero;
    s32 window;

    MBBackLoad(34);
    MBCameraNearFarSet(80.0f, 8000.0f);
    boardEnding2_MysteryStarObj->work[0] = 0;
    MBPlayerModelCreate(boardEnding2_HeroNo, boardEnding2_MysteryMotionTbl[HERO.character], 2);
    MBPlayerEyeMotionCreate(&HERO, 2, 11);
    MBModelTempAllocFree(HERO.player_obj);
    HERO.flags |= 2;
    Hu3DModelLightCreate(HERO.player_obj->omObj1->model[0], 1);
    hero = HERO.player_obj;
    hero->coords.x = boardEnding2_MysteryHeroPos.x;
    hero->coords.y = boardEnding2_MysteryHeroPos.y;
    hero->coords.z = boardEnding2_MysteryHeroPos.z;
    MBModelDispOn(hero);
    shift.x = 0.0f;
    shift.y = 105.0f;
    shift.z = 0.0f;
    MBCameraZoomPosMove(&shift, 3.0f, 1.0f, 8);
    PlayMusic(0x3B);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x32C);
    window = MBWinBlankCreate(45, 40, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, 0x32C, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(15);
    HuAudFXPlay(0xE7);
    HuPrcSleep(45);
    HuWinKill(window);
    MBModelDispOff(hero);
    MBBackKill();
}

// The Koopa Troopa hops away in the stone and Bowser asks the winner.
void boardEnding2_MysteryScene3(void) {
    Object *hero;
    Object *statue;
    Object *stone;
    s32 window;
    s32 window2;
    s16 anim;
    s16 sprite;
    f32 hop;

    MBBackLoad(33);
    MBCameraNearFarSet(80.0f, 8000.0f);
    boardEnding2_MysteryStarObj->work[0] = 1;
    anim = espFileLoad(0xA01FA);
    sprite = InitEspriteSlot(anim, 0, 1);
    espDispOff(sprite);
    statue = MBModelFileCreate(0xA0204, 0, 1.5f, 0.0f, NULL);
    statue->coords.x = boardEnding2_MysteryStatuePos.x;
    statue->coords.y = boardEnding2_MysteryStatuePos.y;
    statue->coords.z = boardEnding2_MysteryStatuePos.z;
    stone = MBModelFileCreate(0xA0205, 0, 1.0f, 0.0f, NULL);
    stone->coords.x = 0.0f;
    stone->coords.y = 2000.0f;
    stone->coords.z = 0.0f;
    hero = HERO.player_obj;
    stone->coords = boardEnding2_KoopaObj->coords;
    stone->rot = boardEnding2_KoopaObj->rot;
    MBModelDispOn(boardEnding2_KoopaObj);
    MBModelDispOn(boardEnding2_BowserObj);
    boardEnding2_KoopaObj->coords.x = boardEnding2_MysteryKoopaPos3.x;
    boardEnding2_KoopaObj->coords.y = boardEnding2_MysteryKoopaPos3.y;
    boardEnding2_KoopaObj->coords.z = boardEnding2_MysteryKoopaPos3.z;
    stone->coords = boardEnding2_KoopaObj->coords;
    hero->coords.x = boardEnding2_MysteryHeroPos3.x;
    hero->coords.y = boardEnding2_MysteryHeroPos3.y;
    hero->coords.z = boardEnding2_MysteryHeroPos3.z;
    MBVecDirGet(&hero->coords, &boardEnding2_BowserObj->coords, &hero->rot);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x32D);
    window = MBWinBlankCreate(24, 35, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x32D, -1, -1);
    HuAudFXPlay(0x125);
    hop = 14.0f;
    while (MBModelMoveStepKeep(boardEnding2_KoopaObj, &boardEnding2_MysteryKoopaOutPos, 20.0f) != 1) {
        boardEnding2_KoopaObj->velocity.x += hop;
        hop -= 2.0f;
        if (boardEnding2_KoopaObj->velocity.x <= 0.0f) {
            boardEnding2_KoopaObj->velocity.x = 0.0f;
            hop = 14.0f;
        }
        stone->coords.x = boardEnding2_KoopaObj->coords.x;
        stone->coords.y = boardEnding2_KoopaObj->coords.y;
        stone->coords.z = boardEnding2_KoopaObj->coords.z;
        stone->velocity.x = boardEnding2_KoopaObj->velocity.x;
        HuPrcVSleep();
    }
    HuWinKill(window);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x32E);
    window = MBWinBlankCreate(32, 170, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x32E, -1, -1);
    HuAudFXPlay(0x123);
    HuPrcSleep(20);
    window2 = MBWinBlankCreate(136, 40, 48, 48);
    espPosSet(sprite, 160, 64);
    espDispOn(sprite);
    HuAudFXPlay(0x3F7);
    HuPrcSleep(30);
    boardEnding2_MysterySe = HuAudFXPlay(0x3F8);
    HuPrcSleep(20);
    HuWinKill(window);
    HuWinKill(window2);
    espKill(sprite);
    SprAnimKill(anim);
    MBModelDispOff(boardEnding2_BowserObj);
    MBModelDispOff(boardEnding2_KoopaObj);
    MBModelKill(stone);
    MBModelKill(statue);
    MBBackKill();
}

// The winner has an idea.
void boardEnding2_MysteryScene4(void) {
    Vec shift;
    Object *hero;
    s16 anim;
    s16 sprite;

    MBBackLoad(34);
    MBCameraNearFarSet(80.0f, 8000.0f);
    boardEnding2_MysteryStarObj->work[0] = 0;
    anim = espFileLoad(0xA01FD);
    sprite = InitEspriteSlot(anim, 0, 1);
    espDispOff(sprite);
    hero = HERO.player_obj;
    MBModelDispOn(hero);
    hero->coords.x = boardEnding2_MysteryHeroPos.x;
    hero->coords.y = boardEnding2_MysteryHeroPos.y;
    hero->coords.z = boardEnding2_MysteryHeroPos.z;
    MBVecDirGet(&hero->coords, &Hu3DCameraCur->pos, &hero->rot);
    MBMotionSet(hero, 4, 2);
    HuPrcSleep(60);
    shift.x = 0.0f;
    shift.y = 105.0f;
    shift.z = 0.0f;
    MBCameraZoomPosMove(&shift, 1.0f, 2.0f, 8);
    MBMotionShiftSet(hero, 7, 0, 4, 0);
    HuPrcSleep(4);
    espDispOn(sprite);
    espPosSet(sprite, 160, 40);
    HuAudFXPlay(0x400);
    HuPrcSleep(20);
    espKill(sprite);
    SprAnimKill(anim);
    MBBackKill();
}

// The winner points at Bowser: the shadow is his.
void boardEnding2_MysteryScene5(void) {
    Vec rot;
    Object *hero;
    Object *statue;
    s32 window;
    s32 window2;
    s32 i;
    s16 anim1;
    s16 anim2;
    s16 sprite1;
    s16 sprite2;
    s16 item;

    MBBackLoad(33);
    MBCameraNearFarSet(80.0f, 8000.0f);
    boardEnding2_MysteryStarObj->work[0] = 1;
    hero = HERO.player_obj;
    anim1 = espFileLoad(0xA01FA);
    anim2 = espFileLoad(0xA01FB);
    sprite1 = InitEspriteSlot(anim1, 0, 1);
    sprite2 = InitEspriteSlot(anim2, 0, 1);
    espDispOff(sprite1);
    espDispOff(sprite2);
    item = ModelRead3(boardEnding2_MysteryItemFile[HERO.character], 0x6BD);
    Hu3DModelLightCreate(item, 1);
    statue = MBModelFileCreate(0xA0204, 0, 1.5f, 0.0f, NULL);
    statue->coords.x = boardEnding2_MysteryStatuePos.x;
    statue->coords.y = boardEnding2_MysteryStatuePos.y;
    statue->coords.z = boardEnding2_MysteryStatuePos.z;
    hero->coords.x = boardEnding2_MysteryHeroPos3.x;
    hero->coords.y = boardEnding2_MysteryHeroPos3.y;
    hero->coords.z = boardEnding2_MysteryHeroPos3.z;
    MBVecDirGet(&hero->coords, &boardEnding2_BowserObj->coords, &hero->rot);
    MBModelDispOn(boardEnding2_BowserObj);
    window2 = MBWinBlankCreate(136, 40, 48, 48);
    espPosSet(sprite1, 160, 64);
    espDispOn(sprite1);
    MBMotionSet(hero, 2, 2);
    MBVecDirGet(&hero->coords, &boardEnding2_MysteryHeroGoalPos, &hero->rot);
    while (MBModelMoveStepKeep(hero, &boardEnding2_MysteryHeroGoalPos, 20.0f) == 0) {
        MBModelTurnStep(boardEnding2_BowserObj, &hero->coords, 8.0f);
        HuPrcVSleep();
    }
    while (MBModelTurnStep(hero, &boardEnding2_BowserObj->coords, 10.0f) == 0) {
        MBModelTurnStep(boardEnding2_BowserObj, &hero->coords, 8.0f);
        HuPrcVSleep();
    }
    MBMotionShiftSet(hero, -1, 0, 4, 2);
    rot = hero->rot;
    HuPrcSleep(20);
    MBMotionShiftSet(hero, 8, 0, 4, 0);
    HuPrcSleep(10);
    Hu3DModelObjLink(item, boardEnding2_MysteryHandName[HERO.character], hero->omObj1->model[0], boardEnding2_MysteryHandName[HERO.character]);
    for (i = 0; i < 5; i++) {
        espScaleSet(sprite1, 1.0f - i * 0.2f, 1.0f);
        HuPrcVSleep();
    }
    espDispOff(sprite1);
    espDispOn(sprite2);
    espPosSet(sprite2, 160, 64);
    for (i = 0; i < 5; i++) {
        espScaleSet(sprite2, i * 0.2f, 1.0f);
        HuPrcVSleep();
    }
    espScaleSet(sprite2, 1.0f, 1.0f);
    HuPrcSleep(10);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x32F);
    window = MBWinBlankCreate(24, 35, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x32F, -1, -1);
    HuAudFXPlay(0x122);
    HuPrcSleep(30);
    HuWinKill(window);
    HuWinKill(window2);
    MBModelKill(statue);
    espKill(sprite1);
    espKill(sprite2);
    SprAnimKill(anim1);
    SprAnimKill(anim2);
    MBModelKill(hero);
    Hu3DModelKill(item);
    MBBackKill();
    MBPlayerModelCreate(boardEnding2_HeroNo, boardEnding2_MysteryMotionTbl[HERO.character], 2);
    MBPlayerEyeMotionCreate(&HERO, 2, 11);
    HERO.flags |= 2;
    MBMotionSet(HERO.player_obj, 0, 2);
    Hu3DModelLightCreate(HERO.player_obj->omObj1->model[0], 1);
    MBModelDispOff(HERO.player_obj);
    HERO.player_obj->coords.x = boardEnding2_MysteryHeroGoalPos.x;
    HERO.player_obj->coords.y = boardEnding2_MysteryHeroGoalPos.y;
    HERO.player_obj->coords.z = boardEnding2_MysteryHeroGoalPos.z;
    HERO.player_obj->rot = rot;
}

// Text that the tables of this overlay point to
const char boardEnding2_Str_c005_000_bmerge4[] = "c005_000-bmerge4";
const char boardEnding2_Str_Luigi1_migi_te1_2[] = "Luigi1-migi-te1_2";
const char boardEnding2_Str_c003_000_bmerge1_13_1[] = "c003_000-bmerge1_13_1";
const char boardEnding2_Str_C002_000b_bmerge14[] = "C002_000b-bmerge14";
const char boardEnding2_Str_c001_000_migi_te2_2[] = "c001_000-migi-te2_2";
const char boardEnding2_Str_migi_te2_4[] = "migi-te2_4";
const char boardEnding2_Str_Empty[] = "";

// Bowser is beaten. A figure comes out of the statue, two friends fetch it and a UFO flies away.
void boardEnding2_MysteryScene6(void) {
    Object *objs[3]; /* the figure from the statue and its two friends */
    Vec pos;
    Vec dir;
    Vec2f screen;
    Object *hero;
    Object *statue;
    Object *shadow;
    Object *light;
    Object *ufo;
    omObjData *turn;
    s32 window;
    s32 i;
    s32 j;
    s16 anim;
    s16 sprite;
    f32 scale;
    f32 temp; /* the x position, the angle, then the speed */
    f32 radius;
    f32 size;
    f32 size2;
    f32 y;

    MBBackLoad(36);
    MBCameraNearFarSet(80.0f, 8000.0f);
    boardEnding2_MysteryStarObj->work[0] = 0;
    hero = HERO.player_obj;
    y = -100.0f;
    boardEnding2_BowserObj->coords.x = 0.0f;
    boardEnding2_BowserObj->coords.y = y;
    boardEnding2_BowserObj->coords.z = 3500.0f;
    MBVecDirGet(&boardEnding2_BowserObj->coords, &Hu3DCameraCur->pos, &boardEnding2_BowserObj->rot);
    MBMotionSet(boardEnding2_BowserObj, 2, 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x330);
    window = MBWinBlankCreate((320 - boardEnding2_MesSize[0]) / 2, 35, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x330, -1, -1);
    HuAudFXPlay(0x3F9);
    HuAudFXPlay(0x124);
    scale = 1.0f;
    for (i = 0; i < 40; i++) {
        boardEnding2_BowserObj->omObj1->rot.z -= 10.0f;
        if (boardEnding2_BowserObj->omObj1->rot.z < 0.0f) {
            boardEnding2_BowserObj->omObj1->rot.z += 360.0f;
        }
        scale -= 0.02;
        radius = scale * 100.0f;
        temp = sindf(boardEnding2_BowserObj->omObj1->rot.z) * radius;
        y = -cosdf(boardEnding2_BowserObj->omObj1->rot.z) * radius;
        boardEnding2_BowserObj->coords.x = temp;
        boardEnding2_BowserObj->coords.y = y;
        boardEnding2_BowserObj->coords.z = 3500.0f;
        boardEnding2_BowserObj->scale.x = boardEnding2_BowserObj->scale.y = boardEnding2_BowserObj->scale.z = scale;
        HuPrcVSleep();
    }
    boardEnding2_BowserObj->omObj1->rot.z = 0.0f;
    boardEnding2_BowserObj->scale.x = boardEnding2_BowserObj->scale.y = boardEnding2_BowserObj->scale.z = 1.0f;
    MBModelDispOff(boardEnding2_BowserObj);
    MBBackKill();
    HuWinKill(window);
    MBBackLoad(33);
    MBCameraNearFarSet(80.0f, 20000.0f);
    boardEnding2_MysteryStarObj->work[0] = 1;
    statue = MBModelFileCreate(0xA0204, 0, 1.5f, 0.0f, NULL);
    HmfModelObjAttrSet(statue->omObj1->model[0], 0x22000, 0x20000);
    Hu3DModelRemakeStatic(statue->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(statue->omObj1->model[0]);
    statue->coords.x = boardEnding2_MysteryStatuePos.x;
    statue->coords.y = boardEnding2_MysteryStatuePos.y;
    statue->coords.z = boardEnding2_MysteryStatuePos.z;
    boardEnding2_BowserObj->coords.x = boardEnding2_MysteryBowserPath.end.x;
    boardEnding2_BowserObj->coords.y = boardEnding2_MysteryBowserPath.end.y;
    boardEnding2_BowserObj->coords.z = boardEnding2_MysteryBowserPath.end.z;
    MBVecDirGet(&boardEnding2_BowserObj->coords, &boardEnding2_MysteryHeroPos3, &boardEnding2_BowserObj->rot);
    MBMotionSet(boardEnding2_BowserObj, 3, 0);
    Hu3DMotionTimeSet(boardEnding2_BowserObj->omObj1->model[0], Hu3DModelMotionMaxTimeGet(boardEnding2_BowserObj->omObj1->model[0]));
    MBModelDispOn(boardEnding2_BowserObj);
    MBModelDispOn(hero);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x331);
    window = MBWinBlankCreate((320 - boardEnding2_MesSize[0]) / 2, 35, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x331, -1, -1);
    HuAudFXPlay(0x3FA);
    temp = MBVecAngleGet(&boardEnding2_BowserObj->rot);
    scale = 1.0f;
    while (TRUE) {
        boardEnding2_BowserObj->rot.x = sindf(temp);
        boardEnding2_BowserObj->rot.y = 0.0f;
        boardEnding2_BowserObj->rot.z = cosdf(temp);
        temp += 20.0f;
        if (temp >= 360.0f) {
            temp -= 360.0f;
        }
        scale -= 0.025;
        boardEnding2_BowserObj->scale.x = boardEnding2_BowserObj->scale.y = boardEnding2_BowserObj->scale.z = scale;
        if (scale <= 0.2f) {
            break;
        }
        HuPrcVSleep();
    }
    pos.x = boardEnding2_BowserObj->coords.x;
    pos.y = boardEnding2_BowserObj->coords.y;
    pos.z = boardEnding2_BowserObj->coords.z;
    boardEnding2_SmokeCreate(&pos, 0.4f, 20.0f);
    MBModelDispOff(boardEnding2_BowserObj);
    HuWinKill(window);
    HuPrcSleep(60);
    objs[0] = MBModelFileCreate(0x800D5, 0xD, 1.0f, 1.0f, boardEnding2_MysteryFriendMotions);
    MBMotionSet(objs[0], 0, 2);
    Hu3DModelLightCreate(objs[0]->omObj1->model[0], 1);
    objs[0]->coords.x = boardEnding2_MysteryFriendPos1.x;
    objs[0]->coords.y = 0.0f;
    objs[0]->coords.z = boardEnding2_MysteryFriendPos1.z;
    objs[0]->velocity.x = boardEnding2_MysteryFriendPos1.y;
    boardEnding2_StarKill(boardEnding2_MysteryStarObj);
    temp = 3.0f;
    pos.x = boardEnding2_MysteryStatuePos.x - 30.0f;
    pos.y = 20.0f;
    pos.z = boardEnding2_MysteryStatuePos.z + 20.0f;
    boardEnding2_SmokeCreate(&pos, 0.2f, 8.0f);
    pos.x = boardEnding2_MysteryStatuePos.x + 30.0f;
    pos.y = 40.0f;
    pos.z = boardEnding2_MysteryStatuePos.z + 20.0f;
    boardEnding2_SmokeCreate(&pos, 0.2f, 9.0f);
    pos.x = boardEnding2_MysteryStatuePos.x + 5.0f;
    pos.y = 10.0f;
    pos.z = boardEnding2_MysteryStatuePos.z + 20.0f;
    boardEnding2_SmokeCreate(&pos, 0.3f, 8.5f);
    HmfLightDirSet(1, -68.0f, 22.0f, -96.0f);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 184, 184, 184);
    Hu3DModelLightColorSet(objs[0]->omObj1->model[0], 184, 184, 184);
    Hu3DModelLightDirSet(hero->omObj1->model[0], 61.0f, 69.0f, 75.0f);
    Hu3DModelLightDirSet(objs[0]->omObj1->model[0], 61.0f, 69.0f, 75.0f);
    HuAudFXPlay(0x3F5);
    for (i = 0; i < 30; i++) {
        MBModelTurnStep(hero, &statue->coords, 10.0f);
        Hu3DModelExplodeSet(statue->omObj1->model[0], i * (1.0f / 30.0f), i * 0.3f, 2);
        Hu3DExplodeSpinAngle += 24.0f;
        if (Hu3DExplodeSpinAngle >= 360.0f) {
            Hu3DExplodeSpinAngle -= 360.0f;
        }
        objs[0]->velocity.x -= temp;
        temp *= 1.2f;
        if (objs[0]->velocity.x < 0.0f) {
            objs[0]->velocity.x = 0.0f;
        }
        HuPrcVSleep();
    }
    MBModelKill(statue);
    MBMotionShiftSet(objs[0], -1, 0, 4, 2);
    HuPrcSleep(20);
    while (MBModelTurnStep(objs[0], &hero->coords, 8.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(objs[0], 1, 0, 4, 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x332);
    window = MBWinBlankCreate(60, 60, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x332, -1, -1);
    HuAudFXPlay(0xE3);
    HuPrcSleep(30);
    HuWinKill(window);
    MBMotionShiftSet(objs[0], -1, 0, 4, 2);
    shadow = MBModelFileCreate(0xD, 0, 1.0f, 0.0f, NULL);
    shadow->coords.x = boardEnding2_MysteryFriendPos1.x;
    shadow->coords.y = 0.0f;
    shadow->coords.z = boardEnding2_MysteryFriendPos1.z;
    shadow->scale.x = shadow->scale.z = 0.0f;
    MBVecDirGet(&shadow->coords, &Hu3DCameraCur->pos, &shadow->rot);
    MBMotionShiftSet(objs[0], 2, 0, 4, 0);
    MBMotionShiftSet(hero, 9, 0, 4, 4);
    HuAudFXPlay(0x3FF);
    for (i = 0; i < 30; i++) {
        shadow->scale.x = shadow->scale.z = i * 0.5f;
        Hu3DModelLightColorSet(hero->omObj1->model[0], 184.0f - i * (184.0f / 30.0f), 184.0f - i * (184.0f / 30.0f), 184.0f - i * (184.0f / 30.0f));
        Hu3DModelLightColorSet(objs[0]->omObj1->model[0], 184.0f - i * (184.0f / 30.0f), 184.0f - i * (184.0f / 30.0f), 184.0f - i * (184.0f / 30.0f));
        HuPrcVSleep();
    }
    light = MBModelCreate(0x8B, NULL);
    light->coords.x = boardEnding2_MysteryFriendPos1.x;
    light->coords.y = 0.0f;
    light->coords.z = boardEnding2_MysteryFriendPos1.z;
    MBVecDirGet(&light->coords, &Hu3DCameraCur->pos, &light->rot);
    for (i = 1; i < 3; i++) {
        objs[i] = MBModelFileCreate(0x800D5, 0xD, 1.0f, 1.0f, boardEnding2_MysteryFriendMotions);
        MBMotionSet(objs[i], -1, 2);
        Hu3DModelLightCreate(objs[i]->omObj1->model[0], 1);
        Hu3DModelLightColorSet(objs[i]->omObj1->model[0], 60, 60, 255);
        Hu3DModelLightDirSet(objs[i]->omObj1->model[0], 69.0f, 69.0f, 69.0f);
        objs[i]->coords.x = boardEnding2_MysteryFriendPos2[i - 1].x;
        objs[i]->coords.y = 0.0f;
        objs[i]->coords.z = boardEnding2_MysteryFriendPos2[i - 1].z;
        MBVecDirGet(&objs[i]->coords, &hero->coords, &objs[i]->rot);
        objs[i]->velocity.x = 720.0f;
    }
    Hu3DModelLightColorSet(objs[0]->omObj1->model[0], 60, 60, 255);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 60, 60, 255);
    Hu3DModelLightDirSet(objs[0]->omObj1->model[0], 69.0f, 69.0f, 69.0f);
    Hu3DModelLightDirSet(hero->omObj1->model[0], -110.0f, 47.0f, -6.0f);
    HuAudFXPlay(0x3EB);
    boardEnding2_MysterySe = HuAudFXPlay(0x3F4);
    for (i = 2; i < 90; i += 3) {
        light->scale.x = i / 30.0f;
        light->scale.y = 4.0f;
        light->scale.z = i / 30.0f;
        HuPrcVSleep();
    }
    MBMotionShiftSet(objs[0], -1, 0, 10, 2);
    MBMotionShiftSet(hero, 0, 0, 10, 2);
    light->scale.x = light->scale.z = 3.0f;
    for (i = 0; i < 30; i++) {
        for (j = 1; j < 3; j++) {
            objs[j]->velocity.x -= 24.0f;
            if (objs[j]->velocity.x < 0.0f) {
                objs[j]->velocity.x = 0.0f;
            }
        }
        HuPrcVSleep();
    }
    for (i = 1; i < 3; i++) {
        objs[i]->scale.x = objs[i]->scale.z = 1.0f;
    }
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x333);
    window = MBWinBlankCreate(80, 60, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x333, -1, -1);
    HuAudFXPlay(0x3FB);
    HuAudFXPlay(0x3FC);
    HuPrcSleep(10);
    MBMotionShiftSet(objs[1], 1, 0, 2, 0);
    MBMotionShiftSet(objs[2], 1, 0, 2, 0);
    HuPrcSleep(20);
    MBMotionShiftSet(objs[1], -1, 0, 4, 2);
    MBMotionShiftSet(objs[2], -1, 0, 4, 2);
    HuPrcSleep(30);
    HuWinKill(window);
    HuPrcSleep(20);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x334);
    window = MBWinBlankCreate(120, 100, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x334, -1, -1);
    HuAudFXPlay(0x3FD);
    HuPrcSleep(35);
    HuWinKill(window);
    HuAudFXPlay(0x401);
    MBMotionShiftSet(hero, 9, 0, 4, 4);
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 3; j++) {
            objs[j]->velocity.x += 24.0f;
            if (objs[j]->velocity.x > 720.0f) {
                objs[j]->velocity.x = 720.0f;
            }
        }
        HuPrcVSleep();
    }
    for (i = 90; i >= 3; i -= 3) {
        light->scale.x = i / 30.0f;
        light->scale.y = 4.0f;
        light->scale.z = i / 30.0f;
        HuPrcVSleep();
    }
    light->scale.x = light->scale.z = 0.0f;
    Hu3DModelLightColorSet(hero->omObj1->model[0], 0, 0, 0);
    for (i = 0; i < 3; i++) {
        MBModelKill(objs[i]);
    }
    MBModelKill(light);
    Hu3DModelLightDirSet(hero->omObj1->model[0], 61.0f, 69.0f, 75.0f);
    for (i = 0; i < 30; i++) {
        shadow->scale.x = shadow->scale.z = 15.0f - i * 0.5f;
        Hu3DModelLightColorSet(hero->omObj1->model[0], i * (184.0f / 30.0f), i * (184.0f / 30.0f), i * (184.0f / 30.0f));
        HuPrcVSleep();
    }
    Hu3DModelLightColorSet(hero->omObj1->model[0], 184, 184, 184);
    MBModelKill(shadow);
    ufo = MBModelFileCreate(0xA0203, 0, 1.0f, 0.0f, NULL);
    ufo->coords.x = 0.0f;
    ufo->coords.y = 0.0f;
    ufo->coords.z = -5200.0f;
    ufo->omObj1->rot.x = -90.0f;
    turn = omAddObj(500, 0, 0, -1, boardEnding2_UfoMain);
    turn->rot.z = 0.0f;
    turn->work[0] = 0;
    turn->data = ufo;
    MBModelDispOff(hero);
    MBBackKill();
    MBBackLoad(64);
    MBCameraNearFarSet(80.0f, 20000.0f);
    MBBackDecodeOff();
    Hu3DBGColorSet(50, 67, 149);
    for (i = 0; i < 45; i++) {
        ufo->coords.y -= 4.0f;
        HuPrcVSleep();
    }
    MBModelDispOff(ufo);
    MBBackKill();
    MBBackLoad(33);
    MBCameraNearFarSet(80.0f, 20000.0f);
    MBModelDispOn(hero);
    ufo->coords.x = boardEnding2_MysteryFriendPos1.x;
    ufo->coords.y = 1500.0f;
    ufo->coords.z = boardEnding2_MysteryFriendPos1.z;
    ufo->omObj1->rot.x = 0.0f;
    ufo->omObj1->rot.z = 0.0f;
    turn->work[0] = 1;
    MBModelDispOn(ufo);
    HmfLightDirSet(1, 0.0f, 0.0f, 120.0f);
    boardEnding2_MysteryFriendPos1.y = 0.0f;
    MBVecDirGet(&hero->coords, &boardEnding2_MysteryFriendPos1, &hero->rot);
    MBMotionShiftSet(hero, 1, 0, 4, 2);
    while (MBModelMoveStepKeep(hero, &boardEnding2_MysteryFriendPos1, 20.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(hero, 0, 0, 4, 2);
    MBVecDirGet(&boardEnding2_MysteryFriendPos1, &Hu3DCameraCur->pos, &dir);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    hero->rot.x = dir.x;
    hero->rot.y = dir.y;
    hero->rot.z = dir.z;
    HuAudSeqFadeOut(180);
    for (i = 0; i < 60; i++) {
        ufo->coords.x += dir.x * 200.0f;
        ufo->coords.z += dir.z * 200.0f;
        ufo->coords.y += 5.0f;
        HuPrcVSleep();
    }
    for (i = 0; i < 30; i++) {
        ufo->scale.x = ufo->scale.y = ufo->scale.z = 1.0f - i * (1.0f / 30.0f);
        HuPrcVSleep();
    }
    MBModelKill(boardEnding2_BowserObj);
    HuPrcSleep(7);
    HuAudFXPlay(0x3C9);
    anim = espFileLoad(0xA010C);
    sprite = InitEspriteSlot(anim, 0, 1);
    Hu3DCam3DToViewport(0, &ufo->coords, &screen);
    espPosSet(sprite, screen.x, screen.y);
    MBModelKill(ufo);
    omDelObj(turn);
    size = 0.0f;
    espColorSet(sprite, 255, 255, 255);
    for (i = 0; i < 6; i++) {
        size += 1.1f / 6.0f;
        espScaleSet(sprite, size, size);
        HuPrcVSleep();
    }
    for (i = 0; i < 6; i++) {
        size -= 1.1f / 6.0f;
        size2 = size;
        if (size < 0.0f) {
            size = 0.0f;
            size2 = size;
        }
        espScaleSet(sprite, size2, size);
        HuPrcVSleep();
    }
    espKill(sprite);
    SprAnimKill(anim);
    HuPrcSleep(3);
    MBBackKill();
    for (i = 0; i < 4; i++) {
        if (i != boardEnding2_HeroNo) {
            MBPlayerModelCreate(i, boardEnding2_MysteryMotionTbl[gPlayers[i].character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
            MBModelTempAllocFree(gPlayers[i].player_obj);
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 0, 2);
            Hu3DModelLightCreate(gPlayers[i].player_obj->omObj1->model[0], 1);
            Hu3DModelLightDirSet(gPlayers[i].player_obj->omObj1->model[0], 0.0f, 0.0f, 120.0f);
            Hu3DModelLightColorSet(gPlayers[i].player_obj->omObj1->model[0], 255, 255, 255);
            MBModelDispOff(gPlayers[i].player_obj);
        }
    }
    MBBackLoad(34);
    MBCameraNearFarSet(80.0f, 8000.0f);
    pos.x = pos.y = 0.0f;
    pos.z = 2500.0f;
    hero->coords.x = boardEnding2_HeroEndPos.x;
    hero->coords.y = boardEnding2_HeroEndPos.y;
    hero->coords.z = boardEnding2_HeroEndPos.z;
    MBVecDirGet(&hero->coords, &pos, &hero->rot);
    boardEnding2_KoopaObj->velocity.x = 0.0f;
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
    Hu3DModelRemakeStatic(hero->omObj1->model[0]);
    Hu3DModelRemakeStatic(boardEnding2_KoopaObj->omObj1->model[0]);
    Hu3DModelRemakeStatic(boardEnding2_GuideObj->omObj1->model[0]);
    Hu3DModelLightDirSet(hero->omObj1->model[0], 0.0f, 0.0f, 120.0f);
    Hu3DModelLightDirSet(boardEnding2_KoopaObj->omObj1->model[0], 0.0f, 0.0f, 120.0f);
    Hu3DModelLightDirSet(boardEnding2_GuideObj->omObj1->model[0], 0.0f, 0.0f, 120.0f);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 64, 64, 64);
    Hu3DModelLightColorSet(boardEnding2_KoopaObj->omObj1->model[0], 64, 64, 64);
    Hu3DModelLightColorSet(boardEnding2_GuideObj->omObj1->model[0], 64, 64, 64);
    HmfLightDirSet(1, -39.0f, 108.0f, 32.0f);
    PlayMusic(0x10);
    boardEnding2_MusicNo = 0x10;
}

// Creates a ring of smoke.
omObjData *boardEnding2_SmokeCreate(Vec *pos, f32 scaleStep, f32 alphaStep) {
    omObjData *self = omAddObj(500, 0, 0, -1, boardEnding2_SmokeMain);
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
    Hu3DModelTPLvlSet(obj->omObj1->model[0], 255);
    work->obj = obj;
    return self;
}

// Grows and fades the smoke.
void boardEnding2_SmokeMain(omObjData *self) {
    SmokeWork *work = self->data;
    Object *obj = work->obj;
    f32 scale = obj->scale.z + work->scaleStep;

    obj->scale.z = scale;
    obj->scale.y = scale;
    obj->scale.x = scale;
    work->alpha -= work->alphaStep;
    if (work->alpha < 0.0f) {
        work->alpha = 0.0f;
        MBModelKill(work->obj);
        omDelObj(self);
        return;
    }
    Hu3DModelTPLvlSet(obj->omObj1->model[0], work->alpha);
}

// Turns the UFO.
void boardEnding2_UfoMain(omObjData *obj) {
    Object *ufo = obj->data;

    if (obj->work[0] == 1) {
        obj->rot.y += 2.0f;
        if (obj->rot.y >= 360.0f) {
            obj->rot.y -= 360.0f;
        }
        ufo->rot.x = sindf(obj->rot.y);
        ufo->rot.y = 0.0f;
        ufo->rot.z = cosdf(obj->rot.y);
    } else {
        ufo->omObj1->rot.z += 1.0f;
        if (ufo->omObj1->rot.z >= 360.0f) {
            ufo->omObj1->rot.z -= 360.0f;
        }
    }
}

// Creates the star that glitters on the statue.
omObjData *boardEnding2_StarCreate(f32 x, f32 y, f32 z) {
    Vec pos;
    Vec dir;
    omObjData *obj;
    void *data;
    s16 file;

    data = DataRead(0xA01ED);
    file = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    obj = omAddObj(500, 2, 0, -1, boardEnding2_StarMain);
    obj->model[1] = HmfSprModelCreate((void *)-1, 0x68D, 8);
    HmfSprData[obj->model[1]].texture = file;
    HmfSprAttrChange(obj->model[1], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
    obj->model[0] = HmfSprData[obj->model[1]].model;
    HmfSprColorSet(obj->model[1], 255, 255, 250);
    HmfSprAlphaSet(obj->model[1], 200);
    omSetTra(obj, x, y, z);
    pos.x = x;
    pos.y = y;
    pos.z = z;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, &dir);
    obj->rot.y = MBVecAngleGet(&dir);
    obj->signals = 0;
    obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->rot.z;
    obj->scale.z = 1.0f;
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
    return obj;
}

/* a star that twinkles while work[0] is set */
void boardEnding2_StarMain(omObjData *obj) {
    if (obj->work[0] == 0) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->work[1] = 0;
        obj->rot.z = obj->scale.x = obj->scale.y = 0.0f;
        obj->signals = 0;
    } else {
        if (obj->work[2] == 0) {
            HuAudFXPlay(0x3F2);
            obj->work[2] = 1;
        }
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        if (obj->signals == 0) {
            if (obj->work[1] == 0) {
                obj->scale.x = obj->scale.y += 0.2f;
                if (obj->scale.x >= 1.0f) {
                    obj->scale.x = obj->scale.y = 1.0f;
                    obj->work[1] = 1;
                }
            } else {
                obj->scale.x = obj->scale.y -= 0.2f;
                if (obj->scale.x <= 0.0f) {
                    obj->scale.x = obj->scale.y = 0.0f;
                    obj->work[1] = 0;
                    obj->signals = 90;
                    obj->rot.z = 0.0f;
                }
            }
            obj->rot.z += 50.0f;
            if (obj->rot.z >= 360.0f) {
                obj->rot.z -= 360.0f;
            }
        } else {
            obj->signals--;
        }
    }
}

// Removes the star.
void boardEnding2_StarKill(omObjData *obj) {
    HmfSprKill(obj->model[1]);
    omDelObj(obj);
}
