#include "common.h"
#include "game/board.h"

extern s32 D_80109DE8_2C7D68_PirateDuel;

void func_80069764_6A364(s16 arg0);
void func_801055E8_2C3568_PirateDuel(omObjData *obj);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80102800_2C0780_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_8010298C_2C090C_PirateDuel);

void func_80102BC0_2C0B40_PirateDuel(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80102C14_2C0B94_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109BC0_2C7B40_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109BCC_2C7B4C_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109BD8_2C7B58_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80102CA0_2C0C20_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109BFC_2C7B7C_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80104B88_2C2B08_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80104FB4_2C2F34_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_8010511C_2C309C_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801051DC_2C315C_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80105514_2C3494_PirateDuel);

void func_801055AC_2C352C_PirateDuel(void) {
    func_80069764_6A364(60);
    omAddObj(0x10, 0, 0, -1, func_801055E8_2C3568_PirateDuel);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801055E8_2C3568_PirateDuel);

void func_80105640_2C35C0_PirateDuel(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80105694_2C3614_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80105724_2C36A4_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C08_2C7B88_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801057B4_2C3734_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C14_2C7B94_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C2C_2C7BAC_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C3C_2C7BBC_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80105A80_2C3A00_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801062FC_2C427C_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C4C_2C7BCC_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C58_2C7BD8_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801064E8_2C4468_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80106B5C_2C4ADC_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80106E08_2C4D88_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C68_2C7BE8_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109CE8_2C7C68_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109CF8_2C7C78_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801070F4_2C5074_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80107724_2C56A4_PirateDuel);

s32 func_801078C4_2C5844_PirateDuel(void) {
    return D_80109DE8_2C7D68_PirateDuel;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801078D0_2C5850_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80107D00_2C5C80_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80107E20_2C5DA0_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80108000_2C5F80_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80108384_2C6304_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801086B0_2C6630_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D08_2C7C88_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D20_2C7CA0_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D38_2C7CB8_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D50_2C7CD0_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801088FC_2C687C_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80108F98_2C6F18_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D68_2C7CE8_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109040_2C6FC0_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_8010913C_2C70BC_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109214_2C7194_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109344_2C72C4_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801093D8_2C7358_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801094D4_2C7454_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109648_2C75C8_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109780_2C7700_PirateDuel);
