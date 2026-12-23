#include "common.h"
#include "types.h"

extern OSTimer *D_800CDEE0_CEAE0;
extern u32 D_800F8414_F9014;
extern u32 D_800F93F8_F9FF8;
extern OSTime D_800FA6E8_FB2E8;

u32 __osDisableInt(void);
OSTime __osInsertTimer(OSTimer *t);
void __osRestoreInt(u32);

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

INCLUDE_ASM("asm/nonmatchings/A7270", __osTimerInterrupt);

INCLUDE_ASM("asm/nonmatchings/A7270", __osSetTimerIntr);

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
