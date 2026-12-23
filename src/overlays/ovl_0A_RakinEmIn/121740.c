#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"

#define IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

typedef struct UnkActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x2A];
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ char unk30[0x18];
} UnkActor;

extern omObjData *D_80107AC0_126A00_RakinEmIn;
extern omObjData *D_80107370_1262B0_RakinEmIn;
extern UnkActor D_801073B8_1262F8_RakinEmIn[];
extern UnkActor D_80107520_126460_RakinEmIn[];
extern u16 D_800FA606_FB206;
extern const s16 D_80107098_125FD8_RakinEmIn[];

void func_801069D8_125918_RakinEmIn(void);
void func_801065BC_1254FC_RakinEmIn(void);
void func_801065E0_125520_RakinEmIn(omObjData *obj);
void func_801033B0_1222F0_RakinEmIn(omObjData *);
void func_80106164_1250A4_RakinEmIn(omObjData *);
void func_80103BB0_122AF0_RakinEmIn(omObjData *);
void func_8000C018_CC18(u16);
void func_801051D8_124118_RakinEmIn(omObjData *);
void func_80105E98_124DD8_RakinEmIn(omObjData *);
s32 func_80018F58_19B58(s32);
void func_80106920_125860_RakinEmIn(omObjData *);

void func_80102800_121740_RakinEmIn(void) {
    func_801069D8_125918_RakinEmIn();
}

void func_8010281C_12175C_RakinEmIn(u8 player) {
    D_800F9D24_FA924[gPlayers[player].port] = 0;
    D_8010163C_10223C[gPlayers[player].port] = 0;
    D_800F870C_F930C[gPlayers[player].port] = 0;
    D_800FDC94_FE894[gPlayers[player].port] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801028A0_1217E0_RakinEmIn);

f32 func_801029F0_121930_RakinEmIn(f32 x) {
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

void func_80102B40_121A80_RakinEmIn(Vec *from, Vec *to, Vec *out) {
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
    len = func_800B1820_B2420(d.x * d.x + d.z * d.z);
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f || d.z != 0.0f) {
            yaw = func_801029F0_121930_RakinEmIn(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f || d.y != 0.0f) {
            pitch = func_801029F0_121930_RakinEmIn(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = func_800B1820_B2420(d.y * d.y + len * len);
    out->x = len;
    out->y = pitch;
    out->z = yaw;
}

f32 func_80102EB4_121DF4_RakinEmIn(f32 angle, f32 delta) {
    angle += delta;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80102F0C_121E4C_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_8010302C_121F6C_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801030E4_122024_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801033B0_1222F0_RakinEmIn);

void func_801036B8_1225F8_RakinEmIn(void) {
    D_80107AC0_126A00_RakinEmIn = omAddObj(600, 0, 0, -1, func_801033B0_1222F0_RakinEmIn);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801036F4_122634_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_8010378C_1226CC_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80103BB0_122AF0_RakinEmIn);

void func_80103E04_122D44_RakinEmIn(void) {
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_80107370_1262B0_RakinEmIn = omAddObj(10, 2, 0, -1, func_80103BB0_122AF0_RakinEmIn);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80103E4C_122D8C_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80103F9C_122EDC_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_8010428C_1231CC_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80104340_123280_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801043B0_1232F0_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80104418_123358_RakinEmIn);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", D_80106FF0_125F30_RakinEmIn);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", D_80106FF8_125F38_RakinEmIn);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", D_80107000_125F40_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80104474_1233B4_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_8010468C_1235CC_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80104950_123890_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80104A6C_1239AC_RakinEmIn);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", D_80107008_125F48_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80104BCC_123B0C_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801051D8_124118_RakinEmIn);

void func_80105550_124490_RakinEmIn(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        UnkActor *actor = &D_801073B8_1262F8_RakinEmIn[i];
        omObjData *obj = omAddObj(100, 1, 3, -1, func_801051D8_124118_RakinEmIn);

        obj->work[0] = actor->unk2E = i + 5;
        actor->obj = obj;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801055F4_124534_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80105E98_124DD8_RakinEmIn);

void func_80106060_124FA0_RakinEmIn(void) {
    s16 i;

    for (i = 0; i < 20; i++) {
        UnkActor *actor = &D_80107520_126460_RakinEmIn[i];
        omObjData *obj = omAddObj(300, 1, 0, -1, func_80105E98_124DD8_RakinEmIn);

        obj->work[0] = actor->unk2E = i + 10;
        actor->obj = obj;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80106104_125044_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80106164_1250A4_RakinEmIn);

void func_80106218_125158_RakinEmIn(omObjData *obj) {
    func_800691FC_69DFC(10, 30, 160, 28);
    obj->func = func_80106164_1250A4_RakinEmIn;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80106258_125198_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801062CC_12520C_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801064C8_125408_RakinEmIn);

void func_801065BC_1254FC_RakinEmIn(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_801065E0_125520_RakinEmIn(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_801065BC_1254FC_RakinEmIn;
    }
}

void func_80106618_125558_RakinEmIn(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
        obj->func = func_801065E0_125520_RakinEmIn;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80106670_1255B0_RakinEmIn);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_80106920_125860_RakinEmIn);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", D_80107098_125FD8_RakinEmIn);

void func_801069D8_125918_RakinEmIn(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(32);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(0, 0, 0, 0);
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, 0.0f, 20.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, func_80079FF4_7ABF4);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    func_80018E30_19A30(2);
    func_80018F58_19B58(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 26.2f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(1, 26.2f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_80106920_125860_RakinEmIn);
    omAddObj(1000, 0, 0, -1, func_80106618_125558_RakinEmIn);
    func_8007273C_7333C(D_80107098_125FD8_RakinEmIn, 0);
    func_8007273C_7333C(D_80107098_125FD8_RakinEmIn, 1);
}
