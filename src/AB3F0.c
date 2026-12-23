#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

#define AL_AUX_L_OUT 0x6C0

#define AL_AUX_R_OUT 0x800

#define AL_MAIN_L_OUT 0x440

#define AL_MAIN_R_OUT 0x580

typedef struct {
    /* 0x00 */ ALFilter filter;
    /* 0x14 */ void *state;
    /* 0x18 */ f32 ratio;
    /* 0x1C */ s32 upitch;
    /* 0x20 */ f32 delta;
    /* 0x24 */ s32 first;
    /* 0x28 */ void *ctrlList;
    /* 0x2C */ void *ctrlTail;
    /* 0x30 */ s32 motion;
} ALResampler;

Acmd *func_800AA7F0_AB3F0(void *filter, s16 *outp, s32 outCount, s32 sampleOffset, Acmd *p) {
    Acmd *ptr = p;
    ALMainBus *m = (ALMainBus *)filter;
    ALFilter **sources = m->sources;
    s32 i;

    aClearBuffer(ptr++, AL_MAIN_L_OUT, outCount << 1);
    aClearBuffer(ptr++, AL_MAIN_R_OUT, outCount << 1);

    for (i = 0; i < m->sourceCount; i++) {
        ptr = (*sources[i]->handler)(sources[i], outp, outCount, sampleOffset, ptr);
        aSetBuffer(ptr++, 0, 0, 0, outCount << 1);
        aMix(ptr++, 0, 0x7FFF, AL_AUX_L_OUT, AL_MAIN_L_OUT);
        aMix(ptr++, 0, 0x7FFF, AL_AUX_R_OUT, AL_MAIN_R_OUT);
    }
    return ptr;
}

s32 func_800AA930_AB530(void *filter, s32 paramID, void *param) {
    ALMainBus *m = (ALMainBus *)filter;
    ALFilter **sources = m->sources;

    if (paramID == 2) {
        sources[m->sourceCount++] = (ALFilter *)param;
    }
    return 0;
}

Acmd *func_800AA960_AB560(void *filter, s16 *outp, s32 outCount, s32 sampleOffset, Acmd *p) {
    ALResampler *f = (ALResampler *)filter;
    Acmd *ptr = p;
    s16 inp;
    s32 inCount;
    ALFilter *source = f->filter.source;
    s32 incr;
    f32 finCount;

    inp = 0x140;

    if (!outCount) {
        return ptr;
    }

    if (f->upitch) {
        ptr = (*source->handler)(source, &inp, outCount, sampleOffset, p);
        aDMEMMove(ptr++, inp, *outp, outCount << 1);
    } else {
        if (f->ratio > 1.99996) {
            f->ratio = 1.99996;
        }

        f->ratio = (s32)(f->ratio * 0x8000);
        f->ratio = f->ratio / 0x8000;

        finCount = f->delta + (f->ratio * (f32)outCount);
        inCount = (s32)finCount;
        f->delta = finCount - (f32)inCount;

        ptr = (*source->handler)(source, &inp, inCount, sampleOffset, p);

        incr = (s32)(f->ratio * 0x8000);
        aSetBuffer(ptr++, 0, inp, *outp, outCount << 1);
        aResample(ptr++, f->first, incr, osVirtualToPhysical(f->state));
        f->first = 0;
    }

    return ptr;
}

s32 func_800AAB4C_AB74C(void *filter, s32 paramID, void *param) {
    ALFilter *f = (ALFilter *)filter;
    ALResampler *r = (ALResampler *)filter;
    union {
        f32 f;
        s32 i;
    } data;

    switch (paramID) {
        case AL_FILTER_SET_SOURCE:
            f->source = (ALFilter *)param;
            break;
        case AL_FILTER_RESET:
            r->delta = 0.0;
            r->first = 1;
            r->motion = AL_STOPPED;
            r->upitch = 0;
            if (f->source) {
                (*f->source->setParam)(f->source, AL_FILTER_RESET, 0);
            }
            break;
        case AL_FILTER_START:
            r->motion = AL_PLAYING;
            if (f->source) {
                (*f->source->setParam)(f->source, AL_FILTER_START, 0);
            }
            break;
        case AL_FILTER_SET_PITCH:
            data.i = (s32)param;
            r->ratio = data.f;
            break;
        case AL_FILTER_SET_UNITY_PITCH:
            r->upitch = 1;
            break;
        default:
            if (f->source) {
                (*f->source->setParam)(f->source, paramID, param);
            }
            break;
    }
    return 0;
}
