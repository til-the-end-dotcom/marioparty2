#include "common.h"
#include "types.h"

#define CONT_CMD_END 0xFE

extern u8 D_800FA650_FB250;
extern u8 D_800FD830_FE430;

void osSiGetAccess(void);
void __osSiRelAccess(void);

s32 osContSetCh(u8 ch) {
    s32 ret = 0;

    osSiGetAccess();
    if (ch > MAXCONTROLLERS) {
        D_800FA650_FB250 = MAXCONTROLLERS;
    } else {
        D_800FA650_FB250 = ch;
    }
    D_800FD830_FE430 = CONT_CMD_END;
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
