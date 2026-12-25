/* libultra: io/sptaskyield.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/os_internal_rsp.h"

void osSpTaskYield(void) {
    __osSpSetStatus(SP_SET_YIELD);
}
