#include "common.h"

INCLUDE_ASM("asm/nonmatchings/A67D0", __osSetSR);

INCLUDE_ASM("asm/nonmatchings/A67D0", osSpTaskLoad);

void osSpTaskStartGo(OSTask *tp) {
    while (__osSpDeviceBusy()) {
    }
    __osSpSetStatus(SP_SET_INTR_BREAK | SP_CLR_SSTEP | SP_CLR_BROKE | SP_CLR_HALT);
}
