#include "common.h"

void func_800A0B18_A1718(ALEventQueue *evtq, ALEventListItem *item);

INCLUDE_ASM("asm/nonmatchings/A0580", func_8009F980_A0580);

INCLUDE_ASM("asm/nonmatchings/A0580", func_8009FAF0_A06F0);

INCLUDE_ASM("asm/nonmatchings/A0580", func_8009FFB8_A0BB8);

INCLUDE_ASM("asm/nonmatchings/A0580", func_800A002C_A0C2C);

INCLUDE_ASM("asm/nonmatchings/A0580", func_800A012C_A0D2C);

INCLUDE_ASM("asm/nonmatchings/A0580", func_800A0988_A1588);

void func_800A0B18_A1718(ALEventQueue *evtq, ALEventListItem *item) {
    OSIntMask mask;
    ALLink *node;
    ALEventListItem *nextItem;

    mask = osSetIntMask(OS_IM_NONE);
    for (node = &evtq->allocList; node != 0; node = node->next) {
        if (!node->next) {
            func_8009EB1C_9F71C((ALLink *)item, node);
            break;
        } else {
            nextItem = (ALEventListItem *)node->next;
            if (item->delta < nextItem->delta) {
                nextItem->delta -= item->delta;
                func_8009EB1C_9F71C((ALLink *)item, node);
                break;
            }
            item->delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

INCLUDE_ASM("asm/nonmatchings/A0580", func_800A0BA8_A17A8);
