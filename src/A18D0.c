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

void func_800A0CD0_A18D0(ALSndPlayer *sndp, ALSndId id) {
    UnkSndState *sState = sndp->sndState;

    if (sState[id].state == AL_STOPPED) {
        sState[id].sound = NULL;
        if (sndp->target == id) {
            sndp->target = -1;
        }
    }
}
