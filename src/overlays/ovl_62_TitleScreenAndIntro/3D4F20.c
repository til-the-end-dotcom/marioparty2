#include "common.h"
#include "types.h"

typedef struct BoardResultWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ Vec unk_0C;
    /* 0x18 */ Vec unk_18;
    /* 0x24 */ char unk_24[0x28];
} BoardResultWork;

typedef struct {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} OpUnkTask;

typedef struct OpeningSprSlot {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 id;
} OpeningSprSlot;

typedef struct UnkColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} UnkColor;

extern s32 D_80111D40_3E4260_TitleScreenAndIntro;
extern u16 D_80111D48_3E4268_TitleScreenAndIntro;
extern void **D_80111D44_3E4264_TitleScreenAndIntro;
extern u16 D_80111D4A_3E426A_TitleScreenAndIntro;
extern Object* D_80112148_3E4668_TitleScreenAndIntro;
extern s16 D_80111D52_3E4272_TitleScreenAndIntro;
extern u16 D_80111D60_3E4280_TitleScreenAndIntro;
extern u8 D_800FDBE0_FE7E0;
extern OpUnkTask D_80112678_3E4B98_TitleScreenAndIntro;
extern OpUnkTask D_80112660_3E4B80_TitleScreenAndIntro;
extern OpeningSprSlot D_800FDCA0_FE8A0[];
extern OpeningSprSlot D_80101658_102258[];
extern Process *D_8011265C_3E4B7C_TitleScreenAndIntro;
extern omObjData *D_80112668_3E4B88_TitleScreenAndIntro;
extern s32 D_80111D50_3E4270_TitleScreenAndIntro;
extern UnkColor D_80111D5C_3E427C_TitleScreenAndIntro;
extern Gfx D_80111040_3E3560_TitleScreenAndIntro[];

void func_80102A38_3D4F58_TitleScreenAndIntro(void);
void func_80103054_3D5574_TitleScreenAndIntro(void**, u16, u16);
void func_80103478_3D5998_TitleScreenAndIntro();
s32 func_801038D0_3D5DF0_TitleScreenAndIntro(void);
void func_80105818_3D7D38_TitleScreenAndIntro(void);
void func_80105834_3D7D54_TitleScreenAndIntro(void);
void func_8010D478_3DF998_TitleScreenAndIntro(void);
void func_8010DEA0_3E03C0_TitleScreenAndIntro();
void func_8010DF30_3E0450_TitleScreenAndIntro();
void func_8010F5AC_3E1ACC_TitleScreenAndIntro(void);
void func_8010F988_3E1EA8_TitleScreenAndIntro(void);
Process *func_801059F0_3D7F10_TitleScreenAndIntro(void);
omObjData *func_80102A68_3D4F88_TitleScreenAndIntro(void);
omObjData *func_80102AF8_3D5018_TitleScreenAndIntro(void);
Process *func_8010D3C0_3DF8E0_TitleScreenAndIntro(void);
void func_801038DC_3D5DFC_TitleScreenAndIntro(void);
void func_80110A7C_3E2F9C_TitleScreenAndIntro(omObjData *);
void func_80103498_3D59B8_TitleScreenAndIntro(void);
void func_8010FD28_3E2248_TitleScreenAndIntro(omObjData *);
void func_80102C28_3D5148_TitleScreenAndIntro(omObjData *);
void func_80102DC0_3D52E0_TitleScreenAndIntro(omObjData *);
void func_80102AB4_3D4FD4_TitleScreenAndIntro(omObjData *obj);
void func_80102B44_3D5064_TitleScreenAndIntro(omObjData *obj);
void func_80105A1C_3D7F3C_TitleScreenAndIntro(void);
void func_8010D3EC_3DF90C_TitleScreenAndIntro(void);

s32 func_80102A00_3D4F20_TitleScreenAndIntro(s32 arg0) {
    return 0;
}

void func_80102A08_3D4F28_TitleScreenAndIntro(void) {
    D_8011265C_3E4B7C_TitleScreenAndIntro = func_801059F0_3D7F10_TitleScreenAndIntro();
    D_80112668_3E4B88_TitleScreenAndIntro = func_80102A68_3D4F88_TitleScreenAndIntro();
}

void func_80102A38_3D4F58_TitleScreenAndIntro(void) {
    D_80112668_3E4B88_TitleScreenAndIntro = func_80102AF8_3D5018_TitleScreenAndIntro();
    D_8011265C_3E4B7C_TitleScreenAndIntro = func_8010D3C0_3DF8E0_TitleScreenAndIntro();
}

omObjData *func_80102A68_3D4F88_TitleScreenAndIntro(void) {
    omObjData *obj = omAddObj(0x1001, 16, 0, -1, func_80102AB4_3D4FD4_TitleScreenAndIntro);

    func_80102AB4_3D4FD4_TitleScreenAndIntro(obj);
    return obj;
}

void func_80102AB4_3D4FD4_TitleScreenAndIntro(omObjData *obj) {
    func_80103054_3D5574_TitleScreenAndIntro(0x62, 0, 0x192);
    D_80111D40_3E4260_TitleScreenAndIntro = 0;
    obj->func = func_80102C28_3D5148_TitleScreenAndIntro;
}

omObjData *func_80102AF8_3D5018_TitleScreenAndIntro(void) {
    omObjData *obj = omAddObj(0x1000, 16, 0, -1, func_80102B44_3D5064_TitleScreenAndIntro);

    func_80102B44_3D5064_TitleScreenAndIntro(obj);
    return obj;
}

void func_80102B44_3D5064_TitleScreenAndIntro(omObjData *obj) {
    func_80103054_3D5574_TitleScreenAndIntro(0x62, 1, 0x192);
    D_80111D40_3E4260_TitleScreenAndIntro = 0;
    obj->func = func_80102DC0_3D52E0_TitleScreenAndIntro;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80102B88_3D50A8_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80102BD0_3D50F0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80102BFC_3D511C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80102C28_3D5148_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80102DC0_3D52E0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80102F64_3D5484_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80102FD8_3D54F8_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80103028_3D5548_TitleScreenAndIntro);

s32 func_80103048_3D5568_TitleScreenAndIntro(void) {
    return D_80111D40_3E4260_TitleScreenAndIntro;
}

/* Init graphics frame buffer pool */
void func_80103054_3D5574_TitleScreenAndIntro(void **pool, u16 size, u16 segment) {
    D_80111D44_3E4264_TitleScreenAndIntro = pool;
    D_80111D48_3E4268_TitleScreenAndIntro = size;
    D_80111D4A_3E426A_TitleScreenAndIntro = segment;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80103070_3D5590_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801030A0_3D55C0_TitleScreenAndIntro);

void func_801030D0_3D55F0_TitleScreenAndIntro(void) {
    func_80103498_3D59B8_TitleScreenAndIntro();
    func_801038DC_3D5DFC_TitleScreenAndIntro();
    D_80111D50_3E4270_TitleScreenAndIntro = -1;
}

void func_80103100_3D5620_TitleScreenAndIntro(void) {
    if (D_80112148_3E4668_TitleScreenAndIntro != NULL) {
        func_800271D8_27DD8(D_80112148_3E4668_TitleScreenAndIntro);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010312C_3D564C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801031D0_3D56F0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801033F8_3D5918_TitleScreenAndIntro);

void func_80103478_3D5998_TitleScreenAndIntro(void) {
    func_8008D5D8_8E1D8(D_80111D52_3E4272_TitleScreenAndIntro);
}

void func_80103498_3D59B8_TitleScreenAndIntro(void) {
    D_80111D60_3E4280_TitleScreenAndIntro = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801034A4_3D59C4_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801034C0_3D59E0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801035AC_3D5ACC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010364C_3D5B6C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80103730_3D5C50_TitleScreenAndIntro);

void func_801037D0_3D5CF0_TitleScreenAndIntro(Gfx **dl) {
    gSPDisplayList((*dl)++, D_80111040_3E3560_TitleScreenAndIntro);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, D_80111D5C_3E427C_TitleScreenAndIntro.r, D_80111D5C_3E427C_TitleScreenAndIntro.g, D_80111D5C_3E427C_TitleScreenAndIntro.b, D_80111D5C_3E427C_TitleScreenAndIntro.a);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801038A0_3D5DC0_TitleScreenAndIntro);

s32 func_801038D0_3D5DF0_TitleScreenAndIntro(void) {
    return D_800FDBE0_FE7E0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801038DC_3D5DFC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80103A54_3D5F74_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80103AC0_3D5FE0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80103ADC_3D5FFC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80103B04_3D6024_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80103BD4_3D60F4_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80103BF0_3D6110_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010415C_3D667C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010421C_3D673C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010433C_3D685C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010436C_3D688C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010440C_3D692C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80104448_3D6968_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80104524_3D6A44_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80104564_3D6A84_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801045A4_3D6AC4_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801045CC_3D6AEC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801045F0_3D6B10_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80104614_3D6B34_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80104638_3D6B58_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80104668_3D6B88_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80104690_3D6BB0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80104778_3D6C98_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105204_3D7724_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105234_3D7754_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105280_3D77A0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801053D8_3D78F8_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105460_3D7980_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105504_3D7A24_TitleScreenAndIntro);

void func_801055A0_3D7AC0_TitleScreenAndIntro(s16 model) {
    func_800298A4_2A4A4(model, 4, 4);
}

void func_801055C8_3D7AE8_TitleScreenAndIntro(s16 model) {
    func_800298A4_2A4A4(model, 4, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801055F0_3D7B10_TitleScreenAndIntro);

void func_80105658_3D7B78_TitleScreenAndIntro(BoardResultWork *arg0, f32 x, f32 y, f32 z) {
    arg0->unk_0C.x = x;
    arg0->unk_0C.y = y;
    arg0->unk_0C.z = z;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105668_3D7B88_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105684_3D7BA4_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801056CC_3D7BEC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010571C_3D7C3C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105758_3D7C78_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801057D4_3D7CF4_TitleScreenAndIntro);

void func_80105818_3D7D38_TitleScreenAndIntro(void) {
    D_80112678_3E4B98_TitleScreenAndIntro.obj = NULL;
}

void func_80105824_3D7D44_TitleScreenAndIntro(void) {
}

void func_8010582C_3D7D4C_TitleScreenAndIntro(void) {
}

void func_80105834_3D7D54_TitleScreenAndIntro(void) {
    D_80112678_3E4B98_TitleScreenAndIntro.obj = NULL;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105840_3D7D60_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105880_3D7DA0_TitleScreenAndIntro);

Process *func_801059F0_3D7F10_TitleScreenAndIntro(void) {
    return omAddPrcObj(func_80105A1C_3D7F3C_TitleScreenAndIntro, 0x5000, 0x2000, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105A1C_3D7F3C_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111BF0_3E4110_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111BF4_3E4114_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111BF8_3E4118_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111BFC_3E411C_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C00_3E4120_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C04_3E4124_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C08_3E4128_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C0C_3E412C_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C10_3E4130_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C14_3E4134_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C18_3E4138_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C1C_3E413C_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C20_3E4140_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C24_3E4144_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C28_3E4148_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C2C_3E414C_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C30_3E4150_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C34_3E4154_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C38_3E4158_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C3C_3E415C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80105AB8_3D7FD8_TitleScreenAndIntro);

Process *func_8010D3C0_3DF8E0_TitleScreenAndIntro(void) {
    return omAddPrcObj(func_8010D3EC_3DF90C_TitleScreenAndIntro, 0x5000, 0x2000, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010D3EC_3DF90C_TitleScreenAndIntro);

void func_8010D478_3DF998_TitleScreenAndIntro(void) {
    D_80112660_3E4B80_TitleScreenAndIntro.obj = NULL;
}

omObjData *func_8010D484_3DF9A4_TitleScreenAndIntro(void) {
    return D_80112660_3E4B80_TitleScreenAndIntro.obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010D490_3DF9B0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010D684_3DFBA4_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010D778_3DFC98_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010D7C8_3DFCE8_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010D95C_3DFE7C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010DA5C_3DFF7C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010DB5C_3E007C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010DCA4_3E01C4_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010DE00_3E0320_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010DEA0_3E03C0_TitleScreenAndIntro);

void func_8010DF30_3E0450_TitleScreenAndIntro(void) {
    while (TRUE) {
        func_8010DEA0_3E03C0_TitleScreenAndIntro();
        HuPrcVSleep();
    }
}

void func_8010DF5C_3E047C_TitleScreenAndIntro(void) {
    func_8010DEA0_3E03C0_TitleScreenAndIntro();
    omAddPrcObj(func_8010DF30_3E0450_TitleScreenAndIntro, 0x1001, 0, 0);
}

void func_8010DF90_3E04B0_TitleScreenAndIntro(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010DF98_3E04B8_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E008_3E0528_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C58_3E4178_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C6C_3E418C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E0C4_3E05E4_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E154_3E0674_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E210_3E0730_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E2A0_3E07C0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E320_3E0840_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111C80_3E41A0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E408_3E0928_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111CA8_3E41C8_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111CBC_3E41DC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E4C8_3E09E8_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E5B0_3E0AD0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E670_3E0B90_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010E8C0_3E0DE0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010EB08_3E1028_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010EB88_3E10A8_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010ED80_3E12A0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010EFBC_3E14DC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010F074_3E1594_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010F1D0_3E16F0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010F328_3E1848_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010F3F4_3E1914_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010F540_3E1A60_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010F5AC_3E1ACC_TitleScreenAndIntro);

void func_8010F95C_3E1E7C_TitleScreenAndIntro(void) {
    omAddPrcObj(func_8010F5AC_3E1ACC_TitleScreenAndIntro, 1000, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010F988_3E1EA8_TitleScreenAndIntro);

void func_8010FAB4_3E1FD4_TitleScreenAndIntro(void) {
    omAddPrcObj(func_8010F988_3E1EA8_TitleScreenAndIntro, 1000, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010FAE0_3E2000_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010FB2C_3E204C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010FBD4_3E20F4_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010FC98_3E21B8_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010FD28_3E2248_TitleScreenAndIntro);

void func_8010FE44_3E2364_TitleScreenAndIntro(void) {
    omAddObj(6, 0, 0, -1, func_8010FD28_3E2248_TitleScreenAndIntro)->rot.x = 0.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8010FE7C_3E239C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801100B0_3E25D0_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111D18_3E4238_TitleScreenAndIntro);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", D_80111D24_3E4244_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110238_3E2758_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110354_3E2874_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801103FC_3E291C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_8011058C_3E2AAC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110708_3E2C28_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110888_3E2DA8_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110964_3E2E84_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_801109F4_3E2F14_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110A58_3E2F78_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110A7C_3E2F9C_TitleScreenAndIntro);

void func_80110AE4_3E3004_TitleScreenAndIntro(void) {
    omAddObj(6, 0, 0, -1, func_80110A7C_3E2F9C_TitleScreenAndIntro);
}

void func_80110B18_3E3038_TitleScreenAndIntro(s32 index) {
    if (D_800FDCA0_FE8A0[index].unk01 != 0xFF) {
        func_8003E888_3F488(D_800FDCA0_FE8A0[index].unk01);
        func_8003E888_3F488(D_80101658_102258[index].unk01);
        D_800FDCA0_FE8A0[index].unk01 = 0xFF;
    }
}

void func_80110B84_3E30A4_TitleScreenAndIntro(s32 index) {
    if (D_800FDCA0_FE8A0[index].id != 0xFF) {
        func_8003E888_3F488(D_800FDCA0_FE8A0[index].id);
        func_8003E888_3F488(D_80101658_102258[index].id);
        D_800FDCA0_FE8A0[index].id = 0xFF;
    }
}

void func_80110BF0_3E3110_TitleScreenAndIntro(s16 model, s16 arg1, s32 arg2) {
    func_80025384_25F84(model, 1, arg1, arg2);
}

void func_80110C20_3E3140_TitleScreenAndIntro(s16 model, s16 arg1, s32 arg2) {
    func_80025384_25F84(model, 2, arg1, arg2);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110C50_3E3170_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110CAC_3E31CC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110CCC_3E31EC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110D64_3E3284_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110D8C_3E32AC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110DDC_3E32FC_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110E30_3E3350_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110E60_3E3380_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110EEC_3E340C_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110F68_3E3488_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4F20", func_80110FBC_3E34DC_TitleScreenAndIntro);
