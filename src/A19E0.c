/* libultra: audio/sndpgetstate.c and audio/sndpsetpitch.c. */
#include "common.h"
#include "PR/synthInternals.h"
#include "PR/sndp.h"
#include "libfuncs.h"


// Libultra alSndpGetState: state of the chosen sound.
s32 alSndpGetState(HuSndpPlayer *sndp) {
    HuSndpState *sState = sndp->sndState;

    return sState[sndp->target].state;
}

// Libultra audio: sets the current sound's pitch.
void alSndpSetPitch(HuSndpPlayer *sndp, f32 pitch) {
    HuSndpEvent evt;
    HuSndpState *sState = sndp->sndState;

    evt.common.type = AL_SNDP_PITCH_EVT;
    evt.common.state = &sState[sndp->target];
    evt.pitch.pitch = pitch;
    alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, 0);
}
