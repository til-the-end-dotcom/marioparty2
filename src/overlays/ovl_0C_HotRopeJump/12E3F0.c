/*
 * Hot Rope Jump, a minigame for four players. This file: rules, players, motions, effects and the
 * camera.
 *
 * A rope of flames (Podoboos) turns, and the players jump over it. A player who is hit is out. The game
 * ends when fewer than two are left; a player who is still in the game at the end wins ten coins. The
 * speed of the rope and the light change with the patterns in hotRopeJump_patterns.
 *
 * hotRopeJump_state holds the state (ROPE_GAME_...). In the Minigame Coaster (hotRopeJump_isCoaster)
 * the game ends as soon as the goal of 50 jumps is reached. 133BA0.c has the rope and the stage.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_0C.h"
#include "engine/mallocblock.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/mgplayer.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "math.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/mgplayer_defs.h"

#define IS_PAUSED() (omPauseChk() + omAllPauseF != 0)
#define MOTION_WIN 13
#define MOTION_LOSE 14
// Texture mask exponent for a sprite edge
#define ROPE_TILE_MASK(size) \
    ((size) <= 2 ? 1 : (size) <= 4 ? 2 : (size) <= 8 ? 3 : (size) <= 16 ? 4 : (size) <= 32 ? 5 : (size) <= 64 ? 6 : (size) <= 128 ? 7 : (size) <= 256 ? 8 : 9)

typedef union RopeMtx {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } part;
} RopeMtx;

extern s32 hotRopeJump_coasterGoal; // jumps after which the game ends in the Minigame Coaster
extern s32 hotRopeJump_state; // state of the game (ROPE_GAME_...)
extern s16 hotRopeJump_isEnding; // the state is over: the message was shown or the game has ended
extern u16 hotRopeJump_comPlayers; // players of the computer, one bit each
extern s32 hotRopeJump_places[ROPE_PLAYER_MAX]; // place of each player on the rope
extern s32 hotRopeJump_placeOwners[ROPE_PLAYER_MAX]; // places that are still free, -1 taken
extern f32 hotRopeJump_zoomStep; // added to the camera and then cleared, always 0
extern s32 hotRopeJump_isCoaster; // the game is played in the Minigame Coaster
extern s32 hotRopeJump_jumpCount; // turns of the rope up to now
extern RopePattern *hotRopeJump_patterns[]; // speeds and light of the rope, one after the other
extern s32 hotRopeJump_digitPos[][2]; // places of the two digits
extern f32 hotRopeJump_placeZ[]; // z of each place on the rope
extern omObjData *hotRopeJump_fallenObj; // object of the player that the camera follows, always NULL: nothing sets it
extern s32 hotRopeJump_introTimer; // frames in the current part before the start
extern f32 hotRopeJump_lastSwing; // angle of the rope in the last frame
extern f32 hotRopeJump_isTurnCounted; // the current turn of the rope has been counted
extern s32 hotRopeJump_finishTimer; // frames since the end of the game
extern s32 hotRopeJump_patternCount; // turns with the current pattern
extern s32 hotRopeJump_patternNo; // current pattern
extern s32 hotRopeJump_exitTimer; // frames until the overlay is left early
extern u16 hotRopeJump_jumpTimes[ROPE_PLAYER_MAX]; // how long each player held the button for the jump
extern s16 hotRopeJump_bounceSounds[]; // sounds of a player who is hit by the rope
extern s16 hotRopeJump_jumpVoices[]; // voice of each character when it jumps
extern s16 hotRopeJump_brakeVoices[]; // voice of each character when it arrives
extern u16 hotRopeJump_readyPlayers; // players who stand on their place, one bit each
extern s16 hotRopeJump_effectFilters[]; // texture filter for each kind of effect
extern Mtx hotRopeJump_effectMtx[ROPE_BUFFER_MAX][96]; // matrices of the effects
extern f32 hotRopeJump_oldMaxSpeed; // MgSpeedMax before the game
extern f32 hotRopeJump_oldJumpSpeed; // MgJumpSpeed before the game
extern f32 hotRopeJump_oldGravity; // MgGravity before the game
extern f32 hotRopeJump_oldFallTimeMax; // MgFallTimeMax before the game
extern omObjData *hotRopeJump_mainObj; // object of the main function
extern s32 hotRopeJump_bufferNo; // number of the buffer for the effects in this frame
extern RopePlayer hotRopeJump_players[ROPE_PLAYER_MAX]; // work of the players for this minigame
extern s16 hotRopeJump_exitState; // set to -1 at the end, never read
extern s32 hotRopeJump_smokeAnim; // pictures of the smoke
extern s32 hotRopeJump_digitGroup; // sprite group of the two digits
extern f32 hotRopeJump_speed; // speed of the rope
extern f32 hotRopeJump_speedTarget; // speed that the rope takes on
extern f32 hotRopeJump_lastSpeed; // speed of the last turn, for the speed of the music
extern s32 hotRopeJump_lastDark; // darkness of the last turn, for the speed of the music
extern s32 hotRopeJump_humanNum; // human players who are still in the game; at 0 the others soon miss, then -1
extern s32 hotRopeJump_aliveNum; // number of players who were not hit
extern s32 hotRopeJump_coasterPlayer; // the player who is not a computer in the Minigame Coaster
extern s32 hotRopeJump_isCoasterDone; // the goal has been reached, never read
extern s32 hotRopeJump_musicSpeed; // speed of the music
extern s32 hotRopeJump_musicStartSpeed; // speed of the music at the start
extern RopeEndMotion hotRopeJump_endMotions[ROPE_PLAYER_MAX]; // files of the winning and losing motion of each player
extern RopeEffect *hotRopeJump_effects; // the effects
extern f32 hotRopeJump_dark; // 1 the light is off in the current turn
extern s16 hotRopeJump_bakeMtxNo; // next matrix while a motion is computed ahead
extern void *hotRopeJump_bakeNodes; // number of the matrix for each part of the model
extern void *hotRopeJump_bakeMtx; // matrices of the motion that is computed ahead
extern s32 hotRopeJump_effectMax; // largest number of effects
extern Gfx *hotRopeJump_effectModelDl[ROPE_BUFFER_MAX]; // display lists of the model that draws the effects
extern s32 hotRopeJump_effectModel; // model that draws the effects
extern Gfx *hotRopeJump_effectDl[ROPE_BUFFER_MAX]; // display lists of the effects
extern Vtx *hotRopeJump_effectVtx[ROPE_BUFFER_MAX]; // vertices of the effects
extern Vec hotRopeJump_cameraPos; // place the camera looks at when a move starts
extern Vec hotRopeJump_cameraPosTarget; // place the camera moves to
extern Vec hotRopeJump_cameraRot; // rotation when a move starts
extern Vec hotRopeJump_cameraRotTarget; // rotation the camera moves to
extern f32 hotRopeJump_cameraZoom; // distance when a move starts
extern f32 hotRopeJump_cameraZoomTarget; // distance the camera moves to
extern s16 hotRopeJump_cameraTimer; // frames left in the camera movement
extern s16 hotRopeJump_cameraTime; // length of the camera movement
extern RopeSegment *hotRopeJump_segments; // flames of the rope
extern s32 hotRopeJump_lightModel; // model of the player at the front, takes the color of the scene light

void hotRopeJump_OvlEntry(void);
void hotRopeJump_MainInit(omObjData *obj);
void hotRopeJump_ExitCheck(omObjData *obj);
void hotRopeJump_Player1Init(omObjData *obj);
void hotRopeJump_Player2Init(omObjData *obj);
void hotRopeJump_Player3Init(omObjData *obj);
void hotRopeJump_Player4Init(omObjData *obj);
void hotRopeJump_PlayerInit(omObjData *obj, s32 no);
void hotRopeJump_Main(omObjData *obj);
void hotRopeJump_PlayerMain(omObjData *obj);
void hotRopeJump_SmokeCreate(f32 x, f32 y, f32 z);
void hotRopeJump_JumpBake(omObjData *obj, s32 motion);
void hotRopeJump_JumpBakeUpdate(omObjData *obj, RopePlayer *rope);
void hotRopeJump_NodePosGet(HmfData *hmf, Vec *pos, s16 no);
s16 hotRopeJump_MotionSet(omObjData *obj, s32 motion);
HmfBakedMotion *hotRopeJump_MotionBake(s16 model, s16 step);
void hotRopeJump_MotionBakeMain(s16 model, s16 step, HmfBakedMotion *anim, s16 part);
void hotRopeJump_MotionBakeNode(HmfData *hmf, s16 no, s16 part);
s32 hotRopeJump_RopeHitCheck(omObjData *obj);
void hotRopeJump_Cleanup(void);
void hotRopeJump_WorkSet(omObjData *obj, RopePlayer *rope);
RopePlayer *hotRopeJump_WorkGet(omObjData *obj);
void hotRopeJump_EffectInit(u8 count);
s16 hotRopeJump_EffectCreate(s16 anim, u8 flags);
void hotRopeJump_EffectSpeedSet(s16 no, f32 speed);
void hotRopeJump_EffectPosSet(s16 no, f32 x, f32 y, f32 z);
void hotRopeJump_EffectScaleSet(s16 no, f32 x, f32 y, f32 z);
void hotRopeJump_EffectAttrSet(s16 no, s32 flags);
void hotRopeJump_EffectColorSet(s16 no, u8 r, u8 g, u8 b, s32 a);
void hotRopeJump_EffectReset(s16 no);
void hotRopeJump_EffectGfxBuild(void);
void hotRopeJump_EffectDraw(void);
void hotRopeJump_EffectKill(void);
void hotRopeJump_CameraSet(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ);
void hotRopeJump_CameraMoveTo(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, s16 time);
void hotRopeJump_CameraAdd(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ);
void hotRopeJump_CameraMoveEnd(void);
void hotRopeJump_CameraMoveFromHere(void);
void hotRopeJump_CameraUpdate(omObjData *obj);
void hotRopeJump_ScreenPosGet(s32 index, Vec *in, f32 *out);
f32 hotRopeJump_Approach(f32 target, f32 value, f32 step);
void hotRopeJump_StageCreate(void);
void hotRopeJump_StageKill(void);
void hotRopeJump_RopeStart(void);
void hotRopeJump_RopeStop(void);
void hotRopeJump_RopeSpeedSet(f32 speed);
void hotRopeJump_DarknessSet(f32 dark);

// Starts the minigame and adds its objects.
void hotRopeJump_OvlEntry(void) {
    s16 i;
    s32 pos;
    u8 cam;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    omInitObjMan(50, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    hotRopeJump_CameraSet(1600.0f, 0.0f, 100.0f, 100.0f, -30.0f, -50.0f, 0.0f);
    hotRopeJump_exitState = 0;
    mgPlayStat = MG_PLAY_GAME;
    hotRopeJump_isCoaster = _CheckFlag(FLAG_COASTER);
    if (hotRopeJump_isCoaster != 0) {
        hotRopeJump_coasterGoal = 50;
    }
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    hotRopeJump_mainObj = omAddObj(1, 0, 0, -1, hotRopeJump_MainInit);
    omSetStatBit(hotRopeJump_mainObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, hotRopeJump_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, hotRopeJump_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, hotRopeJump_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, hotRopeJump_Player4Init);
    hotRopeJump_StageCreate();
    hotRopeJump_oldMaxSpeed = MgSpeedMax;
    hotRopeJump_oldJumpSpeed = MgJumpSpeed;
    hotRopeJump_oldGravity = MgGravity;
    hotRopeJump_oldFallTimeMax = MgFallTimeMax;
    for (i = 0; i < ROPE_PLAYER_MAX; i++) {
        do {
            pos = rand8() & 3;
        } while (hotRopeJump_placeOwners[pos] == -1);
        hotRopeJump_places[i] = hotRopeJump_placeOwners[pos];
        hotRopeJump_placeOwners[pos] = -1;
    }
    hotRopeJump_lightModel = -1;
    hotRopeJump_aliveNum = ROPE_PLAYER_MAX;
    hotRopeJump_humanNum = 0;
    hotRopeJump_coasterPlayer = 0;
    hotRopeJump_isCoasterDone = 0;
    hotRopeJump_musicStartSpeed = 0;
    hotRopeJump_musicSpeed = 0;
    MgJumpSpeed = 1.6f;
    MgGravity = 0.175f;
    InitFadeIn(0, 16);
}

// Sets the start values of the game.
void hotRopeJump_MainInit(omObjData *obj) {
    void *data;
    s32 anim;
    s32 i;

    obj->func = hotRopeJump_Main;
    hotRopeJump_EffectInit(48);
    data = DataRead(0x1D0005);
    hotRopeJump_smokeAnim = SprAnimRead(data);
    DataClose(data);
    hotRopeJump_EffectDraw();
    data = DataRead(0x38);
    anim = SprAnimRead(data);
    DataClose(data);
    hotRopeJump_digitGroup = SprCreate(ROPE_DIGIT_MAX, 0);
    for (i = 0; i < ROPE_DIGIT_MAX; i++) {
        SprAnimSet(hotRopeJump_digitGroup, i, anim, 0);
        SprPosSet(hotRopeJump_digitGroup, i, hotRopeJump_digitPos[i][0], hotRopeJump_digitPos[i][1]);
        SprScaleSet(hotRopeJump_digitGroup, i, 1.0f, 1.0f);
        HuSprAlphaSet(hotRopeJump_digitGroup, i, 0x100);
        SprAttrSet(hotRopeJump_digitGroup, i, HUSPR_ATTR_XLU);
        HuSprAnmModeSet(hotRopeJump_digitGroup, i, HUSPR_ANM_STOP);
    }
}

// Waits for the end of the fade and leaves.
void hotRopeJump_ExitCheck(omObjData *obj) {
    hotRopeJump_EffectDraw();
    hotRopeJump_CameraUpdate(obj);
    if (WipeStatGet() == 0) {
        hotRopeJump_Cleanup();
        omOvlReturnEx(1);
    }
}

// Loads player 1.
void hotRopeJump_Player1Init(omObjData *obj) {
    hotRopeJump_PlayerInit(obj, 0);
    hotRopeJump_WorkSet(obj, &hotRopeJump_players[0]);
    MgObjTransSet(obj, -800.0f, 0.0f, -800.0f);
    hotRopeJump_players[0].target.x = 0.0f;
    hotRopeJump_players[0].target.y = 0.0f;
    hotRopeJump_players[0].target.z = hotRopeJump_placeZ[hotRopeJump_places[0]] * 100.0;
    hotRopeJump_players[0].speed = 20;
    hotRopeJump_players[0].bounceSound = 0;
    if (!(gPlayers[0].flags & PLAYER_IS_CPU)) {
        hotRopeJump_humanNum++;
        if (hotRopeJump_isCoaster != 0) {
            hotRopeJump_coasterPlayer = 0;
        }
    }
    if (hotRopeJump_places[0] == 3) {
        Hu3DModelLightCreate(obj->model[0], 0);
        Hu3DModelLightColorSet(obj->model[0], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[0], 10.0f, 0.0f, 0.0f);
        hotRopeJump_lightModel = obj->model[0];
    }
    hotRopeJump_JumpBake(obj, MG_MOTION_JUMP);
}

// Loads player 2.
void hotRopeJump_Player2Init(omObjData *obj) {
    hotRopeJump_PlayerInit(obj, 1);
    hotRopeJump_WorkSet(obj, &hotRopeJump_players[1]);
    MgObjTransSet(obj, -800.0f, 0.0f, -800.0f);
    hotRopeJump_players[1].target.x = 0.0f;
    hotRopeJump_players[1].target.y = 0.0f;
    hotRopeJump_players[1].target.z = hotRopeJump_placeZ[hotRopeJump_places[1]] * 100.0;
    hotRopeJump_players[1].speed = 20;
    hotRopeJump_players[1].bounceSound = 0;
    if (!(gPlayers[1].flags & PLAYER_IS_CPU)) {
        hotRopeJump_humanNum++;
        if (hotRopeJump_isCoaster != 0) {
            hotRopeJump_coasterPlayer = 1;
        }
    }
    if (hotRopeJump_places[1] == 3) {
        Hu3DModelLightCreate(obj->model[0], 0);
        Hu3DModelLightColorSet(obj->model[0], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[0], 10.0f, 0.0f, 0.0f);
        hotRopeJump_lightModel = obj->model[0];
    }
    hotRopeJump_JumpBake(obj, MG_MOTION_JUMP);
}

// Loads player 3.
void hotRopeJump_Player3Init(omObjData *obj) {
    hotRopeJump_PlayerInit(obj, 2);
    hotRopeJump_WorkSet(obj, &hotRopeJump_players[2]);
    MgObjTransSet(obj, -800.0f, 0.0f, -800.0f);
    hotRopeJump_players[2].target.x = 0.0f;
    hotRopeJump_players[2].target.y = 0.0f;
    hotRopeJump_players[2].target.z = hotRopeJump_placeZ[hotRopeJump_places[2]] * 100.0;
    hotRopeJump_players[2].speed = 20;
    hotRopeJump_players[2].bounceSound = 0;
    if (!(gPlayers[2].flags & PLAYER_IS_CPU)) {
        hotRopeJump_humanNum++;
        if (hotRopeJump_isCoaster != 0) {
            hotRopeJump_coasterPlayer = 2;
        }
    }
    if (hotRopeJump_places[2] == 3) {
        Hu3DModelLightCreate(obj->model[0], 0);
        Hu3DModelLightColorSet(obj->model[0], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[0], 10.0f, 0.0f, 0.0f);
        hotRopeJump_lightModel = obj->model[0];
    }
    hotRopeJump_JumpBake(obj, MG_MOTION_JUMP);
}

// Loads player 4.
void hotRopeJump_Player4Init(omObjData *obj) {
    hotRopeJump_PlayerInit(obj, 3);
    hotRopeJump_WorkSet(obj, &hotRopeJump_players[3]);
    MgObjTransSet(obj, -800.0f, 0.0f, -800.0f);
    hotRopeJump_players[3].target.x = 0.0f;
    hotRopeJump_players[3].target.y = 0.0f;
    hotRopeJump_players[3].target.z = hotRopeJump_placeZ[hotRopeJump_places[3]] * 100.0;
    hotRopeJump_players[3].speed = 20;
    hotRopeJump_players[3].bounceSound = 0;
    if (hotRopeJump_places[3] == 3) {
        Hu3DModelLightCreate(obj->model[0], 0);
        Hu3DModelLightColorSet(obj->model[0], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[0], 10.0f, 0.0f, 0.0f);
        hotRopeJump_lightModel = obj->model[0];
    }
    if (!(gPlayers[3].flags & PLAYER_IS_CPU)) {
        hotRopeJump_humanNum++;
        if (hotRopeJump_isCoaster != 0) {
            hotRopeJump_coasterPlayer = 3;
        }
    }
    hotRopeJump_JumpBake(obj, MG_MOTION_JUMP);
}

// Loads a player and its motions.
void hotRopeJump_PlayerInit(omObjData *obj, s32 no) {
    s32 files[2][2];
    MgPlayerData *player;
    s32 dir;
    s32 file;
    s32 kind;

    files[0][0] = 0x4E;
    files[0][1] = 0x4F;
    files[1][0] = 0x55;
    files[1][1] = 0x56;
    dir = CharFileNoTbl[gPlayers[no].character].motionDir;
    file = CharFileNoTbl[gPlayers[no].character].model[0];
    MgShadowTypeSet(0);
    MgPlayerCreate(obj, dir, file, no, 0x4B9, 0x6B9);
    obj->func = hotRopeJump_PlayerMain;
    player = obj->data;
    player->hitFunc = NULL;
    player->playerNo = no;
    if (gPlayers[no].flags & PLAYER_IS_CPU) {
        hotRopeJump_comPlayers |= 1 << no;
    }
    obj->model[3] = ModelRead3(7, 0x68D);
    obj->model[4] = ModelRead3(8, 0x68D);
    MgPlayerMotionRegister(obj, MG_MOTION_IDLE, dir, 1, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_WALK, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_RUN, dir | 2, 1, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_JUMP, dir | 4, 1, 19);
    kind = rand8() & 1;
    MgPlayerMotionRegister(obj, MOTION_WIN, dir | files[0][kind], 1, 999);
    hotRopeJump_endMotions[no].winFile = dir | files[0][kind];
    MgPlayerMotionRegister(obj, MOTION_LOSE, dir | files[1][kind], 1, 999);
    hotRopeJump_endMotions[no].loseFile = dir | files[1][kind];
    MgPlayerMotionRegister(obj, MG_MOTION_BRAKE, dir | 0xF, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_LAND, dir | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_HIT_FRONT, dir | 0x2F, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_HIT_BACK, dir | 0x30, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_GETUP_FRONT, dir | 0x32, 2, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_GETUP_BACK, dir | 0x33, 2, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_FREE, dir | 0x1C, 1, 0);
    MgPlayerMotionRegister(obj, 39, dir, 2, 0);
    MgObjTransSet(obj, 0.0f, 0.0f, 0.0f);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    MgPlayerMotionSet(obj, MG_MOTION_RUN);
    MgPlayerMotionUpdate(obj);
    MgPlayerHitFlagSet(obj, 0, 2);
}

// The rules: start, turns of the rope, winner and end.
void hotRopeJump_Main(omObjData *obj) {
    Vec pos;
    f32 screen[3];
    s32 names[4];
    RopePattern *pattern;
    f32 swing;
    f32 offset;
    s32 nameCount = 0;
    s32 i;

    if (hotRopeJump_exitTimer != 0) {
        if (hotRopeJump_exitTimer == 1) {
            obj->func = hotRopeJump_ExitCheck;
        }
        hotRopeJump_exitTimer--;
    } else if (omSysExitReq == 1 && hotRopeJump_state != ROPE_GAME_EXIT) {
        hotRopeJump_exitState = -1;
        hotRopeJump_exitTimer = 20;
        InitFadeOut(0, hotRopeJump_exitTimer);
        HuAudSeqFadeOut(hotRopeJump_exitTimer);
        HuAudFXFadeOutAll(hotRopeJump_exitTimer);
    }
    if (IS_PAUSED()) {
        return;
    }
    switch (hotRopeJump_state) {
        case ROPE_GAME_FADE_IN:
            if (WipeStatGet() == 0) {
                if (hotRopeJump_introTimer != 0) {
                    if (hotRopeJump_introTimer >= 50) {
                        hotRopeJump_state = ROPE_GAME_ENTER;
                        hotRopeJump_introTimer = 0;
                    }
                }
                hotRopeJump_introTimer++;
            }
            break;
        case ROPE_GAME_ENTER:
            hotRopeJump_introTimer++;
            if (hotRopeJump_isEnding != 0) {
                hotRopeJump_state = ROPE_GAME_START;
                hotRopeJump_isEnding = 0;
                hotRopeJump_introTimer = 0;
            }
            break;
        case ROPE_GAME_START:
            if (hotRopeJump_introTimer == 0) {
                GMesCreate(GMES_MES_START_A);
                PlayMusic(0x26);
                hotRopeJump_introTimer++;
            } else if (GMesStatGet() == 0) {
                hotRopeJump_state = ROPE_GAME_PLAY;
                hotRopeJump_introTimer = 30;
                hotRopeJump_RopeStart();
                hotRopeJump_speedTarget = hotRopeJump_lastSpeed = hotRopeJump_speed = hotRopeJump_patterns[0]->speed[0];
                hotRopeJump_lastDark = hotRopeJump_patterns[0]->dark;
                hotRopeJump_DarknessSet(hotRopeJump_patterns[0]->dark);
                hotRopeJump_dark = hotRopeJump_patterns[0]->dark;
                hotRopeJump_RopeSpeedSet(hotRopeJump_speed);
            }
            break;
        case ROPE_GAME_PLAY:
            if (hotRopeJump_musicSpeed == 0) {
                hotRopeJump_musicSpeed = hotRopeJump_musicStartSpeed = HuAudSeqTempoGet();
            }
            swing = hotRopeJump_segments[6].swing;
            if (swing >= 270.0f) {
                if (hotRopeJump_isTurnCounted == 0.0f) {
                    if (hotRopeJump_jumpCount < 255) {
                        hotRopeJump_jumpCount++;
                    }
                    pattern = hotRopeJump_patterns[hotRopeJump_patternNo];
                    if (pattern->count == -1) {
                        hotRopeJump_patternCount = 0;
                    } else if (++hotRopeJump_patternCount >= pattern->count) {
                        hotRopeJump_patternNo++;
                        pattern++;
                        hotRopeJump_patternCount = 0;
                    }
                    switch (pattern->type) {
                        case ROPE_SPEED_FIXED:
                            hotRopeJump_speedTarget = pattern->speed[0];
                            break;
                        case ROPE_SPEED_RANDOM:
                            hotRopeJump_speedTarget = pattern->speed[(u8)((u8)rand8() % 3)];
                            break;
                        case ROPE_SPEED_ADD:
                            hotRopeJump_speedTarget += pattern->speed[0];
                            break;
                        default: // ROPE_SPEED_MOSTLY_FIRST
                            if ((u8)((u8)rand8() % 100) < 75) {
                                hotRopeJump_speedTarget = pattern->speed[0];
                            } else {
                                hotRopeJump_speedTarget = pattern->speed[(rand8() & 1) + 1];
                            }
                            break;
                    }
                    if (hotRopeJump_speedTarget < 0.48) {
                        hotRopeJump_speedTarget = 0.48f;
                    } else if (hotRopeJump_speedTarget > 1.7) {
                        hotRopeJump_speedTarget = 1.7f;
                    }
                    if (hotRopeJump_musicSpeed != 0) {
                        if (hotRopeJump_lastDark < pattern->dark) {
                            hotRopeJump_musicSpeed += 5;
                            if (hotRopeJump_musicSpeed > 130) {
                                hotRopeJump_musicSpeed = 130;
                            }
                        } else if (hotRopeJump_lastSpeed < hotRopeJump_speedTarget) {
                            hotRopeJump_musicSpeed += 10;
                            if (hotRopeJump_musicSpeed > 130) {
                                hotRopeJump_musicSpeed = 130;
                            }
                        // Never reached: the ROM repeats the same comparison and keeps this branch
                        } else if (hotRopeJump_lastSpeed < hotRopeJump_speedTarget) {
                            hotRopeJump_musicSpeed -= 10;
                            if (hotRopeJump_musicSpeed < 105) {
                                hotRopeJump_musicSpeed = 105;
                            }
                        }
                        hotRopeJump_lastSpeed = hotRopeJump_speedTarget;
                        hotRopeJump_lastDark = pattern->dark;
                    }
                    hotRopeJump_DarknessSet(pattern->dark);
                    hotRopeJump_dark = pattern->dark;
                    if (hotRopeJump_humanNum == 0) {
                        for (i = 0; i < ROPE_PLAYER_MAX; i++) {
                            hotRopeJump_players[i].jumpMax = hotRopeJump_jumpCount + (u8)(rand8() & 3);
                        }
                        hotRopeJump_humanNum = -1;
                    }
                }
                hotRopeJump_speed = hotRopeJump_Approach(hotRopeJump_speed, hotRopeJump_speedTarget, 0.2f);
                hotRopeJump_isTurnCounted = 1.0f;
            } else if (swing < hotRopeJump_lastSwing) {
                hotRopeJump_speed = hotRopeJump_Approach(hotRopeJump_speed, hotRopeJump_speedTarget, 0.2f);
                hotRopeJump_RopeSpeedSet(hotRopeJump_speed);
                hotRopeJump_isTurnCounted = 0.0f;
                if (hotRopeJump_isEnding == 0 && hotRopeJump_jumpCount < 100) {
                    SprBankSet(hotRopeJump_digitGroup, 0, (s16)(hotRopeJump_jumpCount / 10));
                    SprBankSet(hotRopeJump_digitGroup, 1, (s16)(hotRopeJump_jumpCount % 10));
                }
                if (hotRopeJump_jumpCount >= hotRopeJump_coasterGoal && hotRopeJump_isCoaster != 0 && hotRopeJump_isEnding == 0) {
                    hotRopeJump_isCoasterDone = 1;
                    hotRopeJump_isEnding = 1;
                }
                if (hotRopeJump_isEnding != 0) {
                    GMesCreate(GMES_MES_FINISH_A);
                    HuAudSeqFadeOut(40);
                    if (hotRopeJump_isCoaster == 0) {
                        hotRopeJump_state = ROPE_GAME_FINISH;
                    } else {
                        hotRopeJump_state = ROPE_GAME_FINISH_COASTER;
                    }
                    hotRopeJump_RopeStop();
                    hotRopeJump_introTimer = 30;
                    if (hotRopeJump_fallenObj != NULL) {
                        hotRopeJump_CameraMoveTo(800.0f, hotRopeJump_fallenObj->trans.x, 200.0f, hotRopeJump_fallenObj->trans.z, -30.0f, -50.0f, 0.0f, 30);
                    }
                }
            }
            hotRopeJump_lastSwing = swing;
            break;
        case ROPE_GAME_FINISH:
            if (hotRopeJump_fallenObj != NULL && hotRopeJump_fallenObj->trans.y <= 180.0) {
                hotRopeJump_CameraMoveTo(1800.0f, 0.0f, 100.0f, 0.0f, -30.0f, -90.0f, 0.0f, 45);
                hotRopeJump_fallenObj = NULL;
            }
            hotRopeJump_CameraAdd(hotRopeJump_zoomStep, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            hotRopeJump_zoomStep = 0.0f;
            if (hotRopeJump_finishTimer == 0) {
                if (GMesStatGet() & GMES_STAT_DONE) {
                    if (hotRopeJump_aliveNum > 0) {
                        for (i = 0; i < ROPE_PLAYER_MAX; i++) {
                            if (hotRopeJump_WorkGet(MgPlayerObjs[i])->fallen == 0) {
                                gPlayers[i].coins_mg_bonus += 10;
                            }
                        }
                        PlayMusic(0x51);
                    } else {
                        PlayMusic(0x57);
                    }
                    for (i = 0; i < ROPE_DIGIT_MAX; i++) {
                        SprAttrSet(hotRopeJump_digitGroup, i, HUSPR_ATTR_DISPOFF);
                    }
                    for (i = 0; i < ROPE_PLAYER_MAX; i++) {
                        if (hotRopeJump_WorkGet(MgPlayerObjs[i])->fallen == 0) {
                            names[nameCount] = gPlayers[i].character;
                            nameCount++;
                        }
                    }
                    switch (hotRopeJump_aliveNum) {
                        case 4:
                            GMesCreate(GMES_MES_GREAT);
                            break;
                        case 3:
                            GMesCreate(GMES_MES_WINNERS_3, names[0], names[1], names[2]);
                            break;
                        case 2:
                            GMesCreate(GMES_MES_WINNERS_2, names[0], names[1]);
                            break;
                        case 1:
                            GMesCreate(GMES_MES_WINNER, names[0]);
                            break;
                        default:
                            GMesCreate(GMES_MES_DRAW);
                            break;
                    }
                    hotRopeJump_finishTimer++;
                }
            } else {
                if (hotRopeJump_finishTimer >= 120.0) {
                    HuAudFXFadeOutAll(40);
                    hotRopeJump_state = ROPE_GAME_EXIT;
                }
                hotRopeJump_finishTimer++;
            }
            break;
        case ROPE_GAME_FINISH_COASTER:
            if (hotRopeJump_fallenObj != NULL) {
                if (hotRopeJump_fallenObj->trans.y <= 180.0) {
                    hotRopeJump_CameraMoveTo(1800.0f, 0.0f, 100.0f, 0.0f, -30.0f, -90.0f, 0.0f, 45);
                    hotRopeJump_fallenObj = NULL;
                }
                hotRopeJump_CameraAdd(hotRopeJump_zoomStep, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                hotRopeJump_zoomStep = 0.0f;
            }
            if (hotRopeJump_finishTimer == 0) {
                for (i = 0; i < ROPE_PLAYER_MAX; i++) {
                    if (hotRopeJump_WorkGet(MgPlayerObjs[i])->fallen == 0) {
                        gPlayers[i].coins_mg_bonus += 10;
                    }
                }
                for (i = 0; i < ROPE_DIGIT_MAX; i++) {
                    SprAttrSet(hotRopeJump_digitGroup, i, HUSPR_ATTR_DISPOFF);
                }
            } else if (hotRopeJump_finishTimer >= 60.0) {
                hotRopeJump_state = ROPE_GAME_EXIT;
            }
            hotRopeJump_finishTimer++;
            break;
        case ROPE_GAME_EXIT:
            if (hotRopeJump_isCoaster == 0) {
                hotRopeJump_CameraAdd(hotRopeJump_zoomStep, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            }
            hotRopeJump_zoomStep = 0.0f;
            hotRopeJump_exitState = -1;
            HuAudSeqFadeOut(40);
            if (hotRopeJump_isCoaster != 0) {
                HuAudFXFadeOutAll(40);
            }
            InitFadeOut(0, 20);
            obj->func = hotRopeJump_ExitCheck;
            break;
    }
    if (hotRopeJump_fallenObj != NULL) {
        pos.x = hotRopeJump_fallenObj->trans.x;
        pos.y = hotRopeJump_fallenObj->trans.y > 180.0 ? hotRopeJump_fallenObj->trans.y + 180.0 : 180.0f;
        pos.z = hotRopeJump_fallenObj->trans.z;
        hotRopeJump_ScreenPosGet(0, &pos, screen);
        if (screen[1] < 48.0f) {
            offset = -(screen[1] - 48.0f) / 24.0f;
            hotRopeJump_CameraAdd(0.0f, 0.0f, offset * 10.0f, 0.0f, offset * 1.25, 0.0f, 0.0f);
        } else if (screen[1] > 184.0f) {
            offset = -(screen[1] - 184.0f) / 24.0f;
            hotRopeJump_CameraAdd(0.0f, 0.0f, offset * 10.0f, 0.0f, offset * 1.25, 0.0f, 0.0f);
        }
        if (screen[0] < 56.0f) {
            offset = (screen[0] - 56.0f) / 28.0f;
            hotRopeJump_CameraAdd(0.0f, 0.0f, 0.0f, offset, 0.0f, 0.0f, 0.0f);
        } else if (screen[0] > 272.0f) {
            offset = (screen[0] - 264.0f) / 28.0f;
            hotRopeJump_CameraAdd(0.0f, 0.0f, 0.0f, offset, 0.0f, 0.0f, 0.0f);
        }
    }
    hotRopeJump_EffectDraw();
    if (hotRopeJump_state >= ROPE_GAME_PLAY) {
        hotRopeJump_CameraUpdate(obj);
    }
}

// Runs the player each frame.
void hotRopeJump_PlayerMain(omObjData *obj) {
    u16 press = 0;
    MgPlayerData *player = obj->data;
    u16 hold = 0;
    RopePlayer *rope = hotRopeJump_WorkGet(obj);
    f32 rotY = obj->rot.y;
    s8 pad = player->padNo;
    u16 jumpTime = hotRopeJump_jumpTimes[player->playerNo];
    s32 state = MgPlayerStateGet(obj);
    Vec old;
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    s32 hit;

    x = obj->trans.x;
    old.x = x;
    y = obj->trans.y;
    old.y = y;
    z = obj->trans.z;
    old.z = z;
    if (!(gPlayers[player->playerNo].flags & PLAYER_IS_CPU) && hotRopeJump_state == ROPE_GAME_PLAY) {
        press = HuPadBtnDown[pad];
        hold = HuPadBtn[pad];
    }
    switch (hotRopeJump_state) {
        case ROPE_GAME_FADE_IN:
            rope->unk4A = 0;
            rope->unk48 = 0;
            rope->smokeTime = 0;
            rope->state = ROPE_ENTER_RUN;
            rope->fallen = 0;
            if (gPlayers[player->playerNo].flags & PLAYER_IS_CPU) {
                if (hotRopeJump_humanNum != 0) {
                    rope->jumpMax = (u8)((u8)rand8() % 10) + 5 + gPlayers[player->playerNo].cpu_difficulty * 10;
                } else {
                    rope->jumpMax = (u8)((u8)rand8() % 7) + 3;
                    if (player->playerNo == 3) {
                        hotRopeJump_humanNum = -1;
                    }
                }
            }
            rope->flags = ROPE_PLAYER_ENTER;
            rotY = atan2df(rope->target.x - obj->trans.x, rope->target.z - obj->trans.z);
            break;
        case ROPE_GAME_ENTER:
            switch (rope->state) {
                case ROPE_ENTER_RUN:
                    if ((x - rope->target.x) * (x - rope->target.x) + (z - rope->target.z) * (z - rope->target.z) <= 22500.0) {
                        rope->speed = 10;
                        rope->state = ROPE_ENTER_BRAKE;
                        MgPlayerMotionSet(obj, MG_MOTION_BRAKE);
                        rope->move.x = sindf(rotY) * 0.7 * 100.0;
                        rope->move.z = cosdf(rotY) * 0.7 * 100.0;
                        HuAudFXPlayPlayerChecked(hotRopeJump_brakeVoices[gPlayers[player->playerNo].character], player->padNo);
                    }
                    break;
                case ROPE_ENTER_BRAKE:
                    MgPlayerEffectPlay(obj, MG_EFFECT_BRAKE, x + rope->move.x, y, z + rope->move.z, 0.0f, rotY + 180.0f);
                    if ((x - rope->target.x) * (x - rope->target.x) + (z - rope->target.z) * (z - rope->target.z) <= 100.0) {
                        rope->speed = 0;
                        rope->state = ROPE_ENTER_TURN;
                        x = rope->target.x;
                        y = rope->target.y;
                        z = rope->target.z;
                        rope->flags = ROPE_PLAYER_STAND;
                        hotRopeJump_MotionSet(obj, MG_MOTION_IDLE);
                    }
                    break;
                case ROPE_ENTER_TURN:
                    MgModelMotionEndHide(((u8 *)obj->model)[9]);
                    if (fabs(rotY) <= 2.0) {
                        hotRopeJump_readyPlayers |= 1 << player->playerNo;
                        rotY = 0.0f;
                    } else {
                        rotY -= 2.0;
                    }
                    break;
            }
            x += sindf(rotY) * rope->speed;
            z += cosdf(rotY) * rope->speed;
            if (hotRopeJump_readyPlayers == 0xF) {
                hotRopeJump_isEnding = 1;
            }
            break;
        case ROPE_GAME_PLAY:
            if ((gPlayers[player->playerNo].flags & PLAYER_IS_CPU) && rope->jumpMax < hotRopeJump_jumpCount) {
                rope->miss = 1;
            }
            hit = hotRopeJump_RopeHitCheck(obj);
            if (hit == ROPE_HIT && rope->fallen == 0) {
                player->velY = 60.0f;
                rope->fallen = 1;
                rope->smokeTime = 1;
                rope->fallPos.x = x;
                rope->fallPos.y = 0.0f;
                rope->fallPos.z = z;
                rope->flags = ROPE_PLAYER_FALL;
                hotRopeJump_MotionSet(obj, MG_MOTION_FREE);
                hotRopeJump_aliveNum--;
                if (hotRopeJump_aliveNum < 2 && hotRopeJump_isCoaster == 0) {
                    hotRopeJump_isEnding = 1;
                } else {
                    if (hotRopeJump_musicSpeed != 0 && hotRopeJump_aliveNum >= 2) {
                        hotRopeJump_musicSpeed += 5;
                        if (hotRopeJump_musicSpeed > 130) {
                            hotRopeJump_musicSpeed = 130;
                        }
                    }
                    if (!(gPlayers[player->playerNo].flags & PLAYER_IS_CPU)) {
                        hotRopeJump_humanNum--;
                    }
                    if (hotRopeJump_coasterPlayer == player->playerNo && hotRopeJump_isCoaster != 0) {
                        hotRopeJump_isEnding = 1;
                    }
                }
                HuAudFXPlayPlayerChecked(0x16D, player->playerNo);
                omVibrate(player->playerNo, 30, 0, 30);
                CharFXPlay(0x111, gPlayers[player->playerNo].character);
            } else {
                if (hit != ROPE_HIT_NONE && (gPlayers[player->playerNo].flags & PLAYER_IS_CPU)) {
                    if ((hotRopeJump_comPlayers != 0xF || (rand8() & 3)) && rope->miss == 0) {
                        press |= A_BUTTON;
                    }
                    hold |= A_BUTTON;
                }
                if (hold & A_BUTTON) {
                    if ((press & A_BUTTON) && (rope->flags & ROPE_PLAYER_STAND)) {
                        if (hotRopeJump_MotionSet(obj, MG_MOTION_JUMP) != 0) {
                            player->velY = -MgJumpSpeed * 0.55;
                            rope->flags = ROPE_PLAYER_JUMP;
                            jumpTime++;
                            HuAudFXPlayPlayerChecked(hotRopeJump_jumpVoices[gPlayers[player->playerNo].character], player->padNo);
                        }
                    } else if (jumpTime != 0) {
                        if (jumpTime < 8) {
                            jumpTime++;
                            player->velY -= MgJumpSpeed * 0.075;
                        } else {
                            jumpTime = 0;
                        }
                    }
                } else if (jumpTime != 0) {
                    jumpTime = 0;
                }
                hotRopeJump_jumpTimes[player->playerNo] = jumpTime;
            }
            break;
        case ROPE_GAME_FINISH:
        case ROPE_GAME_EXIT:
            if ((GMesStatGet() & GMES_STAT_DONE) && rope->fallen == 0 && (rope->flags & ROPE_PLAYER_STAND)) {
                rotY = CRot.y;
                player->angle = rotY;
                hotRopeJump_MotionSet(obj, MOTION_WIN);
                rope->flags = ROPE_PLAYER_WIN;
                CharVoicePlay(hotRopeJump_endMotions[player->playerNo].winFile);
            }
            break;
    }
    switch (rope->flags & 0xF) {
        case ROPE_PLAYER_JUMP:
            y += FALL_STEP(player, player->velY);
            player->velY += MgGravity;
            if (y <= 0.0) {
                player->velY = 1000.0f;
                hotRopeJump_MotionSet(obj, MG_MOTION_LAND);
                rope->flags = ROPE_PLAYER_LAND;
                y = 0.0f;
            }
            break;
        case ROPE_PLAYER_LAND:
            if (state & MG_STATE_END) {
                hotRopeJump_MotionSet(obj, MG_MOTION_IDLE);
                rope->flags = ROPE_PLAYER_STAND;
            }
            break;
        case ROPE_PLAYER_FALL:
            y += player->velY;
            player->velY -= 5.0;
            if (rope->flags & ROPE_PLAYER_BOUNCED) {
                x = old.x + 30.0;
                rotY = atan2df(x - old.x, z - old.z);
                player->angle = rotY;
            }
            if (y <= 0.0) {
                y = 0.0f;
                player->velY = 40.0f;
                rope->flags |= ROPE_PLAYER_BOUNCED;
                HuAudFXPlayPlayerChecked(hotRopeJump_bounceSounds[rope->bounceSound], player->padNo);
                if (rope->bounceSound < 4) {
                    rope->bounceSound++;
                }
                if (x > 2000.0 || x < -1500.0) {
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    rope->flags = ROPE_PLAYER_OUT;
                }
            }
            if (!(rope->smokeTime & 3)) {
                hotRopeJump_SmokeCreate(x, y, z);
            }
            rope->smokeTime = (s16)(rope->smokeTime + 1) % 240;
            break;
    }
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->rot.y = rotY;
    scale = 1.0 - y / 2000.0;
    Hu3DModelPosSet(obj->model[1], x, 0.0f, z);
    Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    hotRopeJump_JumpBakeUpdate(obj, rope);
    MgPlayerMotionUpdate(obj);
}

// Leaves a cloud of smoke behind a player who flies away.
void hotRopeJump_SmokeCreate(f32 x, f32 y, f32 z) {
    s16 effect = hotRopeJump_EffectCreate(hotRopeJump_smokeAnim, ROPE_EFFECT_ONCE | 0x8);

    if (effect != -1) {
        hotRopeJump_EffectPosSet(effect, x, y, z);
        hotRopeJump_EffectScaleSet(effect, 3.0f, 3.0f, 1.0f);
        hotRopeJump_EffectColorSet(effect, 0xC0, 0xC0, 0xC0, 0xFF);
        hotRopeJump_EffectSpeedSet(effect, 4.0f);
    }
}

// Computes the jump of a player ahead.
void hotRopeJump_JumpBake(omObjData *obj, s32 motion) {
    RopePlayer *rope = hotRopeJump_WorkGet(obj);
    u8 oldMotion = HmfModelData[obj->model[0]].motionNo;

    HmfModelData[obj->model[0]].motionNo = HmfModelData[obj->motion[motion]].motionNo;
    rope->anim = Hu3DMotionBake(obj->model[0], 2);
    HmfModelData[obj->model[0]].motionNo = oldMotion;
    rope->animOn = 0;
    rope->motion = HmfModelData[obj->motion[motion]].motionNo;
}

// Plays the jump that was computed ahead. animOn is never set, so the normal motion plays instead.
void hotRopeJump_JumpBakeUpdate(omObjData *obj, RopePlayer *rope) {
    f64 time;
    u16 frame;
    HmfModel *model = &HmfModelData[obj->model[0]];

    if (rope->animOn == 1 && rope->anim != NULL) {
        model->motionTime += 2.0;
        if (model->motionTime >= rope->anim->length) {
            model->motionTime = rope->anim->length - 1;
        }
        time = model->motionTime; frame = time;
        Hu3DMotionBakeSet(obj->model[0], rope->anim, frame);
    }
}

// Collects the positions of the parts of a model.
void hotRopeJump_NodePosGet(HmfData *hmf, Vec *pos, s16 no) {
    HmfNodeData *node = &hmf->nodes[no];
    s32 i;

    for (i = 0; i < node->childNum; i++) {
        s16 child = node->children[i];

        if (child & 0x8000) {
            if (child != -1) {
                hotRopeJump_NodePosGet(hmf, pos, child & 0x7FFF);
            }
        } else {
            Hu3DMtxCopy(node->mtx, pos++);
        }
    }
}

// Changes the motion of a player.
s16 hotRopeJump_MotionSet(omObjData *obj, s32 motion) {
    RopePlayer *rope = hotRopeJump_WorkGet(obj);
    HmfModel *model = &HmfModelData[obj->model[0]];
    MgPlayerData *player = obj->data;

    if (rope->animOn != 0) {
        rope->animOn = 0;
        model->motionNo = rope->motion;
        player->loopCount = 0xFFFF;
    }
    return MgPlayerMotionSet(obj, motion);
}

// Starts to work out a motion in advance.
HmfBakedMotion *hotRopeJump_MotionBake(s16 model, s16 step) {
    HmfData *hmf = HmfModelData[model].hmf;
    Hu3DMotionInfo *s = &Hu3DMotionData[HmfModelData[model].motionNo];
    HmfBakedMotion *p = HuMemMemoryAllocPerm(sizeof(HmfBakedMotion));

    p->mtx = HuMemMemoryAllocPerm(((s->length + step) / step) * (s32)sizeof(Mtx) * hmf->nodeNum);
    p->mtxNo = HuMemMemoryAllocPerm(hmf->nodeNum * sizeof(s16));
    p->length = s->length;
    p->step = step;
    hotRopeJump_MotionBakeMain(model, step, p, -1);
    return p;
}

// Works out a motion in advance.
void hotRopeJump_MotionBakeMain(s16 model, s16 step, HmfBakedMotion *anim, s16 part) {
    HmfData *hmf = HmfModelData[model].hmf;
    Hu3DMotionInfo *s = &Hu3DMotionData[HmfModelData[model].motionNo];
    s16 i;

    hotRopeJump_bakeMtx = anim->mtx;
    hotRopeJump_bakeNodes = anim->mtxNo;
    hotRopeJump_bakeMtxNo = 0;
    guMtxIdentF(Hu3DMtxStack[0]);
    for (i = 0; i < s->length; i += step) {
        Hu3DMotionExec(hmf, i, s, 1);
        Hu3DMtxStackNo = 0;
        hotRopeJump_MotionBakeNode(hmf, 0, part);
    }
}

// Works out the motion of one part of a model.
void hotRopeJump_MotionBakeNode(HmfData *hmf, s16 no, s16 part) {
    HmfNodeData *node = &hmf->nodes[no];
    f32 mtx[4][4];
    s8 changed = 0;
    s16 i;

    HuMtxIdentF(mtx);
    if (node->pos.x != 0.0f || node->pos.y != 0.0f || node->pos.z != 0.0f) {
        Hu3DMtxTransApply(mtx, node->pos.x, node->pos.y, node->pos.z);
        changed = 1;
    }
    if (node->rot.x != 0.0f || node->rot.y != 0.0f || node->rot.z != 0.0f) {
        Hu3DMtxRotApply(mtx, node->rot.x, node->rot.y, node->rot.z);
        changed = 1;
    }
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f) {
        Hu3DMtxScaleApply(mtx, node->scale.x, node->scale.y, node->scale.z);
        changed = 1;
    }
    if (changed) {
        Hu3DMtxStackNo++;
        Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    if (hotRopeJump_bakeMtxNo < hmf->nodeNum) {
        ((s16 *)hotRopeJump_bakeNodes)[no] = hotRopeJump_bakeMtxNo;
    }
    if (part == -1 || part == no) {
        Hu3DMtxCopy((f32(*)[4])((Mtx *)hotRopeJump_bakeMtx + hotRopeJump_bakeMtxNo++), Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    for (i = 0; i < node->childNum; i++) {
        if ((node->children[i] & 0x8000) && node->children[i] != -1) {
            hotRopeJump_MotionBakeNode(hmf, node->children[i] & 0x7FFF, part);
        }
    }
    if (changed) {
        Hu3DMtxStackNo--;
    }
}

// Finds the part of the rope over a player and checks if it hits. A computer player jumps on ROPE_HIT_SOON.
s32 hotRopeJump_RopeHitCheck(omObjData *obj) {
    RopeSegment *segment = hotRopeJump_segments;
    f32 x;
    f32 y;
    f32 z;
    f32 t;
    f64 dist;
    f32 px;
    f32 py;
    f32 pz;
    f64 limit;
    s32 i;

    for (i = 0; i < ROPE_SEGMENT_MAX - 1; i++, segment++) {
        t = -((segment->pos.x - obj->trans.x) * segment->dir.x + segment->dir.y * (segment->pos.y - (obj->trans.y + 50.0)) + (segment->pos.z - obj->trans.z) * segment->dir.z)
            / (segment->dir.x * segment->dir.x + segment->dir.y * segment->dir.y + segment->dir.z * segment->dir.z);
        if (t < 1.0 && t >= 0.0) {
            break;
        }
    }
    if (i == ROPE_SEGMENT_MAX - 1) {
        return ROPE_HIT_NONE;
    }
    px = t * segment->dir.x + segment->pos.x;
    py = t * segment->dir.y + segment->pos.y;
    pz = t * segment->dir.z + segment->pos.z;
    x = px - obj->trans.x;
    y = py - (obj->trans.y + 50.0);
    z = pz - obj->trans.z;
    dist = x * x + y * y + z * z;
    limit = hotRopeJump_dark == 0.0 ? 2500.0 : 1600.0;
    if (dist <= limit) {
        return ROPE_HIT;
    }
    if (segment->swing >= 225.0 - hotRopeJump_speed * 7.5 && segment->swing <= 270.0f) {
        return ROPE_HIT_SOON;
    }
    return ROPE_HIT_NONE;
}

// Puts the player settings back and frees the memory.
void hotRopeJump_Cleanup(void) {
    s32 i;

    hotRopeJump_StageKill();
    MgSpeedMax = hotRopeJump_oldMaxSpeed;
    MgJumpSpeed = hotRopeJump_oldJumpSpeed;
    MgGravity = hotRopeJump_oldGravity;
    MgFallTimeMax = hotRopeJump_oldFallTimeMax;
    for (i = 0; i < ROPE_PLAYER_MAX; i++) {
        if (hotRopeJump_players[i].anim != NULL) {
            Hu3DMotionBakeKill(hotRopeJump_players[i].anim);
        }
    }
    hotRopeJump_EffectKill();
}

// Stores a pointer to the work in the four bytes of the object.
void hotRopeJump_WorkSet(omObjData *obj, RopePlayer *rope) {
    obj->work[0] = (u32)rope >> 24;
    obj->work[1] = (u32)rope >> 16;
    obj->work[2] = (u32)rope >> 8;
    obj->work[3] = (u32)rope;
}

// Work of a player.
RopePlayer *hotRopeJump_WorkGet(omObjData *obj) {
    return (RopePlayer *)((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}

// Sets up the particle effects.
void hotRopeJump_EffectInit(u8 count) {
    s16 i;

    hotRopeJump_effectMax = count;
    for (i = 0; i < ROPE_BUFFER_MAX; i++) {
        hotRopeJump_effectVtx[i] = HuMemMemoryAllocPerm(hotRopeJump_effectMax * sizeof(Vtx[8]));
        hotRopeJump_effectDl[i] = HuMemMemoryAllocPerm(hotRopeJump_effectMax * sizeof(Gfx[32]));
        hotRopeJump_effectModelDl[i] = HuMemMemoryAllocPerm(hotRopeJump_effectMax * sizeof(Gfx[20]));
    }
    hotRopeJump_effectModel = Hu3DDisplayListModelCreate(0x419, hotRopeJump_effectModelDl[0], 4);
    hotRopeJump_effects = HuMemMemoryAllocPerm(hotRopeJump_effectMax * sizeof(RopeEffect));
    for (i = 0; i < hotRopeJump_effectMax; i++) {
        RopeEffect *effect = &hotRopeJump_effects[i];

        effect->dl = ROPE_EFFECT_FREE;
        effect->type = 0;
        effect->flags = 0;
        effect->anim = 0;
        effect->a = effect->r = effect->g = effect->b = 0xFF;
        effect->time = 0.0f;
        effect->pattern = 0;
        effect->tick = 0;
        effect->speed = 1.0f;
        effect->pos.x = effect->pos.y = effect->pos.z = 0.0f;
        effect->scale.x = effect->scale.y = 0.0f;
    }
}

// Creates a particle effect.
s16 hotRopeJump_EffectCreate(s16 anim, u8 flags) {
    s16 i;

    for (i = 0; i < hotRopeJump_effectMax; i++) {
        if (hotRopeJump_effects[i].dl == ROPE_EFFECT_FREE) {
            break;
        }
    }
    if (i < hotRopeJump_effectMax) {
        hotRopeJump_effects[i].dl = NULL;
        hotRopeJump_effects[i].anim = anim;
        hotRopeJump_effects[i].flags = flags;
        return i;
    }
    return -1;
}

// Sets the speed of an effect.
void hotRopeJump_EffectSpeedSet(s16 no, f32 speed) {
    RopeEffect *effect = &hotRopeJump_effects[no];

    effect->speed = speed;
}

// Sets the position of an effect.
void hotRopeJump_EffectPosSet(s16 no, f32 x, f32 y, f32 z) {
    RopeEffect *effect = &hotRopeJump_effects[no];

    effect->pos.x = x;
    effect->pos.y = y;
    effect->pos.z = z;
}

// Sets the size of an effect.
void hotRopeJump_EffectScaleSet(s16 no, f32 x, f32 y, f32 z) {
    RopeEffect *effect = &hotRopeJump_effects[no];

    effect->scale.x = x;
    effect->scale.y = y;
    effect->scale.z = z;
}

// Adds flags to an effect.
void hotRopeJump_EffectAttrSet(s16 no, s32 flags) {
    RopeEffect *effect = &hotRopeJump_effects[no];

    effect->flags |= flags;
}

// Sets the color of an effect.
void hotRopeJump_EffectColorSet(s16 no, u8 r, u8 g, u8 b, s32 a) {
    RopeEffect *effect = &hotRopeJump_effects[no];

    effect->r = r;
    effect->g = g;
    effect->b = b;
    effect->a = a;
}

// Removes an effect.
void hotRopeJump_EffectReset(s16 no) {
    RopeEffect *effect = &hotRopeJump_effects[no];

    effect->dl = ROPE_EFFECT_FREE;
    effect->hmf = NULL;
    effect->type = 0;
    effect->flags = 0;
    effect->anim = 0;
    effect->a = effect->r = effect->g = effect->b = 0xFF;
    effect->time = 0.0f;
    effect->pattern = 0;
    effect->tick = 0;
    effect->pos.x = effect->pos.y = effect->pos.z = 0.0f;
    effect->scale.x = effect->scale.y = effect->scale.z = 0.0f;
    effect->speed = 1.0f;
}

// Builds the draw commands of all effects and changes their pictures.
void hotRopeJump_EffectGfxBuild(void) {
    Vtx *vtx = hotRopeJump_effectVtx[hotRopeJump_bufferNo];
    Gfx *gfx = hotRopeJump_effectDl[hotRopeJump_bufferNo];
    RopeEffect *effect;
    HuSprRes *sprite;
    HuSprBitmap *frame;
    HuSprCelAnm *cel;
    s16 no;
    s16 i;
    s16 width;
    s16 height;
    s16 x;
    s16 y;
    s16 bottom;
    s32 count;
    s32 delay;

    for (no = 0; no < hotRopeJump_effectMax; no++) {
        effect = &hotRopeJump_effects[no];
        if (effect->dl == ROPE_EFFECT_FREE || effect->type != 0) {
            continue;
        }
        if (effect->flags & ROPE_EFFECT_HIDE) {
            effect->dl = NULL;
            continue;
        }
        effect->dl = gfx;
        gDPPipeSync(gfx++);
        sprite = HuSprResTbl[(u16)effect->anim];
        if (sprite->pixelBits & 0x8000) {
            gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            gDPSetBlendColor(gfx++, 0, 0, 0, 1);
            gDPSetPrimColor(gfx++, 0, 0, effect->r, effect->g, effect->b, effect->a);
        } else if (effect->a == 0xFF) {
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2);
            gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        } else {
            gDPSetBlendColor(gfx++, 0, 0, 0, 0);
            gDPSetPrimColor(gfx++, 0, 0, effect->r, effect->g, effect->b, effect->a);
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            gDPSetCombineLERP(gfx++, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
        }
        gDPSetTextureFilter(gfx++, hotRopeJump_effectFilters[(effect->flags & ROPE_EFFECT_FILTER) >> 3]);
        frame = &sprite->images[effect->pattern];
        width = frame->width;
        height = frame->height;
        if (sprite->pixelBits & 0x8000) {
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            gDPLoadTextureBlock_4b(gfx++, frame->pixels, G_IM_FMT_I, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, ROPE_TILE_MASK(width), ROPE_TILE_MASK(height), G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            if (sprite->pixelBits <= 16) {
                gDPLoadTLUT_pal16(gfx++, 0, sprite->palette);
                gDPLoadTextureBlock_4b(gfx++, frame->pixels, G_IM_FMT_CI, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, ROPE_TILE_MASK(width), ROPE_TILE_MASK(height), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTLUT_pal256(gfx++, sprite->palette);
                gDPLoadTextureBlock(gfx++, frame->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, ROPE_TILE_MASK(width), ROPE_TILE_MASK(height), G_TX_NOLOD, G_TX_NOLOD);
            }
        }
        gSPVertex(gfx++, osVirtualToPhysical(vtx), 4, 0);
        gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
        bottom = -height;
        x = -frame->centerX;
        y = frame->centerY;
        vtx->n.ob[0] = x;
        vtx->n.ob[1] = y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = 0;
        vtx->n.tc[1] = 0;
        vtx->n.a = 0xFF;
        vtx++;
        vtx->n.ob[0] = x;
        vtx->n.ob[1] = bottom + y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = 0;
        vtx->n.tc[1] = (-bottom - 1) << 5;
        vtx->n.a = 0xFF;
        vtx++;
        vtx->n.ob[0] = width + x;
        vtx->n.ob[1] = bottom + y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = (width - 1) << 5;
        vtx->n.tc[1] = (-bottom - 1) << 5;
        vtx->n.a = 0xFF;
        vtx++;
        vtx->n.ob[0] = width + x;
        vtx->n.ob[1] = y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = (width - 1) << 5;
        vtx->n.tc[1] = 0;
        vtx->n.a = 0xFF;
        vtx++;
        gDPSetTextureFilter(gfx++, hotRopeJump_effectFilters[Hu3DFilterMode]);
        gSPEndDisplayList(gfx++);
        if (effect->flags & ROPE_EFFECT_STOP) {
            continue;
        }
        if (sprite->anims != NULL) {
            cel = *sprite->anims;
            delay = (s16)cel->frames[effect->pattern].time;
            count = cel->frameNum;
        } else {
            delay = 8;
            count = sprite->imageNum;
        }
        for (i = 0; i < 2; i++) {
            effect->time += effect->speed;
            if (delay < effect->time) {
                effect->pattern++;
                effect->time -= delay;
                if (effect->pattern + 1 >= count) {
                    if (effect->flags & ROPE_EFFECT_HIDE_END) {
                        hotRopeJump_EffectAttrSet(no, ROPE_EFFECT_HIDE);
                        break;
                    }
                    if (effect->flags & ROPE_EFFECT_ONCE) {
                        hotRopeJump_EffectReset(no);
                        break;
                    }
                    if ((effect->flags & ROPE_EFFECT_KEEP) || delay != -1) {
                        effect->pattern--;
                        break;
                    }
                    effect->pattern = 0;
                }
            }
        }
    }
}

// Draws all effects.
void hotRopeJump_EffectDraw(void) {
    Mtx view;
    f32 mtx[4][4];
    f32 inverse[4][4];
    f32 scale[4][4];
    Gfx *gfx;
    Mtx *effectMtx;
    s32 i;

    hotRopeJump_bufferNo = (hotRopeJump_bufferNo + 1) % ROPE_BUFFER_MAX;
    hotRopeJump_EffectGfxBuild();
    *HmfModelData[hotRopeJump_effectModel].hmf->dispList = hotRopeJump_effectModelDl[hotRopeJump_bufferNo];
    gfx = hotRopeJump_effectModelDl[hotRopeJump_bufferNo];
    effectMtx = hotRopeJump_effectMtx[hotRopeJump_bufferNo];
    view = gCameraList[0].mtxs[Hu3DCamBufNo].lookAtMtx;
    gSPClearGeometryMode(gfx++, G_CULL_BACK | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER);
    for (i = 0; i < hotRopeJump_effectMax; i++) {
        RopeEffect *effect = &hotRopeJump_effects[i];

        if (effect->dl != ROPE_EFFECT_FREE && !(effect->flags & ROPE_EFFECT_HIDE)) {
            guMtxL2F(mtx, &view);
            Hu3DMtxTransApply(mtx, effect->pos.x, effect->pos.y, effect->pos.z);
            Hu3DMtxScaleApply(mtx, effect->scale.x, effect->scale.y, effect->scale.z);
            if (effect->type == 0) {
                scale[0][0] = effect->scale.x;
                scale[1][1] = effect->scale.y;
                scale[2][2] = effect->scale.z;
                scale[3][3] = 1.0f;
                scale[0][1] = scale[0][2] = scale[0][3] = scale[1][0] = scale[1][2] = scale[1][3] = scale[2][0] = scale[2][1] = scale[2][3] = scale[3][0] = scale[3][1] = scale[3][2] = 0.0f;
                Hu3DMtxRotCancel(mtx, inverse);
                Hu3DMtxCat(scale, inverse, mtx);
            } else {
                gSPSegment(gfx++, 1, osVirtualToPhysical(effect->hmf->vtxBuf[Hu3DBufNo]));
            }
            HuMtxF2L(mtx, effectMtx);
            gSPMatrix(gfx++, osVirtualToPhysical(effectMtx++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(gfx++, effect->dl);
        }
    }
    gSPMatrix(gfx++, osVirtualToPhysical(&view), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPEndDisplayList(gfx++);
}

// Frees the memory of the effects.
void hotRopeJump_EffectKill(void) {
    s32 i;

    HuMemMemoryFreePerm(hotRopeJump_effects);
    for (i = 0; i < ROPE_BUFFER_MAX; i++) {
        HuMemMemoryFreePerm(hotRopeJump_effectDl[i]);
        HuMemMemoryFreePerm(hotRopeJump_effectVtx[i]);
        HuMemMemoryFreePerm(hotRopeJump_effectModelDl[i]);
    }
}

// Sets the camera.
void hotRopeJump_CameraSet(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ) {
    hotRopeJump_cameraTimer = hotRopeJump_cameraTime = 0;
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    hotRopeJump_cameraZoom = zoom;
    hotRopeJump_cameraRot.x = rotX;
    hotRopeJump_cameraRot.y = rotY;
    hotRopeJump_cameraRot.z = rotZ;
    hotRopeJump_cameraPos.x = x;
    hotRopeJump_cameraPos.y = y;
    hotRopeJump_cameraPos.z = z;
}

// Starts a camera move to a new view.
void hotRopeJump_CameraMoveTo(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, s16 time) {
    hotRopeJump_cameraZoomTarget = zoom;
    hotRopeJump_cameraPosTarget.x = x;
    hotRopeJump_cameraPosTarget.y = y;
    hotRopeJump_cameraPosTarget.z = z;
    hotRopeJump_cameraRotTarget.x = rotX;
    hotRopeJump_cameraRotTarget.y = rotY;
    hotRopeJump_cameraRotTarget.z = rotZ;
    if (hotRopeJump_cameraTimer != 0) {
        hotRopeJump_CameraMoveFromHere();
    }
    hotRopeJump_cameraTimer = hotRopeJump_cameraTime = time;
}

// Moves the camera, and the current camera move with it.
void hotRopeJump_CameraAdd(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ) {
    CZoom += zoom;
    hotRopeJump_cameraZoom += zoom;
    hotRopeJump_cameraZoomTarget += zoom;
    CRot.x += rotX;
    CRot.y += rotY;
    CRot.z += rotZ;
    hotRopeJump_cameraRot.x += rotX;
    hotRopeJump_cameraRot.y += rotY;
    hotRopeJump_cameraRot.z += rotZ;
    hotRopeJump_cameraRotTarget.x += rotX;
    hotRopeJump_cameraRotTarget.y += rotY;
    hotRopeJump_cameraRotTarget.z += rotZ;
    Center.x += x;
    Center.y += y;
    Center.z += z;
    hotRopeJump_cameraPos.x += x;
    hotRopeJump_cameraPos.y += y;
    hotRopeJump_cameraPos.z += z;
    hotRopeJump_cameraPosTarget.x += x;
    hotRopeJump_cameraPosTarget.y += y;
    hotRopeJump_cameraPosTarget.z += z;
}

// Ends a camera move: the next one starts where it was going.
void hotRopeJump_CameraMoveEnd(void) {
    hotRopeJump_cameraZoom = hotRopeJump_cameraZoomTarget;
    hotRopeJump_cameraRot.x = hotRopeJump_cameraRotTarget.x;
    hotRopeJump_cameraRot.y = hotRopeJump_cameraRotTarget.y;
    hotRopeJump_cameraRot.z = hotRopeJump_cameraRotTarget.z;
    hotRopeJump_cameraPos.x = hotRopeJump_cameraPosTarget.x;
    hotRopeJump_cameraPos.y = hotRopeJump_cameraPosTarget.y;
    hotRopeJump_cameraPos.z = hotRopeJump_cameraPosTarget.z;
}

// The next camera move starts at the current view.
void hotRopeJump_CameraMoveFromHere(void) {
    hotRopeJump_cameraZoom = CZoom;
    hotRopeJump_cameraRot.x = CRot.x;
    hotRopeJump_cameraRot.y = CRot.y;
    hotRopeJump_cameraRot.z = CRot.z;
    hotRopeJump_cameraPos.x = Center.x;
    hotRopeJump_cameraPos.y = Center.y;
    hotRopeJump_cameraPos.z = Center.z;
}

// Moves the camera each frame.
void hotRopeJump_CameraUpdate(omObjData *obj) {
    f32 t;

    if (hotRopeJump_cameraTimer != 0) {
        if (--hotRopeJump_cameraTimer == 0) {
            hotRopeJump_CameraMoveEnd();
        }
        t = (f32)(hotRopeJump_cameraTime - hotRopeJump_cameraTimer) / hotRopeJump_cameraTime;
        CZoom = (hotRopeJump_cameraZoomTarget - hotRopeJump_cameraZoom) * t + hotRopeJump_cameraZoom;
        CRot.x = hotRopeJump_cameraRot.x + (hotRopeJump_cameraRotTarget.x - hotRopeJump_cameraRot.x) * t;
        CRot.y = hotRopeJump_cameraRot.y + (hotRopeJump_cameraRotTarget.y - hotRopeJump_cameraRot.y) * t;
        CRot.z = hotRopeJump_cameraRot.z + (hotRopeJump_cameraRotTarget.z - hotRopeJump_cameraRot.z) * t;
        Center.x = hotRopeJump_cameraPos.x + (hotRopeJump_cameraPosTarget.x - hotRopeJump_cameraPos.x) * t;
        Center.y = hotRopeJump_cameraPos.y + (hotRopeJump_cameraPosTarget.y - hotRopeJump_cameraPos.y) * t;
        Center.z = hotRopeJump_cameraPos.z + (hotRopeJump_cameraPosTarget.z - hotRopeJump_cameraPos.z) * t;
    }
}

// Position on the screen of a point in the world.
void hotRopeJump_ScreenPosGet(s32 index, Vec *in, f32 *out) {
    HuCamera *camera = &gCameraList[index];
    Mtx *lookAt = &camera->mtxs[Hu3DCamBufNo].lookAtMtx;
    RopeMtx mtx;
    f32 viewX;
    f32 viewY;
    f32 viewZ;
    f32 depth;
    Mtx *m = &mtx.m;

    HuMtxTrans(m, in->x, in->y, in->z);
    guMtxCatL(m, lookAt, m);
    viewX = (s32)((mtx.part.i[3][0] << 16) | mtx.part.f[3][0]) >> 16;
    viewY = (s32)((mtx.part.i[3][1] << 16) | mtx.part.f[3][1]) >> 16;
    viewZ = (s32)((mtx.part.i[3][2] << 16) | mtx.part.f[3][2]) >> 16;
    viewZ = viewZ * sinf(gCameraList[index].fov * (3.14 / 180.0) / 2.0) / cosf(gCameraList[index].fov * (3.14 / 180.0) / 2.0);
    depth = fabs(viewZ);
    if (depth != 0.0) {
        out[0] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * viewX / depth / 1.3333333730697632) + camera->viewports[Hu3DCamBufNo].vp.vtrans[0] / 4.0;
        out[1] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -viewY / depth) + camera->viewports[Hu3DCamBufNo].vp.vtrans[1] / 4.0;
        out[2] = depth;
    }
}

// Moves a value one step to a target.
f32 hotRopeJump_Approach(f32 target, f32 value, f32 step) {
    if (target != value) {
        if (value < target) {
            value += step;
            if (value > target) {
                value = target;
            }
        } else {
            value -= step;
            if (value < target) {
                value = target;
            }
        }
    }
    return value;
}
