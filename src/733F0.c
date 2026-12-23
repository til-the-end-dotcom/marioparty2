#include "common.h"

extern Process *D_800FA6E0_FB2E0;

void func_80072874_73474(void);

INCLUDE_ASM("asm/nonmatchings/733F0", func_800727F0_733F0);

void func_80072834_73434(void) {
    D_800FA6E0_FB2E0 = omAddPrcObj(func_80072874_73474, 0x3FFF, 0x800, 0);
    omPrcSetStatBit(D_800FA6E0_FB2E0, 0xA0);
}

INCLUDE_ASM("asm/nonmatchings/733F0", func_80072874_73474);

INCLUDE_ASM("asm/nonmatchings/733F0", func_80072E20_73A20);

INCLUDE_ASM("asm/nonmatchings/733F0", func_80072E58_73A58);
