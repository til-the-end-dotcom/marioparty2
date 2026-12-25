/*
 * Speed Hockey: the players.
 * Moves the four players with their paddles, and chooses where a computer player goes.
 */
#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "engine/input.h"
#include "overlays/ovl_1D.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

/* half of the field minus half of the paddle minus a margin */
#define GOAL_LIMIT_Z (54.65f - 20.35f - 0.5f)
#define SET_COM_GOAL(work, z) \
    (work)->goalZ = z; \
    if ((work)->goalZ < -GOAL_LIMIT_Z) { \
        (work)->goalZ = -GOAL_LIMIT_Z; \
    } else if ((work)->goalZ > GOAL_LIMIT_Z) { \
        (work)->goalZ = GOAL_LIMIT_Z; \
    } \
    (work)->goalRange = 8.0f; \
    (work)->comMode = COM_MOVE

#define SIGN(x) (((x) < 0.0f) ? -1.0f : (((x) > 0.0f) ? 1.0f : 0.0f))

/* what a computer player does */
enum { COM_WAIT, COM_CHOOSE, COM_MOVE };

typedef struct PaddleMotion {
    /* 0x00 */ s16 length;
    /* 0x02 */ s16 loopStart;
} PaddleMotion;

typedef struct PaddlePlayerWork {
    /* 0x00 */ s16 player;
    /* 0x02 */ s16 port;
    /* 0x04 */ s16 team;
    /* 0x06 */ s16 endStep;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ u16 comMode;
    /* 0x0C */ s16 comTimer;
    /* 0x0E */ s16 comLevel;
    /* 0x10 */ f32 goalZ;
    /* 0x14 */ f32 goalRange;
    /* 0x18 */ s32 motion;
    /* 0x1C */ PaddleMotion motions[3];
    /* 0x28 */ s32 endTimer;
    /* 0x2C */ s32 unk2C;
} PaddlePlayerWork; // sizeof 0x30

typedef struct ComLevel {
    /* 0x00 */ s8 wait;
    /* 0x01 */ s8 stick;
    /* 0x02 */ s8 stickNear;
    /* 0x03 */ s8 missRate;
} ComLevel;

typedef struct MotionSetup {
    /* 0x00 */ s32 file;
    /* 0x04 */ s16 loopStart; // where the motion starts over; below 0: play it once
} MotionSetup;

typedef void (*PaddleComFunc)(omObjData *, PaddlePlayerWork *);

extern f32 speedHockey_PlayerX[];
extern f32 speedHockey_PlayerRotY[];
extern ComLevel speedHockey_ComLevels[];
extern s32 speedHockey_PlayerFiles[];
extern MotionSetup speedHockey_PlayerMotions[][3];
extern PaddleComFunc speedHockey_ComFuncs[];
extern omObjFunc speedHockey_PlayerModeFuncs[];
extern omObjFunc speedHockey_PlayerFuncs[];
extern omObjData **speedHockey_PlayerObjs[];

void speedHockey_PlayerMain(omObjData *obj);

// Starts a motion of a player.
void speedHockey_PlayerMotionSet(omObjData *obj, s32 motion) {
    PaddlePlayerWork *work = obj->data;

    if (work->motions[motion].loopStart < 0) {
        Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, work->motions[motion].length / 5, 0);
        work->motion = motion;
    } else {
        Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, work->motions[motion].length / 5, 2);
        Hu3DMotionShiftStartSet(obj->model[0], work->motions[motion].loopStart);
        work->motion = motion;
    }
}

// Computer player: waits.
void speedHockey_ComWait(omObjData *obj, PaddlePlayerWork *work) {
    work->comTimer--;
    if (work->comTimer < 0) {
        work->comMode = COM_CHOOSE;
    }
    speedHockey_PadSet(work->port, 0, 0, 0, 0);
}

// Computer player: chooses the next place.
void speedHockey_ComChoose(omObjData *obj, PaddlePlayerWork *work) {
    Vec dir;
    Vec pos;
    Vec prevPos;

    if (rand8() % 10 < speedHockey_ComLevels[work->comLevel].missRate) {
        SET_COM_GOAL(work, rand8() % 80 - 40.0f + 0.0f);
    } else {
        speedHockey_PuckGet(&dir, &pos, &prevPos);
        if (dir.x * obj->trans.x > 0.0f) {
            SET_COM_GOAL(work, pos.z);
        }
    }
}

// Computer player: moves to the place.
void speedHockey_ComMove(omObjData *obj, PaddlePlayerWork *work) {
    f32 dist = obj->trans.z - work->goalZ;
    f32 absDist = ABS(dist);

    if (absDist < work->goalRange) {
        work->comMode = COM_WAIT;
        work->comTimer = speedHockey_ComLevels[work->comLevel].wait;
        speedHockey_PadSet(work->port, 0, 0, 0, 0);
    } else {
        if (absDist < work->goalRange * 2.0f) {
            dist = speedHockey_ComLevels[work->comLevel].stickNear * SIGN(dist);
        } else {
            dist = speedHockey_ComLevels[work->comLevel].stick * SIGN(dist);
        }
        speedHockey_PadSet(work->port, 0, dist, 0, 0);
    }
}

// Runs the computer players during the game.
void speedHockey_PlayerPlay(omObjData *obj) {
    PaddlePlayerWork *work = obj->data;

    if (gPlayers[work->player].flags & PLAYER_IS_CPU) {
        speedHockey_ComFuncs[work->comMode](obj, work);
    }
}

// A player after the end: enters the winners and shows the motion.
void speedHockey_PlayerEnd(omObjData *obj) {
    PaddlePlayerWork *work = obj->data;

    switch (work->endStep) {
        case 0:
            if (work->endTimer++ > 30) {
                if (speedHockey_WinnerSideGet() == work->team) {
                    speedHockey_WinnerAdd(work->player);
                }
                if (_CheckFlag(FLAG_COASTER)) {
                    work->endStep += 2;
                } else {
                    work->endStep++;
                }
            }
            break;
        case 1:
            if (speedHockey_WinnerSideGet() == work->team) {
                CharFXPlayPlayer(0x103, work->player);
                speedHockey_PlayerMotionSet(obj, 1);
            } else {
                speedHockey_PlayerMotionSet(obj, 2);
            }
            work->endStep++;
            break;
    }
}

// A player.
void speedHockey_PlayerMain(omObjData *obj) {
    PaddlePlayerWork *work = obj->data;
    Vec pos;
    Vec prevPos;
    Vec dir;
    s8 stick;
    f32 z;

    if (speedHockey_PlayerModeFuncs[speedHockey_ModeGet()] != NULL) {
        speedHockey_PlayerModeFuncs[speedHockey_ModeGet()](obj);
    }
    stick = HuPadStkY[work->port];
    if (ABS(stick) >= 6) {
        if (stick < -60) {
            stick = -60;
        } else if (stick > 60) {
            stick = 60;
        }
        z = obj->trans.z - stick * 0.82f * 0.1f;
        if (z < -GOAL_LIMIT_Z) {
            z = -GOAL_LIMIT_Z;
        }
        if (z > GOAL_LIMIT_Z) {
            z = GOAL_LIMIT_Z;
        }
        speedHockey_PuckGet(&dir, &pos, &prevPos);
        if (ABS(pos.x - obj->trans.x) > 12.91f && ABS(prevPos.x - obj->trans.x) > 12.91f) {
            obj->trans.z = z;
        } else if (ABS(pos.z - z) > 20.35f && ABS(prevPos.z - z) > 20.35f) {
            obj->trans.z = z;
        }
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    if (speedHockey_PaddleHitCheck(obj)) {
        omVibrate(work->player, 10, 0, 10);
    }
}

// Loads one player.
void speedHockey_PlayerInit(omObjData *obj, s32 player, s32 team, s32 side) {
    PaddlePlayerWork *work;
    s8 character = gPlayers[player].character;
    s32 i;

    obj->model[0] = ModelRead3(speedHockey_PlayerFiles[character], 0x6D9);
    obj->model[1] = ModelRead2(13, 0x6D9);
    MgModelVtxBufCopy(obj->model[1]);
    work = HuMemAllocTag(sizeof(PaddlePlayerWork), OM_OBJ_TAG);
    HANG_IF(work == NULL);
    memset(work, 0, sizeof(PaddlePlayerWork));
    obj->data = work;
    for (i = 0; i < 3; i++) {
        obj->motion[i] = Hu3DMotionCreate(DataRead(speedHockey_PlayerMotions[character][i].file), 0x18);
        HANG_IF(obj->motion[i] < 0);
        work->motions[i].length = Hu3DMotionMaxTimeGet(obj->motion[i]);
        work->motions[i].loopStart = speedHockey_PlayerMotions[character][i].loopStart;
    }
    speedHockey_PlayerMotionSet(obj, 0);
    work->player = player;
    work->port = gPlayers[player].port;
    if (team == 0) {
        work->team = 0;
    } else {
        work->team = 1;
    }
    switch (gPlayers[player].cpu_difficulty) {
        case 0:
            work->comLevel = 0;
            break;
        case 1:
            work->comLevel = 1;
            break;
        case 2:
            work->comLevel = 2;
            break;
        case 3:
            work->comLevel = 3;
            break;
        default:
            HANG_IF(TRUE);
            break;
    }
    omSetTra(obj, speedHockey_PlayerX[side], 10.5f, 0.0f);
    omSetRot(obj, 0.0f, speedHockey_PlayerRotY[side], 0.0f);
    omSetSca(obj, 0.15f, 0.15f, 0.15f);
    Hu3DModelPosSet(obj->model[1], speedHockey_PlayerX[side], 10.5f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 0.15f, 0.15f, 0.15f);
}

// First step of player 1.
void speedHockey_Player1Init(omObjData *obj) {
    s32 team;
    s32 side;

    switch (gPlayers[0].group) {
        case 0:
            team = 0;
            side = 1;
            break;
        case 1:
            team = 0;
            side = 0;
            break;
        case 2:
            team = 1;
            side = 2;
            break;
        case 3:
            team = 1;
            side = 3;
            break;
    }
    speedHockey_PlayerInit(obj, 0, team, side);
    speedHockey_PaddleOwnerSet(side, obj);
    obj->func = speedHockey_PlayerMain;
}

// First step of player 2.
void speedHockey_Player2Init(omObjData *obj) {
    s32 team;
    s32 side;

    switch (gPlayers[1].group) {
        case 0:
            team = 0;
            side = 1;
            break;
        case 1:
            team = 0;
            side = 0;
            break;
        case 2:
            team = 1;
            side = 2;
            break;
        case 3:
            team = 1;
            side = 3;
            break;
    }
    speedHockey_PlayerInit(obj, 1, team, side);
    speedHockey_PaddleOwnerSet(side, obj);
    obj->func = speedHockey_PlayerMain;
}

// First step of player 3.
void speedHockey_Player3Init(omObjData *obj) {
    s32 team;
    s32 side;

    switch (gPlayers[2].group) {
        case 0:
            team = 0;
            side = 1;
            break;
        case 1:
            team = 0;
            side = 0;
            break;
        case 2:
            team = 1;
            side = 2;
            break;
        case 3:
            team = 1;
            side = 3;
            break;
    }
    speedHockey_PlayerInit(obj, 2, team, side);
    speedHockey_PaddleOwnerSet(side, obj);
    obj->func = speedHockey_PlayerMain;
}

// First step of player 4.
void speedHockey_Player4Init(omObjData *obj) {
    s32 team;
    s32 side;

    switch (gPlayers[3].group) {
        case 0:
            team = 0;
            side = 1;
            break;
        case 1:
            team = 0;
            side = 0;
            break;
        case 2:
            team = 1;
            side = 2;
            break;
        case 3:
            team = 1;
            side = 3;
            break;
    }
    speedHockey_PlayerInit(obj, 3, team, side);
    speedHockey_PaddleOwnerSet(side, obj);
    obj->func = speedHockey_PlayerMain;
}

// Adds the four players.
void speedHockey_PlayersCreate(void) {
    s32 i;

    omMakeGroup(0, 4);
    speedHockey_PlayerObjs[0] = omGetGroupMemberList(0);
    for (i = 0; i < 4; i++) {
        speedHockey_PlayerObjs[0][i] = omAddObj(2, 2, 3, 0, speedHockey_PlayerFuncs[i]);
    }
}

// Removes the four players.
void speedHockey_PlayersKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omDelObj(omGetGroupMember(0, i));
    }
}
