/* libultra: audio/sndpsetpan.c. */
#include "common.h"
#include "PR/synthInternals.h"
#include "PR/sndp.h"
#include "libfuncs.h"


// Libultra alSndpSetPan: sets the pan of the chosen sound.
void alSndpSetPan(HuSndpPlayer *sndp, ALPan pan) {
    HuSndpEvent evt;
    HuSndpState *sState = sndp->sndState;

    evt.common.type = AL_SNDP_PAN_EVT;
    evt.pan.pan = pan;
    evt.common.state = &sState[sndp->target];
    alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, 0);
}
