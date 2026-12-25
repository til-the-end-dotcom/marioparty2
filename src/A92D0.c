/* libultra: audio/drvrnew.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"
#include "libfuncs.h"


extern s32 al_SMALLROOM_PARAMS[];
extern s32 al_BIGROOM_PARAMS[];
extern s32 al_ECHO_PARAMS[];
extern s32 al_CHORUS_PARAMS[];
extern s32 al_FLANGE_PARAMS[];
extern s32 al_NULL_PARAMS[];


// Libultra: works out the coefficients of the low-pass filter.
void init_lpfilter(ALLowPass *lp) {
    s32 i, temp;
    s16 fc;
    f64 ffc, fcoef;

    temp = lp->fc * 16384;
    fc = temp >> 15;
    lp->fgain = 16384 - fc;
    lp->first = 1;

    for (i = 0; i < 8; i++) {
        lp->fcvec.fccoef[i] = 0;
    }

    lp->fcvec.fccoef[i++] = fc;
    fcoef = ffc = (f64)fc / 16384;

    for (; i < 16; i++) {
        fcoef *= ffc;
        lp->fcvec.fccoef[i] = (s16)(fcoef * 16384);
    }
}

// Libultra alFxNew.
void alFxNew(ALFx *r, ALSynConfig *c, ALHeap *hp) {
    u16 i, j, k;
    s32 *param = 0;
    ALFilter *f = (ALFilter *)r;
    ALDelay *d;

    alFilterNew((ALFilter *)r, 0, alFxParam, AL_FX);
    f->handler = alFxPull;
    r->paramHdl = alFxParamHdl;

    switch (c->fxType) {
        case AL_FX_SMALLROOM:
            param = al_SMALLROOM_PARAMS;
            break;
        case AL_FX_BIGROOM:
            param = al_BIGROOM_PARAMS;
            break;
        case AL_FX_ECHO:
            param = al_ECHO_PARAMS;
            break;
        case AL_FX_CHORUS:
            param = al_CHORUS_PARAMS;
            break;
        case AL_FX_FLANGE:
            param = al_FLANGE_PARAMS;
            break;
        case AL_FX_CUSTOM:
            param = c->params;
            break;
        default:
            param = al_NULL_PARAMS;
            break;
    }

    j = 0;

    r->section_count = param[j++];
    r->length = param[j++];

    r->delay = alHeapDBAlloc(0, 0, hp, r->section_count, sizeof(ALDelay));
    r->base = alHeapDBAlloc(0, 0, hp, r->length, sizeof(s16));
    r->input = r->base;

    for (k = 0; k < r->length; k++) {
        r->base[k] = 0;
    }

    for (i = 0; i < r->section_count; i++) {
        d = &r->delay[i];
        d->input = param[j++];
        d->output = param[j++];
        d->fbcoef = param[j++];
        d->ffcoef = param[j++];
        d->gain = param[j++];

        if (param[j]) {
            d->rsinc = ((((f32)param[j++]) / 1000) * 2.0) / c->outputRate;
            d->rsgain = (((f32)param[j++]) / 173123.404906676) * (d->output - d->input);
            d->rsval = 1.0;
            d->rsdelta = 0.0;
            d->rs = alHeapDBAlloc(0, 0, hp, 1, sizeof(ALResampler));
            d->rs->state = alHeapDBAlloc(0, 0, hp, 1, sizeof(RESAMPLE_STATE));
            d->rs->delta = 0.0;
            d->rs->first = 1;
        } else {
            d->rs = 0;
            j++;
            j++;
        }

        if (param[j]) {
            d->lp = alHeapDBAlloc(0, 0, hp, 1, sizeof(ALLowPass));
            d->lp->fstate = alHeapDBAlloc(0, 0, hp, 1, sizeof(POLEF_STATE));
            d->lp->fc = param[j++];
            init_lpfilter(d->lp);
        } else {
            d->lp = 0;
            j++;
        }
    }
}

// Libultra alEnvmixerNew.
void alEnvmixerNew(ALEnvMixer *e, ALHeap *hp) {
    alFilterNew((ALFilter *)e, alEnvmixerPull, alEnvmixerParam, 4);

    e->state = alHeapDBAlloc(0, 0, hp, 1, 0x50);
    e->first = 1;
    e->motion = AL_STOPPED;
    e->volume = 1;
    e->ltgt = 1;
    e->rtgt = 1;
    e->cvolL = 1;
    e->cvolR = 1;
    e->dryamt = 0;
    e->wetamt = 0;
    e->lratm = 1;
    e->lratl = 0;
    e->lratm = 1;
    e->lratl = 0;
    e->delta = 0;
    e->segEnd = 0;
    e->pan = 0;
    e->ctrlList = NULL;
    e->ctrlTail = NULL;
    e->sources = NULL;
}

// Libultra alLoadNew.
void alLoadNew(ALLoadFilter *f, ALDMANew dmaNew, ALHeap *hp) {
    alFilterNew((ALFilter *)f, alAdpcmPull, (ALSetParam)alLoadParam, 0);

    f->state = alHeapDBAlloc(0, 0, hp, 1, 32);
    f->lstate = alHeapDBAlloc(0, 0, hp, 1, 32);
    f->dma = dmaNew(&f->dmaState);
    f->lastsam = 0;
    f->first = 1;
    f->memin = 0;
}

// Libultra alResampleNew.
void alResampleNew(ALResampler *r, ALHeap *hp) {
    alFilterNew((ALFilter *)r, alResamplePull, alResampleParam, 1);
    r->state = alHeapDBAlloc(0, 0, hp, 1, 32);
    r->delta = 0.0f;
    r->first = 1;
    r->motion = 0;
    r->ratio = 1.0f;
    r->upitch = 0;
    r->ctrlList = NULL;
    r->ctrlTail = NULL;
}

// Libultra alAuxBusNew.
void alAuxBusNew(ALAuxBus *m, void *sources, s32 maxSources) {
    alFilterNew((ALFilter *)m, alAuxBusPull, alAuxBusParam, 6);
    m->sourceCount = 0;
    m->maxSources = maxSources;
    m->sources = sources;
}

// Libultra alMainBusNew.
void alMainBusNew(ALMainBus *m, void *sources, s32 maxSources) {
    alFilterNew((ALFilter *)m, alMainBusPull, alMainBusParam, 7);
    m->sourceCount = 0;
    m->maxSources = maxSources;
    m->sources = sources;
}

// Libultra alSaveNew.
void alSaveNew(ALSave *f) {
    alFilterNew((ALFilter *)f, alSavePull, alSaveParam, 3);
    f->dramout = 0;
    f->first = 1;
}
