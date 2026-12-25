/* libultra: os/settimer.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/osint.h"


int osSetTimer(OSTimer *t, OSTime value, OSTime interval, OSMesgQueue *mq, OSMesg msg) {
    OSTime time;

    t->next = NULL;
    t->prev = NULL;
    t->interval = interval;
    t->value = value;
    if (value == 0) {
        t->value = interval;
    }
    t->mq = mq;
    t->msg = msg;
    time = __osInsertTimer(t);
    if (__osTimerList->next == t) {
        __osSetTimerIntr(time);
    }
    return 0;
}
