#include "common.h"
#include "types.h"

extern s32 D_800CDDF0_CE9F0;
extern OSMesgQueue *D_800CDDF8_CE9F8;

INCLUDE_ASM("asm/nonmatchings/A8EE0", osPiRawStartDma);

OSMesgQueue *osPiGetCmdQueue(void) {
    if (!D_800CDDF0_CE9F0) {
        return NULL;
    }
    return D_800CDDF8_CE9F8;
}

INCLUDE_ASM("asm/nonmatchings/A8EE0", osEPiRawReadIo);
