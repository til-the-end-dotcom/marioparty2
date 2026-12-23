#include "common.h"

extern u16 D_800DF650_E0250;

INCLUDE_ASM("asm/nonmatchings/4A500", func_80049900_4A500);

INCLUDE_ASM("asm/nonmatchings/4A500", func_80049A38_4A638);

INCLUDE_ASM("asm/nonmatchings/4A500", func_80049B2C_4A72C);

INCLUDE_ASM("asm/nonmatchings/4A500", func_80049ED4_4AAD4);

INCLUDE_ASM("asm/nonmatchings/4A500", func_80049F90_4AB90);

void func_80049FA0_4ABA0(void) {
    D_800DF650_E0250 = 0;
}
