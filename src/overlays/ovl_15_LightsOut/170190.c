#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/gamemes.h"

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
    /* 0x18 */ s32 unk_18;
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

void func_8010B1C8_178B58_LightsOut(void);
f32 func_80103DFC_17178C_LightsOut(f32 x, f32 z);
s32 func_80105AF8_173488_LightsOut(void);
void func_8010ADA4_178734_LightsOut(void);
void func_8010ADC8_178758_LightsOut(omObjData *obj);
void func_80102B58_1704E8_LightsOut(omObjData *);
void func_80109F58_1778E8_LightsOut(omObjData *);
void func_8010BEA4_179834_LightsOut(omObjData *);
void func_801028FC_17028C_LightsOut(omObjData *);
void func_80102CF0_170680_LightsOut(omObjData *);
void func_8010AAAC_17843C_LightsOut(omObjData *obj);

extern CoconutConkWork D_8010D9C0_17B350_LightsOut[50];
extern CoconutConkWork D_8010D138_17AAC8_LightsOut[50];
extern CoconutConkWork D_8010D1D4_17AB64_LightsOut[50];
extern s16 D_8010CD08_17A698_LightsOut;
extern omObjData *D_8010D30C_17AC9C_LightsOut;

extern const s16 D_8010CB90_17A520_LightsOut[];

void func_8010B0CC_178A5C_LightsOut(omObjData *);
void func_8010AE00_178790_LightsOut(omObjData *);

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))
typedef union LightsOutMtx {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } part;
} LightsOutMtx;
void func_800B1FA0_B2BA0(Mtx *, f32, f32, f32);
void func_800A3F10_A4B10(Mtx *, Mtx *, Mtx *);
extern s16 D_800FFFD6_100BD6;
extern HuSprite_Unk84_Struct *D_8010CCC4_17A654_LightsOut;
extern s32 D_8010CD04_17A694_LightsOut;
extern u16 D_8010CC88_17A618_LightsOut;
extern s32 D_8010CC80_17A610_LightsOut;
extern void *D_8010CCC8_17A658_LightsOut[];

void func_80102800_170190_LightsOut(void) {
    func_8010B1C8_178B58_LightsOut();
}

void func_8010281C_1701AC_LightsOut(Gfx **gfxp) {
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
    gDPLoadTLUT_pal16(gfx++, 0, D_8010CCC4_17A654_LightsOut->unk0C);
    for (i = 0; i < 112; i += 8) {
        gDPLoadTextureTile_4b(gfx++, D_8010CCC4_17A654_LightsOut->unk08, G_IM_FMT_CI, 288, 0, 0, i, 287, i + 7, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 288 << 2, 8 << 2);
        gSPTextureRectangle(gfx++, 17 << 2, (i + 120) << 2, 305 << 2, (i + 128) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

void func_80102B50_1704E0_LightsOut(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102B58_1704E8_LightsOut);

void func_80102BDC_17056C_LightsOut(void) {
    D_8010D9C0_17B350_LightsOut[0].obj = omAddObj(400, 0, 0, -1, func_80102B58_1704E8_LightsOut);
}

void func_80102C18_1705A8_LightsOut(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        D_800F94A8_FA0A8[i] = 2120.0f;
        D_80102770_103370[i].x = 333.55f;
        D_80102770_103370[i].y = 0.0f;
        D_80102770_103370[i].z = 0.0f;
        D_801013B0_101FB0[i].x = 0.0f;
        D_801013B0_101FB0[i].y = 57.5f;
        D_801013B0_101FB0[i].z = -105.0f;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102CC4_170654_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102CF0_170680_LightsOut);

void func_80102EB8_170848_LightsOut(void) {
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_8010D30C_17AC9C_LightsOut = omAddObj(10, 2, 0, -1, func_80102CF0_170680_LightsOut);
}

void func_80102F00_170890_LightsOut(HuMtx4F mtx, f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    *out++ = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    *out = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102F9C_17092C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103114_170AA4_LightsOut);

void func_8010335C_170CEC_LightsOut(Gfx **gfxp) {
    Gfx *gfx;
    s32 i;
    s16 alpha;

    if (D_8010CD04_17A694_LightsOut != 0) {
        alpha = (D_8010CC88_17A618_LightsOut < 256) ? D_8010CC88_17A618_LightsOut : 255;
        gfx = *gfxp;
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gSPClearGeometryMode(gfx++, 0x3F0604);
        gSPSetGeometryMode(gfx++, 0x200404);
        gDPSetTexturePersp(gfx++, G_TP_NONE);
        gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, alpha);
        gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetCombine(gfx++, 0x119623, 0xFF2FFFFF);
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        for (i = 0; i < 240; i += 10) {
            gDPLoadTextureTile_4b(gfx++, D_8010CCC8_17A658_LightsOut[D_8010CC80_17A610_LightsOut], G_IM_FMT_I, 320, 240, 0, i, 319, i + 9, 0,
                                  G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                                  G_TX_NOLOD, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 10 << 2);
            gSPTextureRectangle(gfx++, 0, i << 2, 320 << 2, (i + 10) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
        *gfxp = gfx;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103620_170FB0_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103648_170FD8_LightsOut);

void func_80103670_171000_LightsOut(void) {
}

f32 func_80103678_171008_LightsOut(f32 x) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801037C8_171158_LightsOut);

void func_80103968_1712F8_LightsOut(Vec *from, Vec *to, Vec *out) {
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
            yaw = func_80103678_171008_LightsOut(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = func_80103678_171008_LightsOut(d.y / len) * 57.29577951308232;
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103CA8_171638_LightsOut);

f32 func_80103DFC_17178C_LightsOut(f32 x, f32 z) {
    f32 angle = func_800B75A8_B81A8(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103E74_171804_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80104228_171BB8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801045DC_171F6C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80104990_172320_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80104D48_1726D8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80104EEC_17287C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801050E8_172A78_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105340_172CD0_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105438_172DC8_LightsOut);

s32 func_80105AF8_173488_LightsOut(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105B00_173490_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105B78_173508_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105BF0_173580_LightsOut);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", D_8010CAF8_17A488_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105C14_1735A4_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801062A8_173C38_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801063E8_173D78_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80106BCC_17455C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801073B0_174D40_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80107BB4_175544_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801083A4_175D34_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80108530_175EC0_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010875C_1760EC_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801094B8_176E48_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801099F0_177380_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80109B28_1774B8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80109C30_1775C0_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80109F58_1778E8_LightsOut);

void func_8010A090_177A20_LightsOut(void) {
    D_8010D138_17AAC8_LightsOut[0].obj = omAddObj(200, 1, 0, -1, func_80109F58_1778E8_LightsOut);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A0CC_177A5C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A4C0_177E50_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A5D0_177F60_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A680_178010_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A6C4_178054_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A980_178310_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010AAAC_17843C_LightsOut);

void func_8010ACD0_178660_LightsOut(omObjData *obj) {
    func_800691FC_69DFC(0xA, 30, 160, 28);
    D_8010CD08_17A698_LightsOut = 901;
    obj->func = func_8010AAAC_17843C_LightsOut;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010AD1C_1786AC_LightsOut);

void func_8010ADA4_178734_LightsOut(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_8010ADC8_178758_LightsOut(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_8010ADA4_178734_LightsOut;
    }
}

void func_8010AE00_178790_LightsOut(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        obj->func = func_8010ADC8_178758_LightsOut;
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010AE58_1787E8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010B04C_1789DC_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010B0CC_178A5C_LightsOut);

const s16 D_8010CB90_17A520_LightsOut[] = {0x8260, 0x8261, 0x8262, 0};

void func_8010B1C8_178B58_LightsOut(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(32);
    omInitObjMan(50, 0);
    func_80079128_79D28();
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
    omAddObj(1000, 0, 0, -1, func_8010B0CC_178A5C_LightsOut);
    omAddObj(1000, 0, 0, -1, func_8010AE00_178790_LightsOut);
    func_8007273C_7333C(D_8010CB90_17A520_LightsOut, 0);
    func_8007273C_7333C(D_8010CB90_17A520_LightsOut, 1);
}

void func_8010B3B8_178D48_LightsOut(s16 index, f32 x, f32 y, f32 z, f32 *pos) {
    HuCamera *camera = &D_800C9B80_CA780[index];
    Mtx *lookAt = &camera->mtxs[D_800FFFD6_100BD6].lookAtMtx;
    LightsOutMtx mtx;
    f32 viewX;
    f32 viewY;
    f32 viewZ;
    f32 depth;
    Mtx *m = &mtx.m;
    s16 screen;

    func_800B1FA0_B2BA0(m, x, y, z);
    func_800A3F10_A4B10(m, lookAt, m);
    viewX = (s32)((mtx.part.i[3][0] << 16) | mtx.part.f[3][0]) >> 16;
    viewY = (s32)((mtx.part.i[3][1] << 16) | mtx.part.f[3][1]) >> 16;
    viewZ = (s32)((mtx.part.i[3][2] << 16) | mtx.part.f[3][2]) >> 16;
    depth = fabs(viewZ * func_800B80D0_B8CD0(D_800C9B80_CA780[index].fov / 2.0) / func_800B7890_B8490(D_800C9B80_CA780[index].fov / 2.0));
    if (depth != 0.0) {
        screen = D_800FFFD6_100BD6;
        pos[0] = (s16)(camera->viewports[screen].vp.vscale[0] / 4.0 * viewX / depth / 1.33333337306976318) + camera->viewports[screen].vp.vtrans[0] / 4.0;
        pos[1] = (s16)(camera->viewports[screen].vp.vscale[1] / 4.0 * -viewY / depth) + camera->viewports[screen].vp.vtrans[1] / 4.0;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010B648_178FD8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010BDE8_179778_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010BEA4_179834_LightsOut);

void func_8010C070_179A00_LightsOut(void) {
    D_8010D1D4_17AB64_LightsOut[0].obj = omAddObj(500, 0, 0, -1, func_8010BEA4_179834_LightsOut);
}
