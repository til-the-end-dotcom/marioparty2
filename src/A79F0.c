/* libultra: io/visetevent.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/viint.h"
#include "types.h"

void osViSetEvent(OSMesgQueue *mq, OSMesg m, u32 retraceCount) {
    register u32 saveMask = __osDisableInt();

    __osViNext->msgq = mq;
    __osViNext->msg = m;
    __osViNext->retraceCount = retraceCount;
    __osRestoreInt(saveMask);
}
