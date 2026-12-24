/* Math library (libm): precision.c (Mario Party 3: src/libm). */
#include "libm.h"

// Set how many decimal places sind and cosd work to (1 to 15).
void HuTrigPrecisionSet(s32 precision) {
    f64 tolerance = 1.0;
    s32 i;

    if (precision < 1) {
        precision = 1;
    }
    if (precision > 15) {
        precision = 15;
    }
    for (i = 0; i < precision; i++) {
        tolerance /= 10.0;
    }
    HuTrigTolerance = tolerance;
}
