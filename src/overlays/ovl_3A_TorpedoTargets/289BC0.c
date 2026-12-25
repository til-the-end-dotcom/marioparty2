/*
 * Torpedo Targets: how the submarines move before the start and at the end, and the computer players.
 */
#include "common.h"
#include "overlays/ovl_3A.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"

// Lets the players control the submarines.
void torpedoTargets_SubStart(void) {
    omObjData *obj;

    obj = torpedoTargets_subObjs[0];
    obj->func = torpedoTargets_SubMain;
    obj = torpedoTargets_subObjs[1];
    obj->func = torpedoTargets_SubMain;
}

/* turn the camera around the submarine before the start; nothing calls it */
void torpedoTargets_IntroCamera(omObjData *obj) {
    s32 no = ((SubWork *)obj->data)->no;
    f32 x;
    f32 y;
    f32 z;

    if (torpedoTargets_IntroTimer == 0) {
        torpedoTargets_IntroCamRot = atan2df(obj->trans.x, obj->trans.z);
        x = CenterM[no].x;
        y = CenterM[no].y;
        z = CenterM[no].z;
        torpedoTargets_IntroCamDist = kmc_sqrtf(x * x + y * y + z * z);
    }
    if (torpedoTargets_IntroTimer < 180) {
        torpedoTargets_IntroAngle += 2.0f;
        torpedoTargets_IntroCamDist -= 5.0f;
        if (torpedoTargets_IntroCamDist < 400.0f) {
            torpedoTargets_IntroCamDist = 400.0f;
        }
    }
    CRotM[no].y = torpedoTargets_IntroCamRot + torpedoTargets_IntroAngle;
    CenterM[no].x = obj->trans.x;
    CenterM[no].y = obj->trans.y - (CRotM[no].x * 5.0f - 20.0f);
    CenterM[no].z = obj->trans.z;
    CZoomM[no] = torpedoTargets_IntroCamDist;
    torpedoTargets_IntroTimer++;
}

/* steer a submarine before the start */
void torpedoTargets_SubIntro(omObjData *obj) {
    SubWork *work = obj->data;

    work->stickX = work->stickY = 0;
    work->gunStickX = work->gunStickY = 0;
    work->button = work->gunButton = 0;
    if (torpedoTargets_SubIntroTimer > 60 && torpedoTargets_SubIntroTimer < 180) {
        work->stickX = 0;
        work->stickY = -32;
        work->button = A_BUTTON;
    }
    if (torpedoTargets_SubIntroTimer > 80) {
        work->stickX = -20;
    }
    torpedoTargets_SubMain(obj);
    torpedoTargets_SubIntroTimer++;
}

/* steer the submarine of the winners */
void torpedoTargets_SubWin(omObjData *obj) {
    SubWork *work = obj->data;

    work->stickX = work->stickY = 0;
    work->gunStickX = work->gunStickY = 0;
    work->button = work->gunButton = 0;
    if (!_CheckFlag(FLAG_COASTER)) {
        work->turn += 2.0f;
        if (work->turn > 180.0f) {
            work->turn = 180.0f;
            work->roll = sindf(torpedoTargets_WinAngle) * 15.0f;
            torpedoTargets_WinAngle += 5.0f;
        } else {
            work->button = A_BUTTON;
        }
        work->zoom *= 0.99f;
        if (work->zoom < 900.0f) {
            work->zoom = 900.0f;
        }
    }
    torpedoTargets_SubMain(obj);
}

/* steer the submarine of the losers */
void torpedoTargets_SubLose(omObjData *obj) {
    SubWork *work = obj->data;

    work->stickX = work->stickY = 0;
    work->gunStickX = work->gunStickY = 0;
    work->button = work->gunButton = 0;
    if (!_CheckFlag(FLAG_COASTER)) {
        work->stickY = 32;
        work->zoom *= 0.99f;
        if (work->zoom < 900.0f) {
            work->zoom = 900.0f;
        }
    }
    torpedoTargets_SubMain(obj);
}

/* guess where the target will be */
void torpedoTargets_ComAim(Vec *pos, s16 level) {
    s32 frames;

    switch (level) {
        case 0:
            frames = 8;
            break;
        case 1:
            frames = 10;
            break;
        case 2:
            frames = 13;
            break;
        case 3:
            frames = 15;
            break;
    }
    switch (torpedoTargets_TargetType) {
        case TARGET_CIRCLE:
            torpedoTargets_TargetCircle(frames * 2, pos);
            break;
        case TARGET_VERTICAL:
            torpedoTargets_TargetVertical(frames, pos);
            break;
        case TARGET_LINE:
            torpedoTargets_TargetLine(frames, (f32 *)pos);
            break;
        case TARGET_ROCK:
            torpedoTargets_TargetRock(frames, pos);
            break;
    }
}

/* control the driver of a submarine */
void torpedoTargets_ComDriver(omObjData *obj) {
    SubWork *work = obj->data;
    Vec dir;
    Vec goal = { 0.0f, 0.0f, 0.0f };
    s32 player;
    f32 range;
    f32 rate;
    f32 brakeAngle;
    f32 dist;
    f32 angle;
    f32 x;
    f32 y;
    f32 z;

    if (gPlayers[work->driverNo].flags & PLAYER_IS_CPU) {
        player = work->driverNo;
        work->stickX = 0;
        work->stickY = 0;
        work->button = 0;
        switch (gPlayers[player].cpu_difficulty) {
            case 0:
                brakeAngle = 0.45f;
                rate = 0.7f;
                range = 2000.0f;
                break;
            case 1:
                brakeAngle = 0.4f;
                rate = 0.8f;
                range = 1500.0f;
                break;
            case 2:
                brakeAngle = 0.35f;
                rate = 0.9f;
                range = 1000.0f;
                break;
            case 3:
                brakeAngle = 0.3f;
                rate = 1.0f;
                range = 800.0f;
                break;
        }
        goal.x = torpedoTargets_TargetPos.x;
        goal.y = torpedoTargets_TargetPos.y;
        goal.z = torpedoTargets_TargetPos.z;
        torpedoTargets_ComAim(&goal, gPlayers[player].cpu_difficulty);
        dir.x = x = goal.x - obj->trans.x;
        dir.y = y = goal.y - (obj->trans.y - TORPEDO_OFS_Y);
        dir.z = z = goal.z - obj->trans.z;
        HuVecNormalizeCheck(&dir);
        dist = kmc_sqrtf(x * x + y * y + z * z);
        angle = work->rotY - 90.0f;
        angle = MgDirDot(x, z, sindf(angle), cosdf(angle));
        if (dist > range + 500.0f) {
            work->button |= A_BUTTON;
        }
        if (fabs(angle) > brakeAngle && gPlayers[player].cpu_difficulty != 0) {
            work->button = B_BUTTON;
        }
        work->stickX = angle * 100.0f * rate;
        work->stickY = dir.y * -100.0f * rate;
    }
}

/* control the gunner of a submarine */
void torpedoTargets_ComGunner(omObjData *obj) {
    SubWork *work = obj->data;
    omObjData *other;
    s32 otherNo;
    Vec front;
    Vec dir;
    Vec goal = { 0.0f, 0.0f, 0.0f };
    f32 range;
    f32 angleMax;
    f32 rate;
    f32 dist;
    f32 otherDist;
    f32 angle;
    f32 otherAngle;
    f32 rotY;
    f32 x;
    f32 y;
    f32 z;

    if (gPlayers[work->gunnerNo].flags & PLAYER_IS_CPU) {
        work->gunStickX = 0;
        work->gunStickY = 0;
        work->gunButton = 0;
        switch (gPlayers[work->gunnerNo].cpu_difficulty) {
            case 0:
                range = 4000.0f;
                angleMax = 0.34f;
                rate = 0.7f;
                break;
            case 1:
                range = 4500.0f;
                angleMax = 0.36f;
                rate = 0.8f;
                break;
            case 2:
                range = 5000.0f;
                angleMax = 0.38f;
                rate = 0.9f;
                break;
            case 3:
                range = 6000.0f;
                angleMax = 0.4f;
                rate = 1.0f;
                break;
        }
        goal.x = torpedoTargets_TargetPos.x;
        goal.y = torpedoTargets_TargetPos.y;
        goal.z = torpedoTargets_TargetPos.z;
        torpedoTargets_ComAim(&goal, gPlayers[work->gunnerNo].cpu_difficulty);
        dir.x = x = goal.x - obj->trans.x;
        dir.y = y = goal.y - (obj->trans.y - TORPEDO_OFS_Y);
        dir.z = z = goal.z - obj->trans.z;
        HuVecNormalizeCheck(&dir);
        dist = kmc_sqrtf(x * x + y * y + z * z);
        rotY = work->rotY - 90.0f;
        angle = MgDirDot(x, z, sindf(rotY), cosdf(rotY));
        otherNo = work->no == 0;
        other = torpedoTargets_subObjs[otherNo];
        dir.x = x = other->trans.x - obj->trans.x;
        dir.y = y = other->trans.y - (obj->trans.y - TORPEDO_OFS_Y);
        dir.z = z = other->trans.z - obj->trans.z;
        HuVecNormalizeCheck(&dir);
        otherDist = kmc_sqrtf(x * x + y * y + z * z);
        rotY = work->rotY - 90.0f;
        otherAngle = MgDirDot(x, z, sindf(rotY), cosdf(rotY));
        front.x = sindf(work->rotY);
        front.y = sindf(obj->rot.x);
        front.z = cosdf(work->rotY);
        HuVecNormalizeCheck(&front);
        switch (torpedoTargets_torpedoState[work->no]) {
            case 0:
                if (dist < range && fabs(angle) < angleMax && fabs(dist * front.y + obj->trans.y - goal.y) < angleMax * 1000.0f) {
                    work->gunButton |= A_BUTTON;
                    torpedoTargets_ComTargetDist[work->no] = dist;
                    torpedoTargets_ComAimSubF[work->no] = 0;
                }
                if (work->gunButton == 0) {
                    switch (gPlayers[work->gunnerNo].cpu_difficulty) {
                        case 2:
                        case 3:
                            if (otherDist < range && fabs(otherAngle) < angleMax) {
                                work->gunButton |= A_BUTTON;
                                torpedoTargets_ComTargetDist[work->no] = otherDist;
                                torpedoTargets_ComAimSubF[work->no] = 1;
                            }
                            break;
                    }
                }
                break;
            case 1:
                if (torpedoTargets_ComAimSubF[work->no] == 0) {
                    x = goal.x - torpedoTargets_TorpedoPos[work->no].x;
                    y = goal.y - torpedoTargets_TorpedoPos[work->no].y;
                    z = goal.z - torpedoTargets_TorpedoPos[work->no].z;
                } else {
                    x = other->trans.x - torpedoTargets_TorpedoPos[work->no].x;
                    y = other->trans.y - torpedoTargets_TorpedoPos[work->no].y;
                    z = other->trans.z - torpedoTargets_TorpedoPos[work->no].z;
                }
                otherDist = kmc_sqrtf(x * x + y * y + z * z);
                rotY = work->torpedoRotY - 90.0f;
                rotY = MgDirDot(x, z, sindf(rotY), cosdf(rotY)) * 200.0f;
                rotY *= otherDist / torpedoTargets_ComTargetDist[work->no];
                if (rotY > 64.0f) {
                    rotY = 64.0f;
                }
                if (rotY < -64.0f) {
                    rotY = -64.0f;
                }
                work->gunStickX = rotY;
                work->gunStickY = dir.y * -100.0f * rate;
                break;
        }
    }
}
