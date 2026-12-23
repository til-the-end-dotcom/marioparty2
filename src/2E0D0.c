#include "common.h"

typedef struct Hu3DAnim {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ void *unk10;
    /* 0x14 */ s16 *unk14;
    /* 0x18 */ s16 *unk18;
    /* 0x1C */ s16 *unk1C;
    /* 0x20 */ void *unk20;
} Hu3DAnim;

typedef struct UnkVec3s_8002048C {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} UnkVec3s_8002048C;

typedef struct UnkCam20A20 {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 range[2];
} UnkCam20A20;

#define CLAMP_S16(dst, expr)          \
    {                                 \
        s32 _v = (expr);              \
                                      \
        if (_v > 0x7FFF) {            \
            _v = 0x7FFF;              \
        } else if (_v < -0x8000) {    \
            _v = -0x8000;             \
        }                             \
        dst = _v;                     \
    }

typedef struct UnkCone20A20 {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 len;
    /* 0x14 */ f32 dist;
} UnkCone20A20;

typedef struct UnkList_800221CC {
    /* 0x00 */ void **unk00;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
} UnkList_800221CC;

extern s16 D_800DEFA0_DFBA0;
extern s16 D_800DEFA2_DFBA2;
extern s16 D_800DEFA4_DFBA4;
extern s16 *D_800DEFA8_DFBA8;
extern Hu3DAnim *D_800FD2B8_FDEB8;
extern Mtx *D_800FD83C_FE43C;
extern s16 D_800F928C_F9E8C;

void func_8002DA3C_2E63C(s16 *a, s16 *b, s16 *c, Vec *out);
f32 func_8002DB3C_2E73C(f32 x, f32 z, UnkVec3s_8002048C *a, UnkVec3s_8002048C *b);
void func_80026F00_27B00(HmfModel *);
void func_8002DF2C_2EB2C(HmfModel *model, f32 (*mf)[4]);
void func_80031FD8_32BD8(HmfData *, s16, Mtx *, Mtx *);
s32 func_8002EC00_2F800(f32 x, f32 z, UnkVec3s_8002048C *tri);

void func_8002D4D0_2E0D0(s16 count) {
    s32 i;

    D_800DEFA2_DFBA2 = 0;
    D_800FD2B8_FDEB8 = func_80027154_27D54(count * 36, 0x55F0);
    D_800DEFA0_DFBA0 = count;
    D_800DEFA8_DFBA8 = func_80027154_27D54(count * 2, 0x55F0);
    for (i = 0; i < count; i++) {
        D_800DEFA8_DFBA8[i] = i + 1;
    }
    D_800DEFA4_DFBA4 = 0;
}

s32 func_8002D580_2E180(s16 arg0) {
    return D_800FD2B8_FDEB8[arg0].unk00 == D_800FD2B8_FDEB8[arg0].unk04;
}

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002D5B4_2E1B4);

f32 func_8002D958_2E558(f32 angle) {
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002D9AC_2E5AC);

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002DA3C_2E63C);

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002DB3C_2E73C);

f32 func_8002DBA4_2E7A4(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face) {
    Vec n;
    Vec p;
    f32 nx;
    f32 ny;
    f32 nz;
    s16 *v = verts[face[1]];

    p.x = v[0];
    p.y = v[1];
    p.z = v[2];
    func_8002DA3C_2E63C(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    nx = n.x;
    ny = n.y;
    nz = n.z;
    return y + (nx * (p.x - x) + ny * (p.y - y) + nz * (p.z - z)) / ny;
}

s32 func_8002DCB4_2E8B4(f32 x, f32 z, s16 *face, UnkVec3s_8002048C *verts) {
    Vec n;
    s32 count;
    s32 i;
    s32 j;

    func_8002DA3C_2E63C((s16 *)&verts[face[1]], (s16 *)&verts[face[2]], (s16 *)&verts[face[3]], &n);
    if (n.y == 0.0f) {
        return 0;
    }
    count = ((u16)face[0] >> 14) + 2;
    face++;
    if (func_8002DB3C_2E73C(x, z, &verts[face[0]], &verts[face[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            j = (i + 1) % count;
            if (func_8002DB3C_2E73C(x, z, &verts[face[i]], &verts[face[j]]) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            j = (i + 1) % count;
            if (func_8002DB3C_2E73C(x, z, &verts[face[i]], &verts[face[j]]) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002DF2C_2EB2C);

void func_8002E1F8_2EDF8(UnkCam20A20 *cam, HmfModel *model) {
    f32 mf[4][4];
    f32 ident[4][4];
    s32 *range;
    s16 id;
    s32 x;
    s32 z;
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 idx;
    s32 n;

    range = cam->range;
    model->hmf->unkD0 = (s32)model->unkB4;
    if (model->unkB4 != NULL) {
        func_80026F00_27B00(model->unkB4);
    }
    id = model->unk10;
    func_8002DF2C_2EB2C(model, mf);
    func_800A4150_A4D50(ident);
    x = (D_800FD2B8_FDEB8[id].unk00 * D_800FD2B8_FDEB8[id].unk08 / 2.0f + cam->x + model->pos.x - func_800B83C0_B8FC0(cam->rot) * 2.0f * D_800FD2B8_FDEB8[id].unk08) / D_800FD2B8_FDEB8[id].unk08;
    x = abs(x);
    z = (D_800FD2B8_FDEB8[id].unk04 * D_800FD2B8_FDEB8[id].unk0C / 2.0f + cam->z + model->pos.z - func_800B7890_B8490(cam->rot) * 2.0f * D_800FD2B8_FDEB8[id].unk0C) / D_800FD2B8_FDEB8[id].unk0C;
    z = abs(z);
    x0 = x - range[0];
    x1 = x + range[0] + 1;
    z0 = z - range[1];
    z1 = z + range[1] + 1;
    if (x0 < 0) {
        x0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    if (D_800FD2B8_FDEB8[id].unk00 < x1) {
        x1 = D_800FD2B8_FDEB8[id].unk00;
    }
    if (D_800FD2B8_FDEB8[id].unk04 < z1) {
        z1 = D_800FD2B8_FDEB8[id].unk04;
    }
    for (z = z0; z < z1; z++) {
        for (x = x0; x < x1; x++) {
            idx = z * D_800FD2B8_FDEB8[id].unk00 + x;
            n = D_800FD2B8_FDEB8[id].unk14[idx];
            if (n != -1) {
                func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
            }
            n = D_800FD2B8_FDEB8[id].unk18[idx];
            if (n != -1) {
                func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
            }
            n = D_800FD2B8_FDEB8[id].unk1C[idx];
            if (n != -1) {
                func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
            }
        }
    }
    D_800F928C_F9E8C++;
}

void func_8002E544_2F144(UnkCone20A20 *cam, HmfModel *model) {
    UnkVec3s_8002048C tri[3];
    f32 mf[4][4];
    f32 ident[4][4];
    f32 *cone;
    s16 id;
    s32 i;
    s32 j;
    s32 idx;
    s32 n;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;

    cone = &cam->fov;
    model->hmf->unkD0 = (s32)model->unkB4;
    if (model->unkB4 != NULL) {
        func_80026F00_27B00(model->unkB4);
    }
    id = model->unk10;
    func_8002DF2C_2EB2C(model, mf);
    func_800A4150_A4D50(ident);
    x0 = D_800FD2B8_FDEB8[id].unk00 * D_800FD2B8_FDEB8[id].unk08 / 2.0f + cam->x + func_800B83C0_B8FC0(cam->rot) * cone[2];
    z0 = D_800FD2B8_FDEB8[id].unk04 * D_800FD2B8_FDEB8[id].unk0C / 2.0f + cam->z + func_800B7890_B8490(cam->rot) * cone[2];
    tri[0].y = tri[1].y = tri[2].y = 0;
    CLAMP_S16(tri[0].x, D_800FD2B8_FDEB8[id].unk00 * D_800FD2B8_FDEB8[id].unk08 / 2.0f + cam->x + func_800B83C0_B8FC0(cam->rot) * cone[2]);
    CLAMP_S16(tri[0].z, D_800FD2B8_FDEB8[id].unk04 * D_800FD2B8_FDEB8[id].unk0C / 2.0f + cam->z + func_800B7890_B8490(cam->rot) * cone[2]);
    CLAMP_S16(tri[1].x, tri[0].x - func_800B83C0_B8FC0(cone[0] / 2.0f + cam->rot) * cone[1]);
    CLAMP_S16(tri[1].z, tri[0].z - func_800B7890_B8490(cone[0] / 2.0f + cam->rot) * cone[1]);
    CLAMP_S16(tri[2].x, tri[0].x - func_800B83C0_B8FC0(cam->rot - cone[0] / 2.0f) * cone[1]);
    CLAMP_S16(tri[2].z, tri[0].z - func_800B7890_B8490(cam->rot - cone[0] / 2.0f) * cone[1]);
    for (i = 0; i < D_800FD2B8_FDEB8[id].unk04; i++) {
        z0 = i * D_800FD2B8_FDEB8[id].unk0C + model->pos.z;
        z1 = z0 + D_800FD2B8_FDEB8[id].unk0C;
        for (j = 0; j < D_800FD2B8_FDEB8[id].unk00; j++) {
            idx = i * D_800FD2B8_FDEB8[id].unk00 + j;
            x0 = j * D_800FD2B8_FDEB8[id].unk08 + model->pos.x;
            x1 = x0 + D_800FD2B8_FDEB8[id].unk08;
            n = D_800FD2B8_FDEB8[id].unk14[idx];
            if (n != -1) {
                if (func_8002EC00_2F800(x0, z0, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)ident);
                } else if (func_8002EC00_2F800(x1, z0, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)ident);
                } else if (func_8002EC00_2F800(x0, z1, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)ident);
                } else if (func_8002EC00_2F800(x1, z1, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)ident);
                }
            }
            n = D_800FD2B8_FDEB8[id].unk18[idx];
            if (n != -1) {
                if (func_8002EC00_2F800(x0, z0, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
                } else if (func_8002EC00_2F800(x1, z0, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
                } else if (func_8002EC00_2F800(x0, z1, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
                } else if (func_8002EC00_2F800(x1, z1, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
                }
            }
            n = D_800FD2B8_FDEB8[id].unk1C[idx];
            if (n != -1) {
                if (func_8002EC00_2F800(x0, z0, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
                } else if (func_8002EC00_2F800(x1, z0, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
                } else if (func_8002EC00_2F800(x0, z1, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
                } else if (func_8002EC00_2F800(x1, z1, tri) == 1) {
                    func_80031FD8_32BD8(model->hmf, n, (Mtx *)&D_800FD83C_FE43C[D_800F928C_F9E8C], (Mtx *)mf);
                }
            }
        }
    }
    D_800F928C_F9E8C++;
}

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002EC00_2F800);

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002EDA8_2F9A8);

void func_8002F1A4_2FDA4(void) {
    func_80027274_27E74(0x55F0);
    D_800DEFA0_DFBA0 = 0;
    D_800DEFA2_DFBA2 = 0;
}

void func_8002F1D0_2FDD0(s16 arg0) {
    Hu3DAnim *anim;

    if (D_800DEFA2_DFBA2 != 0) {
        anim = &D_800FD2B8_FDEB8[arg0];
        func_800271D8_27DD8(anim->unk20);
        func_800271D8_27DD8(anim->unk14);
        func_800271D8_27DD8(anim->unk18);
        func_800271D8_27DD8(anim->unk1C);
        func_800271D8_27DD8(anim->unk10);
        D_800DEFA2_DFBA2--;
        D_800DEFA8_DFBA8[arg0] = D_800DEFA4_DFBA4;
        D_800DEFA4_DFBA4 = arg0;
    }
}

void func_8002F290_2FE90(UnkList_800221CC *arg0, u16 arg1) {
    arg0->unk00 = func_80027154_27D54(arg1 * 4, 0x55F0);
}

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002F2C4_2FEC4);

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002F514_30114);

INCLUDE_ASM("asm/nonmatchings/2E0D0", func_8002F648_30248);

void *func_8002F848_30448(UnkList_800221CC *arg0) {
    if (arg0->unk06 == arg0->unk04) {
        return NULL;
    }
    return arg0->unk00[arg0->unk06++];
}

void func_8002F87C_3047C(UnkList_800221CC *arg0, s32 arg1, u16 arg2) {
    s32 pos;

    switch (arg2) {
        case 0:
            if (arg1 >= 0 && arg1 + arg0->unk06 < arg0->unk04) {
                arg0->unk06 = arg1;
            }
            break;
        case 1:
            pos = arg1 + arg0->unk06;
            if (pos >= 0 && pos < arg0->unk04) {
                arg0->unk06 += arg1;
            }
            break;
        case 2:
            if (arg1 <= 0 && arg1 + arg0->unk06 >= 0) {
                s32 last = arg1 + 0xFFFF;

                arg0->unk06 = arg0->unk04 + last;
            }
            break;
    }
}

void func_8002F938_30538(void **arg0) {
    func_800271D8_27DD8(*arg0);
}
