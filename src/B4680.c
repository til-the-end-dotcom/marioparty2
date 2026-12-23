#include "common.h"
#include "types.h"

// Fixed-point rotation matrix about the Y axis
void func_800B3A80_B4680(Mtx *m, f32 angle) {
    f32 sc[2];
    s32 e[2];
    s32 c, s;

    func_800B8070_B8C70(angle, &sc[0], &sc[1]);
    c = sc[1] * 65536.0f;
    s = sc[0] * 65536.0f;
    m->m[0][0] = c;
    m->m[0][1] = -s;
    m->m[1][0] = s;
    m->m[0][2] = m->m[1][3] = 1;
    m->m[2][0] = (m->m[0][0] << 16) & 0xFFFF0000;
    m->m[2][1] = m->m[0][1] << 16;
    m->m[1][1] = m->m[0][0] & 0xFFFF0000;
    m->m[3][0] = (m->m[1][0] << 16) & 0xFFFF0000;
    m->m[3][1] = (m->m[0][0] << 16) & 0xFFFF0000;
    m->m[1][0] &= 0xFFFF0000;
    m->m[0][0] &= 0xFFFF0000;
    m->m[0][1] &= 0xFFFF0000;
    m->m[0][3] = m->m[2][2] = m->m[2][3] = m->m[1][2] = m->m[3][2] = m->m[3][3] = 0;
}
