/* libultra: audio/synsetpitch.c and audio/synsetvol.c. Mario Party 3: src/2.0L. */
#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

// Libultra alSynSetPitch.
void alSynSetPitch(ALSynth *synth, ALVoice *v, f32 pitch) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice != NULL) {
        update = __allocParam();
        if (update != NULL) {
            update->delta = synth->paramSamples + v->pvoice->offset;
            update->type = AL_FILTER_SET_PITCH;
            update->data.f = pitch;
            update->next = NULL;
            f = v->pvoice->channelKnob;
            (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
        }
    }
}

// Libultra alSynSetVol.
void alSynSetVol(ALSynth *synth, ALVoice *v, s16 volume, ALMicroTime t) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice != NULL) {
        update = __allocParam();
        if (update != NULL) {
            update->delta = synth->paramSamples + v->pvoice->offset;
            update->type = AL_FILTER_SET_VOLUME;
            update->data.i = volume;
            update->moredata.i = _timeToSamples(synth, t);
            update->next = NULL;
            f = v->pvoice->channelKnob;
            (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
