#ifndef __SNDP_H__
#define __SNDP_H__

#include "PR/libaudio.h"

/* private types of the sound player of libaudio */

#define AL_SNDP_PLAY_EVT 0
#define AL_SNDP_STOP_EVT 1
#define AL_SNDP_PAN_EVT 2
#define AL_SNDP_VOL_EVT 3
#define AL_SNDP_PITCH_EVT 4
#define AL_SNDP_API_EVT 5
#define AL_SNDP_DECAY_EVT 6
#define AL_SNDP_END_EVT 7
#define AL_SNDP_FX_EVT 8

typedef struct {
    /* 0x00 */ ALVoice voice;
    /* 0x1C */ ALSound *sound;
    /* 0x20 */ s16 priority;
    /* 0x24 */ f32 pitch;
    /* 0x28 */ s32 state;
    /* 0x2C */ s16 vol;
    /* 0x2E */ ALPan pan;
    /* 0x2F */ u8 fxMix;
} HuSndpState; // sizeof 0x30

typedef union {
    ALEvent msg;
    struct {
        s16 type;
        HuSndpState *state;
    } common;
    struct {
        s16 type;
        HuSndpState *state;
        s16 vol;
    } vol;
    struct {
        s16 type;
        HuSndpState *state;
        f32 pitch;
    } pitch;
    struct {
        s16 type;
        HuSndpState *state;
        ALPan pan;
    } pan;
    struct {
        s16 type;
        HuSndpState *state;
        u8 mix;
    } fx;
} HuSndpEvent; // sizeof 0x10

#endif
