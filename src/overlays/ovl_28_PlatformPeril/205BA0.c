#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"

extern omObjData *D_800F9CE0_FA8E0[];
extern u16 D_800FA606_FB206;
extern s8 D_800BF795_C0395;
extern const s16 D_80109378_20C718_PlatformPeril[];
extern const s16 D_80109384_20C724_PlatformPeril[];
extern const s16 D_80109394_20C734_PlatformPeril[];
extern s16 D_80109126_20C4C6_PlatformPeril;
extern s16 D_80109128_20C4C8_PlatformPeril;

void func_80107EEC_20B28C_PlatformPeril(void);
void func_8010762C_20A9CC_PlatformPeril(void);
void func_80107650_20A9F0_PlatformPeril(omObjData *obj);
void func_80107688_20AA28_PlatformPeril(omObjData *obj);
void func_80102DC8_206168_PlatformPeril(omObjData *);
void func_80104BE4_207F84_PlatformPeril(void);
void func_801059E0_208D80_PlatformPeril(void);
void func_80106314_2096B4_PlatformPeril(void);
void func_80106FEC_20A38C_PlatformPeril(void);
void func_8010707C_20A41C_PlatformPeril(omObjData *);
void func_80106040_2093E0_PlatformPeril(omObjData *);
void func_8000C460_D060(void);
void func_80106CBC_20A05C_PlatformPeril(omObjData *);
s32 func_80018F58_19B58(s32);
void func_80107DA0_20B140_PlatformPeril(void);

void func_80102800_205BA0_PlatformPeril(void) {
    func_80107EEC_20B28C_PlatformPeril();
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_801091E0_20C580_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_801091F4_20C594_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109208_20C5A8_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_8010921C_20C5BC_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109230_20C5D0_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_8010281C_205BBC_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80102970_205D10_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80102CC8_206068_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109244_20C5E4_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109258_20C5F8_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109264_20C604_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109270_20C610_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109284_20C624_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80102DC8_206168_PlatformPeril);

void func_80102FE4_206384_PlatformPeril(void) {
    omAddObj(100, 0, 0, -1, func_80102DC8_206168_PlatformPeril);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80103018_2063B8_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801032D8_206678_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801037F0_206B90_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80103B7C_206F1C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80103D00_2070A0_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80103DDC_20717C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80103EF8_207298_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80104070_207410_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801041EC_20758C_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_801092D0_20C670_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801043DC_20777C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801045A4_207944_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80104734_207AD4_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801048C4_207C64_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80104A54_207DF4_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80104BE4_207F84_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80105088_208428_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80105204_2085A4_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80105434_2087D4_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80105660_208A00_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_8010571C_208ABC_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_8010587C_208C1C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801059E0_208D80_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80105A70_208E10_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80105D74_209114_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80106040_2093E0_PlatformPeril);

void func_80106314_2096B4_PlatformPeril(void) {
    u8 i;

    for (i = 0; i < 8; i++) {
        D_800F9CE0_FA8E0[D_800FA606_FB206++] = omAddObj(400, 5, 5, -1, func_80106040_2093E0_PlatformPeril);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801063A0_209740_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801064C4_209864_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801068B4_209C54_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801069BC_209D5C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80106B24_209EC4_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109318_20C6B8_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80106CBC_20A05C_PlatformPeril);

void func_80106FEC_20A38C_PlatformPeril(void) {
    u8 i;

    func_8000C460_D060();
    func_8000C578_D178(0);
    D_800BF795_C0395 = 0;
    for (i = 0; i < 4; i++) {
        D_800FFFD8_100BD8[i] = omAddObj(500, 10, 60, -1, func_80106CBC_20A05C_PlatformPeril);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_8010707C_20A41C_PlatformPeril);

void func_801075D0_20A970_PlatformPeril(omObjData *obj) {
    func_80102FE4_206384_PlatformPeril();
    func_80104BE4_207F84_PlatformPeril();
    func_801059E0_208D80_PlatformPeril();
    func_80106314_2096B4_PlatformPeril();
    func_80106FEC_20A38C_PlatformPeril();
    InitFadeIn(0, 16);
    obj->func = func_8010707C_20A41C_PlatformPeril;
}

void func_8010762C_20A9CC_PlatformPeril(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80107650_20A9F0_PlatformPeril(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = (void *)func_8010762C_20A9CC_PlatformPeril;
    }
}

void func_80107688_20AA28_PlatformPeril(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        obj->func = func_80107650_20A9F0_PlatformPeril;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_801076D0_20AA70_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80107844_20ABE4_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_8010796C_20AD0C_PlatformPeril);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", func_80107DA0_20B140_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109378_20C718_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109384_20C724_PlatformPeril);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_28_PlatformPeril/205BA0", D_80109394_20C734_PlatformPeril);

void func_80107EEC_20B28C_PlatformPeril(void) {
    omObjData *obj;
    u8 i = 0;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(32);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(0, 64, 64, 64);
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, 0.0f, 100.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, func_80079FF4_7ABF4);
    obj->work[0] = 1;
    omSetStatBit(obj, 0xA0);
    func_80018E30_19A30(1);
    func_80018F58_19B58(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 26.2f, 80.0f, 8000.0f);
    if (_CheckFlag(12) != 0) {
        D_80109126_20C4C6_PlatformPeril = 1;
        for (; i < 4; i++) {
            if (!(gPlayers[i].flags & 1)) {
                D_80109128_20C4C8_PlatformPeril = i;
            }
        }
    }
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    func_80107DA0_20B140_PlatformPeril();
    omAddObj(1000, 0, 0, -1, func_801075D0_20A970_PlatformPeril);
    omAddObj(1000, 0, 0, -1, func_80107688_20AA28_PlatformPeril);
    func_8007273C_7333C(D_80109378_20C718_PlatformPeril, 1);
    func_8007273C_7333C(D_80109384_20C724_PlatformPeril, 1);
    func_8007273C_7333C(D_80109394_20C734_PlatformPeril, 1);
}
