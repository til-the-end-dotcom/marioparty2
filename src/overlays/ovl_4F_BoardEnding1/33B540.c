/*
 * The ending of Space Land: the hero of the Space Patrol faces Bowser, who is safe behind a force field until his head
 * spins. Then the beam hits him.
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
#include "game/careffect.h"
#include "game/effect.h"
#include "libfuncs.h"

#define SQ(x) ((x) * (x))

/* an explosion that grows and fades out */
typedef struct BlastWork {
    /* 0x00 */ f32 scaleStep;
    /* 0x04 */ s16 file;
    /* 0x08 */ f32 alpha;
    /* 0x0C */ f32 alphaStep; /* negative */
} BlastWork; // sizeof 0x10

extern s32 *boardEnding1_SpaceMotionTbl[6]; // motions of each character
extern s32 boardEnding1_SpaceGuideMotions[6]; // motions of the guide
extern s32 boardEnding1_SpaceGuideFaceFile[2]; // faces of the guide
extern s32 boardEnding1_SpaceBowserFace3; // a face of Bowser
extern ScenePath boardEnding1_SpaceShadowPath; // way of the shadow of the winner; Bowser goes to its end
extern s32 boardEnding1_SpaceKoopaMotions[12]; // motions of the Koopa Troopas
extern s32 boardEnding1_SpaceKoopaFace; // face of the Koopa Troopas
extern Vec boardEnding1_SpaceKoopaStartPos[5]; // where the other Koopa Troopas start
extern Vec boardEnding1_SpaceKoopaMidPos[5]; // first place they go to
extern ScenePath boardEnding1_SpaceKoopaPath; // way of the Koopa Troopa
extern s32 boardEnding1_SpaceBowserMotions[4]; // motions of Bowser
extern s32 boardEnding1_SpaceBowserFace4; // a face of Bowser
extern ScenePath boardEnding1_SpaceBowserPath; // way of Bowser
extern Vec boardEnding1_SpaceBeamPos[4]; // places of the beams
extern Vec boardEnding1_SpaceKoopaEndPos[5]; // second place they go to
extern Vec boardEnding1_SpaceKoopaTurnPos; // place the Koopa Troopa turns to
extern Vec boardEnding1_SpaceKoopaMidPos2; // place the Koopa Troopa goes to
extern s32 boardEnding1_SpaceBowserFaceFile[2]; // faces of Bowser
extern Vec boardEnding1_SpaceHeroPos; // place of the winner
extern Vec boardEnding1_SpaceKoopaOutPos; // where the Koopa Troopa leaves
extern Vec boardEnding1_SpaceSparkPos4[6]; // places of the sparks in scene 4, by character
extern Vec boardEnding1_SpaceBowserPos5; // place of Bowser in scene 5
extern Vec boardEnding1_SpaceHeroPos5; // place of the winner in scene 5
extern Vec boardEnding1_SpaceBeamPos5[6]; // places of the beam in scene 5, by character
extern Vec boardEnding1_SpaceSparkPos5[6]; // places of the sparks in scene 5, by character
extern f32 boardEnding1_SpaceRunAngle7[2]; // how far the winner runs around Bowser in scene 7
extern Vec boardEnding1_SpaceBeamPos9[6]; // places of the beam in scene 9, by character
extern Vec boardEnding1_SpaceSparkPos9[6]; // places of the sparks in scene 9, by character
extern f32 boardEnding1_SpaceRunAngle9[2]; // how far the winner runs around Bowser in scene 9
extern Process *boardEnding1_BowserFloatProc; // task that lets Bowser float
extern f32 boardEnding1_BowserFloatY; // how high Bowser floats
extern s16 boardEnding1_SpaceSe1; // sound that plays
extern s16 boardEnding1_SpaceSe2; // sound that plays
omObjData *boardEnding1_SparkCreate(s16 file, f32 x, f32 y, f32 z, u8 spin, u8 grow, f32 scale);
omObjData *boardEnding1_BlastCreate(Vec *pos, s16 file, f32 scaleStep, f32 alphaStep);

void boardEnding1_SpaceMain(void);
void boardEnding1_SpaceInit(void);
void boardEnding1_SpaceScene1(void);
void boardEnding1_SpaceScene2(void);
void boardEnding1_SpaceScene3(void);
void boardEnding1_SpaceScene4(void);
void boardEnding1_SpaceScene5(void);
void boardEnding1_SpaceScene6(void);
void boardEnding1_SpaceScene7(void);
void boardEnding1_SpaceScene8(void);
void boardEnding1_SpaceScene9(void);
void boardEnding1_SpaceScene10(void);
void boardEnding1_SparkMain(omObjData *obj);
s16 boardEnding1_TexLoad(s32 id);
void boardEnding1_BlastMain(omObjData *obj);
u16 boardEnding1_AngleReached(f32 angle, f32 dir, f32 limit);
void boardEnding1_BowserFloat(void);

// Runs the scenes of the ending of Space Land.
void boardEnding1_SpaceMain(void) {
    Hu3DMatColScale = 0.7f;
    Hu3DAmbColScale = 0.7f;
    MBPlayerModelKill(boardEnding1_HeroNo);
    HmfSprInit(4);
    boardEnding1_SpaceScene1();
    boardEnding1_SpaceScene2();
    boardEnding1_SpaceScene3();
    boardEnding1_SpaceScene4();
    boardEnding1_SpaceScene5();
    boardEnding1_SpaceScene6();
    boardEnding1_SpaceScene7();
    boardEnding1_SpaceScene8();
    boardEnding1_SpaceScene9();
    boardEnding1_SpaceScene10();
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
}

// Loads the figures of the ending of Space Land.
void boardEnding1_SpaceInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == boardEnding1_HeroNo) {
            MBPlayerModelCreate(i, boardEnding1_SpaceMotionTbl[gPlayers[i].character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
            MBModelTempAllocFree(gPlayers[i].player_obj);
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 0, 2);
            Hu3DModelLightCreate(gPlayers[i].player_obj->omObj1->model[0], 1);
            MBModelDispOff(gPlayers[i].player_obj);
        }
    }
    boardEnding1_GuideObj = MBModelFileCreate(0x8001C, 0xD, 0.8f, 0.8f, boardEnding1_SpaceGuideMotions);
    MBGuideFaceCreate(boardEnding1_GuideObj, 2, 8, boardEnding1_SpaceGuideFaceFile[0]);
    MBModelTempAllocFree(boardEnding1_GuideObj);
    MBModelDispOff(boardEnding1_GuideObj);
}

// Keeps an angle below 360 degrees.
static inline void WrapAngle(f32 *angle) {
    if (*angle >= 360.0f) {
        *angle -= 360.0f;
    }
}

// NO-EFFECT-REVIEW: the test of i before the sparks are made gives spin and grow the same values in both cases. The ROM sets both
// Koopa Troopas flee from Bowser; he catches the last one with beams, then a shadow appears.
void boardEnding1_SpaceScene1(void) {
    s32 state[5];
    Object *models[5];
    f32 angle[5];
    f32 angleStep[5];
    f32 speed[5] = { 12.0f, 14.0f, 15.0f, 16.0f, 15.0f };
    s16 beams[2];
    s16 spoken[2]; // Unused in the game: the second one is set, but never read
    omObjData *sparks[4];
    f32 beamY[2];
    HmfData *hmf;
    Object *shadow;
    Object *shadow2;
    s32 i;
    s32 j;
    s32 time;
    s32 temp; /* a temp number, then the progress of the scene */
    s32 step;
    s32 window;
    s32 window2;
    s32 count;
    s16 started;
    s16 effect;
    s32 spin;
    s32 grow;
    f32 dist;
    f32 wave;

    MBModelKill(boardEnding1_GuideObj);
    MBBackLoad(27);
    MBCameraNearFarSet(80.0f, 8000.0f);
    effect = boardEnding1_TexLoad(0xA01ED);
    for (i = 0; i < 5; i++) {
        temp = (i & 1) ? 0x8008B : 0x800A3;
        models[i] = MBModelFileCreate(temp, 0xD, 1.0f, 1.3f, boardEnding1_SpaceKoopaMotions);
        MBGuideFaceCreate(models[i], 2, 7, boardEnding1_SpaceKoopaFace);
        MBModelTempAllocFree(models[i]);
        Hu3DModelLightCreate(models[i]->omObj1->model[0], 1);
        models[i]->coords.x = boardEnding1_SpaceKoopaStartPos[i].x;
        models[i]->coords.y = boardEnding1_SpaceKoopaStartPos[i].y;
        models[i]->coords.z = boardEnding1_SpaceKoopaStartPos[i].z;
        MBVecDirGet(&models[i]->coords, &boardEnding1_SpaceKoopaMidPos[i], &models[i]->rot);
        MBMotionSet(models[i], 2, 2);
        Hu3DModelLightColorSet(models[i]->omObj1->model[0], 0, 0, 0);
        angle[i] = 0.0f;
        angleStep[i] = i + 6;
        state[i] = 0;
    }
    boardEnding1_KoopaObj = MBModelFileCreate(0x8008B, 0xD, 1.0f, 1.3f, boardEnding1_SpaceKoopaMotions);
    MBGuideFaceCreate(boardEnding1_KoopaObj, 2, 7, boardEnding1_SpaceKoopaFace);
    step = 0;
    MBModelTempAllocFree(boardEnding1_KoopaObj);
    Hu3DModelLightCreate(boardEnding1_KoopaObj->omObj1->model[0], 1);
    boardEnding1_KoopaObj->coords.x = boardEnding1_SpaceKoopaPath.start.x;
    boardEnding1_KoopaObj->coords.y = boardEnding1_SpaceKoopaPath.start.y;
    boardEnding1_KoopaObj->coords.z = boardEnding1_SpaceKoopaPath.start.z;
    MBMotionSet(boardEnding1_KoopaObj, 2, 2);
    wave = 4.0f;
    boardEnding1_BowserObj = MBModelFileCreate(0x8005C, 0xD, 1.0f, 5.0f, boardEnding1_SpaceBowserMotions);
    MBGuideFaceCreate(boardEnding1_BowserObj, 2, 9, boardEnding1_SpaceBowserFace4);
    MBModelTempAllocFree(boardEnding1_BowserObj);
    Hu3DModelLightCreate(boardEnding1_BowserObj->omObj1->model[0], 1);
    boardEnding1_BowserObj->velocity.x = 500.0f;
    boardEnding1_BowserObj->flags |= 1;
    boardEnding1_BowserObj->coords.x = boardEnding1_SpaceBowserPath.start.x;
    boardEnding1_BowserObj->coords.y = 0.0f;
    boardEnding1_BowserObj->coords.z = boardEnding1_SpaceBowserPath.start.z;
    MBVecDirGet(&boardEnding1_BowserObj->coords, &boardEnding1_KoopaObj->coords, &boardEnding1_BowserObj->rot);
    Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 0, 0, 0);
    Hu3DModelLightColorSet(boardEnding1_KoopaObj->omObj1->model[0], 0, 0, 0);
    beams[0] = ModelRead3(0xA01F1, 0x6AD);
    HmfAnimRead(HmfModelData[beams[0]].hmf, 0xA01F2, "e000p15_IA44");
    hmf = HmfModelData[beams[0]].hmf;
    HmfModelObjAttrSet(beams[0], 0x100000, 0x100000);
    for (i = 0; i < hmf->matNum; i++) {
        hmf->materials[i].ambR = 0xFF;
        hmf->materials[i].ambG = 0;
        hmf->materials[i].ambB = 0xE6;
    }
    Hu3DModelRemakeStatic(beams[0]);
    Hu3DModelDynamicFree(beams[0]);
    beams[1] = Hu3DModelLink(beams[0]);
    for (i = 0; i < 2; i++) {
        Hu3DModelScaleSet(beams[i], 4.5f, 1.0f, 1.0f);
        Hu3DModelRotSet(beams[i], 0.0f, 25.0f, 335.0f);
    }
    beamY[0] = boardEnding1_SpaceBeamPos[0].y;
    beamY[1] = boardEnding1_SpaceBeamPos[1].y;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSet(beams[i], boardEnding1_SpaceBeamPos[i].x, beamY[i], boardEnding1_SpaceBeamPos[i].z);
    }
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            spin = 1;
            grow = 0;
        } else {
            spin = 1;
            grow = 0;
        }
        sparks[i] = boardEnding1_SparkCreate(effect, boardEnding1_SpaceBeamPos[i].x, boardEnding1_SpaceBeamPos[i].y, boardEnding1_SpaceBeamPos[i].z, spin, grow, 1.0f);
        HmfSprColorSet(sparks[i]->model[1], 0xFF, 0, 0xE6);
    }
    InitFadeIn(3, 16);
    HuPrcSleep(16);
    PlayMusic(0x3C);
    time = 0;
    while (TRUE) {
        temp = 0;
        for (i = 0; i < 5; i++) {
            switch (state[i]) {
                case 0:
                    if (MBModelMoveStepKeep(models[i], &boardEnding1_SpaceKoopaMidPos[i], speed[i] + 10.0f) == 1) {
                        state[i] = 1;
                    }
                    break;
                case 1:
                    if (MBModelTurnStep(models[i], &boardEnding1_SpaceKoopaEndPos[i], angleStep[i] + 8.0f) == 1) {
                        state[i] = 2;
                    }
                    models[i]->rot.x = (speed[i] + 15.0f) * models[i]->rot.x + models[i]->rot.x;
                    models[i]->rot.y = (speed[i] + 15.0f) * models[i]->rot.y + models[i]->rot.y;
                    models[i]->rot.z = (speed[i] + 15.0f) * models[i]->rot.z + models[i]->rot.z;
                    break;
                case 2:
                    dist = HuVecDistance(&models[i]->coords, &boardEnding1_SpaceKoopaEndPos[i]);
                    if (dist == 0.0f) {
                        state[i] = 3;
                    }
                    MBVecDirGet(&models[i]->coords, &boardEnding1_SpaceKoopaEndPos[i], &models[i]->rot);
                    if (dist >= 15.0f) {
                        models[i]->rot.x += sindf(angle[i]);
                        models[i]->coords.x += models[i]->rot.x * speed[i];
                        models[i]->coords.y += models[i]->rot.y * speed[i];
                        models[i]->coords.z += models[i]->rot.z * speed[i];
                    } else {
                        HuVecCopy3F(&models[i]->coords, &boardEnding1_SpaceKoopaEndPos[i]);
                        state[i] = 4;
                    }
                    angle[i] += angleStep[i];
                    WrapAngle(&angle[i]);
                    break;
            }
        }
        if (time == 25) {
            HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x306);
            window = MBWinBlankCreate(60, 45, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
            HuWinMesSet(window, 0x306, -1, -1);
        }
        if (time >= 120) {
            if (window != 0) {
                HuWinKill(window);
                window = 0;
            }
            switch (step) {
                case 0:
                    if (MBModelMoveStepKeep(boardEnding1_KoopaObj, &boardEnding1_SpaceKoopaPath.end, 15.0f) == 1) {
                        step = 1;
                        count = 0;
                        MBMotionShiftSet(boardEnding1_KoopaObj, 4, 0, 4, 0);
                    }
                    break;
                case 1:
                    if (count == 8) {
                        Hu3DMotionAttrChange(boardEnding1_KoopaObj->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x307);
                        window2 = MBWinBlankCreate(160, 75, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
                        HuWinMesSet(window2, 0x307, -1, -1);
                        HuAudFXPlay(0xE7);
                    }
                    if (count == 33) {
                        Hu3DMotionAttrChange(boardEnding1_KoopaObj->omObj1->model[0], HU3D_MOTATTR_PAUSE, 0);
                        HuWinKill(window2);
                        window2 = 0;
                    }
                    if (count >= 48) {
                        step = 2;
                        started = 1;
                        MBMotionShiftSet(boardEnding1_KoopaObj, -1, 0, 4, 2);
                    }
                    count++;
                    break;
                case 2:
                    if (started & 1) {
                        if (MBModelTurnStep(boardEnding1_KoopaObj, &boardEnding1_SpaceKoopaTurnPos, 8.0f) == 1) {
                            started++;
                        }
                    }
                    if (started == 2) {
                        step = 3;
                        MBMotionShiftSet(boardEnding1_KoopaObj, 2, 0, 4, 2);
                        HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x308);
                        window2 = MBWinBlankCreate((320 - boardEnding1_MesSize[0]) / 2, 55, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
                        HuWinMesSet(window2, 0x308, -1, -1);
                        HuAudFXPlay(0xE7);
                    }
                    break;
                case 3:
                    dist = HuVecDistance(&boardEnding1_KoopaObj->coords, &boardEnding1_SpaceKoopaMidPos2);
                    MBVecDirGet(&boardEnding1_KoopaObj->coords, &boardEnding1_SpaceKoopaMidPos2, &boardEnding1_KoopaObj->rot);
                    if (dist > 10.0f) {
                        boardEnding1_KoopaObj->rot.x += sindf(wave);
                        boardEnding1_KoopaObj->coords.x += boardEnding1_KoopaObj->rot.x * 10.0f;
                        boardEnding1_KoopaObj->coords.y += boardEnding1_KoopaObj->rot.y * 10.0f;
                        boardEnding1_KoopaObj->coords.z += boardEnding1_KoopaObj->rot.z * 10.0f;
                    } else {
                        temp = 5;
                    }
                    wave += 8.0f;
                    if (wave >= 360.0f) {
                        wave -= 360.0f;
                    }
                    break;
            }
        }
        if (temp == 5) {
            break;
        }
        time++;
        HuPrcVSleep();
    }
    for (i = 0; i < 5; i++) {
        MBModelDispOff(models[i]);
    }
    HuWinKill(window2);
    window2 = 0;
    MBVecDirGet(&boardEnding1_KoopaObj->coords, &boardEnding1_SpaceKoopaMidPos2, &boardEnding1_KoopaObj->rot);
    time = 0;
    temp = 0;
    while (TRUE) {
        if (time == 28) {
            HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x309);
            window = MBWinBlankCreate(40, 35, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
            HuWinMesSet(window, 0x309, -1, -1);
            HuAudFXPlay(0x125);
        }
        if (time < 30) {
            boardEnding1_KoopaObj->rot.x = sindf(wave);
            boardEnding1_KoopaObj->rot.z = cosdf(wave);
            boardEnding1_KoopaObj->coords.x += boardEnding1_KoopaObj->rot.x * 10.0f;
            boardEnding1_KoopaObj->coords.y += boardEnding1_KoopaObj->rot.y * 10.0f;
            boardEnding1_KoopaObj->coords.z += boardEnding1_KoopaObj->rot.z * 10.0f;
            wave += 8.0f;
            if (wave >= 360.0f) {
                wave -= 360.0f;
            }
        }
        if (time == 30) {
            MBMotionShiftSet(boardEnding1_KoopaObj, -1, 0, 4, 2);
        }
        if (time >= 30) {
            boardEnding1_BowserObj->flags &= ~1;
            MBVecDirGet(&boardEnding1_BowserObj->coords, &boardEnding1_SpaceKoopaMidPos2, &boardEnding1_BowserObj->rot);
            boardEnding1_BowserObj->velocity.x -= 25.0f;
            if (boardEnding1_BowserObj->velocity.x < boardEnding1_SpaceBowserPath.end.y) {
                boardEnding1_BowserObj->velocity.x = boardEnding1_SpaceBowserPath.end.y;
                boardEnding1_BowserFloatProc = omAddPrcObj(boardEnding1_BowserFloat, 0x5010, 0x2000, 0);
                temp = 1;
            }
        }
        if (time == 44) {
            MBMotionShiftSet(boardEnding1_KoopaObj, 8, 0, 4, 2);
            HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x30A);
            window2 = MBWinBlankCreate(180, 70, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
            HuWinMesSet(window2, 0x30A, -1, -1);
            HuAudFXPlay(0xE7);
        }
        time++;
        if (temp == 1) {
            break;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 5; i++) {
        MBModelKill(models[i]);
        HuPrcVSleep();
    }
    HuPrcSleep(25);
    HuWinKill(window);
    HuWinKill(window2);
    boardEnding1_SpaceSe1 = HuAudFXPlay(0x3C2);
    Hu3DModelLightDirSet(boardEnding1_BowserObj->omObj1->model[0], 86.0f, -14.0f, -82.0f);
    Hu3DModelLightDirSet(boardEnding1_KoopaObj->omObj1->model[0], 46.0f, -110.0f, 3.0f);
    MBMotionShiftSet(boardEnding1_BowserObj, 0, 0, 3, 0);
    HuPrcSleep(8);
    Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 0xFF, 0x5A, 0xFF);
    Hu3DModelLightColorSet(boardEnding1_KoopaObj->omObj1->model[0], 0xFF, 0x5A, 0xFF);
    Hu3DModelAttrChange(beams[1], HU3D_ATTR_DISPOFF, 0);
    sparks[1]->work[1] = sparks[3]->work[1] = 1;
    MBMotionShiftSet(boardEnding1_KoopaObj, 3, 0, 4, 2);
    HuPrcSleep(8);
    Hu3DModelAttrChange(beams[0], HU3D_ATTR_DISPOFF, 0);
    sparks[0]->work[1] = sparks[2]->work[1] = 1;
    for (i = 0; i < 22; i++) {
        sparks[0]->trans.y += boardEnding1_BowserFloatY;
        sparks[1]->trans.y += boardEnding1_BowserFloatY;
        beamY[0] += boardEnding1_BowserFloatY;
        beamY[1] += boardEnding1_BowserFloatY;
        Hu3DModelPosSet(beams[0], boardEnding1_SpaceBeamPos[0].x, beamY[0], boardEnding1_SpaceBeamPos[0].z);
        Hu3DModelPosSet(beams[1], boardEnding1_SpaceBeamPos[1].x, beamY[1], boardEnding1_SpaceBeamPos[1].z);
        HuPrcVSleep();
    }
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x30C);
    window = MBWinBlankCreate(160, 75, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x30C, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(25);
    Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 0, 0, 0);
    Hu3DModelLightColorSet(boardEnding1_KoopaObj->omObj1->model[0], 0, 0, 0);
    for (j = 0; j < 2; j++) {
        Hu3DModelAttrChange(beams[j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    for (j = 0; j < 4; j++) {
        sparks[j]->work[1] = 0;
    }
    HuAudFXStop(boardEnding1_SpaceSe1);
    HuPrcSleep(20);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(beams[i]);
    }
    for (j = 0; j < 4; j++) {
        sparks[j]->work[0] = 1;
    }
    MBMotionShiftSet(boardEnding1_BowserObj, -1, 0, 3, 2);
    shadow = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow);
    shadow->coords.x = boardEnding1_SpaceShadowPath.start.x;
    shadow->coords.y = boardEnding1_SpaceShadowPath.start.y;
    shadow->coords.z = boardEnding1_SpaceShadowPath.start.z;
    shadow->flags |= 4;
    shadow2 = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow2);
    shadow2->coords.x = boardEnding1_SpaceShadowPath.start.x;
    shadow2->coords.y = boardEnding1_SpaceShadowPath.start.y;
    shadow2->coords.z = boardEnding1_SpaceShadowPath.start.z;
    shadow2->flags |= 4;
    HuWinKill(window);
    while (MBModelMoveStepKeep(shadow, &boardEnding1_SpaceShadowPath.end, 10.0f) == 0) {
        MBModelMoveStepKeep(shadow2, &boardEnding1_SpaceShadowPath.end, 10.0f);
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    spoken[0] = spoken[1] = 0;
    started = 0;
    MBGuideFaceSet(boardEnding1_BowserObj, boardEnding1_SpaceBowserFaceFile[0]);
    time = 30;
    while (TRUE) {
        temp = 0;
        if (MBModelTurnStep(boardEnding1_BowserObj, &shadow->coords, 6.0f) != 0) {
            temp = 1;
            if (spoken[0] == 0) {
                spoken[0] = 1;
                HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x30D);
                window = MBWinBlankCreate(120, 50, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
                HuWinMesSet(window, 0x30D, -1, -1);
                HuAudFXPlay(0x125);
            }
        }
        if (time == 0) {
            if (started == 0) {
                started = 1;
                MBMotionShiftSet(boardEnding1_KoopaObj, 0, 0, 5, 2);
            }
            temp += MBModelTurnStep(boardEnding1_KoopaObj, &shadow->coords, 10.0f) != 0;
        } else {
            time--;
        }
        if (temp == 2) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(18);
    HuAudSeqFadeOut(120);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x30E);
    window2 = MBWinBlankCreate(126, 90, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window2, 0x30E, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(80);
    HuWinKill(window);
    HuWinKill(window2);
    MBModelKill(shadow2);
    MBModelKill(shadow);
    MBModelDispOff(boardEnding1_KoopaObj);
    MBModelDispOff(boardEnding1_BowserObj);
    MBBackKill();
    HuAnimDataRelease(effect);
}

// The winner stands there: a captain of the Space Patrol.
void boardEnding1_SpaceScene2(void) {
    Vec pos;
    Object *hero;
    s32 window;

    MBBackLoad(28);
    MBCameraNearFarSet(80.0f, 8000.0f);
    MBPlayerModelCreate(boardEnding1_HeroNo, boardEnding1_SpaceMotionTbl[HERO.character], 2);
    MBPlayerEyeMotionCreate(&HERO, 2, 11);
    MBModelTempAllocFree(HERO.player_obj);
    HERO.flags |= 2;
    MBMotionSet(HERO.player_obj, -1, 2);
    Hu3DModelLightCreate(HERO.player_obj->omObj1->model[0], 1);
    hero = HERO.player_obj;
    hero->coords.x = boardEnding1_SpaceHeroPos.x;
    hero->coords.y = boardEnding1_SpaceHeroPos.y;
    hero->coords.z = boardEnding1_SpaceHeroPos.z;
    boardEnding1_HeroItemModel = ModelRead3(0xA01E3, 0x49D);
    Hu3DModelLightCreate(boardEnding1_HeroItemModel, 1);
    MBModelHookSet(hero, "item_hook", boardEnding1_HeroItemModel);
    MBModelDispOn(hero);
    PlayMusic(0x3B);
    pos.x = 0.0f;
    pos.y = 105.0f;
    pos.z = 0.0f;
    MBCameraZoomPosMove(&pos, 3.0f, 1.0f, 8);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x30F);
    window = MBWinBlankCreate(45, 40, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, 0x30F, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(6);
    HuAudFXPlay(0xE7);
    HuPrcSleep(54);
    HuWinKill(window);
    MBModelDispOff(hero);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    MBBackKill();
}

// Bowser comes closer and the Koopa Troopa runs away.
void boardEnding1_SpaceScene3(void) {
    s32 window;
    s32 i;

    MBBackLoad(27);
    i = 0;
    MBCameraNearFarSet(80.0f, 8000.0f);
    MBModelDispOn(boardEnding1_KoopaObj);
    MBModelDispOn(boardEnding1_BowserObj);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x310);
    window = MBWinBlankCreate(80, 40, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x310, -1, -1);
    HuAudFXPlay(0x123);
    MBMotionShiftSet(boardEnding1_BowserObj, 1, 0, 4, 2);
    MBVecDirGet(&boardEnding1_BowserObj->coords, &boardEnding1_SpaceShadowPath.end, &boardEnding1_BowserObj->rot);
    while (MBModelMoveStepKeep(boardEnding1_BowserObj, &boardEnding1_SpaceShadowPath.end, 20.0f) == 0) {
        if (i == 25) {
            MBVecDirGet(&boardEnding1_KoopaObj->coords, &boardEnding1_SpaceKoopaOutPos, &boardEnding1_KoopaObj->rot);
            MBMotionShiftSet(boardEnding1_KoopaObj, 2, 0, 3, 2);
        }
        if (i >= 26) {
            MBModelMoveStepKeep(boardEnding1_KoopaObj, &boardEnding1_SpaceKoopaOutPos, 50.0f);
        }
        if (i == 50) {
            HuWinKill(window);
        }
        i++;
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding1_BowserObj, -1, 0, 4, 2);
    MBModelDispOff(boardEnding1_BowserObj);
    MBModelDispOff(boardEnding1_KoopaObj);
    MBBackKill();
}

// The winner shoots; only the flash of the gun is seen.
void boardEnding1_SpaceScene4(void) {
    omObjData *spark;
    Object *hero;
    s32 character = HERO.character;

    MBBackLoad(28);
    MBCameraNearFarSet(80.0f, 8000.0f);
    hero = HERO.player_obj;
    spark = boardEnding1_SparkCreate(boardEnding1_TexLoad(0xA01ED), boardEnding1_SpaceSparkPos4[character].x, boardEnding1_SpaceSparkPos4[character].y, boardEnding1_SpaceSparkPos4[character].z, 0, 1, 1.0f);
    HmfSprColorSet(spark->model[1], 0xFF, 0xE6, 0);
    MBMotionSet(hero, 0, 2);
    MBModelDispOn(hero);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
    hero->coords.x = hero->coords.x;
    hero->coords.y = hero->coords.y;
    hero->coords.z -= 200.0f;
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HuPrcSleep(5);
    MBMotionShiftSet(hero, 5, 0, 2, 0);
    HuPrcSleep(2);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
    HuPrcSleep(25);
    boardEnding1_SpaceSe1 = HuAudFXPlay(0x3C3);
    boardEnding1_SpaceSe2 = HuAudFXPlay(0x3C4);
    spark->work[1] = 1;
    HuPrcSleep(5);
    MBModelDispOff(hero);
    MBBackKill();
    spark->work[0] = 1;
}

// The force field of Bowser stops the beam.
void boardEnding1_SpaceScene5(void) {
    HmfData *hmf;
    omObjData *spark;
    omObjData *ring;
    Object *hero;
    s16 character;
    s16 effect;
    s16 beam;
    s16 i;
    f32 scale;
    f32 x;
    f32 z;

    MBBackLoad(27);
    MBCameraNearFarSet(80.0f, 8000.0f);
    hero = HERO.player_obj;
    character = HERO.character;
    effect = boardEnding1_TexLoad(0xA01ED);
    beam = ModelRead3(0xA01F1, 0x6AD);
    HmfAnimRead(HmfModelData[beam].hmf, 0xA01F2, "e000p15_IA44");
    hmf = HmfModelData[beam].hmf;
    HmfModelObjAttrSet(beam, 0x100000, 0x100000);
    for (i = 0; i < hmf->matNum; i++) {
        hmf->materials[i].ambR = 0xFF;
        hmf->materials[i].ambG = 0xE6;
        hmf->materials[i].ambB = 0;
    }
    Hu3DModelRemakeStatic(beam);
    Hu3DModelDynamicFree(beam);
    Hu3DModelPosSet(beam, boardEnding1_SpaceBeamPos5[character].x, boardEnding1_SpaceBeamPos5[character].y, boardEnding1_SpaceBeamPos5[character].z);
    Hu3DModelRotSet(beam, 0.0f, MBVecAngleGet(&hero->rot), 177.0f);
    if (character != 5) {
        scale = 2.8f;
    } else {
        scale = 2.4f;
    }
    Hu3DModelScaleSet(beam, scale, 1.0f, 1.0f);
    spark = boardEnding1_SparkCreate(effect, boardEnding1_SpaceSparkPos5[character].x, boardEnding1_SpaceSparkPos5[character].y, boardEnding1_SpaceSparkPos5[character].z, 1, 0, 1.0f);
    HmfSprColorSet(spark->model[1], 0xFF, 0xE6, 0);
    ring = boardEnding1_DiscCreate();
    boardEnding1_BowserObj->coords.x = boardEnding1_SpaceBowserPos5.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_SpaceBowserPos5.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_SpaceBowserPos5.z;
    hero->coords.x = boardEnding1_SpaceHeroPos5.x;
    hero->coords.y = boardEnding1_SpaceHeroPos5.y;
    hero->coords.z = boardEnding1_SpaceHeroPos5.z;
    MBVecDirGet(&boardEnding1_BowserObj->coords, &boardEnding1_SpaceHeroPos5, &boardEnding1_BowserObj->rot);
    MBVecDirGet(&hero->coords, &boardEnding1_SpaceBowserPos5, &hero->rot);
    MBModelDispOn(hero);
    MBModelDispOn(boardEnding1_BowserObj);
    x = boardEnding1_BowserObj->rot.x * 200.0f + boardEnding1_BowserObj->coords.x;
    z = boardEnding1_BowserObj->rot.z * 200.0f + boardEnding1_BowserObj->coords.z;
    Hu3DModelLightDirSet(hero->omObj1->model[0], -119.0f, -4.0f, -3.0f);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 0xFF, 0xFF, 0);
    Hu3DModelLightDirSet(boardEnding1_BowserObj->omObj1->model[0], 50.0f, -108.0f, -1.0f);
    Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 0xFF, 0, 0xFF);
    boardEnding1_DiscStart(ring, x, 150.0f, z, MBVecAngleGet(&boardEnding1_BowserObj->rot));
    HuPrcSleep(1);
    Hu3DModelAttrChange(beam, HU3D_ATTR_DISPOFF, 0);
    spark->work[1] = 1;
    HuPrcSleep(30);
    Hu3DModelAttrChange(beam, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    ring->work[2] = 1;
    spark->work[1] = 0;
    HuAudFXStop(boardEnding1_SpaceSe1);
    HuAudFXStop(boardEnding1_SpaceSe2);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 0, 0, 0);
    Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 0, 0, 0);
    HuPrcSleep(40);
    boardEnding1_DiscStop(ring);
    spark->work[0] = 1;
    HuAnimDataRelease(effect);
    Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    MBModelDispOff(hero);
    MBBackKill();
}

// Bowser says that nobody can break the force field.
void boardEnding1_SpaceScene6(void) {
    Vec pos;
    s32 window;

    MBBackLoad(28);
    MBCameraNearFarSet(80.0f, 8000.0f);
    boardEnding1_BowserObj->coords.x = boardEnding1_SpaceHeroPos.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_SpaceHeroPos.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_SpaceHeroPos.z - 1600.0f;
    MBVecDirGet(&boardEnding1_BowserObj->coords, &Hu3DCameraCur->pos, &boardEnding1_BowserObj->rot);
    pos.x = 0.0f;
    pos.y = 280.0f;
    pos.z = -1410.0f;
    MBCameraZoomSet(2.0f);
    MBCameraPos3DSet(&pos);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x311);
    window = MBWinBlankCreate(80, 160, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x311, -1, -1);
    HuAudFXPlay(0x122);
    HuPrcSleep(60);
    HuWinKill(window);
    MBBackKill();
}

// The winner runs to both sides, Bowser turns with them.
void boardEnding1_SpaceScene7(void) {
    Vec pos;
    Object *hero = HERO.player_obj;
    Object *dust;
    f32 base;
    f32 radius;
    f32 angle;
    f32 rot;
    f32 dir;
    f32 step;
    f32 turn;
    s32 time;
    s32 done;
    s32 i;

    MBBackLoad(27);
    MBCameraNearFarSet(80.0f, 8000.0f);
    MBModelDispOn(hero);
    boardEnding1_BowserObj->coords.x = boardEnding1_SpaceBowserPos5.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_SpaceBowserPos5.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_SpaceBowserPos5.z;
    MBVecDirGet(&boardEnding1_BowserObj->coords, &boardEnding1_SpaceHeroPos5, &boardEnding1_BowserObj->rot);
    HuPrcSleep(10);
    dust = MBModelFileCreate(7, -1, 1.0f, 0.0f, NULL);
    MBModelDispOff(dust);
    MBVecAngleGet(&boardEnding1_BowserObj->rot);
    pos.x = boardEnding1_BowserObj->coords.x - hero->coords.x;
    pos.y = 0.0f;
    pos.z = boardEnding1_BowserObj->coords.z - hero->coords.z;
    MBVecNormalize(&pos);
    base = MBVecAngleGet(&pos);
    if (base < 0.0f) {
        base += 360.0f;
    }
    angle = 0.0f;
    radius = kmc_sqrtf(SQ(boardEnding1_BowserObj->coords.x - hero->coords.x) + SQ(boardEnding1_BowserObj->coords.z - hero->coords.z));
    step = 3.0f;
    turn = 7.0f;
    dir = 1.0f;
    for (i = 0; i < 2; i++) {
        time = 0;
        MBMotionShiftSet(hero, 2, 0, 2, 2);
        Hu3DMotionTimeSet(dust->omObj1->model[0], 0.0f);
        MBModelDispOn(dust);
        while (TRUE) {
            pos.x = hero->coords.x;
            pos.y = hero->coords.y;
            pos.z = hero->coords.z;
            done = 0;
            angle += step * dir;
            if (boardEnding1_AngleReached(angle, dir, boardEnding1_SpaceRunAngle7[i]) == 1) {
                angle = boardEnding1_SpaceRunAngle7[i];
                done = 1;
            }
            rot = base + angle;
            if (rot < 0.0f) {
                rot += 360.0f;
            }
            if (rot >= 360.0f) {
                rot -= 360.0f;
            }
            hero->coords.x = boardEnding1_BowserObj->coords.x - sindf(rot) * radius;
            hero->coords.y = 0.0f;
            hero->coords.z = boardEnding1_BowserObj->coords.z - cosdf(rot) * radius;
            MBVecDirGet(&pos, &hero->coords, &hero->rot);
            dust->coords.x = hero->coords.x;
            dust->coords.y = 0.0f;
            dust->coords.z = hero->coords.z;
            dust->rot = hero->rot;
            if (time == 12) {
                MBModelDispOff(dust);
            }
            if (time == 24) {
                MBMotionShiftSet(hero, 9, 0, 2, 0);
            }
            if (time >= 21) {
                MBModelTurnStep(boardEnding1_BowserObj, &hero->coords, turn);
            }
            if (done == 1) {
                break;
            }
            HuPrcVSleep();
            time++;
        }
        dir = -dir;
        time = 0;
        MBMotionSet(hero, 2, 2);
        Hu3DMotionTimeSet(dust->omObj1->model[0], 0.0f);
        MBModelDispOn(dust);
        while (TRUE) {
            pos.x = hero->coords.x;
            pos.y = hero->coords.y;
            pos.z = hero->coords.z;
            done = 0;
            angle += step * dir;
            if (boardEnding1_AngleReached(angle, dir, 0.0f) == 1) {
                angle = 0.0f;
                done = 1;
            }
            rot = base + angle;
            if (rot < 0.0f) {
                rot += 360.0f;
            }
            if (rot >= 360.0f) {
                rot -= 360.0f;
            }
            hero->coords.x = boardEnding1_BowserObj->coords.x - sindf(rot) * radius;
            hero->coords.y = 0.0f;
            hero->coords.z = boardEnding1_BowserObj->coords.z - cosdf(rot) * radius;
            MBVecDirGet(&pos, &hero->coords, &hero->rot);
            dust->coords.x = hero->coords.x;
            dust->coords.y = 0.0f;
            dust->coords.z = hero->coords.z;
            dust->rot = hero->rot;
            if (time == 12) {
                MBModelDispOff(dust);
            }
            if (time == 24) {
                MBMotionShiftSet(hero, 9, 0, 2, 0);
            }
            MBModelTurnStep(boardEnding1_BowserObj, &hero->coords, turn);
            if (done == 1) {
                break;
            }
            HuPrcVSleep();
            time++;
        }
        MBMotionShiftSet(hero, 0, 0, 2, 2);
        while (MBModelTurnStep(hero, &boardEnding1_BowserObj->coords, 8.0f) == 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(4);
    }
    MBModelKill(dust);
    while (MBModelTurnStep(hero, &boardEnding1_BowserObj->coords, 16.0f) == 0) {
        HuPrcVSleep();
    }
    MBBackKill();
    MBModelDispOff(hero);
}

// Bowser says that nobody gets behind him.
void boardEnding1_SpaceScene8(void) {
    Vec pos;
    s32 window;

    MBBackLoad(28);
    MBCameraNearFarSet(80.0f, 8000.0f);
    boardEnding1_BowserObj->coords.x = boardEnding1_SpaceHeroPos.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_SpaceHeroPos.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_SpaceHeroPos.z - 1500.0f;
    MBVecDirGet(&boardEnding1_BowserObj->coords, &Hu3DCameraCur->pos, &boardEnding1_BowserObj->rot);
    pos.x = 0.0f;
    pos.y = 300.0f;
    pos.z = -1410.0f;
    MBCameraZoomSet(2.0f);
    MBCameraPos3DSet(&pos);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x312);
    window = MBWinBlankCreate(42, 120, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x312, -1, -1);
    HuAudFXPlay(0x125);
    HuPrcSleep(60);
    HuWinKill(window);
    MBBackKill();
}

// The winner runs in circles until Bowser is dizzy, then the beam hits him and he flies away.
void boardEnding1_SpaceScene9(void) {
    Vec pos;
    Vec target;
    Vec2f screen;
    HmfData *hmf;
    Object *hero = HERO.player_obj;
    u16 character = HERO.character;
    Object *dust;
    s32 time;
    s32 done;
    s32 i;
    s32 window;
    s16 effect;
    s16 beam;
    omObjData *spark;
    f32 spinBase;
    s16 sound;
    s16 smoke;
    u16 sprite;
    f32 base;
    f32 radius;
    f32 angle;
    f32 rot;
    f32 dir;
    f32 step;
    f32 turn;
    f32 spinAngle;
    f32 wobble;

    MBBackLoad(27);
    MBCameraNearFarSet(80.0f, 20000.0f);
    dust = MBModelFileCreate(7, -1, 1.0f, 0.0f, NULL);
    MBModelDispOff(dust);
    effect = boardEnding1_TexLoad(0xA01ED);
    beam = ModelRead3(0xA01F1, 0x6AD);
    HmfAnimRead(HmfModelData[beam].hmf, 0xA01F2, "e000p15_IA44");
    hmf = HmfModelData[beam].hmf;
    HmfModelObjAttrSet(beam, 0x100000, 0x100000);
    for (i = 0; i < hmf->matNum; i++) {
        hmf->materials[i].ambR = 0xFF;
        hmf->materials[i].ambG = 0xE6;
        hmf->materials[i].ambB = 0;
    }
    Hu3DModelRemakeStatic(beam);
    Hu3DModelDynamicFree(beam);
    Hu3DModelPosSet(beam, boardEnding1_SpaceBeamPos9[character].x, boardEnding1_SpaceBeamPos9[character].y, boardEnding1_SpaceBeamPos9[character].z);
    Hu3DModelRotSet(beam, 0.0f, MBVecAngleGet(&hero->rot), 177.0f);
    Hu3DModelScaleSet(beam, 5.0f, 1.0f, 1.0f);
    spark = boardEnding1_SparkCreate(effect, boardEnding1_SpaceSparkPos9[character].x, boardEnding1_SpaceSparkPos9[character].y, boardEnding1_SpaceSparkPos9[character].z, 1, 0, 1.0f);
    HmfSprColorSet(spark->model[1], 0xFF, 0xE6, 0);
    MBModelDispOn(hero);
    boardEnding1_BowserObj->coords.x = boardEnding1_SpaceBowserPos5.x;
    boardEnding1_BowserObj->coords.y = boardEnding1_SpaceBowserPos5.y;
    boardEnding1_BowserObj->coords.z = boardEnding1_SpaceBowserPos5.z;
    MBVecDirGet(&boardEnding1_BowserObj->coords, &boardEnding1_SpaceHeroPos5, &boardEnding1_BowserObj->rot);
    spinBase = MBVecAngleGet(&boardEnding1_BowserObj->rot);
    pos.x = boardEnding1_BowserObj->coords.x - hero->coords.x;
    pos.y = 0.0f;
    pos.z = boardEnding1_BowserObj->coords.z - hero->coords.z;
    MBVecNormalize(&pos);
    base = MBVecAngleGet(&pos);
    if (base < 0.0f) {
        base += 360.0f;
    }
    spinAngle = 0.0f;
    angle = 0.0f;
    radius = kmc_sqrtf(SQ(boardEnding1_BowserObj->coords.x - hero->coords.x) + SQ(boardEnding1_BowserObj->coords.z - hero->coords.z));
    step = 5.0f;
    turn = 10.0f;
    dir = -1.0f;
    for (i = 0; i < 2; i++) {
        time = 0;
        MBMotionShiftSet(hero, 2, 0, 2, 2);
        Hu3DMotionTimeSet(dust->omObj1->model[0], 0.0f);
        MBModelDispOn(dust);
        while (TRUE) {
            pos.x = hero->coords.x;
            pos.y = hero->coords.y;
            pos.z = hero->coords.z;
            done = 0;
            angle += step * dir;
            if (boardEnding1_AngleReached(angle, dir, boardEnding1_SpaceRunAngle9[i]) == 1) {
                angle = boardEnding1_SpaceRunAngle9[i];
                done = 1;
            }
            rot = base + angle;
            if (rot < 0.0f) {
                rot += 360.0f;
            }
            if (rot >= 360.0f) {
                rot -= 360.0f;
            }
            hero->coords.x = boardEnding1_BowserObj->coords.x - sindf(rot) * radius;
            hero->coords.y = 0.0f;
            hero->coords.z = boardEnding1_BowserObj->coords.z - cosdf(rot) * radius;
            MBVecDirGet(&pos, &hero->coords, &hero->rot);
            dust->coords.x = hero->coords.x;
            dust->coords.y = 0.0f;
            dust->coords.z = hero->coords.z;
            dust->rot = hero->rot;
            if (time == 8) {
                MBModelDispOff(dust);
            }
            if (time == 16) {
                MBMotionShiftSet(hero, 9, 0, 2, 0);
            }
            if (time >= 15) {
                MBModelTurnStep(boardEnding1_BowserObj, &hero->coords, turn);
            }
            if (done == 1) {
                break;
            }
            HuPrcVSleep();
            time++;
        }
        dir = -dir;
        time = 0;
        MBMotionSet(hero, 2, 2);
        Hu3DMotionTimeSet(dust->omObj1->model[0], 0.0f);
        MBModelDispOn(dust);
        while (TRUE) {
            pos.x = hero->coords.x;
            pos.y = hero->coords.y;
            pos.z = hero->coords.z;
            done = 0;
            angle += step * dir;
            if (boardEnding1_AngleReached(angle, dir, 0.0f) == 1) {
                angle = 0.0f;
                done = 1;
            }
            rot = base + angle;
            if (rot < 0.0f) {
                rot += 360.0f;
            }
            if (rot >= 360.0f) {
                rot -= 360.0f;
            }
            hero->coords.x = boardEnding1_BowserObj->coords.x - sindf(rot) * radius;
            hero->coords.y = 0.0f;
            hero->coords.z = boardEnding1_BowserObj->coords.z - cosdf(rot) * radius;
            MBVecDirGet(&pos, &hero->coords, &hero->rot);
            dust->coords.x = hero->coords.x;
            dust->coords.y = 0.0f;
            dust->coords.z = hero->coords.z;
            dust->rot = hero->rot;
            if (time == 8) {
                MBModelDispOff(dust);
            }
            if (time == 16) {
                MBMotionShiftSet(hero, 9, 0, 2, 0);
            }
            MBModelTurnStep(boardEnding1_BowserObj, &hero->coords, turn);
            if (done == 1) {
                break;
            }
            HuPrcVSleep();
            time++;
        }
        MBMotionShiftSet(hero, 0, 0, 2, 2);
        while (MBModelTurnStep(hero, &boardEnding1_BowserObj->coords, 8.0f) == 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(4);
    }
    HuAudFXPlay(0x3C5);
    turn = 20.0f;
    step = 20.0f;
    for (i = 0; i < 5; i++) {
        time = 0;
        MBMotionShiftSet(hero, 2, 0, 2, 2);
        Hu3DMotionTimeSet(dust->omObj1->model[0], 0.0f);
        MBModelDispOn(dust);
        while (TRUE) {
            pos.x = hero->coords.x;
            pos.y = hero->coords.y;
            pos.z = hero->coords.z;
            angle += step;
            if (angle >= 360.0f) {
                angle -= 360.0f;
            }
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            rot = base + angle;
            if (rot < 0.0f) {
                rot += 360.0f;
            }
            if (rot >= 360.0f) {
                rot -= 360.0f;
            }
            hero->coords.x = boardEnding1_BowserObj->coords.x - sindf(rot) * radius;
            hero->coords.y = 0.0f;
            hero->coords.z = boardEnding1_BowserObj->coords.z - cosdf(rot) * radius;
            MBVecDirGet(&pos, &hero->coords, &hero->rot);
            dust->coords.x = hero->coords.x;
            dust->coords.y = 0.0f;
            dust->coords.z = hero->coords.z;
            dust->rot = hero->rot;
            if (time == 8) {
                MBModelDispOff(dust);
            }
            if (i == 4 && angle == 80.0f) {
                MBMotionShiftSet(hero, 9, 0, 2, 0);
            }
            if (angle == 0.0f) {
                turn += 8.0f;
            }
            spinAngle += turn;
            if (spinAngle >= 360.0f) {
                spinAngle -= 360.0f;
            }
            if (spinAngle < 0.0f) {
                spinAngle += 360.0f;
            }
            rot = spinBase + spinAngle;
            if (rot < 0.0f) {
                rot += 360.0f;
            }
            if (rot >= 360.0f) {
                rot -= 360.0f;
            }
            boardEnding1_BowserObj->rot.x = sindf(rot);
            boardEnding1_BowserObj->rot.y = 0.0f;
            boardEnding1_BowserObj->rot.z = cosdf(rot);
            if (angle == 0.0f) {
                break;
            }
            HuPrcVSleep();
            time++;
        }
    }
    MBMotionShiftSet(hero, 0, 0, 4, 0);
    MBModelKill(dust);
    wobble = 0.0f;
    MBGuideFaceSet(boardEnding1_BowserObj, boardEnding1_SpaceBowserFace3);
    MBMotionShiftSet(boardEnding1_BowserObj, 2, 0, 4, 2);
    while (TRUE) {
        MBModelTurnStep(hero, &boardEnding1_BowserObj->coords, 16.0f);
        spinAngle += turn;
        if (spinAngle >= 360.0f) {
            spinAngle -= 360.0f;
        }
        rot = spinBase + spinAngle;
        if (rot < 0.0f) {
            rot += 360.0f;
        }
        if (rot >= 360.0f) {
            rot -= 360.0f;
        }
        boardEnding1_BowserObj->rot.x = sindf(rot);
        boardEnding1_BowserObj->rot.y = 0.0f;
        boardEnding1_BowserObj->rot.z = cosdf(rot);
        turn -= 1.35f;
        if (turn < 4.0f) {
            turn = 4.0f;
        }
        boardEnding1_BowserObj->omObj1->rot.z = sindf(wobble) * 5.0f;
        wobble += 5.0f;
        if (wobble >= 360.0f) {
            wobble -= 360.0f;
        }
        if (turn == 4.0f) {
            break;
        }
        HuPrcVSleep();
    }
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x313);
    window = MBWinBlankCreate(40, 40, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinMesSet(window, 0x313, -1, -1);
    HuAudFXPlay(0x124);
    for (i = 0; i < 60; i++) {
        MBModelTurnStep(hero, &boardEnding1_BowserObj->coords, 16.0f);
        spinAngle += turn;
        if (spinAngle >= 360.0f) {
            spinAngle -= 360.0f;
        }
        rot = spinBase + spinAngle;
        if (rot < 0.0f) {
            rot += 360.0f;
        }
        if (rot >= 360.0f) {
            rot -= 360.0f;
        }
        boardEnding1_BowserObj->rot.x = sindf(rot);
        boardEnding1_BowserObj->rot.y = 0.0f;
        boardEnding1_BowserObj->rot.z = cosdf(rot);
        boardEnding1_BowserObj->omObj1->rot.z = sindf(wobble) * 5.0f;
        wobble += 5.0f;
        if (wobble >= 360.0f) {
            wobble -= 360.0f;
        }
        if (i == 15) {
            MBMotionShiftSet(hero, 5, 0, 5, 0);
        }
        if (i == 20) {
            Hu3DModelAttrChange(boardEnding1_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
        }
        if (i == 45) {
            HuWinKill(window);
        }
        if (i == 50) {
            sound = HuAudFXPlay(0x3C3);
            Hu3DModelAttrChange(beam, HU3D_ATTR_DISPOFF, 0);
            spark->work[1] = 1;
            Hu3DModelLightDirSet(hero->omObj1->model[0], -119.0f, -4.0f, -3.0f);
            Hu3DModelLightColorSet(hero->omObj1->model[0], 0xFF, 0xFF, 0);
            Hu3DModelLightDirSet(boardEnding1_BowserObj->omObj1->model[0], 106.0f, -32.0f, -44.0f);
            Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 0xFF, 0xFF, 0);
        }
        HuPrcVSleep();
    }
    HuAudFXStop(sound);
    Hu3DModelAttrChange(beam, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    spark->work[0] = 1;
    Hu3DModelLightColorSet(hero->omObj1->model[0], 0, 0, 0);
    Hu3DModelLightColorSet(boardEnding1_BowserObj->omObj1->model[0], 0, 0, 0);
    smoke = boardEnding1_TexLoad(0xA01EE);
    boardEnding1_BowserObj->omObj1->rot.x = 10.0f;
    boardEnding1_BowserObj->omObj1->rot.z = 0.0f;
    target.x = -265.0f;
    target.y = 110.0f;
    target.z = 202.5f;
    boardEnding1_BlastCreate(&target, smoke, 0.5f, -8.0f);
    HuAudSeqFadeOut(120);
    omDelPrcObj(boardEnding1_BowserFloatProc);
    target.x = -11500.0f;
    target.y = 3000.0f;
    target.z = -14000.0f;
    boardEnding1_BowserObj->flags |= 1;
    HuAudFXPlay(0x3C6);
    for (i = 0; i < 60; i++) {
        boardEnding1_BowserObj->omObj1->rot.x += 60.0f;
        if (boardEnding1_BowserObj->omObj1->rot.x >= 360.0f) {
            boardEnding1_BowserObj->omObj1->rot.x -= 360.0f;
        }
        MBModelMoveStep(boardEnding1_BowserObj, &target, 400.0f);
        if (i == 30) {
            HuWinMesMaxSizeGet(1, boardEnding1_MesSize, 0x314);
            window = MBWinBlankCreate(80, 70, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
            HuWinMesSet(window, 0x314, -1, -1);
            HuAudFXPlay(0x123);
        }
        MBModelTurnStep(hero, &boardEnding1_BowserObj->coords, 15.0f);
        HuPrcVSleep();
    }
    HuWinKill(window);
    MBModelDispOff(boardEnding1_BowserObj);
    HuPrcSleep(35);
    HuAudFXPlay(0x3C9);
    sprite = InitEspriteSlot(espFileLoad(0xA01EF), 0, 1);
    Hu3DCam3DToViewport(0, &boardEnding1_BowserObj->coords, &screen);
    espPosSet(sprite, screen.x, screen.y);
    HuPrcSleep(30);
    MBBackKill();
    MBModelKill(boardEnding1_BowserObj);
    Hu3DModelKill(beam);
    espKill(sprite);
    spark->work[0] = 1;
}

// The winner stands at the place for the last scene; the others are loaded.
void boardEnding1_SpaceScene10(void) {
    Vec target;
    Object *hero;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i != boardEnding1_HeroNo) {
            MBPlayerModelCreate(i, boardEnding1_SpaceMotionTbl[gPlayers[i].character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
            MBModelTempAllocFree(gPlayers[i].player_obj);
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 0, 2);
            Hu3DModelLightCreate(gPlayers[i].player_obj->omObj1->model[0], 1);
            MBModelDispOff(gPlayers[i].player_obj);
        }
    }
    boardEnding1_GuideObj = MBModelFileCreate(0x8001C, 0xD, 0.8f, 0.8f, boardEnding1_SpaceGuideMotions);
    MBGuideFaceCreate(boardEnding1_GuideObj, 2, 8, boardEnding1_SpaceGuideFaceFile[0]);
    MBModelTempAllocFree(boardEnding1_GuideObj);
    MBModelDispOff(boardEnding1_GuideObj);
    MBBackLoad(28);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(1, 106.0f, 4.0f, 54.0f);
    PlayMusic(0x10);
    boardEnding1_MusicNo = 0x10;
    hero = HERO.player_obj;
    target.x = target.y = 0.0f;
    target.z = 2500.0f;
    hero->coords.x = boardEnding1_HeroEndPos.x;
    hero->coords.y = boardEnding1_HeroEndPos.y;
    hero->coords.z = boardEnding1_HeroEndPos.z;
    MBVecDirGet(&hero->coords, &target, &hero->rot);
    MBModelDispOn(hero);
    MBPlayerEyeMotionSet(&HERO, 0);
    Hu3DMotionAttrChange(hero->omObj1->model[0], HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
    HuPrcSleep(30);
    MBModelHookReset(boardEnding1_HeroItemModel);
    Hu3DModelKill(boardEnding1_HeroItemModel);
    MBMotionSet(hero, 0, 2);
}

// Creates a flat light that can turn and flicker or grow.
omObjData *boardEnding1_SparkCreate(s16 file, f32 x, f32 y, f32 z, u8 spin, u8 grow, f32 scale) {
    Vec pos;
    Vec rot;
    omObjData *obj;

    obj = omAddObj(500, 2, 0, -1, boardEnding1_SparkMain);
    obj->model[1] = HmfSprModelCreate((void *)-1, 0x68D, 8);
    HmfSprData[obj->model[1]].texture = file;
    HmfSprAttrChange(obj->model[1], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
    obj->model[0] = HmfSprData[obj->model[1]].model;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, &rot);
    obj->rot.y = MBVecAngleGet(&rot);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = spin;
    obj->work[3] = grow;
    obj->signals = 0;
    omSetTra(obj, x, y, z);
    if (grow == 1) {
        omSetSca(obj, 0.0f, 0.0f, 1.0f);
    } else {
        omSetSca(obj, scale, scale, 1.0f);
    }
    return obj;
}

// Turns and grows such a light.
void boardEnding1_SparkMain(omObjData *obj) {
    if (obj->work[1] == 1) {
        if (obj->work[2] == 1) {
            obj->rot.z += 20.0f;
            if (obj->rot.z >= 360.0f) {
                obj->rot.z -= 360.0f;
            }
            if (obj->signals == 0) {
                obj->scale.x = 0.8f;
                obj->scale.y = 0.8f;
                obj->signals = 1;
            } else {
                obj->scale.x = 1.2f;
                obj->scale.y = 1.2f;
                obj->signals = 0;
            }
        }
        if (obj->work[3] == 1) {
            if (obj->scale.x < 2.0f) {
                obj->scale.x += 0.4f;
                obj->scale.y += 0.4f;
            } else {
                obj->work[1] = 0;
                obj->scale.x = obj->scale.y = 0.0f;
            }
        }
    }
    if (obj->work[1] == 0) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
    }
    if (obj->work[0] == 1) {
        Hu3DModelKill(obj->model[0]);
        HmfSprData[obj->model[1]].model = -1;
        omDelObj(obj);
    }
}

// Loads a picture for sparks.
s16 boardEnding1_TexLoad(s32 id) {
    void *data = DataRead(id);
    s16 ret = HuAnimDataRead(data);

    HuMemMemoryFreePerm(data);
    return ret;
}

// Creates the smoke and the flash where the beam hits.
omObjData *boardEnding1_BlastCreate(Vec *pos, s16 file, f32 scaleStep, f32 alphaStep) {
    Vec2f screen;
    omObjData *obj = omAddObj(500, 2, 0, -1, boardEnding1_BlastMain);
    BlastWork *work = obj->data = HuMemAllocTag(sizeof(BlastWork), OM_OBJ_TAG);

    work->scaleStep = scaleStep;
    work->alphaStep = alphaStep;
    work->alpha = 255.0f;
    obj->model[0] = ModelRead3(0xA015C, 0x6A9);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 0xFF);
    work->file = espFileLoad(0xA01EE);
    obj->model[1] = InitEspriteSlot(work->file, 0, 1);
    espScaleSet(obj->model[1], 0.0f, 0.0f);
    Hu3DCam3DToViewport(0, pos, &screen);
    espPosSet(obj->model[1], screen.x, screen.y);
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    obj->scale.x = 0.0f;
    obj->scale.y = 0.0f;
    obj->scale.z = 1.0f;
    obj->work[0] = 0;
    // original bug: model[1] is the sprite of the flash, so the smoke in model[0] is not moved
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    return obj;
}

// Grows and fades the smoke and the flash.
void boardEnding1_BlastMain(omObjData *obj) {
    BlastWork *work = obj->data;

    obj->scale.x += work->scaleStep;
    if (obj->scale.x >= 1.0f) {
        if (obj->scale.x >= 2.0f) {
            espDispOff(obj->model[1]);
        }
        work->alpha += work->alphaStep;
        if (work->alpha < 0.0f) {
            Hu3DModelKill(obj->model[0]);
            espKill(obj->model[1]);
            omDelObj(obj);
            return;
        }
        Hu3DModelTPLvlSet(obj->model[0], work->alpha);
    }
    obj->scale.y = obj->scale.x;
    espScaleSet(obj->model[1], obj->scale.x, obj->scale.y);
    if (obj->work[0] == 1) {
        Hu3DModelKill(obj->model[0]);
        espKill(obj->model[1]);
        omDelObj(obj);
    }
}

/* has the angle reached the limit in the given direction */
u16 boardEnding1_AngleReached(f32 angle, f32 dir, f32 limit) {
    if (dir < 0.0f) {
        if (angle <= limit) {
            return 1;
        }
    } else if (angle >= limit) {
        return 1;
    }
    return 0;
}

// Bowser floats up and down.
void boardEnding1_BowserFloat(void) {
    f32 angle = 0.0f;

    boardEnding1_BowserFloatY = 0.0f;
    while (TRUE) {
        boardEnding1_BowserFloatY = sindf(angle) * 0.4f;
        boardEnding1_BowserObj->velocity.x += boardEnding1_BowserFloatY;
        angle += 8.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();
    }
}
