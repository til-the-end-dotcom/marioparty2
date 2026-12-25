/* libultra: audio/sndpsetfxmix.c. */
#include "common.h"
#include "PR/synthInternals.h"
#include "PR/sndp.h"
#include "libfuncs.h"


// Set the effect (reverb) mix of the current sound.
void alSndpSetFXMix(HuSndpPlayer *sndp, u8 mix) {
    HuSndpEvent evt;
    HuSndpState *sState = sndp->sndState;

    evt.common.type = AL_SNDP_FX_EVT;
    evt.common.state = &sState[sndp->target];
    evt.fx.mix = mix;
    alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, 0);
}
