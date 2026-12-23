#include "common.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/gamemes.h"
#include "game/util.h"

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

typedef struct CoconutConkWork {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ Vec unk_44;
    /* 0x50 */ Vec unk_50;
    /* 0x5C */ Vec unk_5C;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ Vec unk_78;
} CoconutConkWork;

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

typedef struct TilePlayerWork {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x44];
} TilePlayerWork; //sizeof 0x48

void func_80107168_279898_TileDriver(void);
void func_80106B7C_2792AC_TileDriver(void);
void func_80106BA0_2792D0_TileDriver(omObjData *obj);
f32 func_801073BC_279AEC_TileDriver(f32 x);
void func_8010750C_279C3C_TileDriver(Vec *from, Vec *to, Vec *out);
void func_80106984_2790B4_TileDriver(omObjData *obj);
void func_80102FB0_2756E0_TileDriver(omObjData *);
void func_801031B4_2758E4_TileDriver(void);
void func_8010339C_275ACC_TileDriver(omObjData *);
void func_80105DB0_2784E0_TileDriver(omObjData *);
void func_80107914_27A044_TileDriver(void);
void func_80106ED8_279608_TileDriver(void);
void func_80106E20_279550_TileDriver(omObjData *);
void func_8010281C_274F4C_TileDriver(omObjData *obj);
void func_80106B08_279238_TileDriver(omObjData *obj);
void func_801049A0_2770D0_TileDriver(omObjData *);

extern u16 D_8010163C_10223C[4];
extern s16 D_80107C08_27A338_TileDriver;
extern CoconutConkWork CakeFactory_DATA_END[50];
extern CogsSlotFull84 D_80108290_27A9C0_TileDriver[];
extern CogsSlotFull84 D_801080E0_27A810_TileDriver[];
extern s8 D_80107C0D_27A33D_TileDriver;
extern TilePlayerWork D_80107FC0_27A6F0_TileDriver[4];
extern omObjData *D_80107E10_27A540_TileDriver;
extern s8 D_80107C0C_27A33C_TileDriver;

void func_80102800_274F30_TileDriver(void) {
    func_80107168_279898_TileDriver();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_8010281C_274F4C_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80102F84_2756B4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80102FB0_2756E0_TileDriver);

void func_8010316C_27589C_TileDriver(void) {
    omObjData *obj = omAddObj(10, 0, 0, -1, func_80102FB0_2756E0_TileDriver);

    D_80107E10_27A540_TileDriver = obj;
    omSetStatBit(obj, 0xA0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801031B4_2758E4_TileDriver);

void func_8010323C_27596C_TileDriver(omObjData *obj) {
    obj->model[0] = func_80018A30_19630(0x470001, 0x2699);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    func_80029714_2A314(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    func_80029EDC_2AADC(obj->model[0], 16);
    obj->func = func_801031B4_2758E4_TileDriver;
}

void func_801032BC_2759EC_TileDriver(void) {
    omObjData *obj = omAddObj(400, 1, 0, -1, func_8010323C_27596C_TileDriver);

    obj->work[0] = 20;
    D_80108290_27A9C0_TileDriver[0].obj = obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80103300_275A30_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_8010339C_275ACC_TileDriver);

void func_80103444_275B74_TileDriver(void) {
    omObjData *obj = omAddObj(400, 1, 0, -1, func_8010339C_275ACC_TileDriver);

    obj->work[0] = 20;
    D_80108290_27A9C0_TileDriver[0].obj = obj;
}

void func_80103488_275BB8_TileDriver(u8 arg0) {
    D_800F9D24_FA924[gPlayers[arg0].port] = 0;
    D_8010163C_10223C[gPlayers[arg0].port] = 0;
    D_800F870C_F930C[gPlayers[arg0].port] = 0;
    D_800FDC94_FE894[gPlayers[arg0].port] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_8010350C_275C3C_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80103988_2760B8_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80103E24_276554_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801043A4_276AD4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801044C8_276BF8_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801049A0_2770D0_TileDriver);

void func_80104E08_277538_TileDriver(void) {
    TilePlayerWork *work;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        work = &D_80107FC0_27A6F0_TileDriver[i];
        obj = omAddObj(300, 10, 0, -1, func_801049A0_2770D0_TileDriver);
        obj->work[0] = i + 10;
        work->obj = obj;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80104EA8_2775D8_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801053A4_277AD4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801059B4_2780E4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80105C78_2783A8_TileDriver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", D_80107BC8_27A2F8_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80105DB0_2784E0_TileDriver);

void func_801065EC_278D1C_TileDriver(void) {
    omObjData *obj = omAddObj(300, 13, 0, -1, func_80105DB0_2784E0_TileDriver);

    obj->work[0] = 14;
    D_801080E0_27A810_TileDriver[0].obj = obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106630_278D60_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801066F8_278E28_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_801067B4_278EE4_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106844_278F74_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106984_2790B4_TileDriver);

void func_80106A74_2791A4_TileDriver(omObjData *obj) {
    func_800691FC_69DFC(0xA, 60, 160, 28);
    D_80107C08_27A338_TileDriver = 1801;
    obj->func = func_80106984_2790B4_TileDriver;
}

void func_80106AC0_2791F0_TileDriver(omObjData *obj) {
    if (func_80069538_6A138() == 0) {
        D_80107C0D_27A33D_TileDriver = 1;
        D_80107C08_27A338_TileDriver = 0;
        obj->func = func_80106A74_2791A4_TileDriver;
    }
}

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

void func_80106BD8_279308_TileDriver(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        obj->func = func_80106BA0_2792D0_TileDriver;
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106C30_279360_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106C58_279388_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106E20_279550_TileDriver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_37_TileDriver/274F30", func_80106ED8_279608_TileDriver);

void func_801070A4_2797D4_TileDriver(omObjData *obj) {
    func_80107890_279FC0_TileDriver();
    func_80107914_27A044_TileDriver();
    func_80106ED8_279608_TileDriver();
    func_8010316C_27589C_TileDriver();
    func_801043A4_276AD4_TileDriver();
    func_80104E08_277538_TileDriver();
    func_801065EC_278D1C_TileDriver();
    func_801032BC_2759EC_TileDriver();
    func_80103444_275B74_TileDriver();
    InitFadeIn(0, 16);
    obj->func = func_80106E20_279550_TileDriver;
    omAddObj(50, 0, 0, -1, func_8010281C_274F4C_TileDriver);
    D_80107C0C_27A33C_TileDriver = 0;
    omAddObj(600, 0, 0, -1, func_80106B08_279238_TileDriver);
}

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
