#include "common.h"
#include "types.h"

INCLUDE_ASM("asm/nonmatchings/AE970", func_800ADD70_AE970);

INCLUDE_ASM("asm/nonmatchings/AE970", __osSetWatchLo);

s32 __osSpDeviceBusy(void) {
    register u32 stat = IO_READ(SP_STATUS_REG);

    if (stat & (SP_STATUS_DMA_BUSY | SP_STATUS_DMA_FULL | SP_STATUS_IO_FULL)) {
        return 1;
    } else {
        return 0;
    }
}
