#include "common.h"
#include "types.h"

typedef struct {
    f32 fovy;
    f32 aspect;
    f32 near;
    f32 far;
    f32 scale;
} PerspParams;

void func_800B6D20_B7920(f32 mf[4][4], u16 *perspNorm, const PerspParams *p) {
    f32 s;
    f32 c;
    f32 cot;
    f32 f;

    func_800B8070_B8C70(p->fovy * 0.5f, &s, &c);
    cot = c / s;
    f = p->scale / (p->near - p->far);
    cot *= p->scale;
    mf[0][1] = mf[0][2] = mf[0][3] = mf[1][0] = mf[1][2] = mf[1][3] = mf[2][0] = mf[2][1] = mf[3][0] = mf[3][1] =
        mf[3][3] = 0.0f;
    mf[2][3] = -p->scale;
    mf[1][1] = cot;
    mf[2][2] = (p->near + p->far) * f;
    mf[3][2] = (p->near + p->near) * p->far * f;
    mf[0][0] = cot / p->aspect;
    if (perspNorm != NULL) {
        if (p->near + p->far <= 2.0f) {
            *perspNorm = 0xFFFF;
        } else {
            *perspNorm = 131072.0f / (p->near + p->far);
            if (*perspNorm == 0) {
                *perspNorm = 1;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/B7920", func_800B6E90_B7A90);
