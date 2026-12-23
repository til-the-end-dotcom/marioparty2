#include "common.h"

void func_80072874_73474(void);

extern Process *D_800FA6E0_FB2E0;
extern s16 D_8010276A_10336A;
extern s16 D_800FCE82_FDA82;

INCLUDE_ASM("asm/nonmatchings/733F0", func_800727F0_733F0);

void func_80072834_73434(void) {
    D_800FA6E0_FB2E0 = omAddPrcObj(func_80072874_73474, 0x3FFF, 0x800, 0);
    omPrcSetStatBit(D_800FA6E0_FB2E0, 0xA0);
}

INCLUDE_ASM("asm/nonmatchings/733F0", func_80072874_73474);

void func_80072E20_73A20(void) {
    SprKill(D_8010276A_10336A);
    SprAnimKill(D_800FCE82_FDA82);
    omDelPrcObj(D_800FA6E0_FB2E0);
}

INCLUDE_ASM("asm/nonmatchings/733F0", func_80072E58_73A58);
