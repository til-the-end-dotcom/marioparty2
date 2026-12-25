/* libultra: io/sptaskyielded.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "PR/os_internal_rsp.h"


OSYieldResult osSpTaskYielded(OSTask *tp) {
    u32 status;
    OSYieldResult result;

    status = __osSpGetStatus();
    result = (status & SP_STATUS_YIELDED) ? OS_TASK_YIELDED : 0;
    if (status & SP_STATUS_YIELD) {
        tp->t.flags |= result;
        tp->t.flags &= ~(OS_TASK_DP_WAIT);
    }
    return result;
}
