/* libultra: io/ai.c (Mario Party 3: src/2.0L). */
#include "common.h"

// Libultra __osAiDeviceBusy.
s32 __osAiDeviceBusy(void) {
    register s32 status = IO_READ(AI_STATUS_REG);

    if (status & AI_STATUS_FIFO_FULL) {
        return TRUE;
    } else {
        return FALSE;
    }
}
