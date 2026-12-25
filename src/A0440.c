/* libultra: audio/cspplay.c. */
#include "common.h"

// Libultra alCSPPlay.
void alCSPPlay(ALCSPlayer *seqp) {
    ALEvent evt;

    evt.type = AL_SEQP_PLAY_EVT;

    alEvtqPostEvent(&seqp->evtq, &evt, 0);
}
