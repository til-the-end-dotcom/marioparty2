#include "common.h"
#include "types.h"

void func_800A1430_A2030(ALSynth *drvr);
s32 func_800A1558_A2158(ALSynth *drvr, ALPlayer **client);

s32 func_800A14C4_A20C4(ALSynth *synth, s32 micros);

INCLUDE_ASM("asm/nonmatchings/A1B70", func_800A0F70_A1B70);

INCLUDE_ASM("asm/nonmatchings/A1B70", func_800A123C_A1E3C);

INCLUDE_ASM("asm/nonmatchings/A1B70", func_800A13EC_A1FEC);

INCLUDE_ASM("asm/nonmatchings/A1B70", func_800A1418_A2018);

void func_800A1430_A2030(ALSynth *drvr) {
    ALLink *dl;

    while ((dl = drvr->pLameList.next) != NULL) {
        func_8009EB3C_9F73C(dl);
        func_8009EB1C_9F71C(dl, &drvr->pFreeList);
    }
}

INCLUDE_ASM("asm/nonmatchings/A1B70", func_800A1484_A2084);

s32 func_800A14C4_A20C4(ALSynth *synth, s32 micros) {
    f32 tmp = ((f32)micros) * synth->outputRate / 1000000.0 + 0.5;

    return (s32)tmp;
}

s32 func_800A150C_A210C(ALSynth *synth, s32 micros) {
    f32 tmp = ((f32)micros) * synth->outputRate / 1000000.0 + 0.5;

    return (s32)tmp & ~0xF;
}

s32 func_800A1558_A2158(ALSynth *drvr, ALPlayer **client) {
    ALMicroTime delta = 0x7FFFFFFF;
    ALPlayer *cl;

    *client = NULL;

    for (cl = drvr->head; cl != NULL; cl = cl->next) {
        if ((cl->samplesLeft - drvr->curSamples) < delta) {
            *client = cl;
            delta = cl->samplesLeft - drvr->curSamples;
        }
    }

    return (*client)->samplesLeft;
}
