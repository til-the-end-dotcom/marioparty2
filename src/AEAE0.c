#include "common.h"

s32 __osSpRawWriteIo(u32 devAddr, u32 data) {
    if (func_800B0550_B1150()) {
        return -1;
    }
    IO_WRITE(devAddr, data);
    return 0;
}
