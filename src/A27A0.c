#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

void func_800A8774_A9374(void *fx, ALSynConfig *c, ALHeap *hp);
s32 func_800AA930_AB530(void *filter, s32 paramID, void *param);
s32 func_800AAF84_ABB84(void *filter, s32 paramID, void *param);

void func_800A1BA0_A27A0(ALSynth *synth, ALVoice *v, u8 fxmix) {
    ALParam *update;
    ALFilter *f;

    if (v->pvoice != NULL) {
        update = func_800A13EC_A1FEC();
        if (update != NULL) {
            update->delta = synth->paramSamples + v->pvoice->offset;
            update->type = AL_FILTER_SET_FXAMT;
            if (fxmix > 127) {
                fxmix = 127;
            }
            update->data.i = fxmix;
            update->next = NULL;
            f = v->pvoice->channelKnob;
            (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
        }
    }
}

ALFxRef func_800A1C40_A2840(ALSynth *s, s16 bus, ALSynConfig *c, ALHeap *hp) {
    func_800A8774_A9374(&s->auxBus[bus].fx, c, hp);
    func_800AAF84_ABB84(&s->auxBus[bus].fx, AL_FILTER_SET_SOURCE, &s->auxBus[bus]);
    func_800AA930_AB530(s->mainBus, AL_FILTER_ADD_SOURCE, &s->auxBus[bus].fx);

    return (ALFxRef)(&s->auxBus[bus].fx);
}
