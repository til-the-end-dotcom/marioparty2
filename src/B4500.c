#include "common.h"
#include "types.h"

// Fixed-point rotation matrix about the X axis
void func_800B3900_B4500(Mtx *m, f32 angle) {
    f32 sc[2];
    s32 e[2];
    s32 c, s;

    func_800B8070_B8C70(angle, &sc[0], &sc[1]);
    c = sc[1] * 65536.0f;
    s = sc[0] * 65536.0f;
    m->m[1][1] = c;
    m->m[0][3] = s;
    m->m[3][1] = m->m[1][1] << 16;
    m->m[0][2] = (u32)m->m[1][1] >> 16;
    m->m[2][2] = m->m[1][1] & 0xFFFF;
    m->m[3][0] = -s;
    m->m[1][0] = (u32)m->m[3][0] >> 16;
    m->m[0][0] = 0x10000;
    m->m[2][3] = (m->m[0][3] << 16) & 0xFFFF0000;
    m->m[1][1] &= 0xFFFF0000;
    m->m[3][0] &= 0xFFFF;
    m->m[0][1] = m->m[2][0] = m->m[2][1] = m->m[1][2] = m->m[3][2] = m->m[3][3] = 0;
    m->m[0][3] &= 0xFFFF0000;
    m->m[1][3] = 1;
}
