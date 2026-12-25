/* libultra: audio/synstartvoiceparam.c and audio/synsetpan.c. Mario Party 3: src/2.0L/audio/synsetpan.c. */
#include "common.h"
#include "PR/synthInternals.h"
#include "libfuncs.h"


// Libultra alSynStartVoiceParams: start a voice with its pitch, volume, pan and effect mix. Pan is forced to the center in mono.
void alSynStartVoiceParams(ALSynth *synth, ALVoice *v, ALWaveTable *w, f32 pitch, s16 vol, ALPan pan, u8 fxmix, ALMicroTime t) {
    ALStartParamAlt *update;
    ALFilter *f;

    if (v->pvoice) {
        update = (ALStartParamAlt *)__allocParam();
        if (!update) {
            return;
        }
        if ((s8)fxmix < 0) {
            fxmix = -fxmix;
        }
        update->delta = synth->paramSamples + v->pvoice->offset;
        update->next = 0;
        update->type = AL_FILTER_START_VOICE_ALT;
        update->unity = v->unityPitch;
        if (SndMonoF & 1) {
            update->pan = AL_PAN_CENTER;
        } else {
            update->pan = pan;
        }
        update->volume = vol;
        update->fxMix = fxmix;
        update->pitch = pitch;
        update->samples = _timeToSamples(synth, t);
        update->wave = w;
        f = v->pvoice->channelKnob;
        (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
    }
}

// Libultra audio: queues a pan change for a voice. Always centered in mono.
void alSynSetPan(ALSynth *synth, ALVoice *v, u8 pan) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice) {
        update = __allocParam();
        if (!update) {
            return;
        }
        update->delta = synth->paramSamples + v->pvoice->offset;
        update->type = AL_FILTER_SET_PAN;
        if (SndMonoF & 1) {
            update->data.i = AL_PAN_CENTER;
        } else {
            update->data.i = pan;
        }
        update->next = 0;
        f = v->pvoice->channelKnob;
        (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
    }
}
