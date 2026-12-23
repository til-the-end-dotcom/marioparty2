#include "common.h"
#include "game/board.h"

extern s32 D_80108248_2F7178_name_46;
extern s32 D_80108238_2F7168_name_46[2];

void func_80106038_2F4F68_name_46(omObjData *obj);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_801052BC_2F41EC_name_46(omObjData *obj);
void func_80069764_6A364(s16 arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80102800_2F1730_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_801029F8_2F1928_name_46);

void func_80102C2C_2F1B5C_name_46(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80102C80_2F1BB0_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_80108080_2F6FB0_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_8010808C_2F6FBC_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80102D0C_2F1C3C_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080A8_2F6FD8_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80104880_2F37B0_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80104C88_2F3BB8_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80104DF0_2F3D20_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80104EB0_2F3DE0_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_801051E8_2F4118_name_46);

void func_80105280_2F41B0_name_46(void) {
    omAddObj(0x10, 0, 0, -1, func_801052BC_2F41EC_name_46);
    func_80069764_6A364(60);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_801052BC_2F41EC_name_46);

void func_80105314_2F4244_name_46(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80105368_2F4298_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_801053F8_2F4328_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080B4_2F6FE4_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80105488_2F43B8_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080C0_2F6FF0_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080D8_2F7008_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080E8_2F7018_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80105754_2F4684_name_46);

void func_80105FD0_2F4F00_name_46(void) {
    omObjData *obj = omAddObj(0x10, 0, 0, -1, func_80106038_2F4F68_name_46);
    s32 *work = func_80027154_27D54(sizeof(s32) * 2, 0x7918);

    obj->data = work;
    work[1] = 0;
    D_80108238_2F7168_name_46[0] = -1;
    D_80108238_2F7168_name_46[1] = -1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80106038_2F4F68_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80106470_2F53A0_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080F8_2F7028_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_80108178_2F70A8_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_80108188_2F70B8_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_8010675C_2F568C_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80106D8C_2F5CBC_name_46);

s32 func_80106F2C_2F5E5C_name_46(void) {
    return D_80108248_2F7178_name_46;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80106F38_2F5E68_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_801070C8_2F5FF8_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_80108198_2F70C8_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801081AC_2F70DC_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107158_2F6088_name_46);

void func_801073EC_2F631C_name_46(s16 group) {
    s16 i;

    for (i = 0; i < 6; i++) {
        SprAttrSet(group, i, 0x8000);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107448_2F6378_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107644_2F6574_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_801076B4_2F65E4_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107850_2F6780_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107978_2F68A8_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107C44_2F6B74_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107D00_2F6C30_name_46);
