/* libultra: audio/auxbus.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/synthInternals.h"
#include "types.h"

#define AL_AUX_L_OUT 0x6C0

#define AL_AUX_R_OUT 0x800

// Libultra alAuxBusPull.
Acmd *alAuxBusPull(void *filter, s16 *outp, s32 outCount, s32 sampleOffset, Acmd *p) {
    Acmd *ptr = p;
    ALAuxBus *m = (ALAuxBus *)filter;
    ALFilter **sources = m->sources;
    s32 i;

    aClearBuffer(ptr++, AL_AUX_L_OUT, outCount << 1);
    aClearBuffer(ptr++, AL_AUX_R_OUT, outCount << 1);

    for (i = 0; i < m->sourceCount; i++) {
        ptr = (*sources[i]->handler)(sources[i], outp, outCount, sampleOffset, ptr);
    }
    return ptr;
}

// Libultra alAuxBusParam: adds a source to the auxiliary bus.
s32 alAuxBusParam(void *filter, s32 paramID, void *param) {
    ALAuxBus *m = (ALAuxBus *)filter;
    ALFilter **sources = m->sources;

    if (paramID == 2) {
        sources[m->sourceCount++] = (ALFilter *)param;
    }
    return 0;
}
