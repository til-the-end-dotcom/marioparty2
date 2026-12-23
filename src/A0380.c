#include "common.h"
#include "types.h"

s32 func_8009F780_A0380(ALCSPlayer *seqp, u8 chan) {
    ALBank *bank = seqp->bank;
    ALChanState chanState = seqp->chanState[chan];
    s32 i;

    for (i = 0; i < bank->instCount; i++) {
        if (bank->instArray[i] == chanState.instrument) {
            return i;
        }
    }

    return -1;
}
