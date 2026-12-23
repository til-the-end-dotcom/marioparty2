#include "common.h"

void func_800A15C0_A21C0(ALSynth *drvr, ALPlayer *client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = drvr->curSamples;
    client->next = drvr->head;
    drvr->head = client;

    osSetIntMask(mask);
}

void func_800A1610_A2210(ALSynth *drvr, ALPlayer *client) {
    ALPlayer *cur;
    ALPlayer *prev = NULL;
    OSIntMask mask;

    if (drvr->head != NULL) {
        mask = osSetIntMask(OS_IM_NONE);
        for (cur = drvr->head; cur != NULL; cur = cur->next) {
            if (cur == client) {
                if (prev != NULL) {
                    prev->next = cur->next;
                } else {
                    drvr->head = cur->next;
                }
                client->next = NULL;
                break;
            }
            prev = cur;
        }
        osSetIntMask(mask);
    }
}
