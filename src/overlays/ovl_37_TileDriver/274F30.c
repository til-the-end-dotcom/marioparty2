#include "common.h"
#include "engine/graphics.h"
#include "types.h"

void func_80107168_279898_TileDriver(void);
void func_80106B7C_2792AC_TileDriver(void);
void func_80106BA0_2792D0_TileDriver(omObjData *obj);

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))

#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

f32 func_801073BC_279AEC_TileDriver(f32 x);
void func_8010750C_279C3C_TileDriver(Vec *from, Vec *to, Vec *out);

void func_80102800_274F30_TileDriver(void) {
    func_80107168_279898_TileDriver();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_8010281C_274F4C_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80102F84_2756B4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80102FB0_2756E0_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_8010316C_27589C_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801031B4_2758E4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_8010323C_27596C_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801032BC_2759EC_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80103300_275A30_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_8010339C_275ACC_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80103444_275B74_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80103488_275BB8_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_8010350C_275C3C_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80103988_2760B8_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80103E24_276554_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801043A4_276AD4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801044C8_276BF8_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801049A0_2770D0_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80104E08_277538_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80104EA8_2775D8_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801053A4_277AD4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801059B4_2780E4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80105C78_2783A8_TileDriver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", D_80107BC8_27A2F8_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80105DB0_2784E0_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801065EC_278D1C_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106630_278D60_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801066F8_278E28_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801067B4_278EE4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106844_278F74_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106984_2790B4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106A74_2791A4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106AC0_2791F0_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106B08_279238_TileDriver);

void func_80106B7C_2792AC_TileDriver(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80106BA0_2792D0_TileDriver(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_80106B7C_2792AC_TileDriver;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106BD8_279308_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106C30_279360_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106C58_279388_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106E20_279550_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106ED8_279608_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801070A4_2797D4_TileDriver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", D_80107BD0_27A300_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80107168_279898_TileDriver);

f32 func_801073BC_279AEC_TileDriver(f32 x) {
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

void func_8010750C_279C3C_TileDriver(Vec *from, Vec *to, Vec *out) {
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
            yaw = func_801073BC_279AEC_TileDriver(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = func_801073BC_279AEC_TileDriver(d.y / len) * 57.29577951308232;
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
