#include "common.h"
#include "PR/viint.h"
#include "types.h"

#define VI_STATE_MODE_UPDATED 0x01

void osViSetMode(OSViMode *modep) {
    register u32 saveMask = __osDisableInt();

    D_800CF424_D0024->modep = modep;
    D_800CF424_D0024->state = VI_STATE_MODE_UPDATED;
    D_800CF424_D0024->control = D_800CF424_D0024->modep->comRegs.ctrl;
    __osRestoreInt(saveMask);
}
