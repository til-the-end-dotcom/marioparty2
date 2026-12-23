#include "common.h"
#include "engine/graphics.h"
#include "types.h"

extern u16 D_8010163C_10223C[];
void func_80108130_20B4D0_PlatformPeril(s32 arg0);

void func_80108130_20B4D0_PlatformPeril(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 & 0xFF;
    D_800F870C_F930C[temp_a0] = 0;
    D_800FDC94_FE894[temp_a0] = 0;
    D_800F9D24_FA924[temp_a0] = 0;
    D_8010163C_10223C[temp_a0] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/20B4D0", func_8010816C_20B50C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/20B4D0", func_8010826C_20B60C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/20B4D0", func_801084FC_20B89C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/20B4D0", func_801086A8_20BA48_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/20B4D0", func_801089AC_20BD4C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/20B4D0", func_80108CB0_20C050_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/20B4D0", func_80108E78_20C218_PlatformPeril);
