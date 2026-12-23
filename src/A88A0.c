#include "common.h"
#include "types.h"

extern u8 D_800F921C_F9E1C;
extern u8 D_800F921D_F9E1D;
extern u8 D_800F921E_F9E1E;
extern u8 D_800F921F_F9E1F;
extern u8 D_800F9220_F9E20;
extern u8 D_800FCE0C_FDA0C;
extern u8 D_800FCE0D_FDA0D;
extern u8 D_800FCE0E_FDA0E;
extern u8 D_800FCE0F_FDA0F;
extern u8 D_800FCE10_FDA10;

u32 func_800A7CA0_A88A0(void) {
    vu32 *ptr;
    u32 size = 0x400000;
    u32 data0;
    u32 data1;

    while (size < 0x800000) {
        ptr = (vu32 *)(0xA0000000 + size);
        data0 = *ptr;
        data1 = ptr[0x100000 / 4 - 1];
        *ptr ^= ~0;
        ptr[0x100000 / 4 - 1] ^= ~0;
        if ((*ptr != (data0 ^ ~0)) || (ptr[0x100000 / 4 - 1] != (data1 ^ ~0))) {
            return size;
        }
        *ptr = data0;
        ptr[0x100000 / 4 - 1] = data1;
        size += 0x100000;
    }
    return size;
}

INCLUDE_ASM("asm/nonmatchings/A88A0", __osInitialize_common);

void createSpeedParam(void) {
    D_800FCE0C_FDA0C = 7;
    D_800FCE0D_FDA0D = *(vu32 *)0xA4600014;
    D_800FCE10_FDA10 = *(vu32 *)0xA4600018;
    D_800FCE0E_FDA0E = *(vu32 *)0xA460001C;
    D_800FCE0F_FDA0F = *(vu32 *)0xA4600020;
    D_800F921C_F9E1C = 7;
    D_800F921D_F9E1D = *(vu32 *)0xA4600024;
    D_800F9220_F9E20 = *(vu32 *)0xA4600028;
    D_800F921E_F9E1E = *(vu32 *)0xA460002C;
    D_800F921F_F9E1F = *(vu32 *)0xA4600030;
}
