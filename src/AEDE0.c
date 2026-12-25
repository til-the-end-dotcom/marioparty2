/* libultra: io/vigetcurrcontext.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/viint.h"

__OSViContext *__osViGetCurrentContext(void) {
    return __osViDevCurr;
}
