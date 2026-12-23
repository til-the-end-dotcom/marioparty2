#include "common.h"

s32 func_8001B548_1C148(Vec *origin, Vec *edge1, Vec *edge2, Vec *normal, Vec *offset, Vec *out);
f32 func_800B3500_B4100(Vec *a, Vec *b);

INCLUDE_ASM("asm/nonmatchings/1BD70", func_8001B170_1BD70);

// Finds the point of a triangle nearest to pos. Returns TRUE if it is within radius.
s32 func_8001B434_1C034(Vec *tri, Vec *pos, f32 radius, Vec *out) {
    Vec origin;
    Vec edge1;
    Vec edge2;
    Vec normal;
    Vec offset;
    Vec nearest;

    func_800B3170_B3D70(&origin, &tri[0]);
    func_800B3200_B3E00(&edge1, &tri[1], &tri[0]);
    func_800B3200_B3E00(&edge2, &tri[2], &tri[0]);
    func_800B3530_B4130(&normal, &edge1, &edge2);
    func_800B3200_B3E00(&offset, pos, &tri[0]);
    func_8001B548_1C148(&origin, &edge1, &edge2, &normal, &offset, &nearest);
    func_800B31C0_B3DC0(out, &nearest, &origin);
    if (func_800B34B0_B40B0(out, pos) > radius) {
        return FALSE;
    }
    return TRUE;
}

INCLUDE_ASM("asm/nonmatchings/1BD70", func_8001B548_1C148);

// Finds the point of a quad nearest to pos. Returns TRUE if it is within radius.
s32 func_8001B9AC_1C5AC(Vec *quad, Vec *pos, f32 radius, Vec *out) {
    Vec origin;
    Vec edge1;
    Vec edge2;
    Vec edge3;
    Vec normal;
    Vec offset;
    Vec nearest;
    Vec point1;
    Vec point2;
    f32 dist1;
    f32 dist2;

    func_800B3170_B3D70(&origin, &quad[0]);
    func_800B3200_B3E00(&edge1, &quad[1], &quad[0]);
    func_800B3200_B3E00(&edge2, &quad[2], &quad[0]);
    func_800B3200_B3E00(&edge3, &quad[3], &quad[0]);
    func_800B3530_B4130(&normal, &edge1, &edge2);
    func_800B3200_B3E00(&offset, pos, &quad[0]);
    func_8001B548_1C148(&origin, &edge1, &edge2, &normal, &offset, &nearest);
    func_800B31C0_B3DC0(&point1, &nearest, &origin);
    func_8001B548_1C148(&origin, &edge2, &edge3, &normal, &offset, &nearest);
    func_800B31C0_B3DC0(&point2, &nearest, &origin);
    dist1 = func_800B34B0_B40B0(&point1, pos);
    dist2 = func_800B34B0_B40B0(&point2, pos);
    if (dist1 < dist2) {
        func_800B3170_B3D70(out, &point1);
    } else {
        dist1 = dist2;
        func_800B3170_B3D70(out, &point2);
    }
    if (dist1 > radius) {
        return FALSE;
    }
    return TRUE;
}

// Projects vec onto axis.
void func_8001BB54_1C754(Vec *axis, Vec *vec, Vec *out) {
    f32 scale = func_800B3500_B4100(axis, vec) / func_800B3500_B4100(axis, axis);

    func_800B3240_B3E40(out, scale, axis);
}
