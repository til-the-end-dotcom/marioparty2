#include "common.h"

extern void (*D_800DF4B0_E00B0)(void);

INCLUDE_ASM("asm/nonmatchings/45400", func_80044800_45400);

void func_80044D98_45998(void (*arg0)(void)) {
    D_800DF4B0_E00B0 = arg0;
}

void func_80044DA4_459A4(void) {
    D_800DF4B0_E00B0();
}
