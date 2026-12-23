#include "common.h"
#include "PR/n_libaudio.h"
#include "PR/synthInternals.h"
#include "types.h"

typedef struct {
    /* 0x00 */ ALFilter filter;
    /* 0x14 */ s32 dramout;
    /* 0x18 */ s32 first;
} ALSave;

#define AL_MAIN_L_OUT 0x440

#define AL_MAIN_R_OUT 0x580

void func_800ABED8_ACAD8(N_ALSeqPlayer *seqp);
char func_800AF3C0_AFFC0(ALSeq *seq, s32 *pDeltaTicks);
void func_800AF63C_B023C(ALSeq *seq, ALSeqMarker *m);
void func_800AC9D0_AD5D0(N_ALSeqPlayer *seqp, N_ALEvent *event);
void func_800AD1E0_ADDE0(N_ALSeqPlayer *seqp, f32 tempo);
N_ALVoiceState *func_800ACA3C_AD63C(N_ALSeqPlayer *seqp, u8 key, u8 vel, u8 channel);
void func_800ACA8C_AD68C(N_ALSeqPlayer *seqp, N_ALVoice *voice);
N_ALVoiceState *func_800ACAF0_AD6F0(N_ALSeqPlayer *seqp, u8 key, u8 channel);
ALSound *func_800ACB44_AD744(N_ALSeqPlayer *seqp, u8 key, u8 vel, u8 chan);
s16 func_800ACC18_AD818(N_ALVoiceState *vs, N_ALSeqPlayer *seqp);
s32 func_800ACC88_AD888(N_ALVoiceState *vs, ALMicroTime t);
ALPan func_800ACCA4_AD8A4(N_ALVoiceState *vs, N_ALSeqPlayer *seqp);
char func_800ACE0C_ADA0C(N_ALSeqPlayer *seqp, N_ALVoice *voice, ALMicroTime killTime);
void func_800ACEBC_ADABC(N_ALSeqPlayer *seqp, ALBank *b);
void func_800ACFBC_ADBBC(N_ALSeqPlayer *seqp, s32 chan);
void func_800ACF68_ADB68(N_ALSeqPlayer *seqp, ALInstrument *inst, s32 chan);
void func_800AD0F0_ADCF0(N_ALSeqPlayer *seqp, N_ALVoiceState *vs);
void *func_8009EBB0_9F7B0(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size);
void func_800AD03C_ADC3C(N_ALSeqPlayer *seqp);
void func_8009E770_9F370(ALEventQueue *evtq, ALEventListItem *items, s32 itemCount);
ALMicroTime func_800ABA04_AC604(void *node);
void func_800A15C0_A21C0(ALSynth *synth, ALPlayer *client);
void func_800ABFA8_ACBA8(N_ALSeqPlayer *seqp);
void func_8009E884_9F484(ALEventQueue *evtq, ALEvent *evt,
                                ALMicroTime delta);
void func_800A1930_A2530(ALSynth *synth, N_ALVoice *voice);
void func_800A16B0_A22B0(ALSynth *synth, N_ALVoice *voice);
void func_800A1AE0_A26E0(ALSynth *synth, N_ALVoice *voice, s16 vol, ALMicroTime t);
void func_800A1A50_A2650(ALSynth *synth, N_ALVoice *voice, f32 pitch);
void func_800AC1A8_ACDA8(N_ALSeqPlayer *seqp, N_ALEvent *event);
void func_8009EA08_9F608(ALEventQueue *evtq, s16 type);
void func_800ACCE8_AD8E8(N_ALSeqPlayer *seqp, N_ALVoice *voice, ALMicroTime deltaTime);
ALMicroTime func_8009E7EC_9F3EC(ALEventQueue *evtq, N_ALEvent *evt);
s32 func_800A1750_A2350(ALSynth *synth, N_ALVoice *voice, ALVoiceConfig *vc);
f32 func_800A1CE0_A28E0(s32 cents);
void func_80092AF0_936F0(ALSynth *synth, N_ALVoice *voice, ALWaveTable *w, f32 pitch, s16 vol, ALPan pan, u8 fxmix, ALMicroTime t);
void func_80092C90_93890(ALSynth *synth, N_ALVoice *voice, u8 pan);
void func_800A1BA0_A27A0(ALSynth *synth, N_ALVoice *voice, u8 fxmix);
void func_8009EB3C_9F73C(ALLink *element);
void func_8009EB1C_9F71C(ALLink *element, ALLink *after);
void func_800AD220_ADE20(ALSynth *synth, N_ALVoice *voice, s16 priority);

Acmd *func_800AB7B0_AC3B0(void *filter, s16 *outp, s32 outCount, s32 sampleOffset, Acmd *p) {
    Acmd *ptr = p;
    ALSave *f = (ALSave *)filter;
    ALFilter *source = f->filter.source;

    ptr = (*source->handler)(source, outp, outCount, sampleOffset, p);

    aSetBuffer(ptr++, 0, 0, 0, outCount << 1);
    aInterleave(ptr++, AL_MAIN_L_OUT, AL_MAIN_R_OUT);
    aSetBuffer(ptr++, 0, 0, 0, outCount << 2);
    aSaveBuffer(ptr++, f->dramout);

    return ptr;
}

s32 func_800AB858_AC458(void *filter, s32 paramID, void *param) {
    ALSave *a = (ALSave *)filter;
    ALFilter *f = (ALFilter *)filter;
    s32 pp = (s32)param;

    switch (paramID) {
        case 1:
            f->source = (ALFilter *)param;
            break;
        case 6:
            a->dramout = pp;
            break;
        default:
            break;
    }
    return 0;
}

void func_800AB880_AC480(N_ALSeqPlayer *seqp, ALSeqpConfig *c) {
    s32 i;
    N_ALEventListItem *items;
    N_ALVoiceState *vs;
    N_ALVoiceState *voices;
    ALHeap *hp = c->heap;

    seqp->bank = 0;
    seqp->target = NULL;
    seqp->drvr = D_800CDE50_CEA50;
    seqp->chanMask = 0xFF;
    seqp->uspt = 488;
    seqp->nextDelta = 0;
    seqp->state = AL_STOPPED;
    seqp->vol = 0x7FFF;
    seqp->debugFlags = c->debugFlags;
    seqp->frameTime = AL_USEC_PER_FRAME;
    seqp->curTime = 0;
    seqp->initOsc = c->initOsc;
    seqp->updateOsc = c->updateOsc;
    seqp->stopOsc = c->stopOsc;
    seqp->loopStart = 0;
    seqp->loopEnd = 0;
    seqp->loopCount = 0;
    seqp->nextEvent.type = AL_SEQP_API_EVT;
    seqp->maxChannels = c->maxChannels;
    seqp->chanState = func_8009EBB0_9F7B0(0, 0, hp, c->maxChannels, sizeof(ALChanState));
    func_800AD03C_ADC3C(seqp);
    voices = func_8009EBB0_9F7B0(0, 0, hp, c->maxVoices, sizeof(N_ALVoiceState));
    seqp->vFreeList = 0;
    for (i = 0; i < c->maxVoices; i++) {
        vs = &voices[i];
        vs->next = seqp->vFreeList;
        seqp->vFreeList = vs;
    }
    seqp->vAllocHead = 0;
    seqp->vAllocTail = 0;
    items = func_8009EBB0_9F7B0(0, 0, hp, c->maxEvents, sizeof(N_ALEventListItem));
    func_8009E770_9F370(&seqp->evtq, (ALEventListItem *)items, c->maxEvents);
    seqp->node.next = NULL;
    seqp->node.handler = func_800ABA04_AC604;
    seqp->node.clientData = seqp;
    func_800A15C0_A21C0(D_800CDE50_CEA50, &seqp->node);
}

ALMicroTime func_800ABA04_AC604(void *node) {
    N_ALSeqPlayer *seqp = (N_ALSeqPlayer *)node;
    N_ALEvent evt;
    N_ALVoice *voice;
    ALMicroTime delta;
    N_ALVoiceState *vs;
    void *oscState;
    f32 oscValue;
    u8 chan;

    do {
        switch (seqp->nextEvent.type) {
            case AL_SEQ_REF_EVT:
                func_800ABFA8_ACBA8(seqp);
                break;
            case AL_SEQP_API_EVT:
                evt.type = AL_SEQP_API_EVT;
                func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, seqp->frameTime);
                break;
            case AL_NOTE_END_EVT:
                voice = seqp->nextEvent.msg.note.voice;
                func_800A1930_A2530(seqp->drvr, voice);
                func_800A16B0_A22B0(seqp->drvr, voice);
                vs = (N_ALVoiceState *)voice->clientPrivate;
                if (vs->flags) {
                    func_800AD0F0_ADCF0(seqp, vs);
                }
                func_800ACA8C_AD68C(seqp, voice);
                break;
            case AL_SEQP_ENV_EVT:
                voice = seqp->nextEvent.msg.vol.voice;
                vs = (N_ALVoiceState *)voice->clientPrivate;
                if (vs->envPhase == AL_PHASE_ATTACK) {
                    vs->envPhase = AL_PHASE_DECAY;
                }
                delta = seqp->nextEvent.msg.vol.delta;
                vs->envGain = seqp->nextEvent.msg.vol.vol;
                vs->envEndTime = seqp->curTime + delta;
                func_800A1AE0_A26E0(seqp->drvr, voice, func_800ACC18_AD818(vs, seqp), delta);
                break;
            case AL_TREM_OSC_EVT:
                vs = seqp->nextEvent.msg.osc.vs;
                oscState = seqp->nextEvent.msg.osc.oscState;
                delta = (*seqp->updateOsc)(oscState, &oscValue);
                vs->tremelo = (u8)oscValue;
                func_800A1AE0_A26E0(seqp->drvr, &vs->voice, func_800ACC18_AD818(vs, seqp), func_800ACC88_AD888(vs, seqp->curTime));
                evt.type = AL_TREM_OSC_EVT;
                evt.msg.osc.vs = vs;
                evt.msg.osc.oscState = oscState;
                func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, delta);
                break;
            case AL_VIB_OSC_EVT:
                vs = seqp->nextEvent.msg.osc.vs;
                oscState = seqp->nextEvent.msg.osc.oscState;
                chan = seqp->nextEvent.msg.osc.chan;
                delta = (*seqp->updateOsc)(oscState, &oscValue);
                vs->vibrato = oscValue;
                func_800A1A50_A2650(seqp->drvr, &vs->voice, vs->pitch * vs->vibrato * seqp->chanState[chan].pitchBend);
                evt.type = AL_VIB_OSC_EVT;
                evt.msg.osc.vs = vs;
                evt.msg.osc.oscState = oscState;
                evt.msg.osc.chan = chan;
                func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, delta);
                break;
            case AL_SEQP_MIDI_EVT:
                func_800AC1A8_ACDA8(seqp, &seqp->nextEvent);
                break;
            case AL_SEQP_META_EVT:
                func_800AC9D0_AD5D0(seqp, &seqp->nextEvent);
                break;
            case AL_SEQP_PLAY_EVT:
                if (seqp->state != AL_PLAYING) {
                    seqp->state = AL_PLAYING;
                    func_800ABED8_ACAD8(seqp);
                }
                break;
            case AL_SEQP_STOP_EVT:
                if (seqp->state == AL_STOPPING) {
                    for (vs = seqp->vAllocHead; vs != NULL; vs = seqp->vAllocHead) {
                        func_800A1930_A2530(seqp->drvr, &vs->voice);
                        func_800A16B0_A22B0(seqp->drvr, &vs->voice);
                        if (vs->flags) {
                            func_800AD0F0_ADCF0(seqp, vs);
                        }
                        func_800ACA8C_AD68C(seqp, &vs->voice);
                    }
                    seqp->curTime = 0;
                    seqp->state = AL_STOPPED;
                }
                break;
            case AL_SEQP_STOPPING_EVT:
                if (seqp->state == AL_PLAYING) {
                    func_8009EA08_9F608(&seqp->evtq, AL_SEQ_REF_EVT);
                    func_8009EA08_9F608(&seqp->evtq, AL_SEQP_MIDI_EVT);
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if (func_800ACE0C_ADA0C(seqp, &vs->voice, 50000)) {
                            func_800ACCE8_AD8E8(seqp, &vs->voice, 50000);
                        }
                    }
                    seqp->state = AL_STOPPING;
                    evt.type = AL_SEQP_STOP_EVT;
                    func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, AL_EVTQ_END);
                }
                break;
            case AL_SEQP_VOL_EVT:
                seqp->vol = seqp->nextEvent.msg.spvol.vol;
                for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                    func_800A1AE0_A26E0(seqp->drvr, &vs->voice, func_800ACC18_AD818(vs, seqp), func_800ACC88_AD888(vs, seqp->curTime));
                }
                break;
            case AL_SEQP_LOOP_EVT:
                seqp->loopStart = seqp->nextEvent.msg.loop.start;
                seqp->loopEnd = seqp->nextEvent.msg.loop.end;
                seqp->loopCount = seqp->nextEvent.msg.loop.count;
                break;
            case AL_SEQP_PRIORITY_EVT:
                chan = seqp->nextEvent.msg.sppriority.chan;
                seqp->chanState[chan].priority = seqp->nextEvent.msg.sppriority.priority;
                break;
            case AL_SEQP_SEQ_EVT:
                seqp->target = seqp->nextEvent.msg.spseq.seq;
                func_800AD1E0_ADDE0(seqp, 500000.0f);
                if (seqp->bank) {
                    func_800ACEBC_ADABC(seqp, seqp->bank);
                }
                break;
            case AL_SEQP_BANK_EVT:
                seqp->bank = seqp->nextEvent.msg.spbank.bank;
                func_800ACEBC_ADABC(seqp, seqp->bank);
                break;
            default:
                break;
        }
        seqp->nextDelta = func_8009E7EC_9F3EC(&seqp->evtq, &seqp->nextEvent);
    } while (seqp->nextDelta == 0);
    seqp->curTime += seqp->nextDelta;
    return seqp->nextDelta;
}

void func_800ABED8_ACAD8(N_ALSeqPlayer *seqp) {
    N_ALEvent evt;
    s32 deltaTicks;
    ALSeq *seq = seqp->target;

    if ((seqp->state != AL_PLAYING) || (seq == NULL)) {
        return;
    }
    if (!func_800AF3C0_AFFC0(seq, &deltaTicks)) {
        return;
    }
    if (seqp->loopCount) {
        if (func_800AF634_B0234(seq) + deltaTicks >= seqp->loopEnd->curTicks) {
            func_800AF63C_B023C(seq, seqp->loopStart);
            if (seqp->loopCount != -1) {
                seqp->loopCount--;
            }
        }
    }
    evt.type = AL_SEQ_REF_EVT;
    func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, deltaTicks * seqp->uspt);
}

INCLUDE_ASM("asm/nonmatchings/AC3B0", func_800ABFA8_ACBA8);

void func_800AC1A8_ACDA8(N_ALSeqPlayer *seqp, N_ALEvent *event) {
    N_ALVoice *voice;
    N_ALVoiceState *vs;
    s32 status;
    u8 chan;
    u8 key;
    u8 vel;
    u8 byte1;
    u8 byte2;
    ALMIDIEvent *midi = &event->msg.midi;
    s16 vol;
    N_ALEvent evt;
    ALMicroTime deltaTime;
    N_ALVoiceState *vstate;
    ALPan pan;

    status = midi->status & AL_MIDI_StatusMask;
    chan = midi->status & AL_MIDI_ChannelMask;
    byte1 = key = midi->byte1;
    byte2 = vel = midi->byte2;

    switch (status) {
        case AL_MIDI_NoteOn:
            if (vel != 0) {
                ALVoiceConfig config;
                ALSound *sound;
                s16 cents;
                f32 pitch;
                f32 oscValue;
                u8 fxmix;
                void *oscState;
                ALInstrument *inst;

                if (seqp->state != AL_PLAYING) {
                    break;
                }
                sound = func_800ACB44_AD744(seqp, key, vel, chan);
                if (!sound) {
                    break;
                }
                config.priority = seqp->chanState[chan].priority;
                config.fxBus = 0;
                config.unityPitch = 0;
                vstate = func_800ACA3C_AD63C(seqp, key, vel, chan);
                if (!vstate) {
                    break;
                }
                voice = &vstate->voice;
                func_800A1750_A2350(seqp->drvr, voice, &config);
                vstate->sound = sound;
                vstate->envPhase = AL_PHASE_ATTACK;
                if (seqp->chanState[chan].sustain > AL_SUSTAIN) {
                    vstate->phase = AL_PHASE_SUSTAIN;
                } else {
                    vstate->phase = AL_PHASE_NOTEON;
                }
                cents = (key - sound->keyMap->keyBase) * 100 + sound->keyMap->detune;
                vstate->pitch = func_800A1CE0_A28E0(cents);
                vstate->envGain = sound->envelope->attackVolume;
                vstate->envEndTime = seqp->curTime + sound->envelope->attackTime;
                vstate->flags = 0;

                inst = seqp->chanState[chan].instrument;
                oscValue = (f32)AL_VOL_FULL;
                if (inst->tremType) {
                    if (seqp->initOsc) {
                        deltaTime = (*seqp->initOsc)(&oscState, &oscValue, inst->tremType, inst->tremRate, inst->tremDepth, inst->tremDelay);
                        if (deltaTime) {
                            evt.type = AL_TREM_OSC_EVT;
                            evt.msg.osc.vs = vstate;
                            evt.msg.osc.oscState = oscState;
                            func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, deltaTime);
                            vstate->flags |= 0x01;
                        }
                    }
                }
                vstate->tremelo = (u8)oscValue;

                oscValue = 1.0f;
                if (inst->vibType) {
                    if (seqp->initOsc) {
                        deltaTime = (*seqp->initOsc)(&oscState, &oscValue, inst->vibType, inst->vibRate, inst->vibDepth, inst->vibDelay);
                        if (deltaTime) {
                            evt.type = AL_VIB_OSC_EVT;
                            evt.msg.osc.vs = vstate;
                            evt.msg.osc.oscState = oscState;
                            evt.msg.osc.chan = chan;
                            func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, deltaTime);
                            vstate->flags |= 0x02;
                        }
                    }
                }
                vstate->vibrato = oscValue;

                pitch = vstate->pitch * seqp->chanState[chan].pitchBend * vstate->vibrato;
                fxmix = seqp->chanState[chan].fxmix;
                pan = func_800ACCA4_AD8A4(vstate, seqp);
                vol = func_800ACC18_AD818(vstate, seqp);
                deltaTime = sound->envelope->attackTime;
                func_80092AF0_936F0(seqp->drvr, voice, sound->wavetable, pitch, vol, pan, fxmix, deltaTime);

                evt.type = AL_SEQP_ENV_EVT;
                evt.msg.vol.voice = voice;
                evt.msg.vol.vol = sound->envelope->decayVolume;
                evt.msg.vol.delta = sound->envelope->decayTime;
                func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, sound->envelope->attackTime);
                break;
            }
        case AL_MIDI_NoteOff:
            vstate = func_800ACAF0_AD6F0(seqp, key, chan);
            if (!vstate) {
                break;
            }
            if (vstate->phase == AL_PHASE_SUSTAIN) {
                vstate->phase = AL_PHASE_SUSTREL;
            } else {
                vstate->phase = AL_PHASE_RELEASE;
                func_800ACCE8_AD8E8(seqp, &vstate->voice, vstate->sound->envelope->releaseTime);
            }
            break;
        case AL_MIDI_PolyKeyPressure:
            vstate = func_800ACAF0_AD6F0(seqp, key, chan);
            if (!vstate) {
                break;
            }
            vstate->velocity = byte2;
            func_800A1AE0_A26E0(seqp->drvr, &vstate->voice, func_800ACC18_AD818(vstate, seqp), func_800ACC88_AD888(vstate, seqp->curTime));
            break;
        case AL_MIDI_ChannelPressure:
            for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                if (vs->channel == chan) {
                    vs->velocity = byte1;
                    func_800A1AE0_A26E0(seqp->drvr, &vs->voice, func_800ACC18_AD818(vs, seqp), func_800ACC88_AD888(vs, seqp->curTime));
                }
            }
            break;
        case AL_MIDI_ControlChange:
            switch (byte1) {
                case AL_MIDI_PAN_CTRL:
                    seqp->chanState[chan].pan = byte2;
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if (vs->channel == chan) {
                            pan = func_800ACCA4_AD8A4(vs, seqp);
                            func_80092C90_93890(seqp->drvr, &vs->voice, pan);
                        }
                    }
                    break;
                case AL_MIDI_VOLUME_CTRL:
                    seqp->chanState[chan].vol = byte2;
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if ((vs->channel == chan) && (vs->envPhase != AL_PHASE_RELEASE)) {
                            vol = func_800ACC18_AD818(vs, seqp);
                            func_800A1AE0_A26E0(seqp->drvr, &vs->voice, vol, func_800ACC88_AD888(vs, seqp->curTime));
                        }
                    }
                    break;
                case AL_MIDI_PRIORITY_CTRL:
                    seqp->chanState[chan].priority = byte2;
                    break;
                case AL_MIDI_SUSTAIN_CTRL:
                    seqp->chanState[chan].sustain = byte2;
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if ((vs->channel == chan) && (vs->phase != AL_PHASE_RELEASE)) {
                            if (byte2 > AL_SUSTAIN) {
                                if (vs->phase == AL_PHASE_NOTEON) {
                                    vs->phase = AL_PHASE_SUSTAIN;
                                }
                            } else {
                                if (vs->phase == AL_PHASE_SUSTAIN) {
                                    vs->phase = AL_PHASE_NOTEON;
                                } else if (vs->phase == AL_PHASE_SUSTREL) {
                                    vs->phase = AL_PHASE_RELEASE;
                                    func_800ACCE8_AD8E8(seqp, &vs->voice, vs->sound->envelope->releaseTime);
                                }
                            }
                        }
                    }
                    break;
                case AL_MIDI_FX1_CTRL:
                    seqp->chanState[chan].fxmix = byte2;
                    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                        if (vs->channel == chan) {
                            func_800A1BA0_A27A0(seqp->drvr, &vs->voice, byte2);
                        }
                    }
                    break;
                case AL_MIDI_FX3_CTRL:
                case AL_MIDI_FX_CTRL_0:
                case AL_MIDI_FX_CTRL_1:
                case AL_MIDI_FX_CTRL_2:
                case AL_MIDI_FX_CTRL_3:
                case AL_MIDI_FX_CTRL_4:
                case AL_MIDI_FX_CTRL_5:
                case AL_MIDI_FX_CTRL_6:
                case AL_MIDI_FX_CTRL_7:
                    break;
                default:
                    break;
            }
            break;
        case AL_MIDI_ProgramChange:
            if (key < seqp->bank->instCount) {
                ALInstrument *inst = seqp->bank->instArray[key];

                func_800ACF68_ADB68(seqp, inst, chan);
            }
            break;
        case AL_MIDI_PitchBendChange: {
            s32 bendVal;
            f32 bendRatio;
            s32 cents;

            bendVal = ((byte2 << 7) + byte1) - 8192;
            cents = (seqp->chanState[chan].bendRange * bendVal) / 8192;
            bendRatio = func_800A1CE0_A28E0(cents);
            seqp->chanState[chan].pitchBend = bendRatio;
            for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                if (vs->channel == chan) {
                    func_800A1A50_A2650(seqp->drvr, &vs->voice, vs->pitch * bendRatio * vs->vibrato);
                }
            }
        } break;
        default:
            break;
    }
}

void func_800AC9D0_AD5D0(N_ALSeqPlayer *seqp, N_ALEvent *event) {
    ALTempoEvent *tevt = &event->msg.tempo;
    N_ALEvent evt;
    s32 tempo;

    if (event->msg.tempo.status == AL_MIDI_Meta) {
        if (event->msg.tempo.type == AL_MIDI_META_TEMPO) {
            tempo = (tevt->byte1 << 16) | (tevt->byte2 << 8) | (tevt->byte3 << 0);
            func_800AD1E0_ADDE0(seqp, tempo);
        }
    }
}

N_ALVoiceState *func_800ACA3C_AD63C(N_ALSeqPlayer *seqp, u8 key, u8 vel, u8 channel) {
    N_ALVoiceState *vs = seqp->vFreeList;

    if (vs != NULL) {
        seqp->vFreeList = vs->next;
        vs->next = NULL;
        if (seqp->vAllocHead == NULL) {
            seqp->vAllocHead = vs;
        } else {
            seqp->vAllocTail->next = vs;
        }
        seqp->vAllocTail = vs;
        vs->channel = channel;
        vs->key = key;
        vs->velocity = vel;
        vs->voice.clientPrivate = vs;
    }
    return vs;
}

void func_800ACA8C_AD68C(N_ALSeqPlayer *seqp, N_ALVoice *voice) {
    N_ALVoiceState *prev = NULL;
    N_ALVoiceState *vs;

    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
        if (&vs->voice == voice) {
            if (prev != NULL) {
                prev->next = vs->next;
            } else {
                seqp->vAllocHead = vs->next;
            }
            if (vs == seqp->vAllocTail) {
                seqp->vAllocTail = prev;
            }
            vs->next = seqp->vFreeList;
            seqp->vFreeList = vs;
            return;
        }
        prev = vs;
    }
}

N_ALVoiceState *func_800ACAF0_AD6F0(N_ALSeqPlayer *seqp, u8 key, u8 channel) {
    N_ALVoiceState *vs;

    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
        if (vs->key == key && vs->channel == channel && vs->phase != AL_PHASE_RELEASE && vs->phase != AL_PHASE_SUSTREL) {
            return vs;
        }
    }
    return NULL;
}

ALSound *func_800ACB44_AD744(N_ALSeqPlayer *seqp, u8 key, u8 vel, u8 chan) {
    ALInstrument *inst = seqp->chanState[chan].instrument;
    s32 l = 1;
    s32 r = inst->soundCount;
    s32 i;
    ALKeyMap *keymap;

    while (r >= l) {
        i = (l + r) / 2;
        keymap = inst->soundArray[i - 1]->keyMap;
        if ((key >= keymap->keyMin) && (key <= keymap->keyMax) && (vel >= keymap->velocityMin) && (vel <= keymap->velocityMax)) {
            return inst->soundArray[i - 1];
        } else if ((key < keymap->keyMin) || ((vel < keymap->velocityMin) && (key <= keymap->keyMax))) {
            r = i - 1;
        } else {
            l = i + 1;
        }
    }
    return 0;
}

s16 func_800ACC18_AD818(N_ALVoiceState *vs, N_ALSeqPlayer *seqp) {
    s32 t1;
    s32 t2;

    t1 = (vs->tremelo * vs->velocity * vs->envGain) >> 6;
    t2 = (vs->sound->sampleVolume * seqp->vol * seqp->chanState[vs->channel].vol) >> 14;
    t1 *= t2;
    t1 >>= 15;
    return (s16)t1;
}

s32 func_800ACC88_AD888(N_ALVoiceState *vs, ALMicroTime t) {
    s32 temp = vs->envEndTime - t;

    if (temp >= 0) {
        return temp;
    }
    return 1000;
}

ALPan func_800ACCA4_AD8A4(N_ALVoiceState *vs, N_ALSeqPlayer *seqp) {
    s32 tmp;

    tmp = seqp->chanState[vs->channel].pan - AL_PAN_CENTER + vs->sound->samplePan;
    tmp = MAX(tmp, AL_PAN_LEFT);
    tmp = MIN(tmp, AL_PAN_RIGHT);
    return (ALPan)tmp;
}

void func_800ACCE8_AD8E8(N_ALSeqPlayer *seqp, N_ALVoice *voice, ALMicroTime deltaTime) {
    N_ALEvent evt;
    N_ALEventListItem *thisNode;
    N_ALEventListItem *nextNode;
    N_ALVoiceState *vs = (N_ALVoiceState *)voice->clientPrivate;

    if (vs->envPhase == AL_PHASE_ATTACK) {
        thisNode = (N_ALEventListItem *)seqp->evtq.allocList.next;
        while (thisNode) {
            nextNode = (N_ALEventListItem *)thisNode->node.next;
            if (thisNode->evt.type == AL_SEQP_ENV_EVT) {
                if (thisNode->evt.msg.vol.voice == voice) {
                    if (nextNode) {
                        nextNode->delta += thisNode->delta;
                    }
                    func_8009EB3C_9F73C((ALLink *)thisNode);
                    func_8009EB1C_9F71C((ALLink *)thisNode, &seqp->evtq.freeList);
                }
            }
            thisNode = nextNode;
        }
    }
    vs->velocity = 0;
    vs->envPhase = AL_PHASE_RELEASE;
    vs->envGain = 0;
    vs->envEndTime = seqp->curTime + deltaTime;
    func_800AD220_ADE20(seqp->drvr, voice, 0);
    func_800A1AE0_A26E0(seqp->drvr, voice, 0, deltaTime);
    evt.type = AL_NOTE_END_EVT;
    evt.msg.vol.voice = voice;
    func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, deltaTime);
}

char func_800ACE0C_ADA0C(N_ALSeqPlayer *seqp, N_ALVoice *voice, ALMicroTime killTime) {
    ALLink *thisNode;
    ALLink *nextNode;
    N_ALEventListItem *thisItem;
    ALMicroTime itemTime = 0;
    char needsNoteKill = TRUE;

    thisNode = seqp->evtq.allocList.next;
    while (thisNode) {
        nextNode = thisNode->next;
        thisItem = (N_ALEventListItem *)thisNode;
        itemTime += thisItem->delta;

        if (thisItem->evt.type == AL_NOTE_END_EVT) {
            if (thisItem->evt.msg.note.voice == voice) {
                if (itemTime > killTime) {
                    if ((N_ALEventListItem *)nextNode) {
                        ((N_ALEventListItem *)nextNode)->delta += thisItem->delta;
                    }
                    func_8009EB3C_9F73C(thisNode);
                    func_8009EB1C_9F71C(thisNode, &seqp->evtq.freeList);
                } else {
                    needsNoteKill = FALSE;
                }
                break;
            }
        }
        thisNode = nextNode;
    }
    return needsNoteKill;
}

void func_800ACEBC_ADABC(N_ALSeqPlayer *seqp, ALBank *b) {
    s32 i;
    ALInstrument *inst = 0;

    for (i = 0; !inst; i++) {
        inst = b->instArray[i];
    }
    for (i = 0; i < seqp->maxChannels; i++) {
        func_800ACFBC_ADBBC(seqp, i);
        func_800ACF68_ADB68(seqp, inst, i);
    }
    if (b->percussion) {
        func_800ACFBC_ADBBC(seqp, i);
        func_800ACF68_ADB68(seqp, b->percussion, 9);
    }
}

void func_800ACF68_ADB68(N_ALSeqPlayer *seqp, ALInstrument *inst, s32 chan) {
    seqp->chanState[chan].instrument = inst;
    seqp->chanState[chan].pan = inst->pan;
    seqp->chanState[chan].vol = inst->volume;
    seqp->chanState[chan].priority = inst->priority;
    seqp->chanState[chan].bendRange = inst->bendRange;
}

void func_800ACFBC_ADBBC(N_ALSeqPlayer *seqp, s32 chan) {
    seqp->chanState[chan].fxId = AL_FX_NONE;
    seqp->chanState[chan].fxmix = AL_DEFAULT_FXMIX;
    seqp->chanState[chan].pan = AL_PAN_CENTER;
    seqp->chanState[chan].vol = AL_VOL_FULL;
    seqp->chanState[chan].priority = AL_DEFAULT_PRIORITY;
    seqp->chanState[chan].sustain = 0;
    seqp->chanState[chan].bendRange = 200;
    seqp->chanState[chan].pitchBend = 1.0f;
}

void func_800AD03C_ADC3C(N_ALSeqPlayer *seqp) {
    s32 i;

    for (i = 0; i < seqp->maxChannels; i++) {
        seqp->chanState[i].instrument = NULL;
        seqp->chanState[i].fxId = AL_FX_NONE;
        seqp->chanState[i].fxmix = AL_DEFAULT_FXMIX;
        seqp->chanState[i].pan = AL_PAN_CENTER;
        seqp->chanState[i].vol = AL_VOL_FULL;
        seqp->chanState[i].priority = AL_DEFAULT_PRIORITY;
        seqp->chanState[i].sustain = 0;
        seqp->chanState[i].bendRange = 200;
        seqp->chanState[i].pitchBend = 1.0f;
    }
}

void func_800AD0F0_ADCF0(N_ALSeqPlayer *seqp, N_ALVoiceState *vs) {
    N_ALEventListItem *thisNode;
    N_ALEventListItem *nextNode;
    s16 evtType;

    thisNode = (N_ALEventListItem *)seqp->evtq.allocList.next;
    while (thisNode) {
        nextNode = (N_ALEventListItem *)thisNode->node.next;
        evtType = thisNode->evt.type;
        if (evtType == AL_TREM_OSC_EVT || evtType == AL_VIB_OSC_EVT) {
            if (thisNode->evt.msg.osc.vs == vs) {
                (*seqp->stopOsc)(thisNode->evt.msg.osc.oscState);
                func_8009EB3C_9F73C((ALLink *)thisNode);
                if (nextNode) {
                    nextNode->delta += thisNode->delta;
                }
                func_8009EB1C_9F71C((ALLink *)thisNode, &seqp->evtq.freeList);
                if (evtType == AL_TREM_OSC_EVT) {
                    vs->flags = vs->flags & 0xFE;
                } else {
                    vs->flags = vs->flags & 0xFD;
                }
                if (!vs->flags) {
                    return;
                }
            }
        }
        thisNode = nextNode;
    }
}

void func_800AD1E0_ADDE0(N_ALSeqPlayer *seqp, f32 tempo) {
    if (seqp->target) {
        seqp->uspt = (s32)((f32)tempo * seqp->target->qnpt);
    } else {
        seqp->uspt = 488;
    }
}
