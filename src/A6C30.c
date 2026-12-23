#include "common.h"
#include "PR/os_internal.h"
#include "types.h"

extern OSThread *D_800CDECC_CEACC;
extern OSThread *D_800CDED0_CEAD0;

void __osDispatchThread(void);
void __osDequeueThread(OSThread **queue, OSThread *t);

INCLUDE_ASM("asm/nonmatchings/A6C30", osCreateThread);

void osDestroyThread(OSThread *t) {
    register u32 saveMask;
    register OSThread *pred;
    register OSThread *succ;

    saveMask = __osDisableInt();
    if (t == NULL) {
        t = D_800CDED0_CEAD0;
    } else if (t->state != OS_STATE_STOPPED) {
        __osDequeueThread(t->queue, t);
    }
    if (D_800CDECC_CEACC == t) {
        D_800CDECC_CEACC = D_800CDECC_CEACC->tlnext;
    } else {
        pred = D_800CDECC_CEACC;
        while (pred->priority != -1) {
            succ = pred->tlnext;
            if (succ == t) {
                pred->tlnext = t->tlnext;
                break;
            }
            pred = succ;
        }
    }
    if (t == D_800CDED0_CEAD0) {
        __osDispatchThread();
    }
    __osRestoreInt(saveMask);
}
