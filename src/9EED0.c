#include "common.h"
#include "types.h"

u32 osAiGetLength(void) {
    return IO_READ(AI_LEN_REG);
}

INCLUDE_ASM("asm/nonmatchings/9EED0", osAiSetFrequency);
