/* libultra: os/stopthread.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "PR/osint.h"



void osStopThread(OSThread *t) {
    register u32 saveMask;
    register u16 state;

    saveMask = __osDisableInt();
    state = (t == NULL) ? OS_STATE_RUNNING : t->state;
    switch (state) {
        case OS_STATE_RUNNING:
            __osRunningThread->state = OS_STATE_STOPPED;
            __osEnqueueAndYield(NULL);
            break;
        case OS_STATE_RUNNABLE:
        case OS_STATE_WAITING:
            t->state = OS_STATE_STOPPED;
            __osDequeueThread(t->queue, t);
            break;
    }
    __osRestoreInt(saveMask);
}
