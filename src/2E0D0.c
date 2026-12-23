#include "common.h"
#include "types.h"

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

typedef struct UnkAnimKey {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s16 unk04;
} UnkAnimKey;

typedef struct UnkSphere20A20 {
    /* 0x00 */ f32 unk00;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 r;
} UnkSphere20A20;

typedef struct UnkStruct_80021E64 {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 radius;
} UnkStruct_80021E64;

typedef struct UnkVtx20A20 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} UnkVtx20A20;

s32 func_8002D9AC_2E5AC(Vec *v);
f32 func_8002F648_30248(UnkVtx20A20 *v, s16 a, s16 b, s16 c, f32 *outX, f32 *outZ);
typedef struct UnkHmfXform20A20 {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec scale;
} UnkHmfXform20A20;
extern s32 D_800F64C4_F70C4;
extern void func_800A40A8_A4CA8(float mf[4][4], Mtx *m);
extern HuCamera *D_800FD2A8_FDEA8;
extern s16 D_800FFFD6_100BD6;
void func_80025884_26484(f32 (*)[4], f32, f32, f32);
void func_80025830_26430(f32 (*)[4], f32, f32, f32);
void func_80025BA4_267A4(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
extern void func_800A4150_A4D50(float mf[4][4]);
void func_800A3D80_A4980(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
extern void func_800A4010_A4C10(float mf[4][4], Mtx *m);
typedef s32 (*Hu3DAnimHitFunc)();
typedef struct Hu3DAnimCell {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s16 count;
} Hu3DAnimCell;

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

s16 func_8002D5B4_2E1B4(s16 model) {
    s16 id;
    u8 *p;
    u32 size;
    Hu3DAnim *anim;
    UnkAnimKey *key;
    s16 *dst;
    u16 i;
    u16 j;
    u32 k;
    union {
        s32 i;
        f32 f;
    } u;

    if (D_800DEFA2_DFBA2 == D_800DEFA0_DFBA0) {
        return -1;
    }
    id = D_800DEFA4_DFBA4;
    D_800DEFA4_DFBA4 = D_800DEFA8_DFBA8[id];
    p = (u8 *)D_800FC834_FD434[model].hmf->unk38;
    size = ((p[4] << 24) | (p[5] << 16) | (p[6] << 8) | p[7]) - 0x10;
    anim = &D_800FD2B8_FDEB8[id];
    anim->unk00 = (p[8] << 8) | p[9];
    anim->unk04 = (p[10] << 8) | p[11];
    u.i = (p[16] << 24) | (p[17] << 16) | (p[18] << 8) | p[19];
    anim->unk08 = u.f;
    u.i = (p[20] << 24) | (p[21] << 16) | (p[22] << 8) | p[23];
    anim->unk0C = u.f;
    key = anim->unk20 = func_80027154_27D54(anim->unk00 * 8 * anim->unk04, 0x55F0);
    p += 0x18;
    anim->unk14 = func_80027154_27D54(anim->unk00 * 2 * anim->unk04, 0x55F0);
    anim->unk18 = func_80027154_27D54(anim->unk00 * 2 * anim->unk04, 0x55F0);
    anim->unk1C = func_80027154_27D54(anim->unk00 * 2 * anim->unk04, 0x55F0);
    for (i = 0; i < anim->unk04; i++) {
        for (j = 0; j < anim->unk00; j++) {
            anim->unk14[i * anim->unk00 + j] = (p[0] << 8) | p[1];
            anim->unk18[i * anim->unk00 + j] = (p[2] << 8) | p[3];
            anim->unk1C[i * anim->unk00 + j] = (p[4] << 8) | p[5];
            key->unk00 = (p[6] << 24) | (p[7] << 16) | (p[8] << 8) | p[9];
            key->unk04 = (p[10] << 8) | p[11];
            p += 12;
            key++;
            size -= 12;
        }
    }
    anim->unk10 = func_80027154_27D54(size, 0x55F0);
    dst = anim->unk10;
    for (k = 0; k < size; k += 2) {
        *dst++ = (p[0] << 8) | p[1];
        p += 2;
    }
    D_800DEFA2_DFBA2++;
    return id;
}

f32 func_8002D958_2E558(f32 angle) {
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

s32 func_8002D9AC_2E5AC(Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 len = func_800B1830_B2430(x * x + y * y + z * z);

    if (len == 0.0f) {
        return 0;
    }
    v->x /= len;
    v->y /= len;
    v->z /= len;
    return 1;
}

void func_8002DA3C_2E63C(s16 *a, s16 *b, s16 *c, Vec *out) {
    f32 d1x = (f32)b[0] - (f32)a[0];
    f32 d1y = (f32)b[1] - (f32)a[1];
    f32 d1z = (f32)b[2] - (f32)a[2];
    f32 d2x = (f32)c[0] - (f32)a[0];
    f32 d2y = (f32)c[1] - (f32)a[1];
    f32 d2z = (f32)c[2] - (f32)a[2];

    out->x = d1y * d2z - d1z * d2y;
    out->y = d1z * d2x - d1x * d2z;
    out->z = d1x * d2y - d1y * d2x;
    func_8002D9AC_2E5AC(out);
}

f32 func_8002DB3C_2E73C(f32 x, f32 z, UnkVec3s_8002048C *a, UnkVec3s_8002048C *b) {
    f32 dx1 = a->x - x;
    f32 dz1 = a->z - z;
    f32 dx2 = b->x - x;
    f32 dz2 = b->z - z;

    return -(dz1 * dx2 - dx1 * dz2);
}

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

void func_8002DF2C_2EB2C(HmfModel *model, f32 (*mf)[4]) {
    f32 tmp[4][4];
    UnkHmfXform20A20 *xf;

    D_800F64C4_F70C4 = model->unk18;
    func_800A40A8_A4CA8(mf, &D_800FD2A8_FDEA8->mtxs[D_800FFFD6_100BD6].lookAtMtx);
    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
        func_80025770_26370((Mtx *)mf, model->pos.x, model->pos.y, model->pos.z);
    }
    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
        func_80025884_26484(mf, model->rot.x, model->rot.y, model->rot.z);
    }
    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
        func_80025830_26430(mf, model->scale.x, model->scale.y, model->scale.z);
    }
    func_80025BA4_267A4((f32(*)[4])model->mtx, mf, mf);
    xf = (UnkHmfXform20A20 *)model->hmf->unk68;
    func_800A4150_A4D50(tmp);
    if (xf->pos.x == 0.0f || xf->pos.y == 0.0f || xf->pos.z == 0.0f) {
        func_80025770_26370((Mtx *)tmp, xf->pos.x, xf->pos.y, xf->pos.z);
    }
    if (xf->rot.x == 0.0f || xf->rot.y == 0.0f || xf->rot.z == 0.0f) {
        func_80025884_26484(tmp, xf->rot.x, xf->rot.y, xf->rot.z);
    }
    if (xf->scale.x != 1.0f || xf->scale.y != 1.0f || xf->scale.z != 1.0f) {
        func_80025830_26430(tmp, xf->scale.x, xf->scale.y, xf->scale.z);
    }
    func_800A3D80_A4980(tmp, mf, mf);
    func_800A4010_A4C10(mf, &D_800FD83C_FE43C[D_800F928C_F9E8C]);
}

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

s32 func_8002EC00_2F800(f32 x, f32 z, UnkVec3s_8002048C *tri) {
    s32 i;
    s32 j;
    f32 r;

    if (func_8002DB3C_2E73C(x, z, &tri[0], &tri[1]) > 0.0f) {
        for (i = 1; i < 3; i++) {
            j = (i + 1) % 3;
            r = func_8002DB3C_2E73C(x, z, &tri[i], &tri[j]);
            if (r == 0.0f) {
                return 1;
            }
            if (r < 0.0f) {
                return 0;
            }
        }
        return 1;
    } else {
        for (i = 1; i < 3; i++) {
            j = (i + 1) % 3;
            r = func_8002DB3C_2E73C(x, z, &tri[i], &tri[j]);
            if (r == 0.0f) {
                return 1;
            }
            if (r > 0.0f) {
                return 0;
            }
        }
        return 1;
    }
}

void func_8002EDA8_2F9A8(UnkSphere20A20 *s, HmfModel *model) {
    f32 mf[4][4];
    f32 ident[4][4];
    f32 *r;
    s16 id;
    s32 x;
    s32 z;
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 idx;
    s32 n;
    f32 dz;
    f32 dx;

    r = &s->r;
    model->hmf->unkD0 = (s32)model->unkB4;
    if (model->unkB4 != NULL) {
        func_80026F00_27B00(model->unkB4);
    }
    id = model->unk10;
    func_8002DF2C_2EB2C(model, mf);
    func_800A4150_A4D50(ident);
    x0 = (s->x - *r + D_800FD2B8_FDEB8[id].unk00 * D_800FD2B8_FDEB8[id].unk08 / 2.0f) / D_800FD2B8_FDEB8[id].unk08;
    x1 = (s->x + *r + D_800FD2B8_FDEB8[id].unk00 * D_800FD2B8_FDEB8[id].unk08 / 2.0f) / D_800FD2B8_FDEB8[id].unk08;
    z0 = (s->z - *r + D_800FD2B8_FDEB8[id].unk04 * D_800FD2B8_FDEB8[id].unk0C / 2.0f) / D_800FD2B8_FDEB8[id].unk0C;
    z1 = (s->z + *r + D_800FD2B8_FDEB8[id].unk04 * D_800FD2B8_FDEB8[id].unk0C / 2.0f) / D_800FD2B8_FDEB8[id].unk0C;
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
        dz = z * D_800FD2B8_FDEB8[id].unk0C + model->pos.z + D_800FD2B8_FDEB8[id].unk0C / 2.0f - (D_800FD2B8_FDEB8[id].unk04 * D_800FD2B8_FDEB8[id].unk0C / 2.0f + s->z);
        for (x = x0; x < x1; x++) {
            dx = x * D_800FD2B8_FDEB8[id].unk08 + model->pos.x + D_800FD2B8_FDEB8[id].unk08 / 2.0f - (D_800FD2B8_FDEB8[id].unk00 * D_800FD2B8_FDEB8[id].unk08 / 2.0f + s->x);
            if (func_800B1830_B2430(dx * dx + dz * dz) < *r) {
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
    }
    D_800F928C_F9E8C++;
}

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

void func_8002F2C4_2FEC4(s16 model, UnkList_800221CC *list, Hu3DAnimHitFunc func, UnkStruct_80021E64 *arg3) {
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 x;
    s32 z;
    s32 i;
    HmfData *hmf;
    Hu3DAnim *anim;
    Hu3DAnimCell *cell;
    u16 *p;
    void **out;

    list->unk06 = 0;
    list->unk04 = 0;
    hmf = D_800FC834_FD434[model].hmf;
    anim = &D_800FD2B8_FDEB8[D_800FC834_FD434[model].unk10];
    x = (anim->unk00 * anim->unk08 / 2.0f + arg3->pos.x) / anim->unk08;
    z = (anim->unk04 * anim->unk0C / 2.0f + arg3->pos.z) / anim->unk0C;
    x0 = x - 1;
    x1 = x + 2;
    z0 = z - 1;
    z1 = z + 2;
    x0 = (x0 < 0) ? 0 : x0;
    z0 = (z0 < 0) ? 0 : z0;
    if (anim->unk00 < x1) {
        x1 = anim->unk00;
    }
    if (anim->unk04 < z1) {
        z1 = anim->unk04;
    }
    out = list->unk00;
    for (z = z0; z < z1; z++) {
        for (x = x0; x < x1; x++) {
            cell = &((Hu3DAnimCell *)anim->unk20)[z * anim->unk00 + x];
            if (cell->count == 0) {
                continue;
            }
            p = (u16 *)anim->unk10 + cell->offset;
            for (i = 0; i < cell->count; i++) {
                if (func((*p >> 14) + 2, (s16 *)(p + 1), hmf->unk50, arg3)) {
                    *out++ = p;
                    list->unk04++;
                }
                p += (*p >> 14) + 3;
            }
        }
    }
}

s32 func_8002F514_30114(u16 arg0, s16 *arg1, void *arg2, UnkStruct_80021E64 *arg3) {
    f32 x;
    f32 z;
    f32 r;

    if (arg0 == 4) {
        r = func_8002F648_30248(arg2, arg1[0], arg1[2], arg1[3], &x, &z) + arg3->radius;
        x -= arg3->pos.x;
        z -= arg3->pos.z;
        if (x * x + z * z < r * r) {
            return 1;
        }
    }
    r = func_8002F648_30248(arg2, arg1[0], arg1[1], arg1[2], &x, &z) + arg3->radius;
    x -= arg3->pos.x;
    z -= arg3->pos.z;
    return x * x + z * z < r * r;
}

f32 func_8002F648_30248(UnkVtx20A20 *v, s16 a, s16 b, s16 c, f32 *outX, f32 *outZ) {
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;

    *outX = (v[a].x + v[b].x + v[c].x) / 3;
    *outZ = (v[a].z + v[b].z + v[c].z) / 3;
    dx = v[a].x - *outX;
    dz = v[a].z - *outZ;
    dx2 = v[b].x - *outX;
    dz2 = v[b].z - *outZ;
    if (dx * dx + dz * dz < dx2 * dx2 + dz2 * dz2) {
        dx = dx2;
        dz = dz2;
    }
    dx2 = v[c].x - *outX;
    dz2 = v[c].z - *outZ;
    if (dx * dx + dz * dz < dx2 * dx2 + dz2 * dz2) {
        dx = dx2;
        dz = dz2;
    }
    return func_800B1830_B2430(dx * dx + dz * dz);
}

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
