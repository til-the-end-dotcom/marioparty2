#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/gamemes.h"
#include "game/mgactor.h"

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

void func_80107CCC_120DDC_BumperBalloonCars(void);
void func_80106C90_11FDA0_BumperBalloonCars(void);
void func_80106CB4_11FDC4_BumperBalloonCars(omObjData *obj);
f32 func_80107F34_121044_BumperBalloonCars(f32 x);
void func_80108084_121194_BumperBalloonCars(Vec *from, Vec *to, Vec *out);
f32 func_80107EBC_120FCC_BumperBalloonCars(f32 x, f32 z);
void func_80102E30_11BF40_BumperBalloonCars(omObjData *);
void func_80103024_11C134_BumperBalloonCars(omObjData *);
void func_801036AC_11C7BC_BumperBalloonCars(omObjData *);
void func_80103F6C_11D07C_BumperBalloonCars(omObjData *);
void func_801028FC_11BA0C_BumperBalloonCars(omObjData *);
void func_80103BDC_11CCEC_BumperBalloonCars(omObjData *obj);

extern CogsSlotFull84 D_80108FC8_1220D8_BumperBalloonCars[];
extern omObjData *D_8010A59C_1236AC_BumperBalloonCars;
extern omObjData *D_801089D8_121AE8_BumperBalloonCars;
extern omObjData *D_8010A598_1236A8_BumperBalloonCars;
extern omObjData *D_80108CD0_121DE0_BumperBalloonCars;
extern s16 D_80108652_121762_BumperBalloonCars;

extern const s16 D_801085F0_121700_BumperBalloonCars[];

void func_80107BB8_120CC8_BumperBalloonCars(omObjData *);
void func_80106CEC_11FDFC_BumperBalloonCars(omObjData *);
extern HuSprite_Unk84_Struct *D_801086C4_1217D4_BumperBalloonCars;
extern UnkActorCar D_801086E0_1217F0_BumperBalloonCars[];
extern s16 D_80108658_121768_BumperBalloonCars[];

void func_80102800_11B910_BumperBalloonCars(void) {
    func_80107CCC_120DDC_BumperBalloonCars();
}

void func_8010281C_11B92C_BumperBalloonCars(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        D_800F94A8_FA0A8[i] = 2300.0f;
        D_80102770_103370[i].x = 325.06723f;
        D_80102770_103370[i].y = 0;
        D_80102770_103370[i].z = 0;
        D_801013B0_101FB0[i].x = 0.0f;
        D_801013B0_101FB0[i].y = 76.375f;
        D_801013B0_101FB0[i].z = 62.166f;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801028D0_11B9E0_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801028FC_11BA0C_BumperBalloonCars);

void func_80102AB4_11BBC4_BumperBalloonCars(void) {
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_80108CD0_121DE0_BumperBalloonCars = omAddObj(10, 2, 0, -1, func_801028FC_11BA0C_BumperBalloonCars);
}

void func_80102AFC_11BC0C_BumperBalloonCars(Gfx **gfxp) {
    Gfx *gfx = *gfxp;
    s32 i;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, 0x200404);
    gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, 0x553048, 0);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal16(gfx++, 0, D_801086C4_1217D4_BumperBalloonCars->unk0C);
    for (i = 0; i < 72; i += 8) {
        gDPLoadTextureTile_4b(gfx++, D_801086C4_1217D4_BumperBalloonCars->unk08, G_IM_FMT_CI, 320, 0, 0, i, 319, i + 7, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 8 << 2);
        gSPTextureRectangle(gfx++, 0, (i + 168) << 2, 320 << 2, (i + 176) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

void func_80102E28_11BF38_BumperBalloonCars(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80102E30_11BF40_BumperBalloonCars);

void func_80102EB4_11BFC4_BumperBalloonCars(void) {
    D_80108FC8_1220D8_BumperBalloonCars[0].obj = omAddObj(400, 0, 0, -1, func_80102E30_11BF40_BumperBalloonCars);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80102EF0_11C000_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103024_11C134_BumperBalloonCars);

void func_80103144_11C254_BumperBalloonCars(void) {
    D_8010A59C_1236AC_BumperBalloonCars = omAddObj(600, 0, 0, -1, func_80103024_11C134_BumperBalloonCars);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103180_11C290_BumperBalloonCars);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", D_80108570_121680_BumperBalloonCars);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", D_80108580_121690_BumperBalloonCars);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", D_80108590_1216A0_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103300_11C410_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801036AC_11C7BC_BumperBalloonCars);

void func_80103968_11CA78_BumperBalloonCars(void) {
    D_801089D8_121AE8_BumperBalloonCars = omAddObj(600, 2, 1, -1, func_801036AC_11C7BC_BumperBalloonCars);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801039A4_11CAB4_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103A10_11CB20_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103AC8_11CBD8_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103BDC_11CCEC_BumperBalloonCars);

void func_80103D64_11CE74_BumperBalloonCars(omObjData *obj) {
    func_800691FC_69DFC(0xA, 30, 160, 28);
    D_80108652_121762_BumperBalloonCars = 901;
    obj->func = func_80103BDC_11CCEC_BumperBalloonCars;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103DB0_11CEC0_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103E38_11CF48_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80103F6C_11D07C_BumperBalloonCars);

void func_8010408C_11D19C_BumperBalloonCars(void) {
    D_8010A598_1236A8_BumperBalloonCars = omAddObj(600, 0, 0, -1, func_80103F6C_11D07C_BumperBalloonCars);
}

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

void func_80106CEC_11FDFC_BumperBalloonCars(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        obj->func = func_80106CB4_11FDC4_BumperBalloonCars;
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80106D44_11FE54_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80106F9C_1200AC_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801070EC_1201FC_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_8010765C_12076C_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801079A8_120AB8_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_801079D0_120AE0_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80107A74_120B84_BumperBalloonCars);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_09_BumperBalloonCars/11B910", func_80107BB8_120CC8_BumperBalloonCars);

const s16 D_801085F0_121700_BumperBalloonCars[] = {0x8260, 0x8261, 0x8262, 0};

void func_80107CCC_120DDC_BumperBalloonCars(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(70);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    obj = omAddObj(0x7FDA, 0, 0, -1, func_80079FF4_7ABF4);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    func_80018E30_19A30(2);
    func_80018F58_19B58(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 22.386f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(1, 22.386f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_80107BB8_120CC8_BumperBalloonCars);
    omAddObj(1000, 0, 0, -1, func_80106CEC_11FDFC_BumperBalloonCars);
    func_8007273C_7333C(D_801085F0_121700_BumperBalloonCars, 0);
    func_8007273C_7333C(D_801085F0_121700_BumperBalloonCars, 1);
}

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

void func_80108400_121510_BumperBalloonCars(void) {
    UnkActorCar *actor = D_801086E0_1217F0_BumperBalloonCars;
    u32 i;
    u32 j;
    u32 k;

    for (i = 0; i < 50; i++, actor++) {
        actor->obj = NULL;
        actor->unk04 = 0;
        actor->unk08 = 0.0f;
        actor->unk0C = 0.0f;
        actor->unk10 = 0.0f;
        actor->unk14 = 0.0f;
        actor->unk18 = 0.0f;
        actor->unk1C = 0.0f;
        actor->unk70[0] = 0;
        actor->unk70[1] = 0;
        actor->unk70[2] = 0;
        actor->unk70[3] = 0;
        actor->unk70[4] = 0;
        actor->unk70[5] = 0;
        actor->unk70[6] = 0;
        actor->unk7E = 0;
        actor->unk80[0] = 0;
        actor->unk80[1] = 0;
        actor->unk80[2] = 0;
        actor->unk80[3] = 0;
        actor->unk88[0] = 0;
        actor->unk88[1] = 0;
        actor->unk88[2] = 0;
        actor->unk88[3] = 0;
        actor->unk2C = 0;
        for (j = 0; j < 2; j++) {
            actor->unk20[j] = 0;
            actor->unk24[j] = 0;
        }
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 4; k++) {
                actor->unk30[j][k] = 0.0f;
            }
        }
    }
}

void func_801084F4_121604_BumperBalloonCars(void) {
    s16 *anim = D_80108658_121768_BumperBalloonCars;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
