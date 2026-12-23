#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"

void osViBlack(u8 active) {
    register u32 saveMask = __osDisableInt();

    if (active) {
        D_800CF424_D0024->state |= VI_STATE_BLACK;
    } else {
        D_800CF424_D0024->state &= ~VI_STATE_BLACK;
    }
    __osRestoreInt(saveMask);
}
