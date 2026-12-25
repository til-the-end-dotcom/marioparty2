/*
 * Actions of a minigame player: jump, punch, attacks in the air, ground pound, throwing, swinging an
 * item, being hit, and the shadow. MgPlayerMain in 1060.c calls them.
 */
#include "common.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "libfuncs.h"
#include "game/mgplayer_defs.h"

void MgPlayerJump(omObjData *obj, MgPlayerData *work);
void MgPlayerPunch(omObjData *obj, MgPlayerData *work);

// A button on the ground: jump. While carrying an item that can be swung (MG_ITEM_WEAPON), swings it down instead.
void MgPlayerButtonA(omObjData *obj, MgPlayerData *work) {
    if (work->stateFlags & MG_PLAYER_WEAPON) {
        if (work->velY == VEL_Y_GROUNDED && (work->cb.f.buttonA == NULL || work->cb.f.buttonA(obj) != 1)) {
            MgPlayerMotionSet(obj, MG_MOTION_SWING_DOWN);
        }
    } else {
        MgPlayerJump(obj, work);
    }
}

// B button on the ground: punch. While carrying an item that can be swung (MG_ITEM_WEAPON), swings it round instead.
void MgPlayerButtonB(omObjData *obj, MgPlayerData *work) {
    if (work->stateFlags & MG_PLAYER_WEAPON) {
        if (work->velY == VEL_Y_GROUNDED && (work->cb.f.buttonB == NULL || work->cb.f.buttonB(obj) != 1)) {
            MgPlayerMotionSet(obj, MG_MOTION_SWING_ROUND);
        }
    } else {
        MgPlayerPunch(obj, work);
    }
}

// Starts a jump.
void MgPlayerJump(omObjData *obj, MgPlayerData *work) {
    if (work->cb.f.jump == NULL || work->cb.f.jump(obj) != 1) {
        if (work->duckScale == 1.0f && MgPlayerMotionSet(obj, MG_MOTION_JUMP) == 1) {
            work->velY = -MgJumpSpeed;
            work->stateFlags &= ~MG_PLAYER_POUNDED;
            MgPlayerSePlay2(work, MG_SE_JUMP);
        }
    }
}

// Landing from a jump: stands still or goes on walking, depending on the stick.
void MgPlayerStickAction(omObjData *obj, MgPlayerData *work, MgObjWork *floor, s16 stickX, s16 stickY) {
    if (work->cb.f.stickAction != NULL && work->cb.f.stickAction(obj, floor) == 1) {
        return;
    }
    if (abs(stickX) < 8 && abs(stickY) < 8) {
        work->speed = MgSpeedStop;
        MgPlayerMotionSet(obj, MG_MOTION_LAND);
        MgPlayerSePlay2(work, MG_SE_LAND);
        MgStickSmoothReset(obj);
    } else {
        MgPlayerMotionSet(obj, MG_MOTION_WALK);
        work->speed = MgSpeedRun;
        MgPlayerSePlay2(work, MG_SE_RUN);
    }
}

// Z button in the air: ground pound. A player holding something lets go of it.
void MgPlayerHipDrop(omObjData *obj, MgPlayerData *work) {
    s32 r = MgPlayerMotionSet(obj, MG_MOTION_HIPDROP);

    if (r == 1 && (work->cb.f.hipDrop == NULL || work->cb.f.hipDrop(obj) != 1)) {
        work->speed = MgSpeedStop;
        work->velY = -MgJumpSpeed * 0.1f;
        if (work->stateFlags & MG_PLAYER_HOLD) {
            MgPlayerThrow(obj, MgSpeedSlow * 0.6f);
        }
        MgPlayerSePlay2(work, MG_SE_HIPDROP);
    }
}

// Landing from a ground pound: a small bounce, two effects and rumble.
void MgPlayerStomped(omObjData *obj, MgPlayerData *work, MgObjWork *floor, f32 x, f32 y, f32 z) {
    if (work->cb.f.stomped == NULL || work->cb.f.stomped(obj, floor) != 1) {
        work->velY = -MgJumpSpeed * 0.6f;
        MgPlayerEffectPlay(obj, MG_EFFECT_POUND, x, y, z, 0, 0);
        MgPlayerEffectPlay(obj, MG_EFFECT_LAND, x, y, z, 0, 0);
        work->stateFlags |= MG_PLAYER_POUNDED;
        MgPlayerSePlay2(work, MG_SE_HIPDROP_LAND);
        omVibrate(work->playerNo, 10, 0, 10);
    }
}

// Ends a ground pound after its bounce.
void MgPlayerLand(omObjData *obj, MgPlayerData *work, MgObjWork *floor, f32 x, f32 y, f32 z) {
    if (work->cb.f.land == NULL || work->cb.f.land(obj, floor) != 1) {
        MgPlayerMotionSet(obj, MG_MOTION_HIPDROP_END);
        MgPlayerEffectPlay(obj, MG_EFFECT_LAND, x, y, z, 0, 0);
        work->stateFlags &= ~MG_PLAYER_POUNDED;
    }
}

// B button in the air: the jumping attack, or a throw when holding.
void MgPlayerAirAttack(omObjData *obj, MgPlayerData *work) {
    if (work->cb.f.airAttack == NULL || work->cb.f.airAttack(obj) != 1) {
        if (work->stateFlags & MG_PLAYER_HOLD) {
            if (MgPlayerMotionSet(obj, MG_MOTION_THROW) == 1) {
                work->velY = -MgJumpSpeed * 0.4f;
                MgPlayerGrabEnd(obj);
                MgPlayerSePlay2(work, MG_SE_THROW);
            }
        } else if (MgPlayerMotionSet(obj, MG_MOTION_AIR_ATTACK) == 1) {
            work->velY = -MgJumpSpeed * 0.4f;
            MgPlayerSePlay2(work, MG_SE_AIR_ATTACK);
        }
    }
}

// Punch hit check, unless the minigame replaces it.
void MgPlayerPunchHitCall(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *work = obj->data;

    if (work->cb.f.punchHit == NULL || work->cb.f.punchHit(obj, x, y, z) != 1) {
        MgPlayerPunchHitCheck(obj, x, y, z);
    }
}

// The punch on the ground, or a throw when holding.
void MgPlayerPunch(omObjData *obj, MgPlayerData *work) {
    if (work->cb.f.punch == NULL || work->cb.f.punch(obj) != 1) {
        if (work->stateFlags & MG_PLAYER_HOLD) {
            if (MgPlayerMotionSet(obj, MG_MOTION_THROW) == 1) {
                MgPlayerGrabEnd(obj);
                MgPlayerSePlay2(work, MG_SE_THROW);
            }
        } else if (MgPlayerMotionSet(obj, MG_MOTION_PUNCH) == 1) {
            MgPlayerSePlay2(work, MG_SE_PUNCH);
        }
    }
}

// During the throwing motion lets go of what is held, during the punch checks for hits.
void MgPlayerActionUpdateCall(omObjData *obj, s32 flags, f32 x, f32 y, f32 z) {
    MgPlayerData *work = obj->data;

    if (work->cb.f.actionUpdate == NULL || work->cb.f.actionUpdate(obj, flags) != 1) {
        if (flags & MG_STATE_THROW) {
            MgPlayerHitDownUpdate(obj);
        } else {
            MgPlayerPunchHitCheck(obj, x, y, z);
        }
    }
}

// Swinging the item down: from frames 30 to 50, squashes players in front.
void MgPlayerSwingDownUpdate(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *work = obj->data;
    MgPlayerData *otherWork;
    omObjData *other;
    f32 frame;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    if (work->cb.f.swingDown == NULL || work->cb.f.swingDown(obj, &x, &y, &z) != 1) {
        Hu3DMotionOverlayClear(obj->model[0]);
        frame = Hu3DMotionShiftTimeGet(obj->model[0]);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(obj->model[0]);
        }
        if (frame >= 30.0f && frame <= 50.0f) {
            x += sindf(work->angle) * (work->swingReach + work->radius);
            z += cosdf(work->angle) * (work->swingReach + work->radius);
            for (i = 0; i < MgPlayerNum; i++) {
                other = MgPlayerObjs[i];
                otherWork = other->data;
                if (work != otherWork) {
                    dx = other->trans.x - x;
                    dy = other->trans.y - y;
                    dz = other->trans.z - z;
                    if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < otherWork->radius + work->swingRadius) {
                        MgPlayerSquashStart(other, 1);
                        MgPlayerMotionSet(other, MG_MOTION_IDLE);
                        MgPlayerEffectPlay(obj, MG_EFFECT_POUND, x, y, z, 0.0f, 0.0f);
                    }
                }
            }
        }
    }
}

// Swinging the item round: from frames 10 to 25 it sweeps from one side to the other and leaves players it reaches dizzy.
void MgPlayerSwingRoundUpdate(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *work = obj->data;
    MgPlayerData *otherWork;
    omObjData *other;
    f32 frame;
    f32 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    if (work->cb.f.swingRound == NULL || work->cb.f.swingRound(obj, &x, &y, &z) != 1) {
        Hu3DMotionOverlayClear(obj->model[0]);
        frame = Hu3DMotionShiftTimeGet(obj->model[0]);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(obj->model[0]);
        }
        if (frame >= 10.0f && frame <= 25.0f) {
            angle = work->angle - 90.0f + (frame - 10.0f) * 12.0f;
            x += sindf(angle) * (work->swingReach + work->radius);
            z += cosdf(angle) * (work->swingReach + work->radius);
            for (i = 0; i < MgPlayerNum; i++) {
                other = MgPlayerObjs[i];
                otherWork = other->data;
                if (work != otherWork) {
                    dx = other->trans.x - x;
                    dy = other->trans.y - y;
                    dz = other->trans.z - z;
                    if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < otherWork->radius + work->swingRadius) {
                        MgPlayerMotionSet(other, MG_MOTION_DIZZY);
                        otherWork->speed = MgSpeedMax * 2.0f;
                        otherWork->angle = HuAngleWrap(atan2df(dx, dz) + 90.0f);
                        otherWork->spinTime = 90;
                    }
                }
            }
        }
    }
}

// Whether obj's punch may hit; the minigame's function can say no.
s32 MgPlayerCanHitCheck(omObjData *obj, omObjData *other) {
    MgPlayerData *work = obj->data;

    if (work->cb.f.canHitCheck != NULL && work->cb.f.canHitCheck(obj, other) == 1) {
        return 0;
    }
    return 1;
}

// What happens when one player's attack touches another.
void MgPlayerHit(omObjData *obj, omObjData *other, f32 dx, f32 dz, u16 otherNo) {
    MgPlayerData *work = obj->data;
    MgPlayerData *otherWork = other->data;
    f32 dot;

    if (work->cb.f.hit == NULL || work->cb.f.hit(obj, other, dx, dz) != 1) {
        if (!(otherWork->stateFlags & MG_PLAYER_STEADY)) {
            dot = sindf(otherWork->angle);
            dot = MgDirDot(dot, cosdf(otherWork->angle), dx, dz);
            if (otherWork->stateFlags & MG_PLAYER_HOLD) {
                MgPlayerThrow(other, MgSpeedWalk);
            }
            if (dot < 0.0f) {
                MgPlayerMotionSet(other, MG_MOTION_HIT_FRONT);
                if (otherWork->velY == VEL_Y_GROUNDED) {
                    otherWork->speed = -MgSpeedMax;
                } else {
                    otherWork->speed = -MgSpeedMax;
                    otherWork->velY = -MgJumpSpeed * 0.6f;
                }
                otherWork->angle = HuAngleWrap(work->angle + 180.0f);
            } else {
                MgPlayerMotionSet(other, MG_MOTION_HIT_BACK);
                if (otherWork->velY == VEL_Y_GROUNDED) {
                    otherWork->speed = MgSpeedMax;
                } else {
                    otherWork->speed = MgSpeedMax;
                    otherWork->velY = -MgJumpSpeed * 0.6f;
                }
                otherWork->angle = work->angle;
            }
            MgPlayerEffectPlay(obj, MG_EFFECT_HIT, other->trans.x, other->trans.y, other->trans.z, 0.0f, atan2df(dx, dz) + 180.0f);
            MgPlayerSePlay2(work, MG_SE_HIT);
            omVibrate(work->playerNo, 2, 3, 10);
            omVibrate(otherWork->playerNo, 20, 0, 20);
        }
        work->hitObjNo = otherNo;
        otherWork->hitPlayerNo = work->playerNo;
    }
}

// Something is overhead at y: on the ground the player is squashed to fit under it, in the air they start to fall.
void MgPlayerFallStart(omObjData *obj, f32 y) {
    MgPlayerData *work = obj->data;

    if (work->cb.f.fallStart == NULL || work->cb.f.fallStart(obj, &y) != 1) {
        if (work->velY == VEL_Y_GROUNDED) {
            work->duckScale = (work->ceilingY - y) / work->height;
        } else if (work->velY < 0.0f) {
            work->velY = MgJumpSpeed * 0.1f;
        }
    }
}

// Places and scales the player's shadow.
void MgPlayerShadowUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 floorY, Vec *normal) {
    MgPlayerData *work = obj->data;
    f32 scale;

    if (work->cb.f.shadowUpdate == NULL || work->cb.f.shadowUpdate(obj, &x, &y, &z, &floorY, normal) != 1) {
        if (floorY != FLOOR_NONE) {
            if (y != floorY) {
                if (MgShadowType == 1) {
                    floorY += 2.0f;
                }
                Hu3DModelPosSet(obj->model[1], x, floorY, z);
                floorY = y - floorY;
                if (floorY > 200.0f) {
                    scale = 0.6f;
                } else {
                    scale = 1.0 - fabs(floorY) / 500.0;
                }
                Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
            } else {
                if (MgShadowType == 1) {
                    floorY += 2.0f;
                }
                Hu3DModelPosSet(obj->model[1], x, floorY, z);
            }
            Hu3DShadowConform(obj->model[1], normal);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}
