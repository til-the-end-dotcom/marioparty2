#include "common.h"
#include "PR/n_libaudio.h"
#include "types.h"

void func_800A0B18_A1718(ALEventQueue *evtq, ALEventListItem *item);

void func_8009FFB8_A0BB8(N_ALCSPlayer *seqp);
char func_8009EE40_9FA40(void *seq, s32 *deltaTicks);
void func_800A0988_A1588(N_ALCSPlayer *seqp, N_ALEvent *evt);
void func_800A0BA8_A17A8(N_ALCSPlayer *seqp, f32 tempo);
extern ALSynth *D_800CDE50_CEA50;
void *func_8009EBB0_9F7B0(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size);
void func_800AD03C_ADC3C(ALSeqPlayer *seqp);
void func_8009E770_9F370(ALEventQueue *evtq, ALEventListItem *items, s32 itemCount);
ALMicroTime func_8009FAF0_A06F0(void *node);
void func_800A15C0_A21C0(ALSynth *synth, ALPlayer *client);
void func_800A002C_A0C2C(N_ALCSPlayer *seqp);
void func_8009E884_9F484(ALEventQueue *evtq, ALEvent *evt,
                                ALMicroTime delta);
void func_800A1930_A2530(ALSynth *synth, N_ALVoice *voice);
void func_800A16B0_A22B0(ALSynth *synth, N_ALVoice *voice);
void func_800AD0F0_ADCF0(N_ALCSPlayer *seqp, N_ALVoiceState *vs);
void func_800ACA8C_AD68C(N_ALCSPlayer *seqp, N_ALVoice *voice);
void func_800A1AE0_A26E0(ALSynth *synth, N_ALVoice *voice, s16 vol, ALMicroTime delta);
s16 func_800ACC18_AD818(N_ALVoiceState *vs, N_ALCSPlayer *seqp);
ALMicroTime func_800ACC88_AD888(N_ALVoiceState *vs, ALMicroTime t);
void func_800A1A50_A2650(ALSynth *synth, N_ALVoice *voice, f32 pitch);
void func_800A012C_A0D2C(N_ALCSPlayer *seqp, N_ALEvent *evt);
void func_8009EA08_9F608(ALEventQueue *evtq, s16 type);
char func_800ACE0C_ADA0C(N_ALCSPlayer *seqp, N_ALVoice *voice, ALMicroTime t);
void func_800ACCE8_AD8E8(N_ALCSPlayer *seqp, N_ALVoice *voice, ALMicroTime t);
void func_800ACEBC_ADABC(N_ALCSPlayer *seqp, ALBank *bank);
ALMicroTime func_8009E7EC_9F3EC(ALEventQueue *evtq, N_ALEvent *evt);
ALSound *func_800ACB44_AD744(N_ALCSPlayer *seqp, u8 key, u8 vel, u8 chan);
N_ALVoiceState *func_800ACA3C_AD63C(N_ALCSPlayer *seqp, u8 key, u8 vel, u8 chan);
void func_800A1750_A2350(ALSynth *synth, N_ALVoice *voice, ALVoiceConfig *vc);
f32 func_800A1CE0_A28E0(s32 cents);
u8 func_800ACCA4_AD8A4(N_ALVoiceState *vs, N_ALCSPlayer *seqp);
void func_80092AF0_936F0(ALSynth *synth, N_ALVoice *voice, ALWaveTable *w, f32 pitch, s16 vol, u8 pan, u8 fxmix, ALMicroTime t);
N_ALVoiceState *func_800ACAF0_AD6F0(N_ALCSPlayer *seqp, u8 key, u8 chan);
void func_80092C90_93890(ALSynth *synth, N_ALVoice *voice, u8 pan);
void func_800A1BA0_A27A0(ALSynth *synth, N_ALVoice *voice, u8 fxmix);
void func_800ACF68_ADB68(N_ALCSPlayer *seqp, ALInstrument *inst, u8 chan);
void func_8009ED4C_9F94C(void *seq, N_ALEvent *evt);

void func_8009F980_A0580(ALSeqPlayer *seqp, ALSeqpConfig *c) {
    s32 i;
    ALEventListItem *items;
    ALVoiceState *vs;
    ALVoiceState *voices;
    ALHeap *hp = c->heap;

    seqp->bank = 0;
    seqp->target = NULL;
    seqp->drvr = D_800CDE50_CEA50;
    seqp->chanMask = 0xFF;
    seqp->uspt = 488;
    seqp->nextDelta = 0;
    seqp->state = AL_STOPPED;
    seqp->vol = 0x7FFF;
    seqp->frameTime = AL_USEC_PER_FRAME;
    seqp->curTime = 0;
    seqp->initOsc = c->initOsc;
    seqp->updateOsc = c->updateOsc;
    seqp->stopOsc = c->stopOsc;
    seqp->nextEvent.type = AL_SEQP_API_EVT;
    seqp->maxChannels = c->maxChannels;
    seqp->chanState = func_8009EBB0_9F7B0(0, 0, hp, c->maxChannels, sizeof(ALChanState));
    func_800AD03C_ADC3C(seqp);
    voices = func_8009EBB0_9F7B0(0, 0, hp, c->maxVoices, sizeof(ALVoiceState));
    seqp->vFreeList = 0;
    for (i = 0; i < c->maxVoices; i++) {
        vs = &voices[i];
        vs->next = seqp->vFreeList;
        seqp->vFreeList = vs;
    }
    seqp->vAllocHead = 0;
    seqp->vAllocTail = 0;
    items = func_8009EBB0_9F7B0(0, 0, hp, c->maxEvents, sizeof(ALEventListItem));
    func_8009E770_9F370(&seqp->evtq, items, c->maxEvents);
    seqp->node.next = 0;
    seqp->node.handler = func_8009FAF0_A06F0;
    seqp->node.clientData = seqp;
    func_800A15C0_A21C0(D_800CDE50_CEA50, &seqp->node);
}

ALMicroTime func_8009FAF0_A06F0(void *node) {
    N_ALCSPlayer *seqp = (N_ALCSPlayer *)node;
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
                func_800A002C_A0C2C(seqp);
                break;

            case AL_SEQP_API_EVT:
                evt.type = AL_SEQP_API_EVT;
                func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, seqp->frameTime);
                break;

            case AL_NOTE_END_EVT:
                voice = seqp->nextEvent.msg.note.voice;
                func_800A1930_A2530(seqp->drvr, voice);
                func_800A16B0_A22B0(seqp->drvr, voice);
                vs = voice->clientPrivate;
                if (vs->flags) {
                    func_800AD0F0_ADCF0(seqp, vs);
                }
                func_800ACA8C_AD68C(seqp, voice);
                break;

            case AL_SEQP_ENV_EVT:
                voice = seqp->nextEvent.msg.vol.voice;
                vs = voice->clientPrivate;
                if (vs->envPhase == AL_PHASE_ATTACK) {
                    vs->envPhase = AL_PHASE_DECAY;
                }
                delta = seqp->nextEvent.msg.vol.delta;
                vs->envEndTime = seqp->curTime + delta;
                vs->envGain = seqp->nextEvent.msg.vol.vol;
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
            case AL_CSP_NOTEOFF_EVT:
                func_800A012C_A0D2C(seqp, &seqp->nextEvent);
                break;

            case AL_SEQP_META_EVT:
                func_800A0988_A1588(seqp, &seqp->nextEvent);
                break;

            case AL_SEQP_VOL_EVT:
                seqp->vol = seqp->nextEvent.msg.spvol.vol;
                for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
                    func_800A1AE0_A26E0(seqp->drvr, &vs->voice, func_800ACC18_AD818(vs, seqp), func_800ACC88_AD888(vs, seqp->curTime));
                }
                break;

            case AL_SEQP_PLAY_EVT:
                if (seqp->state != AL_PLAYING) {
                    seqp->state = AL_PLAYING;
                    func_8009FFB8_A0BB8(seqp);
                }
                break;

            case AL_SEQP_STOP_EVT:
                if (seqp->state == AL_STOPPING) {
                    for (vs = seqp->vAllocHead; vs != NULL; vs = seqp->vAllocHead) {
                        voice = &vs->voice;
                        func_800A1930_A2530(seqp->drvr, voice);
                        func_800A16B0_A22B0(seqp->drvr, voice);
                        if (vs->flags) {
                            func_800AD0F0_ADCF0(seqp, vs);
                        }
                        func_800ACA8C_AD68C(seqp, voice);
                    }
                    seqp->state = AL_STOPPED;
                }
                break;

            case AL_SEQP_STOPPING_EVT:
                if (seqp->state == AL_PLAYING) {
                    func_8009EA08_9F608(&seqp->evtq, AL_SEQ_REF_EVT);
                    func_8009EA08_9F608(&seqp->evtq, AL_CSP_NOTEOFF_EVT);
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

            case AL_SEQP_PRIORITY_EVT:
                chan = seqp->nextEvent.msg.sppriority.chan;
                seqp->chanState[chan].priority = seqp->nextEvent.msg.sppriority.priority;
                break;

            case AL_SEQP_SEQ_EVT:
                seqp->target = seqp->nextEvent.msg.spseq.seq;
                func_800A0BA8_A17A8(seqp, 500000.0f);
                if (seqp->bank) {
                    func_800ACEBC_ADABC(seqp, seqp->bank);
                }
                break;

            case AL_SEQP_BANK_EVT:
                seqp->bank = seqp->nextEvent.msg.spbank.bank;
                func_800ACEBC_ADABC(seqp, seqp->bank);
                break;

            case AL_SEQ_END_EVT:
            case AL_TEMPO_EVT:
            case AL_SEQ_MIDI_EVT:
                break;
        }
        seqp->nextDelta = func_8009E7EC_9F3EC(&seqp->evtq, &seqp->nextEvent);
    } while (seqp->nextDelta == 0);

    seqp->curTime += seqp->nextDelta;
    return seqp->nextDelta;
}

void func_8009FFB8_A0BB8(N_ALCSPlayer *seqp) {
    N_ALEvent evt;
    s32 deltaTicks;

    if (seqp->state != AL_PLAYING || seqp->target == NULL) {
        return;
    }
    if (!func_8009EE40_9FA40(seqp->target, &deltaTicks)) {
        return;
    }
    evt.type = AL_SEQ_REF_EVT;
    func_8009E884_9F484((ALEventQueue *)&seqp->evtq, (ALEvent *)&evt, deltaTicks * seqp->uspt);
}

void func_800A002C_A0C2C(N_ALCSPlayer *seqp) {
    N_ALEvent evt;

    if (seqp->target == NULL) {
        return;
    }
    func_8009ED4C_9F94C(seqp->target, &evt);
    switch (evt.type) {
        case AL_SEQ_MIDI_EVT:
            func_800A012C_A0D2C(seqp, &evt);
            func_8009FFB8_A0BB8(seqp);
            break;
        case AL_TEMPO_EVT:
            func_800A0988_A1588(seqp, &evt);
            func_8009FFB8_A0BB8(seqp);
            break;
        case AL_SEQ_END_EVT:
            seqp->state = AL_STOPPING;
            evt.type = AL_SEQP_STOP_EVT;
            func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, AL_EVTQ_END);
            break;
        case AL_TRACK_END:
        case AL_CSP_LOOPSTART:
        case AL_CSP_LOOPEND:
            func_8009FFB8_A0BB8(seqp);
            break;
    }
}

void func_800A012C_A0D2C(N_ALCSPlayer *seqp, N_ALEvent *event) {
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
    ALSound *sound;
    s16 cents;
    f32 pitch, oscValue;
    u8 fxmix;
    void *oscState;
    ALInstrument *inst;
    u8 pan;
    ALMicroTime deltaTime;
    N_ALEvent evt;
    ALVoiceConfig config;

    status = midi->status & AL_MIDI_StatusMask;
    chan = midi->status & AL_MIDI_ChannelMask;
    byte1 = key = midi->byte1;
    byte2 = vel = midi->byte2;

    switch (status) {
        case AL_MIDI_NoteOn:
            if (vel != 0) {
                if (seqp->state != AL_PLAYING) {
                    break;
                }
                sound = func_800ACB44_AD744(seqp, key, vel, chan);
                if (sound == NULL) {
                    break;
                }
                config.priority = seqp->chanState[chan].priority;
                config.fxBus = 0;
                config.unityPitch = 0;
                vs = func_800ACA3C_AD63C(seqp, key, vel, chan);
                if (vs == NULL) {
                    break;
                }
                voice = &vs->voice;
                func_800A1750_A2350(seqp->drvr, voice, &config);
                vs->sound = sound;
                vs->envPhase = AL_PHASE_ATTACK;
                if (seqp->chanState[chan].sustain > AL_SUSTAIN) {
                    vs->phase = AL_PHASE_SUSTAIN;
                } else {
                    vs->phase = AL_PHASE_NOTEON;
                }
                cents = (key - sound->keyMap->keyBase) * 100 + sound->keyMap->detune;
                vs->pitch = func_800A1CE0_A28E0(cents);
                vs->envGain = sound->envelope->attackVolume;
                vs->envEndTime = seqp->curTime + sound->envelope->attackTime;

                vs->flags = 0;
                inst = seqp->chanState[chan].instrument;

                oscValue = (f32)AL_VOL_FULL;
                if (inst->tremType) {
                    if (seqp->initOsc) {
                        deltaTime = (*seqp->initOsc)(&oscState, &oscValue, inst->tremType, inst->tremRate, inst->tremDepth, inst->tremDelay);
                        if (deltaTime) {
                            evt.type = AL_TREM_OSC_EVT;
                            evt.msg.osc.vs = vs;
                            evt.msg.osc.oscState = oscState;
                            func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, deltaTime);
                            vs->flags |= 1;
                        }
                    }
                }
                vs->tremelo = (u8)oscValue;

                oscValue = 1.0f;
                if (inst->vibType) {
                    if (seqp->initOsc) {
                        deltaTime = (*seqp->initOsc)(&oscState, &oscValue, inst->vibType, inst->vibRate, inst->vibDepth, inst->vibDelay);
                        if (deltaTime) {
                            evt.type = AL_VIB_OSC_EVT;
                            evt.msg.osc.vs = vs;
                            evt.msg.osc.oscState = oscState;
                            evt.msg.osc.chan = chan;
                            func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, deltaTime);
                            vs->flags |= 2;
                        }
                    }
                }
                vs->vibrato = oscValue;

                pitch = vs->pitch * seqp->chanState[chan].pitchBend * vs->vibrato;
                fxmix = seqp->chanState[chan].fxmix;
                pan = func_800ACCA4_AD8A4(vs, seqp);
                vol = func_800ACC18_AD818(vs, seqp);
                deltaTime = sound->envelope->attackTime;

                func_80092AF0_936F0(seqp->drvr, voice, sound->wavetable, pitch, vol, pan, fxmix, deltaTime);

                evt.type = AL_SEQP_ENV_EVT;
                evt.msg.vol.voice = voice;
                evt.msg.vol.vol = sound->envelope->decayVolume;
                evt.msg.vol.delta = sound->envelope->decayTime;

                func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, deltaTime);

                if (midi->duration) {
                    evt.type = AL_CSP_NOTEOFF_EVT;
                    evt.msg.midi.status = chan | AL_MIDI_NoteOff;
                    evt.msg.midi.byte1 = key;
                    evt.msg.midi.byte2 = 0;
                    deltaTime = seqp->uspt * midi->duration;
                    func_8009E884_9F484(&seqp->evtq, (ALEvent *)&evt, deltaTime);
                }
                break;
            }

        case AL_MIDI_NoteOff:
            vs = func_800ACAF0_AD6F0(seqp, key, chan);
            if (vs == NULL) {
                break;
            }
            if (vs->phase == AL_PHASE_SUSTAIN) {
                vs->phase = AL_PHASE_SUSTREL;
            } else {
                vs->phase = AL_PHASE_RELEASE;
                func_800ACCE8_AD8E8(seqp, &vs->voice, vs->sound->envelope->releaseTime);
            }
            break;

        case AL_MIDI_PolyKeyPressure:
            vs = func_800ACAF0_AD6F0(seqp, key, chan);
            if (vs == NULL) {
                break;
            }
            vs->velocity = vel;
            func_800A1AE0_A26E0(seqp->drvr, &vs->voice, func_800ACC18_AD818(vs, seqp), func_800ACC88_AD888(vs, seqp->curTime));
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
                default:
                    break;
            }
            break;

        case AL_MIDI_ProgramChange:
            if (key < seqp->bank->instCount) {
                inst = seqp->bank->instArray[key];
                func_800ACF68_ADB68(seqp, inst, chan);
            }
            break;

        case AL_MIDI_PitchBendChange: {
            s32 bendVal;
            f32 bendRatio;
            s32 cents2;

            bendVal = ((byte2 << 7) + byte1) - 8192;
            cents2 = (seqp->chanState[chan].bendRange * bendVal) / 8192;
            bendRatio = func_800A1CE0_A28E0(cents2);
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

void func_800A0988_A1588(N_ALCSPlayer *seqp, N_ALEvent *event) {
    ALTempoEvent *tevt = &event->msg.tempo;
    N_ALEvent evt;
    s32 tempo;
    s32 oldUspt;
    u32 ticks;
    ALMicroTime tempDelta, curDelta = 0;
    ALEventListItem *thisNode, *nextNode, *firstTemp = 0;

    if (event->msg.tempo.status == AL_MIDI_Meta) {
        if (event->msg.tempo.type == AL_MIDI_META_TEMPO) {
            oldUspt = seqp->uspt;
            tempo = (tevt->byte1 << 16) | (tevt->byte2 << 8) | (tevt->byte3 << 0);
            func_800A0BA8_A17A8(seqp, (f32)tempo);

            thisNode = (ALEventListItem *)seqp->evtq.allocList.next;
            while (thisNode) {
                curDelta += thisNode->delta;
                nextNode = (ALEventListItem *)thisNode->node.next;
                if (thisNode->evt.type == AL_CSP_NOTEOFF_EVT) {
                    func_8009EB3C_9F73C((ALLink *)thisNode);

                    if (firstTemp) {
                        func_8009EB1C_9F71C((ALLink *)thisNode, (ALLink *)firstTemp);
                    } else {
                        thisNode->node.next = 0;
                        thisNode->node.prev = 0;
                        firstTemp = thisNode;
                    }
                    tempDelta = curDelta;
                    if (nextNode) {
                        curDelta -= thisNode->delta;
                        nextNode->delta += thisNode->delta;
                    }
                    thisNode->delta = tempDelta;
                }
                thisNode = nextNode;
            }

            thisNode = firstTemp;
            while (thisNode) {
                nextNode = (ALEventListItem *)thisNode->node.next;
                ticks = thisNode->delta / oldUspt;
                thisNode->delta = ticks * seqp->uspt;
                func_800A0B18_A1718(&seqp->evtq, thisNode);
                thisNode = nextNode;
            }
        }
    }
}

void func_800A0B18_A1718(ALEventQueue *evtq, ALEventListItem *item) {
    OSIntMask mask;
    ALLink *node;
    ALEventListItem *nextItem;

    mask = osSetIntMask(OS_IM_NONE);
    for (node = &evtq->allocList; node != 0; node = node->next) {
        if (!node->next) {
            func_8009EB1C_9F71C((ALLink *)item, node);
            break;
        } else {
            nextItem = (ALEventListItem *)node->next;
            if (item->delta < nextItem->delta) {
                nextItem->delta -= item->delta;
                func_8009EB1C_9F71C((ALLink *)item, node);
                break;
            }
            item->delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

void func_800A0BA8_A17A8(N_ALCSPlayer *seqp, f32 tempo) {
    if (seqp->target) {
        seqp->uspt = (s32)((f32)tempo * seqp->target->qnpt);
    } else {
        seqp->uspt = 488;
    }
}
