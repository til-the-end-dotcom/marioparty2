#include "common.h"
#include "PR/viint.h"
#include "types.h"

void osViSetEvent(OSMesgQueue *mq, OSMesg m, u32 retraceCount) {
    register u32 saveMask = __osDisableInt();

    D_800CF424_D0024->msgq = mq;
    D_800CF424_D0024->msg = m;
    D_800CF424_D0024->retraceCount = retraceCount;
    __osRestoreInt(saveMask);
}
