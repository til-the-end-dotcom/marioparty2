/* KMC C library: abs.c (Mario Party 3: src/libkmc). */
#include "common.h"

// Libultra _abs.
s32 _abs(s32 value) {
    return value >= 0 ? value : -value;
}
