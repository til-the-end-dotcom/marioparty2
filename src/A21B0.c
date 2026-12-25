/* libultra: audio/syndelete.c (Mario Party 3: src/2.0L). */
#include "common.h"

// Libultra alSynDelete.
void alSynDelete(ALSynth *drvr) {
    drvr->head = 0;
}
