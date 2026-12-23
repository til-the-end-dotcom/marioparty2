#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"

void osViSwapBuffer(void *frameBufPtr) {
    u32 saveMask = __osDisableInt();

    D_800CF424_D0024->framep = frameBufPtr;
    D_800CF424_D0024->state |= VI_STATE_BUFFER_UPDATED;
    __osRestoreInt(saveMask);
}
