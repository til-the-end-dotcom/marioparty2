/*
 * Torpedo Targets: the target. It moves in a circle, up and down, along a line or stays at a rock, never twice the
 * same way in a row.
 */
#include "common.h"
#include "overlays/ovl_3A.h"
#include "libfuncs.h"


// Picks a movement that differs from the last one.
s32 torpedoTargets_TargetNextType(void) {
    s32 type;

    do {
        type = rand8() & 3;
    } while (type == torpedoTargets_TargetType);
    return type;
}

/* move the target */
void torpedoTargets_TargetMain(void) {
    s32 rock;

    switch (torpedoTargets_TargetWait) {
        case 0:
            Hu3DModelAttrChange(torpedoTargets_TargetModel, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelTPLvlSet(torpedoTargets_TargetModel, torpedoTargets_TargetAlpha);
            if (torpedoTargets_TargetAlpha == 0) {
                torpedoTargets_TargetType = torpedoTargets_TargetNextType();
                switch (torpedoTargets_TargetType) {
                    case TARGET_CIRCLE:
                        torpedoTargets_TargetAngle = rand8() * 1.40625f;
                        torpedoTargets_TargetHeight = rand8() * 3.0f;
                        torpedoTargets_TargetRadius = rand8() * 15;
                        if (torpedoTargets_TargetRadius > 3000.0f) {
                            torpedoTargets_TargetRadius = 2500.0f;
                        }
                        if (torpedoTargets_TargetRadius < 1500.0f) {
                            torpedoTargets_TargetRadius = 1500.0f;
                        }
                        torpedoTargets_TargetPos.x = sindf(torpedoTargets_TargetAngle) * torpedoTargets_TargetRadius;
                        torpedoTargets_TargetPos.y = sindf(torpedoTargets_TargetAngle) * 50.0f + torpedoTargets_TargetHeight;
                        torpedoTargets_TargetPos.z = cosdf(torpedoTargets_TargetAngle) * torpedoTargets_TargetRadius;
                        break;
                    case TARGET_VERTICAL:
                        torpedoTargets_TargetAngle = rand8() * 1.40625f;
                        torpedoTargets_TargetHeight = rand8();
                        torpedoTargets_TargetSpeedY = rand8() / 30.0f + torpedoTargets_TargetLevel;
                        if (torpedoTargets_TargetSpeedY < 5.0f) {
                            torpedoTargets_TargetSpeedY = 5.0f;
                        }
                        torpedoTargets_TargetPos.x = sindf(torpedoTargets_TargetAngle) * rand8() * 6.0f;
                        torpedoTargets_TargetPos.y = torpedoTargets_TargetHeight;
                        torpedoTargets_TargetPos.z = cosdf(torpedoTargets_TargetAngle) * rand8() * 6.0f;
                        break;
                    case TARGET_LINE:
                        torpedoTargets_TargetDir.x = rand8();
                        torpedoTargets_TargetDir.y = rand8() / 20.0f;
                        torpedoTargets_TargetDir.z = rand8();
                        torpedoTargets_TargetHeight = rand8() * 3.0f;
                        torpedoTargets_TargetAngle = rand8() * 1.40625f;
                        HuVecNormalizeCheck(&torpedoTargets_TargetDir);
                        torpedoTargets_TargetSpeed = torpedoTargets_TargetLevel + 3.0f;
                        torpedoTargets_TargetPos.x = sindf(torpedoTargets_TargetAngle) * 2000.0f;
                        torpedoTargets_TargetPos.y = torpedoTargets_TargetHeight;
                        torpedoTargets_TargetPos.z = cosdf(torpedoTargets_TargetAngle) * 2000.0f;
                        break;
                    case TARGET_ROCK:
                        rock = rand8() & 3;
                        torpedoTargets_TargetPos.x = torpedoTargets_rockPos[rock].x;
                        torpedoTargets_TargetPos.y = torpedoTargets_rockPos[rock].y + 200.0f;
                        torpedoTargets_TargetPos.z = torpedoTargets_rockPos[rock].z;
                        break;
                }
                torpedoTargets_TargetLevel += 2;
                torpedoTargets_TargetTurnSpeed += 0.025f;
            }
            torpedoTargets_TargetAlpha += 16;
            if (torpedoTargets_TargetAlpha > 255) {
                torpedoTargets_TargetAlpha = 255;
                torpedoTargets_TargetWait = 1;
            }
            break;
        case 1:
            switch (torpedoTargets_TargetType) {
                case TARGET_CIRCLE:
                    torpedoTargets_TargetCircle(1, &torpedoTargets_TargetPos);
                    torpedoTargets_TargetAngle = HuAngleWrap(torpedoTargets_TargetAngle + torpedoTargets_TargetTurnSpeed);
                    break;
                case TARGET_VERTICAL:
                    torpedoTargets_TargetVertical(1, &torpedoTargets_TargetPos);
                    break;
                case TARGET_LINE:
                    torpedoTargets_TargetLine(1, (f32 *)&torpedoTargets_TargetPos);
                    break;
                case TARGET_ROCK:
                    torpedoTargets_TargetRock(1, &torpedoTargets_TargetPos);
                    break;
            }
            break;
        default:
            Hu3DModelAttrChange(torpedoTargets_TargetModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            torpedoTargets_TargetWait++;
            torpedoTargets_TargetAlpha = 0;
            break;
    }
    Hu3DModelPosSet(torpedoTargets_TargetModel, torpedoTargets_TargetPos.x, torpedoTargets_TargetPos.y, torpedoTargets_TargetPos.z);
}

/* move the target in a circle */
void torpedoTargets_TargetCircle(s32 frames, Vec *pos) {
    f32 time = frames;

    pos->x = sindf(time * 0.1f + torpedoTargets_TargetAngle) * torpedoTargets_TargetRadius;
    pos->y = sindf(time * torpedoTargets_TargetTurnSpeed + torpedoTargets_TargetAngle) * 50.0f + torpedoTargets_TargetHeight;
    pos->z = cosdf(time * 0.1f + torpedoTargets_TargetAngle) * torpedoTargets_TargetRadius;
}

/* move the target up and down */
void torpedoTargets_TargetVertical(s32 frames, Vec *pos) {
    s32 i;

    pos->x = torpedoTargets_TargetPos.x;
    pos->z = torpedoTargets_TargetPos.z;
    for (i = 0; i < frames; i++) {
        pos->y += torpedoTargets_TargetSpeedY;
        if (pos->y > 1000.0f || pos->y < -1000.0f) {
            torpedoTargets_TargetSpeedY = -torpedoTargets_TargetSpeedY;
        }
    }
}

/* move the target along a line */
void torpedoTargets_TargetLine(s32 frames, f32 *pos) {
    s32 i;

    for (i = 0; i < frames; i++) {
        pos[0] += torpedoTargets_TargetDir.x * torpedoTargets_TargetSpeed;
        pos[1] += torpedoTargets_TargetDir.y * torpedoTargets_TargetSpeed;
        pos[2] += torpedoTargets_TargetDir.z * torpedoTargets_TargetSpeed;
        if (kmc_sqrtf(pos[0] * pos[0] + pos[2] * pos[2]) > 2500.0f) {
            torpedoTargets_TargetSpeed = -torpedoTargets_TargetSpeed;
        }
    }
}

// The target stays at its place.
void torpedoTargets_TargetRock(s32 unused, Vec *out) {
    out->x = torpedoTargets_TargetPos.x;
    out->y = torpedoTargets_TargetPos.y;
    out->z = torpedoTargets_TargetPos.z;
}

/* fade the target out */
void torpedoTargets_TargetFade(void) {
    torpedoTargets_TargetAlpha -= 16;
    if (torpedoTargets_TargetAlpha < 0) {
        torpedoTargets_TargetAlpha = 0;
    }
    Hu3DModelTPLvlSet(torpedoTargets_TargetModel, torpedoTargets_TargetAlpha);
}
