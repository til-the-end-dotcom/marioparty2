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

INCLUDE_ASM("asm/nonmatchings/AA720", func_800A9B20_AA720);

INCLUDE_ASM("asm/nonmatchings/AA720", func_800AA020_AAC20);

INCLUDE_ASM("asm/nonmatchings/AA720", func_800AA0F4_AACF4);

INCLUDE_ASM("asm/nonmatchings/AA720", func_800AA3C8_AAFC8);

f64 func_800AA4A8_AB0A8(f64 in, s32 ex) {
    if (ex != 0) {
        in *= (f64)(1 << ex);
    }
    return in;
}

INCLUDE_RODATA("asm/nonmatchings/AA720", D_800D4640_D5240);

INCLUDE_ASM("asm/nonmatchings/AA720", func_800AA4CC_AB0CC);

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
