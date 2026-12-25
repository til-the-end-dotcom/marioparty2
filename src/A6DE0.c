/* libultra: os/getthreadpri.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "PR/osint.h"


OSPri osGetThreadPri(OSThread *thread) {
    if (thread == NULL) {
        thread = __osRunningThread;
    }
    return thread->priority;
}
