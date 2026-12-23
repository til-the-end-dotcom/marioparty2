#include "common.h"
#include "game/mgplayer.h"

typedef struct TGPlayerWork {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ char pad44[4];
    /* 0x48 */ f32 unk48;
    /* 0x4C */ char pad4C[4];
    /* 0x50 */ u16 unk50;
    /* 0x52 */ char pad52[1];
    /* 0x53 */ s8 unk53;
    /* 0x54 */ char pad54[3];
    /* 0x57 */ s8 unk57;
    /* 0x58 */ char pad58[1];
    /* 0x59 */ s8 unk59;
    /* 0x5A */ char pad5A[6];
    /* 0x60 */ f32 unk60;
} TGPlayerWork;

extern s32 D_80106750_2320C0_HexagonHeat[][4];
extern f32 D_80106790_232100_HexagonHeat[];
extern u16 D_800FA606_FB206;
extern s32 D_800F9D30_FA930[];
extern f32 D_800BF7D4_C03D4;
extern f32 D_800BF7DC_C03DC;
extern f32 D_800BF79C_C039C;
extern s32 D_800F8FD0_F9BD0;

void func_8002F290_2FE90(void *, s32);
void func_8000C018_CC18(u16);
void func_8000C38C_CF8C(void);
void func_8000C56C_D16C(s8);
void func_8000C460_D060(void);
void func_801047B8_230128_HexagonHeat(omObjData *);
void func_80105B78_2314E8_HexagonHeat(omObjData *);
void func_80105BF0_231560_HexagonHeat(omObjData *);
void func_80105C78_2315E8_HexagonHeat(omObjData *);
void func_80105D00_231670_HexagonHeat(omObjData *);
void func_80105D7C_2316EC_HexagonHeat(omObjData *);
void func_80105EF0_231860_HexagonHeat(omObjData *);
void func_80106058_2319C8_HexagonHeat(omObjData *);

void func_80102800_22E170_HexagonHeat(void) {
    s32 camIndex;

    func_8002D4D0_2E0D0(50);
    func_8002F290_2FE90(D_800F9D30_FA930, 0x40);
    func_80020D20_21920(32);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_8000C38C_CF8C();
    func_80018E30_19A30(1);
    camIndex = func_80018E78_19A78();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 30.0f, 80.0f, 8000.0f);
    func_80026E00_27A00(0, 100.0f, 47.0f, 45.0f);
    func_80026DAC_279AC(0, 255, 0, 0);
    func_80026E00_27A00(1, 45.0f, 47.0f, 100.0f);
    func_80026DAC_279AC(1, 255, 60, 60);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    func_8000C460_D060();
    D_800BF7D4_C03D4 = 1.46f;
    func_8000C56C_D16C(1);
    D_800BF7DC_C03DC = 0.0f;
    func_8000C578_D178(0);
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(1, 5, 0, -1, func_801047B8_230128_HexagonHeat);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(1, 2, 0, -1, func_80105D7C_2316EC_HexagonHeat);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(1, 2, 0, -1, func_80105EF0_231860_HexagonHeat);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(1, 2, 0, -1, func_80105EF0_231860_HexagonHeat);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(1, 2, 0, -1, func_80105EF0_231860_HexagonHeat);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(1, 2, 0, -1, func_80105EF0_231860_HexagonHeat);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(1, 2, 0, -1, func_80105EF0_231860_HexagonHeat);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(1, 2, 0, -1, func_80105EF0_231860_HexagonHeat);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(1, 2, 2, -1, func_80106058_2319C8_HexagonHeat);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(2, 16, 60, -1, func_80105B78_2314E8_HexagonHeat);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(2, 16, 60, -1, func_80105BF0_231560_HexagonHeat);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(2, 16, 60, -1, func_80105C78_2315E8_HexagonHeat);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(2, 16, 60, -1, func_80105D00_231670_HexagonHeat);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, func_80079E60_7AA60), 0xA0);
    D_800F8FD0_F9BD0 = 0;
    D_800BF79C_C039C = 10.0f;
    InitFadeIn(0, 16);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80102D30_22E6A0_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_801032F8_22EC68_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_801035D8_22EF48_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_8010370C_22F07C_HexagonHeat);

void func_80103ACC_22F43C_HexagonHeat(void) {
    if (func_8008F618_90218() == 0) {
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80103AF8_22F468_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80103DEC_22F75C_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_801041BC_22FB2C_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80104384_22FCF4_HexagonHeat);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", D_801067CC_23213C_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_801047B8_230128_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80104C80_2305F0_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80104D38_2306A8_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_801051D0_230B40_HexagonHeat);

void func_8010537C_230CEC_HexagonHeat(omObjData *obj, f32 x, f32 y, f32 z) {
    s32 row;
    s32 i;
    f32 scale;

    row = ((TGPlayerWork *)obj->data)->unk59;
    for (i = 0; i < 4; i++) {
        if (D_80106750_2320C0_HexagonHeat[row][i] >= 0) {
            if (D_80106750_2320C0_HexagonHeat[row][i] == 0) {
                func_80029714_2A314(obj->model[i + 10], x, y + 30.0f, z);
                func_800298A4_2A4A4(obj->model[i + 10], 4, 0);
            }
            if (D_80106750_2320C0_HexagonHeat[row][i] < 8) {
                scale = D_80106790_232100_HexagonHeat[D_80106750_2320C0_HexagonHeat[row][i] / 2];
                func_800297E8_2A3E8(obj->model[i + 10], scale, scale, 1.0f);
            }
            if (D_80106750_2320C0_HexagonHeat[row][i] >= 8) {
                D_80106750_2320C0_HexagonHeat[row][i] = -1;
            }
        }
        D_80106750_2320C0_HexagonHeat[row][i]++;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_801054F8_230E68_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_801056C4_231034_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80105B78_2314E8_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80105BF0_231560_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80105C78_2315E8_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80105D00_231670_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80105D7C_2316EC_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80105EF0_231860_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80106058_2319C8_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80106174_231AE4_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_801061B0_231B20_HexagonHeat);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2E_HexagonHeat/22E170", func_80106204_231B74_HexagonHeat);
