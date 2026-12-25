/* libultra: io/viswapbuf.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"

void osViSwapBuffer(void *frameBufPtr) {
    u32 saveMask = __osDisableInt();

    __osViNext->framep = frameBufPtr;
    __osViNext->state |= VI_STATE_BUFFER_UPDATED;
    __osRestoreInt(saveMask);
}
