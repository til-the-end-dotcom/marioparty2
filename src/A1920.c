#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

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
    /* 0x08 */ char unk08[8];
} UnkSndpEvent; // sizeof 0x10

#define AL_SNDP_PLAY_EVT 0
#define AL_SNDP_STOP_EVT 1

void func_8009E884_9F484(ALEventQueue *evtq, UnkSndpEvent *evt, ALMicroTime delta);

void func_800A0D20_A1920(ALSndPlayer *sndp, ALSndId id) {
    sndp->target = id;
}

void func_800A0D30_A1930(ALSndPlayer *sndp) {
    UnkSndpEvent evt;
    UnkSndState *sState = sndp->sndState;

    if (sState[sndp->target].state == AL_STOPPED) {
        evt.type = AL_SNDP_PLAY_EVT;
        evt.state = &sState[sndp->target];
        func_8009E884_9F484(&sndp->evtq, &evt, 0);
    }
}

void func_800A0D90_A1990(ALSndPlayer *sndp) {
    UnkSndpEvent evt;
    UnkSndState *sState = sndp->sndState;

    evt.type = AL_SNDP_STOP_EVT;
    evt.state = &sState[sndp->target];
    func_8009E884_9F484(&sndp->evtq, &evt, 0);
}
