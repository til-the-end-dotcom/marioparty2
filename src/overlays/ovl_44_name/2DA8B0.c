#include "common.h"
#include "game/board.h"

extern s32 D_80108EE8_2E0F98_name_44;

void func_801088A4_2E0954_name_44(omObjData *obj);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80105BB8_2DDC68_name_44(omObjData *obj);
void func_80069764_6A364(s16 arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80102800_2DA8B0_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_8010298C_2DAA3C_name_44);

void func_80102C20_2DACD0_name_44(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80102C74_2DAD24_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108BD0_2E0C80_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108BDC_2E0C8C_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108BE8_2E0C98_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108C00_2E0CB0_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108C80_2E0D30_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108C8C_2E0D3C_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80102D00_2DADB0_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108CE8_2E0D98_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80105158_2DD208_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80105584_2DD634_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801056EC_2DD79C_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801057AC_2DD85C_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80105AE4_2DDB94_name_44);

void func_80105B7C_2DDC2C_name_44(void) {
    omAddObj(0x10, 0, 0, -1, func_80105BB8_2DDC68_name_44);
    func_80069764_6A364(60);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80105BB8_2DDC68_name_44);

void func_80105C10_2DDCC0_name_44(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80105C64_2DDD14_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80105CF4_2DDDA4_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108CF4_2E0DA4_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80105D84_2DDE34_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108D00_2E0DB0_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108D18_2E0DC8_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108D28_2E0DD8_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80106050_2DE100_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801068CC_2DE97C_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80106C24_2DECD4_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80106F1C_2DEFCC_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108D38_2E0DE8_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108DB8_2E0E68_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108DC8_2E0E78_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80107208_2DF2B8_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80107838_2DF8E8_name_44);

s32 func_801079D8_2DFA88_name_44(void) {
    return D_80108EE8_2E0F98_name_44;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801079E4_2DFA94_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80107B1C_2DFBCC_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108DD8_2E0E88_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108E08_2E0EB8_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108E38_2E0EE8_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80107BF4_2DFCA4_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80107F28_2DFFD8_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_8010838C_2E043C_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108E50_2E0F00_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108E64_2E0F14_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801085BC_2E066C_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80108750_2E0800_name_44);

void func_80108870_2E0920_name_44(void) {
    omAddObj(0x10, 0, 0, -1, func_801088A4_2E0954_name_44);
}

void func_801088A4_2E0954_name_44(omObjData *obj) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801088AC_2E095C_name_44);
