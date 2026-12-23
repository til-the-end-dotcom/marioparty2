#include "common.h"

#include "PR/synthInternals.h"

typedef struct {
    /* 0x00 */ ALVoice voice;
    /* 0x1C */ ALSound *sound;
    /* 0x20 */ s16 priority;
    /* 0x24 */ f32 pitch;
    /* 0x28 */ s32 state;
    /* 0x2C */ s16 vol;
    /* 0x2E */ ALPan pan;
    /* 0x2F */ u8 fxMix;
} UnkSndState; // sizeof 0x30

void func_800A0E50_A1A50(ALSndPlayer *sndp, ALSndId id, u8 priority) {
    UnkSndState *sState = sndp->sndState;

    sState[id].priority = priority;
}
