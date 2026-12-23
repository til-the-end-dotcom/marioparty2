#include "common.h"
#include "types.h"

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_80109A70_153590_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_80109AA8_1535C8_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_80109BAC_1536CC_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_80109C00_153720_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_80109E48_153968_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_80109FF8_153B18_CraneGame);

void func_8010A43C_153F5C_CraneGame(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_8010A4D8_153FF8_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_8010A798_1542B8_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_8010A8E8_154408_CraneGame);

void func_8010AD5C_15487C_CraneGame(f32 m[4][4], f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ, f32 *outW) {
    *outX = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *outY = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *outZ = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
    *outW = x * m[0][3] + y * m[1][3] + z * m[2][3] + m[3][3];
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_8010AE2C_15494C_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/153590", func_8010B364_154E84_CraneGame);
