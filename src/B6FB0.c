#include "common.h"

void func_800B30D0_B3CD0(Mtx *mf, Mtx *m);
void func_800B6340_B6F40(Mtx *src, Vec *scale, Mtx *dst);

void func_800B63B0_B6FB0(Mtx *src, Vec *scale, Mtx *dst) {
    Mtx mf;

    func_800B30D0_B3CD0(&mf, src);
    func_800B6340_B6F40(&mf, scale, &mf);
    func_800B3040_B3C40(&mf, dst);
}
