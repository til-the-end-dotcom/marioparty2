#include "common.h"
#include "types.h"

typedef struct {
    /* 0x00 */ char filter[0x14];
    /* 0x14 */ void *state;
    /* 0x18 */ s16 pan;
    /* 0x1A */ s16 volume;
    /* 0x1C */ s16 cvolL;
    /* 0x1E */ s16 cvolR;
    /* 0x20 */ s16 dryamt;
    /* 0x22 */ s16 wetamt;
    /* 0x24 */ u16 lratl;
    /* 0x26 */ s16 lratm;
    /* 0x28 */ s16 ltgt;
    /* 0x2A */ u16 rratl;
    /* 0x2C */ s16 rratm;
    /* 0x2E */ s16 rtgt;
    /* 0x30 */ s32 delta;
    /* 0x34 */ s32 segEnd;
    /* 0x38 */ s32 first;
    /* 0x3C */ void *ctrlList;
    /* 0x40 */ void *ctrlTail;
    /* 0x44 */ void *sources;
    /* 0x48 */ s32 motion;
} ALEnvMixer;

typedef struct {
    /* 0x00 */ char filter[0x14];
    /* 0x14 */ void *state;
    /* 0x18 */ void *lstate;
    /* 0x1C */ char unk1C[0x14];
    /* 0x30 */ ALDMAproc dma;
    /* 0x34 */ void *dmaState;
    /* 0x38 */ s32 sample;
    /* 0x3C */ s32 lastsam;
    /* 0x40 */ s32 first;
    /* 0x44 */ s32 memin;
} ALLoadFilter;

typedef struct {
    /* 0x00 */ char filter[0x14];
    /* 0x14 */ void *state;
    /* 0x18 */ f32 ratio;
    /* 0x1C */ s32 upitch;
    /* 0x20 */ f32 delta;
    /* 0x24 */ s32 first;
    /* 0x28 */ void *ctrlList;
    /* 0x2C */ void *ctrlTail;
    /* 0x30 */ s32 motion;
} UnkResampler;

typedef struct UnkAudioBus {
    /* 0x00 */ char filter[0x14]; // ALFilter
    /* 0x14 */ s32 sourceCount;
    /* 0x18 */ s32 maxSources;
    /* 0x1C */ void **sources;
} UnkAudioBus;

typedef struct {
    /* 0x00 */ char filter[0x14];
    /* 0x14 */ s32 dramout;
    /* 0x18 */ s32 first;
} ALSave;

void func_800A9B20_AA720(void);
void func_800AA020_AAC20(void);
void func_800AA7D0_AB3D0(void *filter, void *pull, void *param, s32 type);
void *func_8009EBB0_9F7B0(s32, s32, void *, s32, s32);
void func_800A8F00_A9B00(void);
void func_800A96E0_AA2E0(void);
void func_800AA960_AB560(void);
void func_800AAB4C_AB74C(void);
void func_800A9AEC_AA6EC(void);
void func_800A9A10_AA610(void);
void func_800AA7F0_AB3F0(void);
void func_800AA930_AB530(void);
Acmd *func_800AB7B0_AC3B0(void *filter, s16 *outp, s32 outCount, s32 sampleOffset, Acmd *p);
s32 func_800AB858_AC458(void *filter, s32 paramID, void *param);

typedef struct {
    /* 0x00 */ s16 fc;
    /* 0x02 */ s16 fgain;
    /* 0x08 */ union {
        s16 fccoef[16];
        s64 force_aligned;
    } fcvec;
    /* 0x28 */ void *fstate;
    /* 0x2C */ s32 first;
} ALLowPass;

inline void func_800A86D0_A92D0(ALLowPass *lp) {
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

INCLUDE_ASM("asm/nonmatchings/A92D0", func_800A8774_A9374);

void func_800A8C0C_A980C(ALEnvMixer *e, ALHeap *hp) {
    func_800AA7D0_AB3D0(e, func_800A9B20_AA720, func_800AA020_AAC20, 4);

    e->state = func_8009EBB0_9F7B0(0, 0, hp, 1, 0x50);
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

void func_800A8CC4_A98C4(ALLoadFilter *f, ALDMANew dmaNew, ALHeap *hp) {
    func_800AA7D0_AB3D0(f, func_800A8F00_A9B00, func_800A96E0_AA2E0, 0);

    f->state = func_8009EBB0_9F7B0(0, 0, hp, 1, 32);
    f->lstate = func_8009EBB0_9F7B0(0, 0, hp, 1, 32);
    f->dma = dmaNew(&f->dmaState);
    f->lastsam = 0;
    f->first = 1;
    f->memin = 0;
}

void func_800A8D74_A9974(UnkResampler *r, void *hp) {
    func_800AA7D0_AB3D0(r, func_800AA960_AB560, func_800AAB4C_AB74C, 1);
    r->state = func_8009EBB0_9F7B0(0, 0, hp, 1, 32);
    r->delta = 0.0f;
    r->first = 1;
    r->motion = 0;
    r->ratio = 1.0f;
    r->upitch = 0;
    r->ctrlList = NULL;
    r->ctrlTail = NULL;
}

void func_800A8E00_A9A00(UnkAudioBus *m, void *sources, s32 maxSources) {
    func_800AA7D0_AB3D0(m, func_800A9A10_AA610, func_800A9AEC_AA6EC, 6);
    m->sourceCount = 0;
    m->maxSources = maxSources;
    m->sources = sources;
}

void func_800A8E5C_A9A5C(UnkAudioBus *m, void *sources, s32 maxSources) {
    func_800AA7D0_AB3D0(m, func_800AA7F0_AB3F0, func_800AA930_AB530, 7);
    m->sourceCount = 0;
    m->maxSources = maxSources;
    m->sources = sources;
}

void func_800A8EB8_A9AB8(ALSave *f) {
    func_800AA7D0_AB3D0(f, func_800AB7B0_AC3B0, func_800AB858_AC458, 3);
    f->dramout = 0;
    f->first = 1;
}
