#include "common.h"
#include "engine/graphics.h"
#include "types.h"

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))

#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

void func_80107CCC_120DDC_BumperBalloonCars(void);
void func_80106C90_11FDA0_BumperBalloonCars(void);
void func_80106CB4_11FDC4_BumperBalloonCars(omObjData *obj);
f32 func_80107F34_121044_BumperBalloonCars(f32 x);
void func_80108084_121194_BumperBalloonCars(Vec *from, Vec *to, Vec *out);

f32 func_80107EBC_120FCC_BumperBalloonCars(f32 x, f32 z);

void func_80102800_11B910_BumperBalloonCars(void) {
    func_80107CCC_120DDC_BumperBalloonCars();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_8010281C_11B92C_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801028D0_11B9E0_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801028FC_11BA0C_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80102AB4_11BBC4_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80102AFC_11BC0C_BumperBalloonCars);

void func_80102E28_11BF38_BumperBalloonCars(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80102E30_11BF40_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80102EB4_11BFC4_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80102EF0_11C000_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103024_11C134_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103144_11C254_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103180_11C290_BumperBalloonCars);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", D_80108570_121680_BumperBalloonCars);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", D_80108580_121690_BumperBalloonCars);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", D_80108590_1216A0_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103300_11C410_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801036AC_11C7BC_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103968_11CA78_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801039A4_11CAB4_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103A10_11CB20_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103AC8_11CBD8_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103BDC_11CCEC_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103D64_11CE74_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103DB0_11CEC0_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103E38_11CF48_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103F6C_11D07C_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_8010408C_11D19C_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801040C8_11D1D8_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80104244_11D354_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80104A14_11DB24_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80104D40_11DE50_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80105090_11E1A0_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80106004_11F114_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80106600_11F710_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80106B80_11FC90_BumperBalloonCars);

void func_80106C90_11FDA0_BumperBalloonCars(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80106CB4_11FDC4_BumperBalloonCars(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_80106C90_11FDA0_BumperBalloonCars;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80106CEC_11FDFC_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80106D44_11FE54_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80106F9C_1200AC_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801070EC_1201FC_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_8010765C_12076C_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801079A8_120AB8_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801079D0_120AE0_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80107A74_120B84_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80107BB8_120CC8_BumperBalloonCars);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", D_801085F0_121700_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80107CCC_120DDC_BumperBalloonCars);

f32 func_80107EBC_120FCC_BumperBalloonCars(f32 x, f32 z) {
    f32 angle = func_800B75A8_B81A8(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

f32 func_80107F34_121044_BumperBalloonCars(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

void func_80108084_121194_BumperBalloonCars(Vec *from, Vec *to, Vec *out) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = func_800B1830_B2430(d.x * d.x + d.z * d.z);
    if (ST_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = func_80107F34_121044_BumperBalloonCars(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = func_80107F34_121044_BumperBalloonCars(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = ST_WRAP360(yaw);
        pitch = ST_WRAP360(pitch + 90.0f);
    }
    if (ST_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = func_800B1830_B2430(d.y * d.y + len * len);
    out->z = yaw;
    out->x = len;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80108400_121510_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801084F4_121604_BumperBalloonCars);
