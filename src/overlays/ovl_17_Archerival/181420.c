#include "common.h"
#include "engine/graphics.h"
#include "types.h"

extern omObjData *D_80107C38_186858_Archerival;
extern omObjData *D_80107BF0_186810_Archerival;
extern void *D_801078F4_186514_Archerival;
extern s16 D_80108732_187352_Archerival;
extern void *D_801078F8_186518_Archerival[];
extern s16 D_80107904_186524_Archerival;
extern char *D_8010760C_18622C_Archerival[];

void func_801070A8_185CC8_Archerival(void);
void func_80103660_182280_Archerival(omObjData *);
void func_80102EEC_181B0C_Archerival(omObjData *);
void func_8010697C_18559C_Archerival(omObjData *);
void func_80106C00_185820_Archerival(omObjData *);
void func_80103458_182078_Archerival(omObjData *);
void func_80102BC0_1817E0_Archerival(Gfx **, s32, s32);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_80102BC0_1817E0_Archerival);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801030F0_181D10_Archerival);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_17_Archerival/181420", func_801070A8_185CC8_Archerival);
