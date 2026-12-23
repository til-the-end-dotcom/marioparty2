#include "common.h"
#include "types.h"

u8 func_8009F760_A0360(ALCSPlayer *seqp, u8 chan) {
    return seqp->chanState[chan & 0xFF].vol;
}
