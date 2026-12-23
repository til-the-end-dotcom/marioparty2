#include "common.h"
#include "types.h"

extern OSThread *D_800CDED0_CEAD0;

OSPri osGetThreadPri(OSThread *thread) {
    if (thread == NULL) {
        thread = D_800CDED0_CEAD0;
    }
    return thread->priority;
}
