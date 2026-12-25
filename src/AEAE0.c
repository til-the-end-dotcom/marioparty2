/* libultra: io/sprawwrite.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/siint.h"

s32 __osSpRawWriteIo(u32 devAddr, u32 data) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    IO_WRITE(devAddr, data);
    return 0;
}
