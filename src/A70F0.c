/* libultra: os/yieldthread.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "PR/osint.h"



void osYieldThread(void) {
    register u32 saveMask = __osDisableInt();

    __osRunningThread->state = OS_STATE_RUNNABLE;
    __osEnqueueAndYield(&__osRunQueue);
    __osRestoreInt(saveMask);
}
