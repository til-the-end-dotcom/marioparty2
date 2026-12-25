/*
 * Shell Shocked: the computer players.
 * A computer player has an order such as search, move, chase, keep the range, dodge or get away, aims at the closest
 * tank, and leaves when it is stuck. Each order has one function that starts it and one that runs it.
 */
#include "common.h"
#include "overlays/ovl_22.h"
#include "libfuncs.h"

#define FLT_MAX 3.4028235e38f
#define SQRT_ABS(x) kmc_sqrtf(((x) < 0.0f) ? -(x) : (x))
extern f32 shellShocked_ComSpeedRate[];
extern f32 shellShocked_ComDodgeRate[];
extern f32 shellShocked_ComShotRange[];
extern s32 shellShocked_ComStartTime[][4];
extern s32 shellShocked_ComDodgeTime1[];
extern s32 shellShocked_ComDodgeTime2[];
extern s32 shellShocked_ComDodgeTime3[];
extern s32 shellShocked_ComSearchSpeed[];
extern f32 shellShocked_ComAimRange[][4]; // range and speed of turning, by strength
extern f32 shellShocked_ComAimSpeed[];
extern f32 shellShocked_ComAimCos[];
extern f32 shellShocked_ComHighRange[];
s32 shellShocked_TankDrive(s32 no, s16 x, s16 y);
s32 shellShocked_TankSlide(s32 no, s16 x, s16 y);
void shellShocked_ShellShoot(s32 no, s32);
void shellShocked_ComWait(s32 no);
void shellShocked_ComDodge(s32 no);
void shellShocked_ComMove(s32 no);
void shellShocked_ComAway(s32 no);
void shellShocked_ComSearch(s32 no);
void shellShocked_ComChase(s32 no);
void shellShocked_ComKeepRange(s32 no);
s32 shellShocked_ComStuckCheck(s32 no);
f32 shellShocked_ComAim(s32 no, s32 targetNo);
s32 shellShocked_ComShotGet(s32 no, s32 targetNo);
TankAi *shellShocked_ComGet(s32 no);
void shellShocked_ComOrderSearch(s32 no);
void shellShocked_ComOrderMove(s32 no, f32 x, f32 z, s32 time);
void shellShocked_ComOrderMoveSide(s32 no, f32 x, f32 z, s32 time);
void shellShocked_ComGetAway(s32 no);
void shellShocked_ComOrderDodge(s32 no, s32 target, s32 time);
void shellShocked_ComOrderAway(s32 no, s32 target, s32 time);
void shellShocked_ComOrderChase(s32 no, s32 target, f32 range, s32 time);
void shellShocked_ComOrderKeepRange(s32 no, s32 target, f32 minRange, f32 maxRange, s32 time);
void shellShocked_ComOrderChaseAny(s32 no);
s32 shellShocked_ComStepForward(s32 no, s32 x, s32 z);
s32 shellShocked_ComStepSide(s32 no, s32 x, s32 z);
s32 shellShocked_ComTargetPick(s32 no);
f32 shellShocked_ComNearestGet(s32 no, s32 *target);
s32 shellShocked_ComRoomSideGet(s32 no);
s32 shellShocked_ComLookAt(s32 no, s32 targetNo, f32 angle, s32 checkWall);
s32 shellShocked_GridPosGet(f32 x, f32 z, f32 *gridX, f32 *gridZ);

/* sets up the computer players */
void shellShocked_ComInit(void) {
    s32 i;
    s32 j;
    s32 level;
    s32 target;

    for (i = 0; i < TANK_MAX; i++) {
        TankAi *ai = &shellShocked_Coms[i];

        ai->mode = 0;
        ai->timer = 0;
        ai->chaseTime = 0;
        for (j = 0; j < TANK_MAX; j++) {
            ai->unk10[j] = 0;
        }
        level = shellShocked_ComLevelGet(i);
        switch (level) {
            case 0:
                level = 0;
                break;
            case 1:
                level = 1;
                break;
            case 2:
                level = 2;
                break;
            default:
                level = 3;
                break;
        }
        target = shellShocked_ShellRandom() * 3.0f;
        target += (target == i);
        shellShocked_ComOrderMove(i, shellShocked_Tanks[target].pos.x, shellShocked_Tanks[target].pos.z, shellShocked_ComStartTime[shellShocked_StageNo][level]);
        ai->gridZ = -1;
        ai->gridX = -1;
        ai->stillTime = 0;
    }
}

// Clears what the computer players know about the other tanks.
void shellShocked_ComSeenClear(void) {
    s32 i;
    s32 j;

    for (i = 0; i < TANK_MAX; i++) {
        TankAi *ai = &shellShocked_Coms[i];

        for (j = 0; j < TANK_MAX; j++) {
            ai->unk10[j] = 0;
        }
    }
}

/* AI_WAIT */
void shellShocked_ComWait(s32 no) {
    TankAi *ai = &shellShocked_Coms[no];
    s32 time;

    if (ai->timer == 0) {
        ai->timer = 30;
    }
    ai->timer--;
    if (ai->timer == 0 && !(rand8() & 1)) {
        ai->mode = AI_WAIT;
        time = rand8() & 0xFF;
        ai->timer = time;
        if (time < 0.0f) {
            ai->timer = -time;
        }
    } else {
        shellShocked_ComOrderChaseAny(no);
    }
}

/* AI_DODGE: drives sideways past the target */
void shellShocked_ComDodge(s32 no) {
    Vec pos;
    Vec targetPos;
    Vec dir;
    Vec view;
    Vec move;
    TankAi *ai = &shellShocked_Coms[no];
    Tank *tank = &shellShocked_Tanks[no];
    Tank *target = &shellShocked_Tanks[ai->target];
    f32 speed;
    f32 rate;

    if (ai->target == -1) {
        shellShocked_ComOrderChaseAny(no);
    } else if (shellShocked_TankOutCheck(ai->target) != 0) {
        shellShocked_ComOrderChaseAny(no);
    } else {
        if (ai->timer == 0) {
            ai->timer = 10;
        }
        HuVecCopy3F(&pos, &tank->pos);
        HuVecCopy3F(&targetPos, &target->pos);
        speed = shellShocked_ComSpeedRate[tank->level] * 70.0f;
        move.x = targetPos.x - pos.x;
        move.z = targetPos.z - pos.z;
        rate = 1.0f / kmc_sqrtf(move.x * move.x + move.z * move.z);
        move.x = rate * move.x;
        move.z = rate * move.z;
        dir.x = move.x;
        dir.z = move.z;
        view.x = sindf(tank->rot.y);
        view.z = cosdf(tank->rot.y);
        move.x = speed * (dir.x * view.x + dir.z * view.z);
        move.z = -speed * (dir.x * view.z - dir.z * view.x);
        shellShocked_TankDrive(no, move.z, -move.x);
        ai->timer--;
        ai->chaseTime++;
        if (ai->timer <= 0) {
            ai->timer = 0;
            shellShocked_ComOrderChaseAny(no);
        }
    }
}

/* AI_MOVE: drives to a place */
void shellShocked_ComMove(s32 no) {
    TankAi *ai = shellShocked_ComGet(no);
    s32 target;
    s32 isMoved;

    if (ai->option.isForward) {
        isMoved = shellShocked_ComStepForward(no, ai->goal.x, ai->goal.z);
    } else {
        isMoved = shellShocked_ComStepSide(no, ai->goal.x, ai->goal.z);
    }
    if (!isMoved) {
        shellShocked_ComOrderSearch(no);
    } else {
        if (ai->timer >= ai->time) {
            shellShocked_ComOrderChaseAny(no);
            return;
        }
        shellShocked_ComNearestGet(no, &target);
        if (target != -1 && shellShocked_ComNearestGet(no, &target) < shellShocked_HighRange * shellShocked_HighRange) {
            shellShocked_ComOrderSearch(no);
        } else {
            ai->timer++;
        }
    }
}

/* AI_AWAY: drives away from the target */
void shellShocked_ComAway(s32 no) {
    Vec pos;
    Vec targetPos;
    Vec dir;
    Vec view;
    Vec move;
    TankAi *ai = &shellShocked_Coms[no];
    Tank *tank = &shellShocked_Tanks[no];
    Tank *target = &shellShocked_Tanks[ai->target];
    f32 speed;
    f32 rate;

    if (ai->target == -1) {
        shellShocked_ComOrderSearch(no);
    } else {
        HuVecCopy3F(&pos, &tank->pos);
        HuVecCopy3F(&targetPos, &target->pos);
        speed = shellShocked_ComSpeedRate[tank->level] * 70.0f;
        move.x = targetPos.x - pos.x;
        move.z = targetPos.z - pos.z;
        rate = 1.0f / kmc_sqrtf(move.x * move.x + move.z * move.z);
        move.x = rate * move.x;
        move.z = rate * move.z;
        dir.x = move.x;
        dir.z = move.z;
        view.x = sindf(tank->rot.y);
        view.z = cosdf(tank->rot.y);
        move.x = speed * (dir.x * view.z - dir.z * view.x);
        move.z = speed * (dir.x * view.x + dir.z * view.z);
        shellShocked_TankSlide(no, move.z, -move.x);
        if (ai->timer >= ai->time || shellShocked_TankOutCheck(ai->target) != 0) {
            shellShocked_ComOrderSearch(no);
        } else {
            ai->timer++;
        }
    }
}

/* AI_SEARCH: drives to the nearest tank and fires */
void shellShocked_ComSearch(s32 no) {
    Vec goal;
    Vec pos;
    Vec view;
    // Unused in the game: written but never read. The ROM still has the stores.
    Vec front;
    Vec diff;
    f32 dist[TANK_MAX];
    s32 hit[TANK_MAX];
    Vec dir;
    Vec face;
    // Unused in the game: written but never read. The ROM still has the stores.
    Vec next;
    Vec ofs;
    Vec side;
    Vec wall;
    Tank *tank = &shellShocked_Tanks[no];
    TankAi *ai;
    Vec *targetPos;
    f32 rotY;
    f32 minDist;
    f32 rate;
    f32 speed;
    f32 dot;
    f32 wallRate;
    s32 nearest;
    s32 target;
    s32 result;
    s32 time;
    s32 i;

    shellShocked_TankObjGet(2);
    HuVecCopy3F(&pos, &tank->pos);
    rotY = tank->rot.y;
    view.x = sindf(rotY);
    view.z = cosdf(rotY);
    front.x = view.x * 100.0f + pos.x;
    front.z = view.z * 100.0f + pos.z;
    for (i = 0; i < TANK_MAX; i++) {
        Tank *enemy = &shellShocked_Tanks[i];

        diff.x = enemy->pos.x - tank->pos.x;
        diff.z = enemy->pos.z - tank->pos.z;
        dist[i] = diff.x * diff.x + diff.z * diff.z;
    }
    minDist = FLT_MAX;
    for (i = 0, nearest = -1; i < TANK_MAX; i++) {
        hit[i] = -1;
        if (i != no && shellShocked_TankOutCheck(i) == 0) {
            if (dist[i] < minDist) {
                minDist = dist[i];
                nearest = i;
            }
            hit[i] = shellShocked_ComShotGet(no, i);
        }
    }
    target = nearest;
    if (target != -1) {
        result = hit[target];
        if (result != -1) {
            for (i = 0; i < TANK_MAX; i++) {
                if (i == no || shellShocked_TankOutCheck(i) != 0) {
                    continue;
                }
                if (hit[i] == -1) {
                    continue;
                }
                if (result == 1) {
                    continue;
                }
                result = 0;
                target = i;
            }
            if (shellShocked_TeamGameCheck()) {
                if (target > 0) {
                    target = 0;
                }
            }
        }
        targetPos = &shellShocked_Tanks[target].pos;
        goal.x = targetPos->x;
        goal.z = targetPos->z;
        diff.x = goal.x - tank->pos.x;
        diff.z = goal.z - tank->pos.z;
        rate = 1.0f / kmc_sqrtf(diff.x * diff.x + diff.z * diff.z);
        diff.x = rate * diff.x;
        diff.z = rate * diff.z;
        ofs.x = diff.x;
        ofs.z = diff.z;
        next.x = ofs.x * 10.0f * 10.0f + tank->pos.x;
        next.z = ofs.z * 10.0f * 10.0f + tank->pos.z;
        for (i = 0; i < shellShocked_Stage->wallNum; i++) {
            Vec *wallPos = &shellShocked_Stage->wallPos[i];

            ofs.x = wallPos->x - tank->pos.x;
            ofs.z = wallPos->z - tank->pos.z;
            wallRate = ofs.x * ofs.x + ofs.z * ofs.z;
            if (wallRate < 10000.0f) {
                side.x = goal.z - tank->pos.z;
                side.z = -goal.x - tank->pos.x;
                wall.x = wallPos->x - tank->pos.x;
                wall.z = wallPos->z - tank->pos.z;
                dot = side.x * wall.x + side.z * wall.z;
                wallRate = 1.0f / kmc_sqrtf(wall.x * wall.x + wall.z * wall.z);
                if (dot < 0.0f) {
                    diff.x = wallRate * wall.z;
                    diff.z = -wall.x * wallRate;
                } else {
                    diff.x = -wall.z * wallRate;
                    diff.z = wall.x * wallRate;
                }
                break;
            }
        }
        dir.x = diff.x;
        dir.z = diff.z;
        face.x = sindf(tank->rot.y);
        face.z = cosdf(tank->rot.y);
        speed = shellShocked_ComSearchSpeed[tank->level];
        diff.x = speed * (dir.x * face.x + dir.z * face.z);
        diff.z = -speed * (dir.x * face.z - dir.z * face.x);
        if (tank->shell[0].state == SHELL_SHOT) {
            diff.x = -diff.x;
            shellShocked_ComOrderDodge(no, target, shellShocked_ComDodgeTime1[shellShocked_Tanks[no].level] + (rand8() & 7));
        }
        if (shellShocked_TankDrive(no, diff.z, diff.x) != TANK_MOVED) {
            rotY = shellShocked_ComAim(no, target);
        } else {
            rotY = tank->rot.y;
        }
        result = shellShocked_ComShotGet(no, target);
        switch (result) {
            case -1:
                break;
            case 0:
                shellShocked_ShellShoot(no, 0);
                shellShocked_ComOrderDodge(no, target, shellShocked_ComDodgeTime2[shellShocked_Tanks[no].level] + (rand8() & 3));
                ai = shellShocked_ComGet(no);
                ai->missNum = 0;
                ai->missTarget = -1;
                shellShocked_ComGetAway(target);
                break;
            case 1:
                shellShocked_ShellShoot(no, 1);
                time = (rand8() & 7) + 4;
                shellShocked_ComOrderDodge(no, target, time);
                ai = shellShocked_ComGet(no);
                if (ai->missTarget == target) {
                    ai->missNum++;
                } else {
                    ai->missNum = 0;
                }
                ai->missTarget = target;
                if (ai->missNum >= 4) {
                    shellShocked_ComOrderAway(no, target, time);
                }
                break;
        }
        if (dist[target] < shellShocked_HighRange * shellShocked_HighRange * 0.82f) {
            shellShocked_ComOrderDodge(no, target, shellShocked_ComDodgeTime3[shellShocked_Tanks[no].level] + (rand8() & 3));
        }
    }
    tank->rot.y = rotY;
}

/* AI_CHASE: follows a tank and fires */
void shellShocked_ComChase(s32 no) {
    Vec pos;
    Vec view;
    // Unused in the game: written but never read. The ROM still has the stores.
    Vec front;
    Vec goal;
    Vec diff;
    Vec toTarget;
    Vec dir;
    Vec face;
    Vec move;
    Tank *tank = &shellShocked_Tanks[no];
    TankAi *ai = shellShocked_ComGet(no);
    f32 speed = shellShocked_ComSpeedRate[tank->level] * 70.0f;
    f32 rotY;
    f32 work;
    f32 minDist;
    f32 dist;
    f32 rate;
    s32 target;
    s32 result;
    s32 time;
    s32 i;

    shellShocked_TankObjGet(2);
    HuVecCopy3F(&pos, &tank->pos);
    work = rotY = tank->rot.y;
    view.x = sindf(work);
    view.z = cosdf(work);
    front.x = view.x * 100.0f + pos.x;
    front.z = view.z * 100.0f + pos.z;
    target = ai->target;
    if (target == -1) {
        shellShocked_ComOrderSearch(no);
        return;
    }
    if (shellShocked_TankOutCheck(target) != 0) {
        shellShocked_ComOrderSearch(no);
        return;
    }
    toTarget.x = shellShocked_Tanks[target].pos.x - pos.x;
    toTarget.z = shellShocked_Tanks[target].pos.z - pos.z;
    minDist = toTarget.x * toTarget.x + toTarget.z * toTarget.z;
    for (i = 0; i < TANK_MAX; i++) {
        if (i == no) {
            continue;
        }
        if (i == target || shellShocked_TankOutCheck(i) != 0) {
            continue;
        }
        goal.x = shellShocked_Tanks[i].pos.x;
        goal.z = shellShocked_Tanks[i].pos.z;
        diff.x = goal.x - pos.x;
        diff.z = goal.z - pos.z;
        if (diff.x * toTarget.x + diff.z * toTarget.z > 0.7f) {
            dist = diff.x * diff.x + diff.z * diff.z;
            if (dist < minDist) {
                target = i;
                minDist = dist;
            }
        }
    }
    if (shellShocked_TeamGameCheck() && shellShocked_ShellRandom() * 100.0f < 90.0f) {
        target = 0;
    }
    result = 4;
    goal.x = shellShocked_Tanks[target].pos.x;
    goal.z = shellShocked_Tanks[target].pos.z;
    diff.x = goal.x - pos.x;
    diff.z = goal.z - pos.z;
    dir.x = diff.x;
    dir.z = diff.z;
    rate = 1.0f / kmc_sqrtf(dir.x * dir.x + dir.z * dir.z);
    dir.x = rate * dir.x;
    dir.z = rate * dir.z;
    face.x = view.x;
    face.z = view.z;
    move.x = speed * (dir.x * face.x + dir.z * face.z);
    move.z = -speed * (dir.x * face.z - dir.z * face.x);
    if (shellShocked_TankDrive(no, move.z, move.x) != result) {
        tank->pos.x = pos.x;
        tank->pos.z = pos.z;
        tank->rot.y = rotY;
        result = shellShocked_ComRoomSideGet(target);
        ai->option.side = TANK_DIR_FRONT;
        if (result == TANK_DIR_LEFT) {
            shellShocked_TankSlide(no, -move.x, move.z);
            ai->option.side = result;
        } else if (result == TANK_DIR_RIGHT) {
            shellShocked_TankSlide(no, move.x, -move.z);
            ai->option.side = result;
        } else {
            shellShocked_TankDrive(no, move.z, move.x);
        }
    }
    HuVecCopy3F(&pos, &tank->pos);
    pos.x = tank->pos.x;
    pos.z = tank->pos.z;
    view.x = sindf(tank->rot.y);
    view.z = cosdf(tank->rot.y);
    front.x = view.x * 100.0f + pos.x;
    front.z = view.z * 100.0f + pos.z;
    switch (shellShocked_ComShotGet(no, target)) {
        case -1:
            break;
        case 0:
            shellShocked_ShellShoot(no, 0);
            ai->missNum = 0;
            ai->missTarget = -1;
            shellShocked_ComGetAway(target);
            break;
        case 1:
            shellShocked_ShellShoot(no, 1);
            if (ai->missTarget == target) {
                ai->missNum++;
            } else {
                ai->missNum = 0;
            }
            ai->missTarget = target;
            if (ai->missNum >= 4) {
                result = rand8() & 0x11;
                time = shellShocked_ShellRandom() * 20.0f + 20.0f;
                if (result != 0) {
                    shellShocked_ComOrderKeepRange(no, target, 500.0f, 1000.0f, time);
                } else {
                    shellShocked_ComOrderAway(no, target, time);
                }
                ai->missNum = 0;
                return;
            }
            break;
    }
    goal.x = shellShocked_Tanks[target].pos.x - pos.x;
    goal.z = shellShocked_Tanks[target].pos.z - pos.z;
    work = kmc_sqrtf(goal.x * goal.x + goal.z * goal.z);
    if (work < ai->place.range) {
        shellShocked_ComOrderKeepRange(no, target, 500.0f, 1000.0f, 40);
        return;
    }
    ai->timer++;
    if (ai->timer > ai->time) {
        shellShocked_ComOrderChaseAny(no);
    }
}

/* AI_KEEP_RANGE: stays at a distance from a tank and fires */
void shellShocked_ComKeepRange(s32 no) {
    // Unused in the game: written but never read. The ROM still has the stores.
    TankAi order;
    Vec pos;
    Vec view;
    // Unused in the game: written but never read. The ROM still has the stores.
    Vec front;
    Vec goal;
    Vec diff;
    Vec toTarget;
    Vec dir;
    Vec face;
    Vec move;
    Tank *tank;
    TankAi *ai;
    f32 speed;
    f32 rotY;
    f32 minDist;
    f32 dist;
    f32 rate;
    s32 target;
    s32 result;
    s32 time;
    s32 i;

    order.mode = 17;
    tank = &shellShocked_Tanks[no];
    ai = shellShocked_ComGet(no);
    speed = shellShocked_ComSpeedRate[tank->level] * 70.0f;
    shellShocked_TankObjGet(2);
    HuVecCopy3F(&pos, &tank->pos);
    rotY = tank->rot.y;
    view.x = sindf(rotY);
    view.z = cosdf(rotY);
    front.x = view.x * 100.0f + pos.x;
    front.z = view.z * 100.0f + pos.z;
    target = ai->target;
    if (target == -1) {
        shellShocked_ComOrderChaseAny(no);
        return;
    }
    if (shellShocked_TankOutCheck(target) != 0) {
        shellShocked_ComOrderChaseAny(no);
        return;
    }
    toTarget.x = shellShocked_Tanks[target].pos.x - pos.x;
    toTarget.z = shellShocked_Tanks[target].pos.z - pos.z;
    minDist = toTarget.x * toTarget.x + toTarget.z * toTarget.z;
    for (i = 0; i < TANK_MAX; i++) {
        if (i == no) {
            continue;
        }
        if (i == target || shellShocked_TankOutCheck(i) != 0) {
            continue;
        }
        goal.x = shellShocked_Tanks[i].pos.x;
        goal.z = shellShocked_Tanks[i].pos.z;
        diff.x = goal.x - pos.x;
        diff.z = goal.z - pos.z;
        if (diff.x * toTarget.x + diff.z * toTarget.z > 0.7f) {
            dist = diff.x * diff.x + diff.z * diff.z;
            if (dist < minDist) {
                target = i;
                minDist = dist;
            }
        }
    }
    if (shellShocked_TeamGameCheck() && shellShocked_ShellRandom() * 100.0f < 90.0f) {
        target = 0;
    }
    goal.x = shellShocked_Tanks[target].pos.x;
    goal.z = shellShocked_Tanks[target].pos.z;
    diff.x = goal.x - pos.x;
    diff.z = goal.z - pos.z;
    dir.x = diff.x;
    dir.z = diff.z;
    rate = 1.0f / kmc_sqrtf(dir.x * dir.x + dir.z * dir.z);
    dir.x = rate * dir.x;
    dir.z = rate * dir.z;
    face.x = view.x;
    face.z = view.z;
    move.x = speed * (dir.x * face.x + dir.z * face.z);
    move.z = -speed * (dir.x * face.z - dir.z * face.x);
    dist = kmc_sqrtf(diff.x * diff.x + diff.z * diff.z);
    if (dist > ai->place.range) {
        shellShocked_ComOrderChase(no, target, 500.0f, 20);
        return;
    }
    if (dist < ai->option.minRange) {
        shellShocked_TankSlide(no, -move.z, -move.x);
    } else {
        tank->rot.y = shellShocked_ComAim(no, target);
    }
    HuVecCopy3F(&pos, &tank->pos);
    pos.x = tank->pos.x;
    pos.z = tank->pos.z;
    view.x = sindf(tank->rot.y);
    view.z = cosdf(tank->rot.y);
    front.x = view.x * 100.0f + pos.x;
    front.z = view.z * 100.0f + pos.z;
    switch (shellShocked_ComShotGet(no, target)) {
        case -1:
            break;
        case 0:
            shellShocked_ShellShoot(no, 0);
            ai->missNum = 0;
            ai->missTarget = -1;
            if (shellShocked_ShellRandom() * 16.0f > 1.0f) {
                shellShocked_ComGetAway(target);
            }
            break;
        case 1:
            if (shellShocked_ShellRandom() * 16.0f == 0.0f) {
                shellShocked_ComGetAway(target);
            }
            shellShocked_ShellShoot(no, 1);
            if (ai->missTarget == target) {
                ai->missNum++;
            } else {
                ai->missNum = 0;
            }
            ai->missTarget = target;
            if (ai->missNum >= 4) {
                result = rand8() & 0x11;
                time = shellShocked_ShellRandom() * 20.0f + 20.0f;
                if (result != 0) {
                    shellShocked_ComOrderKeepRange(no, target, 500.0f, 1000.0f, time);
                } else {
                    shellShocked_ComOrderAway(no, target, time);
                }
                ai->missNum = 0;
                return;
            }
            break;
    }
    ai->timer++;
    if (ai->timer > ai->time) {
        shellShocked_ComOrderChaseAny(no);
    }
}

/* one step of a computer player */
void shellShocked_ComMain(s32 no) {
    TankAi *ai = shellShocked_ComGet(no);

    shellShocked_ComStuckCheck(no);
    switch (ai->mode) {
        case AI_WAIT:
            shellShocked_ComWait(no);
            break;
        case AI_DODGE:
            shellShocked_ComDodge(no);
            break;
        case AI_MOVE:
            shellShocked_ComMove(no);
            break;
        case AI_AWAY:
            shellShocked_ComAway(no);
            break;
        case AI_CHASE:
            shellShocked_ComChase(no);
            break;
        case AI_KEEP_RANGE:
            shellShocked_ComKeepRange(no);
            break;
        case AI_NONE:
            break;
        case AI_SEARCH:
        default:
            shellShocked_ComSearch(no);
            break;
    }
}

/* looks whether a computer player is stuck, and then sends it to another place */
s32 shellShocked_ComStuckCheck(s32 no) {
    f32 x;
    f32 z;
    TankAi *ai = shellShocked_ComGet(no);
    s32 gridX;
    s32 gridZ;
    s32 time;
    f32 angle;
    f32 dist;

    shellShocked_GridPosGet(shellShocked_Tanks[no].pos.x, shellShocked_Tanks[no].pos.z, &x, &z);
    gridX = x;
    gridZ = z;
    if (ai->gridX == gridX && ai->gridZ == gridZ) {
        ai->stillTime++;
    } else {
        ai->gridX = gridX;
        ai->gridZ = gridZ;
    }
    if (ai->stillTime > shellShocked_ShellRandom() * 120.0f + 180.0f) {
        angle = shellShocked_ShellRandom() * 360.0f;
        dist = (shellShocked_ShellRandom() * 10.0f + 5.0f) * 10.0f;
        time = shellShocked_ShellRandom() * 20.0f + 10.0f;
        x = shellShocked_Tanks[no].pos.x + dist * sindf(angle);
        z = shellShocked_Tanks[no].pos.z + dist * cosdf(angle);
        shellShocked_ComOrderMove(no, x, z, time);
        ai->stillTime = 0;
    }
    if (ai->mode == 0) {
        ai->mode = AI_WAIT;
    }
    return 0;
}

/* turns a tank a bit towards another one */
f32 shellShocked_ComAim(s32 no, s32 targetNo) {
    Vec side;
    Vec diff;
    // Unused in the game: written but never read. The ROM still has the stores.
    Vec front;
    Tank *tank;
    Tank *target;
    f32 sinA;
    f32 cosA;
    f32 cross;
    f32 dot;
    f32 len;
    f32 rotY;
    f32 range;
    f32 speed;
    f32 rate;

    if (no == targetNo) {
        return shellShocked_Tanks[no].rot.y;
    }
    tank = &shellShocked_Tanks[no];
    target = &shellShocked_Tanks[targetNo];
    diff.x = target->pos.x - tank->pos.x;
    diff.z = target->pos.z - tank->pos.z;
    side.x = diff.z;
    side.z = -diff.x;
    sinA = sindf(tank->rot.y);
    cosA = cosdf(tank->rot.y);
    cross = cosA * side.z + sinA * side.x;
    dot = cosA * diff.z + sinA * diff.x;
    len = side.x * side.x + side.z * side.z;
    rotY = tank->rot.y;
    range = shellShocked_ComAimRange[0][shellShocked_Tanks[no].level];
    if (dot * dot < len * range * range) {
        speed = shellShocked_ComAimRange[1][shellShocked_Tanks[no].level];
        if (cross < 0.0f) {
            rotY += speed;
            if (rotY > 360.0f) {
                rotY -= 360.0f;
            }
        } else {
            rotY -= speed;
            if (rotY < 0.0f) {
                rotY += 360.0f;
            }
        }
    } else {
        speed = shellShocked_ComAimSpeed[shellShocked_Tanks[no].level];
        rate = 1.0f - kmc_sqrtf(dot * dot / len);
        if (cross < 0.0f) {
            rotY += speed * rate;
        } else {
            rotY += -speed * rate;
        }
    }
    front.x = sindf(tank->rot.y) * 100.0f + tank->pos.x;
    front.z = cosdf(tank->rot.y) * 100.0f + tank->pos.z;
    if (shellShocked_TankHitCheck(no, &tank->pos, rotY) != 0) {
        return tank->rot.y;
    }
    return rotY;
}

/* how to fire at a tank: -1 not at all, 0 straight, 1 in a high curve */
s32 shellShocked_ComShotGet(s32 no, s32 targetNo) {
    Vec side;
    Vec diff;
    Vec wall;
    Vec view;
    // Unused in the game: written but never read. The ROM still has the stores.
    Vec right;
    Tank *tank;
    Tank *target;
    s32 result = -1;
    s32 inSight = FALSE;
    f32 sinA;
    f32 cosA;
    f32 dot;
    f32 len;
    f32 range;
    f32 cross;
    f32 dist;
    f32 shellRange;
    f32 cosMax;
    f32 wallRange;
    s32 i;

    if (no == targetNo) {
        return -1;
    }
    if (shellShocked_TeamGameCheck() && targetNo != 0) {
        return -1;
    }
    tank = &shellShocked_Tanks[no];
    target = &shellShocked_Tanks[targetNo];
    if (tank->shell[0].isActive == 1) {
        return -1;
    }
    range = shellShocked_ComShotRange[shellShocked_Tanks[no].level];
    if (shellShocked_ShellRandom() < range) {
        return -1;
    }
    diff.x = target->pos.x - tank->pos.x;
    diff.z = target->pos.z - tank->pos.z;
    side.x = diff.z;
    side.z = -diff.x;
    sinA = sindf(tank->rot.y);
    cosA = cosdf(tank->rot.y);
    // Unused in the game: never read. The ROM still loads side.x and side.z here, before they are needed.
    cross = cosA * side.z + sinA * side.x;
    dot = cosA * diff.z + sinA * diff.x;
    len = side.x * side.x + side.z * side.z;
    if (dot < 0.3f) {
        return -1;
    }
    cosMax = shellShocked_ComAimCos[shellShocked_Tanks[no].level];
    if (dot * dot > len * cosMax * cosMax) {
        result = 0;
        inSight = TRUE;
    }
    view.x = sinA;
    view.z = cosA;
    right.x = cosA;
    right.z = -sinA;
    for (i = 0; i < shellShocked_Stage->wallNum; i++) {
        Vec *wallPos = &shellShocked_Stage->wallPos[i];

        wall.z = wallPos->z - tank->pos.z;
        wall.x = wallPos->x - tank->pos.x;
        wallRange = ABS(len);
        wallRange = kmc_sqrtf(wallRange) + 100.0f;
        if (!(wall.x * wall.x + wall.z * wall.z > wallRange * wallRange)) {
            wallRange = -(view.x * wall.z - view.z * wall.x);
            wall.x = wallRange * view.x;
            wall.z = wallRange * view.z;
            wallRange = wall.x * wall.x + wall.z * wall.z;
            if (wallRange < 9604.0f) {
                result = -1;
            }
        }
    }
    if (inSight && result == -1) {
        range = shellShocked_ComHighRange[shellShocked_Tanks[no].level];
        dist = diff.x * diff.x + diff.z * diff.z;
        dist = SQRT_ABS(dist);
        shellRange = shellShocked_HighRange * 0.95f;
        if (dist - range <= shellRange && shellRange <= dist + range) {
            result = (rand8() & 3) != 0;
        }
    }
    return result;
}

// The state of a computer player.
TankAi *shellShocked_ComGet(s32 no) {
    return &shellShocked_Coms[no];
}

/* gives a computer player a new order */
void shellShocked_ComOrderSet(s32 no, s32 isLocked, TankAi *order) {
    if (isLocked == 0) {
        switch (order->mode) {
            case 2:
            case AI_SEARCH:
                shellShocked_Coms[no].mode = order->mode;
                break;
            case AI_DODGE:
                shellShocked_Coms[no].mode = AI_DODGE;
                shellShocked_Coms[no].target = order->target;
                shellShocked_Coms[no].timer = order->timer;
                shellShocked_Coms[no].chaseTime = 0;
                break;
            case AI_MOVE:
                if (shellShocked_Coms[no].mode != AI_MOVE || shellShocked_Coms[no].timer >= 5) {
                    shellShocked_Coms[no].mode = AI_MOVE;
                    shellShocked_Coms[no].timer = 0;
                    shellShocked_Coms[no].time = order->time;
                    shellShocked_Coms[no].option.isForward = order->option.isForward;
                    shellShocked_Coms[no].place.start.x = shellShocked_Tanks[no].pos.x;
                    shellShocked_Coms[no].place.start.z = shellShocked_Tanks[no].pos.z;
                    shellShocked_Coms[no].goal.x = order->goal.x;
                    shellShocked_Coms[no].goal.z = order->goal.z;
                }
                break;
            case AI_AWAY:
                shellShocked_Coms[no].mode = AI_AWAY;
                shellShocked_Coms[no].timer = 0;
                shellShocked_Coms[no].target = order->target;
                shellShocked_Coms[no].time = order->time;
                HuVecCopy3F(&shellShocked_Coms[no].place.start, &shellShocked_Tanks[no].pos);
                break;
            case AI_CHASE:
                shellShocked_Coms[no].mode = AI_CHASE;
                shellShocked_Coms[no].timer = 0;
                shellShocked_Coms[no].target = order->target;
                shellShocked_Coms[no].time = order->time;
                shellShocked_Coms[no].place.range = order->place.range;
                break;
            case AI_KEEP_RANGE:
                shellShocked_Coms[no].mode = AI_KEEP_RANGE;
                shellShocked_Coms[no].timer = 0;
                shellShocked_Coms[no].target = order->target;
                shellShocked_Coms[no].option.minRange = order->option.minRange;
                shellShocked_Coms[no].place.range = order->place.range;
                shellShocked_Coms[no].time = order->time;
                break;
        }
    }
    shellShocked_Coms[no].orderedBy = shellShocked_ComNow;
}

/* order: search */
void shellShocked_ComOrderSearch(s32 no) {
    TankAi order;

    order.mode = AI_SEARCH;
    shellShocked_ComOrderSet(no, 0, &order);
}

/* order: drive forwards to a place */
void shellShocked_ComOrderMove(s32 no, f32 x, f32 z, s32 time) {
    TankAi order;

    order.mode = AI_MOVE;
    order.timer = 0;
    order.option.isForward = TRUE;
    order.target = -1;
    order.time = time;
    HuVecCopy3F(&order.place.start, &shellShocked_Tanks[no].pos);
    HuVecCopyXYZ(&order.goal, x, 0.0f, z);
    shellShocked_ComOrderSet(no, 0, &order);
}

/* order: drive sideways to a place */
void shellShocked_ComOrderMoveSide(s32 no, f32 x, f32 z, s32 time) {
    TankAi order;

    order.mode = AI_MOVE;
    order.timer = 0;
    order.option.isForward = FALSE;
    order.target = -1;
    order.time = time;
    HuVecCopy3F(&order.place.start, &shellShocked_Tanks[no].pos);
    HuVecCopyXYZ(&order.goal, x, 0.0f, z);
    shellShocked_ComOrderSet(no, 0, &order);
}

/* lets a computer player get out of the way of the current tank */
void shellShocked_ComGetAway(s32 no) {
    // Unused in the game: written but never read. The ROM still has the stores.
    TankAi order;
    Vec pos;
    Vec enemyPos;
    Vec diff;
    Vec side;
    f32 rate;
    s32 enemy;
    s32 time;

    if (shellShocked_ComNow == shellShocked_Coms[no].orderedBy && shellShocked_ShellRandom() * 100.0f > 95.0f) {
        return;
    }
    if (shellShocked_TeamGameCheck() && shellShocked_ShellRandom() * 100.0f > 97.0f) {
        return;
    }
    enemy = shellShocked_ComNow;
    if (shellShocked_ComLookAt(no, enemy, 5.0f, 1) == TANK_DIR_FRONT && shellShocked_ShellRandom() * 100.0f > 95.0f) {
        shellShocked_ComOrderKeepRange(no, enemy, 500.0f, 1000.0f, shellShocked_ShellRandom() * 20.0f + 10.0f);
        return;
    }
    order.mode = AI_MOVE;
    order.timer = 0;
    order.option.isForward = TRUE;
    order.target = -1;
    order.time = 40;
    HuVecCopy3F(&pos, &shellShocked_Tanks[no].pos);
    HuVecCopy3F(&enemyPos, &shellShocked_Tanks[shellShocked_ComNow].pos);
    HuVecSubtract(&diff, &enemyPos, &pos);
    side.x = diff.z;
    side.z = -diff.x;
    rate = 1000.0f / kmc_sqrtf(side.x * side.x + side.z * side.z);
    time = shellShocked_ShellRandom() * 25.0f + 25.0f;
    switch (shellShocked_ComRoomSideGet(no)) {
        case TANK_DIR_RIGHT:
            shellShocked_ComOrderMoveSide(no, rate * side.x, rate * side.z, time);
            break;
        case TANK_DIR_LEFT:
            shellShocked_ComOrderMoveSide(no, -side.x * rate, -side.z * rate, time);
            break;
        default:
            shellShocked_ComOrderMoveSide(no, -diff.x * rate, -diff.z * rate, time);
            break;
    }
}

/* order: dodge */
void shellShocked_ComOrderDodge(s32 no, s32 target, s32 time) {
    TankAi order;
    s32 level;

    order.mode = AI_DODGE;
    order.target = target;
    level = shellShocked_Tanks[target].level;
    if (time <= 0) {
        order.timer = shellShocked_ShellRandom() * 30.0f * shellShocked_ComDodgeRate[level] + 20.0f;
    } else {
        order.timer = time;
    }
    order.option.isForward = FALSE;
    shellShocked_ComOrderSet(no, 0, &order);
}

/* order: drive away */
void shellShocked_ComOrderAway(s32 no, s32 target, s32 time) {
    TankAi order;

    order.mode = AI_AWAY;
    order.target = target;
    order.timer = time;
    if (time <= 0) {
        order.time = shellShocked_ShellRandom() * 30.0f + 20.0f;
    } else {
        order.time = time;
    }
    shellShocked_ComOrderSet(no, 0, &order);
}

/* order: chase */
void shellShocked_ComOrderChase(s32 no, s32 target, f32 range, s32 time) {
    TankAi order;

    order.mode = AI_CHASE;
    order.target = target;
    order.option.side = TANK_DIR_FRONT;
    order.place.range = range;
    order.timer = 0;
    if (time <= 0) {
        order.time = shellShocked_ShellRandom() * 30.0f + 20.0f;
    } else {
        order.time = time;
    }
    shellShocked_ComOrderSet(no, 0, &order);
}

/* order: keep the distance */
void shellShocked_ComOrderKeepRange(s32 no, s32 target, f32 minRange, f32 maxRange, s32 time) {
    TankAi order;

    order.mode = AI_KEEP_RANGE;
    order.timer = 0;
    order.target = target;
    order.option.minRange = minRange;
    order.place.range = maxRange;
    order.time = time;
    shellShocked_ComOrderSet(no, 0, &order);
}

/* order: chase any other tank */
void shellShocked_ComOrderChaseAny(s32 no) {
    TankAi order;
    s32 target = shellShocked_ComTargetPick(no);

    if (target == -1) {
        order.mode = AI_NONE;
        shellShocked_ComOrderSet(no, 0, &order);
    } else {
        shellShocked_ComOrderChase(no, target, 500.0f, shellShocked_ShellRandom() * 80.0f + 80.0f);
    }
}

/* warns the computer players that are close to a tank or in front of it */
void shellShocked_ComWarn(s32 no) {
    Vec diff;
    s32 i;

    if (shellShocked_TeamGameCheck() && shellShocked_ShellRandom() * 100.0f > 95.0f) {
        return;
    }
    for (i = 0; i < TANK_MAX; i++) {
        if (i != no && shellShocked_TankOutCheck(i) == 0) {
            HuVecSubtract(&diff, &shellShocked_Tanks[i].pos, &shellShocked_Tanks[no].pos);
            if (diff.x * diff.x + diff.z * diff.z < 122500.0f) {
                shellShocked_ComOrderSearch(i);
                return;
            }
        }
    }
    if (shellShocked_Tanks[no].shell[0].state == SHELL_READY || shellShocked_Tanks[no].shell[0].state == SHELL_AIM) {
        for (i = 0; i < TANK_MAX; i++) {
            if (i == no || shellShocked_TankOutCheck(i) != 0) {
                continue;
            }
            if (shellShocked_ComLookAt(no, i, 5.0f, 1) == TANK_DIR_FRONT) {
                if (shellShocked_TankLifeGet(no) == 1) {
                    if (shellShocked_TankLifeGet(i) >= 2) {
                        if (shellShocked_ShellRandom() * 100.0f > 10.0f) {
                            continue;
                        }
                    } else {
                        if (shellShocked_ShellRandom() * 100.0f > 20.0f) {
                            continue;
                        }
                    }
                }
                shellShocked_ComGetAway(i);
            }
        }
    }
}

/* drives a step forwards to a place */
s32 shellShocked_ComStepForward(s32 no, s32 x, s32 z) {
    Vec pos;
    Vec goal;
    Vec diff;
    Vec dir;
    Vec view;
    Tank *tank = &shellShocked_Tanks[no];
    f32 speed = shellShocked_ComSpeedRate[tank->level] * 70.0f;
    f32 rate;

    HuVecCopy3F(&pos, &tank->pos);
    HuVecCopyXYZ(&goal, x, 0.0f, z);
    diff.x = goal.x - pos.x;
    diff.z = goal.z - pos.z;
    rate = 1.0f / kmc_sqrtf(diff.x * diff.x + diff.z * diff.z);
    dir.x = rate * diff.x;
    dir.z = rate * diff.z;
    view.x = sindf(tank->rot.y);
    view.z = cosdf(tank->rot.y);
    diff.x = speed * (dir.x * view.x + dir.z * view.z);
    diff.z = -speed * (dir.x * view.z - dir.z * view.x);
    return shellShocked_TankDrive(no, diff.z, diff.x);
}

/* drives a step sideways to a place */
s32 shellShocked_ComStepSide(s32 no, s32 x, s32 z) {
    Vec pos;
    Vec goal;
    Vec diff;
    Vec dir;
    Vec view;
    Tank *tank = &shellShocked_Tanks[no];
    f32 speed = shellShocked_ComSpeedRate[tank->level] * 70.0f;
    f32 rate;

    HuVecCopy3F(&pos, &tank->pos);
    HuVecCopyXYZ(&goal, x, 0.0f, z);
    diff.x = goal.x - pos.x;
    diff.z = goal.z - pos.z;
    rate = 1.0f / kmc_sqrtf(diff.x * diff.x + diff.z * diff.z);
    dir.x = rate * diff.x;
    dir.z = rate * diff.z;
    view.x = sindf(tank->rot.y);
    view.z = cosdf(tank->rot.y);
    diff.x = speed * (dir.x * view.x + dir.z * view.z);
    diff.z = -speed * (dir.x * view.z - dir.z * view.x);
    return shellShocked_TankSlide(no, diff.z, diff.x);
}

/* picks another tank that is still in the game */
s32 shellShocked_ComTargetPick(s32 no) {
    s32 i;
    s32 num;
    s32 pick;

    for (i = 0, num = 0; i < TANK_MAX; i++) {
        if (no != i) {
            num += (shellShocked_TankOutCheck(i) == 0);
        }
    }
    pick = num * shellShocked_ShellRandom();
    num = 0;
    for (i = 0; i < TANK_MAX; i++) {
        if (no != i && shellShocked_TankOutCheck(i) == 0) {
            if (num == pick) {
                break;
            }
            num++;
        }
    }
    if (shellShocked_TeamGameCheck()) {
        return 0;
    }
    return (i == TANK_MAX) ? -1 : i;
}

/* finds the closest tank and the square of its distance */
f32 shellShocked_ComNearestGet(s32 no, s32 *target) {
    Tank *tank = &shellShocked_Tanks[no];
    f32 best;
    f32 dist;
    Vec diff;
    s32 i;

    *target = -1;
    best = FLT_MAX;
    for (i = 0; i < TANK_MAX; i++) {
        if (i != no && shellShocked_TankOutCheck(i) == 0) {
            Tank *enemy = &shellShocked_Tanks[i];

            diff.x = enemy->pos.x - tank->pos.x;
            diff.z = enemy->pos.z - tank->pos.z;
            dist = diff.x * diff.x + diff.z * diff.z;
            // Never true, because best starts with the largest number: the original finds no target here.
            if (dist > best) {
                best = dist;
                *target = i;
            }
        }
    }
    if (shellShocked_TeamGameCheck()) {
        Tank *enemy = &shellShocked_Tanks[0];

        *target = 0;
        diff.x = enemy->pos.x - tank->pos.x;
        diff.z = enemy->pos.z - tank->pos.z;
        best = diff.x * diff.x + diff.z * diff.z;
    }
    return best;
}

/* on which side of a tank there is more room */
s32 shellShocked_ComRoomSideGet(s32 no) {
    Vec side;
    Vec diff;
    Vec goal;
    Vec *pos = &shellShocked_Tanks[no].pos;
    s32 wallNum;
    s32 i;
    f32 left;
    f32 right;
    f32 dist;
    f32 dot;

    side.x = shellShocked_Tanks[shellShocked_ComNow].pos.x - pos->x;
    side.z = -(shellShocked_Tanks[shellShocked_ComNow].pos.z - pos->z);
    wallNum = shellShocked_Stage->wallNum;
    right = left = FLT_MAX;
    for (i = 0; i < wallNum; i++) {
        Vec *wallPos = &shellShocked_Stage->wallPos[i];

        diff.x = wallPos->x - pos->x;
        diff.z = wallPos->z - pos->z;
        dist = kmc_sqrtf(diff.x * diff.x + diff.z * diff.z);
        dot = diff.x * side.z + diff.z * side.x;
        if (dot < 0.0f) {
            if (dist < right) {
                right = dist;
            }
        } else {
            if (dist < left) {
                left = dist;
            }
        }
    }
    if (!shellShocked_TeamGameCheck()) {
        for (i = 0; i < TANK_MAX; i++) {
            if (i != no && shellShocked_TankOutCheck(i) == 0) {
                HuVecSubtract(&diff, &shellShocked_Tanks[i].pos, pos);
                dist = kmc_sqrtf(diff.x * diff.x + diff.z * diff.z);
                dot = diff.x * side.z + diff.z * side.x;
                if (dot < 0.0f) {
                    if (dist < right) {
                        right = dist;
                    }
                } else {
                    if (dist < left) {
                        left = dist;
                    }
                }
            }
        }
    } else if (i != 0 && shellShocked_TankOutCheck(0) == 0) {
        HuVecSubtract(&diff, &shellShocked_Tanks[0].pos, pos);
        dist = kmc_sqrtf(diff.x * diff.x + diff.z * diff.z);
        dot = diff.x * side.z + diff.z * side.x;
        if (dot < 0.0f) {
            if (dist < right) {
                right = dist;
            }
        } else {
            if (dist < left) {
                left = dist;
            }
        }
    }
    dot = 1.0f / kmc_sqrtf(side.x * side.x + side.z * side.z);
    if (right < left) {
        goal.x = right * side.x * dot + pos->x;
        goal.z = right * side.z * dot + pos->z;
        if (goal.x < -760.0f || goal.x > 760.0f || goal.z < -760.0f || goal.z > 760.0f) {
            left = right * 0.5f;
        }
    } else {
        goal.x = -right * side.x * dot + pos->x;
        goal.z = -right * side.z * dot + pos->z;
        if (goal.x < -760.0f || goal.x > 760.0f || goal.z < -760.0f || goal.z > 760.0f) {
            right = left * 0.5f;
        }
    }
    dist = (right < left) ? left : right;
    if (dist < 100.0f) {
        return TANK_DIR_BACK;
    }
    return (left < right) ? TANK_DIR_LEFT : TANK_DIR_RIGHT;
}

/* where another tank is, seen from a tank */
s32 shellShocked_ComLookAt(s32 no, s32 targetNo, f32 angle, s32 checkWall) {
    Vec pos;
    Vec targetPos;
    Vec wall;
    Vec view;
    Vec diff;
    Vec wallDiff;
    Vec side;
    f32 range;
    f32 dot;
    f32 len;
    s32 i;

    range = cosdf(angle);
    HuVecCopy3F(&pos, &shellShocked_Tanks[no].pos);
    HuVecCopy3F(&targetPos, &shellShocked_Tanks[targetNo].pos);
    HuVecSubtract(&diff, &targetPos, &pos);
    view.x = sindf(shellShocked_Tanks[no].rot.y);
    view.z = cosdf(shellShocked_Tanks[no].rot.y);
    dot = view.x * diff.x + view.z * diff.z;
    if (dot < 0.0f) {
        return TANK_DIR_BACK;
    }
    if (dot * dot < (diff.x * diff.x + diff.z * diff.z) * range * range) {
        dot = view.z * diff.x - view.x * diff.z;
        if (dot > 0.0f) {
            return TANK_DIR_RIGHT;
        }
        return TANK_DIR_LEFT;
    }
    if (checkWall) {
        len = diff.x * diff.x + diff.z * diff.z;
        side.x = view.z;
        side.z = -view.x;
        for (i = 0; i < shellShocked_Stage->wallNum; i++) {
            wall.x = shellShocked_Stage->wallPos[i].x;
            wall.z = shellShocked_Stage->wallPos[i].z;
            wallDiff.x = wall.x - pos.x;
            wallDiff.z = wall.z - pos.z;
            if (wallDiff.x * view.x + wallDiff.z * view.z <= 0.0f) {
                continue;
            }
            dot = wallDiff.x * wallDiff.x + wallDiff.z * wallDiff.z;
            if (dot > len) {
                continue;
            }
            dot = wallDiff.x * side.x + wallDiff.z * side.z;
            if (dot * dot < 10000.0f) {
                return TANK_DIR_WALL;
            }
        }
    }
    return TANK_DIR_FRONT;
}

/* the square of the field that a place is in */
s32 shellShocked_GridPosGet(f32 x, f32 z, f32 *gridX, f32 *gridZ) {
    *gridX = (x + 800.0f) * 0.0125f;
    *gridZ = (z + 800.0f) * 0.0125f;
    if (*gridX >= 0.0f && *gridX < 20.0f && *gridZ >= 0.0f && *gridZ < 20.0f) {
        return 0;
    }
    return 1;
}
