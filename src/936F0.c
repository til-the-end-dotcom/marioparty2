#include "common.h"
#include "PR/synthInternals.h"

extern u8 D_800F8428_F9028;

ALParam *func_800A13EC_A1FEC(void);
s32 func_800A150C_A210C(ALSynth *synth, s32 micros);

void func_80092AF0_936F0(ALSynth *synth, ALVoice *v, ALWaveTable *w, f32 pitch, s16 vol, ALPan pan, u8 fxmix, ALMicroTime t) {
    ALStartParamAlt *update;
    ALFilter *f;

    if (v->pvoice) {
        update = (ALStartParamAlt *)func_800A13EC_A1FEC();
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
        if (D_800F8428_F9028 & 1) {
            update->pan = AL_PAN_CENTER;
        } else {
            update->pan = pan;
        }
        update->volume = vol;
        update->fxMix = fxmix;
        update->pitch = pitch;
        update->samples = func_800A150C_A210C(synth, t);
        update->wave = w;
        f = v->pvoice->channelKnob;
        (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
    }
}

void func_80092C90_93890(ALSynth *synth, ALVoice *v, u8 pan) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice) {
        update = func_800A13EC_A1FEC();
        if (!update) {
            return;
        }
        update->delta = synth->paramSamples + v->pvoice->offset;
        update->type = AL_FILTER_SET_PAN;
        if (D_800F8428_F9028 & 1) {
            update->data.i = AL_PAN_CENTER;
        } else {
            update->data.i = pan;
        }
        update->next = 0;
        f = v->pvoice->channelKnob;
        (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
    }
}
