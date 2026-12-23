#include "common.h"
#include "types.h"

void func_800AF258_AFE58(ALSeq *seq, ALEvent *event);
u8 func_800AF674_B0274(ALSeq *seq);
u32 func_800AF708_B0308(ALSeq *seq);
s16 func_800AF688_B0288(ALSeq *seq);
s32 func_800AF6B8_B02B8(ALSeq *seq);

void func_800AF170_AFD70(ALSeq *seq, u8 *ptr, s32 len) {
    seq->base = ptr;
    seq->len = len;
    seq->lastStatus = 0;
    seq->lastTicks = 0;
    seq->curPtr = ptr;

    if (func_800AF6B8_B02B8(seq) != 0x4D546864) {
        return;
    }
    func_800AF6B8_B02B8(seq);
    if (func_800AF688_B0288(seq) != 0) {
        return;
    }
    if (func_800AF688_B0288(seq) != 1) {
        return;
    }
    seq->division = func_800AF688_B0288(seq);
    if (seq->division & 0x8000) {
        return;
    }
    seq->qnpt = 1.0 / (f32)seq->division;
    if (func_800AF6B8_B02B8(seq) != 0x4D54726B) {
        return;
    }
    func_800AF6B8_B02B8(seq);
    seq->trackStart = seq->curPtr;
}

void func_800AF258_AFE58(ALSeq *seq, ALEvent *event) {
    u8 status;
    u8 type;
    s32 deltaTicks;

    deltaTicks = func_800AF708_B0308(seq);
    seq->lastTicks += deltaTicks;
    status = func_800AF674_B0274(seq);

    if (status == AL_MIDI_Meta) {
        type = func_800AF674_B0274(seq);

        if (type == AL_MIDI_META_TEMPO) {
            event->type = AL_TEMPO_EVT;
            event->msg.tempo.ticks = deltaTicks;
            event->msg.tempo.status = status;
            event->msg.tempo.type = type;
            event->msg.tempo.len = func_800AF674_B0274(seq);
            event->msg.tempo.byte1 = func_800AF674_B0274(seq);
            event->msg.tempo.byte2 = func_800AF674_B0274(seq);
            event->msg.tempo.byte3 = func_800AF674_B0274(seq);
        } else if (type == AL_MIDI_META_EOT) {
            event->type = AL_SEQ_END_EVT;
            event->msg.end.ticks = deltaTicks;
            event->msg.end.status = status;
            event->msg.end.type = type;
            event->msg.end.len = func_800AF674_B0274(seq);
        }
        seq->lastStatus = 0;
    } else {
        event->type = AL_SEQ_MIDI_EVT;
        event->msg.midi.ticks = deltaTicks;
        if (status & 0x80) {
            event->msg.midi.status = status;
            event->msg.midi.byte1 = func_800AF674_B0274(seq);
            seq->lastStatus = status;
        } else {
            event->msg.midi.status = seq->lastStatus;
            event->msg.midi.byte1 = status;
        }

        if (((event->msg.midi.status & 0xF0) != AL_MIDI_ProgramChange) && ((event->msg.midi.status & 0xF0) != AL_MIDI_ChannelPressure)) {
            event->msg.midi.byte2 = func_800AF674_B0274(seq);
        } else {
            event->msg.midi.byte2 = 0;
        }
    }
}

s32 func_800AF3C0_AFFC0(ALSeq *seq, s32 *pDeltaTicks) {
    u8 *savedPtr = seq->curPtr;

    if (seq->curPtr >= seq->base + seq->len) {
        return FALSE;
    }
    *pDeltaTicks = func_800AF708_B0308(seq);
    seq->curPtr = savedPtr;
    return TRUE;
}

f32 func_800AF428_B0028(ALSeq *seq, s32 ticks, u32 tempo) {
    return ((f32)(((f32)(ticks) * (f32)(tempo)) / ((f32)(seq->division) * 1000000.0)));
}

u32 func_800AF490_B0090(ALSeq *seq, f32 sec, u32 tempo) {
    return (u32)(((sec * 1000000.0) * seq->division) / tempo);
}

void func_800AF520_B0120(ALSeq *seq, ALSeqMarker *m, u32 ticks) {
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

        func_800AF258_AFE58(seq, &evt);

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

s32 func_800AF634_B0234(ALSeq *seq) {
    return seq->lastTicks;
}

void func_800AF63C_B023C(ALSeq *seq, ALSeqMarker *m) {
    seq->curPtr = m->curPtr;
    seq->lastStatus = m->lastStatus;
    seq->lastTicks = m->lastTicks;
}

void func_800AF658_B0258(ALSeq *seq, ALSeqMarker *m) {
    m->curPtr = seq->curPtr;
    m->lastStatus = seq->lastStatus;
    m->lastTicks = seq->lastTicks;
}

u8 func_800AF674_B0274(ALSeq *seq) {
    return *seq->curPtr++;
}

s16 func_800AF688_B0288(ALSeq *seq) {
    s16 ret = *seq->curPtr++ << 8;

    ret |= *seq->curPtr++;
    return ret;
}

s32 func_800AF6B8_B02B8(ALSeq *seq) {
    s32 ret = *seq->curPtr++ << 24;

    ret |= *seq->curPtr++ << 16;
    ret |= *seq->curPtr++ << 8;
    ret |= *seq->curPtr++;
    return ret;
}

u32 func_800AF708_B0308(ALSeq *seq) {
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
