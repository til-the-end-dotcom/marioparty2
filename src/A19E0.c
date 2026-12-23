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

typedef struct {
    /* 0x00 */ s16 type;
    /* 0x04 */ UnkSndState *state;
    /* 0x08 */ f32 pitch;
} UnkSndpEvent; // sizeof 0x10

void func_8009E884_9F484(ALEventQueue *evtq, UnkSndpEvent *evt, ALMicroTime delta);

#define AL_SNDP_PITCH_EVT 4

s32 func_800A0DE0_A19E0(ALSndPlayer *sndp) {
    UnkSndState *sState = sndp->sndState;

    return sState[sndp->target].state;
}

void func_800A0E00_A1A00(ALSndPlayer *sndp, f32 pitch) {
    UnkSndpEvent evt;
    UnkSndState *sState = sndp->sndState;

    evt.type = AL_SNDP_PITCH_EVT;
    evt.state = &sState[sndp->target];
    evt.pitch = pitch;
    func_8009E884_9F484(&sndp->evtq, &evt, 0);
}
