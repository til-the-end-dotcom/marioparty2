#include "common.h"
#include "game/mgplayer.h"

extern Vec D_80106F9C_13CCCC_HotBobOmb;
extern Vec D_80106FBC_13CCEC_HotBobOmb;
extern Vec D_80106FD8_13CD08_HotBobOmb;
extern s32 D_80106C30_13C960_HotBobOmb;
extern omObjData *D_80106ED4_13CC04_HotBobOmb;

void func_80102D8C_138ABC_HotBobOmb(omObjData *);
void func_8010349C_1391CC_HotBobOmb(omObjData *);
void func_80105124_13AE54_HotBobOmb(omObjData *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80102800_138530_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_801028D4_138604_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80102A28_138758_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80102A74_1387A4_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80102B30_138860_HotBobOmb);

void func_80102CD4_138A04_HotBobOmb(void) {
    func_80020260_20E60(0, &D_80106F9C_13CCCC_HotBobOmb, &D_80106FBC_13CCEC_HotBobOmb, &D_80106FD8_13CD08_HotBobOmb);
    func_800203DC_20FDC(0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80102D10_138A40_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80102D8C_138ABC_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80102DCC_138AFC_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80102E94_138BC4_HotBobOmb);

void func_80102FF0_138D20_HotBobOmb(omObjData *obj) {
    obj->model[0] = func_80018A30_19630(0x1C0001, 0x28D);
    obj->func = func_80102D8C_138ABC_HotBobOmb;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80103034_138D64_HotBobOmb);

void func_8010322C_138F5C_HotBobOmb(void) {
    s32 i;

    D_80106C30_13C960_HotBobOmb = 0;
    D_800FC87A_FD47A = 0;
    for (i = 0; i < 4; i++) {
        D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(2, 1, 20, -1, func_8010349C_1391CC_HotBobOmb);
    }
    D_80106ED4_13CC04_HotBobOmb = omAddObj(2, 12, 10, -1, func_80105124_13AE54_HotBobOmb);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_801032EC_13901C_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_8010349C_1391CC_HotBobOmb);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", D_80106C90_13C9C0_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_801037D0_139500_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_801045B0_13A2E0_HotBobOmb);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", D_80106CE0_13CA10_HotBobOmb);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", D_80106D70_13CAA0_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80104674_13A3A4_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80104790_13A4C0_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80104A50_13A780_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80104CD4_13AA04_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80104D80_13AAB0_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80104E34_13AB64_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80104F7C_13ACAC_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80105124_13AE54_HotBobOmb);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", D_80106DD4_13CB04_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_801056C8_13B3F8_HotBobOmb);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0D_HotBobOmb/138530", func_80106750_13C480_HotBobOmb);
