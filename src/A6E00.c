#include "common.h"
#include "types.h"

extern OSThread *D_800CDEC8_CEAC8;
extern OSThread *D_800CDED0_CEAD0;

void func_8009D33C_9DF3C(OSThread **queue);
void __osEnqueueThread(OSThread **queue, OSThread *t);
void __osDequeueThread(OSThread **queue, OSThread *t);

void osSetThreadPri(OSThread *t, OSPri pri) {
    register u32 saveMask = __osDisableInt();

    if (t == NULL) {
        t = D_800CDED0_CEAD0;
    }
    if (t->priority != pri) {
        t->priority = pri;
        if (t != D_800CDED0_CEAD0 && t->state != OS_STATE_STOPPED) {
            __osDequeueThread(t->queue, t);
            __osEnqueueThread(t->queue, t);
        }
        if (D_800CDED0_CEAD0->priority < D_800CDEC8_CEAC8->priority) {
            D_800CDED0_CEAD0->state = OS_STATE_RUNNABLE;
            func_8009D33C_9DF3C(&D_800CDEC8_CEAC8);
        }
    }
    __osRestoreInt(saveMask);
}
