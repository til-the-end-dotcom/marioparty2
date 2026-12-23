#include "common.h"
#include "types.h"

typedef s32 (*ALSetParam)(void *, s32, void *);

typedef struct ALFilter_s {
    /* 0x00 */ struct ALFilter_s *source;
    /* 0x04 */ void *handler;
    /* 0x08 */ ALSetParam setParam;
    /* 0x0C */ s16 inp;
    /* 0x0E */ s16 outp;
    /* 0x10 */ s32 type;
} ALFilter;

f32 func_800AA74C_AB34C(f32 ivol, s32 samples, s16 ratem, u16 ratel);

inline f64 func_800AA3C8_AAFC8(f64 value, s32 *eptr);
s16 func_800AA4CC_AB0CC(f64 vol, f64 tgt, s32 count, u16 *ratel);

INCLUDE_ASM("asm/nonmatchings/AA720", func_800A9B20_AA720);

INCLUDE_ASM("asm/nonmatchings/AA720", func_800AA020_AAC20);

INCLUDE_ASM("asm/nonmatchings/AA720", func_800AA0F4_AACF4);

inline f64 func_800AA3C8_AAFC8(f64 value, s32 *eptr) {
    f64 absvalue;

    *eptr = 0;
    if (value == 0.0) {
        return value;
    }

    absvalue = (value > 0.0) ? value : -value;

    for (; absvalue >= 1.0; absvalue *= 0.5) {
        ++*eptr;
    }
    for (; absvalue < 0.5; absvalue += absvalue) {
        --*eptr;
    }

    return (value > 0.0) ? absvalue : -absvalue;
}

f64 func_800AA4A8_AB0A8(f64 in, s32 ex) {
    if (ex != 0) {
        in *= (f64)(1 << ex);
    }
    return in;
}

s16 func_800AA4CC_AB0CC(f64 vol, f64 tgt, s32 count, u16 *ratel) {
    s16 s;
    f64 invn = 1.0 / count, eps, a, fs, mant;
    s32 i_invn, ex, indx;

    if (count == 0) {
        if (tgt >= vol) {
            *ratel = 0xFFFF;
            return 0x7FFF;
        } else {
            *ratel = 0;
            return 0;
        }
    }

    if (tgt < 1.0) {
        tgt = 1.0;
    }
    if (vol <= 0) {
        vol = 1;
    }

    {
        f64 logtab[8] = { -0.912537, -0.752072, -0.607683, -0.476438, -0.356144, -0.245112, -0.142019, -0.045804 };

        a = tgt / vol;
        i_invn = (s32)(0x40000000 * invn);
        mant = func_800AA3C8_AAFC8(a, &ex);
        indx = (s32)(mant * 16);
        eps = (logtab[indx - 8] + ex) * 0.693147180559945286 / 0x40000000 + 1.0;
        fs = 1.0;

        while (i_invn) {
            if (i_invn & 1) {
                fs *= eps;
            }
            eps *= eps;
            i_invn >>= 1;
        }
    }

    fs *= fs;
    fs *= fs;
    fs *= fs;

    s = (s16)fs;
    *ratel = (s32)(0xFFFF * (fs - (f32)s));

    return s;
}

f32 func_800AA74C_AB34C(f32 ivol, s32 samples, s16 ratem, u16 ratel) {
    f32 r;
    f32 a;
    s32 i;

    samples >>= 3;
    if (samples == 0) {
        return ivol;
    }
    r = ((f32)(ratem << 16) + (f32)ratel) / 65536;
    a = 1.0;
    for (i = 0; i < 32; i++) {
        if (samples & 1) {
            a *= r;
        }
        samples >>= 1;
        if (samples == 0) {
            break;
        }
        r *= r;
    }
    ivol *= a;
    return ivol;
}

void func_800AA7D0_AB3D0(void *filter, void *handler, void *setParam, s32 type) {
    ALFilter *f = (ALFilter *)filter;

    f->source = NULL;
    f->handler = handler;
    f->setParam = setParam;
    f->inp = 0;
    f->outp = 0;
    f->type = type;
}
