#include "common.h"

void func_800A15C0_A21C0(ALSynth *drvr, ALPlayer *client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = drvr->curSamples;
    client->next = drvr->head;
    drvr->head = client;

    osSetIntMask(mask);
}

INCLUDE_ASM("asm/nonmatchings/A21C0", func_800A1610_A2210);
