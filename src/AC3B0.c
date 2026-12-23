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

INCLUDE_ASM("asm/nonmatchings/AC3B0", func_800AB880_AC480);

INCLUDE_ASM("asm/nonmatchings/AC3B0", func_800ABA04_AC604);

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

INCLUDE_ASM("asm/nonmatchings/AC3B0", func_800AC1A8_ACDA8);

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

INCLUDE_ASM("asm/nonmatchings/AC3B0", func_800ACCE8_AD8E8);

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

INCLUDE_ASM("asm/nonmatchings/AC3B0", func_800AD03C_ADC3C);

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
