/* libultra: audio/sndpsetpriority.c. */
#include "common.h"
#include "PR/synthInternals.h"
#include "PR/sndp.h"
#include "libfuncs.h"

// Set a sound's voice priority.
void alSndpSetPriority(HuSndpPlayer *sndp, ALSndId id, u8 priority) {
    HuSndpState *sState = sndp->sndState;

    sState[id].priority = priority;
}
