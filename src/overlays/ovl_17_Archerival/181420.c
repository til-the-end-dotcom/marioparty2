#include "common.h"
#include "engine/graphics.h"
#include "types.h"

void func_801070A8_185CC8_Archerival(void);

void func_80102800_181420_Archerival(void) {
    func_801070A8_185CC8_Archerival();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010281C_18143C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801028A0_1814C0_Archerival);

void func_801029B8_1815D8_Archerival(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801029C0_1815E0_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80102B78_181798_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80102BC0_1817E0_Archerival);

void func_80102EE4_181B04_Archerival(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80102EEC_181B0C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80102F64_181B84_Archerival);

f32 func_80102FA0_181BC0_Archerival(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801030F0_181D10_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103458_182078_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103660_182280_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801036C8_1822E8_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103704_182324_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801037C4_1823E4_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801038B4_1824D4_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103C1C_18283C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103CF0_182910_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103D7C_18299C_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107660_186280_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107674_186294_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107688_1862A8_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_8010769C_1862BC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076B0_1862D0_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076C4_1862E4_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076DC_1862FC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076F0_186310_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_8010770C_18632C_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107720_186340_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107734_186354_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107744_186364_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107754_186374_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107760_186380_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_8010776C_18638C_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107778_186398_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107784_1863A4_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107790_1863B0_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801040B0_182CD0_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801077B8_1863D8_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", jtbl_801077D0_1863F0_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80104AEC_18370C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010506C_183C8C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105180_183DA0_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801077E8_186408_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010520C_183E2C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010549C_1840BC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801077F0_186410_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105878_184498_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105C84_1848A4_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105DD0_1849F0_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801077F8_186418_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105E38_184A58_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106064_184C84_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010618C_184DAC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107828_186448_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801061F4_184E14_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801063FC_18501C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801064BC_1850DC_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801066C0_1852E0_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010687C_18549C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010691C_18553C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010697C_18559C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106A30_185650_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106A70_185690_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106AE4_185704_Archerival);

void func_80106BDC_1857FC_Archerival(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106C00_185820_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106C80_1858A0_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106CD8_1858F8_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106FCC_185BEC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107860_186480_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801070A8_185CC8_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801072E0_185F00_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80107364_185F84_Archerival);
