#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"

void osViSetYScale(f32 value) {
    register u32 saveMask = __osDisableInt();

    D_800CF424_D0024->y.factor = value;
    D_800CF424_D0024->state |= VI_STATE_YSCALE_UPDATED;
    __osRestoreInt(saveMask);
}
