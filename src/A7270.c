#include "common.h"
#include "types.h"

extern OSTimer *D_800CDEE0_CEAE0;
extern u32 D_800F8414_F9014;
extern u32 D_800F93F8_F9FF8;
extern OSTime D_800FA6E8_FB2E8;

u32 __osDisableInt(void);
OSTime __osInsertTimer(OSTimer *t);
void __osRestoreInt(u32);
void __osSetCompare(u32);
extern u32 D_800FDBDC_FE7DC;
void __osSetTimerIntr(OSTime tim);

void __osTimerServicesInit(void) {
    D_800FA6E8_FB2E8 = 0;
    D_800F8414_F9014 = 0;
    D_800F93F8_F9FF8 = 0;
    D_800CDEE0_CEAE0->prev = D_800CDEE0_CEAE0;
    D_800CDEE0_CEAE0->next = D_800CDEE0_CEAE0->prev;
    D_800CDEE0_CEAE0->value = 0;
    D_800CDEE0_CEAE0->interval = D_800CDEE0_CEAE0->value;
    D_800CDEE0_CEAE0->mq = NULL;
    D_800CDEE0_CEAE0->msg = 0;
}

void __osTimerInterrupt(void) {
    OSTimer *t;
    u32 count;
    u32 elapsed_cycles;

    if (D_800CDEE0_CEAE0->next == D_800CDEE0_CEAE0) {
        return;
    }
    while (1) {
        t = D_800CDEE0_CEAE0->next;
        if (t == D_800CDEE0_CEAE0) {
            __osSetCompare(0);
            D_800FDBDC_FE7DC = 0;
            break;
        }
        count = osGetCount();
        elapsed_cycles = count - D_800FDBDC_FE7DC;
        D_800FDBDC_FE7DC = count;
        if (elapsed_cycles < t->value) {
            t->value -= elapsed_cycles;
            __osSetTimerIntr(t->value);
            return;
        } else {
            t->prev->next = t->next;
            t->next->prev = t->prev;
            t->next = NULL;
            t->prev = NULL;
            if (t->mq != NULL) {
                osSendMesg(t->mq, t->msg, OS_MESG_NOBLOCK);
            }
            if (t->interval != 0) {
                t->value = t->interval;
                __osInsertTimer(t);
            }
        }
    }
}

void __osSetTimerIntr(OSTime tim) {
    OSTime newTime;
    u32 savedMask = __osDisableInt();

    D_800FDBDC_FE7DC = osGetCount();
    newTime = D_800FDBDC_FE7DC + tim;
    __osSetCompare((u32)newTime);
    __osRestoreInt(savedMask);
}

OSTime __osInsertTimer(OSTimer *t) {
    OSTimer *timep;
    OSTime tim;
    u32 savedMask;

    savedMask = __osDisableInt();
    for (timep = D_800CDEE0_CEAE0->next, tim = t->value; timep != D_800CDEE0_CEAE0 && tim > timep->value;
         tim -= timep->value, timep = timep->next) {
    }
    t->value = tim;
    if (timep != D_800CDEE0_CEAE0) {
        timep->value -= tim;
    }
    t->next = timep;
    t->prev = timep->prev;
    timep->prev->next = t;
    timep->prev = t;
    __osRestoreInt(savedMask);
    return tim;
}
