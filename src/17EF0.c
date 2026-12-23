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

void func_8001736C_17F6C(void) {
    s16 i;
    s32 temp_v0_3;
    s32 temp_v0_5;
    u16 var_a2;
    s8 temp_v0_2;
    s8 temp_v0_4;

    for (i = 0; i < MAXCONTROLLERS; ++i) {
        D_800FD434_FE034[i] = D_80101504_102104[i];
        var_a2 = D_800F9D24_FA924[i];
        temp_v0_2 = D_800F870C_F930C[i];
        temp_v0_3 = ((temp_v0_2 >> 7) | 1);

        if (((temp_v0_2 * temp_v0_3) - 0x1E) > 0) {
            if (temp_v0_3 > 0) {
                var_a2 = (var_a2 & 0xFDFF) | 0x100;
            } else {
                var_a2 = (var_a2 & 0xFEFF) | 0x200;
            }
        }

        temp_v0_4 = D_800FDC94_FE894[i];
        temp_v0_5 = ((temp_v0_4 >> 7) | 1);

        if (((temp_v0_4 * temp_v0_5) - 0x1E) > 0) {
            if (temp_v0_5 > 0) {
                var_a2 = (var_a2 & 0xFBFF) | 0x800;
            } else {
                var_a2 = (var_a2 & 0xF7FF) | 0x400;
            }
        }

        D_80101504_102104[i] = var_a2;
        D_800F6098_F6C98[i] = var_a2 & (var_a2 ^ D_800FD434_FE034[i]);

        if ((var_a2 & 0xFFFF) != D_800FD434_FE034[i]) {
            D_800FD2AC_FDEAC[i] = 0xF;
            D_800FC9E0_FD5E0[i] = D_800F6098_F6C98[i];
        } else {
            if (D_800FD2AC_FDEAC[i] > 0) {
                D_800FD2AC_FDEAC[i] = D_800FD2AC_FDEAC[i] - 1;
                D_800FC9E0_FD5E0[i] = D_800F6098_F6C98[i];
            } else {
                D_800FD2AC_FDEAC[i] = 5;
                D_800FC9E0_FD5E0[i] = var_a2;
            }
        }
    }
}
