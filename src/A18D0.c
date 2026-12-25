/* libultra: audio/sndpdeallocate.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/synthInternals.h"
#include "PR/sndp.h"
#include "libfuncs.h"

// Libultra alSndpDeallocate.
void alSndpDeallocate(HuSndpPlayer *sndp, ALSndId id) {
    HuSndpState *sState = sndp->sndState;

    if (sState[id].state == AL_STOPPED) {
        sState[id].sound = NULL;
        if (sndp->target == id) {
            sndp->target = -1;
        }
    }
}
