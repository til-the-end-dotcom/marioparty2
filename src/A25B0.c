/* libultra: audio/synstartvoice.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

// Libultra alSynStartVoice.
void alSynStartVoice(ALSynth *synth, ALVoice *v, ALWaveTable *table) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice != NULL) {
        update = __allocParam();
        if (update != NULL) {
            update->delta = synth->paramSamples + v->pvoice->offset;
            update->type = AL_FILTER_START_VOICE;
            update->data.i = (s32)table;
            update->next = NULL;
            update->unity = v->unityPitch;
            f = v->pvoice->channelKnob;
            (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
