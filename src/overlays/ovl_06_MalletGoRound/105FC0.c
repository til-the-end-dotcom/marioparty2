#include "common.h"
#include "types.h"

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_80108510_10BCD0_MalletGoRound);

extern s32 D_801084A8_10BC68_MalletGoRound;
extern s8 D_801084BC_10BC7C_MalletGoRound;

s32 func_801054D4_108C94_MalletGoRound(u32 seed);
void func_801083F8_10BBB8_MalletGoRound(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80102800_105FC0_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80102C14_1063D4_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80102CAC_10646C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801037B0_106F70_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80103DB4_107574_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80103E7C_10763C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80103F78_107738_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_80108530_10BCF0_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_80108544_10BD04_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_80108558_10BD18_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801042D4_107A94_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80104BC8_108388_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801050B0_108870_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801050F0_1088B0_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80105168_108928_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80105224_1089E4_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80105284_108A44_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80105308_108AC8_MalletGoRound);

s32 func_801054D4_108C94_MalletGoRound(u32 seed) {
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

void func_801055A8_108D68_MalletGoRound(void) {
    D_801084A8_10BC68_MalletGoRound = func_801054D4_108C94_MalletGoRound(D_801084A8_10BC68_MalletGoRound);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801055D0_108D90_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_801085B0_10BD70_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_801085DC_10BD9C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80105630_108DF0_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80105EEC_1096AC_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801062EC_109AAC_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80106C7C_10A43C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801079EC_10B1AC_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80107F50_10B710_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801082A8_10BA68_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801083D8_10BB98_MalletGoRound);

void func_801083F8_10BBB8_MalletGoRound(void) {
    D_801084BC_10BC7C_MalletGoRound = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80108404_10BBC4_MalletGoRound);
