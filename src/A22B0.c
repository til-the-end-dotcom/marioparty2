#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

void func_800A16B0_A22B0(ALSynth *drvr, ALVoice *voice) {
    ALFilter *f;
    ALFreeParam *update;

    if (voice->pvoice != NULL) {
        if (voice->pvoice->offset != 0) {
            update = (ALFreeParam *)func_800A13EC_A1FEC();
            if (update != NULL) {
                update->delta = drvr->paramSamples + voice->pvoice->offset;
                update->type = AL_FILTER_FREE_VOICE;
                update->pvoice = voice->pvoice;
                f = voice->pvoice->channelKnob;
                (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
                voice->pvoice = NULL;
            }
        } else {
            func_800A1484_A2084(drvr, voice->pvoice);
            voice->pvoice = NULL;
        }
    }
}
