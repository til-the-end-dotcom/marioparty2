#include "common.h"
#include "types.h"

extern s32 D_8010A790_14C120_RainbowRun;
extern s8 D_8010A778_14C108_RainbowRun;

s32 func_80105F4C_1478DC_RainbowRun(u32 seed);
u32 func_800A4890_A5490(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_801057F0_147180_RainbowRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0F_RainbowRun/147180", func_80105870_147200_RainbowRun);

void func_80105978_147308_RainbowRun(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        if (D_8010A778_14C108_RainbowRun == 0) {
            InitFadeOut(0, 20);
            D_8010A778_14C108_RainbowRun = 1;
        } else if (func_8008F618_90218() == 0) {
            func_800794A8_7A0A8(40);
            func_80069770_6A370();
            omOvlReturnEx(1);
        }
    }
}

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
