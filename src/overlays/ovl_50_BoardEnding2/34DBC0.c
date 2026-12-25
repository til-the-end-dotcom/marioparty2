/*
 * The ending of Bowser Land: Bowser spits fire at the hero, who gets behind him and spins him by the tail. Metal
 * Bowser is too heavy for that, until the others bring the star.
 * The hero is the winner of the board. Every scene is a function; they run one after the other.
 */
#include "common.h"
#include "types.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/window.h"
#include "overlays/ovl_50.h"
#include "libfuncs.h"
#include "game/effect.h"
#include "game/careffect.h"

#define SQ(x) ((x) * (x))

typedef struct FlameWork {
    /* 0x000 */ Vec pos[16];
    /* 0x0C0 */ Vec vel[16];
    /* 0x180 */ s16 active[16];
    /* 0x1A0 */ s16 sprModel[16];
    /* 0x1C0 */ s16 model[16];
    /* 0x1E0 */ s16 texAnim;
    /* 0x1E2 */ s16 wait; // frames until the next flame
    /* 0x1E4 */ f32 timer[16];
    /* 0x224 */ f32 scale[16];
} FlameWork;

extern omObjData *boardEnding2_FireObj; // the fire
extern s32 *boardEnding2_BowserMotionTbl[6]; // motions of each character
extern s32 boardEnding2_BowserGuideMotions[5]; // motions of the guide
extern s32 boardEnding2_BowserLandKoopaMotions[14]; // motions of the Koopa Troopa
extern s32 boardEnding2_BowserLandBowserMotions[11]; // motions of Bowser
extern s32 boardEnding2_BowserLandGuideFaceFile[2]; // faces of the guide
extern s32 boardEnding2_BowserLandKoopaFace; // face of the Koopa Troopa
extern s32 boardEnding2_BowserLandBowserFaceFile[2]; // faces of Bowser
extern s32 boardEnding2_BowserLandBowserFace3; // a face of Bowser
extern s32 boardEnding2_BowserLandBowserFace4; // a face of Bowser
extern s32 boardEnding2_BowserLandBowserFace5; // a face of Bowser
extern ScenePath boardEnding2_BowserLandKoopaPath; // way of the Koopa Troopa
extern Vec boardEnding2_BowserLandKoopaMidPos; // place the Koopa Troopa goes to
extern ScenePath boardEnding2_BowserLandBowserPath; // way of Bowser
extern ScenePath boardEnding2_BowserLandShadowPath; // way of the shadow of the winner
extern Vec boardEnding2_BowserHeroPos; // place of the winner
extern Vec boardEnding2_BowserRunPos[4]; // the way around Bowser
extern Vec boardEnding2_BowserHeroPos3; // place of the winner in scene 3
extern Vec boardEnding2_BowserGuidePos3; // place of the guide in scene 3
extern Vec boardEnding2_BowserGuideGoalPos; // where the guide walks in scene 3
extern Vec boardEnding2_BowserGuidePos4; // place of the guide in scene 4
extern Vec boardEnding2_BowserPlayerPos4[3]; // places of the other players in scene 4
extern Vec boardEnding2_BowserLandKoopaPos4; // place of the Koopa Troopa in scene 4
extern u16 boardEnding2_HeroJumpWait[4]; /* frames until the jump, for players 1 to 3 */
extern s16 boardEnding2_HeroPointNo; /* the player: the point on the way, the state, 1 at the end */
extern s16 boardEnding2_HeroState; // state of the player
extern s16 boardEnding2_HeroEndF; // the player reached the end
extern s16 boardEnding2_HeroJumpF; /* 1 during a jump */
extern s16 boardEnding2_BowserPointNo; /* the same for Bowser */
extern s16 boardEnding2_BowserState; // state of Bowser
extern s16 boardEnding2_BowserEndF; // Bowser reached the end
extern s16 boardEnding2_BowserWait; // frames until Bowser goes on
extern s16 boardEnding2_BowserTimer; // frames since the last point
extern f32 boardEnding2_BowserTurnSpeed; // speed of Bowser
extern s16 boardEnding2_HeroWait; // frames until the winner runs on
extern f32 boardEnding2_HeroJumpSpeed; /* speed of the jump */
extern Object *boardEnding2_MetalObj; // Metal Bowser
extern Vec boardEnding2_HeroPosSave; // place of the winner, kept for later
extern Vec boardEnding2_BowserPosSave; // place of Bowser, kept for later
extern s16 boardEnding2_BowserSe; // sound that plays

void boardEnding2_BowserMain(void);
void boardEnding2_BowserInit(void);
void boardEnding2_BowserScene1(void);
void boardEnding2_BowserScene2(void);
void boardEnding2_BowserScene3(void);
void boardEnding2_BowserScene4(void);
void boardEnding2_BowserScene5(void);
void boardEnding2_BowserScene6(void);
void boardEnding2_BowserScene7(void);
void boardEnding2_FireCreate(void);
void boardEnding2_FireMain(omObjData *obj);
s16 boardEnding2_FireIsActive(void);
void boardEnding2_FireKill(void);
void boardEnding2_FireStart(void);
void boardEnding2_FireStop(void);
s16 boardEnding2_HeroRun(void);
s16 boardEnding2_BowserSpit(void);

// Runs the scenes of the ending of Bowser Land.
void boardEnding2_BowserMain(void) {
    Hu3DMatColScale = 0.9f;
    Hu3DAmbColScale = 0.9f;
    MBPlayerModelKill(boardEnding2_HeroNo);
    HmfSprInit(26);
    boardEnding2_BowserScene1();
    boardEnding2_BowserScene2();
    boardEnding2_BowserScene3();
    boardEnding2_BowserScene4();
    boardEnding2_BowserScene5();
    boardEnding2_BowserScene6();
    boardEnding2_BowserScene7();
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
}

// Loads the figures of the ending of Bowser Land.
void boardEnding2_BowserInit(void) {
    s32 i;

    boardEnding2_MetalObj = MBModelFileCreate(0x8007B, 0xD, 1.0f, 3.0f, boardEnding2_BowserLandBowserMotions);
    Hu3DModelAttrChange(boardEnding2_MetalObj->omObj1->model[0], HU3D_ATTR_AA_MASK | HU3D_ATTR_CULL_BOX,
                        HU3D_ATTR_AA_EDGE | HU3D_ATTR_CULL_BOX | HU3D_ATTR_TEX_OPAQUE);
    Hu3DModelRemakeStatic(boardEnding2_MetalObj->omObj1->model[0]);
    MBModelDispOff(boardEnding2_MetalObj);
    for (i = 0; i < 4; i++) {
        if (i == boardEnding2_HeroNo) {
            MBPlayerModelCreate(i, boardEnding2_BowserMotionTbl[gPlayers[i].character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
            MBModelTempAllocFree(gPlayers[i].player_obj);
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 0, 2);
            if (boardEnding2_HeroNo == i) {
                Hu3DModelLightCreate(gPlayers[i].player_obj->omObj1->model[0], 1);
            }
            MBModelDispOff(gPlayers[i].player_obj);
        }
    }
    boardEnding2_GuideObj = MBModelFileCreate(0x80000, 0xD, 0.8f, 0.8f, boardEnding2_BowserGuideMotions);
    MBGuideFaceCreate(boardEnding2_GuideObj, 2, 8, boardEnding2_BowserLandGuideFaceFile[0]);
    Hu3DModelLightCreate(boardEnding2_GuideObj->omObj1->model[0], 1);
    MBModelDispOff(boardEnding2_GuideObj);
}

// Bowser threatens a Koopa Troopa; the shadow of the winner appears.
void boardEnding2_BowserScene1(void) {
    s32 spoken[2]; // Unused in the game: the second one is set, but never read
    Object *shadow;
    Object *shadow2;
    s32 window;
    s32 window2;
    s32 time;
    s32 timer;
    s32 walks;
    s32 beat;
    s32 count;

    MBBackLoad(40);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightStatSet(1, 1, 1);
    HmfLightDirSet(1, -30.0f, 0.0f, -116.0f);
    timer = 0;
    walks = 1;
    MBModelKill(boardEnding2_GuideObj);
    boardEnding2_GuideObj = MBModelFileCreate(0x80000, 0xD, 0.8f, 0.8f, boardEnding2_BowserGuideMotions);
    MBGuideFaceCreate(boardEnding2_GuideObj, 2, 8, boardEnding2_BowserLandGuideFaceFile[0]);
    Hu3DModelLightCreate(boardEnding2_GuideObj->omObj1->model[0], 1);
    MBModelDispOff(boardEnding2_GuideObj);
    Hu3DModelLightColorSet(boardEnding2_GuideObj->omObj1->model[0], 110, 40, 40);
    Hu3DModelLightDirSet(boardEnding2_GuideObj->omObj1->model[0], 22.0f, -110.0f, 42.0f);
    boardEnding2_KoopaObj = MBModelFileCreate(0x8008B, 0xD, 1.0f, 1.3f, boardEnding2_BowserLandKoopaMotions);
    MBGuideFaceCreate(boardEnding2_KoopaObj, 2, 7, boardEnding2_BowserLandKoopaFace);
    Hu3DModelLightCreate(boardEnding2_KoopaObj->omObj1->model[0], 1);
    boardEnding2_KoopaObj->coords.x = boardEnding2_BowserLandKoopaPath.start.x;
    boardEnding2_KoopaObj->coords.y = boardEnding2_BowserLandKoopaPath.start.y;
    boardEnding2_KoopaObj->coords.z = boardEnding2_BowserLandKoopaPath.start.z;
    MBVecDirGet(&boardEnding2_BowserLandKoopaPath.end, &boardEnding2_BowserLandKoopaPath.start, &boardEnding2_KoopaObj->rot);
    Hu3DModelLightColorSet(boardEnding2_KoopaObj->omObj1->model[0], 110, 40, 40);
    Hu3DModelLightDirSet(boardEnding2_KoopaObj->omObj1->model[0], 22.0f, -110.0f, 42.0f);
    boardEnding2_BowserObj = MBModelFileCreate(0x80049, 0xD, 1.0f, 3.0f, boardEnding2_BowserLandBowserMotions);
    MBGuideFaceCreate(boardEnding2_BowserObj, 2, 9, boardEnding2_BowserLandBowserFaceFile[0]);
    MBMotionSet(boardEnding2_BowserObj, 0, 2);
    MBModelTempAllocFree(boardEnding2_BowserObj);
    Hu3DModelLightCreate(boardEnding2_BowserObj->omObj1->model[0], 1);
    boardEnding2_BowserObj->coords.x = boardEnding2_BowserLandBowserPath.start.x;
    boardEnding2_BowserObj->coords.y = boardEnding2_BowserLandBowserPath.start.y;
    boardEnding2_BowserObj->coords.z = boardEnding2_BowserLandBowserPath.start.z;
    MBVecDirGet(&boardEnding2_BowserObj->coords, &boardEnding2_KoopaObj->coords, &boardEnding2_BowserObj->rot);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 110, 40, 40);
    Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 22.0f, -110.0f, 42.0f);
    shadow = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow);
    shadow->coords.x = boardEnding2_BowserLandShadowPath.start.x;
    shadow->coords.y = boardEnding2_BowserLandShadowPath.start.y;
    shadow->coords.z = boardEnding2_BowserLandShadowPath.start.z;
    shadow->flags |= 4;
    shadow2 = MBModelFileCreate(0xA018F, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow2);
    shadow2->coords.x = boardEnding2_BowserLandShadowPath.start.x;
    shadow2->coords.y = boardEnding2_BowserLandShadowPath.start.y;
    shadow2->coords.z = boardEnding2_BowserLandShadowPath.start.z;
    shadow2->flags |= 4;
    HuAudFXPlay(0x414);
    InitFadeIn(3, 16);
    HuPrcSleep(16);
    MBMotionSet(boardEnding2_KoopaObj, 5, 2);
    Hu3DMotionTimeSet(boardEnding2_KoopaObj->omObj1->model[0], 0.0f);
    time = 0;
    while (TRUE) {
        timer++;
        if ((timer < 30 || walks == 0) && MBModelMoveStep(boardEnding2_KoopaObj, &boardEnding2_BowserLandKoopaPath.end, 6.0f) == 1) {
            break;
        }
        if (timer >= 65) {
            walks ^= 1;
            timer = 0;
            if (walks != 0) {
                MBMotionSet(boardEnding2_KoopaObj, 5, 2);
            } else {
                MBMotionSet(boardEnding2_KoopaObj, 11, 2);
            }
        }
        time++;
        if (time == 10) {
            HuAudFXPlay(0xE7);
            HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x341);
            window = MBWinBlankCreate(100, 45, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
            HuWinMesSet(window, 0x341, -1, -1);
        }
        if (time >= 70) {
            MBModelMoveStepKeep(boardEnding2_BowserObj, &boardEnding2_BowserLandBowserPath.end, 20.0f);
        }
        HuPrcVSleep();
    }
    HuWinKill(window);
    while (MBModelMoveStepKeep(boardEnding2_BowserObj, &boardEnding2_BowserLandBowserPath.end, 20.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 4, 2);
    MBVecDirGet(&boardEnding2_BowserObj->coords, &boardEnding2_KoopaObj->coords, &boardEnding2_BowserObj->rot);
    MBGuideFaceSet(boardEnding2_BowserObj, boardEnding2_BowserLandBowserFace3);
    MBMotionShiftSet(boardEnding2_KoopaObj, 9, 0, 4, 0);
    HuPrcSleep(44);
    PlayMusic(0x3C);
    HuAudFXPlay(0x125);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x342);
    window = MBWinBlankCreate(70, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x342, -1, -1);
    MBMotionSet(boardEnding2_KoopaObj, 8, 0);
    HuPrcSleep(23);
    boardEnding2_KoopaObj->rot.x = -boardEnding2_KoopaObj->rot.x;
    boardEnding2_KoopaObj->rot.y = -boardEnding2_KoopaObj->rot.y;
    boardEnding2_KoopaObj->rot.z = -boardEnding2_KoopaObj->rot.z;
    MBMotionSet(boardEnding2_KoopaObj, 4, 2);
    HuWinKill(window);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x343);
    window = MBWinBlankCreate(160, 90, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x343, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(10);
    HuAudFXPlay(0xE7);
    HuPrcSleep(20);
    HuWinKill(window);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x344);
    window2 = MBWinBlankCreate(50, 40, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window2, 0x344, -1, -1);
    HuAudFXPlay(0x125);
    HuPrcSleep(30);
    HuWinKill(window2);
    MBMotionShiftSet(boardEnding2_KoopaObj, 4, 0, 4, 2);
    MBMotionShiftSet(boardEnding2_BowserObj, 0, 0, 4, 2);
    time = 0;
    while (MBModelMoveStep(boardEnding2_KoopaObj, &boardEnding2_BowserLandKoopaMidPos, 3.0f) == 0) {
        MBModelMoveStepKeep(boardEnding2_BowserObj, &boardEnding2_KoopaObj->coords, 3.0f);
        time++;
        if (time == 8) {
            HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x345);
            window = MBWinBlankCreate(160, 90, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
            HuWinMesSet(window, 0x345, -1, -1);
            HuAudFXPlay(0xE7);
            beat = 0;
        }
        if (time >= 12) {
            MBModelMoveStepKeep(shadow, &boardEnding2_BowserLandShadowPath.end, 10.0f);
            MBModelMoveStepKeep(shadow2, &boardEnding2_BowserLandShadowPath.end, 10.0f);
        }
        if (time > 8) {
            beat++;
        }
        if (beat == 10) {
            HuAudFXPlay(0xE7);
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding2_KoopaObj, 0, 0, 4, 2);
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 4, 2);
    while (MBModelMoveStepKeep(shadow, &boardEnding2_BowserLandShadowPath.end, 10.0f) == 0) {
        MBModelMoveStepKeep(shadow2, &boardEnding2_BowserLandShadowPath.end, 10.0f);
        HuPrcVSleep();
    }
    HuWinKill(window);
    timer = 35;
    spoken[0] = spoken[1] = 0;
    walks = 0;
    MBGuideFaceSet(boardEnding2_BowserObj, boardEnding2_BowserLandBowserFaceFile[0]);
    while (TRUE) {
        count = 0;
        if (MBModelTurnStep(boardEnding2_BowserObj, &shadow->coords, 6.0f) != 0) {
            count = 1;
            if (spoken[0] == 0) {
                spoken[0] = 1;
                HuAudFXPlay(0x125);
                HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x346);
                window = MBWinBlankCreate(56, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
                HuWinMesSet(window, 0x346, -1, -1);
            }
        }
        if (timer < 21) {
            if (walks == 0) {
                walks = 1;
                MBMotionShiftSet(boardEnding2_KoopaObj, 10, 0, 2, 0);
                Hu3DMotionSpeedSet(boardEnding2_KoopaObj->omObj1->model[0], 2.0f);
            }
            if (timer <= 0) {
                count += MBModelTurnStep(boardEnding2_KoopaObj, &shadow->coords, 20.0f) != 0;
            }
            timer--;
            count += timer == -4;
        } else {
            timer--;
        }
        if (count == 2) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(18);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x347);
    window2 = MBWinBlankCreate(126, 90, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window2, 0x347, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(80);
    HuWinKill(window);
    HuWinKill(window2);
    MBBackKill();
    MBModelDispOff(boardEnding2_BowserObj);
    MBModelDispOff(boardEnding2_KoopaObj);
    MBModelKill(shadow);
    MBModelKill(shadow2);
}

// The winner stands there.
void boardEnding2_BowserScene2(void) {
    Vec shift;
    Object *hero;
    s32 window;

    MBBackLoad(41);
    MBCameraNearFarSet(80.0f, 8000.0f);
    MBPlayerModelCreate(boardEnding2_HeroNo, boardEnding2_BowserMotionTbl[HERO.character], 2);
    MBPlayerEyeMotionCreate(&HERO, 2, 11);
    MBModelTempAllocFree(HERO.player_obj);
    HERO.flags |= 2;
    Hu3DModelLightCreate(HERO.player_obj->omObj1->model[0], 1);
    hero = HERO.player_obj;
    hero->coords.x = boardEnding2_BowserHeroPos.x;
    hero->coords.y = boardEnding2_BowserHeroPos.y;
    hero->coords.z = boardEnding2_BowserHeroPos.z;
    MBModelDispOn(hero);
    HmfLightDirSet(1, -30.0f, 0.0f, -116.0f);
    Hu3DModelLightDirSet(hero->omObj1->model[0], 5.0f, -105.0f, 56.0f);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 110, 40, 40);
    shift.x = 0.0f;
    shift.y = 105.0f;
    shift.z = 0.0f;
    MBCameraZoomPosMove(&shift, 3.0f, 1.0f, 8);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x348);
    window = MBWinBlankCreate(45, 40, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, 0x348, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(10);
    HuAudFXPlay(0xE7);
    HuPrcSleep(50);
    HuWinKill(window);
    MBModelDispOff(hero);
    MBBackKill();
}

// Bowser spits fire; the winner runs behind him, but he changes into Metal Bowser, too heavy to spin fast.
void boardEnding2_BowserScene3(void) {
    Vec pos;
    Vec target;
    Object *hero;
    s32 window;
    s32 i;
    s32 time;
    f32 angle;
    f32 dist;

    hero = HERO.player_obj;
    MBBackLoad(40);
    MBCameraNearFarSet(80.0f, 8000.0f);
    MBModelDispOn(boardEnding2_BowserObj);
    pos.x = boardEnding2_BowserObj->coords.x;
    pos.y = 190.0f;
    pos.z = boardEnding2_BowserObj->coords.z;
    MBCameraZoomPosMove(&pos, 1.8f, 1.8f, 1);
    boardEnding2_FireCreate();
    MBVecDirGet(&boardEnding2_BowserObj->coords, &Hu3DCameraCur->pos, &boardEnding2_BowserObj->rot);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x349);
    window = MBWinBlankCreate(45, 40, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, 0x349, -1, -1);
    HuAudFXPlay(0x123);
    HuPrcSleep(20);
    MBMotionShiftSet(boardEnding2_BowserObj, 8, 0, 4, 0);
    HuPrcSleep(20);
    HuWinKill(window);
    boardEnding2_FireStart();
    MBGuideFaceSet(boardEnding2_BowserObj, boardEnding2_BowserLandBowserFace3);
    boardEnding2_BowserSe = HuAudFXPlay(0x406);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 140, 60, 60);
    Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 50.0f, -76.0f, 77.0f);
    HuPrcSleep(30);
    MBMotionShiftSet(boardEnding2_BowserObj, 9, 0, 4, 2);
    pos.x = boardEnding2_BowserObj->coords.x;
    pos.y = 190.0f;
    pos.z = boardEnding2_BowserObj->coords.z;
    MBCameraZoomPosMove(&pos, 2.0f, 1.0f, 1);
    MBModelDispOn(hero);
    hero->coords.x = boardEnding2_BowserRunPos[0].x;
    hero->coords.y = boardEnding2_BowserRunPos[0].y;
    hero->coords.z = boardEnding2_BowserRunPos[0].z;
    MBVecDirGet(&hero->coords, &boardEnding2_BowserObj->coords, &hero->rot);
    while (MBModelTurnStep(boardEnding2_BowserObj, &hero->coords, 5.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(hero, 1, 0, 2, 2);
    while (TRUE) {
        time = boardEnding2_HeroRun();
        if (time != 0) {
            MBModelTurnStep(hero, &boardEnding2_BowserObj->coords, 14.0f);
        }
        time += boardEnding2_BowserSpit();
        if (time == 2) {
            break;
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(hero, -1, 0, 4, 2);
    boardEnding2_FireStop();
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 4, 2);
    while (MBModelTurnStep(hero, &boardEnding2_BowserObj->coords, 14.0f) == 0) {
        MBModelTurnStep(boardEnding2_BowserObj, &hero->coords, 14.0f);
        HuPrcVSleep();
    }
    while (MBModelTurnStep(boardEnding2_BowserObj, &hero->coords, 14.0f) == 0) {
        HuPrcVSleep();
    }
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x34A);
    window = MBWinBlankCreate(140, 45, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, 0x34A, -1, -1);
    HuAudFXPlay(0x122);
    boardEnding2_FireKill();
    HuPrcSleep(25);
    HuWinKill(window);
    HuPrcSleep(20);
    target.x = -boardEnding2_BowserObj->rot.x + boardEnding2_BowserObj->coords.x;
    target.y = boardEnding2_BowserObj->rot.y + boardEnding2_BowserObj->coords.y;
    target.z = -boardEnding2_BowserObj->rot.z + boardEnding2_BowserObj->coords.z;
    MBMotionShiftSet(boardEnding2_BowserObj, 0, 0, 4, 2);
    while (MBModelTurnStep(boardEnding2_BowserObj, &target, 10.0f) == 0) {
        HuPrcVSleep();
    }
    MBGuideFaceSet(boardEnding2_BowserObj, boardEnding2_BowserLandBowserFace4);
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 4, 2);
    HuPrcSleep(30);
    MBMotionShiftSet(boardEnding2_BowserObj, 1, 0, 4, 2);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x34B);
    window = MBWinBlankCreate(140, 45, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x34B, -1, -1);
    HuAudFXPlay(0x123);
    HuPrcSleep(40);
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 10, 2);
    MBMotionShiftSet(hero, 0, 0, 4, 2);
    for (i = 0; i < 16; i++) {
        MBModelMoveStepKeep(hero, &boardEnding2_BowserObj->coords, 8.0f);
        HuPrcVSleep();
    }
    boardEnding2_HeroPosSave.x = hero->coords.x;
    boardEnding2_HeroPosSave.y = hero->coords.y;
    boardEnding2_HeroPosSave.z = hero->coords.z;
    MBMotionShiftSet(hero, 6, 0, 2, 0);
    HuPrcSleep(17);
    HuWinKill(window);
    boardEnding2_BowserPosSave.x = boardEnding2_BowserObj->coords.x;
    boardEnding2_BowserPosSave.y = boardEnding2_BowserObj->coords.y;
    boardEnding2_BowserPosSave.z = boardEnding2_BowserObj->coords.z;
    boardEnding2_MetalObj->coords = boardEnding2_BowserObj->coords;
    boardEnding2_MetalObj->rot = boardEnding2_BowserObj->rot;
    time = 0;
    MBModelDispOn(boardEnding2_MetalObj);
    MBModelKill(boardEnding2_BowserObj);
    i = 0;
    Hu3DModelLightColorSet(boardEnding2_MetalObj->omObj1->model[0], 110, 40, 40);
    Hu3DModelLightDirSet(boardEnding2_MetalObj->omObj1->model[0], 22.0f, -110.0f, 42.0f);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x34C);
    window = MBWinBlankCreate(140, 45, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x34C, -1, -1);
    HuAudFXPlay(0x125);
    HuAudFXPlay(0x407);
    HuPrcSleep(10);
    angle = atan2df(hero->rot.z, hero->rot.x);
    dist = kmc_sqrtf(SQ(boardEnding2_MetalObj->coords.x - hero->coords.x) + SQ(boardEnding2_MetalObj->coords.z - hero->coords.z));
    for (; i < 65; i++) {
        angle += 0.5f;
        hero->rot.x = cosdf(angle);
        hero->rot.z = sindf(angle);
        MBVecNormalize(&hero->rot);
        time++;
        if (time >= 5) {
            boardEnding2_MetalObj->coords.x = dist * hero->rot.x + hero->coords.x;
            boardEnding2_MetalObj->coords.z = dist * hero->rot.z + hero->coords.z;
            boardEnding2_MetalObj->rot = hero->rot;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    HuWinKill(window);
    CharFXPlay(0xFC, HERO.character);
    MBPlayerEyeMotionSet(&HERO, 2);
    MBMotionSet(hero, 12, 0);
    MBModelHookReset(boardEnding2_MetalObj->omObj1->model[0]);
    MBMotionSet(boardEnding2_MetalObj, -1, 2);
    HuPrcSleep(15);
    HuPrcSleep(25);
    while (MBModelTurnStep(boardEnding2_MetalObj, &Hu3DCameraCur->pos, 10.0f) == 0) {
        HuPrcVSleep();
    }
    pos.x = boardEnding2_MetalObj->coords.x;
    pos.y = 190.0f;
    pos.z = boardEnding2_MetalObj->coords.z;
    MBModelDispOff(hero);
    MBCameraZoomPosMove(&pos, 1.0f, 1.8f, 1);
    MBMotionShiftSet(boardEnding2_MetalObj, 6, 0, 4, 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x34D);
    window = MBWinBlankCreate(140, 45, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x34D, -1, -1);
    HuAudFXPlay(0x122);
    HuPrcSleep(50);
    HuWinKill(window);
    MBModelKill(boardEnding2_MetalObj);
    MBBackKill();
    MBModelDispOn(hero);
    MBBackLoad(66);
    MBCameraNearFarSet(80.0f, 8000.0f);
    hero->coords.x = boardEnding2_BowserHeroPos3.x;
    hero->coords.y = boardEnding2_BowserHeroPos3.y;
    hero->coords.z = boardEnding2_BowserHeroPos3.z;
    MBVecDirGet(&hero->coords, &Hu3DCameraCur->pos, &hero->rot);
    HuAudSeqFadeOut(180);
    HuPrcSleep(25);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x34E);
    window = MBWinBlankCreate(170, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, 0x34E, -1, -1);
    MBMotionSet(hero, 9, 0);
    HuPrcSleep(50);
    HuWinKill(window);
    boardEnding2_GuideObj->coords.x = boardEnding2_BowserGuidePos3.x;
    boardEnding2_GuideObj->coords.y = boardEnding2_BowserGuidePos3.y;
    boardEnding2_GuideObj->coords.z = boardEnding2_BowserGuidePos3.z;
    MBModelDispOn(boardEnding2_GuideObj);
    MBVecDirGet(&boardEnding2_GuideObj->coords, &hero->coords, &boardEnding2_GuideObj->rot);
    while (MBModelMoveStep(boardEnding2_GuideObj, &boardEnding2_BowserGuideGoalPos, 15.0f) == 0) {
        HuPrcVSleep();
    }
    PlayMusic(0x3B);
    HuPrcSleep(20);
    MBBackKill();
    MBModelDispOff(hero);
}

// The guide, the others and the Koopa Troopa send the star to the winner.
void boardEnding2_BowserScene4(void) {
    Object *star;
    MBTrail *glow;
    s32 window;
    s32 i;
    s32 num;
    f32 speed;
    f32 angle;

    MBBackLoad(41);
    num = 0;
    MBCameraNearFarSet(80.0f, 8000.0f);
    for (i = 0; i < 4; i++) {
        if (i != boardEnding2_HeroNo) {
            MBPlayerModelCreate(i, boardEnding2_BowserMotionTbl[gPlayers[i].character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, -1, 2);
            gPlayers[i].player_obj->coords.x = boardEnding2_BowserPlayerPos4[num].x;
            gPlayers[i].player_obj->coords.y = boardEnding2_BowserPlayerPos4[num].y;
            gPlayers[i].player_obj->coords.z = boardEnding2_BowserPlayerPos4[num].z;
            Hu3DModelLightCreate(gPlayers[i].player_obj->omObj1->model[0], 1);
            MBModelTempAllocFree(gPlayers[i].player_obj);
            Hu3DModelLightColorSet(gPlayers[i].player_obj->omObj1->model[0], 110, 40, 40);
            Hu3DModelLightDirSet(gPlayers[i].player_obj->omObj1->model[0], 22.0f, -110.0f, 42.0f);
            num++;
        }
    }
    boardEnding2_GuideObj->coords.x = boardEnding2_BowserGuidePos4.x;
    boardEnding2_GuideObj->coords.y = boardEnding2_BowserGuidePos4.y;
    boardEnding2_GuideObj->coords.z = boardEnding2_BowserGuidePos4.z;
    MBVecDirGet(&boardEnding2_GuideObj->coords, &Hu3DCameraCur->pos, &boardEnding2_GuideObj->rot);
    boardEnding2_KoopaObj->coords.x = boardEnding2_BowserLandKoopaPos4.x;
    boardEnding2_KoopaObj->coords.y = boardEnding2_BowserLandKoopaPos4.y;
    boardEnding2_KoopaObj->coords.z = boardEnding2_BowserLandKoopaPos4.z;
    MBVecDirGet(&boardEnding2_KoopaObj->coords, &Hu3DCameraCur->pos, &boardEnding2_KoopaObj->rot);
    MBMotionSet(boardEnding2_KoopaObj, -1, 2);
    MBModelDispOn(boardEnding2_KoopaObj);
    MBMotionShiftSet(boardEnding2_GuideObj, 2, 0, 4, 0);
    speed = 26.0f;
    boardEnding2_GuideObj->velocity.x += speed;
    speed -= 3.0f;
    while (TRUE) {
        HuPrcVSleep();
        boardEnding2_GuideObj->velocity.x += speed;
        speed -= 3.0f;
        if (speed < 0.0f && boardEnding2_GuideObj->velocity.x <= 0.0f) {
            boardEnding2_GuideObj->velocity.x = 0.0f;
            break;
        }
    }
    MBMotionShiftSet(boardEnding2_GuideObj, -1, 0, 4, 2);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x34F);
    window = MBWinBlankCreate((320 - boardEnding2_MesSize[0]) / 2, 60, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x34F, -1, -1);
    HuAudFXPlay(0x11E);
    HuPrcSleep(30);
    HuWinKill(window);
    MBMotionShiftSet(boardEnding2_GuideObj, 3, 0, 4, 0);
    star = MBModelCreate(0x16, NULL);
    star->scale.x = star->scale.y = star->scale.z = 0.05f;
    star->coords.x = boardEnding2_BowserGuidePos4.x;
    star->coords.y = 100.0f;
    star->coords.z = boardEnding2_BowserGuidePos4.z;
    MBVecDirGet(&star->coords, &Hu3DCameraCur->pos, &star->rot);
    star->omObj1->rot.x = 90.0f;
    glow = MBTrailCreate(star, 1);
    HuAudFXPlay(0x34E);
    for (i = 0; i < 10; i++) {
        star->coords.y += 8.0f;
        star->scale.x = star->scale.y = star->scale.z += 0.07f;
        HuPrcVSleep();
    }
    angle = 0.0f;
    for (i = 0; i < 30; i++) {
        star->coords.y += sindf(angle);
        angle += 9.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();
    }
    boardEnding2_BowserSe = HuAudFXPlay(0x40E);
    MBMotionShiftSet(boardEnding2_GuideObj, -1, 0, 4, 2);
    for (i = 0; i < 30; i++) {
        star->coords.z += 42.0f;
        star->coords.y -= 2.6666667f;
        HuPrcVSleep();
    }
    MBBackKill();
    for (i = 0; i < 4; i++) {
        if (i != boardEnding2_HeroNo) {
            MBPlayerModelKill(i);
        }
    }
    MBModelDispOff(boardEnding2_KoopaObj);
    MBModelDispOff(boardEnding2_GuideObj);
    MBTrailStop(glow);
    MBModelKill(star);
}

// The star makes the winner strong, who spins Metal Bowser by the tail and throws him.
void boardEnding2_BowserScene5(void) {
    Vec pos;
    Vec dir;
    Object *hero;
    Object *star;
    MBTrail *glow;
    s32 window;
    s32 i;
    s16 volume;
    s32 turns;
    f32 angle;
    f32 radius;
    f32 start;
    f32 dirAngle;
    f32 speed;
    f32 turned;

    MBBackLoad(40);
    volume = 127;
    MBCameraNearFarSet(80.0f, 8000.0f);
    star = MBModelCreate(0x16, NULL);
    star->scale.x = star->scale.y = star->scale.z = 0.75f;
    star->coords.x = 0.0f;
    star->coords.y = 0.0f;
    star->coords.z = 0.0f;
    MBVecDirGet(&star->coords, &Hu3DCameraCur->pos, &star->rot);
    star->omObj1->rot.x = angle = 90.0f;
    glow = MBTrailCreate(star, 1);
    hero = HERO.player_obj;
    HmfLightColorSet(3, 110, 40, 40);
    HmfLightDirSet(3, 22.0f, -110.0f, 42.0f);
    boardEnding2_MetalObj = MBModelFileCreate(0x8007B, 0xD, 1.0f, 3.0f, boardEnding2_BowserLandBowserMotions);
    boardEnding2_MetalObj->coords.x = boardEnding2_BowserPosSave.x;
    boardEnding2_MetalObj->coords.y = boardEnding2_BowserPosSave.y;
    boardEnding2_MetalObj->coords.z = boardEnding2_BowserPosSave.z;
    MBModelDispOff(boardEnding2_MetalObj);
    hero->coords.x = boardEnding2_HeroPosSave.x;
    hero->coords.y = boardEnding2_HeroPosSave.y;
    hero->coords.z = boardEnding2_HeroPosSave.z;
    MBVecDirGet(&hero->coords, &Hu3DCameraCur->pos, &hero->rot);
    MBModelDispOn(hero);
    pos.x = hero->coords.x;
    pos.y = 100.0f;
    pos.z = hero->coords.z;
    MBCameraZoomPosMove(&pos, 1.0f, 2.0f, 1);
    for (i = 0; i < 60.0f; i++) {
        angle += 9.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        radius = 320.0f - (i * i) / 11.25f;
        star->coords.x = sindf(angle) * radius + hero->coords.x;
        star->coords.z = cosdf(angle) * radius + hero->coords.z;
        star->coords.y = 350.0f - i * (250.0f / 60.0f);
        star->scale.x = star->scale.y = star->scale.z = star->scale.z - 0.45 / 60;
        if (kmc_sqrtf(SQ(star->coords.x - hero->coords.x) + SQ(star->coords.y - hero->coords.y) + SQ(star->coords.z - hero->coords.z)) >= 150.0f) {
            MBVecDirGet(&hero->coords, &star->coords, &dir);
            Hu3DModelLightDirSet(hero->omObj1->model[0], dir.x, dir.y, dir.z);
            Hu3DModelLightColorSet(hero->omObj1->model[0], 250, 250, 255);
        } else {
            volume -= 10;
            if (volume < 0) {
                volume = 0;
            }
        }
        HuAudFXPanSet(boardEnding2_BowserSe, (sindf(angle) * radius + 320.0f) / 640.0f * 64.0f + 32.0f);
        HuAudFXVolSet(boardEnding2_BowserSe, volume);
        HuPrcVSleep();
    }
    MBTrailStop(glow);
    MBModelKill(star);
    MBPlayerEyeMotionSet(&HERO, 11);
    MBMotionSet(hero, 10, 0);
    HuPrcSleep(75);
    HmfLightColorSet(3, 0, 0, 0);
    Hu3DModelLightDirSet(hero->omObj1->model[0], 22.0f, -110.0f, 42.0f);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 110, 40, 40);
    MBVecDirGet(&hero->coords, &boardEnding2_MetalObj->coords, &hero->rot);
    MBVecDirGet(&boardEnding2_MetalObj->coords, &hero->coords, &boardEnding2_MetalObj->rot);
    MBModelDispOn(boardEnding2_MetalObj);
    MBCameraZoomPosMove(&pos, 2.0f, 1.0f, 1);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x350);
    window = MBWinBlankCreate(168, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x350, -1, -1);
    HuAudFXPlay(0x125);
    dir.x = -boardEnding2_MetalObj->rot.x + boardEnding2_MetalObj->coords.x;
    dir.y = boardEnding2_MetalObj->rot.y + boardEnding2_MetalObj->coords.y;
    dir.z = -boardEnding2_MetalObj->rot.z + boardEnding2_MetalObj->coords.z;
    MBMotionShiftSet(boardEnding2_MetalObj, 0, 0, 4, 2);
    while (MBModelTurnStep(boardEnding2_MetalObj, &dir, 8.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding2_MetalObj, -1, 0, 2, 2);
    HuPrcSleep(15);
    MBMotionShiftSet(boardEnding2_MetalObj, 1, 0, 4, 2);
    HuPrcSleep(30);
    HuWinKill(window);
    MBMotionShiftSet(boardEnding2_MetalObj, -1, 0, 10, 2);
    MBMotionShiftSet(hero, 6, 0, 2, 0);
    HuPrcSleep(17);
    MBMotionSet(hero, 7, 0);
    HuPrcSleep(1);
    MBMotionSet(boardEnding2_MetalObj, 2, 0);
    MBModelHookSet(hero, "item_hook", boardEnding2_MetalObj->omObj1->model[0]);
    HuPrcSleep(15);
    MBMotionSet(hero, 11, 2);
    MBMotionSet(boardEnding2_MetalObj, 3, 2);
    HuAudFXPlay(0x40D);
    turns = 0;
    start = dirAngle = atan2df(hero->rot.z, hero->rot.x);
    speed = 2.0f;
    turned = 0.0f;
    while (TRUE) {
        dirAngle += speed;
        turned += speed;
        speed *= 1.025f;
        if (speed > 30.0f) {
            speed = 30.0f;
        }
        if (dirAngle >= 360.0f) {
            dirAngle -= 360.0f;
        }
        if (turned >= 360.0f) {
            turns++;
            turned -= 360.0f;
            if (turns == 5) {
                dirAngle = start;
            }
        }
        hero->rot.x = cosdf(dirAngle);
        hero->rot.z = sindf(dirAngle);
        MBVecNormalize(&hero->rot);
        if (turns == 4) {
            break;
        }
        HuPrcVSleep();
    }
    MBModelHookReset(boardEnding2_MetalObj->omObj1->model[0]);
    MBMotionShiftSet(hero, -1, 0, 4, 2);
    boardEnding2_MetalObj->omObj1->rot.x = -45.0f;
    boardEnding2_MetalObj->coords.x = hero->coords.x - 30.0f;
    boardEnding2_MetalObj->coords.y = 75.0f;
    boardEnding2_MetalObj->coords.z = hero->coords.z;
    HuAudSeqFadeOut(120);
    for (i = 0; i < 10; i++) {
        boardEnding2_MetalObj->coords.x += sindf(-45.0f) * 90.0f;
        boardEnding2_MetalObj->coords.y += cosdf(-45.0f) * 90.0f;
        HuPrcVSleep();
    }
    MBModelDispOff(hero);
    MBBackKill();
}

// Metal Bowser flies through the sky.
void boardEnding2_BowserScene6(void) {
    s32 window;
    s32 i;
    f32 angle;

    MBBackLoad(0);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(1, -24.0f, -51.0f, 105.0f);
    HuAudFXPlay(0x40C);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x351);
    window = MBWinBlankCreate((320 - boardEnding2_MesSize[0]) / 2, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x351, -1, -1);
    HuAudFXPlay(0x124);
    MBMotionSet(boardEnding2_MetalObj, 2, 0);
    MBVecDirGet(&boardEnding2_MetalObj->coords, &Hu3DCameraCur->pos, &boardEnding2_MetalObj->rot);
    boardEnding2_MetalObj->coords.y = 0.0f;
    angle = 120.0f;
    boardEnding2_MetalObj->omObj1->rot.z = -90.0f;
    boardEnding2_MetalObj->rot.x = sindf(180.0f);
    boardEnding2_MetalObj->rot.z = cosdf(180.0f);
    for (i = 0; i < 60; i++) {
        boardEnding2_MetalObj->coords.x = cosdf(angle) * 900.0f - 200.0f;
        boardEnding2_MetalObj->coords.z = -sindf(angle) * 900.0f - 400.0f;
        boardEnding2_MetalObj->scale.x = boardEnding2_MetalObj->scale.y = boardEnding2_MetalObj->scale.z = 1.0f - sindf(angle) / 4.0f;
        angle += 5.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        HuMtxRotXYZF(HmfModelData[*boardEnding2_MetalObj->omObj1->model].mtx, angle, 0.0f, 0.0f);
        HuPrcVSleep();
    }
    HuWinKill(window);
    MBBackKill();
}

// Metal Bowser falls down and is Bowser again; the winner cheers.
void boardEnding2_BowserScene7(void) {
    Object *hero;
    s32 i;
    f32 speed;

    MBBackLoad(41);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(1, -30.0f, 0.0f, -116.0f);
    HmfLightColorSet(3, 110, 40, 40);
    HmfLightDirSet(3, 22.0f, -110.0f, 42.0f);
    HmfLightDirSet(1, -8.0f, 76.0f, 91.0f);
    hero = HERO.player_obj;
    MBModelDispOn(hero);
    hero->coords.x = -150.0f;
    hero->coords.y = 0.0f;
    hero->coords.z = -250.0f;
    boardEnding2_BowserObj = MBModelFileCreate(0x80049, 0xD, 1.0f, 3.0f, boardEnding2_BowserLandBowserMotions);
    MBGuideFaceCreate(boardEnding2_BowserObj, 2, 9, boardEnding2_BowserLandBowserFace5);
    MBMotionSet(boardEnding2_BowserObj, 0, 2);
    MBModelTempAllocFree(boardEnding2_BowserObj);
    Hu3DModelLightCreate(boardEnding2_BowserObj->omObj1->model[0], 1);
    MBModelDispOff(boardEnding2_BowserObj);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 110, 40, 40);
    Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 22.0f, -110.0f, 42.0f);
    MBMotionSet(boardEnding2_BowserObj, 7, 0);
    MBMotionSet(boardEnding2_MetalObj, 7, 0);
    boardEnding2_MetalObj->coords.x = 325.0f;
    boardEnding2_MetalObj->coords.y = 0.0f;
    boardEnding2_MetalObj->coords.z = -1250.0f;
    boardEnding2_MetalObj->velocity.x = 600.0f;
    boardEnding2_MetalObj->scale.x = boardEnding2_MetalObj->scale.y = boardEnding2_MetalObj->scale.z = 1.0f;
    boardEnding2_MetalObj->omObj1->rot.x = 0.0f;
    boardEnding2_MetalObj->omObj1->rot.z = 0.0f;
    MBVecDirGet(&boardEnding2_MetalObj->coords, &hero->coords, &boardEnding2_MetalObj->rot);
    MBMotionSet(hero, 8, 0);
    Hu3DMotionAttrChange(hero->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    MBVecDirGet(&hero->coords, &boardEnding2_MetalObj->coords, &hero->rot);
    Hu3DMotionAttrChange(boardEnding2_MetalObj->omObj1->model[0], HU3D_MOTATTR_LOOP, 0);
    HmfModelObjAttrSet(boardEnding2_MetalObj->omObj1->model[0], 0x22000, 0x20000);
    Hu3DModelRemakeStatic(boardEnding2_MetalObj->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(boardEnding2_MetalObj->omObj1->model[0]);
    i = 0;
    speed = 2.0f;
    while (TRUE) {
        if (i == 8) {
            Hu3DMotionAttrChange(hero->omObj1->model[0], HU3D_MOTATTR_PAUSE, 0);
        }
        boardEnding2_MetalObj->velocity.x -= speed;
        speed *= 1.35f;
        if (boardEnding2_MetalObj->velocity.x <= 0.0f) {
            break;
        }
        i++;
        HuPrcVSleep();
    }
    boardEnding2_MetalObj->velocity.x = 0.0f;
    HuAudFXPlay(0x40B);
    Hu3DMotionTimeSet(boardEnding2_BowserObj->omObj1->model[0], Hu3DModelMotionMaxTimeGet(boardEnding2_BowserObj->omObj1->model[0]));
    MBModelDispOn(boardEnding2_BowserObj);
    boardEnding2_BowserObj->coords.x = boardEnding2_MetalObj->coords.x;
    boardEnding2_BowserObj->coords.y = boardEnding2_MetalObj->coords.y;
    boardEnding2_BowserObj->coords.z = boardEnding2_MetalObj->coords.z;
    boardEnding2_BowserObj->rot = boardEnding2_MetalObj->rot;
    for (i = 0; i < 30; i++) {
        Hu3DModelExplodeSet(boardEnding2_MetalObj->omObj1->model[0], i * (1.0f / 30.0f), i * 0.3f, 2);
        Hu3DExplodeSpinAngle += 24.0f;
        if (Hu3DExplodeSpinAngle >= 360.0f) {
            Hu3DExplodeSpinAngle -= 360.0f;
        }
        HuPrcVSleep();
    }
    MBModelKill(boardEnding2_MetalObj);
    MBMotionShiftSet(hero, 0, 0, 2, 2);
    while (MBModelMoveStepKeep(hero, &boardEnding2_HeroEndPos, 10.0f) == 0) {
        HuPrcVSleep();
    }
    while (MBModelTurnStep(hero, &Hu3DCameraCur->pos, 10.0f) == 0) {
        HuPrcVSleep();
    }
    PlayMusic(0x10);
    boardEnding2_MusicNo = 0x10;
    MBMotionShiftSet(hero, 13, 0, 4, 0);
    HuPrcSleep(70);
    MBMotionShiftSet(hero, -1, 0, 4, 2);
    MBPlayerEyeMotionSet(&HERO, 0);
}

// Creates the fire.
void boardEnding2_FireCreate(void) {
    FlameWork *work;
    void *data;
    s32 i;

    boardEnding2_FireObj = omAddObj(500, 0, 0, -1, boardEnding2_FireMain);
    work = boardEnding2_FireObj->data = HuMemAllocTag(sizeof(FlameWork), OM_OBJ_TAG);
    data = DataRead(0xA0226);
    work->texAnim = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    for (i = 0; i < 16; i++) {
        work->sprModel[i] = HmfSprModelCreate((void *)-1, 0x68D, 8);
        HmfSprData[work->sprModel[i]].texture = work->texAnim;
        HmfSprAttrChange(work->sprModel[i], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
        work->model[i] = HmfSprData[work->sprModel[i]].model;
        HmfSprColorSet(work->sprModel[i], 0xFF, 0x40, 8);
        HmfSprAlphaSet(work->sprModel[i], 200);
        HmfModelObjAttrSet(work->model[i], 0x70000000, 0x70000000);
    }
    for (i = 0; i < 16; i++) {
        work->active[i] = 0;
    }
    boardEnding2_FireObj->work[0] = 0;
    work->wait = 0;
}

// Moves the fire.
void boardEnding2_FireMain(omObjData *obj) {
    FlameWork *work = obj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->active[i] != 0) {
            work->pos[i].x += work->vel[i].x;
            work->pos[i].y += work->vel[i].y;
            work->pos[i].z += work->vel[i].z;
            if (work->pos[i].y < 30.0f) {
                work->pos[i].y = 30.0f;
            }
            Hu3DModelPosSet(work->model[i], work->pos[i].x, work->pos[i].y, work->pos[i].z);
            work->timer[i] -= 25.0f;
            if (work->timer[i] <= 0.0f) {
                work->active[i] = 0;
                Hu3DModelAttrChange(work->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            work->scale[i] += 0.12f;
            if (work->scale[i] >= 3.0f) {
                work->scale[i] = 3.0f;
            }
            Hu3DModelScaleSet(work->model[i], work->scale[i], work->scale[i], work->scale[i]);
        }
    }
    if (obj->work[0] == 1) {
        if (work->wait == 0) {
            for (i = 0; i < 16; i++) {
                if (work->active[i] == 0) {
                    break;
                }
            }
            if (i != 16) {
                work->active[i] = 1;
                work->wait = 1;
                work->vel[i].x = boardEnding2_BowserObj->rot.x;
                work->vel[i].y = -0.8f;
                work->vel[i].z = boardEnding2_BowserObj->rot.z;
                MBVecNormalize(&work->vel[i]);
                work->vel[i].x *= 25.0f;
                work->vel[i].y *= 25.0f;
                work->vel[i].z *= 25.0f;
                work->pos[i].x = boardEnding2_BowserObj->rot.x * 200.0f + boardEnding2_BowserObj->coords.x;
                work->pos[i].z = boardEnding2_BowserObj->rot.z * 200.0f + boardEnding2_BowserObj->coords.z;
                work->pos[i].y = boardEnding2_BowserObj->coords.y + 150.0f;
                work->timer[i] = 400.0f;
                work->scale[i] = 1.2f;
                Hu3DModelAttrChange(work->model[i], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelPosSet(work->model[i], work->pos[i].x, work->pos[i].y, work->pos[i].z);
                Hu3DModelScaleSet(work->model[i], work->scale[i], work->scale[i], work->scale[i]);
            }
        } else {
            work->wait--;
        }
    }
}

// Is there still a flame.
s16 boardEnding2_FireIsActive(void) {
    FlameWork *work = boardEnding2_FireObj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->active[i] != 0) {
            return 1;
        }
    }
    return 0;
}

// Removes the fire.
void boardEnding2_FireKill(void) {
    FlameWork *work = boardEnding2_FireObj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        HmfSprKill(work->sprModel[i]);
    }
    omDelObj(boardEnding2_FireObj);
}

// Bowser starts to spit fire.
void boardEnding2_FireStart(void) {
    boardEnding2_FireObj->work[0] = 1;
}

// Bowser stops to spit fire.
void boardEnding2_FireStop(void) {
    boardEnding2_FireObj->work[0] = 0;
}

/* the player runs around Bowser; returns 1 at the end of the way */
s16 boardEnding2_HeroRun(void) {
    Vec dir;
    Vec pos;
    Object *hero;

    if (boardEnding2_HeroEndF != 0) {
        return 1;
    }
    hero = HERO.player_obj;
    if (boardEnding2_FireIsActive() == 1) {
        pos.x = boardEnding2_BowserObj->rot.x * 400.0f;
        pos.y = boardEnding2_BowserObj->coords.y;
        pos.z = boardEnding2_BowserObj->rot.z * 400.0f;
        MBVecDirGet(&pos, &hero->coords, &dir);
        Hu3DModelLightColorSet(hero->omObj1->model[0], 140, 60, 60);
        Hu3DModelLightDirSet(hero->omObj1->model[0], dir.x, dir.y, dir.z);
    } else {
        Hu3DModelLightColorSet(hero->omObj1->model[0], 110, 40, 40);
        Hu3DModelLightDirSet(hero->omObj1->model[0], 22.0f, -110.0f, 42.0f);
    }
    switch (boardEnding2_HeroState) {
        case 0:
            MBVecDirGet(&hero->coords, &boardEnding2_BowserRunPos[boardEnding2_HeroPointNo], &hero->rot);
            if (MBModelMoveStepKeep(hero, &boardEnding2_BowserRunPos[boardEnding2_HeroPointNo], 14.0f) == 1) {
                boardEnding2_HeroState = 1;
                MBMotionShiftSet(hero, -1, 0, 2, 2);
            }
            if (boardEnding2_HeroJumpWait[boardEnding2_HeroPointNo] != 0 && --boardEnding2_HeroJumpWait[boardEnding2_HeroPointNo] == 0) {
                boardEnding2_HeroJumpSpeed = 36.0f;
                MBMotionSet(hero, 3, 0);
                boardEnding2_HeroJumpF = 1;
            }
            if (boardEnding2_HeroJumpF == 1) {
                hero->velocity.x += boardEnding2_HeroJumpSpeed;
                boardEnding2_HeroJumpSpeed -= 4.0f;
                if (hero->velocity.x <= 0.0f) {
                    MBMotionShiftSet(hero, 1, 0, 2, 2);
                    hero->velocity.x = 0.0f;
                    boardEnding2_HeroJumpSpeed = 0.0f;
                    boardEnding2_HeroJumpF = 0;
                }
            }
            break;
        case 1:
            if (boardEnding2_HeroPointNo != 3) {
                if (MBModelTurnStep(hero, &boardEnding2_BowserRunPos[boardEnding2_HeroPointNo - 1], 18.0f) == 1) {
                    boardEnding2_HeroState = 2;
                    boardEnding2_HeroWait = 8;
                }
            } else {
                if (MBModelTurnStep(hero, &boardEnding2_BowserObj->coords, 15.0f) == 1) {
                    boardEnding2_HeroState = 2;
                    boardEnding2_HeroWait = 8;
                }
            }
            break;
        case 2:
            if (--boardEnding2_HeroWait == 0) {
                if (++boardEnding2_HeroPointNo == 4) {
                    boardEnding2_HeroEndF = 1;
                } else {
                    boardEnding2_HeroState = 0;
                    MBMotionShiftSet(hero, 1, 0, 2, 2);
                }
            }
            break;
    }
    return boardEnding2_HeroEndF;
}

/* Bowser spits fire at the player; returns 1 at the end of the way */
s16 boardEnding2_BowserSpit(void) {
    if (boardEnding2_BowserEndF != 0) {
        return 1;
    }
    switch (boardEnding2_BowserState) {
        case 0:
            boardEnding2_BowserTimer++;
            if (boardEnding2_BowserPointNo == 3 && boardEnding2_BowserTimer == 10) {
                boardEnding2_FireStop();
                Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 22.0f, -110.0f, 42.0f);
                Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 110, 40, 40);
                HuAudFXStop(boardEnding2_BowserSe);
            }
            if (boardEnding2_BowserPointNo == 3 && boardEnding2_BowserTimer == 30) {
                MBMotionShiftSet(boardEnding2_BowserObj, 0, 0, 4, 2);
                boardEnding2_BowserTurnSpeed = 3.0f;
            }
            if (boardEnding2_BowserPointNo != 3 || boardEnding2_BowserTimer >= 30) {
                if (MBModelTurnStep(boardEnding2_BowserObj, &boardEnding2_BowserRunPos[boardEnding2_BowserPointNo], boardEnding2_BowserTurnSpeed) == 1) {
                    if (++boardEnding2_BowserPointNo == 4) {
                        boardEnding2_BowserEndF = 1;
                        boardEnding2_FireStop();
                        Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 22.0f, -110.0f, 42.0f);
                        Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 110, 40, 40);
                        HuAudFXStop(boardEnding2_BowserSe);
                    }
                    boardEnding2_BowserTimer = 0;
                }
            }
            break;
        case 1:
            if (--boardEnding2_BowserWait == 0) {
                boardEnding2_FireStop();
                HuAudFXStop(boardEnding2_BowserSe);
                Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 22.0f, -110.0f, 42.0f);
                Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 110, 40, 40);
                boardEnding2_BowserWait = 20;
                boardEnding2_BowserState = 2;
                MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 4, 2);
            }
            break;
        case 2:
            if (--boardEnding2_BowserWait == 0) {
                boardEnding2_BowserState = 0;
                MBMotionShiftSet(boardEnding2_BowserObj, 9, 0, 4, 2);
                boardEnding2_FireStart();
                boardEnding2_BowserSe = HuAudFXPlay(0x406);
                Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 50.0f, -76.0f, 77.0f);
                Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 140, 60, 60);
            }
            break;
    }
    return boardEnding2_BowserEndF;
}
