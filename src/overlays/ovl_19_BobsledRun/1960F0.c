/*
 * Bobsled Run: how the sleds move, the computer players and the cameras.
 * Both players of a team steer; the sled slides along the slope, gets faster at the signs and slower at the walls, and
 * can fall off the course. The state of a sled comes from the part of the course that it is on.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "types.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "math.h"
#include "overlays/ovl_19.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

typedef struct BobsledStickWork {
    /* 0x00 */ char unk_00[0x74];
    /* 0x74 */ s32 history[6]; // stick x in the upper half, y in the lower half
} BobsledStickWork;

/* corner of the box around a part of the course */
typedef struct CourseBox {
    /* 0x00 */ s16 max[3];
    /* 0x06 */ s16 min[3];
} CourseBox; // sizeof 0xC

/* angle, position and range of a camera, the same as in 7AA60.c */
typedef struct CameraRange {
    /* 0x00 */ f32 rotY;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 far;
    /* 0x14 */ f32 unk14;
} CameraRange; // sizeof 0x18

extern s16 *bobsledRun_FloorVtx1;
extern s16 *bobsledRun_FloorVtx2;
extern s16 *bobsledRun_FloorVtx3;
extern s16 bobsledRun_FloorVtxNo1;
extern s16 bobsledRun_FloorVtxNo2;
extern s16 bobsledRun_FloorVtxNo3;
extern f32 bobsledRun_TopPush1;
extern f32 bobsledRun_TopPush2;
extern s32 bobsledRun_IsDarkShown; // one of the pictures is dark because its sled fell off the course
extern f32 bobsledRun_CameraTiltX;
extern f32 bobsledRun_CameraRoll[2];
extern s16 bobsledRun_ShortcutPlanes[7];
extern Vec bobsledRun_ShortcutPoints[6];
extern Vec bobsledRun_ComPoints0[69]; // the way of the computer players, course 0
extern Vec bobsledRun_ComPoints1[81]; // the search ends at a point whose x is 0
extern Vec bobsledRun_ComBrake0[6]; // where to brake: highest and lowest y, largest speed
extern Vec bobsledRun_ComBrake1[6];

void MgPlayerWallCheck(); // called without a prototype: the 0.0f is passed as a double
void bobsledRun_WallHit(omObjData *obj);
void bobsledRun_CameraTilt(s8 player, Vec *normal);
f32 bobsledRun_SledFloorFallCheck(omObjData *obj, f32 x, f32 y, f32 z, f32 oldY);
f32 bobsledRun_SledFloorStandCheck(omObjData *obj, f32 angle, f32 x, f32 y, f32 z);
void bobsledRun_SledMain(omObjData *obj);
int abs(int);

/* the average of the last 20 turns of the camera */
f32 bobsledRun_TurnAverage(s32 team, f32 value) {
    SledTurns *turns = &bobsledRun_Turns1;
    f32 sum;
    s32 i;

    if (team == 0) {
        turns = &bobsledRun_Turns2;
    }
    turns->turn[turns->next++] = value;
    if (turns->next >= 20) {
        turns->next = 0;
    }
    sum = 0.0f;
    for (i = 0; i < 20; i++) {
        sum += turns->turn[i];
    }
    return sum / 20.0f;
}

// State of a sled from the part of the course that it is on.
void bobsledRun_StateSet(omObjData *obj) {
    MgPlayerData *work = obj->data;

    if (work->floorNo == 1) {
        bobsledRun_sleds[work->playerNo].state = SLED_PUSH;
    } else if (work->floorNo == 5) {
        bobsledRun_sleds[work->playerNo].state = SLED_GOAL;
    } else if (bobsledRun_sleds[work->playerNo].fallTimer > 40) {
        bobsledRun_sleds[work->playerNo].state = SLED_FELL;
        if (bobsledRun_fellTeam == FELL_NONE) {
            bobsledRun_fellTeam = work->playerNo;
        } else {
            bobsledRun_fellTeam = FELL_BOTH;
        }
        HuAudFXPlayPlayerChecked(0x1FE, bobsledRun_sleds[work->playerNo].partner);
        CharFXPlayPlayer(0x111, bobsledRun_sleds[work->playerNo].player);
        CharFXPlayPlayer(0x111, bobsledRun_sleds[work->playerNo].partner);
    } else {
        bobsledRun_sleds[work->playerNo].state = SLED_RIDE;
    }
}

/* the average of the last six places of the stick */
s32 bobsledRun_StickSmooth(omObjData *obj) {
    BobsledStickWork *work = obj->data;
    s32 sumX;
    s16 sumY;
    s16 x;
    u8 i;

    sumY = 0;
    sumX = 0;
    for (i = 0; i < 6; i++) {
        sumX += work->history[i] >> 16;
        sumY += work->history[i];
    }
    sumX <<= 16;
    x = (sumX >> 16) / 6;
    sumY /= 6;
    return (x << 16) | (sumY & 0xFFFF);
}

/* lets a sled go faster when it touches one of the three signs */
void bobsledRun_SignHit(omObjData *obj) {
    MgPlayerData *work = obj->data;
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (bobsledRun_SignPos[i].y - 100.0f < y && y < bobsledRun_SignPos[i].y + 100.0f) {
            x = bobsledRun_SignPos[i].x - x;
            z = bobsledRun_SignPos[i].z - z;
            if (kmc_sqrtf(x * x + z * z) < work->radius + 125.0f) {
                if (bobsledRun_sleds[work->playerNo].boostTimer == 0) {
                    bobsledRun_sleds[work->playerNo].boostTimer = 150;
                    HuAudFXPlayPlayerChecked(0x1FD, bobsledRun_sleds[work->playerNo].partner);
                    break;
                }
            }
        }
    }
}

// Top speed of a sled.
void bobsledRun_SpeedLimit(omObjData *obj) {
    MgPlayerData *work = obj->data;
    f32 bonus = 0.0f;
    f32 time;
    s32 other;
    s32 team;

    bobsledRun_SignHit(obj);
    other = work->playerNo == 0;
    if (bobsledRun_sleds[work->playerNo].progress < bobsledRun_sleds[other].progress
        && bobsledRun_sleds[other].progress - bobsledRun_sleds[work->playerNo].progress > 0.001f) {
        bonus = 5.0f;
    }
    team = work->playerNo;
    if (bobsledRun_sleds[team].boostTimer != 0) {
        time = 150 - bobsledRun_sleds[team].boostTimer;
        MgSpeedMax = time + 80.0f;
        work->radius = time + 100.0f;
        bobsledRun_sleds[work->playerNo].boostTimer--;
        if (MgSpeedMax > 100.0f) {
            MgSpeedMax = 100.0f;
        }
        bobsledRun_ViewFov[team] = work->speed;
        if (bobsledRun_ViewFov[team] > 100.0f) {
            bobsledRun_ViewFov[team] = 100.0f;
        }
        if (bobsledRun_ViewFov[team] < 90.0f) {
            bobsledRun_ViewFov[team] = 90.0f;
        }
        if (work->radius > 120.0f) {
            work->radius = 120.0f;
        }
        bobsledRun_sleds[work->playerNo].isBoosting = 1;
    } else {
        MgSpeedMax = (work->speed > bonus + 80.0f) ? work->speed * 0.98f : bonus + 80.0f;
        if (work->radius > 100.0f) {
            work->radius *= 0.98f;
        }
        if (work->radius < bonus + 100.0f) {
            work->radius = bonus + 100.0f;
        }
        bobsledRun_sleds[work->playerNo].isBoosting = 0;
        bobsledRun_ViewFov[team] *= 0.9995f;
        if (bobsledRun_ViewFov[team] < 90.0f) {
            bobsledRun_ViewFov[team] = 90.0f;
        }
    }
    Hu3DCamSetPerspective(team, bobsledRun_ViewFov[team], 20.0f, 12000.0f);
}

// Lets a motion of the sled repeat while it is in the air or fast after a sign.
void bobsledRun_SledMotionSet(omObjData *obj) {
    MgPlayerData *work = obj->data;

    if (bobsledRun_sleds[work->playerNo].boostTimer != 0 || work->velY != VEL_Y_GROUNDED) {
        Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    } else {
        Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_LOOP, 0);
    }
}

// Turns a sled and keeps it on the slope.
void bobsledRun_SledTurn(omObjData *obj, Vec *normal, f32 turn) {
    MgPlayerData *work = obj->data;
    s32 team = work->playerNo;
    f32 angle;

    work->angle += turn;
    angle = work->angle - 90.0f;
    angle = MgDirDot(normal->x, normal->z, sindf(angle), cosdf(angle));
    if (angle > 0.7f) {
        turn += 1.0f;
        work->angle -= turn;
    } else if (angle < -0.7f) {
        turn = fabs(turn) + 1.0;
        work->angle += turn;
    }
    work->angle = HuAngleWrap(work->angle);
    bobsledRun_sleds[team].unk08[0] = angle;
}

// The part of the course under a sled.
MgObjWork *bobsledRun_CourseGet(MgPlayerData *work) {
    MgObjWork *course;
    s32 i;

    if (work->floorNo >= 0) {
        for (i = 0; i < MgFloorObjNum; i++) {
            course = MgFloorObjs[i]->data;
            if (work->floorNo == course->no) {
                return course;
            }
        }
    }
    return NULL;
}

/* a sled during the race */
void bobsledRun_SledMain(omObjData *obj) {
    f32 accel = 0.0f;
    MgPlayerData *work = obj->data;
    s8 team = work->playerNo;
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    f32 turn;
    f32 speed = 0.0f;
    f32 height;
    f32 frame;
    f32 velY;
    f32 cameraY;
    MgObjWork *course;
    s16 stickX;
    s16 stickY;
    s16 model;
    s16 stick;
    s16 oldFloor;
    s8 pad;
    s8 partnerPad;
    s32 buttons;
    s32 move;
    s16 push;
    s32 hit;

    MgPlayerPosSave(obj);
    model = obj->model[0];
    MgFloorPushX = MgFloorPushZ = 0.0f;
    mgBlinkHoldCnt = 0;
    stickX = stickY = 0;
    pad = bobsledRun_sleds[work->playerNo].playerPort;
    partnerPad = bobsledRun_sleds[work->playerNo].partnerPort;
    oldFloor = work->floorNo;
    turn = 0.0f;
    if (mgPlayStat == 1 && !(work->stateFlags & 1)) {
        stickX = (HuPadStkX[pad] + HuPadStkX[partnerPad]) / 2;
        stickY = (HuPadStkY[pad] + HuPadStkY[partnerPad]) / 2;
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
        MgStickClamp(&stickX, &stickY);
        if (!(work->stateFlags & 6)) {
            buttons = HuPadBtnDown[pad] | HuPadBtnDown[partnerPad];
        } else {
            buttons = 0;
        }
    } else {
        stickX = stickY = 0;
        buttons = 0;
    }
    bobsledRun_SpeedLimit(obj);
    bobsledRun_SledMotionSet(obj);
    velY = work->velY;
    if (velY != VEL_Y_GROUNDED) {
        cameraY = velY;
        if (cameraY > MgFallTimeMax) {
            cameraY = MgFallTimeMax;
        }
        velY = cameraY * cameraY;
        cameraY = velY * (work->velY >= 0.0f ? -35.0f : 35.0f);
        height = y + cameraY;
        if (!(work->stateFlags & 0x80)) {
            work->velY += MgGravity;
            if (work->speed > MgSpeedMax * 0.6f) {
                work->speed += -1.6f;
            }
        } else {
            work->velY += MgGravity * 2.0f;
        }
        if (abs(stickX) > 8) {
            if (work->speed < MgSpeedMax / 3.0f) {
                turn = -(f32)stickX / 20.0f;
            } else if (work->speed < MgSpeedMax / 2.0f) {
                turn = -(f32)stickX / 30.0f;
            } else {
                turn = -(f32)stickX / 40.0f;
            }
        }
        work->angle += turn;
        speed = work->speed;
        speed *= speed;
        turn = kmc_sqrtf(speed);
        speed = turn / kmc_sqrtf(speed + cameraY * cameraY);
        if (speed != 0.0f) {
            work->airSpeedScale = speed * 0.9f;
        }
        y = bobsledRun_SledFloorFallCheck(obj, x, height, z, y);
        bobsledRun_SnowSet(obj, 0, 24.0f, work->angle, x, y, z);
        if (work->velY == VEL_Y_GROUNDED) {
            if (!(work->stateFlags & 0x80)) {
                work->velY = -MgJumpSpeed * 0.5f;
                work->stateFlags |= 0x80;
            } else {
                work->stateFlags &= ~0x80;
                MgPlayerMotionSet(obj, 0);
            }
            bobsledRun_sleds[work->playerNo].fallTimer = 0;
            HuAudFXPlay(0x1FB);
            omVibrate(bobsledRun_sleds[work->playerNo].player, 2, 2, 20);
            omVibrate(bobsledRun_sleds[work->playerNo].partner, 2, 2, 20);
        } else {
            bobsledRun_sleds[work->playerNo].fallTimer++;
        }
        work->actionTime = 0;
    } else {
        work->airSpeedScale = 1.0f;
        move = MgPlayerStateGet(obj);
        bobsledRun_sleds[work->playerNo].mode = RIDER_WAIT;
        if (move & 0x20) {
            bobsledRun_sleds[work->playerNo].mode = RIDER_JUMP;
            frame = Hu3DMotionShiftTimeGet(model);
            if (frame == -1.0f) {
                frame = Hu3DMotionTimeGet(model);
            }
            if (frame > 44.0f) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                obj->model[0] = bobsledRun_sleds[work->playerNo].rideModel;
                MgPlayerMotionSwap(obj, 0x26, 0);
                MgPlayerMotionSet(obj, 0);
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                bobsledRun_sleds[work->playerNo].mode = RIDER_SIT;
                HuAudFXPlayPlayerChecked(0x1FF, bobsledRun_sleds[work->playerNo].player);
            }
        }
        move = MgStickSmooth(obj, stickX, stickY);
        stick = move >> 16;
        push = move;
        if (bobsledRun_SledBack[work->playerNo].y >= 0.0f) {
            if (bobsledRun_sleds[work->playerNo].boostTimer != 0) {
                work->speed += bobsledRun_SledBack[work->playerNo].y * 4.0f;
            } else {
                work->speed += bobsledRun_SledBack[work->playerNo].y;
            }
        } else {
            work->speed += bobsledRun_SledBack[work->playerNo].y * 4.0f;
        }
        if (bobsledRun_sleds[work->playerNo].state == SLED_PUSH) {
            if (buttons & A_BUTTON) {
                accel = 1.0f;
                if (MgPlayerMotionSet(obj, 1) == 1) {
                    MgPlayerSePlay(work, 1);
                }
                bobsledRun_sleds[work->playerNo].mode = RIDER_PUSH;
            }
        } else {
            if (push > 8) {
                accel = push / 60.0f;
            } else if (push < -8) {
                accel = push / 48.0f;
            }
            if (bobsledRun_sleds[work->playerNo].mode == RIDER_WAIT) {
                bobsledRun_sleds[work->playerNo].mode = RIDER_RIDE;
            }
        }
        course = bobsledRun_CourseGet(work);
        if (course != NULL) {
            accel -= course->slowdown;
        }
        work->speed += accel;
        if (work->speed > MgSpeedMax) {
            work->speed = MgSpeedMax;
        }
        if (work->speed < 0.0f) {
            work->speed = 0.0f;
        }
        if (bobsledRun_sleds[work->playerNo].state != SLED_PUSH && bobsledRun_sleds[work->playerNo].progress >= 0.005f) {
            if (work->speed < MgSpeedMax / 3.0f) {
                turn = -(f32)stick / 15.0f;
            } else if (work->speed < MgSpeedMax / 2.0f) {
                turn = -(f32)stick / 20.0f;
            } else {
                turn = -(f32)stick / 30.0f;
            }
            if (bobsledRun_sleds[work->playerNo].state == SLED_RIDE && bobsledRun_winnerTeam == -1 && work->speed != 0.0f && mgPlayStat == 1) {
                if (bobsledRun_sleds[work->playerNo].seNo == -1) {
                    bobsledRun_sleds[work->playerNo].seNo = HuAudFXPlay(work->playerNo + 0x202);
                }
                HuAudFXPitchSet(bobsledRun_sleds[work->playerNo].seNo, (s16)(work->speed * 6.0f));
            }
        }
        bobsledRun_SledTurn(obj, (Vec *)&work->slopeX, turn);
        height = bobsledRun_SledFloorStandCheck(obj, work->angle, x, y, z);
        if (height != 65536.0f) {
            y = height;
            bobsledRun_SnowSet(obj, abs(stick), 24.0f, work->angle, x, height, z);
            if ((oldFloor != work->floorNo) & (oldFloor == 1)) {
                MgPlayerMotionForce(obj, 6);
                bobsledRun_sleds[work->playerNo].mode = RIDER_JUMP;
                MgPlayerSePlay2(work, 3);
            }
        } else {
            work->stateFlags &= ~0x80;
            HuAudFXStop(bobsledRun_sleds[work->playerNo].seNo);
            bobsledRun_sleds[work->playerNo].seNo = -1;
        }
    }
    speed = work->speed;
    if (work->velY != VEL_Y_GROUNDED) {
        speed *= work->airSpeedScale;
    }
    x += sindf(work->angle) * speed + MgFloorPushX;
    z += cosdf(work->angle) * speed + MgFloorPushZ;
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, work->angle, 0.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[5]].mtx, 0.0f, work->angle, 0.0f);
    Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, obj->rot.z);
    HuMtxRotXYZF(HmfModelData[obj->model[6]].mtx, 0.0f, work->angle, 0.0f);
    Hu3DModelRotSet(obj->model[6], obj->rot.x, obj->rot.y, obj->rot.z);
    if (work->speed == MgSpeedStop || work->velY != VEL_Y_GROUNDED) {
        bobsledRun_SledBack[work->playerNo].x = bobsledRun_SledBack[work->playerNo].y = bobsledRun_SledBack[work->playerNo].z = 0.0f;
    } else {
        bobsledRun_SledBack[work->playerNo].x = obj->trans.x - x;
        bobsledRun_SledBack[work->playerNo].y = obj->trans.y - y;
        bobsledRun_SledBack[work->playerNo].z = obj->trans.z - z;
        HuVecNormalizeCheck(&bobsledRun_SledBack[work->playerNo]);
    }
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[5], x, y, z);
    Hu3DModelPosSet(obj->model[6], x, y, z);
    speed = kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ);
    if (speed != 0.0f) {
        if (speed < work->speed * 0.4f) {
            work->speed += -speed * 0.1f;
            hit = 0;
        } else if (speed < work->speed * 0.8f) {
            work->speed += -speed * 0.15f;
            hit = 1;
        } else {
            work->speed += -speed * 0.2f;
            hit = 2;
        }
        if (mgPlayStat == 1 && bobsledRun_sleds[work->playerNo].bumpTimer == 0) {
            HuAudFXPlay(0x1FC);
            switch (hit) {
                case 0:
                    omVibrate(bobsledRun_sleds[work->playerNo].player, 5, 0, 5);
                    omVibrate(bobsledRun_sleds[work->playerNo].partner, 5, 0, 5);
                    // no break here, as in the game: a weak hit rumbles three times
                case 1:
                    omVibrate(bobsledRun_sleds[work->playerNo].player, 2, 3, 10);
                    omVibrate(bobsledRun_sleds[work->playerNo].partner, 2, 3, 10);
                default:
                    omVibrate(bobsledRun_sleds[work->playerNo].player, 10, 0, 10);
                    omVibrate(bobsledRun_sleds[work->playerNo].partner, 10, 0, 10);
                    break;
            }
        }
        bobsledRun_sleds[work->playerNo].bumpTimer++;
        if (bobsledRun_sleds[work->playerNo].bumpTimer > 10) {
            bobsledRun_sleds[work->playerNo].bumpTimer = 0;
        }
    } else {
        bobsledRun_sleds[work->playerNo].bumpTimer = 0;
    }
    if (work->playerNo == 0) {
        if (speed > bobsledRun_TopPush1) {
            bobsledRun_TopPush1 = speed;
        }
    } else if (speed > bobsledRun_TopPush2) {
        bobsledRun_TopPush2 = speed;
    }
    turn = bobsledRun_TurnAverage(work->playerNo, (bobsledRun_StickSmooth(obj) >> 16) / 60.0f * 15.0f * (work->speed / (MgSpeedMax * 0.7)));
    if (bobsledRun_sleds[work->playerNo].fallTimer < 30) {
        CRotM[work->playerNo].y = work->angle + turn + 180.0f;
        bobsledRun_CameraRoll[work->playerNo] = turn * work->speed * -0.003f;
        cameraY = 200.0f - work->speed;
        speed = work->speed * 2.0f - bobsledRun_sleds[work->playerNo].turn;
        CenterM[work->playerNo].x = obj->trans.x - sindf(work->angle + turn) * speed;
        CenterM[work->playerNo].y = cameraY + obj->trans.y + bobsledRun_sleds[work->playerNo].turn * 2.0f;
        CenterM[work->playerNo].z = obj->trans.z - cosdf(work->angle + turn) * speed;
        CZoomM[work->playerNo] = work->speed + 300.0f;
        if (bobsledRun_sleds[work->playerNo].turn != 0.0f) {
            CRotM[work->playerNo].y += bobsledRun_sleds[work->playerNo].turn;
            if (bobsledRun_sleds[work->playerNo].state != SLED_PUSH) {
                bobsledRun_sleds[work->playerNo].turn *= 0.98f;
            }
        }
        if (work->velY != VEL_Y_GROUNDED) {
            CRotM[work->playerNo].x += work->velY * 2.0f;
            if (CRotM[work->playerNo].x < 320.0f) {
                CRotM[work->playerNo].x = 320.0f;
            }
            if (CRotM[work->playerNo].x > 350.0f) {
                CRotM[work->playerNo].x = 350.0f;
            }
            cameraY = 200.0f - work->speed * work->velY;
            CenterM[work->playerNo].y = cameraY + obj->trans.y;
        }
        height = 1.0 - (y + 8315.0f) / 21815.0f;
        if (bobsledRun_sleds[work->playerNo].progress < height) {
            bobsledRun_sleds[work->playerNo].progress = height;
        }
    } else if (bobsledRun_sleds[work->playerNo].fallTimer > 40) {
        obj->func = NULL;
        if (work->playerNo == 0) {
            espTPLvlFadeSet(bobsledRun_MarkSprite2, 0, 255, -5);
        } else {
            espTPLvlFadeSet(bobsledRun_MarkSprite1, 0, 255, -5);
        }
        espTPLvlFadeSet(bobsledRun_sleds[team].sprite, 0, 255, -5);
        espTPLvlFadeSet(bobsledRun_sleds[team].partnerSprite, 0, 255, -5);
        Hu3DModelAttrChange(bobsledRun_sleds[team].playerModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(bobsledRun_sleds[team].partnerModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(bobsledRun_sleds[team].rideModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(bobsledRun_sleds[team].partnerRideModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->model[3] = 0;
        bobsledRun_sleds[work->playerNo].mode = RIDER_GONE;
        if (bobsledRun_IsDarkShown == 0) {
            espDispOn(bobsledRun_DarkSprite);
            espTPLvlSet(bobsledRun_DarkSprite, 2);
            espTPLvlFadeSet(bobsledRun_DarkSprite, 255, 0, 8);
            if (work->playerNo == 0) {
                espPosSet(bobsledRun_DarkSprite, 0, 0);
            } else {
                espPosSet(bobsledRun_DarkSprite, 0, 120);
            }
            bobsledRun_IsDarkShown++;
        }
    }
    bobsledRun_StateSet(obj);
    if (bobsledRun_sleds[work->playerNo].state == SLED_GOAL) {
        work->angle = 270.0f;
        obj->func = bobsledRun_SledEnd;
        bobsledRun_sleds[work->playerNo].turn = 1.0f;
    }
    if (obj->func != NULL) {
        bobsledRun_PlayerMotionUpdate(obj, bobsledRun_sleds[work->playerNo].player);
        bobsledRun_SnowLoop(work->playerNo, obj->model[3]);
        bobsledRun_SledLayerSet(obj);
    }
}

// The player at the back of a sled.
void bobsledRun_PartnerMain(omObjData *obj) {
    f32 distance = -80.0f;
    MgPlayerData *work = obj->data;
    s32 team = work->playerNo;
    omObjData *sled;
    f32 rotY;
    f32 frame;
    s8 mode;

    if (team == 0) {
        sled = MgPlayerObjs[0];
        work = sled->data;
        rotY = work->angle;
    } else {
        sled = MgPlayerObjs[1];
        work = sled->data;
        rotY = work->angle;
    }
    if (bobsledRun_sleds[team].state == SLED_GOAL && bobsledRun_winnerTeam == team) {
        rotY -= bobsledRun_sleds[team].turn * 4.0f;
    }
    switch (bobsledRun_sleds[team].mode) {
        case RIDER_SIT:
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            obj->model[0] = bobsledRun_sleds[team].partnerRideModel;
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            MgPlayerMotionSwap(obj, 0x26, 0);
            MgPlayerMotionSet(obj, 0);
            break;
        case RIDER_PUSH:
            MgPlayerMotionSet(obj, 1);
            break;
        case RIDER_WIN_JUMP:
            obj->model[0] = bobsledRun_sleds[team].partnerModel;
            obj->trans.x += sindf(CRotM[team].y - 20.0f) * 6.0f;
            obj->trans.z += cosdf(CRotM[team].y - 20.0f) * 6.0f;
            obj->trans.y = sled->trans.y;
            if (_CheckFlag(FLAG_COASTER) == 0) {
                if (!(MgPlayerStateGet(obj) & 0x20)) {
                    MgPlayerMotionSwap(obj, 0x27, 6);
                    MgPlayerMotionSet(obj, 6);
                }
            }
            break;
        case RIDER_JUMP:
            MgPlayerMotionSet(obj, 6);
            break;
        case RIDER_WIN:
            obj->trans.y = sled->trans.y;
            if (_CheckFlag(FLAG_COASTER) == 0) {
                MgPlayerMotionSet(obj, 13);
                CharVoicePlay(bobsledRun_WinVoice[bobsledRun_sleds[team].partner]);
                bobsledRun_WinVoice[bobsledRun_sleds[team].partner] = -1;
                rotY = 120.0f;
            }
            break;
        case RIDER_LOSE_FALL:
            Hu3DModelAttrChange(bobsledRun_sleds[team].partnerRideModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            obj->model[0] = bobsledRun_sleds[team].partnerModel;
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        case RIDER_LOSE:
            obj->trans.y = sled->trans.y;
            break;
    }
    if (bobsledRun_sleds[team].mode == RIDER_JUMP) {
        frame = Hu3DMotionShiftTimeGet(obj->model[0]);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(obj->model[0]);
        }
        distance = frame + -120.0f;
        if (distance < -80.0f) {
            distance = -80.0f;
        }
    } else if (bobsledRun_sleds[team].mode < RIDER_JUMP) {
        distance = -120.0f;
    }
    mode = bobsledRun_sleds[team].mode;
    if ((mode < RIDER_WIN_JUMP) | (mode == RIDER_LOSE_FALL)) {
        obj->trans.x = sindf(rotY) * distance + sled->trans.x;
        obj->trans.y = work->slopeY * 10.0f + sled->trans.y;
        obj->trans.z = cosdf(rotY) * distance + sled->trans.z;
    }
    obj->rot.x = work->tiltX;
    obj->rot.z = work->tiltZ;
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, rotY, 0.0f);
    if (bobsledRun_sleds[work->playerNo].fallTimer > 40) {
        obj->func = NULL;
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        bobsledRun_PlayerMotionUpdate(obj, bobsledRun_sleds[work->playerNo].partner);
        bobsledRun_PartnerLayerSet(obj);
    }
}

// Steers a computer player in one part of the course.
s32 bobsledRun_ComShortcut(omObjData *obj, f32 level, s8 pad) {
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    f32 angle;
    MgPlayerData *work;
    s32 i;

    if (y <= bobsledRun_ShortcutPlanes[0] && y >= bobsledRun_ShortcutPlanes[3] && HuTriSideXZ(x, z, &bobsledRun_ShortcutPlanes[-1], &bobsledRun_ShortcutPlanes[2]) < 0.0) {
        work = obj->data;
        for (i = 0; i < 6; i++) {
            x = bobsledRun_ShortcutPoints[i].x;
            y = bobsledRun_ShortcutPoints[i].y;
            z = bobsledRun_ShortcutPoints[i].z;
            if (x == 0.0f) {
                break;
            }
            if (y < obj->trans.y) {
                x -= obj->trans.x;
                z -= obj->trans.z;
                angle = work->angle - 90.0f;
                HuPadStkX[pad] = MgDirDot(x, z, sindf(angle), cosdf(angle)) * 120.0f * level;
                return 1;
            }
        }
    }
    return 0;
}

// Stick and buttons of a computer player.
void bobsledRun_ComMain(omObjData *obj, s8 player, s8 pad) {
    MgPlayerData *work = obj->data;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 level;
    u32 wait;
    s32 i;

    switch (gPlayers[player].cpu_difficulty) {
        case 0:
            level = 0.7f;
            wait = 0xD8;
            break;
        case 1:
            level = 0.8f;
            wait = 0xB8;
            break;
        case 2:
            level = 0.9f;
            wait = 0x90;
            break;
        default:
            wait = 0x60;
            level = 1.0f;
            break;
    }
    switch (bobsledRun_sleds[work->playerNo].state) {
        case SLED_PUSH:
            if (rand8() > wait) {
                HuPadBtnDown[pad] |= A_BUTTON;
            }
            break;
        case SLED_GOAL:
            HuPadStkY[pad] = -60;
            break;
        default:
            if (bobsledRun_ComShortcut(obj, level, pad) == 0) {
                for (i = 0; i < 82; i++) {
                    if (bobsledRun_sleds[work->playerNo].isAhead != 0) {
                        x = bobsledRun_ComPoints0[i].x;
                        y = bobsledRun_ComPoints0[i].y;
                        z = bobsledRun_ComPoints0[i].z;
                    } else {
                        x = bobsledRun_ComPoints1[i].x;
                        y = bobsledRun_ComPoints1[i].y;
                        z = bobsledRun_ComPoints1[i].z;
                    }
                    if (x == 0.0f) {
                        break;
                    }
                    if (y < obj->trans.y) {
                        x -= obj->trans.x;
                        z -= obj->trans.z;
                        angle = work->angle - 90.0f;
                        HuPadStkX[pad] = MgDirDot(x, z, sindf(angle), cosdf(angle)) * 120.0f * level;
                        break;
                    }
                }
            }
            HuPadStkY[pad] = level * 60.0f;
            for (i = 0; i < 6; i++) {
                if (bobsledRun_sleds[work->playerNo].isAhead != 0) {
                    x = bobsledRun_ComBrake0[i].x;
                    y = bobsledRun_ComBrake0[i].y;
                    z = bobsledRun_ComBrake0[i].z;
                } else {
                    x = bobsledRun_ComBrake1[i].x;
                    y = bobsledRun_ComBrake1[i].y;
                    z = bobsledRun_ComBrake1[i].z;
                }
                if (obj->trans.y <= x && obj->trans.y >= y) {
                    if (work->speed > z * 80.0f) {
                        HuPadStkY[pad] = level * -60.0f;
                    }
                    break;
                }
            }
            break;
    }
}

// Input of both players and then the sled.
void bobsledRun_DriverMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 team = work->playerNo;
    s32 pad = bobsledRun_sleds[team].playerPort;
    s32 partnerPad = bobsledRun_sleds[team].partnerPort;
    s32 held;
    s32 down;
    s32 stickX;
    s32 stickY;
    s32 partnerStickY;
    s32 partnerStickX;
    s32 partnerHeld;
    s32 partnerDown;
    s32 player;
    s32 partner;

    down = HuPadBtnDown[pad];
    held = HuPadBtn[pad];
    stickX = HuPadStkX[pad];
    stickY = HuPadStkY[pad];
    partnerDown = HuPadBtnDown[partnerPad];
    partnerHeld = HuPadBtn[partnerPad];
    partnerStickX = HuPadStkX[partnerPad];
    partnerStickY = HuPadStkY[partnerPad];

    switch (mgPlayStat) {
        case 0:
        case 1:
            player = bobsledRun_sleds[team].player;
            partner = bobsledRun_sleds[team].partner;
            if (gPlayers[player].flags & PLAYER_IS_CPU) {
                HuPadStkY[pad] = 0;
                HuPadStkX[pad] = 0;
                HuPadBtnDown[pad] = 0;
                HuPadBtn[pad] = 0;
                bobsledRun_ComMain(obj, player, pad);
            }
            if (gPlayers[partner].flags & PLAYER_IS_CPU) {
                HuPadStkY[partnerPad] = 0;
                HuPadStkX[partnerPad] = 0;
                HuPadBtnDown[partnerPad] = 0;
                HuPadBtn[partnerPad] = 0;
                bobsledRun_ComMain(obj, partner, partnerPad);
            }
        case 2:
        case 3:
            bobsledRun_SledMain(obj);
            break;
    }
    HuPadBtnDown[pad] = down;
    HuPadBtn[pad] = held;
    HuPadStkX[pad] = stickX;
    HuPadStkY[pad] = stickY;
    HuPadBtnDown[partnerPad] = partnerDown;
    HuPadBtn[partnerPad] = partnerHeld;
    HuPadStkX[partnerPad] = partnerStickX;
    HuPadStkY[partnerPad] = partnerStickY;
}

/* matrix for a rotation around an axis that goes through a point */
void bobsledRun_MtxRotAxis(f32 (*mtx)[4], Vec *point, Vec *axis, f32 angle) {
    f32 sin;
    f32 cos;
    f32 t;
    f32 x;
    f32 y;
    f32 axisX;
    f32 axisY;
    f32 axisZ;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 xx;
    f32 yy;
    f32 zz;

    sincosdf(angle, &sin, &cos);
    t = 1.0f - cos;
    x = point->z; // z is taken for x below too, as in the game
    y = point->y;
    axisX = axis->x;
    axisY = axis->y;
    axisZ = axis->z;
    xy = axisX * axisY;
    yz = axisY * axisZ;
    zx = axisZ * axisX;
    xx = axisX * axisX;
    yy = axisY * axisY;
    zz = axisZ * axisZ;
    axisX *= sin;
    axisY *= sin;
    axisZ *= sin;
    mtx[3][3] = 1.0f;
    mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
    mtx[0][0] = t * xx + cos;
    mtx[0][1] = t * xy + axisZ;
    mtx[0][2] = t * zx - axisY;
    mtx[1][0] = t * xy - axisZ;
    mtx[1][1] = t * yy + cos;
    mtx[1][2] = t * yz + axisX;
    mtx[2][0] = t * zx + axisY;
    mtx[2][1] = t * yz - axisX;
    mtx[2][2] = t * zz + cos;
    mtx[3][0] = x * t * (1.0f - xx) + y * (axisZ - t * xy) - x * (t * zx + axisY);
    mtx[3][1] = -x * (t * xy + axisZ) + y * t * (1.0f - yy) + x * (axisX - t * yz);
    mtx[3][2] = x * (axisY - t * zx) - y * (t * yz + axisX) + x * t * (1.0f - zz);
}

// NO-EFFECT-REVIEW: fov is read from the table and never used. The ROM computes the index of that table first in the loop,
// and without the read that index is not computed there. Tried: no read, and fov in place of the zoom, roll or rotation, as a
// value and as a pointer, in both orders (9 forms); none match.
void bobsledRun_CameraMain(omObjData *obj) {
    Vec eye;
    Vec at;
    Vec up;
    f32 mtx[4][4];
    Vec dir;
    f32 baseY = 1.0f;
    f32 baseX = 0.0f;
    f32 rotX;
    f32 rotY;
    u8 i;

    for (i = 0; i < obj->work[0]; i++) {
        f32 fov = bobsledRun_ViewFov[i];

        rotX = CRotM[i].x;
        rotY = CRotM[i].y;
        eye.x = sindf(rotY) * cosdf(rotX) * CZoomM[i] + CenterM[i].x;
        eye.y = -sindf(rotX) * CZoomM[i] + CenterM[i].y;
        eye.z = cosdf(rotY) * cosdf(rotX) * CZoomM[i] + CenterM[i].z;
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        dir.x = at.x - eye.x;
        dir.y = at.y - eye.y;
        dir.z = at.z - eye.z;
        HuVecNormalizeCheck(&dir);
        bobsledRun_MtxRotAxis(mtx, &at, &dir, bobsledRun_CameraRoll[i]);
        up.x = baseX * mtx[0][0] + baseY * mtx[1][0];
        up.y = baseX * mtx[0][1] + baseY * mtx[1][1];
        up.z = baseX * mtx[0][2] + baseY * mtx[1][2];
        HuVecNormalizeCheck(&up);
        omOutViewData[i].x = eye.x;
        omOutViewData[i].z = eye.z;
        omOutViewData[i].rot = CRotM[i].y;
        omOutViewData[i].fov = 95.0f;
        omOutViewData[i].len = 19000.0f;
        omOutViewData[i].dist = 7000.0f;
        Hu3DCamSetPositionOrientation(i, &eye, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// Tilts a camera with the slope.
void bobsledRun_CameraTilt(s8 player, Vec *normal) {
    f32 rotX = bobsledRun_CameraTiltX - (1.0f - normal->y) * 400.0f;

    if (CRotM[player].x < rotX) {
        CRotM[player].x += 0.5f;
        if (CRotM[player].x > rotX) {
            CRotM[player].x = rotX;
        }
    } else {
        CRotM[player].x -= 0.5f;
        if (CRotM[player].x < rotX) {
            CRotM[player].x = rotX;
        }
    }
}

// Slows a sled down that hits a wall.
void bobsledRun_WallHit(omObjData *obj) {
    MgPlayerData *work = obj->data;
    f32 limit = work->radius * 0.8f;
    f32 push = kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ);
    f32 angle;

    if (push > limit || fabs(MgFloorPushX) > limit || fabs(MgFloorPushZ) > limit) {
        angle = work->angle;
        work->speed = MgSpeedMax / 5.0f;
        omVibrate(bobsledRun_sleds[work->playerNo].player, 20, 0, 20);
        omVibrate(bobsledRun_sleds[work->playerNo].partner, 20, 0, 20);
        MgFloorPushX = -sindf(angle) * work->speed;
        MgFloorPushZ = -cosdf(angle) * work->speed;
    }
    if (work->playerNo == 0) {
        if (push > bobsledRun_TopPush1) {
            bobsledRun_TopPush1 = push;
        }
    } else if (push > bobsledRun_TopPush2) {
        bobsledRun_TopPush2 = push;
    }
}

// Tilts a sled with the slope.
void bobsledRun_SledTiltUpdate(omObjData *obj, Vec *normal) {
    MgPlayerData *work = obj->data;
    f32 rotX = -(atan2df(normal->y, normal->z) - 90.0f);
    f32 rotZ = atan2df(normal->y, normal->x) - 90.0f;
    f32 curX = work->tiltX;
    f32 curZ = work->tiltZ;

    if (curX < rotX) {
        work->tiltX += 0.8f;
        if (work->tiltX > rotX) {
            work->tiltX = rotX;
        }
    } else if (curX > rotX) {
        work->tiltX -= 0.8f;
        if (work->tiltX < rotX) {
            work->tiltX = rotX;
        }
    }
    if (curZ < rotZ) {
        work->tiltZ += 0.8f;
        if (work->tiltZ > rotZ) {
            work->tiltZ = rotZ;
        }
    } else if (curZ > rotZ) {
        work->tiltZ -= 0.8f;
        if (work->tiltZ < rotZ) {
            work->tiltZ = rotZ;
        }
    }
    obj->rot.x = work->tiltX;
    obj->rot.z = work->tiltZ;
}

// Moves a sled on the ground.
f32 bobsledRun_SledFloorStandCheck(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    s8 index = -1;
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    Vec *normal = NULL;
    MgPlayerData *work = obj->data;
    MgObjWork *floor;
    MgObjWork *standing;
    s16 (*verts)[3];
    s16 *face;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    s16 model;

    work->floorNo = work->hitObjNo = index;
    speed = work->speed * work->speedScale;
    nx = x + sindf(angle) * speed + MgFloorPushX;
    nz = z + cosdf(angle) * speed + MgFloorPushZ;
    ceiling = top = -65536.0f;
    if (bobsledRun_SledHit(obj, nx, y, nz) != 2) {
        bobsledRun_WallHit(obj);
        speed = work->speed;
        nx = x + sindf(angle) * speed;
        nz = z + cosdf(angle) * speed;
        pos[0] = nx + MgFloorPushX;
        pos[1] = y + work->radius;
        pos[2] = nz + MgFloorPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
        bobsledRun_WallHit(obj);
        if (!(work->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & 0x1A) {
                if (MgPlayerAreaCheck((Vec *)pos, floor) == 1) {
                    height = floor->topY;
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        index = MgStageObjNo;
                        if (top > ceiling && ceiling < y + 50.0f) {
                            ceiling = top;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = MgFloorObjs[MgStageObjNo]->model[0];
                verts = HmfModelData[model].hmf->srcVtx;
                Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, (Vec *)pos);
                face = Hu3DGridHitListNext(&MgHitList);
                while (face != NULL) {
                    height = HuFaceHeightGet(nx, y, nz, verts, face);
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        index = MgStageObjNo;
                    }
                    if (height > ceiling && height < y + 150.0f) {
                        ceiling = height;
                        bobsledRun_FloorVtxNo1 = face[1];
                        bobsledRun_FloorVtxNo2 = face[2];
                        bobsledRun_FloorVtxNo3 = face[3];
                        bobsledRun_FloorVtx1 = verts[bobsledRun_FloorVtxNo1];
                        bobsledRun_FloorVtx2 = verts[bobsledRun_FloorVtxNo2];
                        bobsledRun_FloorVtx3 = verts[bobsledRun_FloorVtxNo3];
                        HuVecFaceNormal(bobsledRun_FloorVtx1, bobsledRun_FloorVtx2, bobsledRun_FloorVtx3, &faceNormal);
                        normal = &faceNormal;
                    }
                    face = Hu3DGridHitListNext(&MgHitList);
                }
                if (top == -65536.0f) {
                    top = -65536.0f;
                }
            }
        }
        height = MgFloorHeightGet(obj, nx + MgFloorPushX, y, nz + MgFloorPushZ, &wallNormal);
        if (height > top && height < y + 50.0f) {
            index = MgFloorNoCur;
            top = height;
        } else {
            if (height < y + 150.0f && height > y + 50.0f) {
                top = 65536.0f;
            }
            work->floorNo = -1;
        }
        if (height > ceiling && height < y + 50.0f) {
            ceiling = height;
            normal = &wallNormal;
        }
        if (top > y - 50.0f && top < y + 50.0f) {
            if (index != -1) {
                work->floorNo = index;
            }
            y = top;
            work->velY = 1000.0f;
        } else {
            work->velY = MgJumpSpeed * 0.1f;
            work->floorNo = -1;
            HuAudFXPlay(0x1FA);
            return 65536.0f;
        }
    } else {
        pos[0] = nx + MgFloorPushX;
        pos[1] = y;
        pos[2] = nz + MgFloorPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
    }
    if (obj->model[1] != 0) {
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    if (work->floorNo >= 0) {
        standing = MgFloorObjs[work->floorNo]->data;
        work->slopeX = normal->x * standing->tiltScale;
        work->slopeY = normal->y;
        work->slopeZ = normal->z * standing->tiltScale;
        bobsledRun_SledTiltUpdate(obj, normal);
        bobsledRun_CameraTilt(work->playerNo, normal);
    } else {
        work->slopeX = work->slopeY = work->slopeZ = 0.0f;
        work->tiltX = work->tiltZ = 0.0f;
        obj->rot.x = obj->rot.z = 0.0f;
    }
    return y;
}

// Moves a sled in the air.
f32 bobsledRun_SledFloorFallCheck(omObjData *obj, f32 x, f32 y, f32 z, f32 oldY) {
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    MgPlayerData *work = obj->data;
    MgObjWork *floor;
    s16 (*verts)[3];
    s16 *face;
    Vec *normal;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    f32 scale;
    s16 model;

    work->floorNo = work->hitObjNo = -1;
    speed = work->speed * work->airSpeedScale;
    nx = x + sindf(work->angle) * speed + MgFloorPushX;
    nz = z + cosdf(work->angle) * speed + MgFloorPushZ;
    top = ceiling = -65536.0f;
    if (bobsledRun_SledHit(obj, nx, y, nz) != 2) {
        bobsledRun_WallHit(obj);
        speed = work->speed;
        nx = x + sindf(work->angle) * speed;
        nz = z + cosdf(work->angle) * speed;
        pos[0] = nx + MgFloorPushX;
        pos[1] = y;
        pos[2] = nz + MgFloorPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
        bobsledRun_WallHit(obj);
        pos[0] = nx + MgFloorPushX;
        pos[1] = y;
        pos[2] = nz + MgFloorPushZ;
        if (!(work->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & 0x1A) {
                if (MgPlayerAreaCheck((Vec *)pos, floor) == 1) {
                    height = floor->topY;
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        MgFloorNoCur = MgStageObjNo;
                        if (top > ceiling && ceiling < y + 35.0f) {
                            ceiling = top;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = MgFloorObjs[MgStageObjNo]->model[0];
                verts = HmfModelData[model].hmf->srcVtx;
                Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, (Vec *)pos);
                face = Hu3DGridHitListNext(&MgHitList);
                while (face != NULL) {
                    height = HuFaceHeightGet(nx + MgFloorPushX, y, nz + MgFloorPushZ, verts, face);
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        MgFloorNoCur = MgStageObjNo;
                    }
                    if (height > ceiling && ceiling < y + 35.0f) {
                        ceiling = height;
                        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &faceNormal);
                        normal = &faceNormal;
                    }
                    face = Hu3DGridHitListNext(&MgHitList);
                }
                if (top == -65536.0f) {
                    top = -65536.0f;
                }
            }
        }
        height = MgFloorHeightGet(obj, nx + MgFloorPushX, y, nz + MgFloorPushZ, &wallNormal);
        if (height > top && height < y + 150.0f) {
            top = height;
        } else {
            work->floorNo = -1;
        }
        if (height > ceiling && height < y + 150.0f) {
            ceiling = height;
            normal = &wallNormal;
        }
        if (top == -65536.0f) {
            ceiling = -65536.0f;
            work->airSpeedScale = 0.5f;
            if (work->velY < 0.0f) {
                work->velY = 0.0f;
            }
            work->floorNo = -1;
        } else if (top > y) {
            work->floorNo = MgFloorNoCur;
            y = MgFloorHeightSelect(obj, top);
            work->velY = 1000.0f;
            work->stateFlags &= ~8;
        } else {
            work->floorNo = -1;
        }
    } else {
        pos[0] = nx + MgFloorPushX;
        pos[1] = y;
        pos[2] = nz + MgFloorPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
    }
    if (obj->model[1] != 0) {
        if (ceiling != -65536.0f) {
            Hu3DModelPosSet(obj->model[1], nx, ceiling, nz);
            ceiling = y - ceiling;
            if (ceiling > 200.0f) {
                scale = 1.5f;
            } else {
                scale = 2.0f - __builtin_fabsf(ceiling) / 2000.0f;
            }
            Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
            Hu3DShadowConform(obj->model[1], normal);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    work->slopeX = work->slopeY = work->slopeZ = 0.0f;
    return y;
}

// Starts the next motion of a player.
void bobsledRun_PlayerMotionUpdate(omObjData *obj, s16 player) {
    u16 model = obj->model[0];
    MgPlayerData *work = obj->data;
    MgMotionTimer *timer;
    f32 frame;
    s16 motion;
    s32 attr;
    u16 interp;
    s16 chr;
    MgPlayerMotion *entry;

    if (work->motionChangeF != 0) {
        chr = gPlayers[player].character;
        attr = 0;
        if (work->loopNum != 0) {
            timer = &work->timer;
            if (timer->attr & 4) {
                motion = obj->motion[timer->motionNo] & 0x3FFF;
                work->frameMax = Hu3DMotionMaxTimeGet(motion);
                interp = work->frameMax / 5.0f;
            } else {
                motion = Hu3DModelMotionGet(obj->motion[timer->motionNo] & 0x3FFF);
                work->frameMax = Hu3DModelMotionMaxTimeGet(obj->motion[timer->motionNo] & 0x3FFF);
                interp = work->frameMax / 5.0f;
            }
            if (timer->attr & 1) {
                attr = 2;
            }
            if (timer->texAnimNo >= 0) {
                HuCharTexAnimStart(work->texAnimModelNo, work->texAnimMotionNo, chr, timer->texAnimNo);
            }
            Hu3DMotionShiftSet(model, motion, 0, interp, attr);
            Hu3DMotionShiftStartSet(model, timer->loopStart);
            if (work->stateFlags & 0x100) {
                MgPlayerMotionTexSet(obj);
            }
        }
        work->motionChangeF = 0;
    } else {
        entry = &work->motions[(u16)MgPlayerMotionGet(obj)];
        if (entry->attr & 1) {
            return;
        }
        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(model);
        }
        if (frame >= work->frameMax) {
            work->loopCount++;
            if (work->loopNum <= work->loopCount) {
                work->loopNum = 0;
                work->loopCount = 0xFFFF;
            }
        }
    }
}
