/* libultra: gu/random.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

extern u32 __osRandSeed;

// Libultra guRandom.
int guRandom(void) {
    u32 x;

    x = (__osRandSeed << 2) + 2;
    x *= (x + 1);
    x = x >> 2;
    __osRandSeed = x;
    return x;
}
