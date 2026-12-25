/* libultra: io/sp.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"

s32 __osSpDeviceBusy(void) {
    register u32 stat = IO_READ(SP_STATUS_REG);

    if (stat & (SP_STATUS_DMA_BUSY | SP_STATUS_DMA_FULL | SP_STATUS_IO_FULL)) {
        return 1;
    } else {
        return 0;
    }
}
