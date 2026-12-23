#include "common.h"
s32 func_800A86B0_A92B0(void);
extern u8 D_800CDE40_CEA40;

s32 osAiSetNextBuffer(void *bufPtr, u32 size) {
    char *bptr;

    if (func_800A86B0_A92B0()) {
        return -1;
    }
    bptr = bufPtr;
    if (D_800CDE40_CEA40 != 0) {
        bptr -= 0x2000;
    }
    if ((((u32)bufPtr + size) & 0x1FFF) == 0) {
        D_800CDE40_CEA40 = 1;
    } else {
        D_800CDE40_CEA40 = 0;
    }
    IO_WRITE(AI_DRAM_ADDR_REG, osVirtualToPhysical(bptr));
    IO_WRITE(AI_LEN_REG, size);
    return 0;
}
