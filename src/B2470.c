#include "common.h"
#include "game/board.h"
#include "types.h"

f32 func_800B1840_B2440(f32 arg0, f32 arg1, f32 arg2);

f32 func_800B1870_B2470(f32 arg0, f32 arg1, f32 arg2) {
    return func_800B1830_B2430(func_800B1840_B2440(arg0, arg1, arg2));
}
