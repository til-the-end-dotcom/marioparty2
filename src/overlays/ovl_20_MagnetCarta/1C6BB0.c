#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/gamemes.h"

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

void func_8010ACB4_1CF064_MagnetCarta(void);
void func_80108A10_1CCDC0_MagnetCarta(void);
void func_80108A34_1CCDE4_MagnetCarta(omObjData *obj);
f32 func_8010AEE0_1CF290_MagnetCarta(f32 x, f32 z);
f32 func_8010AF58_1CF308_MagnetCarta(f32 x);
void func_8010B0A8_1CF458_MagnetCarta(Vec *from, Vec *to, Vec *out);
void func_80102E1C_1C71CC_MagnetCarta(omObjData *);
void func_80103494_1C7844_MagnetCarta(omObjData *);
void func_80103894_1C7C44_MagnetCarta(omObjData *);
void func_80103F34_1C82E4_MagnetCarta(omObjData *);
void func_801028FC_1C6CAC_MagnetCarta(omObjData *);
void func_80103064_1C7414_MagnetCarta(omObjData *);
void func_80104490_1C8840_MagnetCarta(omObjData *obj);
void func_80104970_1C8D20_MagnetCarta(omObjData *);

extern CogsSlotFull84 D_8010D920_1D1CD0_MagnetCarta[];
extern omObjData *D_8010DBC8_1D1F78_MagnetCarta;
extern omObjData *D_8010DBB0_1D1F60_MagnetCarta;
extern omObjData *D_8010D590_1D1940_MagnetCarta;
extern omObjData *D_8010D888_1D1C38_MagnetCarta;
extern CoconutConkWork D_8010CFA0_1D1350_MagnetCarta[50];
extern s16 D_8010DBB8_1D1F68_MagnetCarta;
extern omObjData *D_8010C030_1D03E0_MagnetCarta;
void func_8010AB44_1CEEF4_MagnetCarta(omObjData *obj);
void func_80108A6C_1CCE1C_MagnetCarta(omObjData *obj);
extern HuSprite_Unk84_Struct *D_8010DBC0_1D1F70_MagnetCarta;
extern const s16 D_8010B770_1CFB20_MagnetCarta[];

void func_80102800_1C6BB0_MagnetCarta(void) {
    func_8010ACB4_1CF064_MagnetCarta();
}

void func_8010281C_1C6BCC_MagnetCarta(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        D_800F94A8_FA0A8[i] = 3037.9253f;
        D_80102770_103370[i].x = 317.74857f;
        D_80102770_103370[i].y = 0;
        D_80102770_103370[i].z = 0;
        D_801013B0_101FB0[i].x = 0.0f;
        D_801013B0_101FB0[i].y = 52.65f;
        D_801013B0_101FB0[i].z = -82.55f;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801028D0_1C6C80_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801028FC_1C6CAC_MagnetCarta);

void func_80102AB0_1C6E60_MagnetCarta(void) {
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_8010D888_1D1C38_MagnetCarta = omAddObj(10, 2, 0, -1, func_801028FC_1C6CAC_MagnetCarta);
}

void func_80102AF8_1C6EA8_MagnetCarta(Gfx **gfxp) {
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
    gDPLoadTLUT_pal256(gfx++, D_8010DBC0_1D1F70_MagnetCarta->unk0C);
    for (i = 0; i < 80; i += 4) {
        gDPLoadTextureTile(gfx++, D_8010DBC0_1D1F70_MagnetCarta->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, 0, i, 319, i + 3, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, 0, (i + 160) << 2, 320 << 2, (i + 164) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

void func_80102E14_1C71C4_MagnetCarta(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80102E1C_1C71CC_MagnetCarta);

void func_80102EA0_1C7250_MagnetCarta(void) {
    D_8010D920_1D1CD0_MagnetCarta[0].obj = omAddObj(300, 0, 0, -1, func_80102E1C_1C71CC_MagnetCarta);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80102EDC_1C728C_MagnetCarta);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", D_8010B660_1CFA10_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103064_1C7414_MagnetCarta);

void func_80103284_1C7634_MagnetCarta(void) {
    omObjData *obj = omAddObj(500, 4, 1, -1, func_80103064_1C7414_MagnetCarta);

    obj->work[0] = 30;
    D_8010CFA0_1D1350_MagnetCarta[0].obj = obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801032C8_1C7678_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103494_1C7844_MagnetCarta);

void func_801035B4_1C7964_MagnetCarta(void) {
    D_8010DBC8_1D1F78_MagnetCarta = omAddObj(600, 0, 0, -1, func_80103494_1C7844_MagnetCarta);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801035F0_1C79A0_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103760_1C7B10_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103894_1C7C44_MagnetCarta);

void func_801039B4_1C7D64_MagnetCarta(void) {
    D_8010DBB0_1D1F60_MagnetCarta = omAddObj(600, 0, 0, -1, func_80103894_1C7C44_MagnetCarta);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801039F0_1C7DA0_MagnetCarta);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", D_8010B674_1CFA24_MagnetCarta);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", D_8010B684_1CFA34_MagnetCarta);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", D_8010B694_1CFA44_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103B70_1C7F20_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80103F34_1C82E4_MagnetCarta);

void func_801041F0_1C85A0_MagnetCarta(void) {
    D_8010D590_1D1940_MagnetCarta = omAddObj(600, 2, 1, -1, func_80103F34_1C82E4_MagnetCarta);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010422C_1C85DC_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801042F4_1C86A4_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104360_1C8710_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104490_1C8840_MagnetCarta);

void func_801045F4_1C89A4_MagnetCarta(omObjData *obj) {
    func_800691FC_69DFC(0xA, 30, 160, 28);
    D_8010DBB8_1D1F68_MagnetCarta = 901;
    obj->func = func_80104490_1C8840_MagnetCarta;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104640_1C89F0_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801046C8_1C8A78_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80104970_1C8D20_MagnetCarta);

void func_80104B70_1C8F20_MagnetCarta(void) {
    omObjData *obj = omAddObj(500, 2, 1, -1, func_80104970_1C8D20_MagnetCarta);

    obj->work[0] = 4;
    D_8010C030_1D03E0_MagnetCarta = obj;
}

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

void func_80108A6C_1CCE1C_MagnetCarta(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        obj->func = func_80108A34_1CCDE4_MagnetCarta;
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80108AC4_1CCE74_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_80109464_1CD814_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_801095E4_1CD994_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010A1AC_1CE55C_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010A8F4_1CECA4_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010A91C_1CECCC_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010A9E0_1CED90_MagnetCarta);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_20_MagnetCarta/1C6BB0", func_8010AB44_1CEEF4_MagnetCarta);

const s16 D_8010B770_1CFB20_MagnetCarta[] = {0x8260, 0x8261, 0x8262, 0};

void func_8010ACB4_1CF064_MagnetCarta(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(0x46);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(0, 0x40, 0x40, 0x60);
    func_80026DAC_279AC(1, 0x40, 0x40, 0x40);
    func_80026E00_27A00(1, 0.0f, 0.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, func_80079FF4_7ABF4);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    func_80018E30_19A30(2);
    func_80018F58_19B58(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 21.176f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(1, 21.176f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_8010AB44_1CEEF4_MagnetCarta);
    omAddObj(1000, 0, 0, -1, func_80108A6C_1CCE1C_MagnetCarta);
    func_8007273C_7333C(D_8010B770_1CFB20_MagnetCarta, 0);
    func_8007273C_7333C(D_8010B770_1CFB20_MagnetCarta, 1);
}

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
