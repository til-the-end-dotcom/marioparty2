/* libultra: io/sprawread.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/siint.h"

s32 __osSpRawReadIo(u32 devAddr, u32 *data) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    *data = IO_READ(devAddr);
    return 0;
}
