/* libultra: io/aigetlen.c and io/aisetfreq.c. Mario Party 3: src/2.0L. */
#include "common.h"
#include "types.h"
#include "PR/osint.h"


u32 osAiGetLength(void) {
    return IO_READ(AI_LEN_REG);
}

s32 osAiSetFrequency(u32 frequency) {
    register unsigned int dacRate;
    register unsigned char bitRate;
    register float f;

    f = osViClock / (float)frequency + .5f;
    dacRate = f;
    if (dacRate < 132) {
        return -1;
    }
    bitRate = (dacRate / 66);
    if (bitRate > 16) {
        bitRate = 16;
    }
    IO_WRITE(AI_DACRATE_REG, dacRate - 1);
    IO_WRITE(AI_BITRATE_REG, bitRate - 1);
    return osViClock / (s32)dacRate;
}
