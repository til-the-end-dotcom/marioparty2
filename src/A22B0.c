/* libultra: audio/synfreevoice.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

// Libultra alSynFreeVoice.
void alSynFreeVoice(ALSynth *drvr, ALVoice *voice) {
    ALFilter *f;
    ALFreeParam *update;

    if (voice->pvoice != NULL) {
        if (voice->pvoice->offset != 0) {
            update = (ALFreeParam *)__allocParam();
            if (update != NULL) {
                update->delta = drvr->paramSamples + voice->pvoice->offset;
                update->type = AL_FILTER_FREE_VOICE;
                update->pvoice = voice->pvoice;
                f = voice->pvoice->channelKnob;
                (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
                voice->pvoice = NULL;
            }
        } else {
            _freePVoice(drvr, voice->pvoice);
            voice->pvoice = NULL;
        }
    }
}
