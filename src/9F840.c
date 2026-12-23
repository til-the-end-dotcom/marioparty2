#include "common.h"
#include "types.h"

u32 func_8009EEC0_9FAC0(ALCSeq *seq, u32 track, ALEvent *event);
u32 func_8009F68C_A028C(ALCSeq *seq, u32 track);
u8 func_8009F5D4_A01D4(ALCSeq *seq, u32 track);

void func_8009EC40_9F840(ALCSeq *seq, u8 *ptr);
void func_8009ED4C_9F94C(ALCSeq *seq, ALEvent *evt);

void func_800A1610_A2210(ALSynth *drvr, ALPlayer *client);

void func_8009EC40_9F840(ALCSeq *seq, u8 *ptr) {
    u32 i;
    u32 tmpOff;
    u32 flagTmp;

    seq->base = (ALCMidiHdr *)ptr;
    seq->validTracks = 0;
    seq->lastDeltaTicks = 0;
    seq->lastTicks = 0;
    seq->deltaFlag = 1;
    for (i = 0; i < 16; i++) {
        seq->lastStatus[i] = 0;
        seq->curBUPtr[i] = 0;
        seq->curBULen[i] = 0;
        tmpOff = seq->base->trackOffset[i];
        if (tmpOff) {
            flagTmp = 1 << i;
            seq->validTracks |= flagTmp;
            seq->curLoc[i] = ptr + tmpOff;
            seq->evtDeltaTicks[i] = func_8009F68C_A028C(seq, i);
        } else {
            seq->curLoc[i] = 0;
        }
    }
    seq->qnpt = 1.0 / (f32)seq->base->division;
}

void func_8009ED4C_9F94C(ALCSeq *seq, ALEvent *evt) {
    u32 i;
    u32 firstTime = 0xFFFFFFFF;
    u32 firstTrack;
    u32 lastTicks = seq->lastDeltaTicks;

    for (i = 0; i < 16; i++) {
        if ((seq->validTracks >> i) & 1) {
            if (seq->deltaFlag) {
                seq->evtDeltaTicks[i] -= lastTicks;
            }
            if (seq->evtDeltaTicks[i] < firstTime) {
                firstTime = seq->evtDeltaTicks[i];
                firstTrack = i;
            }
        }
    }
    func_8009EEC0_9FAC0(seq, firstTrack, evt);
    evt->msg.midi.ticks = firstTime;
    seq->lastTicks += firstTime;
    seq->lastDeltaTicks = firstTime;
    if (evt->type != AL_TRACK_END) {
        seq->evtDeltaTicks[firstTrack] += func_8009F68C_A028C(seq, firstTrack);
    }
    seq->deltaFlag = 1;
}

char func_8009EE40_9FA40(ALCSeq *seq, s32 *pDeltaTicks) {
    u32 i;
    u32 firstTime = 0xFFFFFFFF;
    u32 lastTicks = seq->lastDeltaTicks;

    if (!seq->validTracks) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        if ((seq->validTracks >> i) & 1) {
            if (seq->deltaFlag) {
                seq->evtDeltaTicks[i] -= lastTicks;
            }
            if (seq->evtDeltaTicks[i] < firstTime) {
                firstTime = seq->evtDeltaTicks[i];
            }
        }
    }
    seq->deltaFlag = 0;
    *pDeltaTicks = firstTime;
    return 1;
}

u32 func_8009EEC0_9FAC0(ALCSeq *seq, u32 track, ALEvent *event) {
    u32 offset;
    u8 status, loopCt, curLpCt, *tmpPtr;

    status = func_8009F5D4_A01D4(seq, track);
    if (status == AL_MIDI_Meta) {
        u8 type = func_8009F5D4_A01D4(seq, track);

        if (type == AL_MIDI_META_TEMPO) {
            event->type = AL_TEMPO_EVT;
            event->msg.tempo.status = status;
            event->msg.tempo.type = type;
            event->msg.tempo.byte1 = func_8009F5D4_A01D4(seq, track);
            event->msg.tempo.byte2 = func_8009F5D4_A01D4(seq, track);
            event->msg.tempo.byte3 = func_8009F5D4_A01D4(seq, track);
            seq->lastStatus[track] = 0;
        } else if (type == AL_MIDI_META_EOT) {
            u32 flagMask;

            flagMask = 0x01 << track;
            seq->validTracks = seq->validTracks ^ flagMask;

            if (seq->validTracks) {
                event->type = AL_TRACK_END;
            } else {
                event->type = AL_SEQ_END_EVT;
            }
        } else if (type == AL_CMIDI_LOOPSTART_CODE) {
            status = func_8009F5D4_A01D4(seq, track);
            status = func_8009F5D4_A01D4(seq, track);
            seq->lastStatus[track] = 0;
            event->type = AL_CSP_LOOPSTART;
        } else if (type == AL_CMIDI_LOOPEND_CODE) {
            tmpPtr = seq->curLoc[track];
            loopCt = *tmpPtr++;
            curLpCt = *tmpPtr;
            if (curLpCt == 0) {
                *tmpPtr = loopCt;
                seq->curLoc[track] = tmpPtr + 5;
            } else {
                if (curLpCt != 0xFF) {
                    *tmpPtr = curLpCt - 1;
                }
                tmpPtr++;
                offset = (*tmpPtr++) << 24;
                offset += (*tmpPtr++) << 16;
                offset += (*tmpPtr++) << 8;
                offset += *tmpPtr++;
                seq->curLoc[track] = tmpPtr - offset;
            }
            seq->lastStatus[track] = 0;
            event->type = AL_CSP_LOOPEND;
        }
    } else {
        event->type = AL_SEQ_MIDI_EVT;
        if (status & 0x80) {
            event->msg.midi.status = status;
            event->msg.midi.byte1 = func_8009F5D4_A01D4(seq, track);
            seq->lastStatus[track] = status;
        } else {
            event->msg.midi.status = seq->lastStatus[track];
            event->msg.midi.byte1 = status;
        }

        if (((event->msg.midi.status & 0xf0) != AL_MIDI_ProgramChange) &&
            ((event->msg.midi.status & 0xf0) != AL_MIDI_ChannelPressure)) {
            event->msg.midi.byte2 = func_8009F5D4_A01D4(seq, track);
            if ((event->msg.midi.status & 0xf0) == AL_MIDI_NoteOn) {
                event->msg.midi.duration = func_8009F68C_A028C(seq, track);
            }
        } else {
            event->msg.midi.byte2 = 0;
        }
    }
    return TRUE;
}

f32 func_8009F130_9FD30(ALCSeq *seq, s32 ticks, u32 tempo) {
    return (f32)(((f32)ticks * (f32)tempo) / ((f32)seq->base->division * 1000000.0));
}

u32 func_8009F1AC_9FDAC(ALCSeq *seq, f32 sec, u32 tempo) {
    return (u32)(((sec * 1000000.0) * seq->base->division) / tempo);
}

s32 func_8009F24C_9FE4C(ALCSeq *seq) {
    return seq->lastTicks;
}

void func_8009F254_9FE54(ALCSeq *seq, ALCSeqMarker *m, u32 ticks) {
    ALEvent evt;
    ALCSeq tempSeq;
    s32 i;

    func_8009EC40_9F840(&tempSeq, (u8 *)seq->base);
    do {
        m->validTracks = tempSeq.validTracks;
        m->lastTicks = tempSeq.lastTicks;
        m->lastDeltaTicks = tempSeq.lastDeltaTicks;
        for (i = 0; i < 16; i++) {
            m->curLoc[i] = tempSeq.curLoc[i];
            m->curBUPtr[i] = tempSeq.curBUPtr[i];
            m->curBULen[i] = tempSeq.curBULen[i];
            m->lastStatus[i] = tempSeq.lastStatus[i];
            m->evtDeltaTicks[i] = tempSeq.evtDeltaTicks[i];
        }
        func_8009ED4C_9F94C(&tempSeq, &evt);
        if (evt.type == AL_SEQ_END_EVT) {
            break;
        }
    } while (tempSeq.lastTicks < ticks);
}

void func_8009F4EC_A00EC(ALCSeq *seq, ALCSeqMarker *m) {
    s32 i;

    seq->validTracks = m->validTracks;
    seq->lastTicks = m->lastTicks;
    seq->lastDeltaTicks = m->lastDeltaTicks;
    for (i = 0; i < 16; i++) {
        seq->curLoc[i] = m->curLoc[i];
        seq->curBUPtr[i] = m->curBUPtr[i];
        seq->curBULen[i] = m->curBULen[i];
        seq->lastStatus[i] = m->lastStatus[i];
        seq->evtDeltaTicks[i] = m->evtDeltaTicks[i];
    }
}

void func_8009F560_A0160(ALCSeq *seq, ALCSeqMarker *m) {
    s32 i;

    m->validTracks = seq->validTracks;
    m->lastTicks = seq->lastTicks;
    m->lastDeltaTicks = seq->lastDeltaTicks;
    for (i = 0; i < 16; i++) {
        m->curLoc[i] = seq->curLoc[i];
        m->curBUPtr[i] = seq->curBUPtr[i];
        m->curBULen[i] = seq->curBULen[i];
        m->lastStatus[i] = seq->lastStatus[i];
        m->evtDeltaTicks[i] = seq->evtDeltaTicks[i];
    }
}

u8 func_8009F5D4_A01D4(ALCSeq *seq, u32 track) {
    u8 theByte;

    if (seq->curBULen[track]) {
        theByte = *seq->curBUPtr[track];
        seq->curBUPtr[track]++;
        seq->curBULen[track]--;
    } else {
        theByte = *seq->curLoc[track];
        seq->curLoc[track]++;
        if (theByte == 0xFE) {
            u8 loBackUp;
            u8 hiBackUp;
            u8 theLen;
            u8 nextByte;
            u32 backup;

            nextByte = *seq->curLoc[track];
            seq->curLoc[track]++;
            if (nextByte != 0xFE) {
                hiBackUp = nextByte;
                loBackUp = *seq->curLoc[track];
                seq->curLoc[track]++;
                theLen = *seq->curLoc[track];
                seq->curLoc[track]++;
                backup = (u32)hiBackUp;
                backup = backup << 8;
                backup += loBackUp;
                seq->curBUPtr[track] = seq->curLoc[track] - (backup + 4);
                seq->curBULen[track] = (u32)theLen;
                theByte = *seq->curBUPtr[track];
                seq->curBUPtr[track]++;
                seq->curBULen[track]--;
            }
        }
    }
    return theByte;
}

u32 func_8009F68C_A028C(ALCSeq *seq, u32 track) {
    u32 value;
    u32 c;

    value = (u32)func_8009F5D4_A01D4(seq, track);
    if (value & 0x00000080) {
        value &= 0x7F;
        do {
            c = (u32)func_8009F5D4_A01D4(seq, track);
            value = (value << 7) + (c & 0x7F);
        } while (c & 0x80);
    }
    return value;
}

void func_8009F700_A0300(ALCSPlayer *seqp) {
    func_800A1610_A2210(seqp->drvr, &seqp->node);
}

u8 func_8009F720_A0320(ALCSPlayer *seqp, u8 chan) {
    return seqp->chanState[chan].fxmix;
}
