#include "common.h"

void func_8009F840_A0440(ALSeqPlayer *seqp) {
    ALEvent evt;

    evt.type = AL_SEQP_PLAY_EVT;

    func_8009E884_9F484(&seqp->evtq, &evt, 0);
}
