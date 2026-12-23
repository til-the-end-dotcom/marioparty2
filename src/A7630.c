#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"

void *osViGetCurrentFramebuffer(void) {
    register u32 saveMask = __osDisableInt();
    void *framep = D_800CF420_D0020->framep;

    __osRestoreInt(saveMask);
    return framep;
}
