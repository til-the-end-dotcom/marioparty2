#include "common.h"
#include "types.h"

void func_800B6A10_B7610(Mtx *mf, f32 a, f32 b, f32 c, f32 x, f32 y, f32 z);

void func_800B1C70_B2870(Mtx *m, f32 a, f32 b, f32 c, f32 x, f32 y, f32 z) {
    Mtx mf;

    func_800B6A10_B7610(&mf, a, b, c, x, y, z);
    func_800B3040_B3C40(&mf, m);
}
