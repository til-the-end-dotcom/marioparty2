#include "common.h"
#include "types.h"

void func_8009F870_A0470(ALSeqPlayer *seqp, ALBank *b) {
    ALEvent evt;

    evt.type = AL_SEQP_BANK_EVT;
    evt.msg.spbank.bank = b;

    func_8009E884_9F484(&seqp->evtq, &evt, 0);
}

void func_8009F8A0_A04A0(ALSeqPlayer *seqp, ALSeq *seq) {
    ALEvent evt;

    evt.type = AL_SEQP_SEQ_EVT;
    evt.msg.spseq.seq = seq;

    func_8009E884_9F484(&seqp->evtq, &evt, 0);
}

void func_8009F8D0_A04D0(ALSeqPlayer *seqp, s32 tempo) {
    ALEvent evt;

    evt.type = AL_SEQP_META_EVT;
    evt.msg.tempo.status = AL_MIDI_Meta;
    evt.msg.tempo.type = AL_MIDI_META_TEMPO;
    evt.msg.tempo.byte1 = (tempo & 0xff0000) >> 16;
    evt.msg.tempo.byte2 = (tempo & 0xff00) >> 8;
    evt.msg.tempo.byte3 = tempo & 0xff;

    func_8009E884_9F484(&seqp->evtq, &evt, 0);
}

void func_8009F920_A0520(ALSeqPlayer *seqp, s16 vol) {
    ALEvent evt;

    evt.type = AL_SEQP_VOL_EVT;
    evt.msg.spvol.vol = vol;

    func_8009E884_9F484(&seqp->evtq, &evt, 0);
}

void func_8009F950_A0550(ALSeqPlayer *seqp) {
    ALEvent evt;

    evt.type = AL_SEQP_STOPPING_EVT;

    func_8009E884_9F484(&seqp->evtq, &evt, 0);
}
