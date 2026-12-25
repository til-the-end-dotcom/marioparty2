/* libultra: audio/sndpsetsound.c, audio/sndpplay.c and audio/sndpstop.c. */
#include "common.h"
#include "PR/synthInternals.h"
#include "PR/sndp.h"
#include "types.h"
#include "libfuncs.h"


// Libultra alSndpSetSound: chooses the sound that the other calls act on.
void alSndpSetSound(HuSndpPlayer *sndp, ALSndId id) {
    sndp->target = id;
}

// Libultra audio: starts the current sound if it is stopped.
void alSndpPlay(HuSndpPlayer *sndp) {
    HuSndpEvent evt;
    HuSndpState *sState = sndp->sndState;

    if (sState[sndp->target].state == AL_STOPPED) {
        evt.common.type = AL_SNDP_PLAY_EVT;
        evt.common.state = &sState[sndp->target];
        alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, 0);
    }
}

// Libultra audio: stops the current sound.
void alSndpStop(HuSndpPlayer *sndp) {
    HuSndpEvent evt;
    HuSndpState *sState = sndp->sndState;

    evt.common.type = AL_SNDP_STOP_EVT;
    evt.common.state = &sState[sndp->target];
    alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, 0);
}
