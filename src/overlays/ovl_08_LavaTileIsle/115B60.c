/*
 * Lava Tile Isle, the players: walking, falling into the lava, and standing on the tiles. The computer
 * players divide the stage into nine cells (ComRouteCell0 to ComRouteCell8) and look for a way to the
 * next safe cell, jump, and hit others.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "types.h"
#include "math.h"
#include "engine/graphics.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/util.h"
#include "overlays/ovl_08.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/mgplayer_defs.h"

#define SOUND_NONE -1
#define TILE_BEFORE(state) ((state) >= LAVA_TILE_WAIT && (state) <= LAVA_TILE_SHAKE_START)
#define TILE_AFTER(state) ((state) >= LAVA_TILE_SHAKE_END && (state) <= LAVA_TILE_NEXT)
#define RANDOM(num) ((rand8() * (num)) >> 8)
/*
 * CAN_GO_x_TO_y: a computer player can walk from cell x to cell y, because both have a tile now. move
 * and state are work[2] and work[0] of the group of tiles.
 */
#define CAN_GO_0_TO_3(move, state) \
    (((move) == 0 && (state) == LAVA_TILE_MOVE) || \
     ((move) == 1 && TILE_AFTER((state))) || \
     (move) == 2 || \
     ((move) == 3 && TILE_BEFORE((state))))
#define CAN_GO_0_TO_1(move, state) \
    (((move) == 0 && TILE_BEFORE((state))) || \
     ((move) == 2 && TILE_AFTER((state))) || \
     (move) == 3)
#define CAN_GO_1_TO_0(move, state) \
    (((move) == 0 && TILE_BEFORE((state))) || \
     ((move) == 1 && (state) == LAVA_TILE_MOVE) || \
     ((move) == 2 && TILE_AFTER((state))) || \
     (move) == 3)
#define CAN_GO_1_TO_4(move, state) \
    ((move) == 0 || \
     ((move) == 1 && TILE_BEFORE((state))) || \
     ((move) == 3 && TILE_AFTER((state))))
#define CAN_GO_1_TO_2(moveA, stateA, moveB, stateB) \
    (((moveA) == 0 || \
      ((moveA) == 1 && TILE_BEFORE((stateA))) || \
      ((moveA) == 2 && TILE_AFTER((stateA))) || \
      (moveA) == 3) && \
     (((moveB) < 6) || \
      ((moveB) == 6 && TILE_BEFORE((stateB))) || \
      ((moveB) == 7 && TILE_AFTER((stateB)))))
#define CAN_GO_2_TO_1(moveA, stateA, moveB, stateB) \
    (((moveA) == 0 || \
      ((moveA) == 1 && TILE_BEFORE((stateA))) || \
      ((moveA) == 2 && TILE_AFTER((stateA))) || \
      (moveA) == 3) && \
     (((moveB) < 6) || \
      ((moveB) == 6 && TILE_BEFORE((stateB))) || \
      ((moveB) == 7 && TILE_AFTER((stateB)))))
#define CAN_GO_2_TO_5(move, state) \
    (((move) >= 1 && (move) <= 4) || \
     ((move) == 0 && TILE_AFTER((state))) || \
     ((move) == 5 && TILE_BEFORE((state))) || \
     ((move) == 6 && (state) == LAVA_TILE_MOVE))
#define CAN_GO_3_TO_6(moveA, stateA, moveB, stateB) \
    ((((moveA) == 0 && TILE_AFTER((stateA))) || \
      ((moveA) >= 1 && (moveA) <= 2) || \
      ((moveA) == 3 && TILE_BEFORE((stateA)))) && \
     (((moveB) <= 1 || (moveB) >= 4) || \
      ((moveB) == 2 && TILE_BEFORE((stateB))) || \
      ((moveB) == 3 && TILE_AFTER((stateB)))))
#define CAN_GO_3_TO_0(move, state) \
    (((move) == 1 && TILE_AFTER((state))) || \
     (move) == 2 || \
     ((move) == 3 && TILE_BEFORE((state))))
#define CAN_GO_3_TO_4(move, state) \
    (((move) == 0 && TILE_AFTER((state))) || \
     (move) == 1 || \
     ((move) == 2 && TILE_BEFORE((state))) || \
     ((move) == 3 && (state) == LAVA_TILE_MOVE))
#define CAN_GO_4_TO_3(move, state) \
    (((move) == 0 && TILE_AFTER((state))) || \
     (move) == 1 || \
     ((move) == 2 && TILE_BEFORE((state))))
#define CAN_GO_4_TO_1(move, state) \
    ((move) == 0 || \
     ((move) == 1 && TILE_BEFORE((state))) || \
     ((move) == 2 && (state) == LAVA_TILE_MOVE) || \
     ((move) == 3 && TILE_AFTER((state))))
#define CAN_GO_4_TO_5(moveA, stateA, moveB, stateB) \
    ((((moveA) >= 0 && (moveA) <= 1) || \
      ((moveA) == 2 && TILE_BEFORE((stateA))) || \
      ((moveA) == 3 && TILE_AFTER((stateA)))) && \
     (((moveB) >= 1 && (moveB) <= 4) || \
      ((moveB) == 0 && TILE_AFTER((stateB))) || \
      ((moveB) == 5 && TILE_BEFORE((stateB))) || \
      ((moveB) == 6 && TILE_AFTER((stateB))) || \
      ((moveB) == 7 && TILE_BEFORE((stateB)))))
#define CAN_GO_4_TO_7(moveA, stateA, moveB, stateB) \
    ((((moveA) >= 0 && (moveA) <= 1) || \
      ((moveA) == 2 && TILE_BEFORE((stateA))) || \
      ((moveA) == 3 && TILE_AFTER((stateA)))) && \
     (((moveB) == 0 || (moveB) >= 5) || \
      ((moveB) == 1 && TILE_BEFORE((stateB))) || \
      ((moveB) == 2 && TILE_AFTER((stateB))) || \
      ((moveB) == 3 && TILE_BEFORE((stateB))) || \
      ((moveB) == 4 && TILE_AFTER((stateB)))))
/* "move > 0 || move < 5" is always true; the game probably meant && */
#define CAN_GO_5_TO_2(move, state) \
    (((move) > 0 || (move) < 5) || \
     ((move) == 0 && TILE_AFTER((state))) || \
     ((move) == 5 && TILE_BEFORE((state))) || \
     ((move) == 6 && TILE_AFTER((state))) || \
     ((move) == 7 && (state) == LAVA_TILE_MOVE))
/* "move > 0 || move < 5" is always true; the game probably meant && */
#define CAN_GO_5_TO_4(moveA, stateA, moveB, stateB) \
    ((((moveA) >= 0 && (moveA) <= 1) || \
      ((moveA) == 2 && TILE_BEFORE((stateA))) || \
      ((moveA) == 3 && TILE_AFTER((stateA)))) && \
     (((moveB) > 0 || (moveB) < 5) || \
      ((moveB) == 0 && TILE_AFTER((stateB))) || \
      ((moveB) == 5 && TILE_BEFORE((stateB))) || \
      ((moveB) == 6 && TILE_AFTER((stateB))) || \
      ((moveB) == 7 && TILE_BEFORE((stateB)))))
#define CAN_GO_5_TO_8(move, state) \
    (((move) >= 2 && (move) <= 3) || \
     ((move) == 1 && TILE_AFTER((state))) || \
     ((move) == 4 && TILE_BEFORE((state))) || \
     ((move) == 5 && (state) == LAVA_TILE_MOVE) || \
     ((move) == 6 && TILE_AFTER((state))) || \
     ((move) == 7 && TILE_BEFORE((state))))
#define CAN_GO_6_TO_7(move, state) \
    (((move) == 0 || (move) >= 5) || \
     ((move) == 1 && TILE_BEFORE((state))) || \
     ((move) == 2 && (state) == LAVA_TILE_MOVE) || \
     ((move) == 4 && TILE_AFTER((state))))
#define CAN_GO_6_TO_3(moveA, stateA, moveB, stateB) \
    ((((moveA) == 0 && TILE_AFTER((stateA))) || \
      ((moveA) >= 1 && (moveA) <= 2) || \
      ((moveA) == 3 && TILE_BEFORE((stateA)))) && \
     (((moveB) <= 1 || (moveB) >= 4) || \
      ((moveB) == 2 && TILE_BEFORE((stateB))) || \
      ((moveB) == 3 && TILE_AFTER((stateB)))))
#define CAN_GO_7_TO_8(move, state) \
    (((move) >= 6) || \
     ((move) == 0 && TILE_BEFORE((state))) || \
     ((move) == 1 && (state) == LAVA_TILE_MOVE) || \
     ((move) == 2 && TILE_AFTER((state))) || \
     ((move) == 3 && TILE_BEFORE((state))) || \
     ((move) == 5 && TILE_AFTER((state))))
#define CAN_GO_7_TO_4(moveA, stateA, moveB, stateB) \
    ((((moveA) >= 0 && (moveA) <= 1) || \
      ((moveA) == 2 && TILE_BEFORE((stateA))) || \
      ((moveA) == 3 && TILE_AFTER((stateA)))) && \
     (((moveB) == 0 || (moveB) >= 5) || \
      ((moveB) == 1 && TILE_BEFORE((stateB))) || \
      ((moveB) == 2 && TILE_AFTER((stateB))) || \
      ((moveB) == 3 && TILE_BEFORE((stateB))) || \
      ((moveB) == 4 && TILE_AFTER((stateB)))))
#define CAN_GO_7_TO_6(move, state) \
    (((move) == 0 || (move) >= 5) || \
     ((move) == 1 && TILE_BEFORE((state))) || \
     ((move) == 3 && (state) == LAVA_TILE_MOVE) || \
     ((move) == 4 && TILE_AFTER((state))))
#define CAN_GO_8_TO_5(move, state) \
    (((move) >= 2 && (move) <= 3) || \
     ((move) == 0 && (state) == LAVA_TILE_MOVE) || \
     ((move) == 1 && TILE_AFTER((state))) || \
     ((move) == 4 && TILE_BEFORE((state))) || \
     ((move) == 6 && TILE_AFTER((state))) || \
     ((move) == 7 && TILE_BEFORE((state))))
#define CAN_GO_8_TO_7(move, state) \
    (((move) >= 6) || \
     ((move) == 0 && TILE_BEFORE((state))) || \
     ((move) == 2 && TILE_AFTER((state))) || \
     ((move) == 3 && TILE_BEFORE((state))) || \
     ((move) == 4 && (state) == LAVA_TILE_MOVE) || \
     ((move) == 5 && TILE_AFTER((state))))
#define IN_RECT(obj, rect)                                                                  \
    ((rect).minX + EDGE_SIZE < (obj)->trans.x && (obj)->trans.x < (rect).maxX - EDGE_SIZE && \
     (rect).minZ + EDGE_SIZE < (obj)->trans.z && (obj)->trans.z < (rect).maxZ - EDGE_SIZE)
#define IN_RANGE_B(pos, min, max) ((min) + EDGE_SIZE < (pos) && (pos) < (max))
#define OUT_OF_TILE(pos, tileMin, tileMax, min, max) \
    (((pos) > (min) && (pos) < (tileMin)) || ((tileMax) < (pos) && (pos) < (max)))

/* where a computer player goes from its cell */
typedef enum LavaRoute {
    ROUTE_NONE,
    ROUTE_LEFT,
    ROUTE_RIGHT,
    ROUTE_DOWN,
    ROUTE_UP
} LavaRoute;

/* the cell of a player and the cells where the player was before */
typedef struct LavaCell {
    /* 0x00 */ s8 now;
    /* 0x01 */ s8 last;
    /* 0x02 */ s8 from;
    /* 0x03 */ u8 time;
} LavaCell; // sizeof 4

extern u8 lavaTileIsle_spotPlan; // number of the plan of start places
extern s32 lavaTileIsle_smokeFrames[][4]; // age of the smoke puffs of each player, below 0 not yet there
extern f32 lavaTileIsle_smokeScales[]; // size of the smoke for each frame
extern s32 lavaTileIsle_playerOrder[4]; // players in the order in which they are created
extern u8 lavaTileIsle_startSpots[24][4]; // start places of the players for each plan
extern Vec lavaTileIsle_startPos[4]; // start places
extern s32 lavaTileIsle_endTimer; // time since the end of the game, counted by each player
extern f32 lavaTileIsle_jumpAngles[4]; // angle of the leaps of each player who runs burning through the lava
extern s8 lavaTileIsle_isRumbling[4]; // the controller rumbles because the tile under the player shakes
extern s8 lavaTileIsle_rumbleTimers[4]; // set to 1 while isRumbling is set
extern s16 lavaTileIsle_burnSounds[4]; // cry of each player in the lava
extern u8 lavaTileIsle_comRoute; // way that the computer player takes
extern u8 lavaTileIsle_isComStarted; // the cells have been set up; one flag for all, so only the first computer player is set up
extern s8 lavaTileIsle_comAirTimers[4]; // frames that a computer player has been in the air
extern s8 lavaTileIsle_isVoicePlayed; // the voice of the winner has been played
extern s16 lavaTileIsle_fallMusicSpeed; // tempo of the music after a player fell
extern s8 lavaTileIsle_createNo; // number of the player that is created
extern LavaCell lavaTileIsle_comCells[4]; // cells of the computer players

void lavaTileIsle_PlayerInit(omObjData *obj);
void lavaTileIsle_PlayerCreate(void);
void lavaTileIsle_PlayerMain(omObjData *obj);
void lavaTileIsle_SmokeUpdate(omObjData *obj);
void lavaTileIsle_ComMain(omObjData *obj);
void lavaTileIsle_CellGet(omObjData *obj, s8 *cell);
void lavaTileIsle_ComCellUpdate(u8 *started, LavaCell *cell);
u8 lavaTileIsle_ComRouteGet(LavaCell *cell);
s32 lavaTileIsle_ComRouteCell0(s8 lastCell);
s32 lavaTileIsle_ComRouteCell1(s8 lastCell);
s32 lavaTileIsle_ComRouteCell2(s8 lastCell);
s32 lavaTileIsle_ComRouteCell3(s8 lastCell);
s32 lavaTileIsle_ComRouteCell4(s8 lastCell);
s32 lavaTileIsle_ComRouteCell5(s8 lastCell);
s32 lavaTileIsle_ComRouteCell6(s8 lastCell);
s32 lavaTileIsle_ComRouteCell7(s8 lastCell);
s32 lavaTileIsle_ComRouteCell8(s8 lastCell);
void lavaTileIsle_ComRouteMove(u8 route, omObjData *obj, s8 cell);
f32 lavaTileIsle_DistGet(omObjData *a, omObjData *b);
void lavaTileIsle_ComJumpCheck(omObjData *obj);
void lavaTileIsle_ComPunchCheck(omObjData *obj);
void lavaTileIsle_ComHipDropMain(omObjData *obj);
s32 lavaTileIsle_PlayerTileCheck(omObjData *obj);
void lavaTileIsle_PlayerKeepInGap(omObjData *obj);
s32 lavaTileIsle_PlayerFallCheck(omObjData *obj);
void lavaTileIsle_PlayerHeightSet(omObjData *obj, s32 group);
void lavaTileIsle_PlayerWinMain(omObjData *obj);

// Adds the objects of the players.
void lavaTileIsle_PlayerCreate(void) {
    s32 i;
    omObjData *obj;

    lavaTileIsle_spotPlan = (rand8() * 3u) / 32;
    MgPhysicsInit();
    MgPlayerNum = 0;
    for (i = 0; i < 4; i++) {
        obj = omAddObj(2, 13, 60, -1, lavaTileIsle_PlayerInit);
        MgPlayerObjs[MgPlayerNum++] = obj;
        omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
}

// Loads the model and motions of a player.
void lavaTileIsle_PlayerInit(omObjData *obj) {
    s8 character;
    s32 dir;
    s32 file;
    MgPlayerData *data;
    u16 attr;
    s32 pos;
    s32 i;

    character = gPlayers[lavaTileIsle_playerOrder[lavaTileIsle_createNo]].character;
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[0];
    pos = lavaTileIsle_startSpots[lavaTileIsle_spotPlan][lavaTileIsle_createNo];
    obj->trans.x = lavaTileIsle_startPos[pos].x;
    obj->trans.y = lavaTileIsle_startPos[pos].y;
    obj->trans.z = lavaTileIsle_startPos[pos].z;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->work[0] = 0;
    obj->work[1] = 0;
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, dir, file, lavaTileIsle_playerOrder[lavaTileIsle_createNo], 0x8D9, 0x8D9);
    data = obj->data;
    MgPlayerMotionParamSet(data, MG_CB_PRE_MAIN, lavaTileIsle_PlayerTileCheck);
    MgPlayerMotionParamSet(data, MG_CB_STOMPED, lavaTileIsle_PlayerFallCheck);
    MgPlayerMotionParamSet(data, MG_CB_LAND, lavaTileIsle_PlayerFallCheck);
    data->angle = atan2df(-obj->trans.x, -obj->trans.z);
    attr = 0x88D;
    obj->model[3] = ModelRead3(7, attr);
    obj->model[4] = ModelRead3(8, attr);
    obj->model[6] = ModelRead3(9, attr);
    obj->model[5] = ModelRead3(10, attr);
    obj->model[7] = ModelRead3(12, attr);
    obj->model[8] = ModelRead3(11, attr);
    for (i = 0; i < 4; i++) {
        obj->model[i + 9] = ModelRead3(0x180002, attr);
    }
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 0xFF, 0, 0);
    Hu3DModelLightDirSet(obj->model[0], -10.0f, -17.0f, 69.0f);
    obj->func = lavaTileIsle_PlayerMain;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerMotionRegisterData(obj, MG_MOTION_IDLE, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_WALK, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_RUN, dir | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_PUNCH, dir | 3, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_JUMP, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIPDROP, dir | 6, 1, 29);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIPDROP_END, dir | 0x10, 2, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_RECOVER, dir | 0x11, 2, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_BRAKE, dir | 0xF, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_LAND, dir | 0x2E, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_RUN_TURN_L, dir | 0x2C, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_RUN_TURN_R, dir | 0x2D, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIT_FRONT, dir | 0x2F, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIT_BACK, dir | 0x30, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_TURN, dir | 0x31, 0, 0);
    MgPlayerMotionRegisterData(obj, 0xD, dir | 0x4E, 1, 120);
    MgPlayerMotionRegisterData(obj, 0xE, dir | 0x55, 1, 120);
    MgPlayerMotionRegisterData(obj, MG_MOTION_FREE, dir | 0x1C, 1, 0);
    MgPlayerMotionSet(obj, MG_MOTION_IDLE);
    lavaTileIsle_createNo++;
}

// Runs the player each frame.
void lavaTileIsle_PlayerMain(omObjData *obj) {
    s8 burntNum = 0;
    MgPlayerData *data;
    s8 no;
    f32 lastX;
    f32 lastZ;

    if (omPauseChk() + omAllPauseF == 0) {
        data = obj->data;
        if (mgPlayStat == MG_PLAY_READY) {
            HuPadStkX[data->padNo] = HuPadStkY[data->padNo] = 0;
            HuPadBtn[data->padNo] = HuPadBtnDown[data->padNo] = 0;
            obj->rot.y = 0.0f;
            data->angle = atan2df(-obj->trans.x, -obj->trans.z);
            HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, data->angle, 0.0f);
            MgPlayerMotionSet(obj, MG_MOTION_IDLE);
            return;
        }
        if (mgPlayStat >= MG_PLAY_END && mgPlayStat <= MG_PLAY_LEAVE) {
            if (lavaTileIsle_endTimer > 60) {
                lavaTileIsle_PlayerWinMain(obj);
            }
            lavaTileIsle_endTimer++;
        }
        if (obj->work[1] == 0 && obj->trans.y == LAVA_HEIGHT) {
            obj->work[1] = 1;
            omVibrate(data->playerNo, 20, 0, 20);
            lavaTileIsle_burnSounds[data->playerNo] = CharFXPlayPlayer(0x111, data->playerNo);
            lavaTileIsle_fallMusicSpeed = HuAudSeqTempoGet() + 5;
            HuAudSeqTempoSet(lavaTileIsle_fallMusicSpeed);
        }
        no = data->playerNo;
        if (obj->work[1] == 1) {
            if (lavaTileIsle_burnSounds[no] == SOUND_NONE) {
                lavaTileIsle_burnSounds[data->playerNo] = CharFXPlayPlayer(0x111, no);
            }
            MgPlayerMotionSet(obj, MG_MOTION_FREE);
            lastX = obj->trans.x;
            lastZ = obj->trans.z;
            if (lastX > 0.0f) {
                obj->trans.x += 12.5;
            } else {
                obj->trans.x -= 12.5;
            }
            if (lastZ > -0.0f) {
                obj->trans.z += 12.5;
            } else {
                obj->trans.z -= 12.5;
            }
            data->angle = atan2df(obj->trans.x - lastX, obj->trans.z - lastZ);
            lavaTileIsle_jumpAngles[no] += 5.0f;
            if (lavaTileIsle_jumpAngles[no] >= 180.0f) {
                lavaTileIsle_jumpAngles[no] = 0.0f;
            }
            lavaTileIsle_SmokeUpdate(obj);
        }
        if ((gPlayers[data->playerNo].flags & PLAYER_IS_CPU) && mgPlayStat == MG_PLAY_GAME) {
            lavaTileIsle_ComMain(obj);
        }
        if (obj->trans.y < 0.0f) {
            data->speed = 0.0f;
            HuPadStkX[data->padNo] = HuPadStkY[data->padNo] = HuPadBtnDown[data->padNo] = 0;
            Hu3DModelPosSet(obj->model[1], obj->trans.x, -590.0f, obj->trans.z);
        } else {
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 25.0f, obj->trans.z);
        }
        MgPlayerMain(obj);
        if (obj->work[1] == 1) {
            obj->trans.y = sindf(lavaTileIsle_jumpAngles[no]) * 250.0f + LAVA_HEIGHT;
        }
        if (lavaTileIsle_isRumbling[data->playerNo] == 0 && obj->work[0] != 0) {
            lavaTileIsle_isRumbling[data->playerNo] = 1;
            omVibrate(data->playerNo, 2, 3, 10);
            lavaTileIsle_rumbleTimers[data->playerNo]++;
        } else if (obj->work[0] == 0 || lavaTileIsle_rumbleTimers[data->playerNo] >= 10) {
            lavaTileIsle_isRumbling[data->playerNo] = 0;
            lavaTileIsle_rumbleTimers[data->playerNo] = 0;
        }
        if (obj->work[0] == 1) {
            lavaTileIsle_PlayerHeightSet(obj, 0);
        } else if (obj->work[0] == 2) {
            lavaTileIsle_PlayerHeightSet(obj, 1);
        }
        if (mgPlayStat == MG_PLAY_GAME) {
            if (MgPlayerObjs[0]->work[1] == 1) {
                burntNum++;
            }
            if (MgPlayerObjs[1]->work[1] == 1) {
                burntNum++;
            }
            if (MgPlayerObjs[2]->work[1] == 1) {
                burntNum++;
            }
            if (MgPlayerObjs[3]->work[1] == 1) {
                burntNum++;
            }
            if (burntNum >= 3) {
                MgPlayStatFinishSet();
            }
            if (_CheckFlag(FLAG_COASTER) != 0 && obj->work[1] == 1 && !(gPlayers[data->playerNo].flags & PLAYER_IS_CPU)) {
                MgPlayStatFinishSet();
            }
        }
    }
}

// Updates the smoke of a burning player. Only the first puff changes its size (a mistake in the game).
void lavaTileIsle_SmokeUpdate(omObjData *obj) {
    s32 row = ((MgPlayerData *)obj->data)->playerNo;
    s32 i;
    f32 scale;

    for (i = 0; i < 4; i++) {
        if (lavaTileIsle_smokeFrames[row][i] >= 0) {
            if (lavaTileIsle_smokeFrames[row][i] == 0) {
                Hu3DModelPosSet(obj->model[i + 9], obj->trans.x, obj->trans.y + 30.0f, obj->trans.z);
                Hu3DModelAttrChange(obj->model[i + 9], HU3D_ATTR_DISPOFF, 0);
            }
            if (lavaTileIsle_smokeFrames[row][i] < 8) {
                scale = lavaTileIsle_smokeScales[lavaTileIsle_smokeFrames[row][i] / 2];
                Hu3DModelScaleSet(obj->model[9], scale, scale, 1.0f);
            }
            if (lavaTileIsle_smokeFrames[row][i] >= 8) {
                lavaTileIsle_smokeFrames[row][i] = -1;
            }
        }
        lavaTileIsle_smokeFrames[row][i]++;
    }
}

// Steers a computer player.
void lavaTileIsle_ComMain(omObjData *obj) {
    MgPlayerData *data;
    s8 no;
    LavaCell *cell;
    s32 actionFlags;
    s8 now;

    if (!(obj->trans.y < 0.0f)) {
        data = obj->data;
        no = data->padNo;
        cell = &lavaTileIsle_comCells[no];
        lavaTileIsle_CellGet(obj, &cell->now);
        lavaTileIsle_ComCellUpdate(&lavaTileIsle_isComStarted, cell);
        lavaTileIsle_comRoute = lavaTileIsle_ComRouteGet(cell);
        cell->time = lavaTileIsle_comCells[no].time + 1;
        actionFlags = MgPlayerStateGet(obj);
        HuPadStkY[no] = 0;
        HuPadStkX[no] = 0;
        HuPadBtnDown[no] = 0;
        switch (gPlayers[data->playerNo].cpu_difficulty) {
            case 0:
                break;
            case 1:
                now = lavaTileIsle_comCells[no].now;
                if (now < 4 && now != 2) {
                    if (lavaTileIsle_tileAObj->work[0] != LAVA_TILE_SHAKE_START) {
                        lavaTileIsle_ComJumpCheck(obj);
                    }
                } else {
                    if (lavaTileIsle_tileBObj->work[0] != LAVA_TILE_SHAKE_START) {
                        lavaTileIsle_ComJumpCheck(obj);
                    }
                }
                break;
            case 2:
                now = lavaTileIsle_comCells[no].now;
                if (now < 4 && now != 2) {
                    if (lavaTileIsle_tileAObj->work[0] != LAVA_TILE_SHAKE_START) {
                        if (!(actionFlags & MG_STATE_JUMP)) {
                            if (RANDOM(10) < 5) {
                                lavaTileIsle_ComJumpCheck(obj);
                            } else {
                                lavaTileIsle_ComPunchCheck(obj);
                            }
                        }
                    } else if (!(actionFlags & MG_STATE_JUMP)) {
                        lavaTileIsle_ComPunchCheck(obj);
                    }
                } else {
                    if (lavaTileIsle_tileBObj->work[0] != LAVA_TILE_SHAKE_START) {
                        if (!(actionFlags & MG_STATE_JUMP)) {
                            if (RANDOM(10) < 5) {
                                lavaTileIsle_ComJumpCheck(obj);
                            } else {
                                lavaTileIsle_ComPunchCheck(obj);
                            }
                        }
                    } else if (!(actionFlags & MG_STATE_JUMP)) {
                        lavaTileIsle_ComPunchCheck(obj);
                    }
                }
                break;
            case 3:
                now = lavaTileIsle_comCells[no].now;
                if (now < 4 && now != 2) {
                    if (lavaTileIsle_tileAObj->work[0] != LAVA_TILE_SHAKE_START) {
                        if (data->velY == VEL_Y_GROUNDED) {
                            if (RANDOM(10) < 8) {
                                lavaTileIsle_ComPunchCheck(obj);
                            } else {
                                lavaTileIsle_ComHipDropMain(obj);
                            }
                        } else if (!(data->stateFlags & MG_PLAYER_STUMBLE)) {
                            lavaTileIsle_ComHipDropMain(obj);
                        }
                    } else if (!(actionFlags & (MG_STATE_JUMP | MG_STATE_HIPDROP))) {
                        lavaTileIsle_ComPunchCheck(obj);
                    }
                } else {
                    if (lavaTileIsle_tileBObj->work[0] != LAVA_TILE_SHAKE_START) {
                        if (data->velY == VEL_Y_GROUNDED) {
                            if (RANDOM(10) < 8) {
                                lavaTileIsle_ComPunchCheck(obj);
                            } else {
                                lavaTileIsle_ComHipDropMain(obj);
                            }
                        } else if (!(data->stateFlags & MG_PLAYER_STUMBLE)) {
                            lavaTileIsle_ComHipDropMain(obj);
                        }
                    } else if (!(actionFlags & (MG_STATE_JUMP | MG_STATE_HIPDROP))) {
                        lavaTileIsle_ComPunchCheck(obj);
                    }
                }
                break;
        }
        lavaTileIsle_ComRouteMove(lavaTileIsle_comRoute, obj, lavaTileIsle_comCells[no].now);
    }
}

// Finds the cell of the floor on which a player stands. A player near the edge of a gap counts as on the
// cell beside it.
void lavaTileIsle_CellGet(omObjData *obj, s8 *cell) {
    s8 gapA = lavaTileIsle_tileAObj->work[1];
    s8 gapB = lavaTileIsle_tileBObj->work[1];

    if (obj->trans.z < -120.0f) {
        if (obj->trans.x < -120.0f) {
            if (gapA == 1) {
                if (obj->trans.x >= -150.0f) {
                    *cell = 1;
                } else if (obj->trans.z >= -150.0f) {
                    *cell = 3;
                } else {
                    *cell = 0;
                }
            } else {
                *cell = 0;
            }
        } else if (obj->trans.x >= -120.0f && obj->trans.x < 120.0f) {
            if (gapA == 2) {
                if (obj->trans.x <= -90.0f) {
                    *cell = 0;
                } else if (gapB != 4 && obj->trans.x >= 90.0f) {
                    *cell = 2;
                } else if (obj->trans.z >= -150.0f) {
                    *cell = 4;
                } else {
                    *cell = 1;
                }
            } else {
                *cell = 1;
            }
        } else if (obj->trans.x >= 120.0f) {
            if (gapB == 4) {
                if (gapA != 2 && obj->trans.x <= 150.0f) {
                    *cell = 1;
                } else if (obj->trans.z >= -150.0f) {
                    *cell = 5;
                } else {
                    *cell = 2;
                }
            } else {
                *cell = 2;
            }
        }
    } else if (obj->trans.z >= -120.0f && obj->trans.z < 120.0f) {
        if (obj->trans.x < -120.0f) {
            if (gapA == 0) {
                if (obj->trans.x >= -150.0f) {
                    *cell = 4;
                } else if (obj->trans.z <= -90.0f) {
                    *cell = 0;
                } else if (gapB != 3 && obj->trans.z >= 90.0f) {
                    *cell = 6;
                } else {
                    *cell = 3;
                }
            } else {
                *cell = 3;
            }
        } else if (obj->trans.x >= -120.0f && obj->trans.x < 120.0f) {
            if (gapA == 3) {
                if (obj->trans.x <= -90.0f) {
                    *cell = 3;
                } else if (gapB != 0 && obj->trans.x >= 90.0f) {
                    *cell = 5;
                } else if (obj->trans.z <= -90.0f) {
                    *cell = 1;
                } else if (gapB != 2 && obj->trans.z >= 90.0f) {
                    *cell = 7;
                } else {
                    *cell = 4;
                }
            } else {
                *cell = 4;
            }
        } else if (obj->trans.x >= 120.0f) {
            if (gapB == 0) {
                if (gapA != 3 && obj->trans.x <= 150.0f) {
                    *cell = 4;
                } else if (obj->trans.z <= -90.0f) {
                    *cell = 2;
                } else if (obj->trans.z >= 90.0f) {
                    *cell = 8;
                } else {
                    *cell = 5;
                }
            } else {
                *cell = 5;
            }
        }
    } else if (obj->trans.z >= 120.0f) {
        if (obj->trans.x < -120.0f) {
            if (gapB == 3) {
                if (obj->trans.x >= -150.0f) {
                    *cell = 7;
                } else if (gapA == 0) {
                    *cell = 6;
                } else if (obj->trans.z <= 90.0f) {
                    *cell = 3;
                } else {
                    *cell = 6;
                }
            } else {
                *cell = 6;
            }
        } else if (obj->trans.x >= -120.0f && obj->trans.x < 120.0f) {
            if (gapB == 2) {
                if (obj->trans.x <= -90.0f) {
                    *cell = 6;
                } else if (obj->trans.x >= 90.0f) {
                    *cell = 8;
                } else if (gapA != 3 && obj->trans.z <= 150.0f) {
                    *cell = 4;
                } else {
                    *cell = 7;
                }
            } else {
                *cell = 7;
            }
        } else if (obj->trans.x >= 120.0f) {
            if (gapB == 1) {
                if (obj->trans.x <= 150.0f) {
                    *cell = 7;
                } else if (obj->trans.z <= 150.0f) {
                    *cell = 5;
                } else {
                    *cell = 8;
                }
            } else {
                *cell = 8;
            }
        }
    }
}

// Updates the cell of a computer player.
void lavaTileIsle_ComCellUpdate(u8 *started, LavaCell *cell) {
    if (*started == 0) {
        *started = 1;
        cell->from = cell->last = cell->now;
        cell->time = 0;
    } else if (cell->now != cell->last) {
        cell->from = cell->last;
        cell->last = cell->now;
        cell->time = 0;
    }
}

// Chooses the way of a computer player by its cell.
u8 lavaTileIsle_ComRouteGet(LavaCell *cell) {
    s32 route = ROUTE_NONE;

    switch (cell->now) {
        case 0:
            route = lavaTileIsle_ComRouteCell0(cell->from);
            break;
        case 1:
            route = lavaTileIsle_ComRouteCell1(cell->from);
            break;
        case 2:
            route = lavaTileIsle_ComRouteCell2(cell->from);
            break;
        case 3:
            route = lavaTileIsle_ComRouteCell3(cell->from);
            break;
        case 4:
            route = lavaTileIsle_ComRouteCell4(cell->from);
            break;
        case 5:
            route = lavaTileIsle_ComRouteCell5(cell->from);
            break;
        case 6:
            route = lavaTileIsle_ComRouteCell6(cell->from);
            break;
        case 7:
            route = lavaTileIsle_ComRouteCell7(cell->from);
            break;
        case 8:
            route = lavaTileIsle_ComRouteCell8(cell->from);
            break;
    }
    return route;
}

// Way out of cell 0.
s32 lavaTileIsle_ComRouteCell0(s8 lastCell) {
    s8 moveA = lavaTileIsle_tileAObj->work[2];
    s8 stateA = lavaTileIsle_tileAObj->work[0];

    if (lastCell != 3) {
        if (CAN_GO_0_TO_3(moveA, stateA)) {
            return ROUTE_DOWN;
        }
    }
    if (lastCell != 1) {
        if (CAN_GO_0_TO_1(moveA, stateA)) {
            return ROUTE_RIGHT;
        }
    }
    if (CAN_GO_0_TO_3(moveA, stateA)) {
        return ROUTE_DOWN;
    }
    if (CAN_GO_0_TO_1(moveA, stateA)) {
        return ROUTE_RIGHT;
    }
    return ROUTE_NONE;
}

// Way out of cell 1.
s32 lavaTileIsle_ComRouteCell1(s8 lastCell) {
    s8 moveA = lavaTileIsle_tileAObj->work[2];
    s8 moveB = lavaTileIsle_tileBObj->work[2];
    s8 stateA = lavaTileIsle_tileAObj->work[0];
    s8 stateB = lavaTileIsle_tileBObj->work[0];

    if (lastCell != 0) {
        if (CAN_GO_1_TO_0(moveA, stateA)) {
            return ROUTE_LEFT;
        }
    }
    if (lastCell != 4) {
        if (CAN_GO_1_TO_4(moveA, stateA)) {
            return ROUTE_DOWN;
        }
    }
    if (lastCell != 2) {
        if (CAN_GO_1_TO_2(moveA, stateA, moveB, stateB)) {
            return ROUTE_RIGHT;
        }
    }
    if (CAN_GO_1_TO_0(moveA, stateA)) {
        return ROUTE_LEFT;
    }
    if (CAN_GO_1_TO_4(moveA, stateA)) {
        return ROUTE_DOWN;
    }
    if (CAN_GO_1_TO_2(moveA, stateA, moveB, stateB)) {
        return ROUTE_RIGHT;
    }
    return ROUTE_NONE;
}

// Way out of cell 2.
s32 lavaTileIsle_ComRouteCell2(s8 lastCell) {
    s8 moveA = lavaTileIsle_tileAObj->work[2];
    s8 moveB = lavaTileIsle_tileBObj->work[2];
    s8 stateA = lavaTileIsle_tileAObj->work[0];
    s8 stateB = lavaTileIsle_tileBObj->work[0];

    if (lastCell != 1) {
        if (CAN_GO_2_TO_1(moveA, stateA, moveB, stateB)) {
            return ROUTE_LEFT;
        }
    }
    if (lastCell != 5) {
        if (CAN_GO_2_TO_5(moveB, stateB)) {
            return ROUTE_DOWN;
        }
    }
    if (CAN_GO_2_TO_1(moveA, stateA, moveB, stateB)) {
        return ROUTE_LEFT;
    }
    if (CAN_GO_2_TO_5(moveB, stateB)) {
        return ROUTE_DOWN;
    }
    return ROUTE_NONE;
}

// Way out of cell 3.
s32 lavaTileIsle_ComRouteCell3(s8 lastCell) {
    s8 moveA = lavaTileIsle_tileAObj->work[2];
    s8 moveB = lavaTileIsle_tileBObj->work[2];
    s8 stateA = lavaTileIsle_tileAObj->work[0];
    s8 stateB = lavaTileIsle_tileBObj->work[0];

    if (lastCell != 6) {
        if (CAN_GO_3_TO_6(moveA, stateA, moveB, stateB)) {
            return ROUTE_DOWN;
        }
    }
    if (lastCell != 0) {
        if (CAN_GO_3_TO_0(moveA, stateA)) {
            return ROUTE_UP;
        }
    }
    if (lastCell != 4) {
        if (CAN_GO_3_TO_4(moveA, stateA)) {
            return ROUTE_RIGHT;
        }
    }
    if (CAN_GO_3_TO_6(moveA, stateA, moveB, stateB)) {
        return ROUTE_DOWN;
    }
    if (CAN_GO_3_TO_0(moveA, stateA)) {
        return ROUTE_UP;
    }
    if (CAN_GO_3_TO_4(moveA, stateA)) {
        return ROUTE_RIGHT;
    }
    return ROUTE_NONE;
}

// Way out of cell 4.
s32 lavaTileIsle_ComRouteCell4(s8 lastCell) {
    s8 moveA = lavaTileIsle_tileAObj->work[2];
    s8 moveB = lavaTileIsle_tileBObj->work[2];
    s8 stateA = lavaTileIsle_tileAObj->work[0];
    s8 stateB = lavaTileIsle_tileBObj->work[0];

    if (lastCell != 3) {
        if (CAN_GO_4_TO_3(moveA, stateA)) {
            return ROUTE_LEFT;
        }
    }
    if (lastCell != 1) {
        if (CAN_GO_4_TO_1(moveA, stateA)) {
            return ROUTE_UP;
        }
    }
    if (lastCell != 5) {
        if (CAN_GO_4_TO_5(moveA, stateA, moveB, stateB)) {
            return ROUTE_RIGHT;
        }
    }
    if (lastCell != 7) {
        if (CAN_GO_4_TO_7(moveA, stateA, moveB, stateB)) {
            return ROUTE_DOWN;
        }
    }
    if (CAN_GO_4_TO_3(moveA, stateA)) {
        return ROUTE_LEFT;
    }
    if (CAN_GO_4_TO_1(moveA, stateA)) {
        return ROUTE_UP;
    }
    if (CAN_GO_4_TO_5(moveA, stateA, moveB, stateB)) {
        return ROUTE_RIGHT;
    }
    if (CAN_GO_4_TO_7(moveA, stateA, moveB, stateB)) {
        return ROUTE_DOWN;
    }
    return ROUTE_NONE;
}

// Way out of cell 5.
s32 lavaTileIsle_ComRouteCell5(s8 lastCell) {
    s8 moveA = lavaTileIsle_tileAObj->work[2];
    s8 moveB = lavaTileIsle_tileBObj->work[2];
    s8 stateA = lavaTileIsle_tileAObj->work[0];
    s8 stateB = lavaTileIsle_tileBObj->work[0];

    if (lastCell != 2) {
        if (CAN_GO_5_TO_2(moveB, stateB)) {
            return ROUTE_UP;
        }
    }
    if (lastCell != 4) {
        if (CAN_GO_5_TO_4(moveA, stateA, moveB, stateB)) {
            return ROUTE_LEFT;
        }
    }
    if (lastCell != 8) {
        if (CAN_GO_5_TO_8(moveB, stateB)) {
            return ROUTE_DOWN;
        }
    }
    if (CAN_GO_5_TO_2(moveB, stateB)) {
        return ROUTE_UP;
    }
    if (CAN_GO_5_TO_4(moveA, stateA, moveB, stateB)) {
        return ROUTE_LEFT;
    }
    if (CAN_GO_5_TO_8(moveB, stateB)) {
        return ROUTE_DOWN;
    }
    return ROUTE_NONE;
}

// Way out of cell 6.
s32 lavaTileIsle_ComRouteCell6(s8 lastCell) {
    s8 moveA = lavaTileIsle_tileAObj->work[2];
    s8 moveB = lavaTileIsle_tileBObj->work[2];
    s8 stateA = lavaTileIsle_tileAObj->work[0];
    s8 stateB = lavaTileIsle_tileBObj->work[0];

    if (lastCell != 7) {
        if (CAN_GO_6_TO_7(moveB, stateB)) {
            return ROUTE_RIGHT;
        }
    }
    if (lastCell != 3) {
        if (CAN_GO_6_TO_3(moveA, stateA, moveB, stateB)) {
            return ROUTE_UP;
        }
    }
    if (CAN_GO_6_TO_7(moveB, stateB)) {
        return ROUTE_RIGHT;
    }
    if (CAN_GO_6_TO_3(moveA, stateA, moveB, stateB)) {
        return ROUTE_UP;
    }
    return ROUTE_NONE;
}

// Way out of cell 7.
s32 lavaTileIsle_ComRouteCell7(s8 lastCell) {
    s8 moveA = lavaTileIsle_tileAObj->work[2];
    s8 moveB = lavaTileIsle_tileBObj->work[2];
    s8 stateA = lavaTileIsle_tileAObj->work[0];
    s8 stateB = lavaTileIsle_tileBObj->work[0];

    if (lastCell != 8) {
        if (CAN_GO_7_TO_8(moveB, stateB)) {
            return ROUTE_RIGHT;
        }
    }
    if (lastCell != 4) {
        if (CAN_GO_7_TO_4(moveA, stateA, moveB, stateB)) {
            return ROUTE_UP;
        }
    }
    if (lastCell != 6) {
        if (CAN_GO_7_TO_6(moveB, stateB)) {
            return ROUTE_LEFT;
        }
    }
    if (CAN_GO_7_TO_8(moveB, stateB)) {
        return ROUTE_RIGHT;
    }
    if (CAN_GO_7_TO_4(moveA, stateA, moveB, stateB)) {
        return ROUTE_UP;
    }
    if (CAN_GO_7_TO_6(moveB, stateB)) {
        return ROUTE_LEFT;
    }
    return ROUTE_NONE;
}

// Way out of cell 8.
s32 lavaTileIsle_ComRouteCell8(s8 lastCell) {
    s8 moveB = lavaTileIsle_tileBObj->work[2];
    s8 stateB = lavaTileIsle_tileBObj->work[0];

    if (lastCell != 5) {
        if (CAN_GO_8_TO_5(moveB, stateB)) {
            return ROUTE_UP;
        }
    }
    if (lastCell != 7) {
        if (CAN_GO_8_TO_7(moveB, stateB)) {
            return ROUTE_LEFT;
        }
    }
    if (CAN_GO_8_TO_5(moveB, stateB)) {
        return ROUTE_UP;
    }
    if (CAN_GO_8_TO_7(moveB, stateB)) {
        return ROUTE_LEFT;
    }
    return ROUTE_NONE;
}

// Walks a computer player along its way.
void lavaTileIsle_ComRouteMove(u8 route, omObjData *obj, s8 cell) {
    MgPlayerData *data;
    s32 actionFlags;
    f32 x;
    f32 z;
    f32 dist;

    x = z = 0.0f;
    data = obj->data;
    actionFlags = MgPlayerStateGet(obj);
    switch (route) {
        case ROUTE_NONE:
            HuPadStkX[data->padNo] = 0;
            HuPadStkY[data->padNo] = 0;
            switch (cell) {
                case 0:
                    x = z = -120.0f;
                    break;
                case 1:
                    x = 0.0f;
                    z = -120.0f;
                    break;
                case 2:
                    x = 120.0f;
                    z = -120.0f;
                    break;
                case 3:
                    x = -120.0f;
                    z = 0.0f;
                    break;
                case 4:
                    x = z = 0.0f;
                    break;
                case 5:
                    x = 120.0f;
                    z = 0.0f;
                    break;
                case 6:
                    x = -120.0f;
                    z = 120.0f;
                    break;
                case 7:
                    x = 0.0f;
                    z = 120.0f;
                    break;
                case 8:
                    x = z = 120.0f;
                    break;
            }
            x -= obj->trans.x;
            z -= obj->trans.z;
            dist = kmc_sqrtf(x * x + z * z);
            x /= dist;
            z /= dist;
            if ((dist > 0.0f ? dist : 0.0f - dist) > 7.0f) {
                HuPadStkX[data->padNo] = x * 20.0f;
                HuPadStkY[data->padNo] = -(s32)(z * 20.0f);
            } else {
                HuPadStkX[data->padNo] = HuPadStkY[data->padNo] = 0;
            }
            break;
        case ROUTE_UP:
            HuPadStkX[data->padNo] = 0;
            if (actionFlags & (MG_STATE_JUMP | MG_STATE_HIPDROP)) {
                HuPadStkY[data->padNo] = 10;
            } else {
                HuPadStkY[data->padNo] = 40;
            }
            break;
        case ROUTE_DOWN:
            HuPadStkX[data->padNo] = 0;
            if (actionFlags & (MG_STATE_JUMP | MG_STATE_HIPDROP)) {
                HuPadStkY[data->padNo] = -10;
            } else {
                HuPadStkY[data->padNo] = -40;
            }
            break;
        case ROUTE_RIGHT:
            HuPadStkY[data->padNo] = 0;
            if (actionFlags & (MG_STATE_JUMP | MG_STATE_HIPDROP)) {
                HuPadStkX[data->padNo] = 10;
            } else {
                HuPadStkX[data->padNo] = 40;
            }
            break;
        case ROUTE_LEFT:
            HuPadStkY[data->padNo] = 0;
            if (actionFlags & (MG_STATE_JUMP | MG_STATE_HIPDROP)) {
                HuPadStkX[data->padNo] = -10;
            } else {
                HuPadStkX[data->padNo] = -40;
            }
            break;
    }
}

// Distance between two points.
f32 lavaTileIsle_DistGet(omObjData *a, omObjData *b) {
    f32 x = b->trans.x - a->trans.x;
    f32 z = b->trans.z - a->trans.z;

    return kmc_sqrtf(x * x + z * z);
}

// Lets a computer player jump at another one nearby.
void lavaTileIsle_ComJumpCheck(omObjData *obj) {
    MgPlayerData *data = obj->data;
    omObjData *other;
    MgPlayerData *otherData;
    s32 i;

    if (data->velY != VEL_Y_GROUNDED) {
        HuPadBtnDown[data->padNo] &= ~A_BUTTON;
        return;
    }
    for (i = 0; i < 4; i++) {
        other = MgPlayerObjs[i];
        if (obj == other) {
            continue;
        }
        otherData = other->data;
        if (otherData->velY != VEL_Y_GROUNDED) {
            continue;
        }
        if (lavaTileIsle_DistGet(obj, other) <= 2.0f * otherData->radius + otherData->punchReach) {
            data->angle = atan2df(other->trans.x - obj->trans.x, other->trans.z - obj->trans.z);
            HuPadBtnDown[data->padNo] |= A_BUTTON;
            return;
        }
        HuPadBtnDown[data->padNo] &= ~A_BUTTON;
    }
}

// Lets a computer player punch another one nearby.
void lavaTileIsle_ComPunchCheck(omObjData *obj) {
    s32 i;
    omObjData *other;
    MgPlayerData *data;
    MgPlayerData *otherData;

    for (i = 0; i < 4; i++) {
        other = MgPlayerObjs[i];
        if (obj == other) {
            continue;
        }
        data = obj->data;
        otherData = other->data;
        if (lavaTileIsle_DistGet(obj, other) <= 2.0f * otherData->radius + otherData->punchReach) {
            data->angle = atan2df(other->trans.x - obj->trans.x, other->trans.z - obj->trans.z);
            HuPadBtnDown[data->padNo] |= B_BUTTON;
            return;
        }
        HuPadBtnDown[data->padNo] &= ~B_BUTTON;
    }
}

// Lets a computer player jump on another one and pound the ground after 10 frames in the air.
void lavaTileIsle_ComHipDropMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    s32 no = data->playerNo;
    omObjData *other;
    MgPlayerData *otherData;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = MgPlayerObjs[i];
        if (obj == other) {
            continue;
        }
        if (data->velY == VEL_Y_GROUNDED) {
            lavaTileIsle_comAirTimers[no] = 0;
            HuPadBtnDown[data->padNo] &= ~(A_BUTTON | Z_TRIG);
        }
        otherData = other->data;
        if (otherData->velY != VEL_Y_GROUNDED) {
            continue;
        }
        if (lavaTileIsle_DistGet(obj, other) <= 2.0f * otherData->radius + otherData->punchReach) {
            data->angle = atan2df(other->trans.x - obj->trans.x, other->trans.z - obj->trans.z);
            if (lavaTileIsle_comAirTimers[no] < 10) {
                HuPadBtnDown[data->padNo] |= A_BUTTON;
            } else {
                HuPadBtnDown[data->padNo] |= A_BUTTON | Z_TRIG;
            }
            break;
        }
    }
    lavaTileIsle_comAirTimers[no]++;
}

// Lets a player fall through the gaps, and finds the shaking tile on which the player stands.
s32 lavaTileIsle_PlayerTileCheck(omObjData *obj) {
    s32 result = 0;
    MgPlayerData *data;
    f32 min;
    f32 max;
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    s32 gap;
    u8 state;

    obj->work[0] = 0;
    data = obj->data;
    if (obj->trans.y < 0.0f) {
        if (obj->work[1] == 0 && data->hitFlags[1] == 1) {
            lavaTileIsle_PlayerKeepInGap(obj);
        }
        return result;
    }
    if (lavaTileIsle_tileAObj->work[0] == LAVA_TILE_NEXT || lavaTileIsle_tileBObj->work[0] == LAVA_TILE_NEXT) {
        return result;
    }
    gap = lavaTileIsle_tileAObj->work[1];
    switch (gap) {
        case 0:
            max = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z + CELL_HALF + EDGE_SIZE;
            min = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z - CELL_HALF - EDGE_SIZE;
            if (lavaTileIsle_tileAObj->work[0] == LAVA_TILE_MOVE) {
                if (obj->trans.x > lavaTileIsle_tileARects[gap].minX && obj->trans.x < lavaTileIsle_tileARects[gap].maxX - EDGE_SIZE &&
                    OUT_OF_TILE(obj->trans.z, min, max, -390.0f, 90.0f)) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            } else {
                if (IN_RECT(obj, lavaTileIsle_tileARects[0])) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            }
            break;
        case 1:
            max = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x + CELL_HALF + EDGE_SIZE;
            min = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x - CELL_HALF - EDGE_SIZE;
            if (lavaTileIsle_tileAObj->work[0] == LAVA_TILE_MOVE) {
                if (obj->trans.z > lavaTileIsle_tileARects[gap].minZ && obj->trans.z < lavaTileIsle_tileARects[gap].maxZ - EDGE_SIZE &&
                    OUT_OF_TILE(obj->trans.x, min, max, -390.0f, 90.0f)) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            } else {
                if (IN_RECT(obj, lavaTileIsle_tileARects[1])) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            }
            break;
        case 2:
            max = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z + CELL_HALF + EDGE_SIZE;
            min = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z - CELL_HALF - EDGE_SIZE;
            if (lavaTileIsle_tileAObj->work[0] == LAVA_TILE_MOVE) {
                if (obj->trans.x > lavaTileIsle_tileARects[gap].minX + EDGE_SIZE &&
                    obj->trans.x < lavaTileIsle_tileARects[gap].maxX - EDGE_SIZE &&
                    OUT_OF_TILE(obj->trans.z, min, max, -390.0f, 90.0f)) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            } else {
                if (IN_RECT(obj, lavaTileIsle_tileARects[2])) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            }
            break;
        case 3:
            max = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x + CELL_HALF + EDGE_SIZE;
            min = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x - CELL_HALF - EDGE_SIZE;
            if (lavaTileIsle_tileAObj->work[0] == LAVA_TILE_MOVE) {
                if (lavaTileIsle_tileARects[gap].minZ + EDGE_SIZE < obj->trans.z &&
                    obj->trans.z < lavaTileIsle_tileARects[gap].maxZ - EDGE_SIZE &&
                    OUT_OF_TILE(obj->trans.x, min, max, -390.0f, 90.0f)) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            } else {
                if (IN_RECT(obj, lavaTileIsle_tileARects[3])) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            }
            break;
    }
    gap = lavaTileIsle_tileBObj->work[1];
    switch (gap) {
        case 0:
            if (lavaTileIsle_tileBNo == 0) {
                max = lavaTileIsle_tileBPos[0].z + CELL_HALF + EDGE_SIZE;
                min = lavaTileIsle_tileBPos[0].z - CELL_HALF - EDGE_SIZE;
                if (lavaTileIsle_tileBObj->work[0] == LAVA_TILE_MOVE) {
                    if (IN_RANGE_B(obj->trans.x, lavaTileIsle_tileBRects[gap].minX, lavaTileIsle_tileBRects[gap].maxX) &&
                        OUT_OF_TILE(obj->trans.z, min, max, -90.0f, 390.0f)) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                } else {
                    if (IN_RECT(obj, lavaTileIsle_tileBRects[0])) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                }
            } else if (lavaTileIsle_tileBNo == 3) {
                max = lavaTileIsle_tileBPos[3].z + CELL_HALF + EDGE_SIZE;
                min = lavaTileIsle_tileBPos[3].z - CELL_HALF - EDGE_SIZE;
                if (lavaTileIsle_tileBObj->work[0] == LAVA_TILE_MOVE) {
                    if (IN_RANGE_B(obj->trans.x, lavaTileIsle_tileBRects[gap].minX, lavaTileIsle_tileBRects[gap].maxX) &&
                        OUT_OF_TILE(obj->trans.z, min, max, -390.0f, 90.0f)) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                } else {
                    if (IN_RECT(obj, lavaTileIsle_tileBRects[0])) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                }
            }
            break;
        case 1:
            if (lavaTileIsle_tileBNo == 1) {
                max = lavaTileIsle_tileBPos[1].x + CELL_HALF + EDGE_SIZE;
                min = lavaTileIsle_tileBPos[1].x - CELL_HALF - EDGE_SIZE;
                if (lavaTileIsle_tileBObj->work[0] == LAVA_TILE_MOVE) {
                    if (IN_RANGE_B(obj->trans.z, lavaTileIsle_tileBRects[gap].minZ, lavaTileIsle_tileBRects[gap].maxZ) &&
                        OUT_OF_TILE(obj->trans.x, min, max, -90.0f, 390.0f)) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                } else {
                    if (IN_RECT(obj, lavaTileIsle_tileBRects[1])) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                }
            } else if (lavaTileIsle_tileBNo == 0) {
                max = lavaTileIsle_tileBPos[0].z + CELL_HALF + EDGE_SIZE;
                min = lavaTileIsle_tileBPos[0].z - CELL_HALF - EDGE_SIZE;
                if (lavaTileIsle_tileBObj->work[0] == LAVA_TILE_MOVE) {
                    if (IN_RANGE_B(obj->trans.x, lavaTileIsle_tileBRects[gap].minX, lavaTileIsle_tileBRects[gap].maxX) &&
                        OUT_OF_TILE(obj->trans.z, min, max, -90.0f, 390.0f)) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                } else {
                    if (IN_RECT(obj, lavaTileIsle_tileBRects[1])) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                }
            }
            break;
        case 2:
            if (lavaTileIsle_tileBNo == 2) {
                max = lavaTileIsle_tileBPos[2].x + CELL_HALF + EDGE_SIZE;
                min = lavaTileIsle_tileBPos[2].x - CELL_HALF - EDGE_SIZE;
                if (lavaTileIsle_tileBObj->work[0] == LAVA_TILE_MOVE) {
                    if (IN_RANGE_B(obj->trans.z, lavaTileIsle_tileBRects[gap].minZ, lavaTileIsle_tileBRects[gap].maxZ) &&
                        OUT_OF_TILE(obj->trans.x, min, max, -390.0f, 90.0f)) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                } else {
                    if (IN_RECT(obj, lavaTileIsle_tileBRects[2])) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                }
            } else if (lavaTileIsle_tileBNo == 1) {
                max = lavaTileIsle_tileBPos[1].x + CELL_HALF + EDGE_SIZE;
                min = lavaTileIsle_tileBPos[1].x - CELL_HALF - EDGE_SIZE;
                if (lavaTileIsle_tileBObj->work[0] == LAVA_TILE_MOVE) {
                    if (IN_RANGE_B(obj->trans.z, lavaTileIsle_tileBRects[gap].minZ, lavaTileIsle_tileBRects[gap].maxZ) &&
                        OUT_OF_TILE(obj->trans.x, min, max, -90.0f, 390.0f)) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                } else {
                    if (IN_RECT(obj, lavaTileIsle_tileBRects[2])) {
                        MgPlayerHitFlagSet(obj, 1, 1);
                        lavaTileIsle_PlayerKeepInGap(obj);
                        return result;
                    } else {
                        MgPlayerHitFlagSet(obj, 1, 2);
                    }
                }
            }
            break;
        case 3:
            max = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x + CELL_HALF + EDGE_SIZE;
            min = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x - CELL_HALF - EDGE_SIZE;
            if (lavaTileIsle_tileBObj->work[0] == LAVA_TILE_MOVE) {
                if (IN_RANGE_B(obj->trans.z, lavaTileIsle_tileBRects[gap].minZ, lavaTileIsle_tileBRects[gap].maxZ) &&
                    OUT_OF_TILE(obj->trans.x, min, max, -390.0f, 90.0f)) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            } else {
                if (IN_RECT(obj, lavaTileIsle_tileBRects[3])) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            }
            break;
        case 4:
            max = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z + CELL_HALF + EDGE_SIZE;
            min = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z - CELL_HALF - EDGE_SIZE;
            if (lavaTileIsle_tileBObj->work[0] == LAVA_TILE_MOVE) {
                if (IN_RANGE_B(obj->trans.x, lavaTileIsle_tileBRects[gap].minX, lavaTileIsle_tileBRects[gap].maxX) &&
                    OUT_OF_TILE(obj->trans.z, min, max, -390.0f, 90.0f)) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            } else {
                if (IN_RECT(obj, lavaTileIsle_tileBRects[4])) {
                    MgPlayerHitFlagSet(obj, 1, 1);
                    lavaTileIsle_PlayerKeepInGap(obj);
                    return result;
                } else {
                    MgPlayerHitFlagSet(obj, 1, 2);
                }
            }
            break;
    }
    minX = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x - CELL_HALF;
    maxX = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x + CELL_HALF;
    minZ = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z - CELL_HALF;
    maxZ = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z + CELL_HALF;
    if (minX < obj->trans.x && obj->trans.x < maxX && minZ < obj->trans.z && obj->trans.z < maxZ) {
        state = lavaTileIsle_tileAObj->work[0];
        if (state == LAVA_TILE_SHAKE_START || state == LAVA_TILE_SHAKE_END) {
            obj->work[0] = 1;
            return result;
        }
    }
    minX = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x - CELL_HALF;
    maxX = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x + CELL_HALF;
    minZ = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z - CELL_HALF;
    maxZ = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z + CELL_HALF;
    if (minX < obj->trans.x && obj->trans.x < maxX && minZ < obj->trans.z && obj->trans.z < maxZ) {
        state = lavaTileIsle_tileAObj->work[0];
        if (state == LAVA_TILE_SHAKE_START || state == LAVA_TILE_SHAKE_END) {
            obj->work[0] = 2;
        }
    }
    return result;
}

// Keeps a falling player inside the gap, so that the player does not touch the tiles beside it.
void lavaTileIsle_PlayerKeepInGap(omObjData *obj) {
    f32 maxXA = 0.0f;
    f32 minXA = 0.0f;
    f32 maxZA = 0.0f;
    f32 minZA = 0.0f;
    f32 maxXB = 0.0f;
    f32 minXB = 0.0f;
    f32 maxZB = 0.0f;
    f32 minZB = 0.0f;
    f32 x = obj->trans.x;
    f32 z = obj->trans.z;

    f32 tileZ = 0.0f;
    f32 tileXB;
    f32 tileZB;
    f32 size;
    s8 cell;

    if (z < -120.0f) {
        if (x < -120.0f) {
            cell = 0;
        } else if (x >= 120.0f) {
            cell = 2;
        } else {
            cell = 1;
        }
    } else if (z >= 120.0f) {
        if (x < -120.0f) {
            cell = 6;
        } else if (x >= 120.0f) {
            cell = 8;
        } else {
            cell = 7;
        }
    } else {
        if (x < -120.0f) {
            cell = 3;
        } else if (x >= 120.0f) {
            cell = 5;
        } else {
            cell = 4;
        }
    }
    if (cell < 5 && cell != 2) {
        maxXA = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x + CELL_HALF;
        minXA = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x - CELL_HALF;
        maxZA = tileZ + CELL_HALF;
        minZA = tileZ - CELL_HALF;
    } else {
        tileXB = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x;
        tileZB = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z;
        maxXB = tileXB + CELL_HALF;
        minXB = tileXB - CELL_HALF;
        maxZB = tileZB + CELL_HALF;
        minZB = tileZB - CELL_HALF;
    }
    size = 60.0f;
    switch (cell) {
        case 0:
            if (minXA <= x + size && lavaTileIsle_tileAObj->work[2] == 1) {
                x = minXA - CELL_HALF;
            }
            if (x + size >= -120.0f) {
                z = -CELL_SIZE;
            } else if (z + size >= -120.0f) {
                z = -CELL_SIZE;
            }
            break;
        case 1:
            if (minZA <= z + size && lavaTileIsle_tileAObj->work[2] == 2) {
                z = minZA - CELL_HALF;
            } else if (z + size >= -120.0f) {
                z = -CELL_SIZE;
            }
            if (x - size <= -120.0f || x + size >= 120.0f) {
                x = 0.0f;
            }
            break;
        case 2:
            if (minZA <= z + size && lavaTileIsle_tileBObj->work[2] == 7) {
                z = minZA - CELL_HALF;
            } else if (z + size >= -120.0f) {
                z = -CELL_SIZE;
            }
            if (x - size <= 120.0f) {
                x = CELL_SIZE;
            }
            break;
        case 3:
            if (z - size <= maxZA && lavaTileIsle_tileAObj->work[2] == 0) {
                z = maxZA + CELL_HALF;
            } else if (z - size <= -120.0f || z + size >= 120.0f) {
                z = 0.0f;
            }
            if (x + size >= -120.0f) {
                x = -CELL_SIZE;
            }
            break;
        case 4:
            if (x - size <= maxXA && lavaTileIsle_tileAObj->work[2] == 3) {
                x = maxXA + CELL_HALF;
            } else if (x - size <= -120.0f || x + size >= 120.0f) {
                x = 0.0f;
            }
            if (z - size <= -120.0f || z + size >= 120.0f) {
                z = 0.0f;
            }
            break;
        case 5:
            if (z - size <= maxZB && lavaTileIsle_tileBObj->work[2] == 6) {
                z = maxZB + CELL_HALF;
            } else if (minZB <= z + size && lavaTileIsle_tileBObj->work[2] == 0) {
                z = minZB - CELL_HALF;
            } else if (z - size <= -120.0f || z + size >= 120.0f) {
                z = 0.0f;
            }
            if (x - size <= 120.0f) {
                x = CELL_SIZE;
            }
            break;
        case 6:
            if (minXB <= x + size && lavaTileIsle_tileBObj->work[2] == 3) {
                x = minXB - CELL_HALF;
            } else if (x + size >= -120.0f) {
                x = -CELL_SIZE;
            }
            if (z - size <= 120.0f) {
                z = CELL_SIZE;
            }
            break;
        case 7:
            if (x - size <= maxXB && lavaTileIsle_tileBObj->work[2] == 2) {
                x = maxXB + CELL_HALF;
            } else if (minXB <= x + size && lavaTileIsle_tileBObj->work[2] == 4) {
                x = minXB - CELL_HALF;
            } else if (x + size >= 120.0f || x - size <= -120.0f) {
                x = 0.0f;
            }
            if (z - size <= 120.0f) {
                z = CELL_SIZE;
            }
            break;
        case 8:
            if (x - size <= maxXB && lavaTileIsle_tileBObj->work[2] == 1) {
                x = maxXB + CELL_HALF;
            } else if (x - size <= 120.0f) {
                x = CELL_SIZE;
            }
            if (z - size <= maxZB && lavaTileIsle_tileBObj->work[2] == 5) {
                z = maxZB + CELL_HALF;
            } else if (z - size <= 120.0f) {
                z = CELL_SIZE;
            }
            break;
    }
    obj->trans.x = x;
    obj->trans.z = z;
}

// Tells that a player who falls through a gap does not land.
s32 lavaTileIsle_PlayerFallCheck(omObjData *obj) {
    return ((MgPlayerData *)obj->data)->hitFlags[1] == 1;
}

// Lifts and lowers a player with the shaking tile.
void lavaTileIsle_PlayerHeightSet(omObjData *obj, s32 group) {
    if (((MgPlayerData *)obj->data)->velY == VEL_Y_GROUNDED && mgPlayStat == MG_PLAY_GAME && !(obj->trans.y < 0.0f)) {
        if (group == 0) {
            obj->trans.y = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].y + CELL_HALF + 20.0f;
        } else if (group == 1) {
            obj->trans.y = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].y + CELL_HALF + 20.0f;
        }
    }
}

// Turns a player to the camera and starts the motion of the winner or of a draw.
void lavaTileIsle_PlayerWinMain(omObjData *obj) {
    MgPlayerData *data;
    s32 i;

    if (!(obj->trans.y < 0.0f)) {
        data = obj->data;
        if (data->velY == VEL_Y_GROUNDED) {
            if (data->angle < 0.0f) {
                data->angle += 360.0f;
            } else if (data->angle > 360.0f) {
                data->angle -= 360.0f;
            }
            if (data->angle > 20.0f && data->angle < 180.0f) {
                data->angle -= 20.0f;
            } else if (data->angle >= 180.0f && data->angle < 340.0f) {
                data->angle += 20.0f;
            } else {
                data->angle = 0.0f;
            }
            for (i = 0; i < 4; i++) {
                if (MgPlayerObjs[i]->trans.y < 0.0f) {
                    break;
                }
            }
            if (data->angle == 0.0f && _CheckFlag(FLAG_COASTER) == 0) {
                if (lavaTileIsle_result == 0) {
                    if (lavaTileIsle_isVoicePlayed == 0) {
                        CharVoicePlay(CharFileNoTbl[gPlayers[data->playerNo].character].motionDir | 0x4E);
                        lavaTileIsle_isVoicePlayed = 1;
                    }
                    MgPlayerMotionSet(obj, 0xD);
                } else if (lavaTileIsle_result == 1) {
                    MgPlayerMotionSet(obj, 0xE);
                }
                MgPlayerMotionUpdate(obj);
            }
        }
    }
}
