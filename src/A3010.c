/* libultra: io/contsetch.c and os/virtualtophysical.c. Mario Party 3: src/2.0L. */
#include "common.h"
#include "types.h"
#include "PR/siint.h"
#include "PR/controller.h"
#include "PR/osint.h"




s32 osContSetCh(u8 ch) {
    s32 ret = 0;

    osSiGetAccess();
    if (ch > MAXCONTROLLERS) {
        __osMaxControllers = MAXCONTROLLERS;
    } else {
        __osMaxControllers = ch;
    }
    __osContLastCmd = CONT_CMD_END;
    __osSiRelAccess();
    return ret;
}

u32 osVirtualToPhysical(void *addr) {
    if (IS_KSEG0(addr)) {
        return K0_TO_PHYS(addr);
    } else if (IS_KSEG1(addr)) {
        return K1_TO_PHYS(addr);
    } else {
        return __osProbeTLB(addr);
    }
}
