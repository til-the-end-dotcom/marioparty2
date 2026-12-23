#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"

#define IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))
extern HuSprite_Unk84_Struct *D_801078F4_186514_Archerival;

extern omObjData *D_80107C38_186858_Archerival;
extern omObjData *D_80107BF0_186810_Archerival;
extern HuSprite_Unk84_Struct *D_801078F4_186514_Archerival;
extern s16 D_80108732_187352_Archerival;
extern void *D_801078F8_186518_Archerival[];
extern s16 D_80107904_186524_Archerival;
extern char *D_8010760C_18622C_Archerival[];
extern u16 D_800FA606_FB206;
extern const s16 D_80107860_186480_Archerival[];

void func_801070A8_185CC8_Archerival(void);
void func_80103660_182280_Archerival(omObjData *);
void func_80102EEC_181B0C_Archerival(omObjData *);
void func_8010697C_18559C_Archerival(omObjData *);
void func_80106C00_185820_Archerival(omObjData *);
void func_80103458_182078_Archerival(omObjData *);
void func_80102BC0_1817E0_Archerival(Gfx **, s32, s32);
s32 func_80018F58_19B58(s32);
void func_80106FCC_185BEC_Archerival(omObjData *);

void func_80102800_181420_Archerival(void) {
    func_801070A8_185CC8_Archerival();
}

void func_8010281C_18143C_Archerival(u8 player) {
    D_800F9D24_FA924[gPlayers[player].port] = 0;
    D_8010163C_10223C[gPlayers[player].port] = 0;
    D_800F870C_F930C[gPlayers[player].port] = 0;
    D_800FDC94_FE894[gPlayers[player].port] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801028A0_1814C0_Archerival);

void func_801029B8_1815D8_Archerival(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801029C0_1815E0_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80102B78_181798_Archerival);

void func_80102BC0_1817E0_Archerival(Gfx **gfxp, s32 arg1, s32 arg2) {
    Gfx *gfx = *gfxp;
    s32 i;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
    gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, 0x553048, 0);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, D_801078F4_186514_Archerival->unk0C);
    for (i = 0; i < 40; i += 8) {
        gDPLoadTextureTile(gfx++, D_801078F4_186514_Archerival->unk08, G_IM_FMT_RGBA, G_IM_SIZ_8b, 192, 0, 0, i, 191, i + 7, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 192 << 2, 8 << 2);
        gSPTextureRectangle(gfx++, 64 << 2, (i + 114) << 2, 256 << 2, (i + 122) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

void func_80102EE4_181B04_Archerival(void) {
}

void func_80102EEC_181B0C_Archerival(omObjData *obj) {
    D_80108732_187352_Archerival = func_8001A2F8_1AEF8(0x27000D);
    D_801078F4_186514_Archerival = SprAnimGet(D_80108732_187352_Archerival);
    func_80029EDC_2AADC(func_8002838C_28F8C(0, func_80102BC0_1817E0_Archerival, 2), 1);
    obj->func = func_80102EE4_181B04_Archerival;
}

void func_80102F64_181B84_Archerival(void) {
    D_80107BF0_186810_Archerival = omAddObj(10, 0, 0, -1, func_80102EEC_181B0C_Archerival);
}

f32 func_80102FA0_181BC0_Archerival(f32 x) {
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

void func_801030F0_181D10_Archerival(Vec *from, Vec *to, Vec *out) {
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
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = func_80102FA0_181BC0_Archerival(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = func_80102FA0_181BC0_Archerival(d.y / len) * 57.29577951308232;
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103458_182078_Archerival);

void func_80103660_182280_Archerival(omObjData *obj) {
    obj->model[0] = func_80018A98_19698(0x27000A, 0x2B9);
    func_800298A4_2A4A4(obj->model[0], 4, 4);
    func_80029EDC_2AADC(obj->model[0], 2);
    obj->func = func_80103458_182078_Archerival;
}

void func_801036C8_1822E8_Archerival(void) {
    D_80107C38_186858_Archerival = omAddObj(200, 1, 0, -1, func_80103660_182280_Archerival);
}

void func_80103704_182324_Archerival(omObjData *obj, u8 anim) {
    s8 character = gPlayers[obj->work[0]].character;

    func_8003E888_3F488(D_80107904_186524_Archerival);
    D_80107904_186524_Archerival = func_8003D8F0_3E4F0(D_800FC834_FD434[obj->model[0]].hmf, D_801078F8_186518_Archerival[anim], 0, D_8010760C_18622C_Archerival[character]);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801037C4_1823E4_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801038B4_1824D4_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103C1C_18283C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103CF0_182910_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80103D7C_18299C_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107660_186280_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107674_186294_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107688_1862A8_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_8010769C_1862BC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076B0_1862D0_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076C4_1862E4_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076DC_1862FC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076F0_186310_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_8010770C_18632C_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107720_186340_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107734_186354_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107744_186364_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107754_186374_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107760_186380_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_8010776C_18638C_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107778_186398_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107784_1863A4_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107790_1863B0_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801040B0_182CD0_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801077B8_1863D8_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", jtbl_801077D0_1863F0_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80104AEC_18370C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010506C_183C8C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105180_183DA0_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801077E8_186408_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010520C_183E2C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010549C_1840BC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801077F0_186410_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105878_184498_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105C84_1848A4_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105DD0_1849F0_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801077F8_186418_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80105E38_184A58_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106064_184C84_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010618C_184DAC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107828_186448_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801061F4_184E14_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801063FC_18501C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801064BC_1850DC_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801066C0_1852E0_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010687C_18549C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010691C_18553C_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_8010697C_18559C_Archerival);

void func_80106A30_185650_Archerival(omObjData *obj) {
    func_800691FC_69DFC(10, 30, 160, 28);
    obj->func = func_8010697C_18559C_Archerival;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106A70_185690_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106AE4_185704_Archerival);

void func_80106BDC_1857FC_Archerival(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80106C00_185820_Archerival(omObjData *obj) {
    s16 i;

    if (func_8008F618_90218() == 0) {
        for (i = 0; i < 3; i++) {
            DataClose(D_801078F8_186518_Archerival[i]);
        }
        obj->func = func_80106BDC_1857FC_Archerival;
    }
}

void func_80106C80_1858A0_Archerival(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
        obj->func = func_80106C00_185820_Archerival;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106CD8_1858F8_Archerival);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80106FCC_185BEC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107860_186480_Archerival);

void func_801070A8_185CC8_Archerival(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(32);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(0, 64, 64, 64);
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, 0.0f, 100.0f, 100.0f);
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
    omAddObj(1000, 0, 0, -1, func_80106FCC_185BEC_Archerival);
    omAddObj(1000, 0, 0, -1, func_80106C80_1858A0_Archerival);
    func_8007273C_7333C(D_80107860_186480_Archerival, 0);
    func_8007273C_7333C(D_80107860_186480_Archerival, 1);
}
