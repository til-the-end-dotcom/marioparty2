#include "common.h"
#include "types.h"

ALPan func_8009F740_A0340(ALCSPlayer *seqp, u8 chan) {
    return seqp->chanState[chan].pan;
}
