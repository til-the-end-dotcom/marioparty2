/* libultra: audio/sndpdelete.c. */
#include "common.h"
#include "PR/synthInternals.h"
#include "libfuncs.h"


// Libultra alSndpDelete: removes the sound player from the synthesizer.
void alSndpDelete(HuSndpPlayer *sndp) {
    alSynRemovePlayer(&alGlobals->drvr, &sndp->node);
}
