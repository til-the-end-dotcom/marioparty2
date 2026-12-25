/* libultra: audio/cspgetpan.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Libultra alCSPGetChlPan.
ALPan alCSPGetChlPan(ALCSPlayer *seqp, u8 chan) {
    return seqp->chanState[chan].pan;
}
