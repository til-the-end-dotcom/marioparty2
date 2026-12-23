#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"

extern u16 D_8010163C_10223C[4];
void func_80102B2C_E3D6C_RollOutTheBarrels(omObjData *);
void func_80103094_E42D4_RollOutTheBarrels(void);
void *func_80111448_F2688_RollOutTheBarrels(s32 size);
s32 func_8010FC44_F0E84_RollOutTheBarrels(HuSprite_Unk84_Struct *anim, HmfData *hmf, f32 scale, u16 x, u16 y);
extern Gfx D_801123D0_F3610_RollOutTheBarrels[];
extern s16 D_800FA1AA_FADAA;
extern u8 D_800FDBE0_FE7E0;
s32 func_80027FA4_28BA4(s32, void *, s32);
extern s16 D_80112D78_F3FB8_RollOutTheBarrels;
extern s16 D_80112D7A_F3FBA_RollOutTheBarrels;
extern u8 D_80112D7C_F3FBC_RollOutTheBarrels;
extern s32 D_80112D80_F3FC0_RollOutTheBarrels;
extern s32 D_80112D8C_F3FCC_RollOutTheBarrels;
extern s32 D_80112D90_F3FD0_RollOutTheBarrels;
extern s32 D_80112D94_F3FD4_RollOutTheBarrels;
extern s32 D_80112D98_F3FD8_RollOutTheBarrels;
extern s32 D_80112D9C_F3FDC_RollOutTheBarrels;
extern s32 D_80112DA0_F3FE0_RollOutTheBarrels;
extern s32 D_80112DA4_F3FE4_RollOutTheBarrels;
extern s16 D_80112DBE_F3FFE_RollOutTheBarrels;
extern s32 D_80112DD0_F4010_RollOutTheBarrels;
extern s32 D_80112E28_F4068_RollOutTheBarrels;
extern void *D_80112D60_F3FA0_RollOutTheBarrels;
extern void *D_80112D64_F3FA4_RollOutTheBarrels;
extern void *D_80112D68_F3FA8_RollOutTheBarrels;
extern void *D_80112D6C_F3FAC_RollOutTheBarrels;
extern void *D_80112D70_F3FB0_RollOutTheBarrels;
extern void *D_80112D84_F3FC4_RollOutTheBarrels;
extern void *D_80112D74_F3FB4_RollOutTheBarrels;
extern void *D_80112D88_F3FC8_RollOutTheBarrels;
extern omObjData *D_80112D38_F3F78_RollOutTheBarrels;
extern const s16 D_80112440_F3680_RollOutTheBarrels[];
extern const s16 D_8011244C_F368C_RollOutTheBarrels[];
extern const s16 D_8011245C_F369C_RollOutTheBarrels[];

const s16 D_80112440_F3680_RollOutTheBarrels[] = {0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0};

const s16 D_8011244C_F368C_RollOutTheBarrels[] = {0x8265, 0x8268, 0x826D, 0x8268, 0x8272, 0x8267, 0};

const s16 D_8011245C_F369C_RollOutTheBarrels[] = {0x8268, 0x8273, 0x8264, 0x826C, 0x8266, 0x8264, 0x8273, 0x8149, 0x8148, 0};

extern LogJamCamSave D_80112DD8_F4018_RollOutTheBarrels[];
extern s32 D_80112E20_F4060_RollOutTheBarrels;
extern s32 D_80112E24_F4064_RollOutTheBarrels;

void func_80103DF4_E5034_RollOutTheBarrels(s32);
void func_80103FE0_E5220_RollOutTheBarrels(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time);
s32 func_8010DCCC_EEF0C_RollOutTheBarrels(s32 arg0);
f32 func_80111F28_F3168_RollOutTheBarrels(f32 x, f32 z);
f32 func_80111FA0_F31E0_RollOutTheBarrels(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void func_80112000_F3240_RollOutTheBarrels(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out);

f64 func_800B0D98_B1998(f64, f64);
f32 func_80111678_F28B8_RollOutTheBarrels(f32, f32, f32);
typedef union RockinRacewayColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} RockinRacewayColor;
extern s32 D_80112158_F3398_RollOutTheBarrels;
void func_80102FB8_E41F8_RollOutTheBarrels(void);
extern s32 D_8011215C_F339C_RollOutTheBarrels;
extern s32 D_80112160_F33A0_RollOutTheBarrels;
extern s32 D_80112164_F33A4_RollOutTheBarrels;
extern s32 D_800F8FD0_F9BD0;
extern s32 D_800F8420_F9020;
void func_80102BB0_E3DF0_RollOutTheBarrels(omObjData *);
void func_801041D0_E5410_RollOutTheBarrels(void);
void func_801060B8_E72F8_RollOutTheBarrels(void);
void func_80105A70_E6CB0_RollOutTheBarrels(void);
void func_80106DE4_E8024_RollOutTheBarrels(void);
void func_80108D00_E9F40_RollOutTheBarrels(void);
void func_8010DD10_EEF50_RollOutTheBarrels(void);
void func_8010E260_EF4A0_RollOutTheBarrels(void);
void func_801039F0_E4C30_RollOutTheBarrels(void);
void func_80105AD8_E6D18_RollOutTheBarrels(omObjData *);

extern omObjData *D_80112D3C_F3F7C_RollOutTheBarrels;
extern s16 D_80112DBC_F3FFC_RollOutTheBarrels;

void func_8002CA48_2D648(s32, s32, s32);
typedef struct RrSave30 {
    s32 attr;
    f32 unk4;
    f32 unk8;
    Vec pos;
    Vec rot;
    Vec scale;
} RrSave30;
extern omObjData *D_80112D48_F3F88_RollOutTheBarrels;
void func_8010E390_EF5D0_RollOutTheBarrels(omObjData *obj);

void func_80102800_E3A40_RollOutTheBarrels(void) {
    s16 camIndex;

    func_8002D4D0_2E0D0(50);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80020D20_21920(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, func_80079E60_7AA60), 0xA0);
    func_80026DAC_279AC(0, 0xFF, 0xFF, 0xFF);
    func_80026DAC_279AC(1, 0xFF, 0xFF, 0xFF);
    func_80026E00_27A00(1, -56.0f, 50.0f, 56.0f);
    func_80018E30_19A30(1);
    camIndex = func_80018E78_19A78();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 30.0f, 80.0f, 5000.0f);
    func_80103094_E42D4_RollOutTheBarrels();
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    D_800FA606_FB206 = 0;
    D_80112D78_F3FB8_RollOutTheBarrels = 0;
    D_80112D7A_F3FBA_RollOutTheBarrels = 329;
    D_80112D7C_F3FBC_RollOutTheBarrels = 0;
    D_80112D80_F3FC0_RollOutTheBarrels = -1;
    D_80112D8C_F3FCC_RollOutTheBarrels = -1;
    D_80112D90_F3FD0_RollOutTheBarrels = -1;
    D_80112D94_F3FD4_RollOutTheBarrels = -1;
    D_80112D98_F3FD8_RollOutTheBarrels = 0;
    D_80112D9C_F3FDC_RollOutTheBarrels = 30;
    D_80112DA0_F3FE0_RollOutTheBarrels = 0;
    D_80112DA4_F3FE4_RollOutTheBarrels = 0;
    D_80112DBC_F3FFC_RollOutTheBarrels = 0;
    D_80112DBE_F3FFE_RollOutTheBarrels = 0;
    D_80112DD0_F4010_RollOutTheBarrels = -1;
    D_80112E28_F4068_RollOutTheBarrels = 0;
    D_80112D60_F3FA0_RollOutTheBarrels = func_80111448_F2688_RollOutTheBarrels(0x38);
    D_80112D64_F3FA4_RollOutTheBarrels = func_80111448_F2688_RollOutTheBarrels(0x150);
    D_80112D68_F3FA8_RollOutTheBarrels = func_80111448_F2688_RollOutTheBarrels(0x240);
    D_80112D6C_F3FAC_RollOutTheBarrels = func_80111448_F2688_RollOutTheBarrels(0x300);
    D_80112D70_F3FB0_RollOutTheBarrels = func_80111448_F2688_RollOutTheBarrels(0x480);
    D_80112D84_F3FC4_RollOutTheBarrels = func_80111448_F2688_RollOutTheBarrels(0x78);
    D_80112D74_F3FB4_RollOutTheBarrels = func_80111448_F2688_RollOutTheBarrels(0x80);
    D_80112D88_F3FC8_RollOutTheBarrels = func_80111448_F2688_RollOutTheBarrels(0x14);
    D_80112D38_F3F78_RollOutTheBarrels = omAddObj(0x20, 0, 0, -1, func_80102B2C_E3D6C_RollOutTheBarrels);
    func_8007273C_7333C(D_80112440_F3680_RollOutTheBarrels, 1);
    func_8007273C_7333C(D_8011244C_F368C_RollOutTheBarrels, 1);
    func_8007273C_7333C(D_8011245C_F369C_RollOutTheBarrels, 1);
    func_80026D28_27928(2);
    func_80026DAC_279AC(0, 0x40, 0x40, 0x40);
    func_80026DAC_279AC(1, 0x40, 0x40, 0x60);
    func_80026E00_27A00(1, -64.0f, 47.0f, 89.0f);
    func_80026DAC_279AC(2, 0xFF, 0xFF, 0xFF);
    func_80026E00_27A00(2, 0.0f, 104.0f, -58.0f);
}

void func_80102B2C_E3D6C_RollOutTheBarrels(omObjData *obj) {
    obj->func = func_80102BB0_E3DF0_RollOutTheBarrels;
    func_801041D0_E5410_RollOutTheBarrels();
    func_801060B8_E72F8_RollOutTheBarrels();
    func_80105A70_E6CB0_RollOutTheBarrels();
    func_80106DE4_E8024_RollOutTheBarrels();
    func_80108D00_E9F40_RollOutTheBarrels();
    func_8010DD10_EEF50_RollOutTheBarrels();
    func_8010E260_EF4A0_RollOutTheBarrels();
    func_8002CA48_2D648(0, 180, 160);
    if (_CheckFlag(12)) {
        D_80112DBC_F3FFC_RollOutTheBarrels = 1;
    }
    PlayMusic(40);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80102BB0_E3DF0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80102FB8_E41F8_RollOutTheBarrels);

void func_80102FEC_E422C_RollOutTheBarrels(omObjData *obj) {
    if (D_80112158_F3398_RollOutTheBarrels != 0) {
        if (D_80112158_F3398_RollOutTheBarrels == 1) {
            obj->func = (omObjFunc)func_80102FB8_E41F8_RollOutTheBarrels;
        }
        D_80112158_F3398_RollOutTheBarrels--;
    } else if (D_801011FC_101DFC == 1 && func_8008F618_90218() == 0) {
        D_80112158_F3398_RollOutTheBarrels = 20;
        InitFadeOut(0, D_80112158_F3398_RollOutTheBarrels);
        func_800794A8_7A0A8(D_80112158_F3398_RollOutTheBarrels);
        func_80079614_7A214(D_80112158_F3398_RollOutTheBarrels);
    }
}

void func_80103094_E42D4_RollOutTheBarrels(void) {
    HuCamera *cam;
    s32 i;

    D_8010274C_10334C.x = 0.0f;
    D_8010274C_10334C.y = 328.2f;
    D_8010274C_10334C.z = -70.0f;
    D_800FD474_FE074.x = 329.25f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_800FA610_FB210 = 1616.0f;
    func_80103DF4_E5034_RollOutTheBarrels(0);
    func_80103DF4_E5034_RollOutTheBarrels(1);
    D_80112E24_F4064_RollOutTheBarrels = 0;
    D_80112E20_F4060_RollOutTheBarrels = 0;
    omAddObj(0x1F, 0, 0, -1, func_801039F0_E4C30_RollOutTheBarrels);
    cam = D_800C9B80_CA780;
    for (i = 1; i < D_800FDBCA_FE7CA; i++) {
        cam->viewports[i].vp.vscale[0] = cam->viewports[0].vp.vscale[0];
        cam->viewports[i].vp.vscale[1] = cam->viewports[0].vp.vscale[1];
        cam->viewports[i].vp.vscale[2] = cam->viewports[0].vp.vscale[2];
        cam->viewports[i].vp.vtrans[0] = cam->viewports[0].vp.vtrans[0];
        cam->viewports[i].vp.vtrans[1] = cam->viewports[0].vp.vtrans[1];
        cam->viewports[i].vp.vtrans[2] = cam->viewports[0].vp.vtrans[2];
    }
}

void func_801031B4_E43F4_RollOutTheBarrels(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd;

    spd = 1.0f;
    switch (D_8011215C_F339C_RollOutTheBarrels) {
        case 1:
            if ((u16)D_800F9D24_FA924[0] & 0x8000) {
                spd = 2.0f;
            }
            if (D_800F9D24_FA924[0] & 0x4000) {
                spd = 0.5f;
            }
            if (D_8010163C_10223C[0] & 0x1000) {
                D_8010274C_10334C.x = 0.0f;
                D_8010274C_10334C.y = 191.2f;
                D_8010274C_10334C.z = 0.2f;
                D_800FD474_FE074.x = -14.5f;
                D_800FD474_FE074.y = 0.0f;
                D_800FD474_FE074.z = 0.0f;
                D_800FA610_FB210 = 1069.0f;
            } else {
                v[3] = (f32)D_800FDC94_FE894[0] * 0.125 * spd;
                v[4] = (f32)D_800F870C_F930C[0] * 0.125 * spd;
                if (D_800F9D24_FA924[0] & 0x200) {
                    v[0] = 2.0 * spd;
                }
                if (D_800F9D24_FA924[0] & 0x100) {
                    v[0] = -(2.0 * spd);
                }
                if (D_800F9D24_FA924[0] & 0x800) {
                    v[2] = -(2.0 * spd);
                }
                if (D_800F9D24_FA924[0] & 0x400) {
                    v[2] = 2.0 * spd;
                }
                if (D_800F9D24_FA924[0] & 8) {
                    v[1] = 2.0 * spd;
                }
                if (D_800F9D24_FA924[0] & 4) {
                    v[1] = -(2.0 * spd);
                }
                if (D_800F9D24_FA924[0] & 1) {
                    v[6] = 2.0 * spd;
                }
                if (D_800F9D24_FA924[0] & 2) {
                    v[6] = -(2.0 * spd);
                }
                v[0] += D_8010274C_10334C.x;
                v[1] += D_8010274C_10334C.y;
                v[2] += D_8010274C_10334C.z;
                v[3] += D_800FD474_FE074.x;
                v[4] += D_800FD474_FE074.y;
                v[5] += D_800FD474_FE074.z;
                v[6] += D_800FA610_FB210;
                func_80103FE0_E5220_RollOutTheBarrels(v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            sprintf(D_80101080_101C80, "CAMERA TEST_MODE");
            DrawDebugText(D_80112160_F33A0_RollOutTheBarrels + 20, D_80112164_F33A4_RollOutTheBarrels + 80, D_80101080_101C80);
            sprintf(D_80101080_101C80, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
            DrawDebugText(D_80112160_F33A0_RollOutTheBarrels + 20, D_80112164_F33A4_RollOutTheBarrels + 88, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
            DrawDebugText(D_80112160_F33A0_RollOutTheBarrels + 20, D_80112164_F33A4_RollOutTheBarrels + 96, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ZOOM   %3.3f ", D_800FA610_FB210);
            DrawDebugText(D_80112160_F33A0_RollOutTheBarrels + 20, D_80112164_F33A4_RollOutTheBarrels + 104, D_80101080_101C80);
            D_800F8FD0_F9BD0 = 0;
            break;
        case 2:
            if ((D_800F9D24_FA924[0] & 0x100) || (D_800F9D24_FA924[0] & 1)) {
                D_80112160_F33A0_RollOutTheBarrels++;
            }
            if (D_800F9D24_FA924[0] & 0x202) {
                D_80112160_F33A0_RollOutTheBarrels--;
            }
            if (D_800F9D24_FA924[0] & 0x404) {
                D_80112164_F33A4_RollOutTheBarrels++;
            }
            if (D_800F9D24_FA924[0] & 0x808) {
                D_80112164_F33A4_RollOutTheBarrels--;
            }
            D_800F8420_F9020 = 8;
            sprintf(D_80101080_101C80, "CAMERA TEST_MODE ");
            DrawDebugText(D_80112160_F33A0_RollOutTheBarrels + 20, D_80112164_F33A4_RollOutTheBarrels + 80, D_80101080_101C80);
            sprintf(D_80101080_101C80, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
            DrawDebugText(D_80112160_F33A0_RollOutTheBarrels + 20, D_80112164_F33A4_RollOutTheBarrels + 88, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
            DrawDebugText(D_80112160_F33A0_RollOutTheBarrels + 20, D_80112164_F33A4_RollOutTheBarrels + 96, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ZOOM   %3.3f ", D_800FA610_FB210);
            DrawDebugText(D_80112160_F33A0_RollOutTheBarrels + 20, D_80112164_F33A4_RollOutTheBarrels + 104, D_80101080_101C80);
            break;
        default:
            D_800F8FD0_F9BD0 = 1;
            break;
    }
    if (D_8010163C_10223C[0] & 0x10) {
        if (D_8011215C_F339C_RollOutTheBarrels & 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", D_800FA610_FB210);
        }
        if (++D_8011215C_F339C_RollOutTheBarrels >= 3) {
            D_8011215C_F339C_RollOutTheBarrels = 0;
        }
    }
}

void func_801039F0_E4C30_RollOutTheBarrels(void) {
    f32 t;
    Vec unused; // not used, but the original stack frame has room for it

    if (D_80112E24_F4064_RollOutTheBarrels <= 0) {
        return;
    }
    if (D_80112E20_F4060_RollOutTheBarrels == 0) {
        D_8010274C_10334C.x = D_80112DD8_F4018_RollOutTheBarrels[0].center.x;
        D_8010274C_10334C.y = D_80112DD8_F4018_RollOutTheBarrels[0].center.y;
        D_8010274C_10334C.z = D_80112DD8_F4018_RollOutTheBarrels[0].center.z;
        D_800FD474_FE074.x = D_80112DD8_F4018_RollOutTheBarrels[0].rot.x;
        D_800FD474_FE074.y = D_80112DD8_F4018_RollOutTheBarrels[0].rot.y;
        D_800FD474_FE074.z = D_80112DD8_F4018_RollOutTheBarrels[0].rot.z;
        D_800FA610_FB210 = D_80112DD8_F4018_RollOutTheBarrels[0].zoom;
        if (D_800FD474_FE074.x >= 360.0) {
            D_800FD474_FE074.x -= 360.0;
        } else if (D_800FD474_FE074.x < 0.0) {
            D_800FD474_FE074.x += 360.0;
        }
        if (D_800FD474_FE074.y >= 360.0) {
            D_800FD474_FE074.y -= 360.0;
        } else if (D_800FD474_FE074.y < 0.0) {
            D_800FD474_FE074.y += 360.0;
        }
        if (D_800FD474_FE074.z >= 360.0) {
            D_800FD474_FE074.z -= 360.0;
        } else if (D_800FD474_FE074.z < 0.0) {
            D_800FD474_FE074.z += 360.0;
        }
        D_80112E24_F4064_RollOutTheBarrels = 0;
    } else {
        t = (f32)D_80112E20_F4060_RollOutTheBarrels / (f32)D_80112E24_F4064_RollOutTheBarrels;
        D_8010274C_10334C.x = D_80112DD8_F4018_RollOutTheBarrels[1].center.x + t * (D_80112DD8_F4018_RollOutTheBarrels[0].center.x - D_80112DD8_F4018_RollOutTheBarrels[1].center.x);
        D_8010274C_10334C.y = D_80112DD8_F4018_RollOutTheBarrels[1].center.y + t * (D_80112DD8_F4018_RollOutTheBarrels[0].center.y - D_80112DD8_F4018_RollOutTheBarrels[1].center.y);
        D_8010274C_10334C.z = D_80112DD8_F4018_RollOutTheBarrels[1].center.z + t * (D_80112DD8_F4018_RollOutTheBarrels[0].center.z - D_80112DD8_F4018_RollOutTheBarrels[1].center.z);
        D_800FD474_FE074.x = D_80112DD8_F4018_RollOutTheBarrels[1].rot.x + t * (D_80112DD8_F4018_RollOutTheBarrels[0].rot.x - D_80112DD8_F4018_RollOutTheBarrels[1].rot.x);
        D_800FD474_FE074.y = D_80112DD8_F4018_RollOutTheBarrels[1].rot.y + t * (D_80112DD8_F4018_RollOutTheBarrels[0].rot.y - D_80112DD8_F4018_RollOutTheBarrels[1].rot.y);
        D_800FD474_FE074.z = D_80112DD8_F4018_RollOutTheBarrels[1].rot.z + t * (D_80112DD8_F4018_RollOutTheBarrels[0].rot.z - D_80112DD8_F4018_RollOutTheBarrels[1].rot.z);
        D_800FA610_FB210 = D_80112DD8_F4018_RollOutTheBarrels[1].zoom + t * (D_80112DD8_F4018_RollOutTheBarrels[0].zoom - D_80112DD8_F4018_RollOutTheBarrels[1].zoom);
        if (D_800FD474_FE074.x >= 360.0) {
            D_800FD474_FE074.x -= 360.0;
        } else if (D_800FD474_FE074.x < 0.0) {
            D_800FD474_FE074.x += 360.0;
        }
        if (D_800FD474_FE074.y >= 360.0) {
            D_800FD474_FE074.y -= 360.0;
        } else if (D_800FD474_FE074.y < 0.0) {
            D_800FD474_FE074.y += 360.0;
        }
        if (D_800FD474_FE074.z >= 360.0) {
            D_800FD474_FE074.z -= 360.0;
        } else if (D_800FD474_FE074.z < 0.0) {
            D_800FD474_FE074.z += 360.0;
        }
        if (D_80112E20_F4060_RollOutTheBarrels > 0) {
            D_80112E20_F4060_RollOutTheBarrels--;
        } else {
            D_80112E20_F4060_RollOutTheBarrels++;
        }
    }
}

void func_80103DF4_E5034_RollOutTheBarrels(s32 i) {
    if (D_800FD474_FE074.x >= 360.0) {
        D_800FD474_FE074.x -= 360.0;
    } else if (D_800FD474_FE074.x < 0.0) {
        D_800FD474_FE074.x += 360.0;
    }
    if (D_800FD474_FE074.y >= 360.0) {
        D_800FD474_FE074.y -= 360.0;
    } else if (D_800FD474_FE074.y < 0.0) {
        D_800FD474_FE074.y += 360.0;
    }
    if (D_800FD474_FE074.z >= 360.0) {
        D_800FD474_FE074.z -= 360.0;
    } else if (D_800FD474_FE074.z < 0.0) {
        D_800FD474_FE074.z += 360.0;
    }
    D_80112DD8_F4018_RollOutTheBarrels[i].center.x = D_8010274C_10334C.x;
    D_80112DD8_F4018_RollOutTheBarrels[i].center.y = D_8010274C_10334C.y;
    D_80112DD8_F4018_RollOutTheBarrels[i].center.z = D_8010274C_10334C.z;
    D_80112DD8_F4018_RollOutTheBarrels[i].rot.x = D_800FD474_FE074.x;
    D_80112DD8_F4018_RollOutTheBarrels[i].rot.y = D_800FD474_FE074.y;
    D_80112DD8_F4018_RollOutTheBarrels[i].rot.z = D_800FD474_FE074.z;
    D_80112DD8_F4018_RollOutTheBarrels[i].zoom = D_800FA610_FB210;
    D_80112DD8_F4018_RollOutTheBarrels[i].unk1C = D_80112DD8_F4018_RollOutTheBarrels[i].unk20 = 0.0f;
}

void func_80103FE0_E5220_RollOutTheBarrels(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        D_80112E20_F4060_RollOutTheBarrels = time - 1;
        D_80112E24_F4064_RollOutTheBarrels = time;
        if (x != 65535.0f) {
            D_80112DD8_F4018_RollOutTheBarrels[0].center.x = x;
        } else {
            D_80112DD8_F4018_RollOutTheBarrels[0].center.x = D_8010274C_10334C.x;
        }
        if (y != 65535.0f) {
            D_80112DD8_F4018_RollOutTheBarrels[0].center.y = y;
        } else {
            D_80112DD8_F4018_RollOutTheBarrels[0].center.y = D_8010274C_10334C.y;
        }
        if (z != 65535.0f) {
            D_80112DD8_F4018_RollOutTheBarrels[0].center.z = z;
        } else {
            D_80112DD8_F4018_RollOutTheBarrels[0].center.z = D_8010274C_10334C.z;
        }
        if (rx != 65535.0f) {
            D_80112DD8_F4018_RollOutTheBarrels[0].rot.x = rx;
        } else {
            D_80112DD8_F4018_RollOutTheBarrels[0].rot.x = D_800FD474_FE074.x;
        }
        if (ry != 65535.0f) {
            D_80112DD8_F4018_RollOutTheBarrels[0].rot.y = ry;
        } else {
            D_80112DD8_F4018_RollOutTheBarrels[0].rot.y = D_800FD474_FE074.y;
        }
        if (rz != 65535.0f) {
            D_80112DD8_F4018_RollOutTheBarrels[0].rot.z = rz;
        } else {
            D_80112DD8_F4018_RollOutTheBarrels[0].rot.z = D_800FD474_FE074.z;
        }
        if (zoom != 65535.0f) {
            D_80112DD8_F4018_RollOutTheBarrels[0].zoom = zoom;
        } else {
            D_80112DD8_F4018_RollOutTheBarrels[0].zoom = D_800FA610_FB210;
        }
        func_80103DF4_E5034_RollOutTheBarrels(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801041D0_E5410_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80104270_E54B0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80104958_E5B98_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80104C80_E5EC0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80104D88_E5FC8_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010541C_E665C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801056BC_E68FC_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80105928_E6B68_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80105998_E6BD8_RollOutTheBarrels);

void func_80105A70_E6CB0_RollOutTheBarrels(void) {
    omObjData *obj = omAddObj(0, 7, 0, -1, func_80105AD8_E6D18_RollOutTheBarrels);

    D_800FC7B0_FD3B0[D_800F8FE0_F9BE0++] = obj;
    D_80112D3C_F3F7C_RollOutTheBarrels = obj;
    func_8000C018_CC18(0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80105AD8_E6D18_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80105CE8_E6F28_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80105F80_E71C0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801060B8_E72F8_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80106114_E7354_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801061B0_E73F0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80106224_E7464_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801063B0_E75F0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801066B4_E78F4_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801067BC_E79FC_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80106DE4_E8024_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010704C_E828C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80107140_E8380_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80107564_E87A4_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_801127D8_F3A18_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_801127DC_F3A1C_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_801127E0_F3A20_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_801127E4_F3A24_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_801127E8_F3A28_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_801127EC_F3A2C_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_801127F0_F3A30_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_801127F8_F3A38_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_80112800_F3A40_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_80112808_F3A48_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_80112810_F3A50_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801079D0_E8C10_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80107AE0_E8D20_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80107D2C_E8F6C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80108808_E9A48_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010898C_E9BCC_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80108A08_E9C48_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80108A78_E9CB8_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80108AEC_E9D2C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80108B68_E9DA8_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80108C00_E9E40_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80108C5C_E9E9C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80108D00_E9F40_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80108F88_EA1C8_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80109504_EA744_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801096D8_EA918_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80109738_EA978_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80109824_EAA64_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80109868_EAAA8_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80109DA4_EAFE4_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010A2E0_EB520_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010A7C4_EBA04_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010ACA8_EBEE8_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010B5B0_EC7F0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010BEB8_ED0F8_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010C448_ED688_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010C9D8_EDC18_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010CA90_EDCD0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010CB58_EDD98_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010CC18_EDE58_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010CC94_EDED4_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010CE40_EE080_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010D054_EE294_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010D204_EE444_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010D3D0_EE610_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010D604_EE844_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010D740_EE980_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010DB74_EEDB4_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010DBAC_EEDEC_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010DBE0_EEE20_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010DC1C_EEE5C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010DC48_EEE88_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010DC78_EEEB8_RollOutTheBarrels);

s32 func_8010DCCC_EEF0C_RollOutTheBarrels(s32 arg0) {
    s16 temp_s1;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s1 = SprAnimRead(temp_v0);
    DataClose(temp_v0);
    return temp_s1 & 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010DD10_EEF50_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010DE84_EF0C4_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010DF18_EF158_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010E080_EF2C0_RollOutTheBarrels);

void func_8010E260_EF4A0_RollOutTheBarrels(void) {
    omObjData *obj;
    HmfModel *hmf;
    s32 i;

    D_80112D48_F3F88_RollOutTheBarrels = obj = omAddObj(29, 13, 0, -1, func_8010E390_EF5D0_RollOutTheBarrels);
    obj->model[0] = -1;
    for (i = 1; i < 13; i++) {
        obj->model[i] = func_80018A98_19698(0x1001F, 0x899);
        HmfModelObjAttrSet(obj->model[i], 0x600, 0x400);
        func_800297E8_2A3E8(obj->model[i], 1.0f, 1.0f, 0.0f);
        hmf = &D_800FC834_FD434[obj->model[i]];
        hmf->unk40 = 0.0f;
        hmf->unk44 = 1.0f;
        func_800298A4_2A4A4(obj->model[i], 4, 4);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010E390_EF5D0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010E434_EF674_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010E4C0_EF700_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010E944_EFB84_RollOutTheBarrels);

s32 func_8010EBE8_EFE28_RollOutTheBarrels(HuSprite_Unk84_Struct *anim, f32 alpha) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    s32 size;
    s32 model;
    s32 fmt;
    s32 i;

    start = gfx = func_80027138_27D38(0x10000);
    model = func_80027FA4_28BA4(0x4C1, start, 4);
    hmf = D_800FC834_FD434[model].hmf;
    hmf->unk60->unk50 |= 0x71010000;
    func_800271D8_27DD8(hmf->unk3C);
    hmf->unk3C = func_80027154_27D54(0x18, D_800FA1AA_FADAA);
    func_8010FC44_F0E84_RollOutTheBarrels(anim, hmf, 1.0f, 0, 30);
    gSPDisplayList(gfx++, osVirtualToPhysical(D_801123D0_F3610_RollOutTheBarrels));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (anim->unk18 & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk10 = func_80027154_27D54(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk10, size);
    func_800271D8_27DD8(start);
    start = gfx = func_80027138_27D38(0x10000);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (anim->unk1A >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (anim->unk18 == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, anim->unk0C);
        } else {
            gDPLoadTLUT_pal256(gfx++, anim->unk0C);
        }
        gDPPipeSync(gfx++);
        fmt = 2;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (anim->unk18 & 0x8000) ? 4 : 0;
    }
    switch (anim->unk18 & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(gfx++, 0x04000000, fmt,
                                   anim->unk00->unk04, anim->unk00->unk06, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(gfx++, 0x04000000, fmt, G_IM_SIZ_8b,
                                anim->unk00->unk04, anim->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(gfx++, 0x04000000, fmt, G_IM_SIZ_16b,
                                anim->unk00->unk04, anim->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, 0xFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk14 = func_80027154_27D54(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk14, size);
    func_800271D8_27DD8(start);
    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        gfx = hmf->unk3C->unk00[i + 1] = func_80027154_27D54(0x100, hmf->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[D_800FDBE0_FE7E0 + 1];
    return model;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010F81C_F0A5C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010FA9C_F0CDC_RollOutTheBarrels);

s32 func_8010FC44_F0E84_RollOutTheBarrels(HuSprite_Unk84_Struct *anim, HmfData *hmf, f32 scale, u16 x, u16 y) {
    Vtx *verts;
    Vtx *vtx;
    Vtx *dst;
    Vtx *src;
    s32 tmem;
    s32 w;
    s32 h;
    s32 width;
    s32 height;
    s32 size;
    s32 bpp;
    s32 num;
    s32 rows;
    s32 step;
    s32 vtxNum;
    s32 i;
    s32 j;

    if (anim->unk1A >= 2) {
        tmem = 0x800;
    } else {
        tmem = 0x1000;
    }
    w = anim->unk00->unk04;
    h = anim->unk00->unk06;
    width = w * 100.0 * scale / 32.0;
    height = h * 100.0 * scale / 32.0;
    bpp = anim->unk18 & 0x7FFF;
    if ((anim->unk18 & 0xFFF) == 4) {
        size = ((w + 1) & 0xFFFE) * h * bpp;
    } else {
        size = w * h * anim->unk18;
    }
    size /= 8;
    num = size / tmem;
    if (num <= 0) {
        num = 1;
    }
    rows = h / num;
    step = height / num;
    vtxNum = num * 4;
    verts = vtx = HuMemMemoryAllocPerm(vtxNum * sizeof(Vtx));
    func_800B0EF0_B1AF0(verts, 0, vtxNum * sizeof(Vtx));
    for (i = 0; i < num; i++, vtx += 4) {
        vtx[0].v.ob[0] = (s32)(width * 0.5);
        vtx[0].v.ob[1] = (s32)(height * 0.5 - step * i);
        vtx[0].v.tc[0] = (w - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = (s32)(width * 0.5);
        vtx[1].v.ob[1] = (s32)(height * 0.5 - step * (i + 1));
        vtx[1].v.tc[0] = (w - 1) * 64;
        vtx[1].v.tc[1] = (rows - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (width * 0.5);
        vtx[2].v.ob[1] = (s32)(height * 0.5 - step * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (width * 0.5);
        vtx[3].v.ob[1] = (s32)(height * 0.5 - step * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (rows - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += x;
            vtx[j].v.ob[1] += y;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = verts;
    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        hmf->unk44[i] = func_80027154_27D54(vtxNum * sizeof(Vtx), hmf->unk0E);
        dst = hmf->unk44[i];
        src = vtx;
        for (j = 0; j < vtxNum; j++) {
            (dst++)->v = (src++)->v;
        }
    }
    HuMemMemoryFreePerm(verts);
    return num;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8011005C_F129C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80110530_F1770_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801113D4_F2614_RollOutTheBarrels);

u32 func_801113F4_F2634_RollOutTheBarrels(omObjData *obj) {
    RockinRacewayColor color;

    color.c.r = obj->work[0];
    color.c.g = obj->work[1];
    color.c.b = obj->work[2];
    color.c.a = obj->work[3];
    return color.rgba;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80111448_F2688_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80111494_F26D4_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8011154C_F278C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801115EC_F282C_RollOutTheBarrels);

f32 func_80111678_F28B8_RollOutTheBarrels(f32 a, f32 b, f32 step) {
    f32 d;
    f32 r;
    f64 t;

    if (a >= 360.0) {
        a -= 360.0;
    } else if (a < 0.0) {
        a += 360.0;
    }
    if (b >= 360.0) {
        b -= 360.0;
    } else if (b < 0.0) {
        b += 360.0;
    }
    d = func_800B0D98_B1998(a - b + 360.0, 360.0);
    if (d < 180.0) {
        if (d <= step) {
            r = d;
        } else {
            r = step;
        }
    } else {
        t = 360.0 - d;
        if (t <= step) {
            r = -t;
        } else {
            r = -step;
        }
    }
    r += b;
    if (r >= 360.0) {
        r -= 360.0;
    } else if (r < 0.0) {
        r += 360.0;
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80111838_F2A78_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801118C8_F2B08_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801119B4_F2BF4_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80111AA0_F2CE0_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80111B40_F2D80_RollOutTheBarrels);

f32 func_80111F28_F3168_RollOutTheBarrels(f32 x, f32 z) {
    f32 angle = func_800B75A8_B81A8(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

f32 func_80111FA0_F31E0_RollOutTheBarrels(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f2;

    temp_f2 = (f32)(1.0 - (f64)arg0);
    return (f32)((f64)(temp_f2 * temp_f2 * arg1) + (2.0 * (f64)(temp_f2 * arg0 * arg2)) + (f64)(arg0 * arg0 * arg3));
}

void func_80112000_F3240_RollOutTheBarrels(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out) {
    s32 i;

    for (i = 0; i < 3; i++) {
        *out++ = func_80111FA0_F31E0_RollOutTheBarrels(t, *p0++, *p1++, *p2++);
    }
}
