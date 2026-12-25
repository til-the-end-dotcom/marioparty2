/*
 * Board: vector helpers with angles in degrees.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/EC3B0.c.
 */
#include "common.h"
#include "types.h"
#include "game/board.h"
#include "libfuncs.h"

// Heading of a vector on the ground plane in degrees (0 is +z), or -1 if it has no length there.
f32 MBVecAngleGet(Vec *vec) {
    f32 angle;

    if (vec->x != 0.0f || vec->z != 0.0f) {
        if (vec->x == 0.0f) {
            if (0.0f < vec->z) {
                return 0.0f;
            }
            return 180.0f;
        }

        if (vec->z == 0.0f) {
            if (0.0f < vec->x) {
                return 90.0f;
            }
            return 270.0f;
        }

        angle = atan2df(vec->z, vec->x);

        if (vec->z < 0.0f) {
            angle = 90.0f - angle;
        } else {
            angle = 90.0f - angle;
            if (angle < 0.0f) {
                angle += 360.0f;
            }
        }
        return angle;
    }

    return -1.0f;
}

// Normalize a vector. A zero vector becomes (0, 0, 1).
void MBVecNormalize(Vec *vec) {
    if ((vec->x == 0.0f) && (vec->y == 0.0f) && (vec->z == 0.0f)) {
        vec->z = 1.0f;
    }

    HuVecNormalize3F(vec);
}

// Rotate a vector around the X axis by an angle in degrees.
void MBVecRotateX(Vec *vec, f32 angle) {
    Vec old;

    old.y = vec->y;
    old.z = vec->z;

    vec->y = ((cosdf(angle) * old.y) - (sindf(angle) * old.z));
    vec->z = ((cosdf(angle) * old.z) + (sindf(angle) * old.y));
}

// Rotate a vector around the Y axis by an angle in degrees.
void MBVecRotateY(Vec *vec, f32 angle) {
    Vec old;

    old.x = vec->x;
    old.z = vec->z;

    vec->x = ((cosdf(angle) * old.x) + (sindf(angle) * old.z));
    vec->z = ((cosdf(angle) * old.z) - (sindf(angle) * old.x));
}

// Rotate a vector around the Z axis by an angle in degrees.
void MBVecRotateZ(Vec *vec, f32 angle) {
    Vec old;

    old.x = vec->x;
    old.y = vec->y;

    vec->x = ((cosdf(angle) * old.x) - (sindf(angle) * old.y));
    vec->y = ((cosdf(angle) * old.y) + (sindf(angle) * old.x));
}

// Rotate a vector by an angle around an axis (the axis gets normalized).
void MBVecRotateAxis(Vec* vec, Vec* axis, f32 angle) {
    Vec origPos;

    origPos.x = vec->x;
    origPos.y = vec->y;
    origPos.z = vec->z;
    
    MBVecNormalize(axis);

    vec->x = ((axis->x * axis->x + (1.0f - axis->x * axis->x) * cosdf(angle)) * origPos.x) +
              ((axis->x * axis->y * (1.0f - cosdf(angle)) - sindf(angle) * axis->z) * origPos.y) +
              ((axis->x * axis->z * (1.0f - cosdf(angle)) + sindf(angle) * axis->y) * origPos.z);

    vec->y = ((axis->x * axis->y * (1.0f - cosdf(angle)) + sindf(angle) * axis->z) * origPos.x) +
              ((axis->y * axis->y + (1.0f - axis->y * axis->y) * cosdf(angle)) * origPos.y) +
              ((axis->y * axis->z * (1.0f -  cosdf(angle)) - sindf(angle) * axis->x) * origPos.z);
    
    vec->z = ((axis->x * axis->z * (1.0f - cosdf(angle)) - sindf(angle) * axis->y) * origPos.x) +
              ((axis->y * axis->z * (1.0f - cosdf(angle)) + sindf(angle) * axis->x) * origPos.y) +
              ((axis->z * axis->z + (1.0f - axis->z * axis->z) * cosdf(angle)) * origPos.z);
}

// Angle between two vectors, in degrees.
f32 MBVecAngleBetweenGet(Vec *a, Vec *b) {
    f32 dot = HuVecDot3F(a, b);
    f32 len = HuVecGetLength3F(a) * HuVecGetLength3F(b);
    f32 angle;

    if (len != 0.0f) {
        angle = dot / len;
        angle = kmc_acos(angle) / (M_PI / 180.0);
    } else {
        angle = 0.0f;
    }
    return angle;
}
