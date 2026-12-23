#include "common.h"
#include "types.h"

typedef struct {
    OSMesgQueue *messageQueue;
    OSMesg message;
} __OSEventState;

extern OSThread *D_800CDED0_CEAD0;
extern __OSEventState D_80101338_101F38[];
extern u32 D_800CF0AC_CFCAC;
extern u32 D_800CDEA0_CEAA0;

extern u32 __osDisableInt(void);
extern void func_8009D33C_9DF3C(OSThread **);
extern OSThread *__osPopThread(OSThread **);
extern void __osRestoreInt(u32);

s32 osSendMesg(OSMesgQueue *mq, OSMesg msg, s32 flag) {
    register u32 int_disabled;
    register s32 index;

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

    es = &D_80101338_101F38[event];
    es->messageQueue = mq;
    es->message = msg;
    if (event == OS_EVENT_PRENMI) {
        if (D_800CF0AC_CFCAC && !D_800CDEA0_CEAA0) {
            osSendMesg(mq, msg, OS_MESG_NOBLOCK);
        }
        D_800CDEA0_CEAA0 = TRUE;
    }
    __osRestoreInt(saveMask);
}
