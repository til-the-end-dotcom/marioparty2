/* libultra: io/pfsselectbank.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "PR/controller.h"


s32 __osPfsSelectBank(OSPfs *pfs, u8 bank) {
    u8 temp[32];
    int i;
    s32 ret = 0;

    for (i = 0; i < 32; i++) {
        temp[i] = bank;
    }
    ret = __osContRamWrite(pfs->queue, pfs->channel, 0x400, temp, FALSE);
    if (ret == 0) {
        pfs->activebank = bank;
    }
    return ret;
}
