#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

void func_800A1430_A2030(ALSynth *drvr);
s32 func_800A1558_A2158(ALSynth *drvr, ALPlayer **client);

s32 func_800A14C4_A20C4(ALSynth *synth, s32 micros);

void func_800A8C0C_A980C(void *e, ALHeap *hp);
void func_800A8CC4_A98C4(void *f, ALDMANew dmaNew, ALHeap *hp);
void func_800A8D74_A9974(void *r, ALHeap *hp);
void func_800A8E00_A9A00(void *m, void *sources, s32 maxSources);
void func_800A8E5C_A9A5C(void *m, void *sources, s32 maxSources);
void func_800A8EB8_A9AB8(void *f);
void func_800A96E0_AA2E0(void *filter, s32 paramID, void *param);
s32 func_800AA020_AAC20(void *filter, s32 paramID, void *param);
s32 func_800AA930_AB530(void *filter, s32 paramID, void *param);
s32 func_800AAB4C_AB74C(void *filter, s32 paramID, void *param);
s32 func_800AB858_AC458(void *filter, s32 paramID, void *param);
void *func_8009EBB0_9F7B0(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size);
ALFxRef func_800A1C40_A2840(ALSynth *s, s16 bus, ALSynConfig *c, ALHeap *hp);
s32 func_800A9AEC_AA6EC(void *filter, s32 paramID, void *param);

void func_800A0F70_A1B70(ALSynth *drvr, ALSynConfig *c) {
    s32 i;
    PVoice *pv;
    PVoice *pvoices;
    ALHeap *hp = c->heap;
    void *save;
    ALFilter **sources;
    ALParam *params;
    ALParam *paramPtr;

    drvr->head = NULL;
    drvr->numPVoices = c->maxPVoices;
    drvr->curSamples = 0;
    drvr->paramSamples = 0;
    drvr->outputRate = c->outputRate;
    drvr->maxOutSamples = 160;
    drvr->dma = (ALDMANew)c->dmaproc;

    save = func_8009EBB0_9F7B0(0, 0, hp, 1, 0x1C);
    func_800A8EB8_A9AB8(save);
    drvr->outputFilter = (ALFilter *)save;

    drvr->auxBus = func_8009EBB0_9F7B0(0, 0, hp, 1, sizeof(ALAuxBus));
    drvr->maxAuxBusses = 1;
    sources = func_8009EBB0_9F7B0(0, 0, hp, c->maxPVoices, sizeof(ALFilter *));
    func_800A8E00_A9A00(drvr->auxBus, sources, c->maxPVoices);

    drvr->mainBus = func_8009EBB0_9F7B0(0, 0, hp, 1, sizeof(ALMainBus));
    sources = func_8009EBB0_9F7B0(0, 0, hp, c->maxPVoices, sizeof(ALFilter *));
    func_800A8E5C_A9A5C(drvr->mainBus, sources, c->maxPVoices);

    if (c->fxType != AL_FX_NONE) {
        func_800A1C40_A2840(drvr, 0, c, hp);
    } else {
        func_800AA930_AB530(drvr->mainBus, AL_FILTER_ADD_SOURCE, drvr->auxBus);
    }

    drvr->pFreeList.next = NULL;
    drvr->pFreeList.prev = NULL;
    drvr->pLameList.next = NULL;
    drvr->pLameList.prev = NULL;
    drvr->pAllocList.next = NULL;
    drvr->pAllocList.prev = NULL;

    pvoices = func_8009EBB0_9F7B0(0, 0, hp, c->maxPVoices, sizeof(PVoice));
    for (i = 0; i < c->maxPVoices; i++) {
        pv = &pvoices[i];
        func_8009EB1C_9F71C((ALLink *)pv, &drvr->pFreeList);
        pv->vvoice = NULL;

        func_800A8CC4_A98C4(&pv->decoder, drvr->dma, hp);
        func_800A96E0_AA2E0(&pv->decoder, AL_FILTER_SET_SOURCE, NULL);

        func_800A8D74_A9974(&pv->resampler, hp);
        func_800AAB4C_AB74C(&pv->resampler, AL_FILTER_SET_SOURCE, &pv->decoder);

        func_800A8C0C_A980C(&pv->envmixer, hp);
        func_800AA020_AAC20(&pv->envmixer, AL_FILTER_SET_SOURCE, &pv->resampler);

        func_800A9AEC_AA6EC(drvr->auxBus, AL_FILTER_ADD_SOURCE, &pv->envmixer);

        pv->channelKnob = (ALFilter *)&pv->envmixer;
    }

    func_800AB858_AC458(save, AL_FILTER_SET_SOURCE, drvr->mainBus);

    params = func_8009EBB0_9F7B0(0, 0, hp, c->maxUpdates, sizeof(ALParam));
    drvr->paramList = NULL;
    for (i = 0; i < c->maxUpdates; i++) {
        paramPtr = &params[i];
        paramPtr->next = drvr->paramList;
        drvr->paramList = paramPtr;
    }

    drvr->heap = hp;
}

Acmd *func_800A123C_A1E3C(Acmd *cmdList, s32 *cmdLen, s16 *outBuf, s32 outLen) {
    ALPlayer *client;
    ALFilter *output;
    ALSynth *drvr = &D_800CDE50_CEA50->drvr;
    s16 tmp = 0;
    Acmd *cmdlEnd = cmdList;
    Acmd *cmdPtr;
    s32 nOut;
    s16 *lOutBuf = outBuf;

    if (drvr->head == NULL) {
        *cmdLen = 0;
        return cmdList;
    }

    for (drvr->paramSamples = func_800A1558_A2158(drvr, &client); drvr->paramSamples - drvr->curSamples < outLen;
         drvr->paramSamples = func_800A1558_A2158(drvr, &client)) {
        drvr->paramSamples &= ~0xF;
        client->samplesLeft += func_800A14C4_A20C4(drvr, (*client->handler)(client));
    }

    drvr->paramSamples &= ~0xF;

    while (outLen > 0) {
        nOut = MIN(drvr->maxOutSamples, outLen);

        cmdPtr = cmdlEnd;
        aSegment(cmdPtr++, 0, 0);
        output = drvr->outputFilter;
        (*output->setParam)(output, AL_FILTER_SET_DRAM, lOutBuf);
        cmdlEnd = (*output->handler)(output, &tmp, nOut, drvr->curSamples, cmdPtr);

        outLen -= nOut;
        lOutBuf += nOut << 1;
        drvr->curSamples += nOut;
    }

    *cmdLen = (s32)(cmdlEnd - cmdList);

    func_800A1430_A2030(drvr);

    return cmdlEnd;
}

ALParam *func_800A13EC_A1FEC(void) {
    ALParam *update = NULL;
    ALSynth *drvr = &D_800CDE50_CEA50->drvr;

    if (drvr->paramList != NULL) {
        update = drvr->paramList;
        drvr->paramList = drvr->paramList->next;
        update->next = NULL;
    }
    return update;
}

void func_800A1418_A2018(ALParam *param) {
    ALSynth *drvr = &D_800CDE50_CEA50->drvr;

    param->next = drvr->paramList;
    drvr->paramList = param;
}

void func_800A1430_A2030(ALSynth *drvr) {
    ALLink *dl;

    while ((dl = drvr->pLameList.next) != NULL) {
        func_8009EB3C_9F73C(dl);
        func_8009EB1C_9F71C(dl, &drvr->pFreeList);
    }
}

void func_800A1484_A2084(ALSynth *drvr, PVoice *pvoice) {
    func_8009EB3C_9F73C((ALLink *)pvoice);
    func_8009EB1C_9F71C((ALLink *)pvoice, &drvr->pLameList);
}

s32 func_800A14C4_A20C4(ALSynth *synth, s32 micros) {
    f32 tmp = ((f32)micros) * synth->outputRate / 1000000.0 + 0.5;

    return (s32)tmp;
}

s32 func_800A150C_A210C(ALSynth *synth, s32 micros) {
    f32 tmp = ((f32)micros) * synth->outputRate / 1000000.0 + 0.5;

    return (s32)tmp & ~0xF;
}

s32 func_800A1558_A2158(ALSynth *drvr, ALPlayer **client) {
    ALMicroTime delta = 0x7FFFFFFF;
    ALPlayer *cl;

    *client = NULL;

    for (cl = drvr->head; cl != NULL; cl = cl->next) {
        if ((cl->samplesLeft - drvr->curSamples) < delta) {
            *client = cl;
            delta = cl->samplesLeft - drvr->curSamples;
        }
    }

    return (*client)->samplesLeft;
}
