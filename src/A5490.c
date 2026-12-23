#include "common.h"
#include "types.h"

extern u32 D_800CDE70_CEA70;

u32 func_800A4890_A5490(void) {
    u32 x;

    x = (D_800CDE70_CEA70 << 2) + 2;
    x *= (x + 1);
    x = x >> 2;
    D_800CDE70_CEA70 = x;
    return x;
}
