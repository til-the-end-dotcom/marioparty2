/* libultra: audio/heapinit.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Libultra alHeapInit.
void alHeapInit(ALHeap *hp, u8 *base, s32 len) {
    s32 extraAlign = 16 - ((s32)base & 15);

    if (extraAlign != 16) {
        hp->base = base + extraAlign;
    } else {
        hp->base = base;
    }
    hp->len = len;
    hp->count = 0;
    hp->cur = hp->base;
}
