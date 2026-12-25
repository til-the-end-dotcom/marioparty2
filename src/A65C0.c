/* libultra: os/sendmesg.c and os/seteventmesg.c. Mario Party 3: src/2.0L. */
#include "common.h"
#include "types.h"
#include "PR/os_internal_reg.h"
#include "PR/osint.h"

extern u32 _osShutdown;


s32 osSendMesg(OSMesgQueue *mq, OSMesg msg, s32 flag) {
    register u32 int_disabled;
    register s32 index;

    int_disabled = __osDisableInt();

    while (mq->validCount >= mq->msgCount) {
        if (flag == OS_MESG_BLOCK) {
            __osRunningThread->state = OS_STATE_WAITING;
            __osEnqueueAndYield(&mq->fullqueue);
        } else {
            __osRestoreInt(int_disabled);
            return -1;
        }
    }

    index = (mq->first + mq->validCount) % mq->msgCount;
    mq->msg[index] = msg;
    mq->validCount++;

    if (mq->mtqueue->next != NULL) {
        osStartThread(__osPopThread(&mq->mtqueue));
    }

    __osRestoreInt(int_disabled);
    return 0;
}

void osSetEventMesg(OSEvent event, OSMesgQueue *mq, OSMesg msg) {
    register u32 saveMask = __osDisableInt();
    __OSEventState *es;

    es = &__osEventStateTab[event];
    es->messageQueue = mq;
    es->message = msg;
    if (event == OS_EVENT_PRENMI) {
        if (_osPreNMI && !_osShutdown) {
            osSendMesg(mq, msg, OS_MESG_NOBLOCK);
        }
        _osShutdown = TRUE;
    }
    __osRestoreInt(saveMask);
}
