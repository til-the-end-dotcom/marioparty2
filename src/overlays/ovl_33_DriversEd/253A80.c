#include "common.h"
#include "game/mgplayer.h"
#include "types.h"

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

typedef struct CogsSlotFull84 {
    omObjData *obj;
    s16 unk4[10];
    f32 unk18[10];
    s16 unk40;
    s16 unk42;
    Vec unk44;
    Vec unk50;
    Vec unk5C;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
    Vec unk78;
} CogsSlotFull84;

void func_801075F0_258870_DriversEd(void);
f32 func_80107780_258A00_DriversEd(f32 x);
void func_801078D0_258B50_DriversEd(Vec *from, Vec *to, Vec *out);
void func_80102A2C_253CAC_DriversEd(omObjData *);
void func_80102C00_253E80_DriversEd(omObjData *);
void func_80103538_2547B8_DriversEd(omObjData *);
void func_80103D74_254FF4_DriversEd(omObjData *);
void func_8010281C_253A9C_DriversEd(void);
void func_80105770_2569F0_DriversEd(omObjData *obj);
void func_80107D44_258FC4_DriversEd(void);
void func_801073EC_25866C_DriversEd(void);
void func_801072B8_258538_DriversEd(omObjData *);
void func_8010291C_253B9C_DriversEd(omObjData *obj);
void func_8010443C_2556BC_DriversEd(omObjData *obj);
void func_801053C8_256648_DriversEd(omObjData *);

extern CogsSlotFull84 D_80108D10_259F90_DriversEd[];
extern omObjData *D_80108688_259908_DriversEd;
extern CogsSlotFull84 D_80109BE8_25AE68_DriversEd[];
extern omObjData *D_80108A18_259C98_DriversEd;
extern s8 D_80108680_259900_DriversEd;
extern s16 D_80108682_259902_DriversEd;
extern s8 D_801086DB_25995B_DriversEd;
extern omObjData *D_80108720_2599A0_DriversEd;
extern const s16 D_80108650_2598D0_DriversEd[];

void func_80102800_253A80_DriversEd(void) {
    func_801075F0_258870_DriversEd();
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", D_801085C0_259840_DriversEd);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", D_801085D0_259850_DriversEd);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", D_801085E0_259860_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_8010281C_253A9C_DriversEd);

void func_80102914_253B94_DriversEd(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_8010291C_253B9C_DriversEd);

void func_80102A24_253CA4_DriversEd(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80102A2C_253CAC_DriversEd);

void func_80102A90_253D10_DriversEd(void) {
    D_80108D10_259F90_DriversEd[0].obj = omAddObj(10, 1, 0, -1, func_80102A2C_253CAC_DriversEd);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80102ACC_253D4C_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80102C00_253E80_DriversEd);

void func_80102D20_253FA0_DriversEd(void) {
    D_80108688_259908_DriversEd = omAddObj(600, 0, 0, -1, func_80102C00_253E80_DriversEd);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80102D5C_253FDC_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80102EE0_254160_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80103074_2542F4_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80103258_2544D8_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_801032FC_25457C_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80103538_2547B8_DriversEd);

void func_80103894_254B14_DriversEd(void) {
    D_80109BE8_25AE68_DriversEd[0].obj = omAddObj(800, 0, 0, -1, func_80103538_2547B8_DriversEd);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_801038D0_254B50_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80103D74_254FF4_DriversEd);

void func_80104038_2552B8_DriversEd(void) {
    D_80108A18_259C98_DriversEd = omAddObj(400, 2, 1, -1, func_80103D74_254FF4_DriversEd);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80104074_2552F4_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_801040E0_255360_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80104344_2555C4_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_8010443C_2556BC_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_801044C4_255744_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80104984_255C04_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80104D84_256004_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80105108_256388_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_801053C8_256648_DriversEd);

void func_80105634_2568B4_DriversEd(void) {
    omObjData *obj;
    u16 type;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            type = 1;
            break;
        case 2:
            type = 2;
            break;
        case 3:
            type = 3;
            break;
        case 0:
        default:
            type = 0;
            break;
    }
    obj = omAddObj(100, 2, 0, -1, func_801053C8_256648_DriversEd);
    obj->work[0] = type;
    D_80108720_2599A0_DriversEd = obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_8010570C_25698C_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80105770_2569F0_DriversEd);

void func_801057E8_256A68_DriversEd(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        if (D_801086DB_25995B_DriversEd == 2 && D_80108682_259902_DriversEd <= 1800) {
            func_80107118_258398_DriversEd();
        } else {
            func_8010281C_253A9C_DriversEd();
        }
        InitFadeOut(0, 20);
        obj->func = func_80105770_2569F0_DriversEd;
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80105880_256B00_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_801058A8_256B28_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80105BE0_256E60_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_8010644C_2576CC_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80106828_257AA8_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_801068F4_257B74_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80106B58_257DD8_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80106D4C_257FCC_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80106E08_258088_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_80107118_258398_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_801072B8_258538_DriversEd);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_33_DriversEd/253A80", func_801073EC_25866C_DriversEd);

void func_80107530_2587B0_DriversEd(omObjData *obj) {
    func_80107C50_258ED0_DriversEd();
    func_80107D44_258FC4_DriversEd();
    func_801073EC_25866C_DriversEd();
    func_80102A90_253D10_DriversEd();
    func_80102D20_253FA0_DriversEd();
    func_80105634_2568B4_DriversEd();
    func_80103894_254B14_DriversEd();
    func_80103258_2544D8_DriversEd();
    InitFadeIn(0, 16);
    obj->func = func_801072B8_258538_DriversEd;
    omAddObj(200, 0, 0, -1, func_8010291C_253B9C_DriversEd);
    D_80108680_259900_DriversEd = 0;
    func_80104038_2552B8_DriversEd();
    omAddObj(600, 0, 0, -1, func_8010443C_2556BC_DriversEd);
}

const s16 D_80108650_2598D0_DriversEd[] = {0x8260, 0x8261, 0x8262, 0};

void func_801075F0_258870_DriversEd(void) {
    s16 camIndex;

    func_8002D4D0_2E0D0(10);
    func_80020D20_21920(0x50);
    omInitObjMan(160, 0);
    func_80079128_79D28();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, func_80079E60_7AA60), 0xA0);
    func_80018E30_19A30(1);
    camIndex = func_80018E78_19A78();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(camIndex, 21.176f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_80107530_2587B0_DriversEd);
    omAddObj(1000, 0, 0, -1, func_801057E8_256A68_DriversEd);
    func_8007273C_7333C(D_80108650_2598D0_DriversEd, 0);
    func_8007273C_7333C(D_80108650_2598D0_DriversEd, 1);
}

f32 func_80107780_258A00_DriversEd(f32 x) {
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

void func_801078D0_258B50_DriversEd(Vec *from, Vec *to, Vec *out) {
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
            yaw = func_80107780_258A00_DriversEd(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = func_80107780_258A00_DriversEd(d.y / len) * 57.29577951308232;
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
