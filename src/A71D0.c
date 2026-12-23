#include "common.h"

extern OSTimer *D_800CDEE0_CEAE0; // __osTimerList
OSTime __osInsertTimer(OSTimer *t);
void __osSetTimerIntr(OSTime time);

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
    if (D_800CDEE0_CEAE0->next == t) {
        __osSetTimerIntr(time);
    }
    return 0;
}
