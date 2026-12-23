#include "common.h"

#define IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

extern s16 D_80109A92_1E8EE2_CrazyCutters;
extern f32 D_80109570_1E89C0_CrazyCutters;
extern f32 D_80109574_1E89C4_CrazyCutters;

void func_80107DFC_1E724C_CrazyCutters(omObjData *);
void func_80106B94_1E5FE4_CrazyCutters(omObjData *);
void func_80105830_1E4C80_CrazyCutters(void);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_80109450_1E88A0_CrazyCutters);

void func_80105648_1E4A98_CrazyCutters(s32);
void func_80103508_1E2958_CrazyCutters(s32, s32);
void func_80105664_1E4AB4_CrazyCutters(s32);
void func_80105680_1E4AD0_CrazyCutters(s32);
void func_8010569C_1E4AEC_CrazyCutters(s32);
void func_80105830_1E4C80_CrazyCutters(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80102800_1E1C50_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80102A44_1E1E94_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80102AA8_1E1EF8_CrazyCutters);

void func_80102B64_1E1FB4_CrazyCutters(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    func_80018E30_19A30(1);
    D_800FA610_FB210 = zoom;
    D_800FD474_FE074.x = rotX;
    D_800FD474_FE074.y = rotY;
    D_800FD474_FE074.z = rotZ;
    D_8010274C_10334C.x = x;
    D_8010274C_10334C.y = y;
    D_8010274C_10334C.z = z;
    func_800202DC_20EDC(0, 10.0f, D_800C9B80_CA780->near, D_800C9B80_CA780->far);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80102C18_1E2068_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_8010945C_1E88AC_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_80109468_1E88B8_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80102D30_1E2180_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801030B4_1E2504_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_8010332C_1E277C_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_80109474_1E88C4_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_8010948C_1E88DC_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_8010949C_1E88EC_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_801094AC_1E88FC_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80103508_1E2958_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801040F0_1E3540_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_8010454C_1E399C_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80104FF4_1E4444_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80105098_1E44E8_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801050FC_1E454C_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_801094C4_1E8914_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_801094D0_1E8920_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80105254_1E46A4_CrazyCutters);

void func_80105648_1E4A98_CrazyCutters(s32 arg0) {
    func_80103508_1E2958_CrazyCutters(arg0, 0);
}

void func_80105664_1E4AB4_CrazyCutters(s32 arg0) {
    func_80103508_1E2958_CrazyCutters(arg0, 1);
}

void func_80105680_1E4AD0_CrazyCutters(s32 arg0) {
    func_80103508_1E2958_CrazyCutters(arg0, 2);
}

void func_8010569C_1E4AEC_CrazyCutters(s32 arg0) {
    func_80103508_1E2958_CrazyCutters(arg0, 3);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801056B8_1E4B08_CrazyCutters);

void func_801057D8_1E4C28_CrazyCutters(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        InitFadeOut(0, 20);
        func_80079848_7A448(D_80109A92_1E8EE2_CrazyCutters);
        func_800794A8_7A0A8(40);
        obj->func = func_80105830_1E4C80_CrazyCutters;
    }
}

void func_80105830_1E4C80_CrazyCutters(void) {
    if (func_8008F618_90218() == 0) {
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_8010585C_1E4CAC_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_8010593C_1E4D8C_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80105978_1E4DC8_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80105A74_1E4EC4_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_801094DC_1E892C_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_801094EC_1E893C_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_801094FC_1E894C_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_80109508_1E8958_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_80109514_1E8964_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80105B40_1E4F90_CrazyCutters);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", D_80109520_1E8970_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80105FE4_1E5434_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801065F4_1E5A44_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801067D4_1E5C24_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80106A5C_1E5EAC_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80106AD4_1E5F24_CrazyCutters);

void func_80106B54_1E5FA4_CrazyCutters(omObjData *obj) {
    if (func_800696E4_6A2E4() == 0) {
        InitFadeOut(0, 20);
        obj->func = func_80106B94_1E5FE4_CrazyCutters;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80106B94_1E5FE4_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80106D28_1E6178_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80106D44_1E6194_CrazyCutters);

f32 func_80106D84_1E61D4_CrazyCutters(f32 x) {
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
    if (region > 0) {
        return 1.5707963267948966 - x / (t + 1.0f);
    }
    if (region < 0) {
        return -1.5707963267948966 - x / (t + 1.0f);
    }
    return x / (t + 1.0f);
}

f32 func_80106EB0_1E6300_CrazyCutters(s16 *from, s16 *to, s32 mode) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from[0];
    a.y = 0.0f;
    a.z = from[1];
    b.x = to[0];
    b.y = 0.0f;
    b.z = to[1];
    d.x = b.x - a.x;
    d.y = a.y;
    d.z = b.z - a.z;
    len = sqrtf(d.x * d.x + d.z * d.z);
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        yaw = func_80106D84_1E61D4_CrazyCutters(d.x / d.z) * 57.29577951308232;
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        pitch = func_80106D84_1E61D4_CrazyCutters(d.y / len) * 57.29577951308232;
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = sqrtf(d.y * d.y + len * len);
    if (mode == 0) {
        D_80109570_1E89C0_CrazyCutters = yaw;
    } else {
        D_80109570_1E89C0_CrazyCutters = len;
    }
    return D_80109570_1E89C0_CrazyCutters;
}

f32 func_80107204_1E6654_CrazyCutters(Vec *from, Vec *to, s32 mode) {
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
    len = sqrtf(d.x * d.x + d.z * d.z);
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        yaw = func_80106D84_1E61D4_CrazyCutters(d.x / d.z) * 57.29577951308232;
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        pitch = func_80106D84_1E61D4_CrazyCutters(d.y / len) * 57.29577951308232;
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = sqrtf(d.y * d.y + len * len);
    if (mode == 0) {
        D_80109574_1E89C4_CrazyCutters = yaw;
    } else {
        D_80109574_1E89C4_CrazyCutters = len;
    }
    return D_80109574_1E89C4_CrazyCutters;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80107530_1E6980_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801076B8_1E6B08_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801077B0_1E6C00_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801078A8_1E6CF8_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801079E0_1E6E30_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80107BBC_1E700C_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80107D74_1E71C4_CrazyCutters);

void func_80107DA4_1E71F4_CrazyCutters(void) {
    omObjData *obj = omAddObj(12, 0, 0, -1, func_80107DFC_1E724C_CrazyCutters);
    s32 *timer = func_80027154_27D54(sizeof(s32), 0x7918);

    obj->data = timer;
    *timer = 90;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80107DFC_1E724C_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80108108_1E7558_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80108214_1E7664_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_80108284_1E76D4_CrazyCutters);

void func_801084A0_1E78F0_CrazyCutters(s16 group) {
    s16 i;

    for (i = 0; i < 4; i++) {
        SprAttrSet(group, i, 0x8000);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801084FC_1E794C_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_801086BC_1E7B0C_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_8010874C_1E7B9C_CrazyCutters);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_23_CrazyCutters/1E1C50", func_8010882C_1E7C7C_CrazyCutters);
