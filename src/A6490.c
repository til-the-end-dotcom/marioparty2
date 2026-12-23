#include "common.h"
#include "types.h"

extern OSThread *D_800CDED0_CEAD0;

extern u32 __osDisableInt(void);
extern void func_8009D33C_9DF3C(OSThread **);
extern OSThread *__osPopThread(OSThread **);
extern void __osRestoreInt(u32);

s32 osRecvMesg(OSMesgQueue *mq, OSMesg *msg, s32 flag) {
    register u32 int_disabled;

    int_disabled = __osDisableInt();

    while (!mq->validCount) {
        if (!flag) {
            __osRestoreInt(int_disabled);
            return -1;
        }
        D_800CDED0_CEAD0->state = OS_STATE_WAITING;
        func_8009D33C_9DF3C(&mq->mtqueue);
    }

    if (msg != NULL) {
        *msg = *(mq->first + mq->msg);
    }

    mq->first = (mq->first + 1) % mq->msgCount;
    mq->validCount--;

    if (mq->fullqueue->next != NULL) {
        osStartThread(__osPopThread(&mq->fullqueue));
    }

    __osRestoreInt(int_disabled);
    return 0;
}
