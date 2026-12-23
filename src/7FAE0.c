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
} UnkSndState;

typedef struct {
    /* 0x00 */ s16 type;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ void *state;
    /* 0x08 */ union {
        ALPan pan;
        s16 vol;
        f32 pitch;
        u8 fxMix;
        char unk08[8];
    } data;
} UnkSndpEvent;

typedef struct {
    /* 0x00 */ ALPlayer node;
    /* 0x14 */ ALEventQueue evtq;
    /* 0x28 */ UnkSndpEvent nextEvent;
    /* 0x38 */ ALSynth *drvr;
    /* 0x3C */ s32 target;
    /* 0x40 */ UnkSndState *sndState;
    /* 0x44 */ s32 maxSounds;
    /* 0x48 */ s32 frameTime;
    /* 0x4C */ s32 nextDelta;
    /* 0x50 */ s32 curTime;
} UnkSndPlayer;

typedef struct {
    /* 0x00 */ ALLink node;
    /* 0x08 */ s32 delta;
    /* 0x0C */ UnkSndpEvent evt;
} UnkSndpEventListItem;

s32 func_8007F020_7FC20(UnkSndPlayer *sndp);
void func_8007F0B4_7FCB4(UnkSndPlayer *, UnkSndpEvent *);
s32 func_8009E7EC_9F3EC(ALEventQueue *, void *);
void func_8009E884_9F484(ALEventQueue *, void *, s32);
void func_8007F52C_8012C(ALEventQueue *evtq, void *state);

#define AL_SNDP_DECAY_EVT 6

#define AL_SNDP_END_EVT 7

#define AL_SNDP_FX_EVT 8

#define AL_SNDP_PAN_EVT 2

#define AL_SNDP_PITCH_EVT 4

#define AL_SNDP_PLAY_EVT 0

#define AL_SNDP_STOP_EVT 1

#define AL_SNDP_VOL_EVT 3

s32 func_8007F5D4_801D4(s32 a, f32 b);
void func_800A16B0_A22B0(ALSynth *drvr, ALVoice *voice);
s32 func_800A1750_A2350(ALSynth *drvr, ALVoice *voice, ALVoiceConfig *vc);
void func_800A1930_A2530(ALSynth *synth, ALVoice *v);
void func_800A19B0_A25B0(ALSynth *synth, ALVoice *v, ALWaveTable *table);
void func_800A1A50_A2650(ALSynth *synth, ALVoice *v, f32 pitch);
void func_800A1AE0_A26E0(ALSynth *synth, ALVoice *v, s16 volume, ALMicroTime t);
void func_800A1BA0_A27A0(ALSynth *synth, ALVoice *v, u8 fxmix);
void func_80092C90_93890(ALSynth *synth, ALVoice *v, u8 pan);

typedef struct {
    /* 0x00 */ s32 maxSounds;
    /* 0x04 */ s32 maxEvents;
    /* 0x08 */ ALHeap *heap;
} UnkSndpConfig;

void func_8009E770_9F370(ALEventQueue *evtq, UnkSndpEventListItem *items, s32 itemCount);
void *func_8009EBB0_9F7B0(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size);

void func_8007EEE0_7FAE0(UnkSndPlayer *sndp, UnkSndpConfig *c) {
    u8 *ptr;
    UnkSndpEvent evt;
    u32 i;

    sndp->maxSounds = c->maxSounds;
    sndp->target = -1;
    sndp->frameTime = 16000;
    ptr = func_8009EBB0_9F7B0(0, 0, c->heap, 1, c->maxSounds * sizeof(UnkSndState));
    sndp->sndState = (UnkSndState *)ptr;
    for (i = 0; i < c->maxSounds; i++) {
        ((UnkSndState *)ptr)[i].sound = 0;
    }

    ptr = func_8009EBB0_9F7B0(0, 0, c->heap, 1, c->maxEvents * sizeof(UnkSndpEventListItem));
    func_8009E770_9F370(&sndp->evtq, (UnkSndpEventListItem *)ptr, c->maxEvents);

    sndp->drvr = &D_800CDE50_CEA50->drvr;
    sndp->node.next = NULL;
    sndp->node.handler = (ALVoiceHandler)func_8007F020_7FC20;
    sndp->node.clientData = sndp;
    func_800A15C0_A21C0(sndp->drvr, &sndp->node);

    evt.type = 5;
    func_8009E884_9F484(&sndp->evtq, &evt, sndp->frameTime);
    sndp->nextDelta = func_8009E7EC_9F3EC(&sndp->evtq, &sndp->nextEvent);
}

s32 func_8007F020_7FC20(UnkSndPlayer *sndp) {
    UnkSndpEvent evt;

    do {
        switch (sndp->nextEvent.type) {
            case 5:
                evt.type = 5;
                evt.state = (void *)-1;
                func_8009E884_9F484(&sndp->evtq, &evt, sndp->frameTime);
                break;
            default:
                func_8007F0B4_7FCB4(sndp, &sndp->nextEvent);
                break;
        }
        sndp->nextDelta = func_8009E7EC_9F3EC(&sndp->evtq, &sndp->nextEvent);
    } while (sndp->nextDelta == 0);
    sndp->curTime += sndp->nextDelta;
    return sndp->nextDelta;
}

void func_8007F0B4_7FCB4(UnkSndPlayer *sndp, UnkSndpEvent *event) {
    ALVoiceConfig vc;
    UnkSndpEvent evt;
    UnkSndState *state;
    ALSound *sound;
    ALVoice *voice;
    s16 vol;
    s16 tmp;
    u8 pan;
    s32 decayVol;
    f32 pitch;
    s32 delta;

    state = event->state;
    sound = state->sound;
    switch (event->type) {
        case AL_SNDP_PLAY_EVT:
            voice = &state->voice;
            if (state->state != 0 || sound == NULL) {
                break;
            }
            vc.fxBus = 0;
            vc.priority = state->priority;
            vc.unityPitch = 0;
            func_800A1750_A2350(sndp->drvr, &state->voice, &vc);
            vol = sound->envelope->attackVolume * state->vol / AL_VOL_FULL;
            tmp = state->pan - AL_PAN_CENTER + sound->samplePan;
            tmp = MAX(tmp, 0);
            pan = MIN(tmp, 127);
            pitch = state->pitch;
            delta = sound->envelope->attackTime;
            func_800A19B0_A25B0(sndp->drvr, voice, sound->wavetable);
            state->state = 1;
            func_80092C90_93890(sndp->drvr, voice, pan);
            func_800A1AE0_A26E0(sndp->drvr, voice, vol, delta);
            func_800A1A50_A2650(sndp->drvr, voice, pitch);
            func_800A1BA0_A27A0(sndp->drvr, voice, state->fxMix);
            evt.type = AL_SNDP_DECAY_EVT;
            evt.state = state;
            delta = func_8007F5D4_801D4(sound->envelope->attackTime, state->pitch);
            func_8009E884_9F484(&sndp->evtq, &evt, delta);
            break;
        case AL_SNDP_STOP_EVT:
            if (state->state != 1 || sound == NULL) {
                break;
            }
            delta = func_8007F5D4_801D4(sound->envelope->releaseTime, state->pitch);
            func_800A1AE0_A26E0(sndp->drvr, &state->voice, 0, delta);
            if (delta != 0) {
                evt.type = AL_SNDP_END_EVT;
                evt.state = state;
                func_8009E884_9F484(&sndp->evtq, &evt, delta);
                state->state = 2;
            } else {
                func_800A1930_A2530(sndp->drvr, &state->voice);
                func_800A16B0_A22B0(sndp->drvr, &state->voice);
                func_8007F52C_8012C(&sndp->evtq, state);
                state->state = 0;
            }
            break;
        case AL_SNDP_PAN_EVT:
            state->pan = event->data.pan;
            if (state->state == 1 && sound != NULL) {
                tmp = state->pan - AL_PAN_CENTER + sound->samplePan;
                tmp = MAX(tmp, 0);
                pan = MIN(tmp, 127);
                func_80092C90_93890(sndp->drvr, &state->voice, pan);
            }
            break;
        case AL_SNDP_PITCH_EVT:
            state->pitch = event->data.pitch;
            if (state->pitch < 0.0001) {
                state->pitch = 0.0001f;
            }
            if (state->state == 1) {
                func_800A1A50_A2650(sndp->drvr, &state->voice, state->pitch);
            }
            break;
        case AL_SNDP_FX_EVT:
            state->fxMix = event->data.fxMix;
            if (state->state == 1) {
                func_800A1BA0_A27A0(sndp->drvr, &state->voice, state->fxMix);
            }
            break;
        case AL_SNDP_VOL_EVT:
            state->vol = event->data.vol;
            if (state->state == 1 && sound != NULL) {
                decayVol = sound->envelope->decayVolume * state->vol / AL_VOL_FULL;
                func_800A1AE0_A26E0(sndp->drvr, &state->voice, decayVol, 1000);
            }
            break;
        case AL_SNDP_DECAY_EVT:
            if (sound->envelope->decayTime != -1) {
                decayVol = sound->envelope->decayVolume * state->vol / AL_VOL_FULL;
                delta = func_8007F5D4_801D4(sound->envelope->decayTime, state->pitch);
                func_800A1AE0_A26E0(sndp->drvr, &state->voice, decayVol, delta);
                evt.type = AL_SNDP_STOP_EVT;
                evt.state = state;
                func_8009E884_9F484(&sndp->evtq, &evt, delta);
            }
            break;
        case AL_SNDP_END_EVT:
            func_800A1930_A2530(sndp->drvr, &state->voice);
            func_800A16B0_A22B0(sndp->drvr, &state->voice);
            func_8007F52C_8012C(&sndp->evtq, state);
            state->state = 0;
            break;
    }
}

void func_8007F52C_8012C(ALEventQueue *evtq, void *state) {
    ALLink *thisNode;
    ALLink *nextNode;
    UnkSndpEventListItem *thisItem;
    UnkSndpEventListItem *nextItem;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != NULL) {
        nextNode = thisNode->next;
        thisItem = (UnkSndpEventListItem *)thisNode;
        nextItem = (UnkSndpEventListItem *)nextNode;
        if (thisItem->evt.state == state) {
            if (nextItem != NULL) {
                nextItem->delta += thisItem->delta;
            }
            func_8009EB3C_9F73C(thisNode);
            func_8009EB1C_9F71C(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

s32 func_8007F5D4_801D4(s32 a, f32 b) {
    f64 d = (f32)a / b;
    s32 r;

    if (d > 2147483647.0) {
        r = 0x7FFFFFFF;
    } else {
        r = d;
    }
    return r;
}
