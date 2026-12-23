#include "common.h"

extern s8 D_80106F60_16FEA0_ShockDropOrRoll;

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_80106F90_16FED0_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80102800_16B740_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80102EC8_16BE08_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80102F54_16BE94_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80102FE4_16BF24_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_8010306C_16BFAC_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80103100_16C040_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_801038C4_16C804_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_80106FA4_16FEE4_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_80106FD8_16FF18_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_80106FE8_16FF28_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80103FE8_16CF28_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_80106FF0_16FF30_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_80106FF8_16FF38_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_801044BC_16D3FC_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_80107000_16FF40_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80104784_16D6C4_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80104B98_16DAD8_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80104E24_16DD64_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_80107078_16FFB8_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_801070CC_17000C_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_801070D4_170014_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80105920_16E860_ShockDropOrRoll);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", D_80107104_170044_ShockDropOrRoll);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80105E90_16EDD0_ShockDropOrRoll);

void func_80105ED0_16EE10_ShockDropOrRoll(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        if (D_80106F60_16FEA0_ShockDropOrRoll == 0) {
            InitFadeOut(0, 20);
            D_80106F60_16FEA0_ShockDropOrRoll = 1;
        } else if (func_8008F618_90218() == 0) {
            func_800794A8_7A0A8(40);
            func_80069770_6A370();
            omOvlReturnEx(1);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_ShockDropOrRoll/16B740", func_80105F48_16EE88_ShockDropOrRoll);
