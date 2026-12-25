/* libultra: audio/cspgettempo.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"

// Libultra alCSPGetTempo.
s32 alCSPGetTempo(ALCSPlayer *seqp) {
    if (seqp->target == NULL) {
        return 0;
    }
    return seqp->uspt / seqp->target->qnpt;
}
