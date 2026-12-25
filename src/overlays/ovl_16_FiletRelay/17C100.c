/*
 * Filet Relay: the players and the fish.
 * The lone player runs the whole course; the three players of the team run a part each and throw the fish to the next
 * one. Every player has a mode (wait, run, throw, catch, done, hit, slide) with one function each.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_16.h"
#include "game/audio.h"
#include "game/mgobj.h"
#include "game/data.h"
#include "game/esprite.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "engine/mallocblock.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define PLAYER_WORK(no) ((RelayPlayerWork *)filetRelay_PlayerObjs[0][no]->data)
/* dir = the direction from "from" to "to", length 1 */
#define GET_DIRECTION(dir, to, from)              \
    do {                                          \
        HuVecSubtract(dir, to, from);       \
        filetRelay_VecNormalize(dir);     \
    } while (0)

typedef struct FishWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec speed;
    /* 0x18 */ Vec rot;
    /* 0x24 */ Vec rotSpeed;
    /* 0x30 */ s32 moving;
    /* 0x34 */ s32 unk34[7];
} FishWork; // sizeof 0x50

/* mode of a player */
enum {
    RELAY_PLAYER_WAIT,
    RELAY_PLAYER_RUN,
    RELAY_PLAYER_THROW,
    RELAY_PLAYER_CATCH,
    RELAY_PLAYER_DONE,
    RELAY_PLAYER_HIT,
    RELAY_PLAYER_SLIDE
};

typedef struct RelayPlayerWork {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 player;
    /* 0x04 */ s8 port;
    /* 0x05 */ s8 pan;
    /* 0x06 */ s8 team;
    /* 0x07 */ s8 order;
    /* 0x08 */ s8 camera;
    /* 0x09 */ s8 character;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec nextPos;
    /* 0x24 */ Vec speed;
    /* 0x30 */ Vec accel;
    /* 0x3C */ Vec normal;
    /* 0x48 */ Vec hitPos;
    /* 0x54 */ f32 move;
    /* 0x58 */ f32 goalZ;
    /* 0x5C */ f32 radius;
    /* 0x60 */ s16 unk60; // only written
    /* 0x62 */ s16 mode;
    /* 0x64 */ s32 motion;
    /* 0x68 */ f32 walkDist;
    /* 0x6C */ RelayMotion motions[12];
    /* 0xCC */ s16 unkCC;
    /* 0xCE */ s16 comLevel;
    /* 0xD0 */ s16 comTimer;
    /* 0xD2 */ s8 unkD2;
    /* 0xD3 */ s8 comStick;
    /* 0xD4 */ f32 comGoalX;
    /* 0xD8 */ f32 comSpeed;
    /* 0xDC */ s32 step;
    /* 0xE0 */ s32 timer;
    /* 0xE4 */ s32 timer2;
    /* 0xE8 */ s32 slideTimer;
    /* 0xEC */ f32 angle;
    /* 0xF0 */ f32 size;
    /* 0xF4 */ f32 angleSpeed;
    /* 0xF8 */ f32 sizeSpeed;
    /* 0xFC */ s16 endStep;
} RelayPlayerWork; // sizeof 0x100

typedef struct RelayCom {
    /* 0x00 */ s8 wait;
    /* 0x01 */ s8 stick;
    /* 0x02 */ s8 unk02;
    /* 0x03 */ s8 rate;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 range;
} RelayCom; // sizeof 0xC

typedef struct RelayComRoute {
    /* 0x00 */ f32 startZ;
    /* 0x04 */ f32 endZ;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 offsetX;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s32 valid;
} RelayComRoute; // sizeof 0x18

typedef struct RelayCharacter {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 spriteFile;
    /* 0x0C */ f32 radius;
} RelayCharacter; // sizeof 0x10

typedef void (*RelayPlayerFunc)(omObjData *, RelayPlayerWork *);

extern Vec filetRelay_StartPos[];
extern RelayCom filetRelay_ComLevels[];
extern RelayComRoute filetRelay_ComRoutes[];
extern u8 filetRelay_PlayerOrders[][3];
extern f32 filetRelay_GoalZ[];
extern RelayCharacter filetRelay_Characters[];
extern RelayMotionSetup filetRelay_PlayerMotions[];
extern Vec filetRelay_ThrowCameraCenter1;
extern Vec filetRelay_ThrowCameraCenter2;
extern Vec filetRelay_ThrowCameraRot1;
extern Vec filetRelay_ThrowCameraRot2;
extern RelayPlayerFunc filetRelay_PlayerFuncs[];
extern Vec filetRelay_EndCameraCenter;
extern Vec filetRelay_EndCameraRot;
extern RelayPlayerFunc filetRelay_PlayerModeFuncs[];
extern s32 filetRelay_FishFiles[];
extern omObjData **filetRelay_PlayerObjs[];
extern s16 filetRelay_MarkerSprites[];
extern omObjData **filetRelay_FishObjs[];
extern s32 filetRelay_OrderNo;
extern s32 filetRelay_OrderCount;

// Moves a fish that was thrown.
void filetRelay_FishMain(omObjData *obj) {
    FishWork *work = obj->data;

    if (work->moving == 1) {
        HuVecMulScalar(&work->speed, 0.984f, &work->speed);
        work->speed.y += -0.64f;
        HuVecAdd(&work->pos, &work->pos, &work->speed);
        if (work->pos.y < -108.0f) {
            work->speed.x *= 0.95f;
            work->speed.y *= -0.5f;
            work->speed.z *= 0.95f;
            work->pos.y = -108.0f;
        }
        HuVecMulScalar(&work->rotSpeed, 0.984f, &work->rotSpeed);
        HuVecAdd(&work->rot, &work->rot, &work->rotSpeed);
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
    }
}

// Sets the place and speed of a fish.
void filetRelay_FishSet(s32 no, Vec *pos, Vec *speed, Vec *rotSpeed) {
    FishWork *work = filetRelay_FishObjs[0][no]->data;

    HuVecCopy3F(&work->pos, pos);
    HuVecCopyXYZ(&work->rot, -90.0f, 180.0f, 0.0f);
    HuVecCopy3F(&work->speed, speed);
    HuVecCopy3F(&work->rotSpeed, rotSpeed);
}

// Puts a fish into the hands of a player.
void filetRelay_FishHold(s32 no, s16 model) {
    omObjData *obj = filetRelay_FishObjs[0][no];
    FishWork *work = obj->data;

    Hu3DModelHookSet(obj->model[0], model, "pengin-item_fook");
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    work->moving = 0;
}

// Lets go of a fish.
void filetRelay_FishThrow(s32 no) {
    omObjData *obj = filetRelay_FishObjs[0][no];
    FishWork *work = obj->data;

    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_HOOK, 0);
    work->moving = 1;
}

// Moves the marker of a player on the map.
void filetRelay_MarkerUpdate(omObjData *obj) {
    RelayPlayerWork *work = obj->data;
    f32 scale;
    s32 x;
    s32 y;

    x = obj->trans.x * 16.0f / 240.0f + 160.0f;
    y = obj->trans.z * 90.0f / 1260.0f + 130.0f;
    espPosSet(filetRelay_MarkerSprites[work->player], x, y);
    if (work->mode == RELAY_PLAYER_RUN) {
        work->angle += 10.0f;
        if (work->angle > 360.0f) {
            work->angle -= 360.0f;
        }
        scale = sindf(work->angle) * 0.2f + 1.0f;
        espScaleSet(filetRelay_MarkerSprites[work->player], scale, scale);
    } else {
        espScaleSet(filetRelay_MarkerSprites[work->player], 1.0f, 1.0f);
    }
}

// Starts a motion of a player.
s32 filetRelay_PlayerMotionSet(omObjData *obj, s32 motion) {
    RelayPlayerWork *work = obj->data;

    if (work->motion == motion) {
        return FALSE;
    }
    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
    if (work->motions[motion].loopStart < 0) {
        Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 5, 0);
        work->motion = motion;
    } else {
        Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 5, 2);
        Hu3DMotionShiftStartSet(obj->model[0], work->motions[motion].loopStart);
        work->motion = motion;
    }
    return TRUE;
}

// Whether a player has finished the motion.
s32 filetRelay_PlayerMotionDone(omObjData *obj) {
    RelayPlayerWork *work = obj->data;
    s32 time;

    if (work->motions[work->motion].loopStart < 0) {
        time = Hu3DMotionShiftTimeGet(obj->model[0]);
        if (time == -1) {
            time = Hu3DMotionTimeGet(obj->model[0]);
        }
        if (time >= work->motions[work->motion].length) {
            work->motion = -1;
            return TRUE;
        }
    }
    return FALSE;
}

// Speed of the running motion.
void filetRelay_PlayerMotionSpeed(omObjData *obj, f32 speed) {
    RelayPlayerWork *work = obj->data;

    if (work->motion == 1) {
        Hu3DMotionSpeedSet(obj->model[0], speed);
    }
}

// The player of the other side that runs now.
RelayPlayerWork *filetRelay_RivalGet(s16 player) {
    RelayPlayerWork *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = PLAYER_WORK(i);
        if (work->player != player && (work->mode == RELAY_PLAYER_RUN || work->mode == RELAY_PLAYER_HIT || work->mode == RELAY_PLAYER_SLIDE)) {
            return work;
        }
    }
    return NULL;
}

// The player with this place in the order.
RelayPlayerWork *filetRelay_OrderPlayerGet(s8 order) {
    RelayPlayerWork *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = PLAYER_WORK(i);
        if (work->order == order) {
            return work;
        }
    }
    return NULL;
}

// The closest player that is a little ahead.
RelayPlayerWork *filetRelay_AheadPlayerGet(RelayPlayerWork *work) {
    RelayPlayerWork *other;
    f32 min = 10000.0f;
    f32 dist;
    s32 best = -1;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = PLAYER_WORK(i);
        if (other != work) {
            dist = work->pos.z - other->pos.z;
            if (dist > 10.0f && dist < 125.0f && dist < min) {
                min = dist;
                best = i;
            }
        }
    }
    return (best >= 0) ? PLAYER_WORK(best) : NULL;
}

// Lets the lone player and the team push each other away.
void filetRelay_PlayerPush(RelayPlayerWork *work) {
    RelayPlayerWork *other;
    Vec dir;
    f32 total;
    f32 move;
    f32 otherMove;
    s32 i;

    for (i = 0; i < 3; i++) {
        other = filetRelay_OrderPlayerGet(i);
        if (other != NULL && HuVecDistance(&other->pos, &work->pos) < (total = other->radius + work->radius)) {
            total = work->move + other->move;
            move = work->move / total * work->move;
            otherMove = other->move / total * other->move;
            if (move < 2.4f) {
                move = work->move / total * (2.4f * 1.5f);
            }
            if (otherMove < 2.4f) {
                otherMove = other->move / total * (2.4f * 1.5f);
            }
            HuVecSubtract(&dir, &other->pos, &work->pos);
            if (other->mode != RELAY_PLAYER_RUN && other->mode != RELAY_PLAYER_HIT && other->mode != RELAY_PLAYER_SLIDE) {
                HuVecCopyXYZ(&dir, 0.0f, 0.0f, -1.0f);
            }
            filetRelay_VecNormalize(&dir);
            HuVecMulScalar(&work->speed, -move, &dir);
            HuVecMulScalar(&other->speed, otherMove, &dir);
            omVibrate(work->player, 10, 0, 10);
            omVibrate(other->player, 10, 0, 10);
        }
    }
}

// Stick of a computer player in the parts of the course that have a route.
s32 filetRelay_ComRoute(RelayCom *com, RelayPlayerWork *work) {
    s32 i;

    work->comSpeed = com->speed;
    for (i = 0; filetRelay_ComRoutes[i].valid != 0; i++) {
        if (filetRelay_ComRoutes[i].startZ < work->pos.z && work->pos.z < filetRelay_ComRoutes[i].endZ) {
            work->comGoalX = filetRelay_ComRoutes[i].x;
            if (rand8() & 1) {
                work->comGoalX -= filetRelay_ComRoutes[i].offsetX;
            } else {
                work->comGoalX += filetRelay_ComRoutes[i].offsetX;
            }
            if (i == 0 && work->order == -1) {
                work->comGoalX *= -0.91f;
            }
            if (ABS(work->pos.x - work->comGoalX) < com->range) {
                work->comStick = 0;
            } else if (work->pos.x < work->comGoalX) {
                work->comStick = com->stick;
            } else {
                work->comStick = -com->stick;
            }
            if (filetRelay_ComRoutes[i].speed > 0.0f) {
                work->comSpeed = filetRelay_ComRoutes[i].speed;
            }
            return TRUE;
        }
    }
    return FALSE;
}

// Stick and buttons of a computer player.
void filetRelay_ComMain(omObjData *obj, RelayPlayerWork *work) {
    s32 press = 0;
    RelayCom *com = &filetRelay_ComLevels[work->comLevel];
    RelayPlayerWork *other;

    if (!filetRelay_ComRoute(com, work)) {
        other = filetRelay_RivalGet(work->player);
        if (other != NULL) {
            if (other->pos.z - work->pos.z > 80.0f) {
                if (ABS(other->pos.x - work->pos.x) < 23.0f || rand8() % 10 < com->rate) {
                    work->comStick = 0;
                } else if (other->pos.x < work->pos.x) {
                    work->comStick = -com->stick;
                } else {
                    work->comStick = com->stick;
                }
            } else if (ABS(other->pos.z - work->pos.z) < 50.0f && ABS(other->pos.x - work->pos.x) < 20.0f) {
                if (other->pos.x < work->pos.x) {
                    work->comStick = com->stick / 2;
                } else {
                    work->comStick = -com->stick / 2;
                }
            } else {
                work->comStick = 0;
            }
        } else {
            work->comStick = 0;
        }
        if (work->order == -1) {
            other = filetRelay_AheadPlayerGet(work);
            if (other != NULL && ABS(other->pos.x - work->pos.x) < 30.0f) {
                work->comStick = -com->stick;
            }
        }
    }
    if (work->move < work->comSpeed || rand8() % 25 < com->rate) {
        press = A_BUTTON;
    }
    if (work->comTimer++ > com->wait) {
        press = 0;
        work->comTimer = 0;
    }
    filetRelay_PadSet(work->port, work->comStick, 0, press, 0);
}

// A player of the team waits for the runner before.
void filetRelay_PlayerWait(omObjData *obj, RelayPlayerWork *work) {
    RelayPlayerWork *other;
    f32 dist;
    s32 order = work->order - 1;

    if (order >= 0) {
        other = filetRelay_OrderPlayerGet(order);
        HANG_IF(other == NULL);
        if (other->mode == RELAY_PLAYER_RUN) {
            dist = other->pos.z - work->pos.z;
            if (dist < 200.0f) {
                obj->rot.y = atan2df(other->pos.x - work->pos.x, dist);
            }
        }
        work->move = 0.0f;
    }
}

// A player runs down the course.
void filetRelay_PlayerRun(omObjData *obj, RelayPlayerWork *work) {
    RelayPlayerWork *other;
    Vec accel;
    f32 accelX;
    f32 push;
    f32 maxMove;
    f32 runMove;
    f32 oldDist;
    f32 newDist;

    if (work->goalZ > obj->trans.z) {
        if (work->order == 0 || work->order == 1) {
            work->step = 0;
            work->mode = RELAY_PLAYER_THROW;
            other = filetRelay_OrderPlayerGet(work->order + 1);
            HANG_IF(other == NULL);
            other->step = 0;
            other->mode = RELAY_PLAYER_CATCH;
        } else {
            filetRelay_WinnerSideSet(work->team);
            filetRelay_ModeSet(GAME_RESULT);
        }
        return;
    }
    if (gPlayers[work->player].flags & PLAYER_IS_CPU) {
        filetRelay_ComMain(obj, work);
    }
    HuVecMulScalar(&work->speed, 0.98f, &work->speed);
    push = 0.0f;
    if (HuPadBtnDown[work->port] & A_BUTTON) {
        push = 0.4f;
    }
    accelX = HuPadStkX[work->port] * 0.001f;
    push -= work->normal.z * 0.17f;
    HuVecCopyXYZ(&accel, accelX, 0.0f, -push);
    HuVecAdd(&accel, &work->accel, &accel);
    HuVecCopyXYZ(&work->accel, 0.0f, 0.0f, 0.0f);
    HuVecAdd(&work->speed, &work->speed, &accel);
    work->speed.y = 0.0f;
    if (work->order != -1) {
        HuVecMulScalar(&work->speed, 1.016f, &work->speed);
        maxMove = 5.15f;
        runMove = 4.45f;
    } else {
        maxMove = 4.2f;
        runMove = 3.6f;
    }
    HuVecAdd(&work->nextPos, &work->pos, &work->speed);
    work->move = HuVecGetLength3F(&work->speed);
    other = filetRelay_RivalGet(work->player);
    if (other != NULL && other->pos.z < work->pos.z) {
        maxMove += 0.5f;
        runMove += 0.5f;
    }
    if (work->move > maxMove && work->slideTimer > 30) {
        work->slideTimer = 0;
        work->step = 0;
        work->mode = RELAY_PLAYER_SLIDE;
    } else if (work->move > runMove) {
        if (filetRelay_PlayerMotionSet(obj, 6)) {
            HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x1D1, work->player), work->pan);
        }
        if (push == 0.0f) {
            HuVecMulScalar(&work->speed, 0.98f, &work->speed);
        }
        work->slideTimer++;
    } else if (work->move > 0.001f) {
        if (filetRelay_PlayerMotionSet(obj, 1)) {
            work->walkDist = 0.0f;
        }
        filetRelay_PlayerMotionSpeed(obj, work->move);
        oldDist = work->walkDist - 12.5f;
        while (oldDist > 25.0f) {
            oldDist -= 25.0f;
        }
        work->walkDist += work->move;
        newDist = work->walkDist - 12.5f;
        while (newDist > 25.0f) {
            newDist -= 25.0f;
        }
        if (newDist < oldDist) {
            HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x1D0, work->player), work->pan);
        }
        work->slideTimer = 0;
    } else {
        filetRelay_PlayerMotionSet(obj, 0);
        work->slideTimer = 0;
    }
}

// A player throws the fish to the next one.
void filetRelay_PlayerThrow(omObjData *obj, RelayPlayerWork *work) {
    RelayPlayerWork *other;
    Vec speed;
    Vec rotSpeed;
    Vec offset;

    switch (work->step) {
        case 0:
            other = filetRelay_OrderPlayerGet(work->order + 1);
            HANG_IF(other == NULL);
            obj->rot.y = atan2df(other->pos.x - work->pos.x, other->pos.z - work->pos.z);
            filetRelay_PlayerMotionSet(obj, 3);
            if (work->order == 1) {
                filetRelay_CameraFix(work->camera, &filetRelay_ThrowCameraCenter2, &filetRelay_ThrowCameraRot2, 70.0f, 0.0f);
            } else {
                filetRelay_CameraFix(work->camera, &filetRelay_ThrowCameraCenter1, &filetRelay_ThrowCameraRot1, 59.0f, 0.0f);
            }
            work->step++;
            break;
        case 1:
            if (filetRelay_PlayerMotionDone(obj)) {
                work->step++;
            }
            if (++work->timer == 11) {
                other = filetRelay_OrderPlayerGet(work->order + 1);
                HANG_IF(other == NULL);
                HuVecSubtract(&offset, &other->pos, &work->pos);
                HuVecCopyXYZ(&speed, offset.x * 0.05f, 7.0f, offset.z * 0.05f);
                HuVecCopyXYZ(&rotSpeed, -18.0f, 0.0f, -18.0f);
                filetRelay_FishSet(work->team, &work->pos, &speed, &rotSpeed);
                filetRelay_FishThrow(work->team);
                HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x1D4, work->player), work->pan);
            }
            break;
        case 2:
            if (work->timer2++ > 30) {
                work->step++;
            }
            break;
        case 3:
            work->timer2 = 0;
            work->timer = 0;
            work->step = 0;
            work->mode = RELAY_PLAYER_DONE;
            break;
    }
    work->move = 0.0f;
}

// A player catches the fish.
void filetRelay_PlayerCatch(omObjData *obj, RelayPlayerWork *work) {
    switch (work->step) {
        case 0:
            if (work->timer++ > 20) {
                work->step++;
            }
            break;
        case 1:
            filetRelay_PlayerMotionSet(obj, 4);
            work->step++;
            break;
        case 2:
            if (filetRelay_PlayerMotionDone(obj)) {
                work->step++;
            }
            if (++work->timer2 == 11) {
                HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x1D3, work->player), work->pan);
                omVibrate(work->player, 10, 0, 10);
                filetRelay_FishHold(work->team, obj->model[0]);
            }
            break;
        case 3:
            obj->rot.y = 180.0f;
            work->timer2 = 0;
            work->timer = 0;
            work->step = 0;
            HuVecCopyXYZ(&work->accel, 0.0f, 0.0f, -2.0f);
            work->mode = RELAY_PLAYER_RUN;
            break;
    }
    work->move = 0.0f;
}

// A player whose part is over walks out of the way.
void filetRelay_PlayerDone(omObjData *obj, RelayPlayerWork *work) {
    switch (work->step) {
        case 0:
            if (work->flags & 1) {
                work->flags |= 4;
                work->nextPos.x += 2.0f;
                work->step++;
            } else {
                obj->rot.y = 180.0f;
                work->nextPos.x += 2.0f;
                work->nextPos.z -= 0.2f;
                filetRelay_PlayerMotionSet(obj, 5);
            }
            break;
        default:
            work->nextPos.x += 2.0f;
            work->step++;
            break;
        case 5:
            obj->rot.y = 0.0f;
            work->step++;
            break;
        case 6:
            break;
    }
    work->move = 0.0f;
}

// A player was hit and slides back.
void filetRelay_PlayerHit(omObjData *obj, RelayPlayerWork *work) {
    Vec dir;
    f32 scale = 1.0f;
    f32 move;

    switch (work->step) {
        case 0:
            omVibrate(work->player, 10, 0, 10);
            GET_DIRECTION(&dir, &work->pos, &work->hitPos);
            move = work->move;
            if (move < 2.4f) {
                move = 6.0f;
            }
            HuVecMulScalar(&work->speed, move * 0.8f, &dir);
            HuVecCopyXYZ(&work->accel, 0.0f, 0.0f, 0.0f);
            scale = 0.7f;
            work->angle = work->size = 0.0f;
            work->sizeSpeed = 0.3f / 30.0f;
            work->step++;
            break;
        case 1:
            if (work->timer++ > 30) {
                work->step++;
            }
            scale = sindf(work->angle) * work->size + 0.7f;
            work->angle += work->angleSpeed;
            work->size += work->sizeSpeed;
            break;
        case 2:
            scale = 1.0f;
            work->timer = 0;
            work->step = 0;
            work->angle = work->size = work->angleSpeed = work->sizeSpeed = 0.0f;
            work->mode = RELAY_PLAYER_RUN;
            break;
    }
    HuVecMulScalar(&work->speed, 0.98f, &work->speed);
    work->speed.y = 0.0f;
    HuVecAdd(&work->nextPos, &work->pos, &work->speed);
    work->move = HuVecGetLength3F(&work->speed);
    omSetSca(obj, 0.25f, scale * 0.25f, 0.25f);
}

// A player that was too fast slides on the belly.
void filetRelay_PlayerSlide(omObjData *obj, RelayPlayerWork *work) {
    if (work->goalZ > obj->trans.z && (work->order == -1 || work->order == 2)) {
        filetRelay_PlayerMotionSet(obj, 9);
        filetRelay_WinnerSideSet(work->team);
        filetRelay_ModeSet(GAME_RESULT);
    }
    switch (work->step) {
        case 0:
            HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x1D2, work->player), work->pan);
            omVibrate(work->player, 2, 2, 20);
            filetRelay_PlayerMotionSet(obj, 8);
            work->step++;
            break;
        case 2:
            if (work->timer++ > 30) {
                work->step++;
            }
            break;
        case 3:
            filetRelay_PlayerMotionSet(obj, 9);
            work->step++;
            break;
        case 1:
        case 4:
            if (filetRelay_PlayerMotionDone(obj)) {
                work->step++;
            }
            break;
        case 5:
            work->timer = 0;
            work->step = 0;
            work->mode = RELAY_PLAYER_RUN;
            break;
    }
    HuVecMulScalar(&work->speed, 0.88f, &work->speed);
    HuVecCopyXYZ(&work->accel, 0.0f, 0.0f, 0.0f);
    work->speed.y = 0.0f;
    work->speed.z = work->normal.z * 0.17f + work->speed.z;
    HuVecAdd(&work->nextPos, &work->pos, &work->speed);
    work->move = HuVecGetLength3F(&work->speed);
}

// Puts the fish into the hands of the first player of each side.
void filetRelay_PlayerReady(omObjData *obj, RelayPlayerWork *work) {
    if (work->order <= 0) {
        filetRelay_FishHold(work->team, obj->model[0]);
    }
}

// A player during the race.
void filetRelay_PlayerMain(omObjData *obj, RelayPlayerWork *work) {
    Vec pos;
    Vec dir;
    Vec center;
    Vec rot;

    if (work->order == -1) {
        filetRelay_PlayerPush(work);
    }
    if (work->mode == RELAY_PLAYER_RUN || work->mode == RELAY_PLAYER_SLIDE) {
        HuVecCopyXYZ(&pos, work->pos.x, work->pos.y + work->radius, work->pos.z);
        switch (filetRelay_JumperHit(&pos, work->radius, &work->hitPos)) {
            case 1:
                work->mode = RELAY_PLAYER_HIT;
                work->step = 0;
                break;
            case 2:
                GET_DIRECTION(&dir, &work->pos, &work->hitPos);
                HuVecMulScalar(&work->speed, -work->move, &dir);
                break;
        }
    }
    filetRelay_PlayerFuncs[work->mode](obj, work);
    work->flags &= ~1;
    if (work->nextPos.z > 1300.0f) {
        work->nextPos.z = 1300.0f;
    }
    if (!(work->flags & 4) && filetRelay_StageMove(&work->pos, &work->nextPos, &work->speed, &work->normal, &work->move)) {
        work->flags |= 1;
    }
    HuVecCopy3F(&work->pos, &work->nextPos);
    filetRelay_MarkerUpdate(obj);
    if (work->mode == RELAY_PLAYER_RUN || work->mode == RELAY_PLAYER_SLIDE || work->mode == RELAY_PLAYER_HIT) {
        filetRelay_CameraRotGet(work->camera, &rot);
        rot.z = work->speed.x * -1.5f;
        HuVecCopyXYZ(&center, work->pos.x, work->pos.y + 50.0f, work->pos.z + 60.0f);
        filetRelay_CameraSet(work->camera, &center, &rot, 0.0f, 0.0f);
    }
}

// A player after the race: the winner throws the fish to the goal.
void filetRelay_PlayerEnd(omObjData *obj, RelayPlayerWork *work) {
    Vec speed;
    Vec rotSpeed;
    Vec offset;
    Vec center;
    Vec rot;

    switch (work->endStep) {
        case 0:
            if (filetRelay_WinnerSideGet() == work->team) {
                filetRelay_WinnerAdd(work->player);
            }
            filetRelay_PlayerMotionSet(obj, 1);
            if (_CheckFlag(FLAG_COASTER)) {
                work->endStep++;
            } else {
                work->endStep = 2;
            }
            break;
        case 1:
            if (work->move < 0.4f) {
                work->endStep = 100;
            }
            HuVecMulScalar(&work->speed, 0.91f, &work->speed);
            work->move = HuVecGetLength3F(&work->speed);
            HuVecAdd(&work->nextPos, &work->pos, &work->speed);
            filetRelay_StageMove(&work->pos, &work->nextPos, &work->speed, &work->normal, &work->move);
            HuVecCopy3F(&work->pos, &work->nextPos);
            omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            filetRelay_PlayerMotionSpeed(obj, work->move);
            break;
        case 2:
            HuVecMulScalar(&work->speed, 0.91f, &work->speed);
            if (filetRelay_WinnerSideGet() == work->team) {
                work->accel.y = work->accel.z = 0.0f;
                if (work->pos.z > filetRelay_GoalZ[2] - 60.0f) {
                    work->accel.z = -0.1f;
                }
                if (work->pos.x < -5.0f) {
                    work->accel.x = 0.1f;
                } else if (work->pos.x > 5.0f) {
                    work->accel.x = -0.1f;
                } else {
                    work->endStep++;
                }
                HuVecAdd(&work->speed, &work->accel, &work->speed);
            } else if (work->move < 0.4f) {
                work->endStep++;
            }
            work->move = HuVecGetLength3F(&work->speed);
            HuVecAdd(&work->nextPos, &work->pos, &work->speed);
            filetRelay_StageMove(&work->pos, &work->nextPos, &work->speed, &work->normal, &work->move);
            HuVecCopy3F(&work->pos, &work->nextPos);
            omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            filetRelay_PlayerMotionSpeed(obj, work->move);
            break;
        case 3:
            if (filetRelay_WinnerSideGet() < 0) {
                work->endStep = 10;
            } else if (filetRelay_WinnerSideGet() == work->team) {
                work->endStep = 20;
            } else {
                work->endStep = 50;
            }
            break;
        case 10:
            if (work->step++ > 50) {
                work->endStep = 50;
            }
            break;
        case 20:
            if (work->order == -1 || work->order == 2) {
                work->endStep++;
            } else {
                work->endStep = 25;
            }
            break;
        case 21:
            obj->rot.y = atan2df(work->pos.x, -1300.0f - work->pos.z);
            filetRelay_PlayerMotionSet(obj, 3);
            filetRelay_CameraFix(work->camera, &filetRelay_EndCameraCenter, &filetRelay_EndCameraRot, 60.0f, 0.0f);
            work->endStep++;
            break;
        case 22:
            if (filetRelay_PlayerMotionDone(obj)) {
                work->endStep++;
            }
            if (++work->step == 11) {
                offset.x = 0.0f - work->pos.x;
                offset.z = -1250.0f - work->pos.z;
                HuVecCopyXYZ(&speed, offset.x * 0.028f, 7.0f, offset.z * 0.028f);
                HuVecCopyXYZ(&rotSpeed, 0.0f, 0.0f, 0.0f);
                filetRelay_FishSet(work->team, &work->pos, &speed, &rotSpeed);
                filetRelay_FishThrow(work->team);
                filetRelay_CheerStart();
            }
            break;
        case 23:
            filetRelay_CameraCenterGet(work->camera, &offset);
            work->angle = atan2df(offset.x - work->pos.x, offset.z - work->pos.z) - 360.0f;
            work->endStep++;
            break;
        case 24:
            work->size = work->angle - obj->rot.y;
            if (ABS(work->size) > 1.0f) {
                work->angleSpeed = work->size / 30.0f;
                if (work->angleSpeed < 0.0f) {
                    work->angleSpeed = -work->angleSpeed;
                }
                if (work->angleSpeed > 1.0f) {
                    work->angleSpeed = 1.0f;
                }
                if (work->size <= 0.0f) {
                    work->angleSpeed = -work->angleSpeed;
                }
                obj->rot.y = work->angleSpeed * 30.0f + obj->rot.y;
            } else {
                obj->rot.y = work->angle;
                CharFXPlay(0x103, work->character);
                work->endStep++;
            }
            break;
        case 25:
            filetRelay_PlayerMotionSet(obj, 10);
            work->endStep = 100;
            break;
        case 50:
            if (work->timer++ > 30) {
                work->endStep++;
            }
            break;
        case 51:
            filetRelay_PlayerMotionSet(obj, 11);
            if (work->order == -1 || work->order == 2) {
                work->endStep++;
            } else {
                work->endStep = 100;
            }
            break;
        case 52:
            filetRelay_CameraCenterGet(work->camera, &center);
            filetRelay_CameraRotGet(work->camera, &rot);
            rot.x -= 0.12f;
            center.y += 0.8f;
            center.z += 0.8f;
            filetRelay_CameraSet(work->camera, &center, &rot, 0.0f, 0.0f);
            break;
        case 100:
            break;
    }
}

// Runs a player for the mode of the game.
void filetRelay_PlayerUpdate(omObjData *obj) {
    RelayPlayerWork *work = obj->data;

    if (filetRelay_PlayerModeFuncs[filetRelay_ModeGet()] != NULL) {
        filetRelay_PlayerModeFuncs[filetRelay_ModeGet()](obj, work);
    }
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Loads one player.
void filetRelay_PlayerInit(omObjData *obj, s32 player) {
    RelayPlayerWork *work;
    s8 character = gPlayers[player].character;
    s16 id;
    s32 i;

    obj->model[0] = ModelRead3(filetRelay_Characters[character].file, 0xAD9);
    obj->model[1] = ModelRead2(13, 0xAD9);
    MgModelVtxBufCopy(obj->model[1]);
    work = HuMemAllocTag(sizeof(RelayPlayerWork), OM_OBJ_TAG);
    HANG_IF(work == NULL);
    memset(work, 0, sizeof(RelayPlayerWork));
    obj->data = work;
    for (i = 0; i < 12; i++) {
        obj->motion[i] = Hu3DMotionCreate(DataRead(filetRelay_PlayerMotions[i].file), 0x18);
        HANG_IF(obj->motion[i] < 0);
        work->motions[i].length = Hu3DMotionMaxTimeGet(obj->motion[i]);
        work->motions[i].loopStart = filetRelay_PlayerMotions[i].time;
    }
    work->player = player;
    work->port = gPlayers[player].port;
    work->team = gPlayers[player].group;
    if (work->team == 0) {
        work->order = -1;
        work->camera = 0;
        work->pan = 0x20;
    } else {
        work->order = filetRelay_PlayerOrders[filetRelay_OrderNo][filetRelay_OrderCount++];
        work->camera = 1;
        work->pan = 0x60;
    }
    if (work->order <= 0) {
        work->mode = RELAY_PLAYER_RUN;
    } else {
        work->mode = RELAY_PLAYER_WAIT;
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
    work->character = character;
    work->radius = filetRelay_Characters[character].radius;
    // the table starts one place before its symbol: the lone player has the order -1
    work->goalZ = filetRelay_GoalZ[work->order];
    i = work->order + 1;
    omSetTra(obj, filetRelay_StartPos[i].x, filetRelay_StartPos[i].y, filetRelay_StartPos[i].z);
    if (work->mode == RELAY_PLAYER_RUN) {
        obj->rot.y = 180.0f;
        filetRelay_PlayerMotionSet(obj, 0);
    } else {
        filetRelay_PlayerMotionSet(obj, 2);
    }
    omSetSca(obj, 0.25f, 0.25f, 0.25f);
    Hu3DModelPosSet(obj->model[1], filetRelay_StartPos[i].x, filetRelay_StartPos[i].y, filetRelay_StartPos[i].z);
    Hu3DModelScaleSet(obj->model[1], 0.25f, 0.25f, 0.25f);
    HuVecCopy3F(&work->pos, &filetRelay_StartPos[i]);
    HuVecCopy3F(&work->nextPos, &filetRelay_StartPos[i]);
    HuVecCopyXYZ(&work->speed, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&work->accel, 0.0f, 0.0f, 0.0f);
    work->unk60 = -1;
    id = InitEspriteSlot(espFileLoad(filetRelay_Characters[character].spriteFile), 0, 0);
    HANG_IF(id == -1);
    filetRelay_MarkerSprites[player] = id;
    filetRelay_MarkerUpdate(obj);
}

// Adds the four players.
void filetRelay_PlayersCreate(void) {
    s32 i;

    omMakeGroup(0, 4);
    filetRelay_PlayerObjs[0] = omGetGroupMemberList(0);
    filetRelay_OrderNo = rand8() % 6;
    filetRelay_OrderCount = 0;
    for (i = 0; i < 4; i++) {
        filetRelay_PlayerObjs[0][i] = omAddObj(3, 2, 12, 0, filetRelay_PlayerUpdate);
        filetRelay_PlayerInit(filetRelay_PlayerObjs[0][i], i);
    }
}

// Removes the four players.
void filetRelay_PlayersKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omDelObj(omGetGroupMember(0, i));
        espKill(filetRelay_MarkerSprites[i]);
    }
}

// Adds the two fish.
void filetRelay_FishCreate(void) {
    omObjData *obj;
    FishWork *work;
    s32 i;

    omMakeGroup(2, 2);
    filetRelay_FishObjs[0] = omGetGroupMemberList(2);
    for (i = 0; i < 2; i++) {
        obj = omAddObj(4, 1, 0, 2, filetRelay_FishMain);
        obj->model[0] = ModelRead(filetRelay_FishFiles[i], 0xAD9);
        omSetSca(obj, 0.25f, 0.25f, 0.25f);
        work = HuMemAllocTag(sizeof(FishWork), OM_OBJ_TAG);
        HANG_IF(work == NULL);
        memset(work, 0, sizeof(FishWork));
        filetRelay_FishObjs[0][i]->data = work;
        filetRelay_FishObjs[0][i] = obj;
    }
}

// Removes the two fish.
void filetRelay_FishKill(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omDelObj(omGetGroupMember(2, i));
    }
}
