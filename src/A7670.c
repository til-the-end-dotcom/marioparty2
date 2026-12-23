#include "common.h"
#include "PR/viint.h"
#include "engine/graphics.h"
#include "types.h"

void *func_800A6A70_A7670(void) {
    register u32 saveMask = __osDisableInt();
    void *framep = D_800CF424_D0024->framep;

    __osRestoreInt(saveMask);
    return framep;
}
