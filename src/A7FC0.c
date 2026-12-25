/* libultra: io/viblack.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"

void osViBlack(u8 active) {
    register u32 saveMask = __osDisableInt();

    if (active) {
        __osViNext->state |= VI_STATE_BLACK;
    } else {
        __osViNext->state &= ~VI_STATE_BLACK;
    }
    __osRestoreInt(saveMask);
}
