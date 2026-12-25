/*
 * Platform Peril: the computer players.
 * Chooses the stick and the jump: aims at the next platform, keeps away from walls and other players, and jumps for
 * coins.
 */
#include "common.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/util.h"
#include "math.h"
#include "overlays/ovl_28.h"
#include "libfuncs.h"

/* random number of a computer player: the better it is, the farther it may steer to the side */
#define COM_RAND(player) (rand16() % (platformPeril_ComSkill[(player)] + 6))
#define RAND_RANGE(min, max) (rand16() % ((max) - (min) + 1) + (min))
#define COM_STICK(player)                                                                          \
    RAND_RANGE(50 + platformPeril_ComSkill[(player)],                                     \
               60 + platformPeril_ComSkill[(player)])
#define GRID(n) ((n) * 100)

/* angles of the stick of a computer player */
#define STEER_RIGHT 35.0f
#define STEER_LEFT 55.0f

extern s8 platformPeril_WallColumns[];
extern s8 platformPeril_WallRows[];
extern u8 platformPeril_ComSkill[]; // 3 to 18: more is better
extern f32 platformPeril_ComJumpDist[];

int abs(int);

// Clears the buttons and the stick of a player.
void platformPeril_PadClear(s32 port) {
    s32 no = port & 0xFF;

    HuPadStkX[no] = 0;
    HuPadStkY[no] = 0;
    HuPadBtn[no] = 0;
    HuPadBtnDown[no] = 0;
}

// Sets how well a computer player plays.
void platformPeril_ComInit(u16 difficulty, u8 player) {
    if (platformPeril_IsCoaster != 0) {
        platformPeril_ComSkill[player] = 13;
        platformPeril_ComJumpDist[player] = 0.8f;
    } else {
        switch (difficulty) {
        case 0:
            platformPeril_ComSkill[player] = 3;
            platformPeril_ComJumpDist[player] = 0.4f;
            break;
        case 1:
            platformPeril_ComSkill[player] = 8;
            platformPeril_ComJumpDist[player] = 0.6f;
            break;
        case 3:
            platformPeril_ComSkill[player] = 18;
            platformPeril_ComJumpDist[player] = 1.0f;
            break;
        case 2:
            platformPeril_ComSkill[player] = 13;
            platformPeril_ComJumpDist[player] = 0.8f;
            break;
        }
    }
}

// A computer player goes around another player.
void platformPeril_ComPlayerAvoid(omObjData *obj, f32 *angle) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (obj->work[0] != i) {
            if (abs(obj->trans.x - MgPlayerObjs[i]->trans.x) < 40.0f && MgPlayerObjs[i]->trans.z < obj->trans.z &&
                MgPlayerObjs[i]->trans.z - obj->trans.z < 80.0f) {
                if (abs(obj->trans.x) > 300) {
                    if (obj->trans.x < MgPlayerObjs[i]->trans.x) {
                        *angle += rand16() % 6 + 15.0f;
                    } else {
                        *angle -= rand16() % 6 + 15.0f;
                    }
                } else {
                    if (obj->trans.x < MgPlayerObjs[i]->trans.x) {
                        *angle -= rand16() % 6 + 15.0f;
                    } else {
                        *angle += rand16() % 6 + 15.0f;
                    }
                }
            }
        }
    }
}

// A computer player jumps for a coin.
void platformPeril_ComCoinJump(omObjData *obj) {
    omObjData *item;
    u8 i;
    f32 dist;

    for (i = 0; i < MgObjNum; i++) {
        item = MgObjs[i];
        if (item->work[0] == 1 && ((MgItemWork *)item->data)->active == 1 && rand16() % 3 == 0) {
            dist = obj->trans.z - item->trans.z;
            if (dist < 200.0f && dist > platformPeril_ComJumpDist[obj->work[0]] * 100.0f) {
                if (abs(obj->trans.x - item->trans.x) < 50.0) {
                    obj->work[1] = PERIL_PLAYER_HOP;
                }
            }
        }
    }
}

// A computer player goes around a wall.
void platformPeril_ComWallAvoid(omObjData *obj, f32 *angle) {
    u8 i;

    for (i = 0; i < 6; i++) {
        if (obj->trans.z > -GRID(platformPeril_WallRows[i]) && obj->trans.z - 600.0f < -GRID(platformPeril_WallRows[i])) {
            if (abs(obj->trans.x - GRID(platformPeril_WallColumns[i])) < 100) {
                if (abs(obj->trans.x) > 300) {
                    if (obj->trans.x > GRID(platformPeril_WallColumns[i])) {
                        *angle = STEER_RIGHT - COM_RAND(obj->work[0]);
                    } else {
                        *angle = COM_RAND(obj->work[0]) + STEER_LEFT;
                    }
                } else {
                    if (obj->trans.x > GRID(platformPeril_WallColumns[i])) {
                        *angle = COM_RAND(obj->work[0]) + STEER_LEFT;
                    } else {
                        *angle = STEER_RIGHT - COM_RAND(obj->work[0]);
                    }
                }
            }
        }
    }
}

// A computer player heads for the next platform.
void platformPeril_ComPlatformAim(omObjData *obj, f32 *angle) {
    f32 targetX;

    switch (platformPeril_Nearest[obj->work[0]].type) {
    case PLATFORM_SLIDE:
        if (obj->trans.x > platformPeril_Nearest[obj->work[0]].obj->trans.x + 171.42857f) {
            *angle = 35.0f - rand16() % 11;
        } else if (obj->trans.x < platformPeril_Nearest[obj->work[0]].obj->trans.x - 171.42857f) {
            *angle = rand16() % 11 + 55.0f;
        }
        break;
    case PLATFORM_SMALL:
        targetX = (obj->trans.x < 0.0f) ? -250.0f : 250.0f;
        if (obj->trans.x > targetX + 100.0f) {
            *angle = 25.0f - rand16() % 11;
        } else if (obj->trans.x < targetX - 100.0f) {
            *angle = rand16() % 11 + 65.0f;
        }
        break;
    }
}

// When a computer player jumps.
void platformPeril_ComJump(omObjData *obj, MgPlayerData *work) {
    f32 dist;

    switch (obj->work[1]) {
    case PERIL_PLAYER_RUN:
        if (work->floorNo != -1) {
            dist = obj->trans.z - (platformPeril_Platforms[work->floorNo].z - platformPeril_Platforms[work->floorNo].radius);
            if (dist < (rand16() % 6 + 6) / 10.0f * 100.0f) {
                obj->work[1] = PERIL_PLAYER_JUMP;
                obj->work[2] = 0;
            }
            platformPeril_ComCoinJump(obj);
        }
        break;
    case PERIL_PLAYER_JUMP:
        obj->work[2]++;
        if (obj->work[2] < 10) {
            HuPadBtn[work->padNo] |= A_BUTTON;
            HuPadBtnDown[work->padNo] |= A_BUTTON;
        } else {
            obj->work[2] = 0;
            obj->work[1] = PERIL_PLAYER_RUN;
        }
        break;
    case PERIL_PLAYER_HOP:
        obj->work[2]++;
        if (obj->work[2] < 2) {
            HuPadBtn[work->padNo] |= A_BUTTON;
            HuPadBtnDown[work->padNo] |= A_BUTTON;
        } else {
            obj->work[2] = 0;
            obj->work[1] = PERIL_PLAYER_RUN;
        }
        break;
    }
}

// Controls a computer player.
void platformPeril_ComMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    f32 angle = 45.0f;

    if (obj->work[1] != PERIL_PLAYER_GOAL) {
        platformPeril_PadClear((u8)work->padNo);
        platformPeril_ComPlatformAim(obj, &angle);
        platformPeril_ComWallAvoid(obj, &angle);
        platformPeril_ComPlayerAvoid(obj, &angle);
        HuPadStkX[work->padNo] = COM_STICK(obj->work[0]) * sindf(angle);
        HuPadStkY[work->padNo] = COM_STICK(obj->work[0]) * cosdf(angle);
        platformPeril_ComJump(obj, work);
    }
}

