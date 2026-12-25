/*
 * Roll Out the Barrels, an item minigame for one player.
 *
 * Five of the six barrels hide an item and the last one hides Koopa Kid ("Baby Bowser" in the text of
 * the game). They are mixed step by step (rows and corners change places), then the player has about ten
 * seconds to choose a barrel and break it with a punch or a ground pound. The player gets the item in it,
 * Koopa Kid ends the game without an item.
 *
 * The states are GAME_... in rollOutTheBarrels_state. Most functions belong to one step of the mixing
 * (RowSwap, CornerSwap, RowRoll, PairSwap) or to one state of a barrel (BarrelWait, BarrelFall,
 * BarrelOpen, ...). The rest draws the water, the smoke and the trail of the item that rises.
 */
#include "common.h"
#include "types.h"
#include "enums.h"
#include "game/mgplayer.h"
#include "game/mgplayer_defs.h"
#include "game/mgobj.h"
#include "overlays/ovl_02.h"
#include "engine/debug.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

extern Gfx rollOutTheBarrels_billSetupDl[]; // display list with the settings for the flat pictures
extern s16 rollOutTheBarrels_state; // state of the game (GAME_...)
extern s16 rollOutTheBarrels_timeLeft; // frames left to choose a barrel
extern s8 rollOutTheBarrels_timerState; // 0 the time runs, 1 the time is up, 2 a barrel was chosen
extern s32 rollOutTheBarrels_turnSound; // sound of the turning barrels
extern s32 rollOutTheBarrels_openChara; // number of the BarrelChara in the chosen barrel
extern s32 rollOutTheBarrels_openItem; // content of the chosen barrel: item or KOOPA_KID
extern s32 rollOutTheBarrels_openBarrel; // number of the chosen barrel, -1 none
extern s32 rollOutTheBarrels_unusedValue1; // cleared at the start and never read
extern s32 rollOutTheBarrels_stepTime; // length of the current step
extern s32 rollOutTheBarrels_isStepDone; // the current step has ended
extern s32 rollOutTheBarrels_stepNo; // number of the current step
extern s16 rollOutTheBarrels_unusedValue2; // cleared at the start and never read
extern s32 rollOutTheBarrels_nextMotion; // motion that the player starts next, -1 none
extern BarrelPlayer *rollOutTheBarrels_player; // work of the player
extern BarrelChara *rollOutTheBarrels_charas; // contents of the barrels
extern Barrel *rollOutTheBarrels_barrels; // the barrels
extern BarrelCollider *rollOutTheBarrels_colliders; // colliders of the stage and the barrels
extern BarrelSmoke *rollOutTheBarrels_smokes; // smoke and dust
extern Vec *rollOutTheBarrels_trailPos; // last places of the item that rises, for its trail
extern s32 *rollOutTheBarrels_anims; // pictures of the trail and the smoke
extern s32 *rollOutTheBarrels_trailModels; // models of the trail
extern omObjData *rollOutTheBarrels_mainObj; // object of the main function

const s16 rollOutTheBarrels_startText[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0 }; // "START"
const s16 rollOutTheBarrels_finishText[] = { 0x8265, 0x8268, 0x826D, 0x8268, 0x8272, 0x8267, 0 }; // "FINISH"
const s16 rollOutTheBarrels_itemGetText[] = { 0x8268, 0x8273, 0x8264, 0x826C, 0x8266, 0x8264, 0x8273, 0x8149, 0x8148, 0 }; // "ITEMGET!?"

extern LogJamCamSave rollOutTheBarrels_cameraSaves[]; // camera in use, start and target of its movement
extern s32 rollOutTheBarrels_cameraTimer; // frames left in the camera movement
extern s32 rollOutTheBarrels_cameraTime; // length of the camera movement
extern s32 rollOutTheBarrels_exitTimer; // frames until the overlay is left early
extern s32 rollOutTheBarrels_isDebugShown; // the values of the camera are shown
extern s32 rollOutTheBarrels_debugX; // x of the debug text
extern s32 rollOutTheBarrels_debugY; // y of the debug text

extern omObjData *rollOutTheBarrels_stageObj; // object of the stage
extern s16 rollOutTheBarrels_isReady; // the overlay is set up
extern omObjData *rollOutTheBarrels_sparkObj; // object of the sparks

extern s32 rollOutTheBarrels_winFaces[]; // face picture of each character that is happy
extern s32 rollOutTheBarrels_loseFaces[]; // face picture of each character that is sad
extern s32 rollOutTheBarrels_stateTimer; // counts inside the current state
extern s32 rollOutTheBarrels_endTimer; // frames until the fade out at the end
extern s32 rollOutTheBarrels_endMotions[4]; // files of the motions at the end
extern s32 rollOutTheBarrels_playerNo; // number of the player
extern s32 rollOutTheBarrels_character; // character of the player
extern s32 rollOutTheBarrels_port; // controller of the player
extern s32 rollOutTheBarrels_isCom; // the player is played by the computer
extern f32 rollOutTheBarrels_greetPos[3]; // place where the player greets
extern Vec rollOutTheBarrels_stageHitPos; // center of the collider of the stage
extern Vec rollOutTheBarrels_stageHitOfs; // offset of the collider of the stage
extern f32 rollOutTheBarrels_stageHitSize[2]; // size of the collider of the stage
extern Vec rollOutTheBarrels_floatPos[3]; // x and z of the models on the water, y is their size
extern s32 rollOutTheBarrels_waterModel; // model of the water
extern u16 rollOutTheBarrels_waveAngle; // angle of the waves
extern f64 rollOutTheBarrels_waterX1; // x of the first water picture
extern f64 rollOutTheBarrels_waterY1; // y of the first water picture
extern f64 rollOutTheBarrels_waterX2; // x of the second water picture
extern f64 rollOutTheBarrels_waterY2; // y of the second water picture
extern omObjData *rollOutTheBarrels_barrelObj; // object that moves the barrels
extern omObjData *rollOutTheBarrels_charaObj; // object that moves the contents of the barrels
extern Vec rollOutTheBarrels_barrelHitOfs; // offset of the collider of a barrel
extern f32 rollOutTheBarrels_barrelHitSize[2]; // size of the collider of a barrel

extern void (*rollOutTheBarrels_extraStep)(omObjData *obj); // step that replaces the current one
extern Vec rollOutTheBarrels_barrelStartPos[6]; // places where the barrels start
extern f32 rollOutTheBarrels_stepTurns[3]; // degrees that a barrel rolls in a frame, for each level
extern f32 rollOutTheBarrels_stepHopHeights[3]; // half the height of a hop, for each level
extern u8 rollOutTheBarrels_shuffleTimes[]; // length of each step
extern s32 rollOutTheBarrels_burstStep; // step inside GAME_BURST and GAME_OPEN
extern s32 rollOutTheBarrels_openTimer; // frames since the barrels were opened
extern s32 rollOutTheBarrels_isStepSkipped; // the next step starts in the same frame
extern Vec rollOutTheBarrels_burstSmokePos[3]; // places of the smoke when a barrel bursts
extern Vec rollOutTheBarrels_burstCenter; // center of the barrel that bursts
extern Vec rollOutTheBarrels_dustPos[3]; // places of the dust around a barrel
extern f32 rollOutTheBarrels_dustScales[3]; // size of the dust
extern BarrelTexCoord rollOutTheBarrels_waterTexCoords[4]; // corners of the water picture
extern f32 rollOutTheBarrels_waterAlphaAngle; // angle of the wave for the alpha of the water
extern void (*rollOutTheBarrels_steps[])(omObjData *); // the 16 steps chosen for this game and the end mark
extern BarrelGrid *rollOutTheBarrels_waterGrid; // row and column of each vertex of the water
extern f32 rollOutTheBarrels_waterCellSize[2]; // distance of two vertices of the water in x and z
extern s16 rollOutTheBarrels_waterCellNum[2]; // number of vertices of the water in x and z
extern BarrelStart rollOutTheBarrels_startPosA[4]; // start places of the first group of barrels in a step
extern BarrelStart rollOutTheBarrels_startPosB[4]; // start places of the second group of barrels in a step
extern Barrel *rollOutTheBarrels_stepBarrelsA[4]; // first group of barrels in a step
extern Barrel *rollOutTheBarrels_stepBarrelsB[4]; // second group of barrels in a step
extern f32 rollOutTheBarrels_riseY[2]; // height at the start and the end when the item rises
extern f32 rollOutTheBarrels_curveX[2]; // x of the end and the start of the flight
extern f32 rollOutTheBarrels_curveY[2]; // y of the end and the start of the flight
extern f32 rollOutTheBarrels_curveZ[2]; // z of the end and the start of the flight
extern f32 rollOutTheBarrels_sparkOfsX[][4]; // x of the sparks for each part of the flight
extern s32 rollOutTheBarrels_sparkNo; // next place for a spark (0 to 3)
extern f32 rollOutTheBarrels_sparkOfsY[4]; // y of the four sparks
extern void (**rollOutTheBarrels_shuffleSteps[])(omObjData *); // four steps to choose from for each quarter of the shuffle

s32 rollOutTheBarrels_BarrelFuncCheck(void (*func)(omObjData *obj));
void rollOutTheBarrels_BarrelFuncSet(void (*func)(omObjData *obj));

void *memcpy(void *s1, const void *s2, unsigned int n);
void rollOutTheBarrels_MainInit(omObjData *);
void rollOutTheBarrels_CameraInit(void);
void *rollOutTheBarrels_MemAllocClear(s32 size);
s32 rollOutTheBarrels_BillModelVtxBuild(HuSprRes *anim, HmfData *hmf, f32 scale, u16 x, u16 y);

void rollOutTheBarrels_CameraSave(s32);
void rollOutTheBarrels_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time);
u16 rollOutTheBarrels_SpriteLoad(s32 file);
f32 rollOutTheBarrels_AngleGet(f32 x, f32 z);
f32 rollOutTheBarrels_Bezier(f32 t, f32 p0, f32 p1, f32 p2);
void rollOutTheBarrels_BezierVec(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out);

f32 rollOutTheBarrels_AngleStep(f32, f32, f32);
void rollOutTheBarrels_ExitOverlay(void);
void rollOutTheBarrels_Main(omObjData *);
void rollOutTheBarrels_PlayerCreate(void);
void rollOutTheBarrels_ColliderInit(void);
void rollOutTheBarrels_StageCreate(void);
void rollOutTheBarrels_CharaInit(void);
void rollOutTheBarrels_BarrelInit(void);
void rollOutTheBarrels_SmokeInit(void);
void rollOutTheBarrels_SparkInit(void);
void rollOutTheBarrels_CameraUpdate(omObjData *obj);
void rollOutTheBarrels_StageInit(omObjData *);

void rollOutTheBarrels_SparkMain(omObjData *obj);
void rollOutTheBarrels_PlayerInit(omObjData *obj);
void rollOutTheBarrels_PlayerMain(omObjData *obj);
void rollOutTheBarrels_PlayerPad(omObjData *obj);
void rollOutTheBarrels_PlayerComMain(omObjData *obj);
s32 rollOutTheBarrels_PlayerWalkFront(omObjData *obj);
void rollOutTheBarrels_PlayerPushUpdate(omObjData *obj);
void rollOutTheBarrels_PlayerPush(omObjData *obj, f32 angle, f32 dist);
void rollOutTheBarrels_PlayerMotionSet(omObjData *obj, s16 motion, s16 isQueued);
void rollOutTheBarrels_WaterMain(omObjData *obj);
f32 rollOutTheBarrels_WaterHeightGet(f32 x, f32 z);
BarrelCollider *rollOutTheBarrels_ColliderCreate(omObjData *obj, Vec *pos, BarrelHitFunc func);
void rollOutTheBarrels_ColliderSizeSet(BarrelCollider *hit, Vec *ofs, f32 *size);
BarrelCollider *rollOutTheBarrels_ColliderTouchCheck(omObjData *obj, Vec *prev);
BarrelCollider *rollOutTheBarrels_ColliderPunchCheck(omObjData *obj, Vec *prev);
void rollOutTheBarrels_ColliderPushOut(BarrelCollider *hit, omObjData *obj, Vec *prev);
void rollOutTheBarrels_BarrelTouch(BarrelCollider *hit, omObjData *obj, Vec *prev);
void rollOutTheBarrels_CharaMain(omObjData *obj);
void rollOutTheBarrels_KoopaKidRun(BarrelChara *chara);
void rollOutTheBarrels_CharaVanish(BarrelChara *chara);
void rollOutTheBarrels_CharaRise(BarrelChara *chara);
s32 rollOutTheBarrels_CharaDoneCheck(s32 no);
void rollOutTheBarrels_BarrelGameMain(omObjData *obj);
void rollOutTheBarrels_BarrelStartPosGet(s16 no, Vec *pos);
s16 rollOutTheBarrels_BarrelItemFind(s16 item);
void rollOutTheBarrels_BarrelObjInit(omObjData *obj);
s32 rollOutTheBarrels_SmokeCreate(s32 animNo, f32 x, f32 y, f32 z);
void rollOutTheBarrels_SparkCreate(f32 x, f32 y, f32 z);
void rollOutTheBarrels_WaterVtxInit(s16 modelNo);
void rollOutTheBarrels_WaterWave(s16 modelNo, s32 angle);
s32 rollOutTheBarrels_BillModelCreate(HuSprRes *anim, f32 alpha);
s32 rollOutTheBarrels_BillModelCopy(HuSprRes *anim, u16 modelNo, f32 alpha);
void rollOutTheBarrels_BillModelFrameSet(u16 modelNo, HuSprRes *anim, u16 no, f32 alpha);
s32 rollOutTheBarrels_WaterModelCreate(s32 modelNo);
void rollOutTheBarrels_WaterDraw(s32 modelNo, s32 baseNo, f32 x, f32 y, f32 x2, f32 y2, HuSprRes *anim, HuSprRes *anim2);
void rollOutTheBarrels_ObjDataSet(omObjData *obj, void *ptr);
u16 rollOutTheBarrels_ItemRandom(void);
f32 rollOutTheBarrels_AngleDiff(f32 a, f32 b);
void rollOutTheBarrels_ListShuffle(s32 *list, s32 num, u32 times);
void rollOutTheBarrels_ScreenPosGet(s32 camNo, Vec *pos, f32 *screen);
void rollOutTheBarrels_ExitCheck(omObjData *obj);
void *rollOutTheBarrels_ObjDataGet(omObjData *obj);
int abs(int);
f32 fabsf(f32);
s32 rollOutTheBarrels_ListEqualCheck(void *list, u32 bits, u32 num);
void rollOutTheBarrels_BarrelStandUp(omObjData *obj);
void rollOutTheBarrels_BarrelBurst(omObjData *obj);
void rollOutTheBarrels_BarrelOpen(omObjData *obj);
void rollOutTheBarrels_BarrelModelMove(Barrel *barrel);
void rollOutTheBarrels_BarrelFall(omObjData *obj);
void rollOutTheBarrels_BarrelWait(omObjData *obj);
s32 rollOutTheBarrels_BarrelFlagCheck(s32 flag);
void rollOutTheBarrels_BarrelTurnOver(omObjData *obj);
f32 rollOutTheBarrels_StepTurnGet(void);
f32 rollOutTheBarrels_StepHopHeightGet(void);
void rollOutTheBarrels_DustCreate(Vec *pos, s32 size);
void rollOutTheBarrels_BarrelJumpSide(omObjData *obj);
void rollOutTheBarrels_BarrelJumpBase(omObjData *obj);
void rollOutTheBarrels_BarrelWobble(omObjData *obj);
void rollOutTheBarrels_ModelDataSwap(s16 modelNo, s16 otherNo);
void rollOutTheBarrels_ModelCenterMove(s16 modelNo, Vec *ofs);
s32 rollOutTheBarrels_StepLevelGet(void);
void rollOutTheBarrels_SmokeMain(omObjData *obj);
void rollOutTheBarrels_ListSort(s16 *list, u16 num);

// Starts the minigame and adds its objects.
void rollOutTheBarrels_OvlEntry(void) {
    s16 camIndex;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 5000.0f);
    rollOutTheBarrels_CameraInit();
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgObjNum = 0;
    rollOutTheBarrels_state = 0;
    rollOutTheBarrels_timeLeft = 329;
    rollOutTheBarrels_timerState = 0;
    rollOutTheBarrels_turnSound = -1;
    rollOutTheBarrels_openChara = -1;
    rollOutTheBarrels_openItem = -1;
    rollOutTheBarrels_openBarrel = -1;
    rollOutTheBarrels_unusedValue1 = 0;
    rollOutTheBarrels_stepTime = 30;
    rollOutTheBarrels_isStepDone = 0;
    rollOutTheBarrels_stepNo = 0;
    rollOutTheBarrels_isReady = 0;
    rollOutTheBarrels_unusedValue2 = 0;
    rollOutTheBarrels_nextMotion = -1;
    rollOutTheBarrels_extraStep = NULL;
    rollOutTheBarrels_player = rollOutTheBarrels_MemAllocClear(sizeof(BarrelPlayer));
    rollOutTheBarrels_charas = rollOutTheBarrels_MemAllocClear(BARREL_NUM * sizeof(BarrelChara));
    rollOutTheBarrels_barrels = rollOutTheBarrels_MemAllocClear(BARREL_NUM * sizeof(Barrel));
    rollOutTheBarrels_colliders = rollOutTheBarrels_MemAllocClear(COLLIDER_NUM * sizeof(BarrelCollider));
    rollOutTheBarrels_smokes = rollOutTheBarrels_MemAllocClear(SMOKE_NUM * sizeof(BarrelSmoke));
    rollOutTheBarrels_trailPos = rollOutTheBarrels_MemAllocClear(TRAIL_LEN * sizeof(Vec));
    rollOutTheBarrels_anims = rollOutTheBarrels_MemAllocClear(0x80);
    rollOutTheBarrels_trailModels = rollOutTheBarrels_MemAllocClear(TRAIL_NUM * sizeof(s32));
    rollOutTheBarrels_mainObj = omAddObj(0x20, 0, 0, -1, rollOutTheBarrels_MainInit);
    GMesPreload(rollOutTheBarrels_startText, 1);
    GMesPreload(rollOutTheBarrels_finishText, 1);
    GMesPreload(rollOutTheBarrels_itemGetText, 1);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x40, 0x40, 0x40);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -64.0f, 47.0f, 89.0f);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(2, 0.0f, 104.0f, -58.0f);
}

// Sets the start values of the game.
void rollOutTheBarrels_MainInit(omObjData *obj) {
    obj->func = rollOutTheBarrels_Main;
    rollOutTheBarrels_PlayerCreate();
    rollOutTheBarrels_ColliderInit();
    rollOutTheBarrels_StageCreate();
    rollOutTheBarrels_CharaInit();
    rollOutTheBarrels_BarrelInit();
    rollOutTheBarrels_SmokeInit();
    rollOutTheBarrels_SparkInit();
    Hu3DBGColorSet(0, 180, 160);
    if (_CheckFlag(FLAG_COASTER)) {
        rollOutTheBarrels_isReady = 1;
    }
    PlayMusic(40);
}

// The rules: start, shuffle, choice and end.
void rollOutTheBarrels_Main(omObjData *obj) {
    rollOutTheBarrels_ExitCheck(obj);
    switch (rollOutTheBarrels_state) {
        case GAME_START:
            if (rollOutTheBarrels_stateTimer == 0 && WipeStatGet() == 0) {
                rollOutTheBarrels_stateTimer++;
            }
            break;
        case GAME_MESSAGE:
            if (GMesStatGet() == 0) {
                GMesCreate(GMES_MES_TIMER, rollOutTheBarrels_timeLeft / 30, 160, 32);
                rollOutTheBarrels_state = GAME_CHOOSE;
                mgPlayStat = MG_PLAY_GAME;
                rollOutTheBarrels_stateTimer = 0;
            }
            break;
        case GAME_CHOOSE:
            if (rollOutTheBarrels_timerState == 0) {
                GMesTimerValueSet(rollOutTheBarrels_timeLeft / 30);
                if (--rollOutTheBarrels_timeLeft < 26) {
                    GMesTimerEnd();
                    rollOutTheBarrels_timerState = 1;
                }
            }
            break;
        case GAME_GREET:
            if (rollOutTheBarrels_stateTimer == 0) {
                rollOutTheBarrels_stateTimer = 1;
            } else if (rollOutTheBarrels_CharaDoneCheck(rollOutTheBarrels_openChara) != 0) {
                rollOutTheBarrels_state = GAME_RESULT;
                rollOutTheBarrels_stateTimer = 0;
            }
            break;
        case GAME_RESULT:
            if (GMesStatGet() != 0) {
                break;
            }
            if (rollOutTheBarrels_openChara >= 0 && rollOutTheBarrels_openItem != KOOPA_KID) {
                if (rollOutTheBarrels_openItem != ITEM_BOWSER_BOMB) {
                    GMesCreate(GMES_MES_GOT_ITEM_A);
                    rollOutTheBarrels_nextMotion = 0x26;
                    HuCharTexAnimLoad(MgPlayerObjs[0]->model[0], 1, rollOutTheBarrels_character, rollOutTheBarrels_winFaces[rollOutTheBarrels_character]);
                    PlayMusic(0x53);
                    CharVoicePlay(rollOutTheBarrels_endMotions[0]);
                    rollOutTheBarrels_endTimer = 135;
                } else {
                    GMesCreate(GMES_MES_GOT_ITEM_B);
                    rollOutTheBarrels_nextMotion = 0x28;
                    HuCharTexAnimLoad(MgPlayerObjs[0]->model[0], 1, rollOutTheBarrels_character, rollOutTheBarrels_loseFaces[rollOutTheBarrels_character]);
                    PlayMusic(0x54);
                    rollOutTheBarrels_endTimer = 144;
                }
                gPlayers[rollOutTheBarrels_playerNo].coins_mg_bonus = rollOutTheBarrels_openItem;
                rollOutTheBarrels_timeLeft = 60;
            } else {
                GMesCreate(GMES_MES_GAME_OVER);
                rollOutTheBarrels_nextMotion = 0x27;
                HuCharTexAnimLoad(MgPlayerObjs[0]->model[0], 1, rollOutTheBarrels_character, rollOutTheBarrels_loseFaces[rollOutTheBarrels_character]);
                PlayMusic(0x56);
                gPlayers[rollOutTheBarrels_playerNo].coins_mg_bonus = -1;
                rollOutTheBarrels_timeLeft = 45;
                rollOutTheBarrels_endTimer = 132;
            }
            rollOutTheBarrels_state = GAME_WAIT;
            // fallthrough
        case GAME_WAIT:
            if (rollOutTheBarrels_endTimer <= 0) {
                rollOutTheBarrels_state = GAME_END;
                InitFadeOut(0, 20);
            } else {
                rollOutTheBarrels_endTimer--;
            }
            break;
        case GAME_END:
            if (WipeStatGet() == 0) {
                obj->func = (omObjFunc)rollOutTheBarrels_ExitOverlay;
            }
            break;
        case GAME_END + 1:
            break;
    }
}

// Leaves the minigame when the fade is over.
void rollOutTheBarrels_ExitOverlay(void) {
    Hu3DBGColorSet(0, 0, 0);
    HuAudSeqStop();
    omOvlReturnEx(1);
}

// Waits for the end and starts the fade.
void rollOutTheBarrels_ExitCheck(omObjData *obj) {
    if (rollOutTheBarrels_exitTimer != 0) {
        if (rollOutTheBarrels_exitTimer == 1) {
            obj->func = (omObjFunc)rollOutTheBarrels_ExitOverlay;
        }
        rollOutTheBarrels_exitTimer--;
    } else if (omSysExitReq == 1 && WipeStatGet() == 0) {
        rollOutTheBarrels_exitTimer = 20;
        InitFadeOut(0, rollOutTheBarrels_exitTimer);
        HuAudSeqFadeOut(rollOutTheBarrels_exitTimer);
        HuAudFXFadeOutAll(rollOutTheBarrels_exitTimer);
    }
}

// Sets the start position and the lens of the camera.
void rollOutTheBarrels_CameraInit(void) {
    HuCamera *cam;
    s32 i;

    Center.x = 0.0f;
    Center.y = 328.2f;
    Center.z = -70.0f;
    CRot.x = 329.25f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1616.0f;
    rollOutTheBarrels_CameraSave(0);
    rollOutTheBarrels_CameraSave(1);
    rollOutTheBarrels_cameraTime = 0;
    rollOutTheBarrels_cameraTimer = 0;
    omAddObj(0x1F, 0, 0, -1, rollOutTheBarrels_CameraUpdate);
    cam = gCameraList;
    for (i = 1; i < Hu3DBufNum; i++) {
        cam->viewports[i].vp.vscale[0] = cam->viewports[0].vp.vscale[0];
        cam->viewports[i].vp.vscale[1] = cam->viewports[0].vp.vscale[1];
        cam->viewports[i].vp.vscale[2] = cam->viewports[0].vp.vscale[2];
        cam->viewports[i].vp.vtrans[0] = cam->viewports[0].vp.vtrans[0];
        cam->viewports[i].vp.vtrans[1] = cam->viewports[0].vp.vtrans[1];
        cam->viewports[i].vp.vtrans[2] = cam->viewports[0].vp.vtrans[2];
    }
}

// Unused in the game: moves the camera with the controller and shows its values.
void rollOutTheBarrels_CameraDebug(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd;

    spd = 1.0f;
    switch (rollOutTheBarrels_isDebugShown) {
        case 1:
            if ((u16)HuPadBtn[0] & A_BUTTON) {
                spd = 2.0f;
            }
            if (HuPadBtn[0] & B_BUTTON) {
                spd = 0.5f;
            }
            if (HuPadBtnDown[0] & START_BUTTON) {
                Center.x = 0.0f;
                Center.y = 191.2f;
                Center.z = 0.2f;
                CRot.x = -14.5f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                CZoom = 1069.0f;
            } else {
                v[3] = (f32)HuPadStkY[0] * 0.125 * spd;
                v[4] = (f32)HuPadStkX[0] * 0.125 * spd;
                if (HuPadBtn[0] & L_JPAD) {
                    v[0] = 2.0 * spd;
                }
                if (HuPadBtn[0] & R_JPAD) {
                    v[0] = -(2.0 * spd);
                }
                if (HuPadBtn[0] & U_JPAD) {
                    v[2] = -(2.0 * spd);
                }
                if (HuPadBtn[0] & D_JPAD) {
                    v[2] = 2.0 * spd;
                }
                if (HuPadBtn[0] & U_CBUTTONS) {
                    v[1] = 2.0 * spd;
                }
                if (HuPadBtn[0] & D_CBUTTONS) {
                    v[1] = -(2.0 * spd);
                }
                if (HuPadBtn[0] & R_CBUTTONS) {
                    v[6] = 2.0 * spd;
                }
                if (HuPadBtn[0] & L_CBUTTONS) {
                    v[6] = -(2.0 * spd);
                }
                v[0] += Center.x;
                v[1] += Center.y;
                v[2] += Center.z;
                v[3] += CRot.x;
                v[4] += CRot.y;
                v[5] += CRot.z;
                v[6] += CZoom;
                rollOutTheBarrels_CameraMoveTo(v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            sprintf(omDbgStrBuf, "CAMERA TEST_MODE");
            DrawDebugText(rollOutTheBarrels_debugX + 20, rollOutTheBarrels_debugY + 80, omDbgStrBuf);
            sprintf(omDbgStrBuf, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            DrawDebugText(rollOutTheBarrels_debugX + 20, rollOutTheBarrels_debugY + 88, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            DrawDebugText(rollOutTheBarrels_debugX + 20, rollOutTheBarrels_debugY + 96, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ZOOM   %3.3f ", CZoom);
            DrawDebugText(rollOutTheBarrels_debugX + 20, rollOutTheBarrels_debugY + 104, omDbgStrBuf);
            mgPlayStat = MG_PLAY_READY;
            break;
        case 2:
            if ((HuPadBtn[0] & R_JPAD) || (HuPadBtn[0] & R_CBUTTONS)) {
                rollOutTheBarrels_debugX++;
            }
            if (HuPadBtn[0] & (L_JPAD | L_CBUTTONS)) {
                rollOutTheBarrels_debugX--;
            }
            if (HuPadBtn[0] & (D_JPAD | D_CBUTTONS)) {
                rollOutTheBarrels_debugY++;
            }
            if (HuPadBtn[0] & (U_JPAD | U_CBUTTONS)) {
                rollOutTheBarrels_debugY--;
            }
            fontcolor = 8;
            sprintf(omDbgStrBuf, "CAMERA TEST_MODE ");
            DrawDebugText(rollOutTheBarrels_debugX + 20, rollOutTheBarrels_debugY + 80, omDbgStrBuf);
            sprintf(omDbgStrBuf, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            DrawDebugText(rollOutTheBarrels_debugX + 20, rollOutTheBarrels_debugY + 88, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            DrawDebugText(rollOutTheBarrels_debugX + 20, rollOutTheBarrels_debugY + 96, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ZOOM   %3.3f ", CZoom);
            DrawDebugText(rollOutTheBarrels_debugX + 20, rollOutTheBarrels_debugY + 104, omDbgStrBuf);
            break;
        default:
            mgPlayStat = MG_PLAY_GAME;
            break;
    }
    if (HuPadBtnDown[0] & R_TRIG) {
        if (rollOutTheBarrels_isDebugShown & 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", Center.x, Center.y, Center.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", CRot.x, CRot.y, CRot.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", CZoom);
        }
        if (++rollOutTheBarrels_isDebugShown >= 3) {
            rollOutTheBarrels_isDebugShown = 0;
        }
    }
}

// NO-EFFECT-REVIEW: unused is never used. The stack frame of the original has 12 more bytes than the other variables need, and
// no variable was found that would need them.
void rollOutTheBarrels_CameraUpdate(omObjData *obj) {
    f32 t;
    Vec unused;

    if (rollOutTheBarrels_cameraTime <= 0) {
        return;
    }
    if (rollOutTheBarrels_cameraTimer == 0) {
        Center.x = rollOutTheBarrels_cameraSaves[0].center.x;
        Center.y = rollOutTheBarrels_cameraSaves[0].center.y;
        Center.z = rollOutTheBarrels_cameraSaves[0].center.z;
        CRot.x = rollOutTheBarrels_cameraSaves[0].rot.x;
        CRot.y = rollOutTheBarrels_cameraSaves[0].rot.y;
        CRot.z = rollOutTheBarrels_cameraSaves[0].rot.z;
        CZoom = rollOutTheBarrels_cameraSaves[0].zoom;
        if (CRot.x >= 360.0) {
            CRot.x -= 360.0;
        } else if (CRot.x < 0.0) {
            CRot.x += 360.0;
        }
        if (CRot.y >= 360.0) {
            CRot.y -= 360.0;
        } else if (CRot.y < 0.0) {
            CRot.y += 360.0;
        }
        if (CRot.z >= 360.0) {
            CRot.z -= 360.0;
        } else if (CRot.z < 0.0) {
            CRot.z += 360.0;
        }
        rollOutTheBarrels_cameraTime = 0;
    } else {
        t = (f32)rollOutTheBarrels_cameraTimer / (f32)rollOutTheBarrels_cameraTime;
        Center.x = rollOutTheBarrels_cameraSaves[1].center.x + t * (rollOutTheBarrels_cameraSaves[0].center.x - rollOutTheBarrels_cameraSaves[1].center.x);
        Center.y = rollOutTheBarrels_cameraSaves[1].center.y + t * (rollOutTheBarrels_cameraSaves[0].center.y - rollOutTheBarrels_cameraSaves[1].center.y);
        Center.z = rollOutTheBarrels_cameraSaves[1].center.z + t * (rollOutTheBarrels_cameraSaves[0].center.z - rollOutTheBarrels_cameraSaves[1].center.z);
        CRot.x = rollOutTheBarrels_cameraSaves[1].rot.x + t * (rollOutTheBarrels_cameraSaves[0].rot.x - rollOutTheBarrels_cameraSaves[1].rot.x);
        CRot.y = rollOutTheBarrels_cameraSaves[1].rot.y + t * (rollOutTheBarrels_cameraSaves[0].rot.y - rollOutTheBarrels_cameraSaves[1].rot.y);
        CRot.z = rollOutTheBarrels_cameraSaves[1].rot.z + t * (rollOutTheBarrels_cameraSaves[0].rot.z - rollOutTheBarrels_cameraSaves[1].rot.z);
        CZoom = rollOutTheBarrels_cameraSaves[1].zoom + t * (rollOutTheBarrels_cameraSaves[0].zoom - rollOutTheBarrels_cameraSaves[1].zoom);
        if (CRot.x >= 360.0) {
            CRot.x -= 360.0;
        } else if (CRot.x < 0.0) {
            CRot.x += 360.0;
        }
        if (CRot.y >= 360.0) {
            CRot.y -= 360.0;
        } else if (CRot.y < 0.0) {
            CRot.y += 360.0;
        }
        if (CRot.z >= 360.0) {
            CRot.z -= 360.0;
        } else if (CRot.z < 0.0) {
            CRot.z += 360.0;
        }
        if (rollOutTheBarrels_cameraTimer > 0) {
            rollOutTheBarrels_cameraTimer--;
        } else {
            rollOutTheBarrels_cameraTimer++;
        }
    }
}

// Stores the values of the camera.
void rollOutTheBarrels_CameraSave(s32 i) {
    if (CRot.x >= 360.0) {
        CRot.x -= 360.0;
    } else if (CRot.x < 0.0) {
        CRot.x += 360.0;
    }
    if (CRot.y >= 360.0) {
        CRot.y -= 360.0;
    } else if (CRot.y < 0.0) {
        CRot.y += 360.0;
    }
    if (CRot.z >= 360.0) {
        CRot.z -= 360.0;
    } else if (CRot.z < 0.0) {
        CRot.z += 360.0;
    }
    rollOutTheBarrels_cameraSaves[i].center.x = Center.x;
    rollOutTheBarrels_cameraSaves[i].center.y = Center.y;
    rollOutTheBarrels_cameraSaves[i].center.z = Center.z;
    rollOutTheBarrels_cameraSaves[i].rot.x = CRot.x;
    rollOutTheBarrels_cameraSaves[i].rot.y = CRot.y;
    rollOutTheBarrels_cameraSaves[i].rot.z = CRot.z;
    rollOutTheBarrels_cameraSaves[i].zoom = CZoom;
    rollOutTheBarrels_cameraSaves[i].unk1C = rollOutTheBarrels_cameraSaves[i].unk20 = 0.0f;
}

// Starts a camera move to a new view.
void rollOutTheBarrels_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        rollOutTheBarrels_cameraTimer = time - 1;
        rollOutTheBarrels_cameraTime = time;
        if (x != CAMERA_KEEP) {
            rollOutTheBarrels_cameraSaves[0].center.x = x;
        } else {
            rollOutTheBarrels_cameraSaves[0].center.x = Center.x;
        }
        if (y != CAMERA_KEEP) {
            rollOutTheBarrels_cameraSaves[0].center.y = y;
        } else {
            rollOutTheBarrels_cameraSaves[0].center.y = Center.y;
        }
        if (z != CAMERA_KEEP) {
            rollOutTheBarrels_cameraSaves[0].center.z = z;
        } else {
            rollOutTheBarrels_cameraSaves[0].center.z = Center.z;
        }
        if (rx != CAMERA_KEEP) {
            rollOutTheBarrels_cameraSaves[0].rot.x = rx;
        } else {
            rollOutTheBarrels_cameraSaves[0].rot.x = CRot.x;
        }
        if (ry != CAMERA_KEEP) {
            rollOutTheBarrels_cameraSaves[0].rot.y = ry;
        } else {
            rollOutTheBarrels_cameraSaves[0].rot.y = CRot.y;
        }
        if (rz != CAMERA_KEEP) {
            rollOutTheBarrels_cameraSaves[0].rot.z = rz;
        } else {
            rollOutTheBarrels_cameraSaves[0].rot.z = CRot.z;
        }
        if (zoom != CAMERA_KEEP) {
            rollOutTheBarrels_cameraSaves[0].zoom = zoom;
        } else {
            rollOutTheBarrels_cameraSaves[0].zoom = CZoom;
        }
        rollOutTheBarrels_CameraSave(1);
    }
}

// Adds the objects of the players.
void rollOutTheBarrels_PlayerCreate(void) {
    MgShadowTypeSet(1);
    MgPhysicsInit();
    MgJumpSpeed = 1.5f;
    MgGravity = 0.17f;
    MgFallTimeMax = 1.7f;
    MgPlayerObjs[MgPlayerNum++] = omAddObj(0x10, 10, 60, -1, rollOutTheBarrels_PlayerInit);
}

// Loads the model and motions of a player.
void rollOutTheBarrels_PlayerInit(omObjData *obj) {
    s32 motions[2] = { 0x55, 0x56 };
    u16 loops[2] = { 999, 999 };
    BarrelPlayer *player;
    MgPlayerData *work;
    s32 character;
    s32 file;
    s32 motion;
    s32 type;
    u16 playerNo;
    u16 i;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 0:
            playerNo = 0;
            break;
        case 1:
            playerNo = 1;
            break;
        case 2:
            playerNo = 2;
            break;
        case 3:
            playerNo = 3;
            break;
        default:
            playerNo = 0;
            break;
    }
    rollOutTheBarrels_playerNo = playerNo;
    rollOutTheBarrels_port = gPlayers[playerNo].port;
    if (gPlayers[playerNo].flags & PLAYER_IS_CPU) {
        rollOutTheBarrels_isCom = 1;
    } else {
        rollOutTheBarrels_isCom = 0;
    }
    character = gPlayers[playerNo].character;
    rollOutTheBarrels_character = character;
    file = CharFileNoTbl[character].motionDir;
    motion = CharFileNoTbl[character].model[2];
    MgPlayerCreate(obj, file, motion, playerNo, 0x689, 0x689);
    obj->func = rollOutTheBarrels_PlayerMain;
    work = obj->data;
    work->hitFunc = NULL;
    work->angle = 180.0f;
    work->punchReach = work->punchReach * 2.0;
    obj->model[3] = ModelRead3(7, 0x68D);
    obj->model[4] = ModelRead3(8, 0x68D);
    obj->model[6] = ModelRead3(9, 0x68D);
    obj->model[5] = ModelRead3(10, 0x68D);
    obj->model[7] = ModelRead3(12, 0x68D);
    obj->model[8] = ModelRead3(11, 0x68D);
    MgPlayerMotionRegisterData(obj, MG_MOTION_IDLE, file, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_WALK, file | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_RUN, file | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_PUNCH, file | 3, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_JUMP, file | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIPDROP, file | 6, 1, 27);
    MgPlayerMotionRegisterData(obj, MG_MOTION_BRAKE, file | 0xF, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIPDROP_END, file | 0x10, 2, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_LAND, file | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_THROW, file | 0x2B, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_RUN_TURN_R, file | 0x2D, 1, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_TURN, file | 0x31, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_GETUP_FRONT, file | 0x32, 2, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_GETUP_BACK, file | 0x33, 2, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_FREE, file | 0x54, 1, 999);
    rollOutTheBarrels_endMotions[0] = file | 0x54;
    MgPlayerMotionRegister(obj, 0x27, file | 0x57, 1, 999);
    rollOutTheBarrels_endMotions[1] = file | 0x57;
    type = rand8() & 1;
    MgPlayerMotionRegister(obj, 0x28, file | motions[type], 1, loops[type]);
    rollOutTheBarrels_endMotions[2] = file | motions[type];
    rollOutTheBarrels_ObjDataSet(obj, rollOutTheBarrels_player);
    player = rollOutTheBarrels_player;
    player->target = -1;
    player->isMistaken = player->isBehind = player->style = 0;
    player->pathNo = player->pathNum = 0;
    player->unk14 = 0;
    player->path = NULL;
    player->motionState = 0;
    player->isPushed = 0;
    player->state = player->time = 0;
    player->pushSpeed = player->pushAngle = 0.0f;
    for (i = 0; i < MOTION_QUEUE_NUM; i++) {
        player->motions[i] = -1;
    }
    if (rollOutTheBarrels_isCom != 0) {
        player->style = RAND8(5);
        switch (gPlayers[playerNo].cpu_difficulty) {
            case 0:
                if (RAND8(100) < 30) {
                    player->isMistaken = 1;
                }
                break;
            case 1:
                if (RAND8(100) < 20) {
                    player->isMistaken = 1;
                }
                break;
            case 2:
                if (RAND8(100) < 10) {
                    player->isMistaken = 1;
                }
                break;
            default:
                if (RAND8(100) < 5) {
                    player->isMistaken = 1;
                }
                break;
        }
        if (player->isMistaken) {
            player->target = KOOPA_KID;
        } else {
            player->target = rollOutTheBarrels_ItemRandom();
        }
    }
    MgObjTransSet(obj, 0.0f, 0.0f, 0.0f);
    MgObjRotSet(obj, 0.0f, 0.0f, 0.0f);
    MgPlayerHitFlagSet(obj, 0, 2);
    mgPlayStat = MG_PLAY_READY;
}

// Runs the player each frame.
void rollOutTheBarrels_PlayerMain(omObjData *obj) {
    BarrelPlayer *player = rollOutTheBarrels_ObjDataGet(obj);
    MgPlayerData *work = obj->data;
    BarrelCollider *hit;
    Vec prev;
    Vec pos;
    f32 screen[3];

    if (player->isPushed) {
        rollOutTheBarrels_PlayerPushUpdate(obj);
    }
    prev.x = obj->trans.x;
    prev.y = obj->trans.y;
    prev.z = obj->trans.z;
    switch (rollOutTheBarrels_state) {
        case GAME_CHOOSE:
            if (rollOutTheBarrels_isCom != 0) {
                rollOutTheBarrels_PlayerComMain(obj);
            }
            MgPlayerMain(obj);
            hit = rollOutTheBarrels_ColliderTouchCheck(obj, &prev);
            if (hit == NULL || hit->result == HIT_SIDE) {
                hit = rollOutTheBarrels_ColliderPunchCheck(obj, &prev);
            }
            if (hit != NULL) {
                if (hit->result >= HIT_STOMP) {
                    mgPlayStat = MG_PLAY_READY;
                    player->state = 0;
                }
            } else if (rollOutTheBarrels_timerState == 1 && obj->trans.y <= 0.0) {
                mgPlayStat = MG_PLAY_READY;
                player->state = 0;
                rollOutTheBarrels_timerState = 2;
            }
            break;
        case GAME_WALK:
            switch (rollOutTheBarrels_PlayerWalkFront(obj)) {
                case 0:
                case 1:
                case 2:
                    MgPlayerMain(obj);
                    break;
                default:
                    MgPlayerMain(obj);
                    rollOutTheBarrels_state = GAME_GREET;
                    mgPlayStat = MG_PLAY_READY;
                    break;
            }
            break;
        case GAME_GREET:
            mgPlayStat = MG_PLAY_READY;
            MgPlayerMain(obj);
            break;
        case GAME_BURST:
        case GAME_OPEN:
        case GAME_RESULT:
            mgPlayStat = MG_PLAY_READY;
            work->speed = 0.0f;
            MgPlayerMain(obj);
            break;
        default:
            MgPlayerMain(obj);
            break;
    }
    if (rollOutTheBarrels_nextMotion != -1) {
        MgPlayerMotionSet(obj, rollOutTheBarrels_nextMotion);
    }
    rollOutTheBarrels_PlayerPad(obj);
    MgPlayerMotionUpdate(obj);
    if (obj->trans.z > 100.0) {
        obj->trans.z = 100.0f;
    } else if (obj->trans.z < -1200.0) {
        obj->trans.z = -1200.0f;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    rollOutTheBarrels_ScreenPosGet(0, &pos, screen);
    if (screen[0] <= 30.0) {
        obj->trans.x += (30.0 - screen[0]) * screen[2] * 0.01;
    }
    if (screen[0] >= 290.0) {
        obj->trans.x -= (screen[0] - 290.0) * screen[2] * 0.01;
    }
}

// Reads the stick and buttons of a player.
void rollOutTheBarrels_PlayerPad(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 x;
    s32 y;

    if (mgPlayStat != MG_PLAY_READY || rollOutTheBarrels_state != GAME_CHOOSE) {
        x = HuPadStkX[work->padNo];
        y = HuPadStkY[work->padNo];
        if (x > 60) {
            x = 60;
        } else if (x < -60) {
            x = -60;
        } else {
            x = abs(x) < 8 ? 0 : x;
        }
        if (y > 60) {
            y = 60;
        } else if (y < -60) {
            y = -60;
        } else {
            y = abs(y) < 8 ? 0 : y;
        }
        if (x == 0 && y == 0) {
            if (MgStickSmooth(obj, x, y) == 0) {
                work->speed = 0.0f;
            }
        }
    }
}

/* play for the computer: walk to the chosen barrel and open it */
void rollOutTheBarrels_PlayerComMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    BarrelPlayer *player = rollOutTheBarrels_ObjDataGet(obj);
    Barrel *barrel;
    Vec goal;
    Vec middle;
    Vec start;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 angle;
    s32 i;

    HuPadStkX[work->padNo] = HuPadStkY[work->padNo] = 0;
    HuPadBtn[work->padNo] = HuPadBtnDown[work->padNo] = 0;
    barrel = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelItemFind(player->target)];
    switch (player->state) {
        case 0:
            if (fabs(barrel->pos.z - -500.0) < 100.0) {
                goal.x = barrel->pos.x;
                goal.y = barrel->pos.y;
                goal.z = barrel->pos.z;
                player->isBehind = 0;
            } else {
                goal.x = barrel->pos.x;
                goal.y = barrel->pos.y;
                goal.z = -500.0f;
                player->isBehind = 1;
            }
            middle.x = goal.x;
            middle.y = goal.y;
            middle.z = obj->trans.z;
            start.x = obj->trans.x;
            start.y = obj->trans.y;
            start.z = obj->trans.z;
            dx = goal.x - start.x;
            dz = goal.z - start.z;
            player->pathNum = sqrtf(dx * dx + dz * dz) / 100.0;
            if (player->pathNum < 2) {
                player->pathNum = 2;
            } else if (player->pathNum >= PATH_MAX) {
                player->pathNum = PATH_MAX;
            }
            if (player->path == NULL) {
                player->path = rollOutTheBarrels_MemAllocClear(PATH_MAX * sizeof(Vec));
            }
            for (i = 0; i < player->pathNum; i++) {
                rollOutTheBarrels_BezierVec((f32)i / player->pathNum, &start.x, &middle.x, &goal.x, &player->path[i].x);
            }
            player->pathNo = 0;
            player->state++;
            // fallthrough
        case 1:
            for (i = player->pathNo; i < player->pathNum; i++) {
                dx = player->path[player->pathNo].x - obj->trans.x;
                dz = player->path[player->pathNo].z - obj->trans.z;
                if (dx * dx + dz * dz < 400.0) {
                    player->pathNo++;
                } else {
                    angle = rollOutTheBarrels_AngleGet(dx, -dz);
                    HuPadStkX[work->padNo] = sindf(angle) * STICK_POWER;
                    HuPadStkY[work->padNo] = cosdf(angle) * STICK_POWER;
                    break;
                }
            }
            if (player->pathNo >= player->pathNum) {
                player->pathNo = 0;
                player->state++;
                rollOutTheBarrels_PlayerComMain(obj);
            }
            break;
        case 2:
            dx = barrel->pos.x - obj->trans.x;
            dz = barrel->pos.z - obj->trans.z;
            angle = rollOutTheBarrels_AngleGet(dx, -dz);
            HuPadStkX[work->padNo] = sindf(angle) * STICK_POWER;
            HuPadStkY[work->padNo] = cosdf(angle) * STICK_POWER;
            break;
    }
    dx = barrel->pos.x - obj->trans.x;
    dz = barrel->pos.z - obj->trans.z;
    dist = sqrtf(dx * dx + dz * dz);
    angle = rollOutTheBarrels_AngleGet(dx, -dz);
    switch (player->style) {
        case 0:
        case 1:
        case 2:
            if (dist < barrel->hit->radius + work->radius + work->punchReach + work->hitReach) {
                if (angle > 180.0) {
                    angle -= 360.0;
                }
                if (fabs(angle) <= 30.0) {
                    HuPadBtn[work->padNo] |= B_BUTTON;
                    HuPadBtnDown[work->padNo] |= B_BUTTON;
                }
            }
            break;
        default:
            if (obj->trans.y <= 4.0) {
                if (dist < 250.0) {
                    HuPadBtn[work->padNo] |= A_BUTTON;
                    HuPadBtnDown[work->padNo] |= A_BUTTON;
                }
            } else {
                HuPadBtn[work->padNo] |= A_BUTTON;
                if (dist < 20.0) {
                    HuPadBtn[work->padNo] |= Z_TRIG;
                    HuPadBtnDown[work->padNo] |= Z_TRIG;
                }
            }
            break;
    }
}

/* walk to the front after the barrel is open */
s32 rollOutTheBarrels_PlayerWalkFront(omObjData *obj) {
    MgPlayerData *work = obj->data;
    BarrelPlayer *player = rollOutTheBarrels_ObjDataGet(obj);
    f32 dx;
    f32 dz;
    f32 angle;
    f32 dist;

    HuPadStkX[work->padNo] = HuPadStkY[work->padNo] = 0;
    HuPadBtn[work->padNo] = HuPadBtnDown[work->padNo] = 0;
    mgPlayStat = MG_PLAY_GAME;
    dx = rollOutTheBarrels_greetPos[0] - obj->trans.x;
    dz = rollOutTheBarrels_greetPos[2] - obj->trans.z;
    angle = rollOutTheBarrels_AngleGet(dx, -dz);
    dist = sqrtf(dx * dx + dz * dz);
    switch (player->state) {
        case 0:
            HuPadStkX[work->padNo] = sindf(angle) * STICK_POWER;
            HuPadStkY[work->padNo] = cosdf(angle) * STICK_POWER;
            if (dist < 20.0) {
                MgPlayerMotionSet(obj, MG_MOTION_BRAKE);
                MgPlayerEffectPlay(obj, MG_EFFECT_BRAKE, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, work->angle + 180.0f);
                player->time = 0;
                player->state++;
            }
            return 0;
        case 1:
            if (++player->time >= 15) {
                player->time = 0;
                player->state++;
            }
            return 1;
        case 2:
            work->angle = rollOutTheBarrels_AngleStep(0.0f, work->angle, 20.0f);
            work->speed = 0.0f;
            if (fabs(rollOutTheBarrels_AngleDiff(work->speed, work->angle)) < 2.0) {
                player->state++;
            }
            return 2;
        default:
            player->time = 0;
            player->state = 0;
            work->speed = 0.0f;
            return 3;
    }
}

/* move the player that was pushed back and play the queued motions */
void rollOutTheBarrels_PlayerPushUpdate(omObjData *obj) {
    BarrelPlayer *player = rollOutTheBarrels_ObjDataGet(obj);
    MgPlayerData *work = obj->data;
    HmfModel *model = &HmfModelData[obj->model[0]];
    s32 i;

    HuPadBtn[rollOutTheBarrels_port] = HuPadBtnDown[rollOutTheBarrels_port] = 0;
    HuPadStkX[rollOutTheBarrels_port] = HuPadStkY[rollOutTheBarrels_port] = 0;
    if (player->pushDist < player->pushGoal) {
        work->speed = 0.0f;
        obj->trans.x += sindf(player->pushAngle) * player->pushSpeed;
        obj->trans.z += cosdf(player->pushAngle) * player->pushSpeed;
        player->pushDist += player->pushSpeed;
        if (player->pushTime > 10) {
            player->pushTime = 10;
        }
        player->pushSpeed *= cosdf(player->pushTime * 9.0f);
        return;
    }
    for (i = 0; i < MOTION_QUEUE_NUM; i++) {
        if (player->motions[i] != -1) {
            switch (player->motionState) {
                case 0:
                    if (MgPlayerMotionSet(obj, player->motions[i]) != 0) {
                        player->motionState++;
                    }
                    break;
                case 1:
                    if (model->nextMotionNo != player->motions[i]) {
                        player->motionState++;
                    }
                    break;
                case 2:
                    if (model->motionNo == player->motions[i] && Hu3DMotionData[model->motionNo].length <= model->motionTime) {
                        player->motionState = 0;
                        player->motions[i] = -1;
                    }
                    break;
            }
            break;
        }
    }
    if (i >= MOTION_QUEUE_NUM) {
        player->pushGoal = player->pushDist = player->pushSpeed = 0.0f;
        player->isPushed = 0;
    }
}

// Pushes a player away.
void rollOutTheBarrels_PlayerPush(omObjData *obj, f32 angle, f32 dist) {
    BarrelPlayer *player = rollOutTheBarrels_ObjDataGet(obj);

    player->isPushed = 1;
    player->pushAngle = angle;
    player->pushSpeed = dist * 0.05;
    player->motionState = 0;
    player->pushGoal = fabs(dist);
    player->pushDist = 0.0f;
    player->pushTime = 0;
}

// Changes the motion of a player.
void rollOutTheBarrels_PlayerMotionSet(omObjData *obj, s16 motion, s16 isQueued) {
    BarrelPlayer *player = rollOutTheBarrels_ObjDataGet(obj);
    s32 i;

    if (isQueued) {
        for (i = 0; i < MOTION_QUEUE_NUM; i++) {
            if (player->motions[i] == -1) {
                player->motions[i] = motion;
                if (i != 0) {
                    if (MgPlayerMotionSet(obj, player->motions[i]) != 0) {
                        player->motionState = 2;
                        player->motions[i] = -1;
                    }
                    break;
                }
            }
        }
    } else {
        MgPlayerMotionSet(obj, motion);
        player->motions[0] = -1;
        player->motionState = 0;
    }
}

// Adds the objects of the stage.
void rollOutTheBarrels_StageCreate(void) {
    omObjData *obj = omAddObj(0, 7, 0, -1, rollOutTheBarrels_StageInit);

    MgFloorObjs[MgFloorObjNum++] = obj;
    rollOutTheBarrels_stageObj = obj;
    MgStageObjSet(0);
}

// Loads the stage.
void rollOutTheBarrels_StageInit(omObjData *obj) {
    BarrelCollider *hit;
    MgObjWork *work;

    obj->func = rollOutTheBarrels_WaterMain;
    obj->model[0] = ModelRead(0x120000, 0x99);
    obj->model[1] = ModelRead(0x120002, 0x9D);
    rollOutTheBarrels_WaterVtxInit(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    obj->model[2] = rollOutTheBarrels_waterModel = rollOutTheBarrels_WaterModelCreate(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[2]);
    Hu3DModelPosSet(obj->model[2], 0.0f, -40.0f, -2350.0f);
    obj->work[0] = rollOutTheBarrels_SpriteLoad(0x120008);
    obj->work[1] = rollOutTheBarrels_SpriteLoad(0x120009);
    obj->model[3] = ModelRead(0x120003, 0x99);
    obj->model[4] = ModelRead(0x120004, 0x99);
    obj->model[5] = ModelRead(0x120005, 0x99);
    hit = rollOutTheBarrels_ColliderCreate(NULL, &rollOutTheBarrels_stageHitPos, rollOutTheBarrels_ColliderPushOut);
    rollOutTheBarrels_ColliderSizeSet(hit, &rollOutTheBarrels_stageHitOfs, rollOutTheBarrels_stageHitSize);
    hit->canPunch = 0;
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    MgObjBoxSet(obj, 0.0f, -800.0f, -1500.0f, 800.0f, 300.0f);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    InitFadeIn(0, 16);
}

/* move the water and the things that float on it */
void rollOutTheBarrels_WaterMain(omObjData *obj) {
    HuSprRes *anim;
    HuSprRes *anim2;
    s32 i;

    anim = SprAnimGet(obj->work[0]);
    anim2 = SprAnimGet(obj->work[1]);
    rollOutTheBarrels_WaterWave(obj->model[1], rollOutTheBarrels_waveAngle % 360);
    rollOutTheBarrels_WaterDraw(obj->model[2], obj->model[1], rollOutTheBarrels_waterX1, rollOutTheBarrels_waterY1, rollOutTheBarrels_waterX2, rollOutTheBarrels_waterY2, anim, anim2);
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSet(obj->model[i + 3], rollOutTheBarrels_floatPos[i].x, rollOutTheBarrels_WaterHeightGet(rollOutTheBarrels_floatPos[i].x, rollOutTheBarrels_floatPos[i].z) * rollOutTheBarrels_floatPos[i].y, rollOutTheBarrels_floatPos[i].z);
    }
    if (omPauseChk() + omAllPauseF == 0) {
        rollOutTheBarrels_waveAngle++;
        rollOutTheBarrels_waterX1 += 0.0875;
        rollOutTheBarrels_waterY1 += 0.075;
        rollOutTheBarrels_waterX2 -= 0.0875;
        rollOutTheBarrels_waterY2 += 0.075;
        rollOutTheBarrels_waterX1 = fmod(rollOutTheBarrels_waterX1, (u16)anim->width);
        rollOutTheBarrels_waterY1 = fmod(rollOutTheBarrels_waterY1, (u16)anim->width);
        rollOutTheBarrels_waterX2 = fmod(rollOutTheBarrels_waterX2, (u16)anim2->width);
        rollOutTheBarrels_waterY2 = fmod(rollOutTheBarrels_waterY2, (u16)anim2->height);
    }
}

/* height of the water at a position */
f32 rollOutTheBarrels_WaterHeightGet(f32 x, f32 z) {
    HmfModel *model = &HmfModelData[rollOutTheBarrels_waterModel];
    HmfData *hmf = model->hmf;
    Vtx *vtx = hmf->vtxBuf[Hu3DBufNo];
    u16 vtxNum = hmf->vtxNum;
    u16 num = 0;
    f64 height = 0.0;
    f32 dx;
    f32 dz;
    u16 i;

    x -= model->pos.x;
    z -= model->pos.z;
    for (i = 0; i < vtxNum; i++, vtx++) {
        dx = fabsf(vtx->v.ob[0] - x);
        dz = fabsf(vtx->v.ob[2] - z);
        if (dx < rollOutTheBarrels_waterCellSize[0] * 1.5 && dz < rollOutTheBarrels_waterCellSize[0] * 1.5) {
            height += vtx->v.ob[1];
            num++;
            if (num >= 10) {
                break;
            }
        }
    }
    return height / num + model->pos.y;
}

// Clears the list of colliders.
void rollOutTheBarrels_ColliderInit(void) {
    BarrelCollider *hit = rollOutTheBarrels_colliders;
    s32 i;

    for (i = 0; i < COLLIDER_NUM; i++, hit++) {
        hit->isUsed = hit->result = 0;
        hit->canPunch = 0;
        hit->height = hit->radius = 0.0f;
        hit->pos.x = hit->pos.y = hit->pos.z = 0.0f;
        hit->ofs.x = hit->ofs.y = hit->ofs.z = 0.0f;
        hit->obj = NULL;
        hit->func = NULL;
    }
}

// Adds a collider.
BarrelCollider *rollOutTheBarrels_ColliderCreate(omObjData *obj, Vec *pos, BarrelHitFunc func) {
    BarrelCollider *hit = rollOutTheBarrels_colliders;
    s32 i;

    for (i = 0; i < COLLIDER_NUM; i++, hit++) {
        if (!hit->isUsed) {
            hit->isUsed = 1;
            hit->result = HIT_NONE;
            if (pos != NULL) {
                hit->pos.x = pos->x;
                hit->pos.y = pos->y;
                hit->pos.z = pos->z;
            } else {
                hit->pos.x = hit->pos.y = hit->pos.z = 0.0f;
            }
            hit->ofs.x = hit->ofs.y = hit->ofs.z = 0.0f;
            hit->radius = 50.0f;
            hit->height = 50.0f;
            hit->canPunch = 1;
            hit->obj = obj;
            hit->func = func;
            break;
        }
    }
    return i < COLLIDER_NUM ? hit : NULL;
}

// Sets the size of a collider.
void rollOutTheBarrels_ColliderSizeSet(BarrelCollider *hit, Vec *ofs, f32 *size) {
    if (hit != NULL) {
        if (ofs != NULL) {
            hit->ofs.x = ofs->x;
            hit->ofs.y = ofs->y;
            hit->ofs.z = ofs->z;
        } else {
            hit->ofs.x = hit->ofs.y = hit->ofs.z = 0.0f;
        }
        if (size != NULL) {
            hit->radius = size[0];
            hit->height = size[1];
        } else {
            hit->radius = hit->height = 0.0f;
        }
    }
}

/* find the collider that the player touches */
BarrelCollider *rollOutTheBarrels_ColliderTouchCheck(omObjData *obj, Vec *prev) {
    BarrelCollider *hit = rollOutTheBarrels_colliders;
    MgPlayerData *work = obj->data;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dz;
    f32 radius;
    s32 i;

    for (i = 0; i < COLLIDER_NUM; i++, hit++) {
        if (hit->isUsed) {
            hit->result = HIT_NONE;
            if (hit->obj != NULL) {
                hit->pos.x = hit->obj->trans.x;
                hit->pos.y = hit->obj->trans.y;
                hit->pos.z = hit->obj->trans.z;
            }
            x = hit->pos.x + hit->ofs.x;
            y = hit->pos.y + hit->ofs.y;
            z = hit->pos.z + hit->ofs.z;
            radius = hit->radius + work->radius;
            x -= obj->trans.x;
            dx = fabsf(x);
            z -= obj->trans.z;
            dz = fabsf(z);
            if (dx > radius && dz > radius) {
                continue;
            }
            if (obj->trans.y + work->height < y || y + hit->height < obj->trans.y) {
                continue;
            }
            if (dx * dx + dz * dz <= radius * radius) {
                hit->result = HIT_SIDE;
                if (hit->func != NULL) {
                    hit->func(hit, obj, prev);
                }
                return hit;
            }
        }
    }
    return NULL;
}

/* find the collider that the player's punch touches */
BarrelCollider *rollOutTheBarrels_ColliderPunchCheck(omObjData *obj, Vec *prev) {
    BarrelCollider *hit = rollOutTheBarrels_colliders;
    MgPlayerData *work = obj->data;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dz;
    f32 frame;
    f32 radius;
    f32 angle;
    s32 i;

    if (work->actionFlags == MG_STATE_PUNCH) {
        frame = Hu3DMotionTimeGet(obj->model[0]);
        if (HmfModelData[obj->model[0]].nextMotionNo == 0xFF) {
            if (frame < 16.0f || frame > 20.0f) {
                return NULL;
            }
            for (i = 0; i < COLLIDER_NUM; i++, hit++) {
                if (hit->isUsed && hit->canPunch) {
                    hit->result = HIT_NONE;
                    if (hit->obj != NULL) {
                        hit->pos.x = hit->obj->trans.x;
                        hit->pos.y = hit->obj->trans.y;
                        hit->pos.z = hit->obj->trans.z;
                    }
                    x = hit->pos.x + hit->ofs.x;
                    y = hit->pos.y + hit->ofs.y;
                    z = hit->pos.z + hit->ofs.z;
                    radius = hit->radius + work->radius + work->punchReach + work->hitReach;
                    x -= obj->trans.x;
                    dx = fabs(x);
                    z -= obj->trans.z;
                    dz = fabs(z);
                    angle = fmod(rollOutTheBarrels_AngleGet(x, z) - work->angle + 360.0, 360.0);
                    if (angle >= 180.0) {
                        angle -= 360.0;
                    }
                    if (fabs(angle) >= 40.0) {
                        continue;
                    }
                    if (dx > radius && dz > radius) {
                        continue;
                    }
                    if (obj->trans.y + work->height < y || y + hit->height < obj->trans.y) {
                        continue;
                    }
                    if (dx * dx + dz * dz <= radius * radius) {
                        hit->result = HIT_ATTACK;
                        if (hit->func != NULL) {
                            hit->func(hit, obj, prev);
                        }
                        return hit;
                    }
                }
            }
        }
    }
    return NULL;
}

// Pushes an object out of a collider.
void rollOutTheBarrels_ColliderPushOut(BarrelCollider *hit, omObjData *obj, Vec *prev) {
    MgPlayerData *work = obj->data;
    f32 x = hit->pos.x + hit->ofs.x;
    f32 z = hit->pos.z + hit->ofs.z;
    f32 radius = hit->radius + work->radius;
    f32 dx = obj->trans.x - x;
    f32 dz = obj->trans.z - z;
    f32 scale;
    f64 dist = sqrtf(dx * dx + dz * dz);

    if (dist != 0.0) {
        scale = radius / dist;
    } else {
        dz = radius;
        scale = 1.0f;
    }
    obj->trans.x = x + dx * scale;
    obj->trans.z = z + dz * scale;
}

/* the player touches a barrel */
void rollOutTheBarrels_BarrelTouch(BarrelCollider *hit, omObjData *obj, Vec *prev) {
    MgPlayerData *work = obj->data;
    s32 last;
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
    f32 dx;
    f32 dz;
    f32 angle;
    f32 scale;

    last = hit->result;
    hit->result = HIT_SIDE;
    x = hit->pos.x + hit->ofs.x;
    y = hit->pos.y + hit->ofs.y;
    z = hit->pos.z + hit->ofs.z;
    radius = hit->radius + work->radius;
    dx = obj->trans.x - x;
    dz = obj->trans.z - z;
    angle = rollOutTheBarrels_AngleGet(dx, dz);
    if (y + hit->height < prev->y) {
        if (radius * radius > (x - prev->x) * (x - prev->x) + (z - prev->z) * (z - prev->z)) {
            if (work->actionFlags == MG_STATE_HIPDROP) {
                hit->result = HIT_STOMP;
            }
            obj->trans.y = y + hit->height + 20.0;
            work->velY = -1.3f;
            if (hit->result == HIT_STOMP) {
                rollOutTheBarrels_PlayerPush(obj, 0.0f, 260.0f);
                MgPlayerEffectPlay(obj, MG_EFFECT_POUND, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
            } else {
                if (angle > 30.0 && angle < 150.0) {
                    if (dz < 0.0) {
                        angle = 150.0f;
                    } else {
                        angle = 30.0f;
                    }
                } else if (angle > 210.0 && angle < 330.0) {
                    if (dz < 0.0) {
                        angle = 210.0f;
                    } else {
                        angle = 330.0f;
                    }
                }
                rollOutTheBarrels_PlayerPush(obj, angle, 200.0 * 1.15 - sqrtf(dx * dx + dz * dz));
                MgPlayerEffectPlay(obj, MG_EFFECT_HIT, x + sindf(angle) * radius * 0.5, obj->trans.y, z + cosdf(angle) * radius * 0.5, 60.0f, angle);
            }
            rollOutTheBarrels_PlayerMotionSet(obj, 6, 0);
            return;
        }
    }
    if (last == HIT_ATTACK && work->actionFlags == MG_STATE_PUNCH) {
        hit->result = HIT_PUNCH;
    }
    if (hit->result == HIT_PUNCH) {
        f64 dist = sqrtf(dx * dx + dz * dz);
        if (dist != 0.0) {
            scale = radius * 1.2 / dist;
        } else {
            dz = radius;
            scale = 1.0f;
        }
    } else {
        f64 dist = sqrtf(dx * dx + dz * dz);
        if (dist != 0.0) {
            scale = radius / dist;
        } else {
            dz = radius;
            scale = 1.0f;
        }
    }
    obj->trans.x = x + dx * scale;
    obj->trans.z = z + dz * scale;
    if (work->velY != VEL_Y_GROUNDED) {
        if (hit->result == HIT_PUNCH) {
            rollOutTheBarrels_PlayerPush(obj, angle, 50.0f);
            rollOutTheBarrels_PlayerMotionSet(obj, 6, 0);
            MgPlayerEffectPlay(obj, MG_EFFECT_HIT, x + sindf(angle) * radius * 0.5, obj->trans.y, z + cosdf(angle) * radius * 0.5, 60.0f, angle);
        }
    } else if (hit->result == HIT_PUNCH) {
        rollOutTheBarrels_PlayerPush(obj, angle, 50.0f);
        rollOutTheBarrels_PlayerMotionSet(obj, 0x21, 0);
        MgPlayerEffectPlay(obj, MG_EFFECT_HIT, x + sindf(angle) * radius * 0.5, 100.0f, z + cosdf(angle) * radius * 0.5, 90.0f, angle);
    }
}

// Loads the contents of the barrels: the item pictures and the trail.
void rollOutTheBarrels_CharaInit(void) {
    BarrelChara *chara = rollOutTheBarrels_charas;
    HuSprRes *anim;
    f32 scale;
    s32 i;
    s32 j;

    rollOutTheBarrels_anims[0] = rollOutTheBarrels_SpriteLoad(0x120007);
    anim = SprAnimGet(rollOutTheBarrels_anims[0]);
    for (i = 0; i < BARREL_NUM; i++, chara++) {
        chara->isUsed = 0;
        chara->item = 0;
        chara->state = 0;
        chara->time = 0;
        chara->trailNo = 0;
        chara->barrelNo = 0;
        chara->pathNum = 0;
        chara->pathNo = 0;
        chara->path = NULL;
        chara->func = NULL;
        if (i == 0) {
            chara->model[0] = rollOutTheBarrels_BillModelCreate(anim, 1.0f);
        } else {
            chara->model[0] = rollOutTheBarrels_BillModelCopy(anim, rollOutTheBarrels_charas[0].model[0], 1.0f);
        }
        for (j = 1; j < 12; j++) {
            chara->model[j] = -1;
        }
        chara->shadow = -1;
        Hu3DModelScaleSet(chara->model[0], 1.3f, 1.3f, 1.3f);
        Hu3DModelAttrChange(chara->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < TRAIL_NUM; i++) {
        scale = 1.3 - i / 5.0f * 0.3;
        rollOutTheBarrels_trailModels[i] = rollOutTheBarrels_BillModelCopy(anim, rollOutTheBarrels_charas[0].model[0], 0.0f);
        Hu3DModelScaleSet(rollOutTheBarrels_trailModels[i], scale, scale, scale);
        Hu3DModelAttrChange(rollOutTheBarrels_trailModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < TRAIL_LEN; i++) {
        rollOutTheBarrels_trailPos[i].x = rollOutTheBarrels_trailPos[i].y = rollOutTheBarrels_trailPos[i].z = 0.0f;
    }
    rollOutTheBarrels_charaObj = omAddObj(6, 1, 0, -1, rollOutTheBarrels_CharaMain);
}

// Runs the contents of the barrels each frame.
void rollOutTheBarrels_CharaMain(omObjData *obj) {
    BarrelChara *chara = rollOutTheBarrels_charas;
    HmfModel *model;
    s32 i;

    for (i = 0; i < BARREL_NUM; i++, chara++) {
        if (chara->isUsed && chara->model[0] != -1) {
            model = &HmfModelData[chara->model[0]];
            if (chara->func != NULL) {
                chara->func(chara);
            }
            if (chara->item == KOOPA_KID && !(model->attr & 4) && model->nextMotionNo == 0xFF) {
                if (Hu3DModelMotionMaxTimeGet(chara->model[0]) <= model->motionTime) {
                    model->motionTime = model->motionStart;
                }
            }
        }
    }
}

/* the Koopa Kid walks to its barrel */
void rollOutTheBarrels_KoopaKidWalk(BarrelChara *chara) {
    HmfModel *model;
    Vec goal;
    Vec middle;
    Vec start;
    f32 dx;
    f32 dz;
    s32 i;

    if (chara->item != KOOPA_KID) {
        chara->func = rollOutTheBarrels_CharaVanish;
        return;
    }
    model = &HmfModelData[chara->model[0]];
    switch (chara->state) {
        case 0:
            model->motionNo = Hu3DModelMotionGet(chara->model[1]);
            rollOutTheBarrels_BarrelStartPosGet(chara->barrelNo, &goal);
            goal.x -= 80.0;
            goal.z -= 50.0;
            start.x = model->pos.x;
            start.y = model->pos.y;
            start.z = model->pos.z;
            middle.x = start.x;
            middle.y = goal.y;
            middle.z = goal.z;
            dx = goal.x - start.x;
            dz = goal.z - start.z;
            chara->pathNum = sqrtf(dx * dx + dz * dz) / 100.0;
            if (chara->pathNum < 2) {
                chara->pathNum = 2;
            } else if (chara->pathNum >= PATH_MAX) {
                chara->pathNum = PATH_MAX;
            }
            if (chara->path == NULL) {
                chara->path = rollOutTheBarrels_MemAllocClear(PATH_MAX * sizeof(Vec));
            }
            for (i = 0; i < chara->pathNum; i++) {
                rollOutTheBarrels_BezierVec((f32)i / chara->pathNum, &start.x, &middle.x, &goal.x, &chara->path[i].x);
            }
            chara->pathNo = 0;
            chara->state++;
            // fallthrough
        case 1:
            for (i = chara->pathNo; i < chara->pathNum; i++) {
                dx = chara->path[chara->pathNo].x - model->pos.x;
                dz = chara->path[chara->pathNo].z - model->pos.z;
                if (dx * dx + dz * dz < 400.0) {
                    chara->pathNo++;
                } else {
                    model->rot.y = rollOutTheBarrels_AngleGet(dx, dz);
                    model->pos.x += sindf(model->rot.y) * 100.0 * 0.1325;
                    model->pos.z += cosdf(model->rot.y) * 100.0 * 0.1325;
                    break;
                }
            }
            if (chara->pathNo >= chara->pathNum) {
                Hu3DMotionShiftSet(chara->model[0], Hu3DModelMotionGet(chara->model[4]), 0, 30, 0);
                chara->pathNo = 0;
                chara->state++;
            }
            break;
        case 2:
            if (fabs(model->rot.y) > 1.0) {
                model->rot.y = rollOutTheBarrels_AngleStep(0.0f, model->rot.y, 30.0f);
            } else {
                model->rot.y = 0.0f;
                HuMemFree(chara->path);
                chara->path = NULL;
                chara->pathNum = 0;
                chara->pathNo = 0;
                chara->state++;
            }
            break;
        case 3:
            chara->state = 0;
            chara->func = NULL;
            break;
    }
    if (chara->shadow != -1) {
        Hu3DModelPosSet(chara->shadow, model->pos.x, 0.0f, model->pos.z);
    }
}

/* the Koopa Kid runs away from the player */
void rollOutTheBarrels_KoopaKidRun(BarrelChara *chara) {
    HmfModel *model;
    f32 base;
    f32 dir;
    f32 angle;
    f32 turn;
    f32 diff;

    if (chara != NULL && chara->isUsed) {
        if (chara->item != KOOPA_KID) {
            chara->func = rollOutTheBarrels_CharaVanish;
            return;
        }
        model = &HmfModelData[chara->model[0]];
        switch (chara->state) {
            case 0:
                model->motionNo = Hu3DModelMotionGet(chara->model[2]);
                model->motionTime = Hu3DModelMotionMaxTimeGet(chara->model[0]);
                model->motionSpeed = 1.0f;
                chara->state++;
                // fallthrough
            case 1:
                Hu3DMotionShiftSet(chara->model[0], Hu3DModelMotionGet(chara->model[1]), 0, 30, 0);
                chara->state++;
                break;
            case 2:
                if (model->nextMotionNo != 0xFF) {
                    chara->state++;
                }
                break;
            case 3:
                if (fabs(model->pos.x) > 650.0) {
                    base = 0.0f;
                    if (model->pos.x >= 0.0) {
                        dir = 1.0f;
                    } else {
                        dir = -1.0f;
                    }
                } else if (model->pos.x >= 0.0) {
                    base = 60.0f;
                    dir = 1.0f;
                } else {
                    base = -60.0f;
                    dir = -1.0f;
                }
                angle = rollOutTheBarrels_AngleGet(MgPlayerObjs[0]->trans.x - model->pos.x, MgPlayerObjs[0]->trans.z - model->pos.z);
                if (angle <= 45.0f) {
                    angle = -angle;
                }
                turn = 0.0f;
                do {
                    diff = fmod(angle - (base + turn) + 360.0, 360.0);
                    if (diff > 180.0) {
                        diff -= 360.0;
                    }
                    if (fabs(diff) >= 30.0) {
                        break;
                    }
                    turn += dir * 15.0;
                } while (fabs(turn) < 90.0);
                model->rot.y = rollOutTheBarrels_AngleStep(base + turn, model->rot.y, 30.0f);
                base = sindf(model->rot.y);
                model->pos.x += base * 100.0 * 0.1325;
                model->pos.z += cosdf(model->rot.y) * 100.0 * 0.1325;
                if (fabs(model->pos.x) >= 1000.0 || model->pos.z >= 300.0) {
                    Hu3DModelAttrChange(chara->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    if (chara->shadow != -1) {
                        Hu3DModelAttrChange(chara->shadow, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    }
                    chara->state = 0;
                    chara->isUsed = 0;
                    chara->func = NULL;
                }
                break;
        }
        if (chara->shadow != -1) {
            Hu3DModelPosSet(chara->shadow, model->pos.x, 0.0f, model->pos.z);
        }
    }
}

// Koopa Kid shows itself in the chosen barrel.
void rollOutTheBarrels_CharaShow(BarrelChara *chara) {
    HmfModel *model;

    if (chara != NULL && chara->isUsed) {
        if (chara->item != KOOPA_KID) {
            chara->func = rollOutTheBarrels_CharaVanish;
            return;
        }
        model = &HmfModelData[chara->model[0]];
        switch (chara->state) {
            case 0:
                model->motionNo = Hu3DModelMotionGet(chara->model[2]);
                model->motionTime = 0.0f;
                model->motionSpeed = 1.0f;
                chara->state++;
                // fallthrough
            case 1:
                Hu3DMotionShiftSet(chara->model[0], Hu3DModelMotionGet(chara->model[3]), 0, 30, 0);
                chara->state++;
                break;
            case 2:
                break;
        }
        if (chara->shadow != -1) {
            Hu3DModelPosSet(chara->shadow, model->pos.x, 0.0f, model->pos.z);
        }
    }
}

/* an item that was not chosen disappears */
void rollOutTheBarrels_CharaVanish(BarrelChara *chara) {
    HuSprRes *anim;
    HmfModel *model;
    f32 scale = 0.0f;

    if (chara != NULL && chara->isUsed) {
        if (chara->item == KOOPA_KID) {
            chara->func = rollOutTheBarrels_KoopaKidRun;
            return;
        }
        anim = SprAnimGet(rollOutTheBarrels_anims[0]);
        model = &HmfModelData[chara->model[0]];
        switch (chara->state) {
            case 0:
                rollOutTheBarrels_SmokeCreate(-1, model->pos.x, -100.0f, model->pos.z + 20.0);
                chara->time = 0;
                chara->state++;
                // fallthrough
            case 1:
                scale = 1.0 - (f32)chara->time / 30.0;
                if (scale < 0.0) {
                    scale = 0.0f;
                }
                scale = sindf(scale * 90.0);
                rollOutTheBarrels_BillModelFrameSet(chara->model[0], anim, chara->item, scale * scale);
                if (++chara->time >= 30) {
                    chara->time = 0;
                    chara->state++;
                }
                break;
            case 2:
                Hu3DModelAttrChange(chara->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                if (chara->shadow != -1) {
                    Hu3DModelAttrChange(chara->shadow, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                chara->isUsed = 0;
                chara->func = NULL;
                chara->time = 0;
                chara->state = 0;
                break;
        }
        if (chara->shadow != -1) {
            Hu3DModelPosSet(chara->shadow, model->pos.x, 0.0f, model->pos.z);
            if (chara->state == 1) {
                Hu3DModelScaleSet(chara->shadow, scale * scale, scale * scale, scale * scale);
            }
        }
    }
}

/* the item that was chosen rises and flies to the player */
// NO-EFFECT-REVIEW: the two one-pass "do { } while (0)" around chara->time++ do nothing. The ROM reads the time again right
// after it stores it, and without them the compiler keeps the stored value in a register. Tried without success: ++, += 1,
// x = x + 1, the assignment inside the expression, a helper variable, a for loop and another order of the calculation.
void rollOutTheBarrels_CharaRise(BarrelChara *chara) {
    HuSprRes *anim;
    HmfModel *model;
    HmfModel *trail;
    s32 sparkNo = -1;
    f32 power = 0.0f;
    f32 middleX;
    f32 middleY;
    f32 middleZ;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 x;
    f32 y;
    f32 z;
    f32 t;
    f32 angle;
    f32 wave;
    f32 scale;
    s32 time;
    s32 no;
    s32 i;

    if (chara != NULL && chara->isUsed) {
        if (chara->item == KOOPA_KID) {
            chara->func = rollOutTheBarrels_KoopaKidRun;
            return;
        }
        model = &HmfModelData[chara->model[0]];
        switch (chara->state) {
            case 0:
                for (i = 0; i < TRAIL_LEN; i++) {
                    rollOutTheBarrels_trailPos[i].x = model->pos.x;
                    rollOutTheBarrels_trailPos[i].y = model->pos.y;
                    rollOutTheBarrels_trailPos[i].z = model->pos.z;
                }
                anim = SprAnimGet(rollOutTheBarrels_anims[0]);
                for (i = 0; i < TRAIL_NUM; i++) {
                    wave = 1.0 - i / 5.0f;
                    rollOutTheBarrels_BillModelFrameSet(rollOutTheBarrels_trailModels[i], anim, chara->item, wave);
                    Hu3DModelAttrChange(rollOutTheBarrels_trailModels[i], HU3D_ATTR_DISPOFF, 0);
                }
                rollOutTheBarrels_riseY[0] = model->pos.y;
                rollOutTheBarrels_riseY[1] = model->pos.y + 150.0;
                chara->trailNo = 0;
                chara->time = 0;
                chara->state++;
                // fallthrough
            case 1:
                if (!(chara->time & 7)) {
                    sparkNo = 0;
                }
                wave = sindf(chara->time / 30.0f * 90.0);
                model->pos.y = rollOutTheBarrels_riseY[0] + wave * wave * (rollOutTheBarrels_riseY[1] - rollOutTheBarrels_riseY[0]);
                if (++chara->time >= 30) {
                    model->pos.y = rollOutTheBarrels_riseY[1];
                    chara->time = 0;
                    chara->state++;
                }
                break;
            case 2:
                do { chara->time++; } while (0);
                t = chara->time * 8 - 180;
                t = sindf(t) * 1.2 * 20.0;
                model->pos.y = t + rollOutTheBarrels_riseY[1];
                if (!(chara->time & 7)) {
                    sparkNo = 1;
                }
                if (rollOutTheBarrels_state == GAME_GREET) {
                    rollOutTheBarrels_riseY[1] = model->pos.y;
                    rollOutTheBarrels_curveX[0] = MgPlayerObjs[0]->trans.x;
                    rollOutTheBarrels_curveY[0] = 350.0f;
                    rollOutTheBarrels_curveZ[0] = MgPlayerObjs[0]->trans.z;
                    rollOutTheBarrels_curveX[1] = model->pos.x;
                    rollOutTheBarrels_curveY[1] = model->pos.y;
                    rollOutTheBarrels_curveZ[1] = model->pos.z;
                    chara->time = 0;
                    chara->state++;
                }
                break;
            case 3:
                if (!(chara->time & 3)) {
                    sparkNo = 0;
                }
                time = chara->time;
                middleX = rollOutTheBarrels_curveX[0] * 0.5 + 200.0;
                middleY = rollOutTheBarrels_curveY[0] * 0.5 + 60.0;
                middleZ = rollOutTheBarrels_curveZ[0] * 0.5 + 60.0;
                endX = rollOutTheBarrels_curveX[1];
                endY = rollOutTheBarrels_curveY[1] - 50.0;
                endZ = rollOutTheBarrels_curveZ[1];
                if (time >= 0) {
                    t = 1.0 - time / 30.0f;
                    t = t > 1.0 ? 1.0f : t;
                    x = rollOutTheBarrels_curveX[0] * (1.0 - t) * (1.0 - t) * (1.0 - t) + middleX * 3.0 * t * (1.0 - t) * (1.0 - t) + endX * 3.0 * t * t * (1.0 - t) + t * rollOutTheBarrels_curveX[1] * t * t;
                    y = rollOutTheBarrels_curveY[0] * (1.0 - t) * (1.0 - t) * (1.0 - t) + middleY * 3.0 * t * (1.0 - t) * (1.0 - t) + endY * 3.0 * t * t * (1.0 - t) + (rollOutTheBarrels_curveY[1] + -20.0f) * t * t * t;
                    z = rollOutTheBarrels_curveZ[0] * (1.0 - t) * (1.0 - t) * (1.0 - t) + middleZ * 3.0 * t * (1.0 - t) * (1.0 - t) + endZ * 3.0 * t * t * (1.0 - t) + t * rollOutTheBarrels_curveZ[1] * t * t;
                } else {
                    power = power - 0.25 < 8.0 ? 8.0f : power - 0.25;
                    x = rollOutTheBarrels_curveX[1];
                    angle = -time * 6.0 + 30.0;
                    if (sindf(angle) < sindf(-time * 6.0) * power) {
                        y = rollOutTheBarrels_curveY[1] + -20.0f + sindf(angle) * power + 1.0f;
                    } else {
                        y = rollOutTheBarrels_curveY[1] + -20.0f + sindf(-time * 6.0) * power + 1.0f;
                    }
                    z = 0.0f;
                }
                model->pos.x = x;
                model->pos.y = y;
                model->pos.z = z;
                if (++chara->time > 30) {
                    model->pos.x = rollOutTheBarrels_curveX[0];
                    model->pos.y = rollOutTheBarrels_curveY[0];
                    model->pos.z = rollOutTheBarrels_curveZ[0];
                    chara->time = 0;
                    chara->state++;
                }
                break;
            case 4:
                if (!(chara->time & 0xF)) {
                    sparkNo = 2;
                }
                do { chara->time++; } while (0);
                t = chara->time * 8 - 180;
                t = sindf(t) * 1.2 * 20.0;
                model->pos.y = t + rollOutTheBarrels_curveY[0];
                break;
        }
        for (i = 0; i < TRAIL_NUM; i++) {
            trail = &HmfModelData[rollOutTheBarrels_trailModels[i]];
            if (!(trail->attr & 4)) {
                no = chara->trailNo - i;
                while (no < 0) {
                    no += TRAIL_LEN;
                }
                while (no >= TRAIL_LEN) {
                    no -= TRAIL_LEN;
                }
                trail->pos.x = rollOutTheBarrels_trailPos[no].x;
                trail->pos.y = rollOutTheBarrels_trailPos[no].y - i * 20.0 * 0.5;
                trail->pos.z = rollOutTheBarrels_trailPos[no].z - i * 20.0;
                if (chara->state >= 4 && chara->time >= i * 2) {
                    trail->attr |= 4;
                }
            }
        }
        if (++chara->trailNo >= TRAIL_LEN) {
            chara->trailNo -= TRAIL_LEN;
        }
        rollOutTheBarrels_trailPos[chara->trailNo].x = model->pos.x;
        rollOutTheBarrels_trailPos[chara->trailNo].y = model->pos.y;
        rollOutTheBarrels_trailPos[chara->trailNo].z = model->pos.z;
        if (sparkNo != -1) {
            if (++rollOutTheBarrels_sparkNo >= 4) {
                rollOutTheBarrels_sparkNo = 0;
            }
            rollOutTheBarrels_SparkCreate(model->pos.x + rollOutTheBarrels_sparkOfsX[sparkNo][rollOutTheBarrels_sparkNo], model->pos.y + rollOutTheBarrels_sparkOfsY[rollOutTheBarrels_sparkNo] + 100.0, model->pos.z);
        }
        if (chara->shadow != -1) {
            Hu3DModelPosSet(chara->shadow, model->pos.x, 0.0f, model->pos.z);
            scale = 1.0 - model->pos.y / 800.0;
            if (scale < 0.7) {
                scale = 0.7f;
            }
            if (chara->state == 1) {
                Hu3DModelScaleSet(chara->shadow, scale, scale, scale);
            }
        }
    }
}

// Takes a free entry for an item or Koopa Kid and loads the models of Koopa Kid.
s32 rollOutTheBarrels_CharaCreate(s16 item) {
    BarrelChara *chara = rollOutTheBarrels_charas;
    HuSprRes *anim;
    s32 i;

    anim = SprAnimGet(rollOutTheBarrels_anims[0]);
    for (i = 0; i < BARREL_NUM; i++, chara++) {
        if (!chara->isUsed) {
            chara->isUsed = 1;
            chara->item = item;
            if (item != KOOPA_KID) {
                rollOutTheBarrels_BillModelFrameSet(chara->model[0], anim, chara->item, 1.0f);
                Hu3DModelAttrChange(chara->model[0], HU3D_ATTR_DISPOFF, 0);
            } else {
                chara->model[5] = chara->model[0];
                chara->model[0] = ModelRead3(0x800B0, 0x99);
                chara->model[1] = ModelRead3(0x800B3, 0x9D);
                chara->model[2] = ModelRead3(0x800B6, 0x9D);
                chara->model[3] = ModelRead3(0x800B2, 0x9D);
                chara->model[4] = Hu3DModelLink(chara->model[0]);
                Hu3DModelAttrChange(chara->model[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                chara->shadow = ModelRead3(0xD, 0x99);
                Hu3DModelScaleSet(chara->shadow, 1.2f, 1.2f, 1.2f);
                chara->func = rollOutTheBarrels_KoopaKidWalk;
            }
            break;
        }
    }
    if (i >= BARREL_NUM) {
        i = -1;
    }
    return i;
}

// Puts an item or Koopa Kid at a position.
void rollOutTheBarrels_CharaPosSet(s32 no, f32 x, f32 y, f32 z) {
    if (rollOutTheBarrels_charas[no].item == KOOPA_KID) {
        y = 0.0f;
    }
    Hu3DModelPosSet(rollOutTheBarrels_charas[no].model[0], x, y, z);
}

// The barrel was not chosen: an item disappears, Koopa Kid runs away.
void rollOutTheBarrels_CharaNotChosenStart(s32 no) {
    if (rollOutTheBarrels_charas[no].isUsed) {
        rollOutTheBarrels_charas[no].state = 0;
        rollOutTheBarrels_charas[no].time = 0;
        if (rollOutTheBarrels_charas[no].item != KOOPA_KID) {
            rollOutTheBarrels_charas[no].func = rollOutTheBarrels_CharaVanish;
        } else {
            rollOutTheBarrels_charas[no].func = rollOutTheBarrels_KoopaKidRun;
        }
    }
}

// The barrel was chosen: an item flies to the player, Koopa Kid shows itself.
void rollOutTheBarrels_CharaChosenStart(s32 no) {
    if (no >= 0) {
        if (rollOutTheBarrels_charas[no].isUsed) {
            rollOutTheBarrels_charas[no].state = 0;
            rollOutTheBarrels_charas[no].time = 0;
            if (rollOutTheBarrels_charas[no].item != KOOPA_KID) {
                rollOutTheBarrels_charas[no].func = rollOutTheBarrels_CharaRise;
            } else {
                rollOutTheBarrels_charas[no].func = rollOutTheBarrels_CharaShow;
            }
        }
    }
}

// Sets the model attributes of the content of a barrel.
void rollOutTheBarrels_CharaAttrSet(u16 no, s32 mask, s32 attr) {
    Hu3DModelAttrChange(rollOutTheBarrels_charas[no].model[0], mask, attr);
    if (rollOutTheBarrels_charas[no].shadow != -1) {
        Hu3DModelAttrChange(rollOutTheBarrels_charas[no].shadow, mask, attr);
    }
}

// Sets the model attributes of the contents of all barrels.
void rollOutTheBarrels_CharaAttrSetAll(s32 mask, s32 attr) {
    BarrelChara *chara = rollOutTheBarrels_charas;
    s32 i;

    for (i = 0; i < BARREL_NUM; i++, chara++) {
        if (chara->isUsed && chara->model[0] != -1) {
            Hu3DModelAttrChange(chara->model[0], mask, attr);
            if (chara->shadow != -1) {
                Hu3DModelAttrChange(chara->shadow, mask, attr);
            }
        }
    }
}

// Checks if the item has reached the player.
s32 rollOutTheBarrels_CharaDoneCheck(s32 no) {
    if (no < 0 || rollOutTheBarrels_charas[no].item == KOOPA_KID) {
        return 1;
    }
    return rollOutTheBarrels_charas[no].state >= 4;
}

// Gives the shadow of a barrel to its content.
void rollOutTheBarrels_CharaShadowSet(s32 no, s32 modelNo) {
    if (rollOutTheBarrels_charas[no].shadow == -1) {
        rollOutTheBarrels_charas[no].shadow = modelNo;
        Hu3DModelScaleSet((s16)modelNo, 1.0f, 1.0f, 1.0f);
    } else {
        Hu3DModelAttrChange((s16)modelNo, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(rollOutTheBarrels_charas[no].shadow, HU3D_ATTR_DISPOFF, 0);
    }
}

// Loads the barrels.
void rollOutTheBarrels_BarrelInit(void) {
    s32 delays[BARREL_NUM];
    Barrel *barrel = rollOutTheBarrels_barrels;
    u32 i;

    for (i = 0; i < BARREL_NUM; i++) {
        delays[i] = i * 2;
    }
    rollOutTheBarrels_ListShuffle(delays, BARREL_NUM, 64);
    for (i = 0; i < BARREL_NUM; i++, barrel++) {
        barrel->obj = omAddObj(i + 7, 5, 0, -1, rollOutTheBarrels_BarrelObjInit);
        barrel->no = i;
        if (i < 5) {
            barrel->item = mgItemTbl[i];
        } else {
            barrel->item = KOOPA_KID;
        }
        barrel->charaNo = rollOutTheBarrels_CharaCreate(barrel->item);
        barrel->flags = BARREL_STANDS;
        barrel->state = 0;
        barrel->time = 0;
        barrel->speed = 0.0f;
        rollOutTheBarrels_charas[barrel->charaNo].barrelNo = i;
        rollOutTheBarrels_BarrelStartPosGet(i, &barrel->pos);
        barrel->rot.x = barrel->rot.y = barrel->rot.z = 0.0f;
        barrel->scale.x = barrel->scale.y = barrel->scale.z = 1.0f;
        barrel->hit = rollOutTheBarrels_ColliderCreate(barrel->obj, &barrel->pos, rollOutTheBarrels_BarrelTouch);
        rollOutTheBarrels_ColliderSizeSet(barrel->hit, &rollOutTheBarrels_barrelHitOfs, rollOutTheBarrels_barrelHitSize);
        barrel->wait = barrel->unk44 = barrel->unk48 = barrel->unk4C = 0;
        barrel->angle = barrel->unk54 = barrel->unk58 = barrel->unk5C = 0.0f;
        barrel->pos.y = (u32)delays[i] * 100.0 + 1000.0;
        rollOutTheBarrels_ObjDataSet(barrel->obj, barrel);
        if (barrel->item != KOOPA_KID) {
            rollOutTheBarrels_CharaPosSet(barrel->charaNo, barrel->pos.x, 50.0f, barrel->pos.z);
        } else {
            rollOutTheBarrels_CharaPosSet(barrel->charaNo, 600.0f, 0.0f, 0.0f);
        }
    }
    rollOutTheBarrels_CharaAttrSetAll(4, 0);
    rollOutTheBarrels_barrelObj = omAddObj(13, 1, 0, -1, rollOutTheBarrels_BarrelGameMain);
    rollOutTheBarrels_barrelObj->work[0] = rollOutTheBarrels_barrelObj->work[1] = rollOutTheBarrels_barrelObj->work[2] = rollOutTheBarrels_barrelObj->work[3] = 0;
}

/* runs the game: shuffles the barrels, then opens the one that was hit */
void rollOutTheBarrels_BarrelGameMain(omObjData *obj) {
    Barrel *barrel;
    s32 group;
    s32 prev;
    s32 i;
    s32 j;

    switch (rollOutTheBarrels_state) {
        case GAME_START:
            if (rollOutTheBarrels_BarrelFuncCheck(NULL)) {
                for (j = 0, group = 0; j < 4; j++) {
                    for (i = j * 4; i < j * 4 + 4; i++) {
                        group = rand8() & 3;
                        rollOutTheBarrels_steps[i] = rollOutTheBarrels_shuffleSteps[j][group];
                    }
                    // The original passes the size in bytes instead of bits, so this check never succeeds.
                    if (rollOutTheBarrels_ListEqualCheck(&rollOutTheBarrels_steps[j * 4], 4, 4)) {
                        prev = group;
                        do {
                            group = rand8() & 3;
                        } while (prev == group);
                        rollOutTheBarrels_steps[j * 4 + (rand8() & 3)] = rollOutTheBarrels_shuffleSteps[j][group];
                    }
                }
                rollOutTheBarrels_steps[15] = rollOutTheBarrels_BarrelStandUp;
                rollOutTheBarrels_steps[16] = NULL;
                rollOutTheBarrels_state = GAME_SHUFFLE;
            }
            break;
        case GAME_SHUFFLE:
            do {
                if (rollOutTheBarrels_isStepDone != 0) {
                    rollOutTheBarrels_isStepDone = 0;
                    obj->work[0] = 0;
                    obj->work[1] = 0;
                    rollOutTheBarrels_isStepSkipped = 0;
                    if (rollOutTheBarrels_extraStep != NULL) {
                        rollOutTheBarrels_extraStep = NULL;
                    } else if (rollOutTheBarrels_steps[rollOutTheBarrels_stepNo] != NULL) {
                        rollOutTheBarrels_stepNo++;
                    }
                }
                if (rollOutTheBarrels_extraStep != NULL) {
                    rollOutTheBarrels_extraStep(obj);
                } else if (rollOutTheBarrels_steps[rollOutTheBarrels_stepNo] != NULL && rollOutTheBarrels_steps[rollOutTheBarrels_stepNo] != rollOutTheBarrels_BarrelGameMain) {
                    rollOutTheBarrels_stepTime = rollOutTheBarrels_shuffleTimes[rollOutTheBarrels_stepNo];
                    rollOutTheBarrels_steps[rollOutTheBarrels_stepNo](obj);
                } else {
                    GMesCreate(GMES_MES_START_A);
                    rollOutTheBarrels_state = GAME_MESSAGE;
                }
            } while (rollOutTheBarrels_isStepDone != 0 && rollOutTheBarrels_isStepSkipped != 0);
            break;
        case GAME_CHOOSE:
            if (rollOutTheBarrels_timerState >= 2) {
                GMesCreate(GMES_MES_FINISH_A);
                HuAudSeqFadeOut(0x4B);
                rollOutTheBarrels_state = GAME_RESULT;
                rollOutTheBarrels_burstStep = 0;
                break;
            }
            for (i = 0, barrel = rollOutTheBarrels_barrels; i < BARREL_NUM; i++, barrel++) {
                if (barrel->hit->result == HIT_STOMP || barrel->hit->result == HIT_PUNCH) {
                    barrel->wait = RAND16(15) + 30;
                    barrel->state = 0;
                    rollOutTheBarrels_openBarrel = barrel->no;
                    rollOutTheBarrels_openChara = barrel->charaNo;
                    rollOutTheBarrels_openItem = barrel->item;
                    GMesCreate(GMES_MES_FINISH_A);
                    GMesTimerEnd();
                    HuAudSeqFadeOut(0x4B);
                    rollOutTheBarrels_state = GAME_BURST;
                    rollOutTheBarrels_burstStep = 0;
                    break;
                }
            }
            break;
        case GAME_BURST:
            if (rollOutTheBarrels_openBarrel != -1) {
                barrel = &rollOutTheBarrels_barrels[rollOutTheBarrels_openBarrel];
                switch (rollOutTheBarrels_burstStep) {
                    case 0:
                        if (barrel->obj->func == NULL) {
                            barrel->obj->func = rollOutTheBarrels_BarrelBurst;
                            rollOutTheBarrels_burstStep++;
                        }
                        break;
                    case 1:
                        if (barrel->obj->func == NULL) {
                            rollOutTheBarrels_CharaChosenStart(rollOutTheBarrels_openChara);
                            rollOutTheBarrels_burstStep = 0;
                            rollOutTheBarrels_state = GAME_OPEN;
                        }
                        break;
                }
            } else {
                rollOutTheBarrels_burstStep = 0;
                rollOutTheBarrels_state = GAME_RESULT;
            }
            break;
        case GAME_OPEN:
            switch (rollOutTheBarrels_burstStep) {
                case 0:
                    if (rollOutTheBarrels_BarrelFuncCheck(NULL)) {
                        rollOutTheBarrels_BarrelFuncSet(rollOutTheBarrels_BarrelOpen);
                        rollOutTheBarrels_burstStep++;
                        rollOutTheBarrels_openTimer = 0;
                    }
                    break;
                case 1:
                    if (++rollOutTheBarrels_openTimer >= 30) {
                        for (i = 0, barrel = rollOutTheBarrels_barrels; i < BARREL_NUM; i++, barrel++) {
                            if (rollOutTheBarrels_openBarrel != i) {
                                rollOutTheBarrels_CharaNotChosenStart(barrel->charaNo);
                            }
                        }
                        if (rollOutTheBarrels_openItem != KOOPA_KID) {
                            rollOutTheBarrels_state = GAME_WALK;
                        } else {
                            rollOutTheBarrels_state = GAME_RESULT;
                        }
                        rollOutTheBarrels_burstStep = 0;
                        rollOutTheBarrels_openTimer = 0;
                    }
                    break;
            }
            break;
        case GAME_END + 1:
            break;
    }
    for (i = 0, barrel = rollOutTheBarrels_barrels; i < BARREL_NUM; i++, barrel++) {
        rollOutTheBarrels_BarrelModelMove(barrel);
    }
}

/* move the models of a barrel to its place */
void rollOutTheBarrels_BarrelModelMove(Barrel *barrel) {
    f32 scale;

    if (barrel->obj != NULL) {
        barrel->obj->trans.x = barrel->pos.x;
        barrel->obj->trans.y = barrel->pos.y;
        barrel->obj->trans.z = barrel->pos.z;
        barrel->obj->rot.x = barrel->rot.x;
        barrel->obj->rot.y = barrel->rot.y;
        barrel->obj->rot.z = barrel->rot.z;
        barrel->obj->scale.x = barrel->scale.x;
        barrel->obj->scale.y = barrel->scale.y;
        barrel->obj->scale.z = barrel->scale.z;
        Hu3DModelPosSet(barrel->obj->model[0], barrel->pos.x, barrel->pos.y, barrel->pos.z);
        if (barrel->obj->model[1] != -1) {
            scale = 2.0 - barrel->pos.y / 500.0;
            if (barrel->item == KOOPA_KID && (barrel->obj->func == rollOutTheBarrels_BarrelFall || barrel->obj->func == rollOutTheBarrels_BarrelWait)) {
                if (scale < 0.001) {
                    Hu3DModelAttrChange(barrel->obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrChange(barrel->obj->model[1], HU3D_ATTR_DISPOFF, 0);
                }
            } else if (scale < 1.0) {
                scale = 1.0f;
            }
            Hu3DModelPosSet(barrel->obj->model[1], barrel->pos.x, 4.0f, barrel->pos.z);
            Hu3DModelScaleSet(barrel->obj->model[1], scale, scale, scale);
        }
    }
}

// Start position of a barrel.
void rollOutTheBarrels_BarrelStartPosGet(s16 no, Vec *pos) {
    if (no >= BARREL_NUM) {
        no = BARREL_NUM - 1;
    }
    pos->x = rollOutTheBarrels_barrelStartPos[no].x;
    pos->y = rollOutTheBarrels_barrelStartPos[no].y;
    pos->z = rollOutTheBarrels_barrelStartPos[no].z;
}

/* the barrel that is closest to a start place */
s16 rollOutTheBarrels_BarrelNearestGet(s16 no) {
    Barrel *barrel = rollOutTheBarrels_barrels;
    s32 result = -1;
    f32 min = 10000.0f;
    Vec pos;
    f32 x;
    f32 z;
    s32 i;

    rollOutTheBarrels_BarrelStartPosGet(no, &pos);
    for (i = 0; i < BARREL_NUM; i++, barrel++) {
        x = barrel->pos.x - pos.x;
        z = barrel->pos.z - pos.z;
        if (x >= 300.0 || z >= 300.0) {
            continue;
        }
        x = x * x + z * z;
        if (x < min) {
            min = x;
            result = i;
        }
    }
    return result;
}

/* the barrel with an item or Koopa Kid */
s16 rollOutTheBarrels_BarrelItemFind(s16 item) {
    Barrel *barrel = rollOutTheBarrels_barrels;
    s32 i;

    for (i = 0; i < BARREL_NUM; i++, barrel++) {
        if (barrel->item == item) {
            return i;
        }
    }
    return 0;
}

/* the rows change places, first to the side and then to the front or back */
void rollOutTheBarrels_RowSwapA(omObjData *obj) {
    f32 step;
    s32 i;

    if (rollOutTheBarrels_BarrelFlagCheck(BARREL_STANDS) == 0) {
        rollOutTheBarrels_extraStep = rollOutTheBarrels_BarrelStandUp;
        return;
    }
    switch (obj->work[0]) {
        case 0:
            rollOutTheBarrels_stepBarrelsA[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(0)];
            rollOutTheBarrels_stepBarrelsA[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(2)];
            rollOutTheBarrels_stepBarrelsA[2] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(4)];
            rollOutTheBarrels_stepBarrelsB[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(1)];
            rollOutTheBarrels_stepBarrelsB[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(3)];
            rollOutTheBarrels_stepBarrelsB[2] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(5)];
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_startPosA[i].x = rollOutTheBarrels_stepBarrelsA[i]->pos.x;
                rollOutTheBarrels_startPosA[i].z = rollOutTheBarrels_stepBarrelsA[i]->pos.z;
            }
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_startPosB[i].x = rollOutTheBarrels_stepBarrelsB[i]->pos.x;
                rollOutTheBarrels_startPosB[i].z = rollOutTheBarrels_stepBarrelsB[i]->pos.z;
            }
            HuAudFXPlay(0x132);
            obj->work[1] = 0;
            obj->work[0]++;
            // fallthrough
        case 1:
            step = 200.0f / (rollOutTheBarrels_stepTime / 2);
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_stepBarrelsA[i]->pos.x += step;
            }
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_stepBarrelsB[i]->pos.x -= step;
            }
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                for (i = 0; i < 3; i++) {
                    rollOutTheBarrels_stepBarrelsA[i]->pos.x = rollOutTheBarrels_startPosA[i].x + 200.0;
                }
                for (i = 0; i < 3; i++) {
                    rollOutTheBarrels_stepBarrelsB[i]->pos.x = rollOutTheBarrels_startPosB[i].x - 200.0;
                }
                HuAudFXPlay(0x132);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 2:
            step = 500.0f / (rollOutTheBarrels_stepTime / 2);
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_stepBarrelsA[i]->pos.z += step;
            }
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_stepBarrelsB[i]->pos.z -= step;
            }
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                for (i = 0; i < 3; i++) {
                    rollOutTheBarrels_stepBarrelsA[i]->pos.z = rollOutTheBarrels_startPosA[i].z + 500.0;
                }
                for (i = 0; i < 3; i++) {
                    rollOutTheBarrels_stepBarrelsB[i]->pos.z = rollOutTheBarrels_startPosB[i].z - 500.0;
                }
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 3:
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

/* the rows change places, first to the front or back and then to the side */
void rollOutTheBarrels_RowSwapB(omObjData *obj) {
    f32 step;
    s32 i;

    if (rollOutTheBarrels_BarrelFlagCheck(BARREL_STANDS) == 0) {
        rollOutTheBarrels_extraStep = rollOutTheBarrels_BarrelStandUp;
        return;
    }
    switch (obj->work[0]) {
        case 0:
            rollOutTheBarrels_stepBarrelsA[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(0)];
            rollOutTheBarrels_stepBarrelsA[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(2)];
            rollOutTheBarrels_stepBarrelsA[2] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(4)];
            rollOutTheBarrels_stepBarrelsB[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(1)];
            rollOutTheBarrels_stepBarrelsB[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(3)];
            rollOutTheBarrels_stepBarrelsB[2] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(5)];
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_startPosA[i].x = rollOutTheBarrels_stepBarrelsA[i]->pos.x;
                rollOutTheBarrels_startPosA[i].z = rollOutTheBarrels_stepBarrelsA[i]->pos.z;
            }
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_startPosB[i].x = rollOutTheBarrels_stepBarrelsB[i]->pos.x;
                rollOutTheBarrels_startPosB[i].z = rollOutTheBarrels_stepBarrelsB[i]->pos.z;
            }
            HuAudFXPlay(0x132);
            obj->work[1] = 0;
            obj->work[0]++;
            // fallthrough
        case 1:
            step = 500.0f / (rollOutTheBarrels_stepTime / 2);
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_stepBarrelsA[i]->pos.z += step;
            }
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_stepBarrelsB[i]->pos.z -= step;
            }
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                for (i = 0; i < 3; i++) {
                    rollOutTheBarrels_stepBarrelsA[i]->pos.z = rollOutTheBarrels_startPosA[i].z + 500.0;
                }
                for (i = 0; i < 3; i++) {
                    rollOutTheBarrels_stepBarrelsB[i]->pos.z = rollOutTheBarrels_startPosB[i].z - 500.0;
                }
                HuAudFXPlay(0x132);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 2:
            step = 200.0f / (rollOutTheBarrels_stepTime / 2);
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_stepBarrelsA[i]->pos.x += step;
            }
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_stepBarrelsB[i]->pos.x -= step;
            }
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                for (i = 0; i < 3; i++) {
                    rollOutTheBarrels_stepBarrelsA[i]->pos.x = rollOutTheBarrels_startPosA[i].x + 200.0;
                }
                for (i = 0; i < 3; i++) {
                    rollOutTheBarrels_stepBarrelsB[i]->pos.x = rollOutTheBarrels_startPosB[i].x - 200.0;
                }
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 3:
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

/* the two barrels on the right of the back row and on the left of the front row change places */
void rollOutTheBarrels_CornerSwapA(omObjData *obj) {
    f32 step;
    s32 i;

    if (rollOutTheBarrels_BarrelFlagCheck(BARREL_STANDS) == 0) {
        rollOutTheBarrels_extraStep = rollOutTheBarrels_BarrelStandUp;
        return;
    }
    switch (obj->work[0]) {
        case 0:
            rollOutTheBarrels_stepBarrelsA[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(2)];
            rollOutTheBarrels_stepBarrelsA[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(4)];
            rollOutTheBarrels_stepBarrelsB[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(1)];
            rollOutTheBarrels_stepBarrelsB[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(3)];
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_startPosA[i].x = rollOutTheBarrels_stepBarrelsA[i]->pos.x;
                rollOutTheBarrels_startPosA[i].z = rollOutTheBarrels_stepBarrelsA[i]->pos.z;
            }
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_startPosB[i].x = rollOutTheBarrels_stepBarrelsB[i]->pos.x;
                rollOutTheBarrels_startPosB[i].z = rollOutTheBarrels_stepBarrelsB[i]->pos.z;
            }
            HuAudFXPlay(0x132);
            obj->work[1] = 0;
            obj->work[0]++;
            // fallthrough
        case 1:
            step = 500.0f / (rollOutTheBarrels_stepTime / 2);
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_stepBarrelsA[i]->pos.z += step;
            }
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_stepBarrelsB[i]->pos.z -= step;
            }
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                for (i = 0; i < 2; i++) {
                    rollOutTheBarrels_stepBarrelsA[i]->pos.z = rollOutTheBarrels_startPosA[i].z + 500.0;
                }
                for (i = 0; i < 2; i++) {
                    rollOutTheBarrels_stepBarrelsB[i]->pos.z = rollOutTheBarrels_startPosB[i].z - 500.0;
                }
                HuAudFXPlay(0x132);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 2:
            step = 200.0f / (rollOutTheBarrels_stepTime / 2);
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_stepBarrelsA[i]->pos.x -= step;
            }
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_stepBarrelsB[i]->pos.x += step;
            }
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                for (i = 0; i < 2; i++) {
                    rollOutTheBarrels_stepBarrelsA[i]->pos.x = rollOutTheBarrels_startPosA[i].x - 200.0;
                }
                for (i = 0; i < 2; i++) {
                    rollOutTheBarrels_stepBarrelsB[i]->pos.x = rollOutTheBarrels_startPosB[i].x + 200.0;
                }
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 3:
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

/* like rollOutTheBarrels_CornerSwapA, but to the side first */
void rollOutTheBarrels_CornerSwapB(omObjData *obj) {
    f32 step;
    s32 i;

    if (rollOutTheBarrels_BarrelFlagCheck(BARREL_STANDS) == 0) {
        rollOutTheBarrels_extraStep = rollOutTheBarrels_BarrelStandUp;
        return;
    }
    switch (obj->work[0]) {
        case 0:
            rollOutTheBarrels_stepBarrelsA[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(2)];
            rollOutTheBarrels_stepBarrelsA[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(4)];
            rollOutTheBarrels_stepBarrelsB[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(1)];
            rollOutTheBarrels_stepBarrelsB[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(3)];
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_startPosA[i].x = rollOutTheBarrels_stepBarrelsA[i]->pos.x;
                rollOutTheBarrels_startPosA[i].z = rollOutTheBarrels_stepBarrelsA[i]->pos.z;
            }
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_startPosB[i].x = rollOutTheBarrels_stepBarrelsB[i]->pos.x;
                rollOutTheBarrels_startPosB[i].z = rollOutTheBarrels_stepBarrelsB[i]->pos.z;
            }
            HuAudFXPlay(0x132);
            obj->work[1] = 0;
            obj->work[0]++;
            // fallthrough
        case 1:
            step = 200.0f / (rollOutTheBarrels_stepTime / 2);
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_stepBarrelsA[i]->pos.x -= step;
            }
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_stepBarrelsB[i]->pos.x += step;
            }
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                for (i = 0; i < 2; i++) {
                    rollOutTheBarrels_stepBarrelsA[i]->pos.x = rollOutTheBarrels_startPosA[i].x - 200.0;
                }
                for (i = 0; i < 2; i++) {
                    rollOutTheBarrels_stepBarrelsB[i]->pos.x = rollOutTheBarrels_startPosB[i].x + 200.0;
                }
                HuAudFXPlay(0x132);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 2:
            step = 500.0f / (rollOutTheBarrels_stepTime / 2);
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_stepBarrelsA[i]->pos.z += step;
            }
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_stepBarrelsB[i]->pos.z -= step;
            }
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                for (i = 0; i < 2; i++) {
                    rollOutTheBarrels_stepBarrelsA[i]->pos.z = rollOutTheBarrels_startPosA[i].z + 500.0;
                }
                for (i = 0; i < 2; i++) {
                    rollOutTheBarrels_stepBarrelsB[i]->pos.z = rollOutTheBarrels_startPosB[i].z - 500.0;
                }
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 3:
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

/* the first barrel of each row rolls to the end while the others roll one place back and hop over it */
void rollOutTheBarrels_RowRollForward(omObjData *obj) {
    f32 step;
    f32 turn;
    f32 rate;
    s32 i;

    if (rollOutTheBarrels_BarrelFlagCheck(BARREL_LIES) == 0) {
        rollOutTheBarrels_extraStep = rollOutTheBarrels_BarrelTurnOver;
        return;
    }
    switch (obj->work[0]) {
        case 0:
            rollOutTheBarrels_stepBarrelsA[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(0)];
            rollOutTheBarrels_stepBarrelsA[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(2)];
            rollOutTheBarrels_stepBarrelsA[2] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(4)];
            rollOutTheBarrels_stepBarrelsB[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(1)];
            rollOutTheBarrels_stepBarrelsB[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(3)];
            rollOutTheBarrels_stepBarrelsB[2] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(5)];
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_startPosA[i].x = rollOutTheBarrels_stepBarrelsA[i]->pos.x;
                rollOutTheBarrels_startPosA[i].z = rollOutTheBarrels_stepBarrelsA[i]->pos.z;
            }
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_startPosB[i].x = rollOutTheBarrels_stepBarrelsB[i]->pos.x;
                rollOutTheBarrels_startPosB[i].z = rollOutTheBarrels_stepBarrelsB[i]->pos.z;
            }
            obj->work[1] = 0;
            obj->work[0]++;
            // fallthrough
        case 1:
            step = 200.0f / (rollOutTheBarrels_stepTime / 4);
            turn = -rollOutTheBarrels_StepTurnGet();
            rollOutTheBarrels_stepBarrelsA[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsA[0]->rot.z += turn;
            rollOutTheBarrels_stepBarrelsA[1]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsA[1]->rot.z -= turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsA[1]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            rollOutTheBarrels_stepBarrelsB[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsB[0]->rot.z += turn;
            rollOutTheBarrels_stepBarrelsB[1]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsB[1]->rot.z -= turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsB[1]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                rollOutTheBarrels_stepBarrelsA[0]->pos.x = rollOutTheBarrels_startPosA[1].x;
                rollOutTheBarrels_stepBarrelsA[1]->pos.x = rollOutTheBarrels_startPosA[0].x;
                rollOutTheBarrels_stepBarrelsB[0]->pos.x = rollOutTheBarrels_startPosB[1].x;
                rollOutTheBarrels_stepBarrelsB[1]->pos.x = rollOutTheBarrels_startPosB[0].x;
                rollOutTheBarrels_stepBarrelsA[1]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_stepBarrelsB[1]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsA[1]->pos, 1);
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsB[1]->pos, 1);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 2:
            step = 200.0f / (rollOutTheBarrels_stepTime / 4);
            turn = -rollOutTheBarrels_StepTurnGet();
            rollOutTheBarrels_stepBarrelsA[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsA[0]->rot.z += turn;
            rollOutTheBarrels_stepBarrelsA[2]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsA[2]->rot.z -= turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsA[2]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            rollOutTheBarrels_stepBarrelsB[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsB[0]->rot.z += turn;
            rollOutTheBarrels_stepBarrelsB[2]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsB[2]->rot.z -= turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsB[2]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                rollOutTheBarrels_stepBarrelsA[0]->pos.x = rollOutTheBarrels_startPosA[2].x;
                rollOutTheBarrels_stepBarrelsA[2]->pos.x = rollOutTheBarrels_startPosA[1].x;
                rollOutTheBarrels_stepBarrelsB[0]->pos.x = rollOutTheBarrels_startPosB[2].x;
                rollOutTheBarrels_stepBarrelsB[2]->pos.x = rollOutTheBarrels_startPosB[1].x;
                rollOutTheBarrels_stepBarrelsA[2]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_stepBarrelsB[2]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsA[2]->pos, 1);
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsB[2]->pos, 1);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 3:
            if (rollOutTheBarrels_stepBarrelsA[2]->obj->func == NULL && rollOutTheBarrels_stepBarrelsB[2]->obj->func == NULL) {
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 4:
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

/* the last barrel of each row rolls to the start while the others roll one place on and hop over it */
void rollOutTheBarrels_RowRollBack(omObjData *obj) {
    f32 step;
    f32 turn;
    f32 rate;
    s32 i;

    if (rollOutTheBarrels_BarrelFlagCheck(BARREL_LIES) == 0) {
        rollOutTheBarrels_extraStep = rollOutTheBarrels_BarrelTurnOver;
        return;
    }
    switch (obj->work[0]) {
        case 0:
            rollOutTheBarrels_stepBarrelsA[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(0)];
            rollOutTheBarrels_stepBarrelsA[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(2)];
            rollOutTheBarrels_stepBarrelsA[2] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(4)];
            rollOutTheBarrels_stepBarrelsB[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(1)];
            rollOutTheBarrels_stepBarrelsB[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(3)];
            rollOutTheBarrels_stepBarrelsB[2] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(5)];
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_startPosA[i].x = rollOutTheBarrels_stepBarrelsA[i]->pos.x;
                rollOutTheBarrels_startPosA[i].z = rollOutTheBarrels_stepBarrelsA[i]->pos.z;
            }
            for (i = 0; i < 3; i++) {
                rollOutTheBarrels_startPosB[i].x = rollOutTheBarrels_stepBarrelsB[i]->pos.x;
                rollOutTheBarrels_startPosB[i].z = rollOutTheBarrels_stepBarrelsB[i]->pos.z;
            }
            obj->work[1] = 0;
            obj->work[0]++;
            // fallthrough
        case 1:
            step = 200.0f / (rollOutTheBarrels_stepTime / 4);
            turn = -rollOutTheBarrels_StepTurnGet();
            rollOutTheBarrels_stepBarrelsA[2]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsA[2]->rot.z -= turn;
            rollOutTheBarrels_stepBarrelsA[1]->pos.x += step;
            rollOutTheBarrels_stepBarrelsA[1]->rot.z += turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsA[1]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            rollOutTheBarrels_stepBarrelsB[2]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsB[2]->rot.z -= turn;
            rollOutTheBarrels_stepBarrelsB[1]->pos.x += step;
            rollOutTheBarrels_stepBarrelsB[1]->rot.z += turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsB[1]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                rollOutTheBarrels_stepBarrelsA[2]->pos.x = rollOutTheBarrels_startPosA[1].x;
                rollOutTheBarrels_stepBarrelsA[1]->pos.x = rollOutTheBarrels_startPosA[2].x;
                rollOutTheBarrels_stepBarrelsB[2]->pos.x = rollOutTheBarrels_startPosB[1].x;
                rollOutTheBarrels_stepBarrelsB[1]->pos.x = rollOutTheBarrels_startPosB[2].x;
                rollOutTheBarrels_stepBarrelsA[1]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_stepBarrelsB[1]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsA[1]->pos, 1);
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsB[1]->pos, 1);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 2:
            step = 200.0f / (rollOutTheBarrels_stepTime / 4);
            turn = -rollOutTheBarrels_StepTurnGet();
            rollOutTheBarrels_stepBarrelsA[2]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsA[2]->rot.z -= turn;
            rollOutTheBarrels_stepBarrelsA[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsA[0]->rot.z += turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsA[0]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            rollOutTheBarrels_stepBarrelsB[2]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsB[2]->rot.z -= turn;
            rollOutTheBarrels_stepBarrelsB[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsB[0]->rot.z += turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsB[0]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                rollOutTheBarrels_stepBarrelsA[2]->pos.x = rollOutTheBarrels_startPosA[0].x;
                rollOutTheBarrels_stepBarrelsA[0]->pos.x = rollOutTheBarrels_startPosA[1].x;
                rollOutTheBarrels_stepBarrelsB[2]->pos.x = rollOutTheBarrels_startPosB[0].x;
                rollOutTheBarrels_stepBarrelsB[0]->pos.x = rollOutTheBarrels_startPosB[1].x;
                rollOutTheBarrels_stepBarrelsA[0]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_stepBarrelsB[0]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsA[0]->pos, 1);
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsB[0]->pos, 1);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 3:
            if (rollOutTheBarrels_stepBarrelsA[0]->obj->func == NULL && rollOutTheBarrels_stepBarrelsB[0]->obj->func == NULL) {
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 4:
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

/* the first two barrels of each row change places */
void rollOutTheBarrels_FirstPairSwap(omObjData *obj) {
    f32 step;
    f32 turn;
    f32 rate;
    s32 i;

    if (rollOutTheBarrels_BarrelFlagCheck(BARREL_LIES) == 0) {
        rollOutTheBarrels_extraStep = rollOutTheBarrels_BarrelTurnOver;
        return;
    }
    switch (obj->work[0]) {
        case 0:
            rollOutTheBarrels_stepBarrelsA[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(0)];
            rollOutTheBarrels_stepBarrelsA[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(2)];
            rollOutTheBarrels_stepBarrelsB[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(1)];
            rollOutTheBarrels_stepBarrelsB[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(3)];
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_startPosA[i].x = rollOutTheBarrels_stepBarrelsA[i]->pos.x;
                rollOutTheBarrels_startPosA[i].z = rollOutTheBarrels_stepBarrelsA[i]->pos.z;
            }
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_startPosB[i].x = rollOutTheBarrels_stepBarrelsB[i]->pos.x;
                rollOutTheBarrels_startPosB[i].z = rollOutTheBarrels_stepBarrelsB[i]->pos.z;
            }
            obj->work[1] = 0;
            obj->work[0]++;
            // fallthrough
        case 1:
            step = 200.0f / (rollOutTheBarrels_stepTime / 4);
            turn = -rollOutTheBarrels_StepTurnGet();
            rollOutTheBarrels_stepBarrelsA[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsA[0]->rot.z += turn;
            rollOutTheBarrels_stepBarrelsA[1]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsA[1]->rot.z -= turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsA[0]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            rollOutTheBarrels_stepBarrelsB[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsB[0]->rot.z += turn;
            rollOutTheBarrels_stepBarrelsB[1]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsB[1]->rot.z -= turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsB[0]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                rollOutTheBarrels_stepBarrelsA[0]->pos.x = rollOutTheBarrels_startPosA[1].x;
                rollOutTheBarrels_stepBarrelsA[1]->pos.x = rollOutTheBarrels_startPosA[0].x;
                rollOutTheBarrels_stepBarrelsB[0]->pos.x = rollOutTheBarrels_startPosB[1].x;
                rollOutTheBarrels_stepBarrelsB[1]->pos.x = rollOutTheBarrels_startPosB[0].x;
                rollOutTheBarrels_stepBarrelsA[0]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_stepBarrelsB[0]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsA[0]->pos, 1);
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsB[0]->pos, 1);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 2:
            if (rollOutTheBarrels_stepBarrelsA[0]->obj->func == NULL && rollOutTheBarrels_stepBarrelsB[0]->obj->func == NULL) {
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 3:
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

/* the last two barrels of each row change places */
void rollOutTheBarrels_LastPairSwap(omObjData *obj) {
    f32 step;
    f32 turn;
    f32 rate;
    s32 i;

    if (rollOutTheBarrels_BarrelFlagCheck(BARREL_LIES) == 0) {
        rollOutTheBarrels_extraStep = rollOutTheBarrels_BarrelTurnOver;
        return;
    }
    switch (obj->work[0]) {
        case 0:
            rollOutTheBarrels_stepBarrelsA[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(2)];
            rollOutTheBarrels_stepBarrelsA[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(4)];
            rollOutTheBarrels_stepBarrelsB[0] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(3)];
            rollOutTheBarrels_stepBarrelsB[1] = &rollOutTheBarrels_barrels[rollOutTheBarrels_BarrelNearestGet(5)];
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_startPosA[i].x = rollOutTheBarrels_stepBarrelsA[i]->pos.x;
                rollOutTheBarrels_startPosA[i].z = rollOutTheBarrels_stepBarrelsA[i]->pos.z;
            }
            for (i = 0; i < 2; i++) {
                rollOutTheBarrels_startPosB[i].x = rollOutTheBarrels_stepBarrelsB[i]->pos.x;
                rollOutTheBarrels_startPosB[i].z = rollOutTheBarrels_stepBarrelsB[i]->pos.z;
            }
            obj->work[1] = 0;
            obj->work[0]++;
            // fallthrough
        case 1:
            step = 200.0f / (rollOutTheBarrels_stepTime / 4);
            turn = -rollOutTheBarrels_StepTurnGet();
            rollOutTheBarrels_stepBarrelsA[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsA[0]->rot.z += turn;
            rollOutTheBarrels_stepBarrelsA[1]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsA[1]->rot.z -= turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsA[0]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            rollOutTheBarrels_stepBarrelsB[0]->pos.x += step;
            rollOutTheBarrels_stepBarrelsB[0]->rot.z += turn;
            rollOutTheBarrels_stepBarrelsB[1]->pos.x -= step;
            rollOutTheBarrels_stepBarrelsB[1]->rot.z -= turn;
            rate = (f32)obj->work[1] / ((rollOutTheBarrels_stepTime - 2) / 2);
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate >= 1.0) {
                rate = 1.0f;
            }
            rollOutTheBarrels_stepBarrelsB[0]->pos.y = sindf(rate * 180.0f) * rollOutTheBarrels_StepHopHeightGet() + BARREL_FLOOR;
            if (++obj->work[1] >= rollOutTheBarrels_stepTime / 2) {
                rollOutTheBarrels_stepBarrelsA[0]->pos.x = rollOutTheBarrels_startPosA[1].x;
                rollOutTheBarrels_stepBarrelsA[1]->pos.x = rollOutTheBarrels_startPosA[0].x;
                rollOutTheBarrels_stepBarrelsB[0]->pos.x = rollOutTheBarrels_startPosB[1].x;
                rollOutTheBarrels_stepBarrelsB[1]->pos.x = rollOutTheBarrels_startPosB[0].x;
                rollOutTheBarrels_stepBarrelsA[0]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_stepBarrelsB[0]->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsA[0]->pos, 1);
                rollOutTheBarrels_DustCreate(&rollOutTheBarrels_stepBarrelsB[0]->pos, 1);
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 2:
            if (rollOutTheBarrels_stepBarrelsA[0]->obj->func == NULL && rollOutTheBarrels_stepBarrelsB[0]->obj->func == NULL) {
                obj->work[1] = 0;
                obj->work[0]++;
            }
            break;
        case 3:
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

/* the barrels jump and land on their sides */
void rollOutTheBarrels_BarrelTurnOver(omObjData *obj) {
    switch (obj->work[0]) {
        case 1:
            rollOutTheBarrels_BarrelFuncSet(rollOutTheBarrels_BarrelJumpSide);
            obj->work[0]++;
            break;
        case 0:
        case 2:
            if (rollOutTheBarrels_BarrelFuncCheck(NULL)) {
                obj->work[0]++;
            }
            break;
        case 3:
            rollOutTheBarrels_turnSound = HuAudFXPlay(0x131);
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

/* the barrels jump and stand up again */
void rollOutTheBarrels_BarrelStandUp(omObjData *obj) {
    switch (obj->work[0]) {
        case 0:
            if (rollOutTheBarrels_turnSound >= 0) {
                HuAudFXStop((s16)rollOutTheBarrels_turnSound);
                rollOutTheBarrels_turnSound = -1;
            }
            if (rollOutTheBarrels_BarrelFuncCheck(NULL)) {
                obj->work[0]++;
            }
            break;
        case 1:
            rollOutTheBarrels_BarrelFuncSet(rollOutTheBarrels_BarrelJumpBase);
            obj->work[0]++;
            break;
        case 2:
            if (rollOutTheBarrels_BarrelFuncCheck(NULL)) {
                obj->work[0]++;
            }
            break;
        case 3:
            rollOutTheBarrels_isStepDone = 1;
            break;
    }
}

// Loads the models of a barrel: the barrel, its shadow and once the pieces for the burst.
void rollOutTheBarrels_BarrelObjInit(omObjData *obj) {
    Barrel *barrel;

    obj->func = rollOutTheBarrels_BarrelWait;
    barrel = rollOutTheBarrels_ObjDataGet(obj);
    if (barrel->no == 0) {
        obj->model[0] = ModelRead(0x120001, 0xB9);
        obj->model[1] = ModelRead(0xD, 0x99);
        obj->model[2] = ModelRead(0x120006, 0xAD);
    } else {
        obj->model[0] = Hu3DModelLink(rollOutTheBarrels_barrels[0].obj->model[0]);
        obj->model[1] = Hu3DModelLink(rollOutTheBarrels_barrels[0].obj->model[1]);
    }
}

// A barrel waits above the stage before it falls.
void rollOutTheBarrels_BarrelWait(omObjData *obj) {
    Barrel *barrel = rollOutTheBarrels_ObjDataGet(obj);

    switch (barrel->state) {
        case 0:
            barrel->time = 60;
            barrel->state++;
            // fallthrough
        case 1:
            if (--barrel->time <= 0) {
                barrel->time = 0;
                barrel->state = 0;
                obj->func = rollOutTheBarrels_BarrelFall;
            }
            break;
    }
}

/* fall onto the stage at the start; the content is hidden from then on */
void rollOutTheBarrels_BarrelFall(omObjData *obj) {
    Barrel *barrel = rollOutTheBarrels_ObjDataGet(obj);

    switch (barrel->state) {
        case 0:
            barrel->speed = 0.0f;
            barrel->state++;
            // fallthrough
        case 1:
            barrel->speed -= 6.0;
            barrel->pos.y += barrel->speed;
            barrel->rot.x = rollOutTheBarrels_AngleStep(0.0f, barrel->rot.x, 30.0f);
            barrel->rot.y = rollOutTheBarrels_AngleStep(0.0f, barrel->rot.y, 30.0f);
            barrel->rot.z = rollOutTheBarrels_AngleStep(0.0f, barrel->rot.z, 30.0f);
            if (barrel->pos.y <= BARREL_FLOOR) {
                HuAudFXPlay(0x133);
                barrel->pos.y = BARREL_FLOOR;
                rollOutTheBarrels_CharaAttrSet(barrel->charaNo, 4, 4);
                barrel->state++;
            }
            break;
        case 2:
            rollOutTheBarrels_DustCreate(&barrel->pos, 0);
            barrel->wait = RAND16(15) + 60;
            barrel->state = 0;
            barrel->time = 0;
            barrel->speed = 0.0f;
            obj->func = rollOutTheBarrels_BarrelWobble;
            break;
    }
}

/* wobble after a fall */
void rollOutTheBarrels_BarrelWobble(omObjData *obj) {
    Barrel *barrel = rollOutTheBarrels_ObjDataGet(obj);
    f32 rate;
    f32 turn;

    switch (barrel->state) {
        case 0:
            barrel->time = barrel->wait;
            barrel->angle = RAND16(360);
            barrel->state++;
            // fallthrough
        case 1:
            rate = barrel->time / 30.0f;
            turn = rate * 20.0 + 40.0;
            barrel->angle += turn;
            if (barrel->angle >= 360.0) {
                barrel->angle -= 360.0;
            }
            barrel->rot.x = sindf(barrel->angle) * rate * 10.0;
            barrel->rot.z = cosdf(barrel->angle) * rate * 10.0;
            barrel->pos.y = sindf(rate * 30.0) * 20.0 + BARREL_FLOOR;
            if (--barrel->time <= 0) {
                barrel->pos.y = BARREL_FLOOR;
                barrel->state++;
            }
            break;
        case 2:
            barrel->state = 0;
            barrel->time = 0;
            barrel->speed = 0.0f;
            obj->func = NULL;
            break;
    }
}

/* wobble while it lies on its side */
void rollOutTheBarrels_BarrelSideWobble(omObjData *obj) {
    Barrel *barrel = rollOutTheBarrels_ObjDataGet(obj);
    f32 rate;
    f32 turn;

    switch (barrel->state) {
        case 0:
            barrel->time = barrel->wait;
            barrel->angle = RAND16(360);
            barrel->state++;
            // fallthrough
        case 1:
            rate = barrel->time / 30.0f;
            turn = rate * 20.0 + 40.0;
            barrel->angle += turn;
            if (barrel->angle >= 360.0) {
                barrel->angle -= 360.0;
            }
            barrel->rot.x = sindf(barrel->angle) * rate * 10.0 + 90.0;
            if (--barrel->time <= 0) {
                barrel->state++;
            }
            break;
        case 2:
            barrel->state = 0;
            barrel->time = 0;
            barrel->speed = 0.0f;
            obj->func = NULL;
            break;
    }
}

/* jump and land on its side */
void rollOutTheBarrels_BarrelJumpSide(omObjData *obj) {
    Barrel *barrel = rollOutTheBarrels_ObjDataGet(obj);

    switch (barrel->state) {
        case 0:
            barrel->speed = 30.0f;
            barrel->state++;
            // fallthrough
        case 1:
            barrel->speed -= 6.0;
            barrel->pos.y += barrel->speed;
            barrel->rot.x = rollOutTheBarrels_AngleStep(90.0f, barrel->rot.x, 30.0f);
            barrel->rot.y = rollOutTheBarrels_AngleStep(0.0f, barrel->rot.y, 30.0f);
            barrel->rot.z = rollOutTheBarrels_AngleStep(0.0f, barrel->rot.z, 30.0f);
            if (barrel->pos.y <= BARREL_FLOOR) {
                barrel->pos.y = BARREL_FLOOR;
                barrel->state++;
            }
            break;
        case 2:
            rollOutTheBarrels_DustCreate(&barrel->pos, 1);
            if (barrel->no == 0) {
                HuAudFXPlay(0x130);
            }
            barrel->wait = RAND16(7) + 7;
            barrel->flags = (barrel->flags & ~(BARREL_STANDS | BARREL_LIES)) | BARREL_LIES;
            barrel->state = 0;
            barrel->time = 0;
            barrel->speed = 0.0f;
            obj->func = rollOutTheBarrels_BarrelSideWobble;
            break;
    }
}

/* jump and land on its base */
void rollOutTheBarrels_BarrelJumpBase(omObjData *obj) {
    Barrel *barrel = rollOutTheBarrels_ObjDataGet(obj);
    s32 wait;

    switch (barrel->state) {
        case 0:
            barrel->speed = 30.0f;
            barrel->state++;
            // fallthrough
        case 1:
            barrel->speed -= 6.0;
            barrel->pos.y += barrel->speed;
            barrel->rot.x = rollOutTheBarrels_AngleStep(0.0f, barrel->rot.x, 30.0f);
            barrel->rot.y = rollOutTheBarrels_AngleStep(0.0f, barrel->rot.y, 30.0f);
            barrel->rot.z = rollOutTheBarrels_AngleStep(0.0f, barrel->rot.z, 30.0f);
            if (barrel->pos.y <= BARREL_FLOOR) {
                barrel->pos.y = BARREL_FLOOR;
                barrel->state++;
            }
            break;
        case 2:
            if (barrel->no == 0) {
                HuAudFXPlay(0x130);
            }
            rollOutTheBarrels_DustCreate(&barrel->pos, 2);
            if (rollOutTheBarrels_stepNo < 15) {
                wait = RAND16(7);
                wait += 7;
            } else {
                wait = RAND16(15);
                wait += 15;
            }
            barrel->wait = wait;
            barrel->flags = (barrel->flags & ~(BARREL_STANDS | BARREL_LIES)) | BARREL_STANDS;
            barrel->state = 0;
            barrel->time = 0;
            barrel->speed = 0.0f;
            obj->func = rollOutTheBarrels_BarrelWobble;
            break;
    }
}

/* fly away and show the content */
void rollOutTheBarrels_BarrelOpen(omObjData *obj) {
    Barrel *barrel = rollOutTheBarrels_ObjDataGet(obj);

    switch (barrel->state) {
        case 0:
            rollOutTheBarrels_CharaAttrSet(barrel->charaNo, 4, 0);
            rollOutTheBarrels_CharaPosSet(barrel->charaNo, barrel->pos.x, 50.0f, barrel->pos.z);
            barrel->angle = 100.0f;
            barrel->state++;
            // fallthrough
        case 1:
            barrel->pos.y += barrel->angle;
            if (barrel->pos.y >= 800.0) {
                barrel->flags = 0;
                barrel->state++;
            }
            break;
        case 2:
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            if (barrel->obj->model[1] != -1) {
                rollOutTheBarrels_CharaShadowSet(barrel->charaNo, obj->model[1]);
                barrel->obj->model[1] = -1;
            }
            barrel->obj->func = NULL;
            barrel->flags = 0;
            barrel->state = 0;
            break;
    }
}

/* burst after it was hit */
void rollOutTheBarrels_BarrelBurst(omObjData *obj) {
    Barrel *barrel = rollOutTheBarrels_ObjDataGet(obj);
    f32 rate;
    s32 no;
    s32 i;

    switch (barrel->state) {
        case 0:
            omVibrate((s16)rollOutTheBarrels_playerNo, 10, 0, 10);
            HuAudFXPlay(0x12D);
            if (barrel->obj->model[1] != -1) {
                rollOutTheBarrels_CharaShadowSet(barrel->charaNo, obj->model[1]);
                barrel->obj->model[1] = -1;
            }
            rollOutTheBarrels_CharaAttrSet(barrel->charaNo, 4, 0);
            rollOutTheBarrels_CharaPosSet(barrel->charaNo, barrel->pos.x, 50.0f, barrel->pos.z);
            rollOutTheBarrels_ModelDataSwap(obj->model[0], rollOutTheBarrels_barrels[0].obj->model[2]);
            Hu3DModelAttrChange(rollOutTheBarrels_barrels[0].obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            HmfModelObjAttrSet(obj->model[0], 0x22000, 0x20000);
            Hu3DModelRemakeStatic(obj->model[0]);
            Hu3DModelVtxBufferCopy(obj->model[0]);
            rollOutTheBarrels_ModelCenterMove(obj->model[0], &rollOutTheBarrels_burstCenter);
            for (i = 0; i < 3; i++) {
                no = rollOutTheBarrels_SmokeCreate(-1, obj->trans.x + rollOutTheBarrels_burstSmokePos[i].x, obj->trans.y + rollOutTheBarrels_burstSmokePos[i].y, obj->trans.z + rollOutTheBarrels_burstSmokePos[i].z);
                if (no != -1) {
                    SprScaleSet(rollOutTheBarrels_smokes[no].sprite, 0, 1.0f, 1.0f);
                    HuSprColorAlphaSet(rollOutTheBarrels_smokes[no].sprite, 0, 0xFF, 0xFF, 0xBE, 0x80);
                    SprBankSet((s16)rollOutTheBarrels_smokes[no].sprite, 0, 2);
                    rollOutTheBarrels_smokes[no].time -= 4;
                }
            }
            omSetStatBit(barrel->obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
            barrel->wait = 0;
            barrel->state++;
            // fallthrough
        case 1:
            rate = (f32)barrel->wait / 15.0;
            if (rate >= 1.0) {
                rate = 1.0f;
            }
            Hu3DModelExplodeSet(obj->model[0], 0.0f, rate * 10.0 + 1.0, 2);
            if (omPauseChk() + omAllPauseF == 0) {
                Hu3DExplodeSpinAngle += 20.0;
                if (Hu3DExplodeSpinAngle >= 360.0) {
                    Hu3DExplodeSpinAngle -= 360.0;
                }
                if (++barrel->wait >= 15) {
                    barrel->state++;
                }
            }
            break;
        case 2:
            if (barrel->item == KOOPA_KID) {
                HuAudFXPlayPlayerChecked(0x12F, 2);
            } else {
                HuAudFXPlayPlayerChecked(0x12E, 2);
            }
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            barrel->obj->func = NULL;
            barrel->flags = 0;
            barrel->state = 0;
            break;
    }
}

/* whether all barrels run a function */
s32 rollOutTheBarrels_BarrelFuncCheck(void (*func)(omObjData *obj)) {
    Barrel *barrel = rollOutTheBarrels_barrels;
    s32 i;

    for (i = 0; i < BARREL_NUM; i++, barrel++) {
        if (barrel->obj->func != func) {
            return 0;
        }
    }
    return 1;
}

// Sets the function of all barrels that are still there.
void rollOutTheBarrels_BarrelFuncSet(void (*func)(omObjData *obj)) {
    Barrel *barrel = rollOutTheBarrels_barrels;
    s32 i;

    for (i = 0; i < BARREL_NUM; i++, barrel++) {
        if (barrel->flags != 0) {
            barrel->obj->func = func;
        }
    }
}

// Checks whether all barrels have a flag.
s32 rollOutTheBarrels_BarrelFlagCheck(s32 flag) {
    Barrel *barrel = rollOutTheBarrels_barrels;
    s32 i;

    for (i = 0; i < BARREL_NUM; i++, barrel++) {
        if (!(barrel->flags & flag)) {
            return 0;
        }
    }
    return 1;
}

// Degrees that a barrel rolls in a frame at the current level.
f32 rollOutTheBarrels_StepTurnGet(void) {
    return rollOutTheBarrels_stepTurns[rollOutTheBarrels_StepLevelGet()];
}

// Height of a hop at the current level.
f32 rollOutTheBarrels_StepHopHeightGet(void) {
    return rollOutTheBarrels_stepHopHeights[rollOutTheBarrels_StepLevelGet()] * 2.0f;
}

/* 0 to 2 for the length of a step */
s32 rollOutTheBarrels_StepLevelGet(void) {
    f64 time = rollOutTheBarrels_stepTime;

    if (time >= 30.0) {
        return 0;
    }
    if (time >= 22.5) {
        return 1;
    }
    return 2;
}

// Loads a picture file.
u16 rollOutTheBarrels_SpriteLoad(s32 file) {
    s16 sprite;
    void *data;

    data = DataRead(file);
    sprite = SprAnimRead(data);
    DataClose(data);
    return sprite;
}

// Loads the smoke.
void rollOutTheBarrels_SmokeInit(void) {
    BarrelSmoke *smoke = rollOutTheBarrels_smokes;
    s32 i;

    rollOutTheBarrels_anims[1] = rollOutTheBarrels_SpriteLoad(0x11);
    for (i = 0; i < SMOKE_NUM; i++, smoke++) {
        smoke->sprite = SprCreate(1, 0);
        smoke->isUsed = smoke->time = 0;
        smoke->pos.x = smoke->pos.y = smoke->pos.z = 0.0f;
        SprAnimSet(smoke->sprite, 0, rollOutTheBarrels_anims[1], 0);
        SprAttrSet(smoke->sprite, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(smoke->sprite, 0, 0, 0);
        HuSprColorAlphaSet(smoke->sprite, 0, 0xFF, 0xFF, 0xBE, 0x40);
        SprScaleSet(smoke->sprite, 0, 1.0f, 1.0f);
        HuSprAnmSpeedSet(smoke->sprite, 0, 1.0f);
        SprPrioSet(smoke->sprite, 0, i - 0x10);
        HuSprAnmModeSet(smoke->sprite, 0, HUSPR_ANM_FRAMES);
    }
    omAddObj(0x1E, 0, 0, -1, rollOutTheBarrels_SmokeMain);
}

// Runs the smoke.
void rollOutTheBarrels_SmokeMain(omObjData *obj) {
    BarrelSmoke *smoke = rollOutTheBarrels_smokes;
    s32 i;

    for (i = 0; i < SMOKE_NUM; i++, smoke++) {
        if (smoke->isUsed) {
            SprPos3DSet(smoke->sprite, 0, 0, smoke->pos.x, smoke->pos.y, smoke->pos.z);
            if (--smoke->time < 0) {
                smoke->time = 0;
                smoke->isUsed = 0;
                SprAttrSet(smoke->sprite, 0, HUSPR_ATTR_DISPOFF);
            }
        }
    }
}

// Starts a cloud of smoke.
s32 rollOutTheBarrels_SmokeCreate(s32 animNo, f32 x, f32 y, f32 z) {
    BarrelSmoke *smoke = rollOutTheBarrels_smokes;
    s32 i;

    for (i = 0; i < SMOKE_NUM; i++, smoke++) {
        if (!smoke->isUsed) {
            smoke->isUsed = 1;
            smoke->time = 31;
            smoke->pos.x = x;
            smoke->pos.y = y;
            smoke->pos.z = z;
            if (animNo != -1) {
                SprAnimSet(smoke->sprite, 0, rollOutTheBarrels_anims[animNo], 0);
            } else {
                SprAnimSet(smoke->sprite, 0, rollOutTheBarrels_anims[1], 0);
            }
            SprAttrReset(smoke->sprite, 0, HUSPR_ATTR_DISPOFF);
            SprPos3DSet(smoke->sprite, 0, 0, smoke->pos.x, smoke->pos.y, smoke->pos.z);
            HuSprColorAlphaSet(smoke->sprite, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            SprScaleSet(smoke->sprite, 0, 1.0f, 1.0f);
            SprBankSet((s16)smoke->sprite, 0, 0);
            HuSprAnmSpeedSet(smoke->sprite, 0, 1.0f);
            return i;
        }
    }
    return -1;
}

/* dust around a barrel that lands */
void rollOutTheBarrels_DustCreate(Vec *pos, s32 size) {
    f32 ofs[2] = { 0.0f, 0.0f };
    s32 no;
    s32 i;

    for (i = 0; i < 3; i++) {
        ofs[0] = 25.0 - fmod((f32)((rand8() << 8) | rand8()), 50.0);
        ofs[1] = 25.0 - fmod((f32)((rand8() << 8) | rand8()), 50.0);
        no = rollOutTheBarrels_SmokeCreate(-1, pos->x + ofs[0] + rollOutTheBarrels_dustPos[i].x * rollOutTheBarrels_dustScales[size], rollOutTheBarrels_dustPos[i].y * rollOutTheBarrels_dustScales[size] + ofs[1], rollOutTheBarrels_dustPos[i].z * rollOutTheBarrels_dustScales[size] + pos->z);
        if (no >= 0) {
            SprScaleSet(rollOutTheBarrels_smokes[no].sprite, 0, rollOutTheBarrels_dustScales[size], rollOutTheBarrels_dustScales[size]);
            HuSprColorAlphaSet(rollOutTheBarrels_smokes[no].sprite, 0, 0xFF, 0xFF, 0xBE, 0x40);
        }
    }
}

// Loads the sparks.
void rollOutTheBarrels_SparkInit(void) {
    omObjData *obj;
    HmfModel *hmf;
    s32 i;

    rollOutTheBarrels_sparkObj = obj = omAddObj(29, 13, 0, -1, rollOutTheBarrels_SparkMain);
    obj->model[0] = -1;
    for (i = 1; i < 13; i++) {
        obj->model[i] = ModelRead3(0x1001F, 0x899);
        HmfModelObjAttrSet(obj->model[i], 0x600, 0x400);
        Hu3DModelScaleSet(obj->model[i], 1.0f, 1.0f, 0.0f);
        hmf = &HmfModelData[obj->model[i]];
        hmf->motionTime = 0.0f;
        hmf->motionSpeed = 1.0f;
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

/* hide the sparks that have ended */
void rollOutTheBarrels_SparkMain(omObjData *obj) {
    HmfModel *model;
    s32 i;

    for (i = 1; i < 13; i++) {
        model = &HmfModelData[obj->model[i]];
        if (!(model->attr & 4) && Hu3DModelMotionMaxTimeGet(obj->model[i]) <= model->motionTime) {
            model->attr |= 4;
            model->motionTime = 0.0f;
        }
    }
}

// Starts a spark.
void rollOutTheBarrels_SparkCreate(f32 x, f32 y, f32 z) {
    omObjData *obj = rollOutTheBarrels_sparkObj;
    HmfModel *model;
    s32 i;

    for (i = 0; i < 12; i++) { // the original starts at 0, although model[0] is not a spark, and never uses the last one
        model = &HmfModelData[obj->model[i]];
        if (model->attr & 4) {
            model->pos.x = x;
            model->pos.y = y;
            model->pos.z = z;
            model->attr &= ~4;
            model->motionTime = 0.0f;
            model->motionSpeed = 1.5f;
            break;
        }
    }
}

/* find the row and column of each vertex of the water */
void rollOutTheBarrels_WaterVtxInit(s16 modelNo) {
    HmfData *hmf = HmfModelData[modelNo].hmf;
    Vtx *vtx = hmf->vtx;
    s16 xs[32];
    s16 zs[32];
    s16 zNum = 0;
    s16 xNum = 0;
    s16 num;
    s16 i;
    s16 j;

    for (i = 0, num = hmf->vtxNum; i < num; i++, vtx++) {
        for (j = 0; j < xNum; j++) {
            if (xs[j] == vtx->v.ob[0]) {
                break;
            }
        }
        if (j >= xNum) {
            xs[xNum] = vtx->v.ob[0];
            xNum++;
        }
        for (j = 0; j < zNum; j++) {
            if (zs[j] == vtx->v.ob[2]) {
                break;
            }
        }
        if (j >= zNum) {
            zs[zNum] = vtx->v.ob[2];
            zNum++;
        }
    }
    rollOutTheBarrels_ListSort(xs, xNum);
    rollOutTheBarrels_ListSort(zs, zNum);
    rollOutTheBarrels_waterGrid = HuMemAllocTag(num * sizeof(BarrelGrid), OM_OBJ_TAG);
    for (i = 0; i < num; i++) {
        rollOutTheBarrels_waterGrid[i].isInner = 1;
    }
    vtx = hmf->vtx;
    for (i = 0; i < num; i++, vtx++) {
        for (j = 0; j < xNum; j++) {
            if (xs[j] == vtx->v.ob[0]) {
                break;
            }
        }
        if (j >= xNum) {
            j = xNum - 1;
        }
        rollOutTheBarrels_waterGrid[i].column = j;
        if (j == 0 || j == xNum - 1) {
            rollOutTheBarrels_waterGrid[i].isInner = 0;
        }
    }
    vtx = hmf->vtx;
    for (i = 0; i < num; i++, vtx++) {
        for (j = 0; j < zNum; j++) {
            if (zs[j] == vtx->v.ob[2]) {
                break;
            }
        }
        if (j >= zNum) {
            j = zNum - 1;
        }
        rollOutTheBarrels_waterGrid[i].row = j;
        if (j == 0 || j == zNum - 1) {
            rollOutTheBarrels_waterGrid[i].isInner = 0;
        }
    }
    rollOutTheBarrels_waterCellNum[0] = xNum;
    rollOutTheBarrels_waterCellNum[1] = zNum;
    rollOutTheBarrels_waterCellSize[0] = abs(xs[0] - xs[1]);
    rollOutTheBarrels_waterCellSize[1] = abs(zs[0] - zs[1]);
}

/* waves of the water */
void rollOutTheBarrels_WaterWave(s16 modelNo, s32 angle) {
    s8 isStart = 0;
    HmfData *hmf = HmfModelData[modelNo].hmf;
    BarrelGrid *grid = rollOutTheBarrels_waterGrid;
    Vtx *base = hmf->vtx;
    Vtx *vtx = hmf->vtxBuf[Hu3DBufNo];
    u16 num = hmf->vtxNum;
    f32 waveX;
    f32 waveY;
    f32 sizeX;
    f32 sizeY;
    u16 i;

    waveX = sindf(angle);
    waveY = sindf(angle * 2);
    sindf(angle); // Unused in the game: the result of this call
    sizeX = rollOutTheBarrels_waterCellSize[0] / 4.0;
    sizeY = rollOutTheBarrels_waterCellSize[0] / 5.0;
    if (angle == 0) {
        isStart++;
    }
    for (i = 0; i < num; i++, grid++) {
        if (grid->isInner) {
            if (grid->row & 1) {
                vtx->v.ob[0] = base->v.ob[0] + waveX * sizeX;
            } else {
                vtx->v.ob[0] = base->v.ob[0] - waveX * sizeX;
            }
            if (isStart) {
                if ((grid->column & 1) && (grid->row & 1)) {
                    vtx->v.ob[1] = base->v.ob[1] + waveY * sizeY;
                } else if ((grid->column + grid->row) & 1) {
                    vtx->v.ob[1] = base->v.ob[1] - waveY * sizeY;
                } else {
                    vtx->v.ob[1] = base->v.ob[1];
                }
            } else {
                if (!(grid->column & 1) && !(grid->row & 1)) {
                    vtx->v.ob[1] = base->v.ob[1] + waveY * sizeY;
                } else if ((grid->column & 1) && (grid->row & 1)) {
                    vtx->v.ob[1] = base->v.ob[1] - waveY * sizeY;
                } else {
                    vtx->v.ob[1] = base->v.ob[1];
                }
            }
        } else {
            vtx->v.ob[0] = base->v.ob[0];
            vtx->v.ob[1] = base->v.ob[1];
            vtx->v.ob[2] = base->v.ob[2];
        }
        base++;
        vtx++;
    }
}

// Builds a flat model from a picture.
s32 rollOutTheBarrels_BillModelCreate(HuSprRes *anim, f32 alpha) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    s32 size;
    s32 model;
    s32 fmt;
    s32 i;

    start = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x4C1, start, 4);
    hmf = HmfModelData[model].hmf;
    hmf->objs->attr |= 0x71010000;
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x18, Hu3DMallocTag);
    rollOutTheBarrels_BillModelVtxBuild(anim, hmf, 1.0f, 0, 30);
    gSPDisplayList(gfx++, osVirtualToPhysical(rollOutTheBarrels_billSetupDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (anim->pixelBits & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->dispList[4] = HuMemAllocTag(size, hmf->memTag);
    bcopy(start, hmf->dispList[4], size);
    HuMemFree(start);
    start = gfx = HuMemAlloc(0x10000);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (anim->palColorNum >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (anim->pixelBits == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, anim->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, anim->palette);
        }
        gDPPipeSync(gfx++);
        fmt = G_IM_FMT_CI;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (anim->pixelBits & 0x8000) ? G_IM_FMT_I : G_IM_FMT_RGBA;
    }
    switch (anim->pixelBits & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(gfx++, 0x04000000, fmt,
                                   anim->images->width, anim->images->height, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(gfx++, 0x04000000, fmt, G_IM_SIZ_8b,
                                anim->images->width, anim->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(gfx++, 0x04000000, fmt, G_IM_SIZ_16b,
                                anim->images->width, anim->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(hmf->vtxBuf[0]));
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, 0xFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->dispList[5] = HuMemAllocTag(size, hmf->memTag);
    bcopy(start, hmf->dispList[5], size);
    HuMemFree(start);
    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = hmf->dispList[i + 1] = HuMemAllocTag(0x100, hmf->memTag);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->images->pixels));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[4]));
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[5]));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    hmf->dispList[0] = hmf->dispList[Hu3DBufNo + 1];
    return model;
}

/* copy a billboard, so that it can have its own picture */
s32 rollOutTheBarrels_BillModelCopy(HuSprRes *anim, u16 modelNo, f32 alpha) {
    HmfModel *baseModel = &HmfModelData[modelNo];
    HmfData *base = baseModel->hmf;
    HmfData *hmf;
    Gfx *gfx;
    s32 model;
    s32 i;

    model = Hu3DDisplayListModelCreate(baseModel->attr, NULL, 4);
    hmf = HmfModelData[model].hmf;
    hmf->objs->attr = base->objs->attr;
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x18, Hu3DMallocTag);
    hmf->dispList[4] = base->dispList[4];
    hmf->dispList[5] = base->dispList[5];
    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = hmf->dispList[i + 1] = HuMemAllocTag(0x100, hmf->memTag);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->images->pixels));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[4]));
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[5]));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    hmf->dispList[0] = hmf->dispList[Hu3DBufNo + 1];
    return model;
}

/* change the picture of a billboard */
void rollOutTheBarrels_BillModelFrameSet(u16 modelNo, HuSprRes *anim, u16 no, f32 alpha) {
    HmfModel *model = &HmfModelData[modelNo];
    HmfData *hmf = model->hmf;
    Gfx *gfx;

    gfx = hmf->dispList[0] = hmf->dispList[Hu3DBufNo + 1];
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->images[no].pixels));
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[4]));
    gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    gDPPipeSync(gfx++);
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[5]));
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
}

// Makes the vertices of a flat model. A picture that does not fit into the texture memory is cut into strips.
s32 rollOutTheBarrels_BillModelVtxBuild(HuSprRes *anim, HmfData *hmf, f32 scale, u16 x, u16 y) {
    Vtx *verts;
    Vtx *vtx;
    Vtx *dst;
    Vtx *src;
    s32 tmem;
    s32 w;
    s32 h;
    s32 width;
    s32 height;
    s32 size;
    s32 bpp;
    s32 num;
    s32 rows;
    s32 step;
    s32 vtxNum;
    s32 i;
    s32 j;

    if (anim->palColorNum >= 2) {
        tmem = 0x800;
    } else {
        tmem = 0x1000;
    }
    w = anim->images->width;
    h = anim->images->height;
    width = w * 100.0 * scale / 32.0;
    height = h * 100.0 * scale / 32.0;
    bpp = anim->pixelBits & 0x7FFF;
    if ((anim->pixelBits & 0xFFF) == 4) {
        size = ((w + 1) & 0xFFFE) * h * bpp;
    } else {
        size = w * h * anim->pixelBits;
    }
    size /= 8;
    num = size / tmem;
    if (num <= 0) {
        num = 1;
    }
    rows = h / num;
    step = height / num;
    vtxNum = num * 4;
    verts = vtx = HuMemMemoryAllocPerm(vtxNum * sizeof(Vtx));
    memset(verts, 0, vtxNum * sizeof(Vtx));
    for (i = 0; i < num; i++, vtx += 4) {
        vtx[0].v.ob[0] = (s32)(width * 0.5);
        vtx[0].v.ob[1] = (s32)(height * 0.5 - step * i);
        vtx[0].v.tc[0] = (w - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = (s32)(width * 0.5);
        vtx[1].v.ob[1] = (s32)(height * 0.5 - step * (i + 1));
        vtx[1].v.tc[0] = (w - 1) * 64;
        vtx[1].v.tc[1] = (rows - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (width * 0.5);
        vtx[2].v.ob[1] = (s32)(height * 0.5 - step * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (width * 0.5);
        vtx[3].v.ob[1] = (s32)(height * 0.5 - step * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (rows - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += x;
            vtx[j].v.ob[1] += y;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = verts;
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->vtxBuf[i] = HuMemAllocTag(vtxNum * sizeof(Vtx), hmf->memTag);
        dst = hmf->vtxBuf[i];
        src = vtx;
        for (j = 0; j < vtxNum; j++) {
            (dst++)->v = (src++)->v;
        }
    }
    HuMemMemoryFreePerm(verts);
    return num;
}

/* make a model for the water that is drawn over another model */
s32 rollOutTheBarrels_WaterModelCreate(s32 modelNo) {
    HmfData *hmf;
    HmfData *base;
    Gfx *start;
    Gfx *gfx;
    s32 size;
    s32 model;
    s32 i;

    start = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0xC0, start, 4);
    hmf = HmfModelData[model].hmf;
    base = HmfModelData[modelNo].hmf;
    hmf->objs->attr |= 0x01010000;
    hmf->vtx = base->vtx;
    hmf->vtxNum = base->vtxNum;
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->vtxBuf[i] = hmf->vtx;
    }
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x18, Hu3DMallocTag);
    gSPDisplayList(gfx++, osVirtualToPhysical(rollOutTheBarrels_billSetupDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetColorDither(gfx++, G_CD_BAYER);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(gfx++, 0, 0xFF, 0xFF, 0xFF, 0x00, 0x80);
    gDPPipeSync(gfx++);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->dispList[4] = HuMemAllocTag(size, hmf->memTag);
    bcopy(start, hmf->dispList[4], size);
    HuMemFree(start);
    start = gfx = HuMemAlloc(0x10000);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->dispList[5] = HuMemAllocTag(size, hmf->memTag);
    bcopy(start, hmf->dispList[5], size);
    HuMemFree(start);
    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = hmf->dispList[i + 1] = HuMemAllocTag(0x2000, hmf->memTag);
        gDPPipeSync(gfx++);
        gSPClearGeometryMode(gfx++, 0xFFFFFF);
        gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[4]));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[5]));
        gSPEndDisplayList(gfx++);
    }
    hmf->dispList[0] = hmf->dispList[Hu3DBufNo + 1];
    return model;
}

/* draw the water: two pictures that move over each other */
void rollOutTheBarrels_WaterDraw(s32 modelNo, s32 baseNo, f32 x, f32 y, f32 x2, f32 y2, HuSprRes *anim, HuSprRes *anim2) {
    HmfData *hmf = HmfModelData[modelNo].hmf;
    HmfData *base = HmfModelData[baseNo].hmf;
    s32 quadNum = base->vtxNum / 4;
    Vtx *vtx;
    Vtx *vtx2;
    Gfx *gfx;
    f32 width;
    f32 height;
    s32 num;
    s32 i;
    s32 j;

    gfx = hmf->dispList[0] = hmf->dispList[Hu3DBufNo + 1];
    gDPPipeSync(gfx++);
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[4]));
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[5]));
    width = TEX_WIDTH(anim);
    height = TEX_HEIGHT(anim);
    while (x2 < 0.0) {
        x2 += TEX_WIDTH(anim2);
    }
    while (y2 < 0.0) {
        y2 += TEX_HEIGHT(anim2);
    }
    x2 = fmod(x2, TEX_WIDTH(anim2));
    y2 = fmod(y2, TEX_HEIGHT(anim2));
    while (x < 0.0) {
        x += width;
    }
    while (y < 0.0) {
        y += height;
    }
    while (x >= width) {
        x -= width;
    }
    while (y >= height) {
        y -= height;
    }
    vtx2 = base->vtxBuf[Hu3DBufNo];
    vtx = hmf->vtxBuf[Hu3DBufNo];
    memcpy(vtx, vtx2, base->vtxNum * sizeof(Vtx));

    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    rollOutTheBarrels_waterAlphaAngle += 1.0;
    if (rollOutTheBarrels_waterAlphaAngle >= 360.0) {
        rollOutTheBarrels_waterAlphaAngle -= 360.0;
    }
    gDPSetPrimColor(gfx++, 0, 0xFF, 0xFF, 0xFF, 0x00, sindf(rollOutTheBarrels_waterAlphaAngle) * 8.0f + 80.0f);
    gDPLoadTextureTile(gfx++, osVirtualToPhysical(anim->firstPixels), G_IM_FMT_RGBA, G_IM_SIZ_16b, TEX_WIDTH(anim), TEX_HEIGHT(anim),
                       0, 0, TEX_WIDTH(anim), TEX_HEIGHT(anim), 0, G_TX_WRAP, G_TX_WRAP,
                       TEX_MASK(TEX_WIDTH(anim)), TEX_MASK(TEX_HEIGHT(anim)), G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < quadNum >> 2; i++, vtx += 16) {
        num = quadNum - i * 4;
        if (num > 4) {
            num = 4;
        }
        for (j = 0; j < num * 4; j++) {
            vtx[j].v.tc[0] = (rollOutTheBarrels_waterTexCoords[j & 3].u * (TEX_WIDTH(anim) - 1) + x) * 64.0;
            vtx[j].v.tc[1] = (rollOutTheBarrels_waterTexCoords[j & 3].v * (TEX_HEIGHT(anim) - 1) + y) * 64.0;
        }
        gSPVertex(gfx++, osVirtualToPhysical(vtx), num * 4, 0);
        for (j = 0; j < num; j++) {
            gSP2Triangles(gfx++, j << 2, (j << 2) + 1, (j << 2) + 2, 0, j << 2, (j << 2) + 2, (j << 2) + 3, 0);
        }
    }

    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(gfx++, 0, 0xFF, 0xFF, 0xFF, 0x00, 0x40);
    gDPLoadTextureTile(gfx++, osVirtualToPhysical(anim2->firstPixels), G_IM_FMT_RGBA, G_IM_SIZ_16b, TEX_WIDTH(anim2), TEX_HEIGHT(anim2),
                       0, 0, TEX_WIDTH(anim2), TEX_HEIGHT(anim2), 0, G_TX_WRAP, G_TX_WRAP,
                       TEX_MASK(TEX_WIDTH(anim2)), TEX_MASK(TEX_HEIGHT(anim2)), G_TX_NOLOD, G_TX_NOLOD);
    for (i = 0; i < quadNum >> 2; i++, vtx2 += 16) {
        num = quadNum - i * 4;
        if (num > 4) {
            num = 4;
        }
        for (j = 0; j < num * 4; j++) {
            vtx2[j].v.tc[0] = (rollOutTheBarrels_waterTexCoords[j & 3].u * (TEX_WIDTH(anim2) - 1) + x2) * 64.0;
            vtx2[j].v.tc[1] = (rollOutTheBarrels_waterTexCoords[j & 3].v * (TEX_HEIGHT(anim2) - 1) + y2) * 64.0;
        }
        gSPVertex(gfx++, osVirtualToPhysical(vtx2), num * 4, 0);
        for (j = 0; j < num; j++) {
            gSP2Triangles(gfx++, j << 2, (j << 2) + 1, (j << 2) + 2, 0, j << 2, (j << 2) + 2, (j << 2) + 3, 0);
        }
    }
    gSPClearGeometryMode(gfx++, 0xFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gSPEndDisplayList(gfx++);
}

// Stores the work data of an object.
void rollOutTheBarrels_ObjDataSet(omObjData *obj, void *ptr) {
    obj->work[0] = (u32)ptr >> 24;
    obj->work[1] = (u32)ptr >> 16;
    obj->work[2] = (u32)ptr >> 8;
    obj->work[3] = (u32)ptr;
}

// Gives the work data of an object.
void *rollOutTheBarrels_ObjDataGet(omObjData *obj) {
    WorkPtr work;

    work.b.b0 = obj->work[0];
    work.b.b1 = obj->work[1];
    work.b.b2 = obj->work[2];
    work.b.b3 = obj->work[3];
    return work.ptr;
}

// Allocates memory and clears it.
void *rollOutTheBarrels_MemAllocClear(s32 size) {
    void *data = HuMemAllocTag(size, Hu3DMallocTag);

    memset(data, 0, size);
    return data;
}

/* choose an item of this game at random, by the odds of the items */
u16 rollOutTheBarrels_ItemRandom(void) {
    u8 value = rand8() % 100;
    s16 i;
    s16 sum;

    for (i = 0, sum = 0; i < 4; i++) {
        sum += mgItemOddsTbl[i];
        if (value < sum) {
            break;
        }
    }
    return mgItemTbl[i];
}

/* swap the data of two models */
void rollOutTheBarrels_ModelDataSwap(s16 modelNo, s16 otherNo) {
    HmfModel temp;
    HmfModel *model;
    HmfModel *other;

    if (modelNo != otherNo) {
        model = &HmfModelData[modelNo];
        other = &HmfModelData[otherNo];
        memset(&temp, 0, sizeof(HmfModel));
        temp.attr = model->attr;
        model->attr = other->attr;
        other->attr = temp.attr;
        temp.hmf = model->hmf;
        model->hmf = other->hmf;
        other->hmf = temp.hmf;
    }
}

/* move the centers of the parts of a model */
void rollOutTheBarrels_ModelCenterMove(s16 modelNo, Vec *ofs) {
    HmfData *hmf;
    HmfExplodeGroup *part;
    s32 i;

    if (ofs != NULL) {
        hmf = HmfModelData[modelNo].hmf;
        part = hmf->explodeGroups;
        for (i = 0; i < hmf->polyNum; i++, part++) {
            part->x -= ofs->x;
            part->y -= ofs->y;
            part->z -= ofs->z;
        }
    }
}

// Turns an angle one step to a target.
f32 rollOutTheBarrels_AngleStep(f32 a, f32 b, f32 step) {
    f32 d;
    f32 r;
    f64 t;

    if (a >= 360.0) {
        a -= 360.0;
    } else if (a < 0.0) {
        a += 360.0;
    }
    if (b >= 360.0) {
        b -= 360.0;
    } else if (b < 0.0) {
        b += 360.0;
    }
    d = fmod(a - b + 360.0, 360.0);
    if (d < 180.0) {
        if (d <= step) {
            r = d;
        } else {
            r = step;
        }
    } else {
        t = 360.0 - d;
        if (t <= step) {
            r = -t;
        } else {
            r = -step;
        }
    }
    r += b;
    if (r >= 360.0) {
        r -= 360.0;
    } else if (r < 0.0) {
        r += 360.0;
    }
    return r;
}

// Difference between two angles.
f32 rollOutTheBarrels_AngleDiff(f32 a, f32 b) {
    f32 diff = b - a;

    if (diff >= 360.0) {
        diff -= 360.0;
    } else if (diff < 0.0) {
        diff += 360.0;
    }
    if (diff >= 180.0) {
        diff = 360.0 - diff;
    }
    return diff;
}

/* swap neighbours at random */
void rollOutTheBarrels_ListShuffle(s32 *list, s32 num, u32 times) {
    u32 i;
    s32 no;
    s32 next;
    s32 temp;

    for (i = 0; i < times; i++) {
        no = (u32)((rand8() << 8) | rand8()) % num;
        if (rand8() & 1) {
            next = no + 1;
        } else {
            next = no - 1;
        }
        if (next >= num) {
            next -= num;
        } else if (next < 0) {
            next += num;
        }
        temp = list[next];
        list[next] = list[no];
        list[no] = temp;
    }
}

/* check whether all entries of a list are equal; bits is the size of an entry */
s32 rollOutTheBarrels_ListEqualCheck(void *list, u32 bits, u32 num) {
    u32 i;

    switch (bits) {
        case 8:
            for (i = 1; i < num; i++) {
                if (((u8 *)list)[i] != ((u8 *)list)[0]) {
                    return 0;
                }
            }
            return 1;
        case 16:
            for (i = 1; i < num; i++) {
                if (((u16 *)list)[i] != ((u16 *)list)[0]) {
                    return 0;
                }
            }
            return 1;
        case 32:
            for (i = 1; i < num; i++) {
                if (((u32 *)list)[i] != ((u32 *)list)[0]) {
                    return 0;
                }
            }
            return 1;
    }
    return 0;
}

/* sort a list */
void rollOutTheBarrels_ListSort(s16 *list, u16 num) {
    u16 i;
    u16 j;
    s16 temp;

    for (i = 0; i < num - 1; i++) {
        for (j = i + 1; j < num; j++) {
            if (list[i] > list[j]) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
}

/* convert a position to the screen; the z of the result is the depth */
void rollOutTheBarrels_ScreenPosGet(s32 camNo, Vec *pos, f32 *screen) {
    HuCamera *camera = &gCameraList[camNo];
    Mtx lookAt;
    BarrelMtx mtx;
    Vec eye;
    Vec at;
    Vec up;
    f32 rotX;
    f32 rotY;
    f32 viewX;
    f32 viewY;
    f32 viewZ;
    f32 depth;
    Mtx *m = &mtx.m;

    rotX = CRot.x;
    rotY = CRot.y;
    eye.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    eye.y = Center.y + -sindf(rotX) * CZoom;
    eye.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    guLookAt(&lookAt, eye.x, eye.y, eye.z, at.x, at.y, at.z, up.x, up.y, up.z);
    HuMtxTrans(m, pos->x, pos->y, pos->z);
    guMtxCatL(m, &lookAt, m);
    viewX = (s32)((mtx.part.i[3][0] << 16) | mtx.part.f[3][0]) >> 16;
    viewY = (s32)((mtx.part.i[3][1] << 16) | mtx.part.f[3][1]) >> 16;
    viewZ = (s32)((mtx.part.i[3][2] << 16) | mtx.part.f[3][2]) >> 16;
    depth = fabs(viewZ * sindf(gCameraList[camNo].fov / 2.0) / cosdf(gCameraList[camNo].fov / 2.0));
    if (depth != 0.0) {
        screen[0] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * viewX / depth / 1.3333333730697632) + camera->viewports[Hu3DCamBufNo].vp.vtrans[0] / 4.0;
        screen[1] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -viewY / depth) + camera->viewports[Hu3DCamBufNo].vp.vtrans[1] / 4.0;
        screen[2] = depth;
    } else {
        screen[0] = screen[1] = screen[2] = 0.0f;
    }
}

// Angle of a direction.
f32 rollOutTheBarrels_AngleGet(f32 x, f32 z) {
    f32 angle = atan2df(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

/* a point of a quadratic Bezier curve */
f32 rollOutTheBarrels_Bezier(f32 t, f32 p0, f32 p1, f32 p2) {
    f32 rest = 1.0 - t;

    return rest * rest * p0 + 2.0 * (rest * t * p1) + t * t * p2;
}

// Point on a curve in space.
void rollOutTheBarrels_BezierVec(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out) {
    s32 i;

    for (i = 0; i < 3; i++) {
        *out++ = rollOutTheBarrels_Bezier(t, *p0++, *p1++, *p2++);
    }
}
