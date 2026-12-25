/* libultra: audio/sndpsetvol.c. */
#include "common.h"
#include "PR/synthInternals.h"
#include "PR/sndp.h"
#include "libfuncs.h"


// Libultra alSndpSetVol: set the volume of the selected sound.
void alSndpSetVol(HuSndpPlayer *sndp, s16 vol) {
    HuSndpEvent evt;
    HuSndpState *sState = sndp->sndState;

    evt.common.type = AL_SNDP_VOL_EVT;
    evt.common.state = &sState[sndp->target];
    evt.vol.vol = vol;
    alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, 0);
}
