/* libultra: audio/sndpallocate.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "libfuncs.h"
typedef struct AudioManager_s {
    /* 0x00 */ ALPlayer *head;
    /* 0x04 */ ALPlayer *unk_04;
    /* 0x08 */ ALPlayer *unk_08;
    /* 0x0C */ HuSndpPlayer *sndp;
    /* 0x10 */ char unk_10[0x10];
    /* 0x20 */ ALLink unk_20;
    /* 0x28 */ s32 paramSamples;
    /* 0x2C */ s32 curSamples;
    /* 0x30 */ char unk_30[8];
    /* 0x38 */ ALLink *unk_38;
    /* 0x3C */ char unk_3C[4];
    /* 0x40 */ struct ALMainBus_s *mainBus;
    /* 0x44 */ char unk_44[8];
    /* 0x4C */ s32 outputRate;
} AudioManager;
typedef struct ALSoundState_s {
    /* 0x00 */ ALVoice voice;
    /* 0x1C */ ALSound *sound;
    /* 0x20 */ s16 priority;
    /* 0x24 */ f32 pitch;
    /* 0x28 */ s32 state;
    /* 0x2C */ s16 vol;
    /* 0x2E */ ALPan pan;
    /* 0x2F */ u8 fxMix;
} HuSndpState;

// Libultra alSndpAllocate.
ALSndId alSndpAllocate(HuSndpPlayer *sndp, ALSound *sound) {
    HuSndpState *sState = sndp->sndState;
    ALSndId i;

    for (i = 0; i < sndp->maxSounds; i++) {
        if (sState[i].sound == NULL) {
            sState[i].sound = sound;
            sState[i].priority = AL_DEFAULT_PRIORITY;
            sState[i].state = AL_STOPPED;
            sState[i].pitch = 1.0f;
            sState[i].pan = AL_PAN_CENTER;
            sState[i].fxMix = AL_DEFAULT_FXMIX;
            sState[i].vol = 32767 * sound->sampleVolume / AL_VOL_FULL;
            return i;
        }
    }

    return -1;
}
