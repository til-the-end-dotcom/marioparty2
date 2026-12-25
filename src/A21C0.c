/* libultra: audio/synaddplayer.c and audio/synremoveplayer.c. Mario Party 3: src/2.0L. */
#include "common.h"

// Libultra alSynAddPlayer.
void alSynAddPlayer(ALSynth *drvr, ALPlayer *client) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    client->samplesLeft = drvr->curSamples;
    client->next = drvr->head;
    drvr->head = client;

    osSetIntMask(mask);
}

// Libultra alSynRemovePlayer: takes a client off the synthesizer's list.
void alSynRemovePlayer(ALSynth *drvr, ALPlayer *client) {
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
