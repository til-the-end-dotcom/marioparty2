/* libultra: audio/copy.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"

// Byte copy (libaudio alCopy).
void alCopy(void *src, void *dest, s32 len) {
    s32 i;
    u8 *s = (u8 *)src;
    u8 *d = (u8 *)dest;

    for (i = 0; i < len; i++) {
        *d++ = *s++;
    }
}
