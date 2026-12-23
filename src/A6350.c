#include "common.h"
#include "types.h"

extern OSThread *D_800CDED0_CEAD0;

extern u32 __osDisableInt(void);
extern void func_8009D33C_9DF3C(OSThread **);
extern OSThread *__osPopThread(OSThread **);
extern void __osRestoreInt(u32);

s32 osJamMesg(OSMesgQueue *mq, OSMesg msg, s32 flag) {
    register s32 int_disabled;

    int_disabled = __osDisableInt();

    while (mq->validCount >= mq->msgCount) {
        if (flag == OS_MESG_BLOCK) {
            D_800CDED0_CEAD0->state = OS_STATE_WAITING;
            func_8009D33C_9DF3C(&mq->fullqueue);
        } else {
            __osRestoreInt(int_disabled);
            return -1;
        }
    }

    mq->first = (mq->first + mq->msgCount - 1) % mq->msgCount;
    mq->msg[mq->first] = msg;
    mq->validCount++;

    if (mq->mtqueue->next != NULL) {
        osStartThread(__osPopThread(&mq->mtqueue));
    }

    __osRestoreInt(int_disabled);
    return 0;
}
