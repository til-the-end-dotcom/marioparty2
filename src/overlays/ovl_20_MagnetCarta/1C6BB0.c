#include "common.h"
#include "engine/graphics.h"
#include "types.h"

void func_8010ACB4_1CF064_MagnetCarta(void);
void func_80108A10_1CCDC0_MagnetCarta(void);
void func_80108A34_1CCDE4_MagnetCarta(omObjData *obj);
f32 func_8010AEE0_1CF290_MagnetCarta(f32 x, f32 z);

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))

#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

f32 func_8010AF58_1CF308_MagnetCarta(f32 x);
void func_8010B0A8_1CF458_MagnetCarta(Vec *from, Vec *to, Vec *out);

void func_80102800_1C6BB0_MagnetCarta(void) {
    func_8010ACB4_1CF064_MagnetCarta();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010281C_1C6BCC_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801028D0_1C6C80_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801028FC_1C6CAC_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80102AB0_1C6E60_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80102AF8_1C6EA8_MagnetCarta);

void func_80102E14_1C71C4_MagnetCarta(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80102E1C_1C71CC_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80102EA0_1C7250_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80102EDC_1C728C_MagnetCarta);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", D_8010B660_1CFA10_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103064_1C7414_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103284_1C7634_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801032C8_1C7678_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103494_1C7844_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801035B4_1C7964_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801035F0_1C79A0_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103760_1C7B10_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103894_1C7C44_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801039B4_1C7D64_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801039F0_1C7DA0_MagnetCarta);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", D_8010B674_1CFA24_MagnetCarta);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", D_8010B684_1CFA34_MagnetCarta);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", D_8010B694_1CFA44_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103B70_1C7F20_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103F34_1C82E4_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801041F0_1C85A0_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010422C_1C85DC_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801042F4_1C86A4_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104360_1C8710_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104490_1C8840_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801045F4_1C89A4_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104640_1C89F0_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801046C8_1C8A78_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104970_1C8D20_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104B70_1C8F20_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104BB4_1C8F64_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104E5C_1C920C_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80105124_1C94D4_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801051C8_1C9578_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80105470_1C9820_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80105730_1C9AE0_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801057D4_1C9B84_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80105E28_1CA1D8_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80106BE0_1CAF90_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80107140_1CB4F0_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80108174_1CC524_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80108364_1CC714_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80108888_1CCC38_MagnetCarta);

void func_80108A10_1CCDC0_MagnetCarta(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80108A34_1CCDE4_MagnetCarta(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_80108A10_1CCDC0_MagnetCarta;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80108A6C_1CCE1C_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80108AC4_1CCE74_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80109464_1CD814_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801095E4_1CD994_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010A1AC_1CE55C_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010A8F4_1CECA4_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010A91C_1CECCC_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010A9E0_1CED90_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010AB44_1CEEF4_MagnetCarta);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", D_8010B770_1CFB20_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010ACB4_1CF064_MagnetCarta);

f32 func_8010AEE0_1CF290_MagnetCarta(f32 x, f32 z) {
    f32 angle = func_800B75A8_B81A8(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

f32 func_8010AF58_1CF308_MagnetCarta(f32 x) {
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

void func_8010B0A8_1CF458_MagnetCarta(Vec *from, Vec *to, Vec *out) {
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
            yaw = func_8010AF58_1CF308_MagnetCarta(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = func_8010AF58_1CF308_MagnetCarta(d.y / len) * 57.29577951308232;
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
