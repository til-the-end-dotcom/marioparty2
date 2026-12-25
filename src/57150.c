/*
 * Board: places players on spaces, turns them, and moves them along the paths.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/1006F0.c.
 */
#include "common.h"
#include "game/board.h"
#include "types.h"
#include "enums.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

typedef struct MBPosMoveWork {
    /* 0x00 */ Vec from;
    /* 0x0C */ Vec to;
    /* 0x18 */ Vec *out;
    /* 0x1C */ s32 interpolationTime;
} MBPosMoveWork;

typedef struct MBPosStepWork {
    Vec from;
    Vec to;
    Vec* out;
    f32 speed;
} MBPosStepWork;

typedef struct MBVecTurnWork {
    Vec from;
    Vec to;
    Vec* out;
    s32 frames;
} MBVecTurnWork;

extern s32 mbWinComWaitTbl[];

extern f32 mbMasuCornerOfsTbl[][2];

void sMBVecTurnProc(void);

// Copy a space's position to out; playerNo is not used. The player placing and moving functions call it.
void MBMasuPosGet(s16 playerNo, s16 spaceIdx, Vec* out) {
    SpaceData* space = GetSpaceData(spaceIdx);

    out->x = space->coords.x;
    out->y = space->coords.y;
    out->z = space->coords.z;
}

// Position of one of the corners of a space, where a player stands who shares it.
void MBMasuCornerPosGet(s16 corner, s16 spaceIdx, Vec *out) {
    SpaceData *space = GetSpaceData(spaceIdx);

    out->x = space->coords.x + mbMasuCornerOfsTbl[corner][0];
    out->y = space->coords.y;
    out->z = space->coords.z + mbMasuCornerOfsTbl[corner][1];
}

// Put a player's model on a space. Used when a board starts and when players swap places.
void MBPlayerPosMasuSet(s16 playerNo, s16 spaceIdx) {
    MBMasuPosGet(playerNo, spaceIdx, &gPlayers[playerNo].player_obj->coords);
}

// Unit vector pointing from the first point to the second.
void MBVecDirGet(Vec *from, Vec *to, Vec *dir) {
    HuVecSubtract(dir, to, from);
    MBVecNormalize(dir);
}

// Make a player face a point.
void MBPlayerDirPosSet(s16 playerIdx, Vec* pos) {
    Object* playerObj;

    playerObj = BoardPlayerGet(playerIdx)->player_obj;
    MBVecDirGet(&playerObj->coords, pos, &playerObj->rot);
}

// Make a model face a space.
void MBModelDirMasuSet(Object* model, s16 masuNo) {
    MBVecDirGet(&model->coords, &GetSpaceData(masuNo)->coords, &model->rot);
}

// Set a vector to (0, 0, 1), the forward direction. Callers turn models toward it.
void MBVecForwardSet(Vec* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 1.0f;
}

// Turn a player's model to face forward.
void MBPlayerForwardSet(s16 playerNo) {
    MBVecForwardSet(&BoardPlayerGet(playerNo)->player_obj->rot);
}

// Tilt and turn a model toward the camera.
void MBModelCameraFace(Object* obj) {
    Vec dir;
    Vec flatDir;

    HuVecSubtract(&dir, &gCameraList->pos, &obj->coords);
    HuVecCopyXYZ(&flatDir, dir.x, 0.0f, dir.z);
    obj->omObj1->rot.x = -MBVecAngleBetweenGet(&dir, &flatDir);
    MBVecDirGet(&obj->coords, &gCameraList->pos, &dir);
    obj->omObj1->rot.y = MBVecAngleGet(&dir);
    obj->omObj1->rot.z = 0;
}

// Swap the board positions of two players.
void MBPlayerMasuSwap(s16 playerNo1, s16 playerNo2) {
    GW_PLAYER *player1 = BoardPlayerGet(playerNo1);
    GW_PLAYER *player2 = BoardPlayerGet(playerNo2);
    s16 temp;

    temp = player1->cur_chain_index;
    player1->cur_chain_index = player2->cur_chain_index;
    player2->cur_chain_index = temp;
    temp = player1->cur_space_index;
    player1->cur_space_index = player2->cur_space_index;
    player2->cur_space_index = temp;
    temp = player1->next_chain_index;
    player1->next_chain_index = player2->next_chain_index;
    player2->next_chain_index = temp;
    temp = player1->next_space_index;
    player1->next_space_index = player2->next_space_index;
    player2->next_space_index = temp;
}

// Set the color the player's box shows for the kind of space landed on.
void MBPlayerMasuColorSet(s16 playerNo, s16 spaceType) {
    GW_PLAYER* player = BoardPlayerGet(playerNo);
    u8 newColor;

    switch (spaceType) {
    case SPACE_BLUE:
        newColor = SPACE_BLUE;
        break;
    case SPACE_RED:
    case SPACE_BOWSER:
        newColor = SPACE_RED;
        break;
    case SPACE_NONE:
    case SPACE_HAPPENING:
    case SPACE_CHANCE_TIME:
    case SPACE_ITEM:
    case SPACE_BANK:
    case SPACE_BATTLE:
        newColor = SPACE_GREEN;
        break;
    default:
        newColor = SPACE_NONE;
        break;
    }
    player->player_space_color = newColor;
}

// Return the stars of all players added together.
s16 MBTotalStarGet(void) {
    s32 starTotal = 0;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        starTotal += BoardPlayerGet(i)->stars;
    }
    return starTotal;
}

// True with roughly the given percent chance.
s16 MBRandCheck100(s8 percent) {
    u8 randByte = rand8();
    s32 chance = percent;
    return (randByte * 99 >> 8) < chance;
}

// Return the turns left, counting the current one. The computer player's decision trees use it.
s16 MBTurnRemain(void) {
    GW_SYSTEM *system = &GwSystem;

    return system->total_turns - system->current_turn + 1;
}

// 1 if the stick is pushed at least this far.
s16 MBPadStickTiltCheck(s16 padNo, f32 min) {
    Vec stick;
    s32 tilted;

    stick.x = HuPadStkX[padNo];
    stick.y = 0.0f;
    stick.z = HuPadStkY[padNo];
    
    if (!(min <= HuVecGetLength3F(&stick))) {
        tilted = 0;
    } else {
        tilted = 1;
    }
    return tilted;
}

// Set the computer player's message wait from a small table.
void MBWinComWaitSpeedSet(s16 index) {
    MBWinComWaitSet(mbWinComWaitTbl[index]);
}

// Rotate a direction from one heading to another over a number of frames, the shorter way round.
void sMBVecTurnProc(void) {
    MBVecTurnWork *work = HuPrcCurrentGet()->user_data;
    s32 time = work->frames;
    f32 diff;
    f32 step;
    f32 angle;

    angle = MBVecAngleGet(&work->from);
    diff = MBVecAngleGet(&work->to) - angle;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    step = MBVecAngleBetweenGet(&work->from, &work->to) / time;
    if (!(diff < 180.0f)) {
        step = -step;
    }
    angle = 0.0f;
    diff = step;
    while (work->frames != 0) {
        HuVecCopy3F(work->out, &work->from);
        angle += diff;
        MBVecRotateY(work->out, angle);
        work->frames--;
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Start turning a direction from one heading to another over some frames.
Process* MBVecTurnCreate(Vec* from, Vec* to, Vec* out, s32 frames) {
    Process* proc = omAddPrcObj(sMBVecTurnProc, 0x4001U, 0, 0x50);
    MBVecTurnWork* work = HuMemMemoryAlloc(proc->heap, sizeof(MBVecTurnWork));

    proc->user_data = work;
    HuVecCopyXYZ(&work->from, from->x, 0.0f, from->z);
    HuVecCopyXYZ(&work->to, to->x, 0.0f, to->z);
    work->out = out;
    work->frames = frames;
    return proc;
}

// Turn a player toward a space over a number of frames.
void MBPlayerTurnMasu(s16 playerNo, s32 frames, s16 masuAbsIndex) {
    GW_PLAYER* player = BoardPlayerGet(playerNo);
    Vec dir;

    HuVecSubtract(&dir, &GetSpaceData(masuAbsIndex)->coords, &player->player_obj->coords);
    MBVecNormalize(&dir);
    MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, frames);
}

// Move a position in a straight line over a fixed number of frames.
void MBPosMoveProc(void) {
    MBPosMoveWork *work = HuPrcCurrentGet()->user_data;
    s32 interpolationTime = work->interpolationTime;

    while (work->interpolationTime) {
        HuVecSubtract(work->out, &work->to, &work->from);
        HuVecMulScalar(work->out, 1.0f - ((1.0f / (f32)interpolationTime) * (f32)(work->interpolationTime - 1)), work->out);
        HuVecAdd(work->out, work->out, &work->from);
        work->interpolationTime--;
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Start a straight move from one point to another over a number of frames.
Process *MBPlayerPosMoveCreate(Vec *from, Vec *to, Vec *outVec, s32 interpolationTime) {
    Process *interpolationProcess = omAddPrcObj(MBPosMoveProc, 0x4001, 0, 0x50);
    MBPosMoveWork *work = HuMemMemoryAlloc(interpolationProcess->heap, sizeof(MBPosMoveWork));

    interpolationProcess->user_data = work;
    work->from = *from;
    work->to = *to;
    work->out = outVec;
    work->interpolationTime = interpolationTime;
    return interpolationProcess;
}

// Walk a player to the next space in the given number of frames and wait.
void MBPlayerPosMoveSet(s16 playerNo, s32 interpolationFrameTotal) {
    Vec from;
    Vec to;
    Process *proc;
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    MBMasuPosGet(playerNo, MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index), &from);
    MBMasuPosGet(playerNo, MBMasuLinkMasuIdGet(player->next_chain_index, player->next_space_index), &to);
    MBVecDirGet(&from, &to, &player->player_obj->rot);
    proc = MBPlayerPosMoveCreate(&from, &to, &player->player_obj->coords, interpolationFrameTotal);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
}

// Move a position toward a target at a fixed speed, ending exactly on it.
static void sMBPosStepProc(void) {
    MBPosStepWork* work = HuPrcCurrentGet()->user_data;
    f32 speed = work->speed;
    Vec* target = &work->to;
    
    while (!(HuVecDistance(&work->from, target) < speed)) {
        HuVecSubtract(work->out, target, &work->from);
        MBVecNormalize(work->out);
        HuVecMulScalar(work->out, speed, work->out);
        HuVecAdd(work->out, work->out, &work->from);
        HuVecCopy3F(&work->from, work->out);
        HuPrcVSleep();
    }

    HuVecCopy3F(work->out, &work->to);
    omDelPrcObj(NULL);
}

// Start a move toward a target at a fixed speed.
Process* MBPosStepCreate(Vec* from, Vec* to, Vec* out, f32 speed) {
    Process* proc = omAddPrcObj(sMBPosStepProc, 0x4001, 0, 0x50);
    MBPosStepWork* work = HuMemMemoryAlloc(proc->heap, sizeof(MBPosStepWork));

    proc->user_data = work;
    work->from = *from;
    work->to = *to;
    work->out = out;
    work->speed = speed;
    return proc;
}

// Process: move a point toward a target by a fixed step each frame and end after the step taken from within one step of it.
static void sMBPosStepEndProc(void) {
    MBPosStepWork* work = HuPrcCurrentGet()->user_data;
    f32 speed = work->speed;
    s32 done = 0;

    while (1) {
        if (HuVecDistance(&work->from, &work->to) < speed) {
            done = 1;
        }
        HuVecSubtract(work->out, &work->to, &work->from);
        MBVecNormalize(work->out);
        HuVecMulScalar(work->out, speed, work->out);
        HuVecAdd(work->out, work->out, &work->from);
        HuVecCopy3F(&work->from, work->out);
            
        if (done != 0) {
            break;
        }
        HuPrcVSleep();
    }
    

    omDelPrcObj(NULL);
}

// Starts a move toward a target at a fixed speed. The last move is a full step.
Process* MBPosStepEndCreate(Vec* from, Vec* to, Vec* out, f32 speed) {
    Process* proc = omAddPrcObj(sMBPosStepEndProc, 0x4001, 0, 0x50);
    MBPosStepWork* work = HuMemMemoryAlloc(proc->heap, sizeof(MBPosStepWork));

    proc->user_data = work;
    work->from = *from;
    work->to = *to;
    work->out = out;
    work->speed = speed;
    return proc;
}

// Walk a player to the next space at a fixed speed and wait.
void MBPlayerPosStepSet(s16 playerNo, f32 speed) {
    Vec from;
    Vec to;
    GW_PLAYER* player;
    Process* proc;

    player = BoardPlayerGet(playerNo);
    MBMasuPosGet(playerNo, MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index), &from);
    MBMasuPosGet(playerNo, MBMasuLinkMasuIdGet(player->next_chain_index, player->next_space_index), &to);
    MBVecDirGet(&from, &to, &player->player_obj->rot);
    proc = MBPosStepCreate(&from, &to, &player->player_obj->coords, speed);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
}

// Put a player on a space of a path; the space after it becomes the next one. -1 keeps the old value.
void MBMoveMasuSet(s16 playerNo, s16 link, s16 idx) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    if (link >= 0) {
        player->cur_chain_index = link;
        player->next_chain_index = link;
    }
    if (idx >= 0) {
        player->cur_space_index = idx;
        player->next_space_index = idx + 1;
    }
}

// Set the link and space a player moves to next; -1 keeps the old value. Board events use it.
void MBMoveNextMasuSet(s16 playerNo, s16 link, s16 idx) {
    GW_PLAYER* player = BoardPlayerGet(playerNo);

    if (link > -1) {
        player->next_chain_index = link;
    }
    if (idx > -1) {
        player->next_space_index = idx;
    }
}

// A star was handed out: mark its space as used, so that the board picks the next one. If the star
// moves, go on to the board's event 4, the view of the new place, and return 1.
s32 MBStarGetExitCheck(void) {
    s32 ret = 0;

    _SetFlag(GwSystem.star_flag);
    _SetFlag(FLAG_STAR_TAKEN);
    mbBoardData.starModeF = 0;
    if (MBOvlReturnCheck() == 1) {
        if (_CheckFlag(FLAG_STAR_MOVES) != 0) {
            MBOvlCall(-2, 4, 0x192);
            ret = 1;
        }
    } else if (_CheckFlag(FLAG_STAR_MOVES) != 0) {
        MBExitOvlSet(-2, 4, 2);
        ret = 1;
    }
    return ret;
}

// Mark the space of the star as used and turn on starModeF, which changes the pictures of the spaces.
void MBMasuStarModeSet(void) {
    _SetFlag(GwSystem.star_flag);
    _SetFlag(FLAG_STAR_TAKEN);
    mbBoardData.starModeF = 1;
}
