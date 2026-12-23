#include "common.h"
#include "types.h"

typedef struct MgmodePair {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} MgmodePair;
extern s32 D_8010D79C_33515C_name_4E;
extern s16 D_8010DC78_335638_name_4E;
extern u16 D_8010DC84_335644_name_4E;
extern u16 D_8010DC86_335646_name_4E;
extern s16 D_8010DC8A_33564A_name_4E;
extern MgmodePair *D_8010DC80_335640_name_4E;
extern s16 D_8010DC88_335648_name_4E;
s32 func_80109840_331200_name_4E(u32 seed);
s16 func_8010AB58_332518_name_4E(void);
void func_8010C5F4_333FB4_name_4E(s32*);
void func_80025830_26430(f32 (*)[4], f32, f32, f32);
void func_80025884_26484(f32 (*)[4], f32, f32, f32);
void func_80025BA4_267A4(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);

s32 func_80109840_331200_name_4E(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= osGetCount();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

void func_80109914_3312D4_name_4E(void) {
    D_8010D79C_33515C_name_4E = func_80109840_331200_name_4E(D_8010D79C_33515C_name_4E);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010993C_3312FC_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_80109988_331348_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_801099D4_331394_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010A244_331C04_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010A2A0_331C60_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010A300_331CC0_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010A438_331DF8_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010A588_331F48_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010A660_332020_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010AB48_332508_name_4E);

s16 func_8010AB58_332518_name_4E(void) {
    return D_8010DC78_335638_name_4E;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010AB64_332524_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010ADE0_3327A0_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010B480_332E40_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010B528_332EE8_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010BCB8_333678_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C218_333BD8_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C4AC_333E6C_name_4E);

void func_8010C5BC_333F7C_name_4E(s16 index) {
    D_8010DC84_335644_name_4E = D_8010DC80_335640_name_4E[index].unk00;
    D_8010DC86_335646_name_4E = D_8010DC80_335640_name_4E[index].unk02;
    D_8010DC8A_33564A_name_4E = index;
}

/* Set pointer to swapchain task's ucode addresses */
void func_8010C5F4_333FB4_name_4E(s32 *uCodeAdresses) {
    D_8010DC80_335640_name_4E = uCodeAdresses;
}

void func_8010C600_333FC0_name_4E(s16 arg0) {
    D_8010DC88_335648_name_4E = arg0;
}

void func_8010C60C_333FCC_name_4E(s16 arg0) {
    D_8010DC8A_33564A_name_4E = arg0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C618_333FD8_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C708_3340C8_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C7AC_33416C_name_4E);

void func_8010C86C_33422C_name_4E(s16 mdl, Vec *out, f32 (*hook)[4]) {
    f32 mtx[4][4];
    f32 res[4][4];
    HmfModel *m;

    m = &D_800FC834_FD434[mdl];
    func_800B1F50_B2B50(mtx, m->pos.x, m->pos.y, m->pos.z);
    func_80025884_26484(mtx, m->rot.x, m->rot.y, m->rot.z);
    func_80025830_26430(mtx, m->scale.x, m->scale.y, m->scale.z);
    func_80025BA4_267A4(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C96C_33432C_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C9AC_33436C_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010CCB4_334674_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010CF6C_33492C_name_4E);
