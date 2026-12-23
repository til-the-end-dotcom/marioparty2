#include "common.h"
#include "game/board.h"

extern s32 D_80108CF0_325330_name_4A;

void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_801061C4_322804_name_4A(omObjData *obj);
void func_80069764_6A364(s16 arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80102800_31EE40_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_8010298C_31EFCC_name_4A);

void func_80102BC0_31F200_name_4A(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80102C14_31F254_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108AF0_325130_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108AF8_325138_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B0C_32514C_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B20_325160_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B34_325174_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B40_325180_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B4C_32518C_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80102CA0_31F2E0_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_801057C8_321E08_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B78_3251B8_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80105B90_3221D0_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80105CF8_322338_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80105DB8_3223F8_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_801060F0_322730_name_4A);

void func_80106188_3227C8_name_4A(void) {
    omAddObj(0x10, 0, 0, -1, func_801061C4_322804_name_4A);
    func_80069764_6A364(60);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_801061C4_322804_name_4A);

void func_8010621C_32285C_name_4A(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80106270_3228B0_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80106300_322940_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B7C_3251BC_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80106390_3229D0_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B88_3251C8_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108BA0_3251E0_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108BB0_3251F0_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_8010665C_322C9C_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80106ED8_323518_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108BC0_325200_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80107224_323864_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_801075B0_323BF0_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_8010762C_323C6C_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108BE0_325220_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108C60_3252A0_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108C70_3252B0_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80107918_323F58_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80107F3C_32457C_name_4A);

s32 func_801080DC_32471C_name_4A(void) {
    return D_80108CF0_325330_name_4A;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_801080E8_324728_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_8010828C_3248CC_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80108394_3249D4_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80108468_324AA8_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80108540_324B80_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80108780_324DC0_name_4A);
