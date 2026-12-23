#include "common.h"

void func_800172F0_17EF0(void) {
    s16 i;
    for (i = 0; i < MAXCONTROLLERS; ++i) {
        D_80101504_102104[i] =
            D_800FD434_FE034[i] =
                D_800F6098_F6C98[i] =
                    D_800FC9E0_FD5E0[i] =
                        D_800FD2AC_FDEAC[i] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/17EF0", func_8001736C_17F6C);
