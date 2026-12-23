#include "common.h"
#include "PR/os_internal.h"
#include "types.h"

extern OSThread *D_800CDECC_CEACC;
extern OSThread *D_800CDED0_CEAD0;

void __osDispatchThread(void);
void __osDequeueThread(OSThread **queue, OSThread *t);
void D_8009D618_9E218(void);

void osCreateThread(OSThread *t, OSId id, void (*entry)(void *), void *arg, void *sp, OSPri p) {
    register u32 saveMask;
    OSIntMask mask;

    t->id = id;
    t->priority = p;
    t->next = NULL;
    t->queue = NULL;
    t->context.pc = (u32)entry;
    t->context.a0 = (s64)(s32)arg;
    t->context.sp = (s64)(s32)sp - 16;
    t->context.ra = (s64)(s32)D_8009D618_9E218;
    mask = OS_IM_ALL;
    t->context.sr = (mask & 0xFF00) | 3;
    t->context.rcp = (mask & 0x3F0000) >> 16;
    t->context.fpcsr = (u32)0x1000800;
    t->fp = 0;
    t->state = OS_STATE_STOPPED;
    t->flags = 0;
    saveMask = __osDisableInt();
    t->tlnext = D_800CDECC_CEACC;
    D_800CDECC_CEACC = t;
    __osRestoreInt(saveMask);
}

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
