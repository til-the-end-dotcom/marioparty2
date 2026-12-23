#include "common.h"
#include "PR/viint.h"
#include "types.h"

void osViSetSpecialFeatures(u32 func) {
    register u32 saveMask = __osDisableInt();

    if (func & 1) {
        D_800CF424_D0024->control |= 8;
    }
    if (func & 2) {
        D_800CF424_D0024->control &= ~8;
    }
    if (func & 4) {
        D_800CF424_D0024->control |= 4;
    }
    if (func & 8) {
        D_800CF424_D0024->control &= ~4;
    }
    if (func & 0x10) {
        D_800CF424_D0024->control |= 0x10;
    }
    if (func & 0x20) {
        D_800CF424_D0024->control &= ~0x10;
    }
    if (func & 0x40) {
        D_800CF424_D0024->control |= 0x10000;
        D_800CF424_D0024->control &= ~0x300;
    }
    if (func & 0x80) {
        D_800CF424_D0024->control &= ~0x10000;
        D_800CF424_D0024->control |= D_800CF424_D0024->modep->comRegs.ctrl & 0x300;
    }
    D_800CF424_D0024->state |= 8;
    __osRestoreInt(saveMask);
}
