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
    /* 0x08 */ ALPan pan;
} UnkSndpEvent; // sizeof 0x10

void func_8009E884_9F484(ALEventQueue *evtq, UnkSndpEvent *evt, ALMicroTime delta);

#define AL_SNDP_PAN_EVT 2

void func_800A0ED0_A1AD0(ALSndPlayer *sndp, ALPan pan) {
    UnkSndpEvent evt;
    UnkSndState *sState = sndp->sndState;

    evt.type = AL_SNDP_PAN_EVT;
    evt.pan = pan;
    evt.state = &sState[sndp->target];
    func_8009E884_9F484(&sndp->evtq, &evt, 0);
}
