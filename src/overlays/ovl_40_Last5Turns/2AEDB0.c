#include "common.h"

void func_8010481C_2B0DCC_Last5Turns(omObjData *);
void func_80104864_2B0E14_Last5Turns(omObjData *obj);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_80102800_2AEDB0_Last5Turns);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_8010294C_2AEEFC_Last5Turns);

void func_80102C40_2AF1F0_Last5Turns(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_80102C94_2AF244_Last5Turns);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", D_80104A60_2B1010_Last5Turns);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", D_80104A70_2B1020_Last5Turns);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", D_80104A80_2B1030_Last5Turns);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", D_80104A90_2B1040_Last5Turns);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", D_80104AA8_2B1058_Last5Turns);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", D_80104AC0_2B1070_Last5Turns);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_80102D20_2AF2D0_Last5Turns);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", D_80104ACC_2B107C_Last5Turns);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", D_80104ADC_2B108C_Last5Turns);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", D_80104AEC_2B109C_Last5Turns);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_80103B98_2B0148_Last5Turns);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_80103D60_2B0310_Last5Turns);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_801041B4_2B0764_Last5Turns);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_8010431C_2B08CC_Last5Turns);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_80104404_2B09B4_Last5Turns);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_80104418_2B09C8_Last5Turns);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_80104750_2B0D00_Last5Turns);

void func_801047E8_2B0D98_Last5Turns(void) {
    omAddObj(16, 0, 0, -1, func_8010481C_2B0DCC_Last5Turns);
}

void func_8010481C_2B0DCC_Last5Turns(omObjData *obj) {
    if (func_800696E4_6A2E4() == 0) {
        InitFadeOut(0, 20);
        func_800794A8_7A0A8(45);
        obj->func = func_80104864_2B0E14_Last5Turns;
    }
}

void func_80104864_2B0E14_Last5Turns(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_801048B8_2B0E68_Last5Turns);
