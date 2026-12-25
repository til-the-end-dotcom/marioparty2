/* libultra: audio/cspsetbank.c, audio/cspsetseq.c, audio/cspsettempo.c, audio/cspsetvol.c and audio/cspstop.c. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Libultra alCSPSetBank.
void alCSPSetBank(ALCSPlayer *seqp, ALBank *b) {
    ALEvent evt;

    evt.type = AL_SEQP_BANK_EVT;
    evt.msg.spbank.bank = b;

    alEvtqPostEvent(&seqp->evtq, &evt, 0);
}

// Libultra alCSPSetSeq.
void alCSPSetSeq(ALCSPlayer *seqp, ALCSeq *seq) {
    ALEvent evt;

    evt.type = AL_SEQP_SEQ_EVT;
    evt.msg.spseq.seq = (ALSeq *)seq;

    alEvtqPostEvent(&seqp->evtq, &evt, 0);
}

// Libultra alCSPSetTempo.
void alCSPSetTempo(ALCSPlayer *seqp, s32 tempo) {
    ALEvent evt;

    evt.type = AL_SEQP_META_EVT;
    evt.msg.tempo.status = AL_MIDI_Meta;
    evt.msg.tempo.type = AL_MIDI_META_TEMPO;
    evt.msg.tempo.byte1 = (tempo & 0xff0000) >> 16;
    evt.msg.tempo.byte2 = (tempo & 0xff00) >> 8;
    evt.msg.tempo.byte3 = tempo & 0xff;

    alEvtqPostEvent(&seqp->evtq, &evt, 0);
}

// Libultra alCSPSetVol.
void alCSPSetVol(ALCSPlayer *seqp, s16 vol) {
    ALEvent evt;

    evt.type = AL_SEQP_VOL_EVT;
    evt.msg.spvol.vol = vol;

    alEvtqPostEvent(&seqp->evtq, &evt, 0);
}

// Libultra alCSPStop.
void alCSPStop(ALCSPlayer *seqp) {
    ALEvent evt;

    evt.type = AL_SEQP_STOPPING_EVT;

    alEvtqPostEvent(&seqp->evtq, &evt, 0);
}
