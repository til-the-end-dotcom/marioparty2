#include "common.h"
#include "types.h"

extern OSThread *D_800CDED0_CEAD0;

void func_8009D33C_9DF3C(OSThread **queue);
void __osDequeueThread(OSThread **queue, OSThread *t);

void osStopThread(OSThread *t) {
    register u32 saveMask;
    register u16 state;

    saveMask = __osDisableInt();
    state = (t == NULL) ? OS_STATE_RUNNING : t->state;
    switch (state) {
        case OS_STATE_RUNNING:
            D_800CDED0_CEAD0->state = OS_STATE_STOPPED;
            func_8009D33C_9DF3C(NULL);
            break;
        case OS_STATE_RUNNABLE:
        case OS_STATE_WAITING:
            t->state = OS_STATE_STOPPED;
            __osDequeueThread(t->queue, t);
            break;
    }
    __osRestoreInt(saveMask);
}
