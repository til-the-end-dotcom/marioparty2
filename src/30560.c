#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ char unk1[7];
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ f32 unkC;
} UnkStruct_800D2070;

typedef struct UnkAnimTrack {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 axis;
    /* 0x02 */ u8 interp;
    /* 0x03 */ char unk03;
    /* 0x04 */ s16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ u16 target;
    /* 0x0A */ s16 timeIdx;
    /* 0x0C */ s16 valueIdx;
    /* 0x0E */ s16 count;
} UnkAnimTrack;

typedef struct UnkAnimKeys {
    /* 0x00 */ u8 count;
    /* 0x01 */ char unk01[7];
    /* 0x08 */ UnkAnimTrack **tracks;
    /* 0x0C */ u8 *kinds;
    /* 0x10 */ s16 *times;
    /* 0x14 */ f32 *values;
} UnkAnimKeys;

extern u8 D_800CA080_CAC80[];
extern u16 D_800F60A0_F6CA0;
extern u8 D_800F842C_F902C;
extern u8 D_800F8C48_F9848;
extern s16 D_800F8C54_F9854;
extern void *D_800F8C58_F9858;
extern void *D_800F93D8_F9FD8[];
extern u8 D_800F9D2C_FA92C;
extern u8 D_800FA60C_FB20C;
extern s32 D_800FA620_FB220;
extern u8 D_800FC9E9_FD5E9;
extern u8 D_800FD2A4_FDEA4;
extern Gfx *D_800FD810_FE410[];
extern u16 D_800FDBC8_FE7C8;
extern u8 D_800FDBE0_FE7E0;
extern UnkStruct_800D2070 *D_800FDC48_FE848[];
extern u8 D_8010002C_100C2C;
extern f32 D_8010105C_101C5C;
extern u16 D_8010116E_101D6E;
extern f32 D_80101300_101F00;
extern void *D_80102728_103328[];
extern s16 D_801027FA_1033FA;
extern s16 D_80101648_102248;
extern s16 D_80102758_103358[];
extern s32 D_800CA098_CAC98[];
extern Gfx *D_800FDBCC_FE7CC;
extern Gfx D_800CA030_CAC30[];
extern u32 D_800FD84C_FE44C;

void func_800268D0_274D0(void);
void func_8003B9D0_3C5D0(void);
void func_8003CAA0_3D6A0(void);
void func_80031FD8_32BD8(HmfData *, s16, Mtx *, Mtx *);
void func_800B30D0_B3CD0(Mtx *, Mtx *);
void func_80036B98_37798(void);
void func_80036C44_37844(s32 arg0, u32 flags, s16 arg2);
void func_80036D5C_3795C(HmfData *, s16);
void func_80037C7C_3887C(s32 arg0, s16 arg1);
s16 func_80038398_38F98(HmfData *, const char *);
void func_800384C8_390C8(HmfData *, s16, HmfData *);
s32 func_80038E38_39A38(void *, HmfData *);
f32 func_8003A154_3AD54(UnkAnimKeys *keys, UnkAnimTrack *track, f32 time);
void func_8003B7A8_3C3A8(s16, s16, s32, s16, s16, s16);

void func_8002F960_30560(HuAllocFunc malloc, HuFreeFunc free, u16 arg2, u16 arg3, u16 arg4, u8 arg5) {
    s16 i;

    D_800FDBCA_FE7CA = arg5;
    D_800FDBE0_FE7E0 = 0;
    func_800270C0_27CC0(malloc, free);
    D_800FDBC8_FE7C8 = arg2;
    D_800F60A0_F6CA0 = arg4;
    D_8010116E_101D6E = arg3;
    for (i = 0; i < arg5; i++) {
        D_80102728_103328[i] = func_80027138_27D38(arg2 * 16);
        D_800F93D8_F9FD8[i] = func_80027138_27D38(arg4 * 64);
        D_800FD810_FE410[i] = func_80027138_27D38(arg3 * 8);
    }
    for (i = 0; i < 8; i++) {
        D_800FDC48_FE848[i] = func_80027138_27D38(D_800CA080_CAC80[i] * 8);
    }
    D_800F8C58_F9858 = func_80027138_27D38(0x8400);
    D_800FA620_FB220 = 0;
    func_800268D0_274D0();
    func_8003CAA0_3D6A0();
    func_8003B9D0_3C5D0();
    D_800F842C_F902C = 1;
    D_800FD2A4_FDEA4 = 2;
    D_80101300_101F00 = 1.0f;
    D_8010105C_101C5C = 1.0f;
    D_800FA60C_FB20C = 0;
    D_800F9D2C_FA92C = 0xFF;
    D_8010002C_100C2C = 0xFF;
    D_800FC9E9_FD5E9 = 0xFF;
    D_801027FA_1033FA = 950;
    D_800F8C54_F9854 = 1000;
    D_800F8C48_F9848 = 1;
}

INCLUDE_ASM("asm/nonmatchings/30560", func_8002FB6C_3076C);

void func_8002FCAC_308AC(void) {
    s16 i;

    for (i = 0; i < 8; i++) {
        D_80102758_103358[i] = 2;
        D_800FDC48_FE848[i]->unk0 = 1;
        D_800FDC48_FE848[i]->unk9 = 0;
        D_800FDC48_FE848[i]->unk8 = 0;
        D_800FDC48_FE848[i]->unkC = 200000.0f;
    }
    D_80101648_102248 = 0;
}

INCLUDE_ASM("asm/nonmatchings/30560", func_8002FD38_30938);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003057C_3117C);

INCLUDE_ASM("asm/nonmatchings/30560", func_80030668_31268);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003076C_3136C);

INCLUDE_ASM("asm/nonmatchings/30560", func_800308D8_314D8);

INCLUDE_ASM("asm/nonmatchings/30560", func_80030A78_31678);

void func_80030CD4_318D4(f32 (*dst)[4], f32 (*src)[4]) {
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[0][3] = src[0][3];
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[1][3] = src[1][3];
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[2][3] = src[2][3];
    dst[3][0] = src[3][0];
    dst[3][1] = src[3][1];
    dst[3][2] = src[3][2];
    dst[3][3] = src[3][3];
}

INCLUDE_ASM("asm/nonmatchings/30560", func_80030D58_31958);

INCLUDE_ASM("asm/nonmatchings/30560", func_80031170_31D70);

INCLUDE_ASM("asm/nonmatchings/30560", func_800316F0_322F0);

INCLUDE_ASM("asm/nonmatchings/30560", func_800319EC_325EC);

void func_80031F7C_32B7C(s32 arg0, s16 arg1, Mtx *arg2) {
    Mtx sp10;

    func_800B30D0_B3CD0(&sp10, arg2);
    func_80031FD8_32BD8((HmfData *)arg0, arg1, arg2, &sp10);
}

INCLUDE_ASM("asm/nonmatchings/30560", func_80031FD8_32BD8);

INCLUDE_ASM("asm/nonmatchings/30560", func_800322BC_32EBC);

INCLUDE_ASM("asm/nonmatchings/30560", func_800329E8_335E8);

INCLUDE_ASM("asm/nonmatchings/30560", func_80033288_33E88);

INCLUDE_ASM("asm/nonmatchings/30560", func_80035C18_36818);

INCLUDE_ASM("asm/nonmatchings/30560", func_80035FBC_36BBC);

INCLUDE_ASM("asm/nonmatchings/30560", func_800368B4_374B4);

void func_80036B98_37798(void) {
    gMoveWd(D_800FDBCC_FE7CC++, G_MW_CLIP, G_MWO_CLIP_RNX, D_800CA098_CAC98[D_800F8C48_F9848 * 2]);
    gMoveWd(D_800FDBCC_FE7CC++, G_MW_CLIP, G_MWO_CLIP_RNY, D_800CA098_CAC98[D_800F8C48_F9848 * 2]);
    gMoveWd(D_800FDBCC_FE7CC++, G_MW_CLIP, G_MWO_CLIP_RPX, D_800CA098_CAC98[D_800F8C48_F9848 * 2 + 1]);
    gMoveWd(D_800FDBCC_FE7CC++, G_MW_CLIP, G_MWO_CLIP_RPY, D_800CA098_CAC98[D_800F8C48_F9848 * 2 + 1]);
}

void func_80036C44_37844(s32 arg0, u32 flags, s16 arg2) {
    if (D_800FD84C_FE44C != flags || (flags & 0x0E000000)) {
        D_800FD84C_FE44C = flags;
        gSPDisplayList(D_800FDBCC_FE7CC++, D_800CA030_CAC30);
        if (flags & 0x2000) {
            gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_CULL_BACK);
        }
        if (D_800FA60C_FB20C) {
            gDPSetCycleType(D_800FDBCC_FE7CC++, G_CYC_2CYCLE);
            gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_FOG);
        }
        if (flags & 0x06000000) {
            func_80037C7C_3887C(arg0, arg2);
        } else if (flags & 0x08000000) {
            func_80036D5C_3795C((HmfData *)arg0, arg2);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/30560", func_80036D5C_3795C);

INCLUDE_ASM("asm/nonmatchings/30560", func_80036EF8_37AF8);

INCLUDE_ASM("asm/nonmatchings/30560", func_80037C7C_3887C);

INCLUDE_ASM("asm/nonmatchings/30560", func_80038024_38C24);

INCLUDE_ASM("asm/nonmatchings/30560", func_80038084_38C84);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003811C_38D1C);

INCLUDE_ASM("asm/nonmatchings/30560", func_80038398_38F98);

void func_8003847C_3907C(HmfData *hmf, const char *name, HmfData *arg2) {
    s16 index = func_80038398_38F98(hmf, name);

    if (index != -1) {
        func_800384C8_390C8(hmf, index, arg2);
    }
}

INCLUDE_ASM("asm/nonmatchings/30560", func_800384C8_390C8);

INCLUDE_ASM("asm/nonmatchings/30560", func_80038654_39254);

INCLUDE_ASM("asm/nonmatchings/30560", func_800386DC_392DC);

INCLUDE_ASM("asm/nonmatchings/30560", func_80038964_39564);

INCLUDE_ASM("asm/nonmatchings/30560", func_80038C04_39804);

INCLUDE_ASM("asm/nonmatchings/30560", func_80038DD0_399D0);

INCLUDE_ASM("asm/nonmatchings/30560", func_80038E38_39A38);

s32 func_80038F0C_39B0C(void *arg0) {
    return (s16)func_80038E38_39A38(arg0, NULL);
}

INCLUDE_ASM("asm/nonmatchings/30560", func_80038F30_39B30);

INCLUDE_ASM("asm/nonmatchings/30560", func_80039018_39C18);

INCLUDE_ASM("asm/nonmatchings/30560", func_80039074_39C74);

INCLUDE_ASM("asm/nonmatchings/30560", func_80039110_39D10);

INCLUDE_ASM("asm/nonmatchings/30560", func_800395F8_3A1F8);

INCLUDE_ASM("asm/nonmatchings/30560", func_800398AC_3A4AC);

INCLUDE_ASM("asm/nonmatchings/30560", func_80039A88_3A688);

INCLUDE_ASM("asm/nonmatchings/30560", func_80039B54_3A754);

f32 func_8003A154_3AD54(UnkAnimKeys *keys, UnkAnimTrack *track, f32 time) {
    f32 *values = &keys->values[track->valueIdx];
    s16 *times;
    s16 i;
    s16 j;
    s16 dt;

    if (time == 0.0f || track->count == 1) {
        return values[0];
    }
    times = &keys->times[track->timeIdx];
    for (i = 0; i < track->count; i++) {
        if (time < times[i]) {
            break;
        }
    }
    if (i == track->count) {
        return values[track->count - 1];
    }
    j = i - 1;
    dt = times[i] - times[j];
    return (values[i] - values[j]) / dt * (time - times[j]) + values[j];
}

INCLUDE_ASM("asm/nonmatchings/30560", func_8003A2B0_3AEB0);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003A4B8_3B0B8);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003AFF4_3BBF4);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003B4D8_3C0D8);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003B55C_3C15C);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003B5CC_3C1CC);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003B628_3C228);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003B6E8_3C2E8);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003B6F0_3C2F0);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003B710_3C310);

void func_8003B72C_3C32C(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4) {
    func_8003B7A8_3C3A8(arg0, arg1, arg2, arg3, arg4, -0x8000);
}

void func_8003B76C_3C36C(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4) {
    func_8003B7A8_3C3A8(arg0, arg1, arg2, arg3, arg4, 0);
}

INCLUDE_ASM("asm/nonmatchings/30560", func_8003B7A8_3C3A8);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003B9D0_3C5D0);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003BA2C_3C62C);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003BAD8_3C6D8);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003BAF0_3C6F0);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003BB58_3C758);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003BCBC_3C8BC);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003BD08_3C908);

INCLUDE_ASM("asm/nonmatchings/30560", func_8003C6AC_3D2AC);
