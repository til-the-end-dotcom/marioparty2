#include "common.h"
#include "types.h"

u32 __osSpGetStatus(void) {
    return IO_READ(SP_STATUS_REG);
}

void __osSpSetStatus(u32 data) {
    IO_WRITE(SP_STATUS_REG, data);
}

INCLUDE_ASM("asm/nonmatchings/AE9B0", __osSpSetPc);

INCLUDE_ASM("asm/nonmatchings/AE9B0", __osSpRawStartDma);
