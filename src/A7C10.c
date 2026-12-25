/* libultra: io/visetyscale.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"

void osViSetYScale(f32 value) {
    register u32 saveMask = __osDisableInt();

    __osViNext->y.factor = value;
    __osViNext->state |= VI_STATE_YSCALE_UPDATED;
    __osRestoreInt(saveMask);
}
