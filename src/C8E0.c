#include "common.h"
#include "types.h"

typedef struct MinigameArea {
    /* 0x00 */ char unk00[0x42];
    /* 0x42 */ s16 minX;
    /* 0x44 */ char unk44[2];
    /* 0x46 */ s16 minZ;
    /* 0x48 */ s16 maxX;
    /* 0x4A */ char unk4A[2];
    /* 0x4C */ s16 maxZ;
} MinigameArea;

typedef struct MinigameSeWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk44[8];
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[5];
    /* 0x57 */ s8 unk57;
    /* 0x58 */ char unk58;
    /* 0x59 */ s8 unk59;
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ char unk64[0x60];
    /* 0xC4 */ s8 unkC4;
    /* 0xC5 */ s8 unkC5;
} MinigameSeWork;

extern u8 D_800BF794_C0394;
extern s32 D_800BF790_C0390;
extern s32 D_800F8FD0_F9BD0;
extern s8 D_800BF795_C0395;
extern u8 D_800BF79A_C039A;
extern f32 D_800BF79C_C039C;
extern f32 D_800BF7A0_C03A0;
extern f32 D_800BF7A4_C03A4;
extern f32 D_800BF7A8_C03A8;
extern f32 D_800BF7AC_C03AC;
extern f32 D_800BF7B0_C03B0;
extern f32 D_800BF7BC_C03BC;
extern f32 D_800BF7C0_C03C0;
extern f32 D_800BF7C4_C03C4;
extern f32 D_800BF7C8_C03C8;
extern f32 D_800BF7CC_C03CC;
extern s32 D_800BF7D0_C03D0;
extern f32 D_800BF7D4_C03D4;
extern f32 D_800BF7D8_C03D8;
extern f32 D_800BF7DC_C03DC;
extern u8 D_800BF799_C0399;
extern s16 D_800F64B8_F70B8[];
extern u8 D_800F8C50_F9850[];
extern s8 D_800FA6F0_FB2F0[];
extern s8 D_800FC898_FD498[];
extern s16 D_800FD86A_FE46A[];
extern u8 D_80102704_103304[];

void func_8002CB0C_2D70C(s16, s16, f32);
void func_8000C460_D060(void);
f32 func_800B3500_B4100(Vec *, Vec *);
void func_8002D9AC_2E5AC(Vec *);
f32 func_8000DA2C_E62C(f32, f32, f32, f32);
void func_8000C584_D184(MinigameSeWork *work, s32 se);
void func_8000DF74_EB74(MinigameSeWork *, f32, f32);

typedef struct MinigameE30B8Work {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ char unk08[0x94];
    /* 0x9C */ f32 radius;
    /* 0xA0 */ f32 minX;
    /* 0xA4 */ f32 minZ;
    /* 0xA8 */ f32 maxX;
    /* 0xAC */ f32 maxZ;
} MinigameE30B8Work;

void func_8000CE80_DA80(s16 *, s16 *);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BCE0_C8E0);

void func_8000BDC4_C9C4(omObjData *obj, u16 index, s32 dataNum, s32 attr, f32 speed) {
    s16 model = func_80018A98_19698(dataNum, attr);

    obj->model[index] = model;
    func_8002CB0C_2D70C(obj->model[0], model, speed);
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BE38_CA38);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BE68_CA68);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BE74_CA74);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BE80_CA80);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BE8C_CA8C);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BE98_CA98);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BEA4_CAA4);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BEB0_CAB0);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BEBC_CABC);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BEC8_CAC8);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BED4_CAD4);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BEE0_CAE0);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BEEC_CAEC);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BEF8_CAF8);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BF24_CB24);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BF54_CB54);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BF8C_CB8C);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BFA8_CBA8);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BFC8_CBC8);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BFDC_CBDC);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000BFF0_CBF0);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C004_CC04);

void func_8000C018_CC18(u8 arg0) {
    D_800BF794_C0394 = arg0;
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C024_CC24);

void func_8000C038_CC38(omObjData *obj, u8 index, u8 loop) {
    if (loop == 0) {
        func_800298A4_2A4A4(obj->model[index], 4, 4);
    } else {
        func_800298A4_2A4A4(obj->model[index], 4, 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C098_CC98);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C11C_CD1C);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C198_CD98);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C2A0_CEA0);

void func_8000C35C_CF5C(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->trans.x = x;
    arg0->trans.y = y;
    arg0->trans.z = z;
}

void func_8000C36C_CF6C(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->rot.x = x;
    arg0->rot.y = y;
    arg0->rot.z = z;
}

void func_8000C37C_CF7C(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->scale.x = x;
    arg0->scale.y = y;
    arg0->scale.z = z;
}

void func_8000C38C_CF8C(void) {
    D_800BF790_C0390 = 0;
}

void func_8000C398_CF98(void) {
    D_800BF790_C0390 = 2;
}

void func_8000C3A8_CFA8(void) {
    D_800BF790_C0390 = 3;
}

void func_8000C3B8_CFB8(void) {
    D_800BF790_C0390 = 1;
}

void func_8000C3C8_CFC8(void) {
    D_800F8FD0_F9BD0 = D_800BF790_C0390;
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C3DC_CFDC);

void func_8000C43C_D03C(void) {
    u8 sp10;

    func_800B0EF0_B1AF0(&sp10, 0, sizeof(sp10));
}

void func_8000C460_D060(void) {
    D_800BF79C_C039C = 15.0f;
    D_800BF7A0_C03A0 = 0.5f;
    D_800BF7A4_C03A4 = 1.45f;
    D_800BF7A8_C03A8 = 0.15f;
    D_800BF7AC_C03AC = 7.0f;
    D_800BF7B0_C03B0 = 30.0f;
    D_800BF7D8_C03D8 = 0.5f;
    D_800BF7BC_C03BC = 3.3333333f;
    D_800BF7C0_C03C0 = 18.0f;
    D_800BF7C4_C03C4 = 13.5f;
    D_800BF7C8_C03C8 = 9.0f;
    D_800BF7CC_C03CC = 4.5f;
    D_800BF7D0_C03D0 = 0;
    D_800BF7D4_C03D4 = 1.6f;
    D_800BF7DC_C03DC = 0.14500001f;
    D_800BF795_C0395 = 1;
    D_800BF79A_C039A = 0;
}

void func_8000C56C_D16C(u8 arg0) {
    D_800BF79A_C039A = arg0;
}

void func_8000C578_D178(u8 arg0) {
    D_800BF799_C0399 = arg0;
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C584_D184);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C610_D210);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C690_D290);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000C6FC_D2FC);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000CC74_D874);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000CD28_D928);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000CDC8_D9C8);

void func_8000CE80_DA80(s16 *stickX, s16 *stickY) {
    f32 x = *stickX;
    f32 y = *stickY;
    Vec dir;

    if (func_800B1830_B2430(x * x + y * y) > 60.0f) {
        dir.x = x;
        dir.y = 0.0f;
        dir.z = y;
        func_8002D9AC_2E5AC(&dir);
        *stickX = dir.x * 60.0f;
        *stickY = dir.z * 60.0f;
    }
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000CF58_DB58);

s16 func_8000CF84_DB84(s16 index, s16 limit, s8 x, s8 y) {
    s16 scale = 1;
    s16 dir;
    s16 diff;
    s8 sign;

    if (x == 0 && y == 0) {
        return 0;
    }
    dir = func_800B75A8_B81A8(y, x);
    if (dir < 0) {
        dir += 360;
    }
    dir /= 90;
    if (dir == D_800F8C50_F9850[index]) {
        if (++D_800FC898_FD498[index] > limit) {
            D_800FC898_FD498[index] = limit;
            D_800FA6F0_FB2F0[index] = 0;
            D_80102704_103304[index] = dir;
            D_800F64B8_F70B8[index] = 0;
            return 0;
        }
        D_800F64B8_F70B8[index]++;
        return D_800FA6F0_FB2F0[index];
    }
    D_800F64B8_F70B8[index]++;
    D_800FC898_FD498[index] = 0;
    if (D_80102704_103304[index] == dir) {
        scale = 2;
        D_800FD86A_FE46A[index] = D_800F64B8_F70B8[index];
        D_800F64B8_F70B8[index] = 0;
    }
    diff = dir - D_800F8C50_F9850[index];
    if ((diff < 0 ? -diff : diff) == 3) {
        diff = -diff;
    }
    sign = diff < 0 ? -1 : 1;
    if (sign != 0 && sign != D_800FA6F0_FB2F0[index]) {
        D_800FA6F0_FB2F0[index] = sign;
        D_800F8C50_F9850[index] = dir;
        D_800FC898_FD498[index] = 0;
        D_80102704_103304[index] = dir;
        D_800F64B8_F70B8[index] = 0;
        return 0;
    }
    D_800F64B8_F70B8[index]++;
    if (((D_800F8C50_F9850[index] + D_800FA6F0_FB2F0[index]) & 3) == dir) {
        D_800F8C50_F9850[index] = dir;
        return D_800FA6F0_FB2F0[index] * scale;
    }
    D_800FA6F0_FB2F0[index] = sign;
    D_800F8C50_F9850[index] = dir;
    D_800FC898_FD498[index] = 0;
    D_800F64B8_F70B8[index] = 0;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000D2F8_DEF8);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000D434_E034);

void func_8000D6D0_E2D0(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    vec->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

void func_8000D74C_E34C(f32 mtx[4][4], Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    v->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    v->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    v->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

void func_8000D7E0_E3E0(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000D81C_E41C);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000D900_E500);

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000D9F4_E5F4);

f32 func_8000DA2C_E62C(f32 ax, f32 az, f32 bx, f32 bz) {
    Vec a;
    Vec b;

    a.x = ax;
    a.y = 0.0f;
    a.z = az;
    func_8002D9AC_2E5AC(&a);
    b.x = bx;
    b.y = 0.0f;
    b.z = bz;
    func_8002D9AC_2E5AC(&b);
    return func_800B3500_B4100(&b, &a);
}

s32 func_8000DA98_E698(MinigameArea *area, Vec *pos) {
    f32 minX = area->minX;
    f32 minZ = area->minZ;
    f32 maxX = area->maxX;
    f32 maxZ = area->maxZ;

    if (minX <= pos->x && minZ <= pos->z && pos->x <= maxX && pos->z <= maxZ) {
        return 1;
    }
    return 0;
}

s32 func_8000DB30_E730(MinigameArea *area, Vec *pos, f32 margin) {
    f32 maxX, minX;
    f32 maxZ, minZ;
    f32 x = pos->x;
    f32 z = pos->z;

    minX = area->minX - margin;
    minZ = area->minZ - margin;
    maxX = area->maxX + margin;
    maxZ = area->maxZ + margin;

    if ((minX <= x) & (minZ <= z)) {
        if ((x <= maxX) & (z <= maxZ)) {
            return 1;
        }
    }
    return 0;
}

s32 func_8000DC10_E810(Vec *pos, MinigameE30B8Work *work) {
    f32 x;
    f32 z;

    if (!(work->flags & 0x50)) {
        return TRUE;
    }
    x = pos->x;
    z = pos->z;
    if (work->flags & 0x10) {
        if (work->minX <= x && x <= work->maxX && work->minZ <= z && z <= work->maxZ) {
            return TRUE;
        }
    } else if (func_800B1830_B2430(x * x + z * z) <= work->radius) {
        return TRUE;
    }
    return FALSE;
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000DCD4_E8D4);

void func_8000DF74_EB74(MinigameSeWork *work, f32 x, f32 z) {
    if (func_8000DA2C_E62C(func_800B83C0_B8FC0(work->rotY), func_800B7890_B8490(work->rotY), x, z) >= 0.0f) {
        work->speed = D_800BF7C4_C03C4;
    } else {
        work->speed = -D_800BF7C4_C03C4;
    }
    work->flags |= 8;
    func_8000C584_D184(work, 7);
}

INCLUDE_ASM("asm/nonmatchings/C8E0", func_8000E030_EC30);
