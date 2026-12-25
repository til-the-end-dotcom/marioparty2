/* libultra: audio/seq.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/seqp.h"
#include "types.h"

u8 __getByte(ALSeq *seq);
u32 __alSeqReadVarLen(ALSeq *seq);
s16 __get16(ALSeq *seq);
s32 __get32(ALSeq *seq);

// Libultra alSeqNew.
void alSeqNew(ALSeq *seq, u8 *ptr, s32 len) {
    seq->base = ptr;
    seq->len = len;
    seq->lastStatus = 0;
    seq->lastTicks = 0;
    seq->curPtr = ptr;

    if (__get32(seq) != 0x4D546864) {
        return;
    }
    __get32(seq);
    if (__get16(seq) != 0) {
        return;
    }
    if (__get16(seq) != 1) {
        return;
    }
    seq->division = __get16(seq);
    if (seq->division & 0x8000) {
        return;
    }
    seq->qnpt = 1.0 / (f32)seq->division;
    if (__get32(seq) != 0x4D54726B) {
        return;
    }
    __get32(seq);
    seq->trackStart = seq->curPtr;
}

// Libultra alSeqNextEvent.
void alSeqNextEvent(ALSeq *seq, ALEvent *event) {
    u8 status;
    u8 type;
    s32 deltaTicks;

    deltaTicks = __alSeqReadVarLen(seq);
    seq->lastTicks += deltaTicks;
    status = __getByte(seq);

    if (status == AL_MIDI_Meta) {
        type = __getByte(seq);

        if (type == AL_MIDI_META_TEMPO) {
            event->type = AL_TEMPO_EVT;
            event->msg.tempo.ticks = deltaTicks;
            event->msg.tempo.status = status;
            event->msg.tempo.type = type;
            event->msg.tempo.len = __getByte(seq);
            event->msg.tempo.byte1 = __getByte(seq);
            event->msg.tempo.byte2 = __getByte(seq);
            event->msg.tempo.byte3 = __getByte(seq);
        } else if (type == AL_MIDI_META_EOT) {
            event->type = AL_SEQ_END_EVT;
            event->msg.end.ticks = deltaTicks;
            event->msg.end.status = status;
            event->msg.end.type = type;
            event->msg.end.len = __getByte(seq);
        }
        seq->lastStatus = 0;
    } else {
        event->type = AL_SEQ_MIDI_EVT;
        event->msg.midi.ticks = deltaTicks;
        if (status & 0x80) {
            event->msg.midi.status = status;
            event->msg.midi.byte1 = __getByte(seq);
            seq->lastStatus = status;
        } else {
            event->msg.midi.status = seq->lastStatus;
            event->msg.midi.byte1 = status;
        }

        if (((event->msg.midi.status & 0xF0) != AL_MIDI_ProgramChange) && ((event->msg.midi.status & 0xF0) != AL_MIDI_ChannelPressure)) {
            event->msg.midi.byte2 = __getByte(seq);
        } else {
            event->msg.midi.byte2 = 0;
        }
    }
}

// Libultra __alSeqNextDelta.
char __alSeqNextDelta(ALSeq *seq, s32 *pDeltaTicks) {
    u8 *savedPtr = seq->curPtr;

    if (seq->curPtr >= seq->base + seq->len) {
        return FALSE;
    }
    *pDeltaTicks = __alSeqReadVarLen(seq);
    seq->curPtr = savedPtr;
    return TRUE;
}

// Libultra alSeqTicksToSec.
f32 alSeqTicksToSec(ALSeq *seq, s32 ticks, u32 tempo) {
    return ((f32)(((f32)(ticks) * (f32)(tempo)) / ((f32)(seq->division) * 1000000.0)));
}

// Libultra alSeqSecToTicks.
u32 alSeqSecToTicks(ALSeq *seq, f32 sec, u32 tempo) {
    return (u32)(((sec * 1000000.0) * seq->division) / tempo);
}

// Libultra alSeqNewMarker.
void alSeqNewMarker(ALSeq *seq, ALSeqMarker *m, u32 ticks) {
    ALEvent evt;
    u8 *savePtr, *lastPtr;
    s32 saveTicks, lastTicks;
    s16 saveStatus, lastStatus;

    if (ticks == 0) {
        m->curPtr = seq->trackStart;
        m->lastStatus = 0;
        m->lastTicks = 0;
        m->curTicks = 0;
        return;
    }

    savePtr = seq->curPtr;
    saveStatus = seq->lastStatus;
    saveTicks = seq->lastTicks;

    seq->curPtr = seq->trackStart;
    seq->lastStatus = 0;
    seq->lastTicks = 0;

    do {
        lastPtr = seq->curPtr;
        lastStatus = seq->lastStatus;
        lastTicks = seq->lastTicks;

        alSeqNextEvent(seq, &evt);

        if (evt.type == AL_SEQ_END_EVT) {
            lastPtr = seq->curPtr;
            lastStatus = seq->lastStatus;
            lastTicks = seq->lastTicks;
            break;
        }
    } while (seq->lastTicks < ticks);

    m->curPtr = lastPtr;
    m->lastStatus = lastStatus;
    m->lastTicks = lastTicks;
    m->curTicks = seq->lastTicks;

    seq->curPtr = savePtr;
    seq->lastStatus = saveStatus;
    seq->lastTicks = saveTicks;
}

// Libultra alSeqGetTicks.
s32 alSeqGetTicks(ALSeq *seq) {
    return seq->lastTicks;
}

// Libultra alSeqSetLoc.
void alSeqSetLoc(ALSeq *seq, ALSeqMarker *m) {
    seq->curPtr = m->curPtr;
    seq->lastStatus = m->lastStatus;
    seq->lastTicks = m->lastTicks;
}

// Libultra alSeqGetLoc.
void alSeqGetLoc(ALSeq *seq, ALSeqMarker *m) {
    m->curPtr = seq->curPtr;
    m->lastStatus = seq->lastStatus;
    m->lastTicks = seq->lastTicks;
}

// Libultra __getByte.
u8 __getByte(ALSeq *seq) {
    return *seq->curPtr++;
}

// Libultra __get16.
s16 __get16(ALSeq *seq) {
    s16 ret = *seq->curPtr++ << 8;

    ret |= *seq->curPtr++;
    return ret;
}

// Libultra __get32.
s32 __get32(ALSeq *seq) {
    s32 ret = *seq->curPtr++ << 24;

    ret |= *seq->curPtr++ << 16;
    ret |= *seq->curPtr++ << 8;
    ret |= *seq->curPtr++;
    return ret;
}

// Libultra __readVarLen.
u32 __alSeqReadVarLen(ALSeq *seq) {
    u32 value;
    u32 c;

    value = (u32)*seq->curPtr++;
    if (value & 0x80) {
        value = value & 0x7F;
        do {
            c = (u32)*seq->curPtr++;
            value = (value << 7) + (c & 0x7F);
        } while (c & 0x80);
    }
    return value;
}
