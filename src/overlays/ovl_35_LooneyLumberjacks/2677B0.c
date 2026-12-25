/*
 * Looney Lumberjacks, 2 vs 2. Each pair stands at the ends of a long saw and cuts its tree. The two players have to
 * press the same button together, A and B in turns: that is one stroke of the saw. If one is wrong the saw stops.
 * The first tree to fall wins, after 60 seconds the tree that is cut further.
 *
 * Objects: one LumberPair with saw and players for each side, one tree each, dust, chips of wood and the camera.
 * looneyLumberjacks_phase holds the phase of the game, LumberPair.state how far a tree is cut.
 *
 * Mario Party 3 has no such minigame, but its Log Jam (ovl_13_log_jam) uses the same camera, picture and sprite helpers.
 */
#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "overlays/ovl_35.h"
#include "engine/debug.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"

// looneyLumberjacks_phase
enum LOONEY_LUMBERJACKS_PHASE {
    PHASE_FADE_IN,
    PHASE_START,
    PHASE_PLAY,
    PHASE_FINISH, // a tree is cut or the time is up
    PHASE_RESULT,
    PHASE_RESULT_WAIT = 6,
    PHASE_FADE_OUT
};

// LumberPair.state: 0 to 5 while sawing (how far the tree is cut), 6 cut
enum LUMBER_PAIR_STATE {
    PAIR_SAW_CENTER = -1, // move the saw to its middle
    PAIR_STAND_UP = -2, // let go of the saw
    PAIR_LOST = -3,
    PAIR_WON = -4
};

extern LogJamCamSave looneyLumberjacks_CamSave[]; // saved cameras
extern s32 looneyLumberjacks_CamTimeLeft; // frames left of a move of the camera
extern s32 looneyLumberjacks_CamTime; // frames of that move
extern s32 looneyLumberjacks_CamDebugMode; // value the camera test changes
extern s32 looneyLumberjacks_DebugTextX; // place of the camera test on the screen
extern s32 looneyLumberjacks_DebugTextY; // place of the camera test on the screen
extern s32 looneyLumberjacks_QuitDelay; // frames until the minigame ends
extern s32 looneyLumberjacks_CamMovedF; // did the camera move in this frame
extern u8 looneyLumberjacks_SprModelColor[3]; // color of the next sprite model
extern const s16 looneyLumberjacks_StartText[]; // text at the start
extern const s16 looneyLumberjacks_EndText[]; // text at the end
extern s16 looneyLumberjacks_CoasterF; // played in the Mini-Game Coaster: no result scene
extern s16 looneyLumberjacks_FirstPairPlayer; // player of the first group, never read
extern s16 looneyLumberjacks_phase;
extern s16 looneyLumberjacks_timer;
extern s16 looneyLumberjacks_TimeUpF; // did the game end because the time was up
extern s16 looneyLumberjacks_WinPair; // which tree fell or is cut further (WIN_LEFT and WIN_RIGHT)
extern s16 *looneyLumberjacks_PlayerMotionReq; // -1 or the motion a player goes to
extern omObjData *looneyLumberjacks_SetupObj; // object that runs the start
extern Gfx looneyLumberjacks_SprSetupDl[]; // display list that prepares the sprite models
extern LumberPlace looneyLumberjacks_PlayerPlace[PLAYER_NUM]; // position and direction of each player
extern LumberPos2D looneyLumberjacks_ButtonPicPos[PAIR_NUM][2]; // place of the two button pictures of each pair
extern u16 looneyLumberjacks_ButtonMask[2][2]; // A and B button of the two players of a pair
extern s16 looneyLumberjacks_ButtonBankTbl[2 * 2][2]; // which picture shows the button to press
extern s16 looneyLumberjacks_ButtonAnimOk; // white buttons: press this one
extern s16 looneyLumberjacks_ButtonAnimMiss; // red buttons: this player pressed the wrong one
extern s16 looneyLumberjacks_PairSePan[2]; // from which side a pair is heard
extern f32 looneyLumberjacks_PairSide[PAIR_NUM]; // which side: -1 left, 1 right; for the pairs and for the ends of a saw
extern f32 looneyLumberjacks_TreeStageTbl[TREE_MODEL_NUM]; // how far a tree is cut when the next model is shown
extern s16 looneyLumberjacks_ComMissTime[4][3]; // frames in which one of a computer pair presses the wrong button, by level
extern s16 looneyLumberjacks_ComGoodTime[4][3]; // frames until the next mistake of a computer pair, by level
extern s16 looneyLumberjacks_ComWaitTime[4][3]; // frames that a computer pair waits before a stroke, by level
extern LumberZoom looneyLumberjacks_WinView[PAIR_NUM]; // view of each pair at the end
extern s32 looneyLumberjacks_ViewDebugMode; // value the view test changes
extern s16 looneyLumberjacks_BackgroundWait; // frames until the background is drawn
extern s16 looneyLumberjacks_BackgroundFirstF; // is it the first drawing
extern s16 looneyLumberjacks_PlayerOrderTbl[4][PLAYER_NUM]; // which players stand where, by group
extern s16 looneyLumberjacks_PairStart1C[PAIR_NUM]; // start value of a field of a pair
extern s16 looneyLumberjacks_PairStartDir[PAIR_NUM]; // direction the saw moves first
extern f32 looneyLumberjacks_PairStartFrame[PAIR_NUM]; // frame of the saw at the start
extern Vec looneyLumberjacks_SawPos[PAIR_NUM]; // position of the saws
extern Vec looneyLumberjacks_SawRot[PAIR_NUM]; // rotation of the saws
extern s32 looneyLumberjacks_SawFile[PAIR_NUM]; // models of the saws
extern s16 looneyLumberjacks_SawPoseTbl[4]; // motions of the players while they saw
extern s16 looneyLumberjacks_SawPoseEnd; // motion for the last part of the cut
extern char *looneyLumberjacks_HeadName[6]; // name of the head in the model of each character
extern f32 looneyLumberjacks_HeadOfsTbl[6]; // how far the head shadow is moved, by character
extern s32 looneyLumberjacks_WinMotionTbl[2]; // winning motions
extern s32 looneyLumberjacks_LoseMotionTbl[2]; // losing motions
extern s32 looneyLumberjacks_TreeFile[TREE_MODEL_NUM]; // models of a tree, more and more cut
extern LumberDamage looneyLumberjacks_DamageTbl[5]; // how much a stroke cuts, by its length
extern Vec looneyLumberjacks_DustOfs[2][3]; // where dust comes up when a tree falls
extern Vec looneyLumberjacks_DustSpeed[3]; // speed of that dust
extern f32 looneyLumberjacks_DustScale[3]; // size of that dust
extern u8 looneyLumberjacks_ChipColor[3][3]; // colors of the chips
extern Vec looneyLumberjacks_ChipPos[PAIR_NUM][3]; // where chips fly from, by pair
extern Vec looneyLumberjacks_ChipRot[PAIR_NUM]; // direction of the chips, by pair
extern Vec looneyLumberjacks_ChipScale; // size of the chips
extern omObjData *looneyLumberjacks_ChipObj; // object with the chips
extern LumberPlayer *looneyLumberjacks_Players; // the four players
extern LumberPair *looneyLumberjacks_Pairs; // the two pairs
extern LumberTree *looneyLumberjacks_Trees; // the trees
extern LumberDust *looneyLumberjacks_Dusts; // the clouds of dust
extern LumberColor *looneyLumberjacks_ChipColors; // color of each chip
extern s16 *looneyLumberjacks_Anims; // pictures of the sprites
extern LumberMotion looneyLumberjacks_EndMotions[PLAYER_NUM]; // winning and losing motion of each player
extern f32 looneyLumberjacks_SawFrameMax; // length of the motion of sawing
extern f32 looneyLumberjacks_BackgroundScale; // size of the background
extern s32 looneyLumberjacks_PlayerNo; // number of the last player created
extern s32 looneyLumberjacks_PlayerCharacter; // character of the last player created
extern s32 looneyLumberjacks_PlayerPort; // controller of the last player created
extern s32 looneyLumberjacks_PlayerComF; // is that player a computer player
extern LumberView looneyLumberjacks_View[2]; // view and goal of the view
extern f32 looneyLumberjacks_ViewScale; // scale of the view
extern f32 looneyLumberjacks_ViewScaleGoal; // goal of that scale
extern s32 looneyLumberjacks_ViewTimeLeft; // frames left of a move of the view
extern s32 looneyLumberjacks_ViewTime; // frames of that move
extern s32 looneyLumberjacks_ViewMovedF; // did the view move in this frame

void looneyLumberjacks_Exit(void);
void looneyLumberjacks_CameraSave(s32);
void looneyLumberjacks_CameraMoveTo(f32, f32, f32, f32, f32, f32, f32, s32);
void looneyLumberjacks_PlayerSetup(void);
s32 looneyLumberjacks_SprAnimLoad(s32 file);
void looneyLumberjacks_MtxLerp(f32 *from, f32 *to, f32 *out, f32 t);
f32 looneyLumberjacks_AngleStep(f32, f32, f32);
void looneyLumberjacks_CameraMain(omObjData *obj);
void looneyLumberjacks_FloorInit(omObjData *);
void looneyLumberjacks_Main(omObjData *);
void looneyLumberjacks_BackgroundCreate(void);
void looneyLumberjacks_TreeCreate(void);
void looneyLumberjacks_PairCreate(void);
void looneyLumberjacks_DustCreate(void);
void looneyLumberjacks_ChipCreate(void);
void looneyLumberjacks_Setup(omObjData *);
void looneyLumberjacks_ViewInit(void);
void looneyLumberjacks_CameraCreate(void);
void looneyLumberjacks_FloorCreate(void);
void *looneyLumberjacks_ClearAlloc(s32 size);
s32 looneyLumberjacks_SprModelMakeVtx(HuSprRes *anim, HmfData *hmf, f32 scale, u16 x, u16 y);
void looneyLumberjacks_ViewMain(omObjData *obj);
void looneyLumberjacks_ViewMoveTo(f32 scale, f32 x, f32 y, f32 z, s32 time);
void looneyLumberjacks_ViewSave(s32 no);
void looneyLumberjacks_BackgroundMain(omObjData *obj);
void looneyLumberjacks_PairMain(omObjData *obj);
void looneyLumberjacks_ComMain(omObjData *obj);
void looneyLumberjacks_SawMove(omObjData *obj);
void looneyLumberjacks_PlayerInit(omObjData *obj);
void looneyLumberjacks_PlayerMain(omObjData *obj);
void looneyLumberjacks_PlayerShadow(omObjData *obj);
void looneyLumberjacks_TreeMain(omObjData *obj);
LumberTree *looneyLumberjacks_TreeUse(Vec *pos, Vec *rot, f32 power);
s16 looneyLumberjacks_TreeCut(LumberTree *tree, f32 stroke);
f32 looneyLumberjacks_TreeCutRateGet(LumberTree *tree);
void looneyLumberjacks_FloorNop(void);
void looneyLumberjacks_DustMain(omObjData *obj);
s32 looneyLumberjacks_DustStart(s32 type, Vec *pos, Vec *speed);
void looneyLumberjacks_DustTreeFall(Vec *pos, s32 type);
void looneyLumberjacks_ChipMain(omObjData *obj);
s16 looneyLumberjacks_ChipStart(Vec *pos, Vec *rot, Vec *scale);
void looneyLumberjacks_ChipThrow(omObjData *obj);
f32 looneyLumberjacks_ValueStep(f32 goal, f32 value, f32 step);
void looneyLumberjacks_WorkSet(omObjData *obj, void *work);
void looneyLumberjacks_PoseInit(omObjData *obj);
void looneyLumberjacks_PoseMain(omObjData *obj);
void looneyLumberjacks_PoseSet(omObjData *obj, s16 motionA, s16 motionB, f32 rate, f32 frame);
s32 looneyLumberjacks_SprModelCopy(HuSprRes *anim, u16 srcModel, f32 alpha);
void looneyLumberjacks_SprModelPatternSet(u16 model, HuSprRes *anim, u16 pattern, f32 alpha);
u32 looneyLumberjacks_WorkGet(omObjData *obj);
void looneyLumberjacks_QuitCheck(omObjData *obj);
void looneyLumberjacks_CameraApply(s32 camIndex);
s32 looneyLumberjacks_SprModelCreate(HuSprRes *anim, f32 alpha);
void looneyLumberjacks_SprModelColorSet(u8 r, u8 g, u8 b);
f32 fabsf(f32);

// Overlay entry: sets up camera, view and main object.
void looneyLumberjacks_OvlEntry(void) {
    s16 camIndex;
    s32 i;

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
    Hu3DCamSetPerspective(0, 45.0f, 500.0f, 4000.0f);
    looneyLumberjacks_ViewInit();
    looneyLumberjacks_CameraCreate();
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgObjNum = 0;
    looneyLumberjacks_CoasterF = 0;
    looneyLumberjacks_FirstPairPlayer = 0;
    looneyLumberjacks_phase = PHASE_FADE_IN;
    looneyLumberjacks_timer = 1829; // 60 seconds
    looneyLumberjacks_TimeUpF = 0;
    looneyLumberjacks_WinPair = WIN_NONE;
    looneyLumberjacks_SawFrameMax = 0.0f;
    looneyLumberjacks_Players = looneyLumberjacks_ClearAlloc(PLAYER_NUM * sizeof(LumberPlayer));
    looneyLumberjacks_Pairs = looneyLumberjacks_ClearAlloc(PAIR_NUM * sizeof(LumberPair));
    looneyLumberjacks_Trees = looneyLumberjacks_ClearAlloc(PAIR_NUM * sizeof(LumberTree));
    looneyLumberjacks_Dusts = looneyLumberjacks_ClearAlloc(DUST_NUM * sizeof(LumberDust));
    looneyLumberjacks_ChipColors = looneyLumberjacks_ClearAlloc(CHIP_NUM * sizeof(LumberColor));
    looneyLumberjacks_Anims = looneyLumberjacks_ClearAlloc(16 * sizeof(s16));
    looneyLumberjacks_PlayerMotionReq = looneyLumberjacks_ClearAlloc(PLAYER_NUM * sizeof(s16));
    for (i = 0; i < 4; i++) {
        looneyLumberjacks_PlayerMotionReq[i] = -1;
    }
    looneyLumberjacks_SetupObj = omAddObj(0x40, 0, 0, -1, looneyLumberjacks_Setup);
}

const s16 looneyLumberjacks_StartText[] = {0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0};

const s16 looneyLumberjacks_EndText[] = {0x8265, 0x8268, 0x826D, 0x8268, 0x8272, 0x8267, 0};

// Creates everything.
void looneyLumberjacks_Setup(omObjData *obj) {
    obj->func = looneyLumberjacks_Main;
    looneyLumberjacks_BackgroundCreate();
    looneyLumberjacks_TreeCreate();
    looneyLumberjacks_PlayerSetup();
    looneyLumberjacks_PairCreate();
    looneyLumberjacks_FloorCreate();
    looneyLumberjacks_DustCreate();
    looneyLumberjacks_ChipCreate();
    if (_CheckFlag(FLAG_COASTER) != 0) {
        looneyLumberjacks_CoasterF = 1;
    }
    GMesPreload(looneyLumberjacks_StartText, 1);
    GMesPreload(looneyLumberjacks_EndText, 1);
}

// Runs the phases of the minigame.
void looneyLumberjacks_Main(omObjData *obj) {
    LumberPair *pair;
    LumberPair *other;
    s32 left;
    s32 right;
    s32 i;

    looneyLumberjacks_QuitCheck(obj);
    switch (looneyLumberjacks_phase) {
        case PHASE_FADE_IN:
            if (WipeStatGet() == 0) {
                GMesCreate(GMES_MES_START_A);
                looneyLumberjacks_phase = PHASE_START;
                PlayMusic(0x2B);
            }
            break;
        case PHASE_START:
            if (GMesStatGet() == 0) {
                GMesCreate(GMES_MES_TIMER, looneyLumberjacks_timer / 30, 160, 32);
                looneyLumberjacks_phase = PHASE_PLAY;
            }
            break;
        case PHASE_PLAY:
            GMesTimerValueSet(looneyLumberjacks_timer / 30);
            if (--looneyLumberjacks_timer < 30 && looneyLumberjacks_WinPair == WIN_NONE) {
                GMesTimerValueSet(0);
                GMesTimerEnd();
                looneyLumberjacks_TimeUpF = 1;
                looneyLumberjacks_phase = PHASE_FINISH;
            }
            break;
        case PHASE_FINISH:
            if (looneyLumberjacks_TimeUpF == 0) {
                GMesTimerEnd();
            }
            if (looneyLumberjacks_WinPair == WIN_NONE && looneyLumberjacks_CoasterF == 0) {
                left = looneyLumberjacks_TreeCut(looneyLumberjacks_Pairs[0].tree, 0.0f);
                right = looneyLumberjacks_TreeCut(looneyLumberjacks_Pairs[1].tree, 0.0f);
                if (left > right) {
                    looneyLumberjacks_WinPair = WIN_LEFT;
                } else if (left < right) {
                    looneyLumberjacks_WinPair = WIN_RIGHT;
                }
            }
            if (looneyLumberjacks_WinPair != WIN_NONE) {
                if (looneyLumberjacks_WinPair == WIN_LEFT) {
                    pair = &looneyLumberjacks_Pairs[0];
                } else {
                    pair = &looneyLumberjacks_Pairs[1];
                }
                gPlayers[pair->playerNo[0]].coins_mg_bonus += 10;
                gPlayers[pair->playerNo[1]].coins_mg_bonus += 10;
            }
            GMesCreate(GMES_MES_FINISH_A);
            HuAudSeqFadeOut(45);
            if (looneyLumberjacks_CoasterF == 0) {
                looneyLumberjacks_phase = PHASE_RESULT;
            } else {
                looneyLumberjacks_phase = PHASE_RESULT_WAIT;
                looneyLumberjacks_timer = 60;
            }
            break;
        case PHASE_RESULT:
            if (GMesStatGet() == 0) {
                if (looneyLumberjacks_WinPair != WIN_NONE) {
                    if (looneyLumberjacks_WinPair == WIN_LEFT) {
                        looneyLumberjacks_ViewMoveTo(looneyLumberjacks_WinView[0].scale, looneyLumberjacks_WinView[0].center.x, looneyLumberjacks_WinView[0].center.y, looneyLumberjacks_WinView[0].center.z, 30);
                        pair = &looneyLumberjacks_Pairs[0];
                        other = &looneyLumberjacks_Pairs[1];
                    } else {
                        looneyLumberjacks_ViewMoveTo(looneyLumberjacks_WinView[1].scale, looneyLumberjacks_WinView[1].center.x, looneyLumberjacks_WinView[1].center.y, looneyLumberjacks_WinView[1].center.z, 30);
                        pair = &looneyLumberjacks_Pairs[1];
                        other = &looneyLumberjacks_Pairs[0];
                    }
                    looneyLumberjacks_PlayerMotionReq[pair->playerNo[0]] = 5;
                    looneyLumberjacks_PlayerMotionReq[pair->playerNo[1]] = 5;
                    CharVoicePlay(looneyLumberjacks_EndMotions[pair->playerNo[0]].win);
                    CharVoicePlay(looneyLumberjacks_EndMotions[pair->playerNo[1]].win);
                    looneyLumberjacks_PlayerMotionReq[other->playerNo[0]] = 6;
                    looneyLumberjacks_PlayerMotionReq[other->playerNo[1]] = 6;
                    GMesCreate(GMES_MES_WINNERS_2, pair->character[0], pair->character[1]);
                    PlayMusic(0x52);
                    looneyLumberjacks_timer = 168;
                } else {
                    for (i = 0; i < PLAYER_NUM; i++) {
                        looneyLumberjacks_PlayerMotionReq[i] = 6;
                    }
                    for (i = 0; i < PAIR_NUM; i++) {
                        pair = &looneyLumberjacks_Pairs[i];
                        CharVoicePlay(looneyLumberjacks_EndMotions[pair->playerNo[0]].lose);
                        CharVoicePlay(looneyLumberjacks_EndMotions[pair->playerNo[1]].lose);
                    }
                    GMesCreate(GMES_MES_DRAW);
                    PlayMusic(0x57);
                    looneyLumberjacks_timer = 120;
                }
                looneyLumberjacks_phase = PHASE_RESULT_WAIT;
            }
            break;
        case PHASE_RESULT_WAIT:
            if (looneyLumberjacks_timer == 0) {
                HuAudFXFadeOutAll(40);
                InitFadeOut(0, 20);
                looneyLumberjacks_phase = PHASE_FADE_OUT;
            } else if (looneyLumberjacks_timer > 0) {
                looneyLumberjacks_timer--;
            }
            break;
        case PHASE_FADE_OUT:
            if (WipeStatGet() == 0) {
                obj->func = (omObjFunc)looneyLumberjacks_Exit;
            }
            break;
        case 8:
            break;
    }
}

// Leaves the overlay.
void looneyLumberjacks_Exit(void) {
    HuAudSeqStop();
    omOvlReturnEx(1);
}

// Fades out and leaves when the minigame is stopped.
void looneyLumberjacks_QuitCheck(omObjData *obj) {
    if (looneyLumberjacks_QuitDelay != 0) {
        if (looneyLumberjacks_QuitDelay == 1) {
            obj->func = (omObjFunc)looneyLumberjacks_Exit;
        }
        looneyLumberjacks_QuitDelay--;
    } else if (omSysExitReq == 1 && WipeStatGet() == 0) {
        looneyLumberjacks_QuitDelay = 20;
        InitFadeOut(0, looneyLumberjacks_QuitDelay);
        HuAudSeqFadeOut(looneyLumberjacks_QuitDelay);
        HuAudFXFadeOutAll(looneyLumberjacks_QuitDelay);
    }
}

// Creates the camera object.
void looneyLumberjacks_CameraCreate(void) {
    HuCamera *cam;
    s32 i;

    Center.x = 0.0f;
    Center.y = 251.2f;
    Center.z = 10.2f;
    CRot.x = 318.38f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 876.0f;
    looneyLumberjacks_CameraSave(0);
    looneyLumberjacks_CameraSave(1);
    looneyLumberjacks_CamMovedF = 0;
    looneyLumberjacks_CamTime = 0;
    looneyLumberjacks_CamTimeLeft = 0;
    omAddObj(0x1F, 0, 0, -1, looneyLumberjacks_CameraMain);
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

// Moves the camera with the controller, for tests.
void looneyLumberjacks_CameraDebug(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd;

    spd = 1.0f;
    switch (looneyLumberjacks_CamDebugMode) {
        case 1:
            if (HuPadBtn[0] & A_BUTTON) {
                spd = 8.0f;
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
                looneyLumberjacks_CameraMoveTo(v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            sprintf(omDbgStrBuf, "CAMERA TEST_MODE");
            DrawDebugText(looneyLumberjacks_DebugTextX + 20, looneyLumberjacks_DebugTextY + 80, omDbgStrBuf);
            sprintf(omDbgStrBuf, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            DrawDebugText(looneyLumberjacks_DebugTextX + 20, looneyLumberjacks_DebugTextY + 88, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            DrawDebugText(looneyLumberjacks_DebugTextX + 20, looneyLumberjacks_DebugTextY + 96, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ZOOM   %3.3f ", CZoom);
            DrawDebugText(looneyLumberjacks_DebugTextX + 20, looneyLumberjacks_DebugTextY + 104, omDbgStrBuf);
            mgPlayStat = 0;
            break;
        case 2:
            if ((HuPadBtn[0] & R_JPAD) || (HuPadBtn[0] & R_CBUTTONS)) {
                looneyLumberjacks_DebugTextX++;
            }
            if (HuPadBtn[0] & (L_JPAD | L_CBUTTONS)) {
                looneyLumberjacks_DebugTextX--;
            }
            if (HuPadBtn[0] & (D_JPAD | D_CBUTTONS)) {
                looneyLumberjacks_DebugTextY++;
            }
            if (HuPadBtn[0] & (U_JPAD | U_CBUTTONS)) {
                looneyLumberjacks_DebugTextY--;
            }
            fontcolor = 8;
            sprintf(omDbgStrBuf, "CAMERA TEST_MODE ");
            DrawDebugText(looneyLumberjacks_DebugTextX + 20, looneyLumberjacks_DebugTextY + 80, omDbgStrBuf);
            sprintf(omDbgStrBuf, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            DrawDebugText(looneyLumberjacks_DebugTextX + 20, looneyLumberjacks_DebugTextY + 88, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            DrawDebugText(looneyLumberjacks_DebugTextX + 20, looneyLumberjacks_DebugTextY + 96, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ZOOM   %3.3f ", CZoom);
            DrawDebugText(looneyLumberjacks_DebugTextX + 20, looneyLumberjacks_DebugTextY + 104, omDbgStrBuf);
            break;
        default:
            mgPlayStat = 1;
            break;
    }
    if (HuPadBtnDown[0] & R_TRIG) {
        if (looneyLumberjacks_CamDebugMode & 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", Center.x, Center.y, Center.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", CRot.x, CRot.y, CRot.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", CZoom);
        }
        if (++looneyLumberjacks_CamDebugMode >= 3) {
            looneyLumberjacks_CamDebugMode = 0;
        }
    }
}

// Moves the camera to its goal.
void looneyLumberjacks_CameraMain(omObjData *obj) {
    f32 t;

    if (looneyLumberjacks_CamTime <= 0) {
        looneyLumberjacks_CameraApply(0);
        looneyLumberjacks_CamMovedF = 0;
        return;
    }
    if (looneyLumberjacks_CamTimeLeft == 0) {
        Center.x = looneyLumberjacks_CamSave[0].center.x;
        Center.y = looneyLumberjacks_CamSave[0].center.y;
        Center.z = looneyLumberjacks_CamSave[0].center.z;
        CRot.x = looneyLumberjacks_CamSave[0].rot.x;
        CRot.y = looneyLumberjacks_CamSave[0].rot.y;
        CRot.z = looneyLumberjacks_CamSave[0].rot.z;
        CZoom = looneyLumberjacks_CamSave[0].zoom;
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
        looneyLumberjacks_CamTime = 0;
    } else {
        t = 1.0 - looneyLumberjacks_CamTimeLeft / (f32)looneyLumberjacks_CamTime;
        Center.x = looneyLumberjacks_CamSave[1].center.x + t * (looneyLumberjacks_CamSave[0].center.x - looneyLumberjacks_CamSave[1].center.x);
        Center.y = looneyLumberjacks_CamSave[1].center.y + t * (looneyLumberjacks_CamSave[0].center.y - looneyLumberjacks_CamSave[1].center.y);
        Center.z = looneyLumberjacks_CamSave[1].center.z + t * (looneyLumberjacks_CamSave[0].center.z - looneyLumberjacks_CamSave[1].center.z);
        CRot.x = looneyLumberjacks_CamSave[1].rot.x + t * (looneyLumberjacks_CamSave[0].rot.x - looneyLumberjacks_CamSave[1].rot.x);
        CRot.y = looneyLumberjacks_CamSave[1].rot.y + t * (looneyLumberjacks_CamSave[0].rot.y - looneyLumberjacks_CamSave[1].rot.y);
        CRot.z = looneyLumberjacks_CamSave[1].rot.z + t * (looneyLumberjacks_CamSave[0].rot.z - looneyLumberjacks_CamSave[1].rot.z);
        CZoom = looneyLumberjacks_CamSave[1].zoom + t * (looneyLumberjacks_CamSave[0].zoom - looneyLumberjacks_CamSave[1].zoom);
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
        if (looneyLumberjacks_CamTimeLeft > 0) {
            looneyLumberjacks_CamTimeLeft--;
        } else {
            looneyLumberjacks_CamTimeLeft++;
        }
    }
    looneyLumberjacks_CamMovedF = 1;
    looneyLumberjacks_CameraApply(0);
}

// Keeps the current camera values, wrapped to 0..360.
void looneyLumberjacks_CameraSave(s32 i) {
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
    looneyLumberjacks_CamSave[i].center.x = Center.x;
    looneyLumberjacks_CamSave[i].center.y = Center.y;
    looneyLumberjacks_CamSave[i].center.z = Center.z;
    looneyLumberjacks_CamSave[i].rot.x = CRot.x;
    looneyLumberjacks_CamSave[i].rot.y = CRot.y;
    looneyLumberjacks_CamSave[i].rot.z = CRot.z;
    looneyLumberjacks_CamSave[i].zoom = CZoom;
    looneyLumberjacks_CamSave[i].unk1C = looneyLumberjacks_CamSave[i].unk20 = 0.0f;
}

// Starts a camera move to a goal.
void looneyLumberjacks_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        looneyLumberjacks_CamTimeLeft = time - 1;
        looneyLumberjacks_CamTime = time;
        if (x != 65535.0f) {
            looneyLumberjacks_CamSave[0].center.x = x;
        } else {
            looneyLumberjacks_CamSave[0].center.x = Center.x;
        }
        if (y != 65535.0f) {
            looneyLumberjacks_CamSave[0].center.y = y;
        } else {
            looneyLumberjacks_CamSave[0].center.y = Center.y;
        }
        if (z != 65535.0f) {
            looneyLumberjacks_CamSave[0].center.z = z;
        } else {
            looneyLumberjacks_CamSave[0].center.z = Center.z;
        }
        if (rx != 65535.0f) {
            looneyLumberjacks_CamSave[0].rot.x = rx;
        } else {
            looneyLumberjacks_CamSave[0].rot.x = CRot.x;
        }
        if (ry != 65535.0f) {
            looneyLumberjacks_CamSave[0].rot.y = ry;
        } else {
            looneyLumberjacks_CamSave[0].rot.y = CRot.y;
        }
        if (rz != 65535.0f) {
            looneyLumberjacks_CamSave[0].rot.z = rz;
        } else {
            looneyLumberjacks_CamSave[0].rot.z = CRot.z;
        }
        if (zoom != 65535.0f) {
            looneyLumberjacks_CamSave[0].zoom = zoom;
        } else {
            looneyLumberjacks_CamSave[0].zoom = CZoom;
        }
        looneyLumberjacks_CameraSave(1);
    }
}

// Works out eye and target from centre, rotation and zoom.
void looneyLumberjacks_CameraApply(s32 camIndex) {
    HuCamera *camera = &gCameraList[camIndex];
    f32 rx = CRot.x;
    f32 ry = CRot.y;

    camera->pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
    camera->pos.y = Center.y + -sindf(rx) * CZoom;
    camera->pos.z = Center.z + cosdf(ry) * cosdf(rx) * CZoom;
    camera->at.x = Center.x;
    camera->at.y = Center.y;
    camera->at.z = Center.z;
    camera->up.x = sindf(ry) * sindf(rx);
    camera->up.y = cosdf(rx);
    camera->up.z = cosdf(ry) * sindf(rx);
}

/* prepare the picture on the screen (the original passes the scale as the y and z of the center) */
void looneyLumberjacks_ViewInit(void) {
    looneyLumberjacks_ViewScale = looneyLumberjacks_ViewScaleGoal = 1.0f;
    looneyLumberjacks_ViewTimeLeft = looneyLumberjacks_ViewTime = looneyLumberjacks_ViewMovedF = 0;
    looneyLumberjacks_ViewSave(0);
    looneyLumberjacks_ViewSave(1);
    ViewportSet(0, looneyLumberjacks_View[0].scale.x, looneyLumberjacks_View[0].scale.y, looneyLumberjacks_View[0].scale.z, looneyLumberjacks_View[0].center.x, looneyLumberjacks_View[0].scale.y, looneyLumberjacks_View[0].scale.z);
    omAddObj(0x1E, 0, 0, -1, looneyLumberjacks_ViewMain);
}

/* move the picture with the controller, for tests */
void looneyLumberjacks_ViewDebug(void) {
    f32 scale;
    f32 x;
    f32 y;

    switch (looneyLumberjacks_ViewDebugMode) {
        case 1:
            scale = looneyLumberjacks_ViewScale;
            x = looneyLumberjacks_View[0].center.x;
            y = looneyLumberjacks_View[0].center.y;
            if (HuPadBtn[0] & R_JPAD) {
                x += 2.0;
            }
            if (HuPadBtn[0] & L_JPAD) {
                x -= 2.0;
            }
            if (HuPadBtn[0] & U_JPAD) {
                y += 2.0;
            }
            if (HuPadBtn[0] & D_JPAD) {
                y -= 2.0;
            }
            if (HuPadBtn[0] & L_CBUTTONS) {
                scale += 0.01;
            }
            if (HuPadBtn[0] & R_CBUTTONS) {
                scale -= 0.01;
            }
            looneyLumberjacks_ViewMoveTo(scale, x, y, 0.0f, 1);
            sprintf(omDbgStrBuf, "VIEW X>%3.3f, Y>%3.3f Z>%3.3f ", looneyLumberjacks_View[0].center.x, looneyLumberjacks_View[0].center.y, looneyLumberjacks_View[0].center.z);
            DrawDebugText(10, 120, omDbgStrBuf);
            sprintf(omDbgStrBuf, "VIEW SCL>%3.3f ", looneyLumberjacks_ViewScale);
            DrawDebugText(10, 128, omDbgStrBuf);
            break;
        case 2:
            looneyLumberjacks_ViewDebugMode = 0;
            break;
    }
    if (HuPadBtnDown[0] & Z_TRIG) {
        if (++looneyLumberjacks_ViewDebugMode >= 3) {
            looneyLumberjacks_ViewDebugMode = 0;
        }
    }
}

/* move the picture on the screen */
void looneyLumberjacks_ViewMain(omObjData *obj) {
    f32 scale;
    f32 x;
    f32 y;
    f32 z;
    f32 rate;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;

    if (looneyLumberjacks_ViewTime <= 0) {
        scale = looneyLumberjacks_ViewScale;
        x = looneyLumberjacks_View[0].center.x;
        y = looneyLumberjacks_View[0].center.y;
        z = looneyLumberjacks_View[0].center.z;
        looneyLumberjacks_ViewMovedF = 0;
    } else {
        if (looneyLumberjacks_ViewTimeLeft == 0) {
            scale = looneyLumberjacks_ViewScale = looneyLumberjacks_ViewScaleGoal;
            x = looneyLumberjacks_View[0].center.x = looneyLumberjacks_View[1].center.x;
            y = looneyLumberjacks_View[0].center.y = looneyLumberjacks_View[1].center.y;
            z = looneyLumberjacks_View[0].center.z = looneyLumberjacks_View[1].center.z;
            looneyLumberjacks_ViewTime = 0;
        } else {
            rate = 1.0 - looneyLumberjacks_ViewTimeLeft / (f32)looneyLumberjacks_ViewTime;
            scale = looneyLumberjacks_ViewScale + rate * (looneyLumberjacks_ViewScaleGoal - looneyLumberjacks_ViewScale);
            x = looneyLumberjacks_View[0].center.x + rate * (looneyLumberjacks_View[1].center.x - looneyLumberjacks_View[0].center.x);
            y = looneyLumberjacks_View[0].center.y + rate * (looneyLumberjacks_View[1].center.y - looneyLumberjacks_View[0].center.y);
            z = looneyLumberjacks_View[0].center.z + rate * (looneyLumberjacks_View[1].center.z - looneyLumberjacks_View[0].center.z);
            if (looneyLumberjacks_ViewTimeLeft > 0) {
                looneyLumberjacks_ViewTimeLeft--;
            } else {
                looneyLumberjacks_ViewTimeLeft++;
            }
        }
        looneyLumberjacks_ViewMovedF = 1;
    }
    scaleX = scale * looneyLumberjacks_View[1].scale.x;
    scaleY = scale * looneyLumberjacks_View[1].scale.y;
    scaleZ = looneyLumberjacks_View[1].scale.z;
    ViewportSet(0, scaleX, scaleY, scaleZ, x, y, z);
    gCameraList->viewports[Hu3DBufNo].vp.vscale[0] = scaleX;
    gCameraList->viewports[Hu3DBufNo].vp.vscale[1] = scaleY;
    gCameraList->viewports[Hu3DBufNo].vp.vscale[2] = scaleZ;
    gCameraList->viewports[Hu3DBufNo].vp.vtrans[0] = x;
    gCameraList->viewports[Hu3DBufNo].vp.vtrans[1] = y;
    gCameraList->viewports[Hu3DBufNo].vp.vtrans[2] = z;
}

/* move the picture to a goal */
void looneyLumberjacks_ViewMoveTo(f32 scale, f32 x, f32 y, f32 z, s32 time) {
    looneyLumberjacks_ViewTimeLeft = time - 1;
    looneyLumberjacks_ViewTime = time;
    looneyLumberjacks_ViewSave(0);
    looneyLumberjacks_ViewScaleGoal = scale;
    looneyLumberjacks_View[1].center.x = x;
    looneyLumberjacks_View[1].center.y = y;
    looneyLumberjacks_View[1].center.z = z;
}

/* save the size and position of the picture */
void looneyLumberjacks_ViewSave(s32 no) {
    looneyLumberjacks_View[no].scale.x = HuViewportScaleTbl[0].x;
    looneyLumberjacks_View[no].scale.y = HuViewportScaleTbl[0].y;
    looneyLumberjacks_View[no].scale.z = HuViewportScaleTbl[0].z;
    looneyLumberjacks_View[no].center.x = HuViewportTransTbl[0].x;
    looneyLumberjacks_View[no].center.y = HuViewportTransTbl[0].y;
    looneyLumberjacks_View[no].center.z = HuViewportTransTbl[0].z;
}

/* create the picture in the background */
void looneyLumberjacks_BackgroundCreate(void) {
    omObjData *obj;
    s32 group;

    obj = omAddObj(0x20, 0, 0, -1, looneyLumberjacks_BackgroundMain);
    looneyLumberjacks_Anims[5] = looneyLumberjacks_SprAnimLoad(0x450009);
    group = SprCreate(1, 0);
    SprAnimSet(group, 0, looneyLumberjacks_Anims[5], 0);
    SprAttrSet(group, 0, HUSPR_ATTR_BACK);
    SprScaleSet(group, 0, 1.0f, 1.0f);
    SprPrioSet(group, 0, 0xFFFF);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_STOP);
    SprPosSet(group, 0, 160, 120);
    SprAnimGet(looneyLumberjacks_Anims[5]);
    looneyLumberjacks_BackgroundScale = 3.62f;
    obj->work[0] = group;
}

// Keeps the background picture in place.
void looneyLumberjacks_BackgroundMain(omObjData *obj) {
    HuSprRes *anim;
    s16 group;

    group = obj->work[0];
    anim = SprAnimGet(looneyLumberjacks_Anims[5]);
    if (looneyLumberjacks_BackgroundWait == 0) {
        if (looneyLumberjacks_CamMovedF != 0 || looneyLumberjacks_ViewMovedF != 0) {
            if (looneyLumberjacks_BackgroundFirstF != 0) {
                SprAttrSet(group, 0, 0x800038);
                looneyLumberjacks_BackgroundFirstF = 0;
            }
        }
        SprScaleSet(group, 0, looneyLumberjacks_BackgroundScale, looneyLumberjacks_BackgroundScale);
        SprPosPerspectiveSet(group, 0, 0, 0.0f, 0.0f, 0.0f);
        anim->images->centerY = 170;
    } else {
        looneyLumberjacks_BackgroundWait--;
    }
}

/* create the two pairs and their players */
void looneyLumberjacks_PairCreate(void) {
    s32 order[PLAYER_NUM];
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    s32 unused[2];
    LumberPair *pair;
    LumberPlayer *player;
    omObjData *obj;
    s32 num0;
    s32 num1;
    s32 num2;
    s32 num3;
    s32 i;
    s32 j;

    pair = looneyLumberjacks_Pairs;
    looneyLumberjacks_Anims[1] = looneyLumberjacks_SprAnimLoad(0x45000B);
    looneyLumberjacks_Anims[2] = looneyLumberjacks_SprAnimLoad(0x45000C);
    num0 = num1 = num2 = num3 = 0;
    order[0] = order[1] = order[2] = order[3] = 0;
    for (i = 0; i < PLAYER_NUM; i++) {
        switch (gPlayers[i].group) {
            case 0:
                order[0] = i;
                num0++;
                break;
            case 1:
                order[1] = i;
                num1++;
                break;
            case 2:
                order[2] = i;
                num2++;
                break;
            default:
                order[3] = i;
                num3++;
                break;
        }
        if (num0 >= 2 || num1 >= 2 || num2 >= 2 || num3 >= 2) {
            i = rand8() & 3;
            for (j = 0; j < PLAYER_NUM; j++) {
                order[j] = looneyLumberjacks_PlayerOrderTbl[i][j];
            }
            break;
        }
    }
    for (i = 0; i < PAIR_NUM; i++, pair++) {
        obj = omAddObj(i + 8, 6, 0, -1, looneyLumberjacks_PairMain);
        looneyLumberjacks_WorkSet(obj, pair);
        obj->model[0] = ModelRead(looneyLumberjacks_SawFile[i] | 0x450000, 0xB9);
        Hu3DModelPosSet(obj->model[0], looneyLumberjacks_SawPos[i].x, looneyLumberjacks_SawPos[i].y, looneyLumberjacks_SawPos[i].z);
        Hu3DModelRotSet(obj->model[0], looneyLumberjacks_SawRot[i].x, looneyLumberjacks_SawRot[i].y, looneyLumberjacks_SawRot[i].z);
        HmfModelData[obj->model[0]].motionSpeed = 0.0f;
        if (i == 0) {
            obj->trans.x = looneyLumberjacks_SawPos[i].x + 85.0;
            obj->trans.y = looneyLumberjacks_SawPos[i].y;
            obj->trans.z = looneyLumberjacks_SawPos[i].z + 100.0 * 2.05;
        } else {
            obj->trans.x = looneyLumberjacks_SawPos[i].x + 200.0;
            obj->trans.y = looneyLumberjacks_SawPos[i].y;
            obj->trans.z = looneyLumberjacks_SawPos[i].z + 100.0;
        }
        obj->rot.x = looneyLumberjacks_SawRot[i].x;
        obj->rot.z = looneyLumberjacks_SawRot[i].z;
        obj->rot.y = looneyLumberjacks_SawRot[i].y - 90.0;
        pair->no = i;
        pair->unk0A = 0;
        pair->time = 0;
        pair->unk1C = looneyLumberjacks_PairStart1C[i];
        pair->dir = looneyLumberjacks_PairStartDir[i];
        pair->unk20 = 0;
        pair->stroke = 0;
        pair->state = 0;
        pair->cut = 0.0f;
        pair->frame = looneyLumberjacks_PairStartFrame[i];
        pair->speed = 0.0f;
        pair->lastDir = looneyLumberjacks_PairStartDir[i];
        pair->lastSpeed = 0.0f;
        pair->comFlags = 0;
        pair->comDir = looneyLumberjacks_PairStartDir[i];
        pair->tree = looneyLumberjacks_TreeUse(&looneyLumberjacks_SawPos[i], &looneyLumberjacks_SawRot[i], 300.0f);
        pair->group = SprCreate(2, 0);
        for (j = 0; j < 2; j++) {
            pair->playerNo[j] = order[i * 2 + j];
            pair->character[j] = gPlayers[pair->playerNo[j]].character;
            pair->port[j] = gPlayers[pair->playerNo[j]].port;
            if (gPlayers[pair->playerNo[j]].flags & PLAYER_IS_CPU) {
                pair->comFlags |= 1 << j;
                pair->comLevel += gPlayers[pair->playerNo[j]].cpu_difficulty;
            }
            SprAnimSet(pair->group, j, looneyLumberjacks_Anims[1], 0);
            SprAttrSet(pair->group, j, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
            SprScaleSet(pair->group, j, 1.0f, 1.0f);
            SprPrioSet(pair->group, j, 0xFFFF);
            HuSprAnmModeSet(pair->group, j, HUSPR_ANM_STOP);
            SprPosSet(pair->group, j, looneyLumberjacks_ButtonPicPos[i][j].x, looneyLumberjacks_ButtonPicPos[i][j].y);
            pair->player[j] = MgPlayerObjs[MgPlayerNum++] = omAddObj(i * 2 + j + 16, 10, 60, -1, looneyLumberjacks_PlayerInit);
            player = &looneyLumberjacks_Players[pair->playerNo[j]];
            looneyLumberjacks_WorkSet(pair->player[j], player);
            player->playerNo = pair->playerNo[j];
            player->no = i * 2 + j;
            player->pairNo = i;
            player->character = pair->character[j];
        }
        pair->missCount[0] = pair->missCount[1] = 0;
        if (pair->comFlags == 3) {
            pair->comLevel /= 2;
            if (pair->comLevel >= 4) {
                pair->comLevel = 3;
            }
            if (pair->comLevel < 0) {
                pair->comLevel = 0;
            }
            pair->comMissPlayer = rand8() & 1;
            pair->comMissTime = looneyLumberjacks_ComMissTime[pair->comLevel][rand8() & 3];
            pair->comGoodTime = looneyLumberjacks_ComGoodTime[pair->comLevel][rand8() & 3];
            pair->comWaitTime = looneyLumberjacks_ComWaitTime[pair->comLevel][rand8() & 3];
        }
    }
}

/* move the saw of a pair with the buttons of both players */
// NO-EFFECT-REVIEW: the empty "do { } while (0)" does nothing. The ROM starts a new block at that place. What stood there is not known.
void looneyLumberjacks_PairMain(omObjData *obj) {
    HmfModel *model[2];
    s16 key[2];
    Vec pos;
    LumberPair *pair;
    LumberPlayer *player;
    f32 rate;
    f32 x;
    f32 y;
    s16 missNo;
    s16 dir;
    s16 seNo;
    s16 i;

    pair = (LumberPair *)looneyLumberjacks_WorkGet(obj);
    if (pair == NULL) {
        return;
    }
    model[0] = &HmfModelData[pair->player[0]->model[0]];
    model[1] = &HmfModelData[pair->player[1]->model[0]];
    switch (looneyLumberjacks_phase) {
        case PHASE_FADE_IN:
            pair->stroke = 0;
            if (looneyLumberjacks_PairSide[pair->no] > 0.0) {
                pair->frame = 0.0f;
            } else {
                pair->frame = looneyLumberjacks_SawFrameMax;
            }
            break;
        case PHASE_START:
            pair->stroke = 0;
            if (looneyLumberjacks_PairSide[pair->no] > 0.0) {
                pair->frame = 0.0f;
            } else {
                pair->frame = looneyLumberjacks_SawFrameMax;
            }
            break;
        case PHASE_PLAY:
            if (looneyLumberjacks_SawFrameMax < 1.0) {
                looneyLumberjacks_SawFrameMax = 1.0f;
            } else if (pair->stroke >= looneyLumberjacks_SawFrameMax) {
                pair->stroke = looneyLumberjacks_SawFrameMax;
            }
            rate = 1.0 / looneyLumberjacks_SawFrameMax;
            looneyLumberjacks_ComMain(obj);
            missNo = -1;
            for (i = 0; i < 2; i++) {
                u16 *pad;

                key[i] = 0;
                pad = HuPadBtn;
                do { } while (0); // no effect: the ROM starts a new block here, the original code is unknown
                if (looneyLumberjacks_ButtonMask[0][i] & pad[pair->port[i]]) {
                    key[i] = -1;
                } else if (looneyLumberjacks_ButtonMask[1][i] & pad[pair->port[i]]) {
                    key[i] = 1;
                }
            }
            if (key[0] == -1 && key[1] == key[0]) {
                pair->speed = -2.0f;
                pair->dir = 0;
                pair->missCount[0] = pair->missCount[1] = 0;
            } else if (key[0] == 1 && key[1] == key[0]) {
                pair->speed = 2.0f;
                pair->dir = 1;
                pair->missCount[0] = pair->missCount[1] = 0;
            }
            if (pair->dir == 1 && (key[0] == -1 || key[1] == -1)) {
                pair->speed = 0.0f;
                for (i = 0; i < 2; i++) {
                    if (key[i] == -1) {
                        missNo = i;
                        pair->missCount[i]++;
                    }
                }
            }
            if (pair->dir == 0 && (key[0] == 1 || key[1] == 1)) {
                pair->speed = 0.0f;
                for (i = 0; i < 2; i++) {
                    if (key[i] == 1) {
                        missNo = i;
                        pair->missCount[i]++;
                    }
                }
            }
            pair->frame += pair->speed;
            if ((pair->frame > 0.0 && pair->speed < 0.0) || (pair->frame < looneyLumberjacks_SawFrameMax && pair->speed > 0.0)) {
                pair->stroke += fabs(pair->speed);
                if (pair->lastSpeed == 0.0) {
                    looneyLumberjacks_ChipThrow(obj);
                    if (pair->no == 0) {
                        HuAudFXPlayPlayerChecked(0x2EA, pair->playerNo[0]);
                    } else {
                        HuAudFXPlayPlayerChecked(0x2EB, pair->playerNo[0]);
                    }
                    HuAudFXPlayPlayerChecked(0x2ED, pair->playerNo[1]);
                }
            }
            if (pair->frame >= looneyLumberjacks_SawFrameMax) {
                pair->frame = looneyLumberjacks_SawFrameMax;
                pair->dir = pair->comDir = 0;
                if (pair->speed > 0.0 && pair->comWaitTime == 0) {
                    pair->comWaitTime = looneyLumberjacks_ComWaitTime[pair->comLevel][rand8() & 3];
                }
                pair->speed = 0.0f;
            } else if (pair->frame <= 0.0) {
                pair->frame = 0.0f;
                pair->dir = pair->comDir = 1;
                if (pair->speed < 0.0 && pair->comWaitTime == 0) {
                    pair->comWaitTime = looneyLumberjacks_ComWaitTime[pair->comLevel][rand8() & 3];
                }
                pair->speed = 0.0f;
            }
            if (pair->dir != pair->lastDir) {
                pair->state = looneyLumberjacks_TreeCut(pair->tree, rate * pair->stroke);
                pair->cut = looneyLumberjacks_TreeCutRateGet(pair->tree);
                pair->stroke = 0;
            }
            pair->lastSpeed = pair->speed;
            pair->lastDir = pair->dir;
            dir = pair->dir;
            if (pair->speed > 0.0) {
                dir = 1;
            } else if (pair->speed < 0.0) {
                dir = 0;
            }
            pair->time++;
            for (i = 0; i < 2; i++) {
                x = rate * pair->frame * 10.0;
                y = -(looneyLumberjacks_PairSide[pair->no] * (rate * pair->frame * 5.0));
                SprAttrReset(pair->group, i, HUSPR_ATTR_DISPOFF);
                if ((pair->time & 0x1E) == 0 && pair->state >= 5) {
                    player = (LumberPlayer *)looneyLumberjacks_WorkGet(pair->player[i]);
                    pos.x = pair->player[i]->trans.x + player->headPos.x;
                    pos.y = pair->player[i]->trans.y + 100.0;
                    pos.z = pair->player[i]->trans.z + player->headPos.z;
                    HuSprAnmSpeedSet(looneyLumberjacks_Dusts[(s16)looneyLumberjacks_DustStart(3, &pos, 0)].group, 0, 2.0f);
                }
                if (missNo != i) {
                    SprAnimSet(pair->group, i, looneyLumberjacks_Anims[looneyLumberjacks_ButtonAnimOk], 0);
                    SprBankSet(pair->group, i, looneyLumberjacks_ButtonBankTbl[pair->no * 2 + i][dir]);
                } else {
                    SprAnimSet(pair->group, i, looneyLumberjacks_Anims[looneyLumberjacks_ButtonAnimMiss], 0);
                    SprBankSet(pair->group, i, looneyLumberjacks_ButtonBankTbl[pair->no * 2 + i][dir ^ 1]);
                }
                if (missNo != -1) {
                    y += (pair->time & 1) * 3;
                }
                SprPosSet(pair->group, i, looneyLumberjacks_ButtonPicPos[pair->no][i].x + x, looneyLumberjacks_ButtonPicPos[pair->no][i].y + y);
            }
            if (pair->state >= 6 || pair->cut >= 1.0) {
                looneyLumberjacks_WinPair |= 1 << pair->no;
                seNo = HuAudFXPlay(0x2EC);
                if (seNo >= 0) {
                    HuAudFXPanSet(seNo, looneyLumberjacks_PairSePan[pair->no]);
                }
            }
            if (pair->no == 1 && looneyLumberjacks_WinPair != WIN_NONE) {
                if (looneyLumberjacks_WinPair == WIN_BOTH) {
                    looneyLumberjacks_WinPair = 1 << (rand8() & 1);
                }
                looneyLumberjacks_phase = PHASE_FINISH;
            }
            break;
        case PHASE_FINISH:
        case PHASE_RESULT:
        case 5:
        case PHASE_RESULT_WAIT:
        case PHASE_FADE_OUT:
        case 8:
            break;
    }
    if (looneyLumberjacks_phase >= PHASE_FINISH && pair->state >= 0 && looneyLumberjacks_CoasterF == 0) {
        pair->state = PAIR_SAW_CENTER;
    }
    if (looneyLumberjacks_phase >= PHASE_FINISH) {
        for (i = 0; i < 2; i++) {
            SprAttrSet(pair->group, i, HUSPR_ATTR_DISPOFF);
        }
    }
    looneyLumberjacks_SawMove(obj);
}

/* press the buttons of the computer players */
void looneyLumberjacks_ComMain(omObjData *obj) {
    s32 order[2];
    LumberPair *pair;
    s32 missNo;
    s32 wait;
    s32 no;
    s32 i;

    pair = (LumberPair *)looneyLumberjacks_WorkGet(obj);
    if (pair == NULL || pair->comFlags <= 0) {
        return;
    }
    switch (pair->comFlags) {
        case 0:
        case 1:
        case 2:
            if (pair->comFlags == 1) {
                order[0] = 0;
                order[1] = 1;
            } else {
                order[0] = 1;
                order[1] = 0;
            }
            for (i = 0; i < 2; i++) {
                no = order[i];
                if (gPlayers[pair->playerNo[no]].flags & PLAYER_IS_CPU) {
                    HuPadBtn[pair->port[no]] = 0;
                    HuPadBtn[pair->port[no]] |= looneyLumberjacks_ButtonMask[pair->comDir][no];
                } else {
                    pair->comDir = pair->dir;
                    if (pair->stroke <= 0.0 || pair->stroke >= looneyLumberjacks_SawFrameMax) {
                        continue;
                    }
                    if (HuPadBtn[pair->port[no]] & A_BUTTON) {
                        if (HuPadBtn[pair->port[no]] & B_BUTTON) {
                            continue;
                        }
                    } else if (!(HuPadBtn[pair->port[no]] & B_BUTTON)) {
                        continue;
                    }
                    if (HuPadBtn[pair->port[no]] & looneyLumberjacks_ButtonMask[pair->dir][no]) {
                        pair->comDir = pair->dir;
                    } else {
                        pair->comDir = pair->dir ^ 1;
                    }
                }
            }
            break;
        case 3:
            missNo = -1;
            wait = 0;
            if (pair->comWaitTime != 0 && pair->comLevel < 3) {
                pair->comWaitTime--;
                wait = 1;
            } else if (pair->comGoodTime != 0) {
                pair->comGoodTime--;
            } else if (pair->comMissTime != 0) {
                missNo = pair->comMissPlayer;
                pair->comMissTime--;
            } else {
                pair->comMissPlayer = rand8() & 2; // Bug in the original? With 2 nobody makes the mistake
                pair->comMissTime = looneyLumberjacks_ComMissTime[pair->comLevel][rand8() & 3];
                pair->comGoodTime = looneyLumberjacks_ComGoodTime[pair->comLevel][rand8() & 3];
            }
            for (no = 0; no < 2; no++) {
                HuPadBtn[pair->port[no]] = 0;
                if (wait != 0) {
                    HuPadBtn[pair->port[no]] = 0;
                } else if (missNo == no) {
                    HuPadBtn[pair->port[no]] |= looneyLumberjacks_ButtonMask[pair->dir][no ^ 1];
                } else {
                    HuPadBtn[pair->port[no]] |= looneyLumberjacks_ButtonMask[pair->dir][no];
                }
            }
    }
}

/* move the saw and the arms of its two players */
void looneyLumberjacks_SawMove(omObjData *obj) {
    HmfModel *model[2];
    LumberPair *pair;
    LumberPlayer *player;
    HmfModel *saw;
    f32 goalFrame;
    f32 goalCut;
    f32 rate;
    s32 motionA;
    s32 motionB;
    s32 no;
    s32 i;

    pair = (LumberPair *)looneyLumberjacks_WorkGet(obj);
    if (pair == NULL || pair->player[0]->model[0] < 0 || pair->player[1]->model[0] < 0) {
        return;
    }
    model[0] = &HmfModelData[pair->player[0]->model[0]];
    model[1] = &HmfModelData[pair->player[1]->model[0]];
    saw = &HmfModelData[obj->model[0]];
    if (looneyLumberjacks_SawFrameMax < 1.0f) {
        looneyLumberjacks_SawFrameMax = 1.0f;
    }
    model[0]->motionSpeed = 0.0f;
    model[1]->motionSpeed = 0.0f;
    switch (pair->state) {
        case PAIR_SAW_CENTER:
            no = pair->cut * 4.0f + 0.5f;
            if (no < 0) {
                no = 0;
            } else if (no >= 5) {
                no = 4;
            }
            goalCut = (f32)no * 0.25;
            goalFrame = looneyLumberjacks_SawFrameMax * 0.5;
            if (pair->frame == goalFrame && pair->cut == goalCut) {
                pair->state = PAIR_STAND_UP;
                pair->unk0A = 0;
                break;
            }
            pair->frame += looneyLumberjacks_ValueStep(goalFrame, pair->frame, 2.0f);
            pair->cut += looneyLumberjacks_ValueStep(goalCut, pair->cut, 0.1f);
            obj->trans.y = saw->pos.y = -(pair->cut * 80.0);
            if (looneyLumberjacks_PairSide[1] > 0.0) {
                saw->motionTime = pair->frame;
            } else {
                saw->motionTime = looneyLumberjacks_SawFrameMax - pair->frame;
            }
            if (pair->cut < 0.0) {
                pair->cut = 0.0f;
            }
            if (pair->cut > 1.0) {
                pair->cut = 1.0f;
            }
            no = pair->cut * 4.0f + 1.0f;
            rate = pair->cut * 4.0f - (no - 1);
            motionA = looneyLumberjacks_SawPoseTbl[no - 1];
            motionB = looneyLumberjacks_SawPoseTbl[no];
            for (i = 0; i < 2; i++) {
                if (looneyLumberjacks_PairSide[i] > 0.0) {
                    looneyLumberjacks_PoseSet(pair->player[i], motionA, motionB, rate, pair->frame);
                } else {
                    looneyLumberjacks_PoseSet(pair->player[i], motionA, motionB, rate, looneyLumberjacks_SawFrameMax - pair->frame);
                }
            }
            break;
        case PAIR_STAND_UP:
            no = pair->cut * 4.0f;
            if (no < 0) {
                no = 0;
            } else if (no >= 5) {
                no = 4;
            }
            for (i = 0; i < 2; i++) {
                looneyLumberjacks_PoseSet(pair->player[i], looneyLumberjacks_SawPoseTbl[no], -1, 0.0f, 0.0f);
                if (looneyLumberjacks_PairSide[i] > 0.0) {
                    model[i]->motionTime = pair->frame;
                } else {
                    model[i]->motionTime = looneyLumberjacks_SawFrameMax - pair->frame;
                }
                if (looneyLumberjacks_CoasterF == 0 && looneyLumberjacks_WinPair == 1 << pair->no) {
                    Hu3DMotionShiftSet(pair->player[i]->model[0], Hu3DModelMotionGet(pair->player[i]->motion[8]), 0, 30, 0);
                } else {
                    Hu3DMotionShiftSet(pair->player[i]->model[0], Hu3DModelMotionGet(pair->player[i]->motion[7]), 0, 30, 0);
                }
            }
            if (looneyLumberjacks_CoasterF == 0 && looneyLumberjacks_WinPair == 1 << pair->no) {
                pair->state = PAIR_WON;
            } else {
                pair->state = PAIR_LOST;
            }
            break;
        case PAIR_LOST:
            for (i = 0; i < 2; i++) {
                model[i]->motionSpeed = 1.0f;
            }
            break;
        case PAIR_WON:
            for (i = 0; i < 2; i++) {
                model[i]->motionSpeed = 1.0f;
                player = (LumberPlayer *)looneyLumberjacks_WorkGet(pair->player[i]);
                if (player->state == 0) {
                    player->state = 1;
                }
            }
            break;
        case 0:
            obj->trans.y = saw->pos.y = 0.0f;
            if (looneyLumberjacks_PairSide[1] > 0.0) {
                saw->motionTime = pair->frame;
            } else {
                saw->motionTime = looneyLumberjacks_SawFrameMax - pair->frame;
            }
            rate = 0.0f;
            motionA = looneyLumberjacks_SawPoseTbl[0];
            motionB = looneyLumberjacks_SawPoseTbl[0];
            for (i = 0; i < 2; i++) {
                if (looneyLumberjacks_PairSide[i] > 0.0) {
                    looneyLumberjacks_PoseSet(pair->player[i], motionA, motionB, rate, pair->frame);
                } else {
                    looneyLumberjacks_PoseSet(pair->player[i], motionA, motionB, rate, looneyLumberjacks_SawFrameMax - pair->frame);
                }
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            obj->trans.y = saw->pos.y = -(pair->cut * 80.0);
            if (looneyLumberjacks_PairSide[1] > 0.0) {
                saw->motionTime = pair->frame;
            } else {
                saw->motionTime = looneyLumberjacks_SawFrameMax - pair->frame;
            }
            no = pair->cut * 4.0f + 1.0f;
            rate = pair->cut * 4.0f - (no - 1);
            motionA = looneyLumberjacks_SawPoseTbl[no - 1];
            motionB = looneyLumberjacks_SawPoseTbl[no];
            for (i = 0; i < 2; i++) {
                if (looneyLumberjacks_PairSide[i] > 0.0) {
                    looneyLumberjacks_PoseSet(pair->player[i], motionA, motionB, rate, pair->frame);
                } else {
                    looneyLumberjacks_PoseSet(pair->player[i], motionA, motionB, rate, looneyLumberjacks_SawFrameMax - pair->frame);
                }
            }
            break;
        default:
            obj->trans.y = saw->pos.y = -80.0f;
            if (looneyLumberjacks_PairSide[1] > 0.0) {
                saw->motionTime = pair->frame;
            } else {
                saw->motionTime = looneyLumberjacks_SawFrameMax - pair->frame;
            }
            for (i = 0; i < 2; i++) {
                looneyLumberjacks_PoseSet(pair->player[i], looneyLumberjacks_SawPoseEnd, -1, 0.0f, 0.0f);
                if (looneyLumberjacks_PairSide[i] > 0.0) {
                    model[i]->motionTime = pair->frame;
                } else {
                    model[i]->motionTime = looneyLumberjacks_SawFrameMax - pair->frame;
                }
            }
            break;
    }
}

// Prepares the shared player code.
void looneyLumberjacks_PlayerSetup(void) {
    MgShadowTypeSet(1);
    MgPhysicsInit();
}

/* create a player */
void looneyLumberjacks_PlayerInit(omObjData *obj) {
    LumberPlayer *player;
    u16 playerNo;
    u16 character;
    s32 dir;
    s32 file;
    s32 no;
    Vec *pos;
    Vec *rot;

    player = (LumberPlayer *)looneyLumberjacks_WorkGet(obj);
    playerNo = player->playerNo;
    looneyLumberjacks_PlayerNo = playerNo;
    looneyLumberjacks_PlayerPort = gPlayers[playerNo].port;
    if (gPlayers[playerNo].flags & PLAYER_IS_CPU) {
        looneyLumberjacks_PlayerComF = 1;
    } else {
        looneyLumberjacks_PlayerComF = 0;
    }
    character = gPlayers[playerNo].character;
    looneyLumberjacks_PlayerCharacter = character;
    if (gPlayers[playerNo].group == 0) {
        looneyLumberjacks_FirstPairPlayer = playerNo;
    }
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[2];
    MgPlayerCreate(obj, dir, file, playerNo, 0x6B9, 0x6A9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    obj->func = looneyLumberjacks_PlayerMain;
    ((MgPlayerData *)obj->data)->hitFunc = 0;
    MgPlayerMotionRegister(obj, 0, dir | 0xC0, 1, 999);
    MgPlayerMotionRegister(obj, 1, dir | 0xC1, 1, 999);
    MgPlayerMotionRegister(obj, 2, dir | 0xC2, 1, 999);
    MgPlayerMotionRegister(obj, 3, dir | 0xC3, 1, 999);
    MgPlayerMotionRegister(obj, 4, dir | 0xC4, 1, 999);
    no = rand8() % 1; // always 0, so the second motion is never used
    MgPlayerMotionRegister(obj, 5, dir | looneyLumberjacks_WinMotionTbl[no], 1, 999);
    looneyLumberjacks_EndMotions[playerNo].win = dir | looneyLumberjacks_WinMotionTbl[no];
    no = rand8() % 1;
    MgPlayerMotionRegister(obj, 6, dir | looneyLumberjacks_LoseMotionTbl[no], 1, 999);
    looneyLumberjacks_EndMotions[playerNo].lose = dir | looneyLumberjacks_LoseMotionTbl[no];
    MgPlayerMotionRegister(obj, 7, dir, 1, 0);
    MgPlayerMotionRegister(obj, 8, dir | 1, 1, 0);
    looneyLumberjacks_SawFrameMax = Hu3DModelMotionMaxTimeGet(obj->motion[0]);
    looneyLumberjacks_PoseInit(obj);
    player->state = 0;
    player->head = Hu3DModelObjGroupGet(obj->model[0], looneyLumberjacks_HeadName[character]);
    player->headOfs = looneyLumberjacks_HeadOfsTbl[character];
    player->headPos.x = player->headPos.y = player->headPos.z = 0.0f;
    pos = &looneyLumberjacks_PlayerPlace[player->no].pos;
    rot = &looneyLumberjacks_PlayerPlace[player->no].rot;
    MgObjTransSet(obj, pos->x, pos->y, pos->z);
    MgObjRotSet(obj, rot->x, rot->y, rot->z);
}

// Text that the tables of this overlay point to
const char looneyLumberjacks_Str_c005_000_bmerge1[] = "c005_000-bmerge1";
const char looneyLumberjacks_Str_Luigi1_atama_1[] = "Luigi1-atama_1";
const char looneyLumberjacks_Str_c003_000_head_1[] = "c003_000-head_1";
const char looneyLumberjacks_Str_C002_000b_bmerge10_1[] = "C002_000b-bmerge10_1";
const char looneyLumberjacks_Str_c001_000_atama_2[] = "c001_000-atama_2";
const char looneyLumberjacks_Str_atama_2[] = "atama_2";
void *memcpy(void *s1, const void *s2, unsigned int n);

// Runs a player.
void looneyLumberjacks_PlayerMain(omObjData *obj) {
    LumberPlayer *player;
    HmfModel *model;
    s32 motion;

    player = (LumberPlayer *)looneyLumberjacks_WorkGet(obj);
    model = &HmfModelData[obj->model[0]];
    if (player->state == 1) {
        obj->rot.y = looneyLumberjacks_AngleStep(0.0f, obj->rot.y, 10.0f);
        obj->trans.z += 5.0;
        if (obj->trans.z > 50.0) {
            obj->trans.z = 50.0f;
        }
        if (obj->trans.z >= 50.0 && obj->rot.y == 0.0) {
            MgPlayerMotionSet(obj, 7);
            player->state++;
        } else if (model->motionNo == Hu3DModelMotionGet(obj->motion[8]) && model->motionTime >= Hu3DModelMotionMaxTimeGet(obj->motion[8])) {
            model->motionTime = 0.0f;
        }
    } else {
        motion = looneyLumberjacks_PlayerMotionReq[player->playerNo];
        if (motion >= 0 && MgPlayerMotionSet(obj, motion) != 0) {
            looneyLumberjacks_PlayerMotionReq[player->playerNo] = -1;
        }
        if (looneyLumberjacks_phase >= 5 && looneyLumberjacks_CoasterF == 0) {
            obj->rot.y = looneyLumberjacks_AngleStep(0.0f, obj->rot.y, 10.0f);
        }
    }
    looneyLumberjacks_PoseMain(obj);
    looneyLumberjacks_PlayerShadow(obj);
    MgPlayerMotionUpdate(obj);
}

/* put the shadow under the head of a player */
void looneyLumberjacks_PlayerShadow(omObjData *obj) {
    LumberPlayer *player;
    HmfModel *model;
    HmfModel *shadow;
    f32 (*mtx)[4];
    f32 x;
    f32 z;

    player = (LumberPlayer *)looneyLumberjacks_WorkGet(obj);
    model = &HmfModelData[obj->model[0]];
    shadow = &HmfModelData[obj->model[1]];
    if (looneyLumberjacks_phase >= PHASE_FINISH && looneyLumberjacks_CoasterF == 0) {
        player->headOfs += looneyLumberjacks_ValueStep(0.0f, player->headOfs, 0.1f);
    }
    mtx = shadow->mtx;
    if (player->head != NULL) {
        x = player->head->pos.x * 0.6;
        z = player->head->pos.z * 0.6 + player->headOfs;
        shadow->pos.x = model->pos.x;
        shadow->pos.z = model->pos.z;
        HuMtxIdentF(mtx);
        Hu3DMtxRotApply(mtx, 0.0f, model->rot.y, 0.0f);
        Hu3DMtxTransApply(mtx, x, 0.0f, z);
        player->headPos.x = shadow->mtx[3][0];
        player->headPos.y = shadow->mtx[3][1];
        player->headPos.z = shadow->mtx[3][2];
    }
}

/* create the two trees */
void looneyLumberjacks_TreeCreate(void) {
    LumberTree *tree;
    s32 i;

    tree = looneyLumberjacks_Trees;
    for (i = 0; i < PAIR_NUM; i++, tree++) {
        tree->obj = omAddObj(i + 2, 8, 0, -1, looneyLumberjacks_TreeMain);
        looneyLumberjacks_WorkSet(tree->obj, tree);
        tree->no = i;
        tree->used = 0;
        tree->step = 0;
        tree->time = 0;
        tree->angle = 0.0f;
        tree->speed = 0.0f;
        tree->power = tree->maxPower = 0.0f;
    }
}

/* show the cut of a tree and let it fall */
void looneyLumberjacks_TreeMain(omObjData *obj) {
    Vec pos;
    LumberTree *tree;
    HmfModel *log;
    f32 rate;
    s32 i;

    tree = (LumberTree *)looneyLumberjacks_WorkGet(obj);
    if (tree == NULL || tree->used == 0) {
        return;
    }
    for (i = 1; i < 6; i++) {
        log = &HmfModelData[obj->model[i]];
        if (tree->step >= i && !(log->attr & 4)) {
            Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    if (tree->step >= 6 || tree->power <= 0.0) {
        log = &HmfModelData[obj->model[6]];
        if (log->pos.y > 40.0) {
            tree->angle += 10.0;
            log->pos.y -= 10.0;
            log->pos.x += sindf(obj->rot.y) * 80.0 * 0.5 * 0.1;
            log->pos.z += cosdf(obj->rot.y) * 80.0 * 0.5 * 0.1;
        } else {
            if (tree->time == 0) {
                pos.x = log->pos.x;
                pos.y = log->pos.y;
                pos.z = log->pos.z + 100.0;
                looneyLumberjacks_DustTreeFall(&pos, 0);
                omVibrate(looneyLumberjacks_Pairs[tree->no].playerNo[0], 10, 0, 10);
                omVibrate(looneyLumberjacks_Pairs[tree->no].playerNo[1], 10, 0, 10);
            }
            log->pos.y = 40.0f;
            if (tree->time >= 3 && tree->angle < 90.0) {
                tree->speed += 1.0;
                tree->angle += tree->speed;
                rate = tree->speed * 0.01;
                log->pos.x += sindf(obj->rot.y) * 80.0 * 0.5 * rate;
                log->pos.z += cosdf(obj->rot.y) * 80.0 * 0.5 * rate;
                if (tree->angle >= 90.0) {
                    tree->angle = 90.0f;
                    pos.x = log->pos.x;
                    pos.y = log->pos.y;
                    pos.z = log->pos.z + 100.0;
                    looneyLumberjacks_DustTreeFall(&pos, 1);
                }
            }
            tree->time++;
        }
        HuMtxIdentF(log->mtx);
        Hu3DMtxRotApply(log->mtx, tree->angle, 0.0f, 0.0f);
    }
}

/* use a free tree; returns NULL if there is none */
LumberTree *looneyLumberjacks_TreeUse(Vec *pos, Vec *rot, f32 power) {
    LumberTree *tree;
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    s32 j;

    tree = looneyLumberjacks_Trees;
    for (i = 0; i < PAIR_NUM; i++, tree++) {
        if (tree->used == 0) {
            tree->used = 1;
            tree->power = tree->maxPower = power;
            if (i == 0) {
                for (j = 0; j < TREE_MODEL_NUM; j++) {
                    tree->obj->model[j] = ModelRead(looneyLumberjacks_TreeFile[j] | 0x450000, 0xB9);
                }
            } else {
                for (j = 0; j < TREE_MODEL_NUM; j++) {
                    tree->obj->model[j] = Hu3DModelLink(looneyLumberjacks_Trees[0].obj->model[j]);
                }
            }
            tree->obj->trans.x = pos->x;
            tree->obj->trans.y = pos->y;
            tree->obj->trans.z = pos->z;
            tree->obj->rot.x = rot->x;
            tree->obj->rot.y = rot->y;
            tree->obj->rot.z = rot->z;
            x = sindf(rot->y) * 100.0 * 1.6;
            y = 55.0f;
            z = cosdf(rot->y) * 100.0 * 1.6;
            for (j = 1; j < 6; j++) {
                Hu3DModelPosSet(tree->obj->model[j], x + pos->x, y + pos->y, z + pos->z);
                Hu3DModelRotSet(tree->obj->model[j], rot->x, rot->y, rot->z);
            }
            x = sindf(rot->y) * 100.0 * 1.8;
            y = 55.0f;
            z = cosdf(rot->y) * 100.0 * 1.8;
            Hu3DModelPosSet(tree->obj->model[6], x + pos->x, pos->y + y, z + pos->z);
            Hu3DModelRotSet(tree->obj->model[6], rot->x, rot->y, rot->z);
            return tree;
        }
    }
    return NULL;
}

/* cut a tree with a stroke; returns the step of the cut */
s16 looneyLumberjacks_TreeCut(LumberTree *tree, f32 stroke) {
    s32 i;

    if (stroke > 1.0) {
        stroke = 1.0f;
    } else if (stroke < 0.0) {
        stroke = 0.0f;
    }
    for (i = 0; i < 5; i++) {
        if (stroke <= looneyLumberjacks_DamageTbl[i].limit) {
            break;
        }
    }
    tree->power -= looneyLumberjacks_DamageTbl[i].damage;
    if (tree->power < 0.0) {
        tree->power = 0.0f;
    }
    if (tree->maxPower == 0.0) {
        return 6;
    }
    for (i = 0; i < TREE_MODEL_NUM; i++) {
        if (1.0 - tree->power / tree->maxPower <= looneyLumberjacks_TreeStageTbl[i]) {
            break;
        }
    }
    if (tree->step < i) {
        tree->step = i;
    }
    return tree->step;
}

/* part of the tree that is cut, 0 to 1 */
f32 looneyLumberjacks_TreeCutRateGet(LumberTree *tree) {
    return tree->maxPower != 0.0 ? 1.0 - tree->power / tree->maxPower : 0.0;
}

// Creates the floor object.
void looneyLumberjacks_FloorCreate(void) {
    omObjData *obj = omAddObj(1, 3, 0, -1, looneyLumberjacks_FloorInit);

    MgFloorObjs[MgFloorObjNum++] = obj;
}

// Resets the floor object and fades in.
void looneyLumberjacks_FloorInit(omObjData *obj) {
    obj->func = (omObjFunc)looneyLumberjacks_FloorNop;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    InitFadeIn(0, 16);
}

// Empty function of the floor object.
void looneyLumberjacks_FloorNop(void) {
}

// Loads a picture file.
s32 looneyLumberjacks_SprAnimLoad(s32 file) {
    s16 anim;
    void *data;

    data = DataRead(file);
    anim = SprAnimRead(data);
    DataClose(data);
    return anim & 0xFFFF;
}

/* create the dust pictures */
void looneyLumberjacks_DustCreate(void) {
    LumberDust *dust;
    s32 i;

    dust = looneyLumberjacks_Dusts;
    looneyLumberjacks_Anims[0] = looneyLumberjacks_SprAnimLoad(0x11);
    looneyLumberjacks_Anims[3] = looneyLumberjacks_SprAnimLoad(0x12);
    for (i = 0; i < DUST_NUM; i++, dust++) {
        dust->group = SprCreate(1, 0);
        dust->used = dust->time = 0;
        dust->pos.x = dust->pos.y = dust->pos.z = 0.0f;
        dust->speed.x = dust->speed.y = dust->speed.z = 0.0f;
        SprAnimSet(dust->group, 0, looneyLumberjacks_Anims[0], 0);
        SprAttrSet(dust->group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(dust->group, 0, 0, 0);
        HuSprColorAlphaSet(dust->group, 0, 0xFF, 0xFF, 0xBE, 0x40);
        SprScaleSet(dust->group, 0, 1.0f, 1.0f);
        HuSprAnmSpeedSet(dust->group, 0, 1.0f);
        SprPrioSet(dust->group, 0, i - 16);
        HuSprAnmModeSet(dust->group, 0, HUSPR_ANM_FRAMES);
    }
    omAddObj(0x30, 0, 0, -1, looneyLumberjacks_DustMain);
}

/* move the dust */
void looneyLumberjacks_DustMain(omObjData *obj) {
    LumberDust *dust;
    s32 i;

    dust = looneyLumberjacks_Dusts;
    for (i = 0; i < DUST_NUM; i++, dust++) {
        if (dust->used != 0) {
            SprPos3DSet(dust->group, 0, 0, dust->pos.x, dust->pos.y, dust->pos.z);
            dust->pos.x += dust->speed.x;
            dust->pos.y += dust->speed.y;
            dust->pos.z += dust->speed.z;
            if (--dust->time < 0) {
                dust->used = dust->time = 0;
                SprAttrSet(dust->group, 0, HUSPR_ATTR_DISPOFF);
            }
        }
    }
}

/* start a picture of dust; returns its number or -1 */
s32 looneyLumberjacks_DustStart(s32 type, Vec *pos, Vec *speed) {
    LumberDust *dust;
    s32 i;

    dust = looneyLumberjacks_Dusts;
    for (i = 0; i < DUST_NUM; i++, dust++) {
        if (dust->used == 0) {
            dust->used = 1;
            dust->time = 31;
            dust->pos.x = pos->x;
            dust->pos.y = pos->y;
            dust->pos.z = pos->z;
            if (speed != NULL) {
                dust->speed.x = speed->x;
                dust->speed.y = speed->y;
                dust->speed.z = speed->z;
            } else {
                dust->speed.x = dust->speed.y = dust->speed.z = 0.0f;
            }
            if (type >= 0) {
                SprAnimSet(dust->group, 0, looneyLumberjacks_Anims[type], 0);
            } else {
                SprAnimSet(dust->group, 0, looneyLumberjacks_Anims[0], 0);
            }
            SprAttrReset(dust->group, 0, HUSPR_ATTR_DISPOFF);
            SprPos3DSet(dust->group, 0, 0, dust->pos.x, dust->pos.y, dust->pos.z);
            HuSprColorAlphaSet(dust->group, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            SprScaleSet(dust->group, 0, 1.0f, 1.0f);
            SprBankSet(dust->group, 0, 0);
            HuSprAnmSpeedSet(dust->group, 0, 1.0f);
            return i;
        }
    }
    return -1;
}

/* dust of a tree that hits the ground */
void looneyLumberjacks_DustTreeFall(Vec *pos, s32 type) {
    Vec dustPos;
    s32 no;
    s32 i;

    for (i = 0; i < 3; i++) {
        dustPos.x = looneyLumberjacks_DustOfs[type][i].x * looneyLumberjacks_DustScale[type] + pos->x;
        dustPos.y = looneyLumberjacks_DustOfs[type][i].y * looneyLumberjacks_DustScale[type] + pos->y;
        dustPos.z = looneyLumberjacks_DustOfs[type][i].z * looneyLumberjacks_DustScale[type] + pos->z;
        if (type == 0) {
            no = looneyLumberjacks_DustStart(-1, &dustPos, NULL);
        } else {
            no = looneyLumberjacks_DustStart(-1, &dustPos, &looneyLumberjacks_DustSpeed[i]);
        }
        if (no >= 0) {
            SprScaleSet(looneyLumberjacks_Dusts[no].group, 0, looneyLumberjacks_DustScale[type], looneyLumberjacks_DustScale[type]);
            HuSprColorAlphaSet(looneyLumberjacks_Dusts[no].group, 0, 0xFF, 0xFF, 0xBE, 0x40);
        }
    }
}

/* create the chips of wood */
void looneyLumberjacks_ChipCreate(void) {
    HuSprRes *anim;
    omObjData *obj;
    HmfModel *model;
    s32 i;

    looneyLumberjacks_Anims[4] = looneyLumberjacks_SprAnimLoad(0x45000A);
    anim = SprAnimGet(looneyLumberjacks_Anims[4]);
    obj = looneyLumberjacks_ChipObj = omAddObj(0x1D, CHIP_NUM, 0, -1, looneyLumberjacks_ChipMain);
    for (i = 1; i < CHIP_NUM; i++) {
        if (i == 1) {
            obj->model[1] = looneyLumberjacks_SprModelCreate(anim, 1.0f);
        } else {
            obj->model[i] = looneyLumberjacks_SprModelCopy(anim, obj->model[1], 1.0f);
        }
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        model = &HmfModelData[obj->model[i]];
        model->motionTime = 0.0f;
    }
}

/* show the next picture of all chips */
void looneyLumberjacks_ChipMain(omObjData *obj) {
    HuSprRes *anim;
    HmfModel *model;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    s32 unused[2];
    s32 i;

    anim = SprAnimGet(looneyLumberjacks_Anims[4]);
    for (i = 1; i < CHIP_NUM; i++) {
        if (obj->model[i] != -1) {
            model = &HmfModelData[obj->model[i]];
            if (!(model->attr & 4)) {
                looneyLumberjacks_SprModelColorSet(looneyLumberjacks_ChipColors[i].c.r, looneyLumberjacks_ChipColors[i].c.g, looneyLumberjacks_ChipColors[i].c.b);
                looneyLumberjacks_SprModelPatternSet(obj->model[i], anim, (s32)model->motionTime, 1.0f);
                model->motionTime += 1.0;
                if ((s32)model->motionTime >= 16) {
                    model->motionTime = 0.0f;
                    model->attr |= 4;
                }
            }
        }
    }
}

/* start a chip of wood; returns its model or -1 */
s16 looneyLumberjacks_ChipStart(Vec *pos, Vec *rot, Vec *scale) {
    HuSprRes *anim;
    HmfModel *model;
    LumberColor color;
    s32 i;

    anim = SprAnimGet(looneyLumberjacks_ChipObj->work[1]); // Bug in the original? work[1] is never set, Anims[4] has the chips
    for (i = 1; i < CHIP_NUM; i++) {
        model = &HmfModelData[looneyLumberjacks_ChipObj->model[i]];
        if (model->attr & 4) {
            looneyLumberjacks_SprModelPatternSet(looneyLumberjacks_ChipObj->model[i], anim, 0, 1.0f);
            model->motionTime = 0.0f;
            Hu3DModelPosSet(looneyLumberjacks_ChipObj->model[i], pos->x, pos->y, pos->z);
            Hu3DModelRotSet(looneyLumberjacks_ChipObj->model[i], rot->x, rot->y, rot->z);
            Hu3DModelScaleSet(looneyLumberjacks_ChipObj->model[i], scale->x, scale->y, scale->z);
            Hu3DModelAttrChange(looneyLumberjacks_ChipObj->model[i], HU3D_ATTR_DISPOFF, 0);
            color.c.r = looneyLumberjacks_SprModelColor[0];
            color.c.g = looneyLumberjacks_SprModelColor[1];
            color.c.b = looneyLumberjacks_SprModelColor[2];
            looneyLumberjacks_ChipColors[i] = color;
            return looneyLumberjacks_ChipObj->model[i];
        }
    }
    return -1;
}

/* throw three chips of wood from a tree */
void looneyLumberjacks_ChipThrow(omObjData *obj) {
    Vec pos;
    LumberPair *pair;
    s32 model;
    s32 i;

    pair = (LumberPair *)looneyLumberjacks_WorkGet(obj);
    if (pair == NULL) {
        return;
    }
    for (i = 0; i < 3; i++) {
        pos.x = looneyLumberjacks_ChipPos[pair->no][i].x;
        pos.z = looneyLumberjacks_ChipPos[pair->no][i].z;
        pos.y = looneyLumberjacks_ChipPos[pair->no][i].y - pair->cut * 80.0 + 40.0;
        looneyLumberjacks_SprModelColorSet(looneyLumberjacks_ChipColor[i][0], looneyLumberjacks_ChipColor[i][1], looneyLumberjacks_ChipColor[i][2]);
        model = looneyLumberjacks_ChipStart(&pos, &looneyLumberjacks_ChipRot[pair->no], &looneyLumberjacks_ChipScale);
        if (model >= 0) {
            HuMtxIdentF(HmfModelData[model].mtx);
            if (pair->dir == 1) {
                Hu3DMtxRotApply(HmfModelData[model].mtx, 0.0f, 0.0f, -90.0f);
            } else {
                Hu3DMtxRotApply(HmfModelData[model].mtx, 0.0f, 0.0f, 90.0f);
            }
        }
    }
}

// Mixes two matrices.
void looneyLumberjacks_MtxLerp(f32 *from, f32 *to, f32 *out, f32 t) {
    s32 i;

    for (i = 0; i < 16; i++) {
        out[i] = from[i] + t * (to[i] - from[i]);
    }
}

/* step from a value to its goal */
f32 looneyLumberjacks_ValueStep(f32 goal, f32 value, f32 step) {
    if (value < goal) {
        if (fabs(goal - value) > step) {
            return step;
        }
        return fabsf(goal - value);
    }
    if (fabs(value - goal) > step) {
        return -step;
    }
    return -fabs(value - goal);
}

// Step from an angle to its goal, the short way.
f32 looneyLumberjacks_AngleStep(f32 a, f32 b, f32 step) {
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

/* keep a pointer in the work bytes of an object */
void looneyLumberjacks_WorkSet(omObjData *obj, void *work) {
    LumberColor color;

    color.rgba = (u32)work;
    obj->work[0] = color.c.r;
    obj->work[1] = color.c.g;
    obj->work[2] = color.c.b;
    obj->work[3] = color.c.a;
}

// Reads the pointer kept by looneyLumberjacks_WorkSet.
u32 looneyLumberjacks_WorkGet(omObjData *obj) {
    LumberColor color;

    color.c.r = obj->work[0];
    color.c.g = obj->work[1];
    color.c.b = obj->work[2];
    color.c.a = obj->work[3];
    return color.rgba;
}

/* get cleared memory */
void *looneyLumberjacks_ClearAlloc(s32 size) {
    void *data;

    data = HuMemAllocTag(size, Hu3DMallocTag);
    memset(data, 0, size);
    return data;
}

/* prepare a player to mix two motions */
void looneyLumberjacks_PoseInit(omObjData *obj) {
    HmfData *hmf = HmfModelData[obj->model[0]].hmf;
    Hu3DMotionInfo *motion = &Hu3DMotionData[HmfModelData[obj->motion[0]].motionNo];
    LumberPlayer *player;
    HmfBakedMotion *pose;
    s32 i;

    player = (LumberPlayer *)looneyLumberjacks_WorkGet(obj);
    player->frame = 0.0f;
    player->motionA = -1;
    player->motionB = -1;
    player->rate = 0.0f;
    pose = looneyLumberjacks_ClearAlloc(3 * sizeof(HmfBakedMotion));
    player->pose = pose;
    for (i = 0; i < 3; i++) {
        pose[i].mtx = looneyLumberjacks_ClearAlloc(hmf->nodeNum * sizeof(HuMtx4F));
        pose[i].mtxNo = looneyLumberjacks_ClearAlloc(hmf->nodeNum * sizeof(s16));
        pose[i].length = motion->length;
        pose[i].step = 1;
    }
}

/* mix the two motions of a player */
void looneyLumberjacks_PoseMain(omObjData *obj) {
    s32 motionNo[2];
    LumberPlayer *player;
    HmfData *hmf;
    s32 i;

    player = (LumberPlayer *)looneyLumberjacks_WorkGet(obj);
    if (player->motionA < 0 || player->motionB < 0) {
        return;
    }
    motionNo[0] = HmfModelData[obj->motion[player->motionA]].motionNo;
    motionNo[1] = HmfModelData[obj->motion[player->motionB]].motionNo;
    hmf = HmfModelData[obj->model[0]].hmf;
    for (i = 0; i < 2; i++) {
        Hu3DMtxBakeBuf = player->pose[i].mtx;
        Hu3DMtxBakeIdx = player->pose[i].mtxNo;
        Hu3DMtxBakeNum = 0;
        guMtxIdentF(Hu3DMtxStack[0]);
        Hu3DMotionExec(hmf, player->frame, &Hu3DMotionData[motionNo[i]], 1);
        Hu3DMtxStackNo = 0;
        Hu3DNodeMtxWalk(hmf, 0, -1);
    }
    memcpy(player->pose[2].mtxNo, player->pose[1].mtxNo, hmf->nodeNum * sizeof(s16));
    for (i = 0; i < hmf->nodeNum; i++) {
        looneyLumberjacks_MtxLerp(player->pose[0].mtx[i][0], player->pose[1].mtx[i][0], player->pose[2].mtx[i][0], player->rate);
    }
    Hu3DMotionBakeSet(obj->model[0], &player->pose[2], 0);
}

/* choose the two motions of a player; without a second one the first is used alone */
void looneyLumberjacks_PoseSet(omObjData *obj, s16 motionA, s16 motionB, f32 rate, f32 frame) {
    LumberPlayer *player;
    Hu3DMotionInfo *dataA;
    Hu3DMotionInfo *dataB;

    player = (LumberPlayer *)looneyLumberjacks_WorkGet(obj);
    if (motionB < 0) {
        player->motionA = player->motionB = -1;
        HmfModelData[obj->model[0]].motionNo = Hu3DModelMotionGet(obj->motion[motionA]);
        return;
    }
    dataA = &Hu3DMotionData[HmfModelData[obj->motion[motionA]].motionNo];
    dataB = &Hu3DMotionData[HmfModelData[obj->motion[motionB]].motionNo];
    if (obj->motion[motionA] == -1 || obj->motion[motionB] == -1) {
        return;
    }
    if (frame >= dataA->length) {
        frame = dataA->length - 1;
    }
    if (frame >= dataB->length) {
        frame = dataB->length - 1;
    }
    if (rate < 0.0) {
        rate = 0.0f;
    } else if (rate >= 1.0) {
        rate = 1.0f;
    }
    player->frame = frame;
    player->motionA = motionA;
    player->motionB = motionB;
    player->rate = rate;
}

// Makes a flat model that shows a picture.
s32 looneyLumberjacks_SprModelCreate(HuSprRes *anim, f32 alpha) {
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
    hmf->objs->attr |= 0x1010000;
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x18, Hu3DMallocTag);
    looneyLumberjacks_SprModelMakeVtx(anim, hmf, 1.0f, 0, 0);
    gSPDisplayList(gfx++, osVirtualToPhysical(looneyLumberjacks_SprSetupDl));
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
        fmt = 2;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (anim->pixelBits & 0x8000) ? 4 : 0;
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

/* copy a chip of wood */
s32 looneyLumberjacks_SprModelCopy(HuSprRes *anim, u16 srcModel, f32 alpha) {
    HmfModel *srcData;
    HmfData *src;
    HmfData *hmf;
    Gfx *gfx;
    s32 model;
    s32 i;

    srcData = &HmfModelData[srcModel];
    src = srcData->hmf;
    model = Hu3DDisplayListModelCreate(srcData->attr, NULL, 4);
    hmf = HmfModelData[model].hmf;
    hmf->objs->attr = src->objs->attr;
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x18, Hu3DMallocTag);
    hmf->dispList[4] = src->dispList[4];
    hmf->dispList[5] = src->dispList[5];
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

/* show a picture of a chip of wood */
void looneyLumberjacks_SprModelPatternSet(u16 model, HuSprRes *anim, u16 pattern, f32 alpha) {
    HmfModel *data;
    HmfData *hmf;
    Gfx *gfx;

    data = &HmfModelData[model];
    hmf = data->hmf;
    gfx = hmf->dispList[0] = hmf->dispList[Hu3DBufNo + 1];
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->images[pattern].pixels));
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[4]));
    gDPSetPrimColor(gfx++, 0, 0, looneyLumberjacks_SprModelColor[0], looneyLumberjacks_SprModelColor[1], looneyLumberjacks_SprModelColor[2], alpha * 255.0f);
    gDPPipeSync(gfx++);
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[5]));
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
}

// Color for the next flat models.
void looneyLumberjacks_SprModelColorSet(u8 r, u8 g, u8 b) {
    looneyLumberjacks_SprModelColor[0] = r;
    looneyLumberjacks_SprModelColor[1] = g;
    looneyLumberjacks_SprModelColor[2] = b;
}

// Vertices of a flat model, one tile after another.
s32 looneyLumberjacks_SprModelMakeVtx(HuSprRes *anim, HmfData *hmf, f32 scale, u16 x, u16 y) {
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
    if ((anim->pixelBits & 0xFFF) == 4) {
        size = ((w + 1) & 0xFFFE) * h * 4;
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
        vtx[0].v.ob[0] = width * 0.5;
        vtx[0].v.ob[1] = height * 0.5 - step * i;
        vtx[0].v.tc[0] = (w - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = width * 0.5;
        vtx[1].v.ob[1] = height * 0.5 - step * (i + 1);
        vtx[1].v.tc[0] = (w - 1) * 64;
        vtx[1].v.tc[1] = (rows - 1) * 64;
        vtx[2].v.ob[0] = -(width * 0.5);
        vtx[2].v.ob[1] = height * 0.5 - step * i;
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = -(width * 0.5);
        vtx[3].v.ob[1] = height * 0.5 - step * (i + 1);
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
