#include "common.h"
#include "types.h"

extern s32 D_8010A790_14C120_RainbowRun;

s32 func_80105F4C_1478DC_RainbowRun(u32 seed);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_801057F0_147180_RainbowRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_80105870_147200_RainbowRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_80105978_147308_RainbowRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_801059F0_147380_RainbowRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_80105A74_147404_RainbowRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_80105C40_1475D0_RainbowRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_80105E38_1477C8_RainbowRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_80105ED4_147864_RainbowRun);

s32 func_80105F4C_1478DC_RainbowRun(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= func_800A4890_A5490();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

void func_80106020_1479B0_RainbowRun(void) {
    D_8010A790_14C120_RainbowRun = func_80105F4C_1478DC_RainbowRun(D_8010A790_14C120_RainbowRun);
}
