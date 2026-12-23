#include "common.h"

typedef struct MinigameCbPairWork {
    /* 0x000 */ char unk000[0x34];
    /* 0x034 */ f32 unk34;
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 angle;
    /* 0x040 */ f32 unk40;
    /* 0x044 */ char unk044[4];
    /* 0x048 */ f32 radius;
    /* 0x04C */ char unk04C[4];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk052[2];
    /* 0x054 */ s8 unk54;
    /* 0x055 */ char unk055[4];
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk05A[0x12];
    /* 0x06C */ f32 reach;
    /* 0x070 */ f32 hitRadius;
    /* 0x074 */ char unk074[0x18];
    /* 0x08C */ f32 unk8C;
    /* 0x090 */ char unk090[0x20];
    /* 0x0B0 */ f32 unkB0;
    /* 0x0B4 */ char unk0B4[0xC];
    /* 0x0C0 */ s16 unkC0;
    /* 0x0C2 */ char unk0C2;
    /* 0x0C3 */ s8 unkC3;
    /* 0x0C4 */ char unk0C4[0x48];
    /* 0x10C */ s32 (*callback10C)(void);
    /* 0x110 */ s32 (*callback110)(omObjData *, s32);
    /* 0x114 */ s32 (*callback114)(omObjData *, f32 *);
    /* 0x118 */ s32 (*callback118)(omObjData *);
    /* 0x11C */ s32 (*callback11C)(omObjData *, s32);
    /* 0x120 */ char unk120[4];
    /* 0x124 */ s32 (*callback124)(void);
    /* 0x128 */ char unk128[4];
    /* 0x12C */ s32 (*callbackA)(omObjData *);
    /* 0x130 */ s32 (*callbackB)(omObjData *);
    /* 0x134 */ s32 (*callback134)(omObjData *, f32 *, f32 *, f32 *);
    /* 0x138 */ s32 (*callback138)(omObjData *, f32 *, f32 *, f32 *);
    /* 0x13C */ s32 (*callback13C)(void);
    /* 0x140 */ char unk140[8];
    /* 0x148 */ s32 (*callback148)(omObjData *, omObjData *, f32, f32);
    /* 0x14C */ s32 (*callback14C)(omObjData *, f32 *, f32 *, f32 *, f32 *, Vec *);
} MinigameCbPairWork;

typedef struct MinigameActorWork {
    /* 0x000 */ char unk000[0x50];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk052[0xCE];
    /* 0x120 */ s32 (*callback)(omObjData *, s32);
} MinigameActorWork;

extern f32 D_800BF7A4_C03A4;
extern f32 D_800BF7C4_C03C4;
extern f32 D_800BF7D0_C03D0;
extern f32 D_800BF7CC_C03CC;

void func_8000ABE8_B7E8(omObjData *, MinigameCbPairWork *);
s32 func_80019B9C_1A79C(omObjData *, u16);
void func_8000B164_BD64(omObjData *, MinigameCbPairWork *);
void func_8000C584_D184(MinigameCbPairWork *, s32);
void func_8000CF58_DB58(omObjData *obj);
void func_8000D81C_E41C(omObjData *, f32);
void func_800191D4_19DD4(omObjData *, u8, f32, f32, f32, f32, f32);
void func_8000D9F4_E5F4(omObjData *);

void func_8000AAE0_B6E0(omObjData *obj, MinigameCbPairWork *work) {
    if (work->flags & 0x40) {
        if (work->unk38 == 1000.0f && (work->callbackA == NULL || work->callbackA(obj) != 1)) {
            func_80019B9C_1A79C(obj, 0x23);
        }
    } else {
        func_8000ABE8_B7E8(obj, work);
    }
}

void func_8000AB64_B764(omObjData *obj, MinigameCbPairWork *work) {
    if (work->flags & 0x40) {
        if (work->unk38 == 1000.0f && (work->callbackB == NULL || work->callbackB(obj) != 1)) {
            func_80019B9C_1A79C(obj, 0x24);
        }
    } else {
        func_8000B164_BD64(obj, work);
    }
}

void func_8000ABE8_B7E8(omObjData *obj, MinigameCbPairWork *work) {
    if (work->callback10C == NULL || work->callback10C() != 1) {
        if (work->unkB0 == 1.0f && func_80019B9C_1A79C(obj, 6) == 1) {
            work->unk38 = -D_800BF7A4_C03A4;
            work->flags &= ~0x80;
            func_8000C584_D184(work, 3);
        }
    }
}

void func_8000AC8C_B88C(omObjData *obj, MinigameCbPairWork *work, s32 arg2, s16 dx, s16 dy) {
    if (work->callback110 != NULL && work->callback110(obj, arg2) == 1) {
        return;
    }
    if (abs(dx) < 8 && abs(dy) < 8) {
        work->unk40 = D_800BF7D0_C03D0;
        func_80019B9C_1A79C(obj, 0x15);
        func_8000C584_D184(work, 4);
        func_8000CF58_DB58(obj);
    } else {
        func_80019B9C_1A79C(obj, 1);
        work->unk40 = D_800BF7C4_C03C4;
        func_8000C584_D184(work, 1);
    }
}

void func_8000AD78_B978(omObjData *obj, MinigameCbPairWork *work) {
    s32 r = func_80019B9C_1A79C(obj, 8);

    if (r == 1 && (work->callback118 == NULL || work->callback118(obj) != 1)) {
        work->unk40 = D_800BF7D0_C03D0;
        work->unk38 = -D_800BF7A4_C03A4 * 0.1f;
        if (work->flags & 0x10) {
            func_8000D81C_E41C(obj, D_800BF7CC_C03CC * 0.6f);
        }
        func_8000C584_D184(work, 10);
    }
}

void func_8000AE58_BA58(omObjData *obj, MinigameCbPairWork *work, s32 arg2, f32 x, f32 y, f32 z) {
    if (work->callback11C == NULL || work->callback11C(obj, arg2) != 1) {
        work->unk38 = -D_800BF7A4_C03A4 * 0.6f;
        func_800191D4_19DD4(obj, 7, x, y, z, 0, 0);
        func_800191D4_19DD4(obj, 8, x, y, z, 0, 0);
        work->flags |= 0x80;
        func_8000C584_D184(work, 11);
        func_80079D10_7A910(work->player, 10, 0, 10);
    }
}

void func_8000AF60_BB60(omObjData *obj, MinigameActorWork *work, s32 arg2, f32 x, f32 y, f32 z) {
    if (work->callback == NULL || work->callback(obj, arg2) != 1) {
        func_80019B9C_1A79C(obj, 0x12);
        func_800191D4_19DD4(obj, 8, x, y, z, 0, 0);
        work->flags &= ~0x80;
    }
}

void func_8000AFFC_BBFC(omObjData *obj, MinigameCbPairWork *work) {
    if (work->callback13C == NULL || ((s32(*)(omObjData *))work->callback13C)(obj) != 1) {
        if (work->flags & 0x10) {
            if (func_80019B9C_1A79C(obj, 20) == 1) {
                work->unk38 = -D_800BF7A4_C03A4 * 0.4f;
                func_8000D9F4_E5F4(obj);
                func_8000C584_D184(work, 12);
            }
        } else if (func_80019B9C_1A79C(obj, 7) == 1) {
            work->unk38 = -D_800BF7A4_C03A4 * 0.4f;
            func_8000C584_D184(work, 6);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/B6E0", func_8000B0E4_BCE4);

void func_8000B164_BD64(omObjData *obj, MinigameCbPairWork *work) {
    if (work->callback124 == NULL || work->callback124() != 1) {
        if (work->flags & 0x10) {
            if (func_80019B9C_1A79C(obj, 20) == 1) {
                func_8000D9F4_E5F4(obj);
                func_8000C584_D184(work, 12);
            }
        } else if (func_80019B9C_1A79C(obj, 5) == 1) {
            func_8000C584_D184(work, 5);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/B6E0", func_8000B204_BE04);

INCLUDE_ASM("asm/nonmatchings/B6E0", func_8000B298_BE98);

INCLUDE_ASM("asm/nonmatchings/B6E0", func_8000B4D8_C0D8);

INCLUDE_ASM("asm/nonmatchings/B6E0", func_8000B770_C370);

INCLUDE_ASM("asm/nonmatchings/B6E0", func_8000B7AC_C3AC);

INCLUDE_ASM("asm/nonmatchings/B6E0", func_8000BA38_C638);

INCLUDE_ASM("asm/nonmatchings/B6E0", func_8000BAF0_C6F0);
