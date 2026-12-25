/* libultra: os/afterprenmi.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "libfuncs.h"
#include "PR/os_internal_rsp.h"


// Sets the program counter of the RSP to 0.
void __osSpPcClear() {
    __osSpSetPc(0);
}
