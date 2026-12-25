/* libultra: audio/cents2ratio.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Libultra alCents2Ratio.
f32 alCents2Ratio(s32 cents) {
    f32 x;
    f32 ratio = 1.0f;

    if (cents >= 0) {
        x = 1.0005777895f;
    } else {
        x = 0.9994225441f;
        cents = -cents;
    }

    while (cents) {
        if (cents & 1) {
            ratio *= x;
        }
        x *= x;
        cents >>= 1;
    }

    return ratio;
}
