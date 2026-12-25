/* libultra: io/vigetcurrframebuf.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"

void *osViGetCurrentFramebuffer(void) {
    register u32 saveMask = __osDisableInt();
    void *framep = __osViDevCurr->framep;

    __osRestoreInt(saveMask);
    return framep;
}
