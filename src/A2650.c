#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

void func_800A1A50_A2650(ALSynth *synth, ALVoice *v, f32 pitch) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice != NULL) {
        update = func_800A13EC_A1FEC();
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

void func_800A1AE0_A26E0(ALSynth *synth, ALVoice *v, s16 volume, ALMicroTime t) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice != NULL) {
        update = func_800A13EC_A1FEC();
        if (update != NULL) {
            update->delta = synth->paramSamples + v->pvoice->offset;
            update->type = AL_FILTER_SET_VOLUME;
            update->data.i = volume;
            update->moredata.i = func_800A150C_A210C(synth, t);
            update->next = NULL;
            f = v->pvoice->channelKnob;
            (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
