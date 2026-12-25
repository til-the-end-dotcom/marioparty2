/* libultra: io/si.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"

// Libultra __osSiDeviceBusy.
s32 __osSiDeviceBusy(void) {
    register u32 stat = IO_READ(SI_STATUS_REG);

    if (stat & (SI_STATUS_DMA_BUSY | SI_STATUS_RD_BUSY)) {
        return 1;
    } else {
        return 0;
    }
}
