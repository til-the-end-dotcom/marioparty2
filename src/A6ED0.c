#include "common.h"
#include "PR/os_internal.h"
#include "types.h"

extern OSThread *D_800CDEC8_CEAC8;
extern OSThread *D_800CDED0_CEAD0;

void __osDispatchThread(void);
void func_8009D33C_9DF3C(OSThread **queue);
void __osEnqueueThread(OSThread **queue, OSThread *t);
OSThread *__osPopThread(OSThread **queue);

void osStartThread(OSThread *t) {
    register u32 saveMask = __osDisableInt();

    switch (t->state) {
        case OS_STATE_WAITING:
            t->state = OS_STATE_RUNNABLE;
            __osEnqueueThread(&D_800CDEC8_CEAC8, t);
            break;
        case OS_STATE_STOPPED:
            if (t->queue == NULL || t->queue == &D_800CDEC8_CEAC8) {
                t->state = OS_STATE_RUNNABLE;
                __osEnqueueThread(&D_800CDEC8_CEAC8, t);
            } else {
                t->state = OS_STATE_WAITING;
                __osEnqueueThread(t->queue, t);
                __osEnqueueThread(&D_800CDEC8_CEAC8, __osPopThread(t->queue));
            }
            break;
    }
    if (D_800CDED0_CEAD0 == NULL) {
        __osDispatchThread();
    } else if (D_800CDED0_CEAD0->priority < D_800CDEC8_CEAC8->priority) {
        D_800CDED0_CEAD0->state = OS_STATE_RUNNABLE;
        func_8009D33C_9DF3C(&D_800CDEC8_CEAC8);
    }
    __osRestoreInt(saveMask);
}
