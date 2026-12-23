#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"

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

typedef struct DizzyPlayerWork {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x44];
} DizzyPlayerWork; //sizeof 0x48

void func_801072F0_2749D0_DizzyDancing(void);
void func_80106F0C_2745EC_DizzyDancing(void);
void func_80106F30_274610_DizzyDancing(omObjData *obj);
void func_80103448_270B28_DizzyDancing(omObjData *);
void func_80103EF8_2715D8_DizzyDancing(omObjData *);
void func_80104AB4_272194_DizzyDancing(omObjData *);
void func_80104118_2717F8_DizzyDancing(omObjData *);
void func_80106DA4_274484_DizzyDancing(omObjData *obj);
void func_8010311C_2707FC_DizzyDancing(Gfx **);

extern u16 D_8010163C_10223C[4];
extern CogsSlotFull84 D_801079D8_2750B8_DizzyDancing[];
extern CogsSlotFull84 D_80107A20_275100_DizzyDancing[];
extern omObjData *D_80107A68_275148_DizzyDancing;
extern s16 D_80108682_275D62_DizzyDancing;
extern HuSprite_Unk84_Struct *D_80107868_274F48_DizzyDancing;
extern DizzyPlayerWork D_80107AB0_275190_DizzyDancing[4];

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))


extern const s16 D_80107848_274F28_DizzyDancing[];

void func_80107230_274910_DizzyDancing(omObjData *);
void func_80106F68_274648_DizzyDancing(omObjData *);
void func_8010449C_271B7C_DizzyDancing(omObjData *);
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);

void func_80102800_26FEE0_DizzyDancing(void) {
    func_801072F0_2749D0_DizzyDancing();
}

void func_8010281C_26FEFC_DizzyDancing(u8 arg0) {
    D_800F9D24_FA924[gPlayers[arg0].port] = 0;
    D_8010163C_10223C[gPlayers[arg0].port] = 0;
    D_800F870C_F930C[gPlayers[arg0].port] = 0;
    D_800FDC94_FE894[gPlayers[arg0].port] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_801028A0_26FF80_DizzyDancing);

f32 func_801029F0_2700D0_DizzyDancing(f32 x) {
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

void func_80102B40_270220_DizzyDancing(Vec *from, Vec *to, Vec *out) {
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
    if (ST_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f || d.z != 0.0f) {
            yaw = func_801029F0_2700D0_DizzyDancing(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f || d.y != 0.0f) {
            pitch = func_801029F0_2700D0_DizzyDancing(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = ST_WRAP360(yaw);
        pitch = ST_WRAP360(pitch + 90.0f);
    }
    if (ST_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = func_800B1820_B2420(d.y * d.y + len * len);
    out->x = len;
    out->y = pitch;
    out->z = yaw;
}

f32 func_80102EB4_270594_DizzyDancing(f32 angle, f32 add) {
    angle += add;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80102F0C_2705EC_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80102F9C_27067C_DizzyDancing);

void func_8010311C_2707FC_DizzyDancing(Gfx **gfxp) {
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
    gDPLoadTLUT_pal256(gfx++, D_80107868_274F48_DizzyDancing->unk0C);
    for (i = 0; i < 80; i += 4) {
        gDPLoadTextureTile(gfx++, D_80107868_274F48_DizzyDancing->unk08, G_IM_FMT_RGBA, G_IM_SIZ_8b, 320, 0, 0, i, 319, i + 4, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, 0, (i + 160) << 2, 320 << 2, (i + 164) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

void func_80103440_270B20_DizzyDancing(void) {
}

void func_80103448_270B28_DizzyDancing(omObjData *obj) {
    D_80108682_275D62_DizzyDancing = func_8001A2F8_1AEF8(0x460001);
    D_80107868_274F48_DizzyDancing = SprAnimGet(D_80108682_275D62_DizzyDancing);
    func_80029EDC_2AADC(func_8002838C_28F8C(0, func_8010311C_2707FC_DizzyDancing, 2), 1);
    obj->func = func_80103440_270B20_DizzyDancing;
}

void func_801034C0_270BA0_DizzyDancing(void) {
    D_801079D8_2750B8_DizzyDancing[0].obj = omAddObj(10, 0, 0, -1, func_80103448_270B28_DizzyDancing);
}

void func_801034FC_270BDC_DizzyDancing(void) {
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_80107670_274D50_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80103504_270BE4_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80103760_270E40_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_801037A8_270E88_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80103EF8_2715D8_DizzyDancing);

void func_801040D4_2717B4_DizzyDancing(void) {
    D_80107A20_275100_DizzyDancing[0].obj = omAddObj(20, 4, 0, -1, func_80103EF8_2715D8_DizzyDancing);
}

void func_80104110_2717F0_DizzyDancing(void) {
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_801076B0_274D90_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80104118_2717F8_DizzyDancing);

void func_80104284_271964_DizzyDancing(void) {
    DizzyPlayerWork *work;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        work = &D_80107AB0_275190_DizzyDancing[i];
        obj = omAddObj(30, 1, 0, -1, func_80104118_2717F8_DizzyDancing);
        obj->work[0] = i;
        work->obj = obj;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80104320_271A00_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_8010449C_271B7C_DizzyDancing);

void func_80104AB4_272194_DizzyDancing(omObjData *obj) {
    obj->model[0] = func_80018A98_19698(0x46000B, 0x6B9);
    obj->model[1] = func_80018A30_19630(1, 0xA9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    func_80029A8C_2A68C(obj->model[1]);
    func_80029AFC_2A6FC(obj->model[1]);
    func_800B1F50_B2B50(D_800FC834_FD434[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    obj->trans.y = 1000.0f;
    func_80029714_2A314(obj->model[1], 0.0f, 64.5f, 0.0f);
    func_800297E8_2A3E8(obj->model[1], 0.0f, 0.0f, 0.0f);
    func_80029EDC_2AADC(obj->model[0], 1);
    func_80029EDC_2AADC(obj->model[1], 1);
    obj->func = func_8010449C_271B7C_DizzyDancing;
}

void func_80104BCC_2722AC_DizzyDancing(void) {
    D_80107A68_275148_DizzyDancing = omAddObj(50, 2, 0, -1, func_80104AB4_272194_DizzyDancing);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80104C08_2722E8_DizzyDancing);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_80107710_274DF0_DizzyDancing);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_8010771C_274DFC_DizzyDancing);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_80107728_274E08_DizzyDancing);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_80107734_274E14_DizzyDancing);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_80107740_274E20_DizzyDancing);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_8010774C_274E2C_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80104C5C_27233C_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_8010504C_27272C_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80105A4C_27312C_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80105A74_273154_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80105AD0_2731B0_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80105AF4_2731D4_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80105D70_273450_DizzyDancing);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_801077C0_274EA0_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80105DF0_2734D0_DizzyDancing);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", D_80107814_274EF4_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80106650_273D30_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80106BEC_2742CC_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80106D44_274424_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80106DA4_274484_DizzyDancing);

void func_80106E58_274538_DizzyDancing(omObjData *obj) {
    func_800691FC_69DFC(0xA, 30, 160, 28);
    obj->func = func_80106DA4_274484_DizzyDancing;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80106E98_274578_DizzyDancing);

void func_80106F0C_2745EC_DizzyDancing(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80106F30_274610_DizzyDancing(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_80106F0C_2745EC_DizzyDancing;
    }
}

void func_80106F68_274648_DizzyDancing(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
        obj->func = func_80106F30_274610_DizzyDancing;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80106FC0_2746A0_DizzyDancing);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_36_DizzyDancing/26FEE0", func_80107230_274910_DizzyDancing);

const s16 D_80107848_274F28_DizzyDancing[] = {0x8260, 0x8261, 0x8262, 0};

void func_801072F0_2749D0_DizzyDancing(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(30);
    func_80020D20_21920(20);
    omInitObjMan(30, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(0, 0, 0, 0);
    func_80026DAC_279AC(1, 0x40, 0x40, 0x60);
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
    omAddObj(1000, 0, 0, -1, func_80107230_274910_DizzyDancing);
    omAddObj(1000, 0, 0, -1, func_80106F68_274648_DizzyDancing);
    func_8007273C_7333C(D_80107848_274F28_DizzyDancing, 0);
    func_8007273C_7333C(D_80107848_274F28_DizzyDancing, 1);
}
