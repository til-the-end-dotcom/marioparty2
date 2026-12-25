/* libultra: audio/cspgetchlvol.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Libultra alCSPGetChlVol.
u8 alCSPGetChlVol(ALCSPlayer *seqp, u8 chan) {
    return seqp->chanState[chan & 0xFF].vol;
}
