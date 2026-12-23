#include "common.h"

s32 __osSpRawReadIo(u32 devAddr, u32 *data) {
    if (func_800B0550_B1150()) {
        return -1;
    }
    *data = IO_READ(devAddr);
    return 0;
}
