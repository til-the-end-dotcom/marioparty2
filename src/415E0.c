#include "common.h"

extern void *D_800CB040_CBC40[3];

INCLUDE_ASM("asm/nonmatchings/415E0", func_800409E0_415E0);

void func_80040CF8_418F8(s16 count) {
    s16 i = 0;
    for (i = 0; i < count; i++) {
        func_800B0EF0_B1AF0(*(&D_800CB040_CBC40[i]), 0, 0x25800); // sizeof(gZBuffer) ?
    }
}
