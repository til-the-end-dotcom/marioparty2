/* libultra: io/vigetnextframebuf.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"
#include "libfuncs.h"

// Libultra: the frame buffer that is shown next.
void *osViGetNextFramebuffer(void) {
    register u32 saveMask = __osDisableInt();
    void *framep = __osViNext->framep;

    __osRestoreInt(saveMask);
    return framep;
}
