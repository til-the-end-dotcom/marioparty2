/*
 * Player for sound effects on top of libaudio, a changed form of the library's sndplayer.c.
 *
 * Mario Party 3: src/527E0.c.
 */
#include "common.h"
#include "PR/synthInternals.h"
#include "PR/sndp.h"
#include "types.h"
#include "libfuncs.h"

typedef struct {
    /* 0x00 */ ALLink node;
    /* 0x08 */ s32 delta;
    /* 0x0C */ HuSndpEvent evt;
} HuSndpEventItem;

s32 HuSndpVoiceHandler(HuSndpPlayer *sndp);
void HuSndpHandleEvent(HuSndpPlayer *sndp, HuSndpEvent *event);
void HuSndpRemoveEvents(ALEventQueue *evtq, void *state);

s32 HuSndpDivTime(s32 a, f32 b);

// Allocate the sound states and event queue, and add the player to the synthesizer.
void HuSndpNew(HuSndpPlayer *sndp, HuSndpConfig *c) {
    u8 *ptr;
    HuSndpEvent evt;
    u32 i;

    sndp->maxSounds = c->maxSounds;
    sndp->target = -1;
    sndp->frameTime = 16000;
    ptr = alHeapDBAlloc(0, 0, c->heap, 1, c->maxSounds * sizeof(HuSndpState));
    sndp->sndState = ptr;
    for (i = 0; i < c->maxSounds; i++) {
        ((HuSndpState *)ptr)[i].sound = NULL;
    }

    ptr = alHeapDBAlloc(0, 0, c->heap, 1, c->maxEvents * sizeof(HuSndpEventItem));
    alEvtqNew(&sndp->evtq, (ALEventListItem *)ptr, c->maxEvents);

    sndp->drvr = &alGlobals->drvr;
    sndp->node.next = NULL;
    sndp->node.handler = (ALVoiceHandler)HuSndpVoiceHandler;
    sndp->node.clientData = sndp;
    alSynAddPlayer(sndp->drvr, &sndp->node);

    evt.common.type = AL_SNDP_API_EVT;
    alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, sndp->frameTime);
    sndp->nextDelta = alEvtqNextEvent(&sndp->evtq, (ALEvent *)&sndp->nextEvent);
}

// Player callback: handle all events that are due and return the time until the next one.
s32 HuSndpVoiceHandler(HuSndpPlayer *sndp) {
    HuSndpEvent evt;

    do {
        switch (sndp->nextEvent.type) {
            case AL_SNDP_API_EVT:
                evt.common.type = AL_SNDP_API_EVT;
                evt.common.state = (void *)-1;
                alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, sndp->frameTime);
                break;
            default:
                HuSndpHandleEvent(sndp, (HuSndpEvent *)&sndp->nextEvent);
                break;
        }
        sndp->nextDelta = alEvtqNextEvent(&sndp->evtq, (ALEvent *)&sndp->nextEvent);
    } while (sndp->nextDelta == 0);
    sndp->curTime += sndp->nextDelta;
    return sndp->nextDelta;
}

// Carry out one sound event (play, stop, pan, volume, pitch, effect mix, decay, end).
void HuSndpHandleEvent(HuSndpPlayer *sndp, HuSndpEvent *event) {
    ALVoiceConfig vc;
    HuSndpEvent evt;
    HuSndpState *state;
    ALSound *sound;
    ALVoice *voice;
    s16 vol;
    s16 tmp;
    u8 pan;
    s32 decayVol;
    f32 pitch;
    s32 delta;

    state = event->common.state;
    sound = state->sound;
    switch (event->common.type) {
        case AL_SNDP_PLAY_EVT:
            voice = &state->voice;
            if (state->state != AL_STOPPED || sound == NULL) {
                break;
            }
            vc.fxBus = 0;
            vc.priority = state->priority;
            vc.unityPitch = 0;
            alSynAllocVoice(sndp->drvr, &state->voice, &vc);
            vol = sound->envelope->attackVolume * state->vol / AL_VOL_FULL;
            tmp = state->pan - AL_PAN_CENTER + sound->samplePan;
            tmp = MAX(tmp, 0);
            pan = MIN(tmp, 127);
            pitch = state->pitch;
            delta = sound->envelope->attackTime;
            alSynStartVoice(sndp->drvr, voice, sound->wavetable);
            state->state = AL_PLAYING;
            alSynSetPan(sndp->drvr, voice, pan);
            alSynSetVol(sndp->drvr, voice, vol, delta);
            alSynSetPitch(sndp->drvr, voice, pitch);
            alSynSetFXMix(sndp->drvr, voice, state->fxMix);
            evt.common.type = AL_SNDP_DECAY_EVT;
            evt.common.state = state;
            delta = HuSndpDivTime(sound->envelope->attackTime, state->pitch);
            alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, delta);
            break;
        case AL_SNDP_STOP_EVT:
            if (state->state != AL_PLAYING || sound == NULL) {
                break;
            }
            delta = HuSndpDivTime(sound->envelope->releaseTime, state->pitch);
            alSynSetVol(sndp->drvr, &state->voice, 0, delta);
            if (delta != 0) {
                evt.common.type = AL_SNDP_END_EVT;
                evt.common.state = state;
                alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, delta);
                state->state = AL_STOPPING;
            } else {
                alSynStopVoice(sndp->drvr, &state->voice);
                alSynFreeVoice(sndp->drvr, &state->voice);
                HuSndpRemoveEvents(&sndp->evtq, state);
                state->state = AL_STOPPED;
            }
            break;
        case AL_SNDP_PAN_EVT:
            state->pan = event->pan.pan;
            if (state->state == AL_PLAYING && sound != NULL) {
                tmp = state->pan - AL_PAN_CENTER + sound->samplePan;
                tmp = MAX(tmp, 0);
                pan = MIN(tmp, 127);
                alSynSetPan(sndp->drvr, &state->voice, pan);
            }
            break;
        case AL_SNDP_PITCH_EVT:
            state->pitch = event->pitch.pitch;
            if (state->pitch < 0.0001) {
                state->pitch = 0.0001f;
            }
            if (state->state == AL_PLAYING) {
                alSynSetPitch(sndp->drvr, &state->voice, state->pitch);
            }
            break;
        case AL_SNDP_FX_EVT:
            state->fxMix = event->fx.mix;
            if (state->state == AL_PLAYING) {
                alSynSetFXMix(sndp->drvr, &state->voice, state->fxMix);
            }
            break;
        case AL_SNDP_VOL_EVT:
            state->vol = event->vol.vol;
            if (state->state == AL_PLAYING && sound != NULL) {
                decayVol = sound->envelope->decayVolume * state->vol / AL_VOL_FULL;
                alSynSetVol(sndp->drvr, &state->voice, decayVol, 1000);
            }
            break;
        case AL_SNDP_DECAY_EVT:
            if (sound->envelope->decayTime != -1) {
                decayVol = sound->envelope->decayVolume * state->vol / AL_VOL_FULL;
                delta = HuSndpDivTime(sound->envelope->decayTime, state->pitch);
                alSynSetVol(sndp->drvr, &state->voice, decayVol, delta);
                evt.common.type = AL_SNDP_STOP_EVT;
                evt.common.state = state;
                alEvtqPostEvent(&sndp->evtq, (ALEvent *)&evt, delta);
            }
            break;
        case AL_SNDP_END_EVT:
            alSynStopVoice(sndp->drvr, &state->voice);
            alSynFreeVoice(sndp->drvr, &state->voice);
            HuSndpRemoveEvents(&sndp->evtq, state);
            state->state = AL_STOPPED;
            break;
    }
}

// Drop every queued event that belongs to a sound state.
void HuSndpRemoveEvents(ALEventQueue *evtq, void *state) {
    ALLink *thisNode;
    ALLink *nextNode;
    HuSndpEventItem *thisItem;
    HuSndpEventItem *nextItem;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != NULL) {
        nextNode = thisNode->next;
        thisItem = (HuSndpEventItem *)thisNode;
        nextItem = (HuSndpEventItem *)nextNode;
        if (thisItem->evt.common.state == state) {
            if (nextItem != NULL) {
                nextItem->delta += thisItem->delta;
            }
            alUnlink(thisNode);
            alLink(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

// a / b, limited to the largest s32.
s32 HuSndpDivTime(s32 a, f32 b) {
    f64 d = (f32)a / b;
    s32 r;

    if (d > 2147483647.0) {
        r = 0x7FFFFFFF;
    } else {
        r = d;
    }
    return r;
}
