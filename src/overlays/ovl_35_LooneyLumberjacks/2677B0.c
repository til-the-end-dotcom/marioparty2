#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"

typedef union RockinRacewayColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} RockinRacewayColor;

void func_80103054_268004_LooneyLumberjacks(void);
void func_80103ED8_268E88_LooneyLumberjacks(s32);
void func_801040C4_269074_LooneyLumberjacks(f32, f32, f32, f32, f32, f32, f32, s32);
void func_80106C0C_26BBBC_LooneyLumberjacks(void);
s32 func_80107D50_26CD00_LooneyLumberjacks(s32 arg0);
void func_801088FC_26D8AC_LooneyLumberjacks(f32 *from, f32 *to, f32 *out, f32 t);
f64 func_800B0D98_B1998(f64, f64);
f32 func_801089C0_26D970_LooneyLumberjacks(f32, f32, f32);
void func_80103A88_268A38_LooneyLumberjacks(void);
void func_80107CE4_26CC94_LooneyLumberjacks(omObjData *);

extern LogJamCamSave D_8010AFC0_26FF70_LooneyLumberjacks[];
extern s32 D_8010B008_26FFB8_LooneyLumberjacks;
extern s32 D_8010B00C_26FFBC_LooneyLumberjacks;
extern u16 D_8010163C_10223C[4];
extern s32 D_800F8FD0_F9BD0;
extern s32 D_8010A718_26F6C8_LooneyLumberjacks;
extern s32 D_8010A71C_26F6CC_LooneyLumberjacks;
extern s32 D_8010A720_26F6D0_LooneyLumberjacks;
extern s32 D_800F8420_F9020;
extern s32 D_8010A714_26F6C4_LooneyLumberjacks;
extern s32 D_8010B010_26FFC0_LooneyLumberjacks;
extern s8 D_8010AFA8_26FF58_LooneyLumberjacks[3];
void func_80102AF4_267AA4_LooneyLumberjacks(omObjData *);
void func_80104A40_2699F0_LooneyLumberjacks(void);
void func_8010730C_26C2BC_LooneyLumberjacks(void);
void func_80104C48_269BF8_LooneyLumberjacks(void);
void func_80107D94_26CD44_LooneyLumberjacks(void);
void func_801082E8_26D298_LooneyLumberjacks(void);
void func_80102A68_267A18_LooneyLumberjacks(omObjData *);
void func_80104410_2693C0_LooneyLumberjacks(void);
void func_80103120_2680D0_LooneyLumberjacks(void);
void func_80107C8C_26CC3C_LooneyLumberjacks(void);
void *func_80108BF4_26DBA4_LooneyLumberjacks(s32 size);
s32 func_8010A1FC_26F1AC_LooneyLumberjacks(HuSprite_Unk84_Struct *anim, HmfData *hmf, f32 scale, u16 x, u16 y);

extern const s16 D_8010AA60_26FA10_LooneyLumberjacks[];
extern const s16 D_8010AA6C_26FA1C_LooneyLumberjacks[];
extern s16 D_8010AFAC_26FF5C_LooneyLumberjacks;
extern s16 D_8010AFAE_26FF5E_LooneyLumberjacks;
extern s16 D_8010AF98_26FF48_LooneyLumberjacks;
extern s16 D_8010AF9A_26FF4A_LooneyLumberjacks;
extern s16 D_8010AF9C_26FF4C_LooneyLumberjacks;
extern s16 D_8010AF9E_26FF4E_LooneyLumberjacks;
extern s32 D_8010AFA0_26FF50_LooneyLumberjacks;
extern void *D_8010AF38_26FEE8_LooneyLumberjacks;
extern void *D_8010AF3C_26FEEC_LooneyLumberjacks;
extern void *D_8010AF40_26FEF0_LooneyLumberjacks;
extern void *D_8010AF44_26FEF4_LooneyLumberjacks;
extern void *D_8010AF48_26FEF8_LooneyLumberjacks;
extern void *D_8010AF4C_26FEFC_LooneyLumberjacks;
extern s16 *D_8010AF50_26FF00_LooneyLumberjacks;
extern omObjData *D_8010AF30_26FEE0_LooneyLumberjacks;
extern Gfx D_8010AA20_26F9D0_LooneyLumberjacks[];
extern s16 D_800FA1AA_FADAA;
extern u8 D_800FDBE0_FE7E0;
s32 func_80027FA4_28BA4(s32, void *, s32);

void func_80102800_2677B0_LooneyLumberjacks(void) {
    s16 camIndex;
    s32 i;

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
    func_800202DC_20EDC(0, 45.0f, 500.0f, 4000.0f);
    func_80104410_2693C0_LooneyLumberjacks();
    func_80103120_2680D0_LooneyLumberjacks();
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    D_800FA606_FB206 = 0;
    D_8010AFAC_26FF5C_LooneyLumberjacks = 0;
    D_8010AFAE_26FF5E_LooneyLumberjacks = 0;
    D_8010AF98_26FF48_LooneyLumberjacks = 0;
    D_8010AF9A_26FF4A_LooneyLumberjacks = 0x725;
    D_8010AF9C_26FF4C_LooneyLumberjacks = 0;
    D_8010AF9E_26FF4E_LooneyLumberjacks = 0;
    D_8010AFA0_26FF50_LooneyLumberjacks = 0;
    D_8010AF38_26FEE8_LooneyLumberjacks = func_80108BF4_26DBA4_LooneyLumberjacks(0xC0);
    D_8010AF3C_26FEEC_LooneyLumberjacks = func_80108BF4_26DBA4_LooneyLumberjacks(0xA8);
    D_8010AF40_26FEF0_LooneyLumberjacks = func_80108BF4_26DBA4_LooneyLumberjacks(0x38);
    D_8010AF44_26FEF4_LooneyLumberjacks = func_80108BF4_26DBA4_LooneyLumberjacks(0x120);
    D_8010AF48_26FEF8_LooneyLumberjacks = func_80108BF4_26DBA4_LooneyLumberjacks(0x34);
    D_8010AF4C_26FEFC_LooneyLumberjacks = func_80108BF4_26DBA4_LooneyLumberjacks(0x20);
    D_8010AF50_26FF00_LooneyLumberjacks = func_80108BF4_26DBA4_LooneyLumberjacks(0x8);
    for (i = 0; i < 4; i++) {
        D_8010AF50_26FF00_LooneyLumberjacks[i] = -1;
    }
    D_8010AF30_26FEE0_LooneyLumberjacks = omAddObj(0x40, 0, 0, -1, func_80102A68_267A18_LooneyLumberjacks);
}

const s16 D_8010AA60_26FA10_LooneyLumberjacks[] = {0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0};

const s16 D_8010AA6C_26FA1C_LooneyLumberjacks[] = {0x8265, 0x8268, 0x826D, 0x8268, 0x8272, 0x8267, 0};

void func_80102A68_267A18_LooneyLumberjacks(omObjData *obj) {
    obj->func = func_80102AF4_267AA4_LooneyLumberjacks;
    func_80104A40_2699F0_LooneyLumberjacks();
    func_8010730C_26C2BC_LooneyLumberjacks();
    func_80106C0C_26BBBC_LooneyLumberjacks();
    func_80104C48_269BF8_LooneyLumberjacks();
    func_80107C8C_26CC3C_LooneyLumberjacks();
    func_80107D94_26CD44_LooneyLumberjacks();
    func_801082E8_26D298_LooneyLumberjacks();
    if (_CheckFlag(0xC) != 0) {
        D_8010AFAC_26FF5C_LooneyLumberjacks = 1;
    }
    func_8007273C_7333C(D_8010AA60_26FA10_LooneyLumberjacks, 1);
    func_8007273C_7333C(D_8010AA6C_26FA1C_LooneyLumberjacks, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80102AF4_267AA4_LooneyLumberjacks);

void func_80103054_268004_LooneyLumberjacks(void) {
    func_80079464_7A064();
    omOvlReturnEx(1);
}

void func_80103078_268028_LooneyLumberjacks(omObjData *obj) {
    if (D_8010A714_26F6C4_LooneyLumberjacks != 0) {
        if (D_8010A714_26F6C4_LooneyLumberjacks == 1) {
            obj->func = (omObjFunc)func_80103054_268004_LooneyLumberjacks;
        }
        D_8010A714_26F6C4_LooneyLumberjacks--;
    } else if (D_801011FC_101DFC == 1 && func_8008F618_90218() == 0) {
        D_8010A714_26F6C4_LooneyLumberjacks = 20;
        InitFadeOut(0, D_8010A714_26F6C4_LooneyLumberjacks);
        func_800794A8_7A0A8(D_8010A714_26F6C4_LooneyLumberjacks);
        func_80079614_7A214(D_8010A714_26F6C4_LooneyLumberjacks);
    }
}

void func_80103120_2680D0_LooneyLumberjacks(void) {
    HuCamera *cam;
    s32 i;

    D_8010274C_10334C.x = 0.0f;
    D_8010274C_10334C.y = 251.2f;
    D_8010274C_10334C.z = 10.2f;
    D_800FD474_FE074.x = 318.38f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_800FA610_FB210 = 876.0f;
    func_80103ED8_268E88_LooneyLumberjacks(0);
    func_80103ED8_268E88_LooneyLumberjacks(1);
    D_8010B010_26FFC0_LooneyLumberjacks = 0;
    D_8010B00C_26FFBC_LooneyLumberjacks = 0;
    D_8010B008_26FFB8_LooneyLumberjacks = 0;
    omAddObj(0x1F, 0, 0, -1, func_80103A88_268A38_LooneyLumberjacks);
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

void func_8010324C_2681FC_LooneyLumberjacks(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd;

    spd = 1.0f;
    switch (D_8010A718_26F6C8_LooneyLumberjacks) {
        case 1:
            if ((u16)D_800F9D24_FA924[0] & 0x8000) {
                spd = 8.0f;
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
                func_801040C4_269074_LooneyLumberjacks(v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            sprintf(D_80101080_101C80, "CAMERA TEST_MODE");
            DrawDebugText(D_8010A71C_26F6CC_LooneyLumberjacks + 20, D_8010A720_26F6D0_LooneyLumberjacks + 80, D_80101080_101C80);
            sprintf(D_80101080_101C80, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
            DrawDebugText(D_8010A71C_26F6CC_LooneyLumberjacks + 20, D_8010A720_26F6D0_LooneyLumberjacks + 88, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
            DrawDebugText(D_8010A71C_26F6CC_LooneyLumberjacks + 20, D_8010A720_26F6D0_LooneyLumberjacks + 96, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ZOOM   %3.3f ", D_800FA610_FB210);
            DrawDebugText(D_8010A71C_26F6CC_LooneyLumberjacks + 20, D_8010A720_26F6D0_LooneyLumberjacks + 104, D_80101080_101C80);
            D_800F8FD0_F9BD0 = 0;
            break;
        case 2:
            if ((D_800F9D24_FA924[0] & 0x100) || (D_800F9D24_FA924[0] & 1)) {
                D_8010A71C_26F6CC_LooneyLumberjacks++;
            }
            if (D_800F9D24_FA924[0] & 0x202) {
                D_8010A71C_26F6CC_LooneyLumberjacks--;
            }
            if (D_800F9D24_FA924[0] & 0x404) {
                D_8010A720_26F6D0_LooneyLumberjacks++;
            }
            if (D_800F9D24_FA924[0] & 0x808) {
                D_8010A720_26F6D0_LooneyLumberjacks--;
            }
            D_800F8420_F9020 = 8;
            sprintf(D_80101080_101C80, "CAMERA TEST_MODE ");
            DrawDebugText(D_8010A71C_26F6CC_LooneyLumberjacks + 20, D_8010A720_26F6D0_LooneyLumberjacks + 80, D_80101080_101C80);
            sprintf(D_80101080_101C80, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
            DrawDebugText(D_8010A71C_26F6CC_LooneyLumberjacks + 20, D_8010A720_26F6D0_LooneyLumberjacks + 88, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
            DrawDebugText(D_8010A71C_26F6CC_LooneyLumberjacks + 20, D_8010A720_26F6D0_LooneyLumberjacks + 96, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ZOOM   %3.3f ", D_800FA610_FB210);
            DrawDebugText(D_8010A71C_26F6CC_LooneyLumberjacks + 20, D_8010A720_26F6D0_LooneyLumberjacks + 104, D_80101080_101C80);
            break;
        default:
            D_800F8FD0_F9BD0 = 1;
            break;
    }
    if (D_8010163C_10223C[0] & 0x10) {
        if (D_8010A718_26F6C8_LooneyLumberjacks & 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", D_800FA610_FB210);
        }
        if (++D_8010A718_26F6C8_LooneyLumberjacks >= 3) {
            D_8010A718_26F6C8_LooneyLumberjacks = 0;
        }
    }
}

void func_80103A88_268A38_LooneyLumberjacks(void) {
    f32 t;

    if (D_8010B00C_26FFBC_LooneyLumberjacks <= 0) {
        func_801042B4_269264_LooneyLumberjacks(0);
        D_8010B010_26FFC0_LooneyLumberjacks = 0;
        return;
    }
    if (D_8010B008_26FFB8_LooneyLumberjacks == 0) {
        D_8010274C_10334C.x = D_8010AFC0_26FF70_LooneyLumberjacks[0].center.x;
        D_8010274C_10334C.y = D_8010AFC0_26FF70_LooneyLumberjacks[0].center.y;
        D_8010274C_10334C.z = D_8010AFC0_26FF70_LooneyLumberjacks[0].center.z;
        D_800FD474_FE074.x = D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.x;
        D_800FD474_FE074.y = D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.y;
        D_800FD474_FE074.z = D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.z;
        D_800FA610_FB210 = D_8010AFC0_26FF70_LooneyLumberjacks[0].zoom;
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
        D_8010B00C_26FFBC_LooneyLumberjacks = 0;
    } else {
        t = 1.0 - (f32)D_8010B008_26FFB8_LooneyLumberjacks / (f32)D_8010B00C_26FFBC_LooneyLumberjacks;
        D_8010274C_10334C.x = D_8010AFC0_26FF70_LooneyLumberjacks[1].center.x + t * (D_8010AFC0_26FF70_LooneyLumberjacks[0].center.x - D_8010AFC0_26FF70_LooneyLumberjacks[1].center.x);
        D_8010274C_10334C.y = D_8010AFC0_26FF70_LooneyLumberjacks[1].center.y + t * (D_8010AFC0_26FF70_LooneyLumberjacks[0].center.y - D_8010AFC0_26FF70_LooneyLumberjacks[1].center.y);
        D_8010274C_10334C.z = D_8010AFC0_26FF70_LooneyLumberjacks[1].center.z + t * (D_8010AFC0_26FF70_LooneyLumberjacks[0].center.z - D_8010AFC0_26FF70_LooneyLumberjacks[1].center.z);
        D_800FD474_FE074.x = D_8010AFC0_26FF70_LooneyLumberjacks[1].rot.x + t * (D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.x - D_8010AFC0_26FF70_LooneyLumberjacks[1].rot.x);
        D_800FD474_FE074.y = D_8010AFC0_26FF70_LooneyLumberjacks[1].rot.y + t * (D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.y - D_8010AFC0_26FF70_LooneyLumberjacks[1].rot.y);
        D_800FD474_FE074.z = D_8010AFC0_26FF70_LooneyLumberjacks[1].rot.z + t * (D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.z - D_8010AFC0_26FF70_LooneyLumberjacks[1].rot.z);
        D_800FA610_FB210 = D_8010AFC0_26FF70_LooneyLumberjacks[1].zoom + t * (D_8010AFC0_26FF70_LooneyLumberjacks[0].zoom - D_8010AFC0_26FF70_LooneyLumberjacks[1].zoom);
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
        if (D_8010B008_26FFB8_LooneyLumberjacks > 0) {
            D_8010B008_26FFB8_LooneyLumberjacks--;
        } else {
            D_8010B008_26FFB8_LooneyLumberjacks++;
        }
    }
    D_8010B010_26FFC0_LooneyLumberjacks = 1;
    func_801042B4_269264_LooneyLumberjacks(0);
}

void func_80103ED8_268E88_LooneyLumberjacks(s32 i) {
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
    D_8010AFC0_26FF70_LooneyLumberjacks[i].center.x = D_8010274C_10334C.x;
    D_8010AFC0_26FF70_LooneyLumberjacks[i].center.y = D_8010274C_10334C.y;
    D_8010AFC0_26FF70_LooneyLumberjacks[i].center.z = D_8010274C_10334C.z;
    D_8010AFC0_26FF70_LooneyLumberjacks[i].rot.x = D_800FD474_FE074.x;
    D_8010AFC0_26FF70_LooneyLumberjacks[i].rot.y = D_800FD474_FE074.y;
    D_8010AFC0_26FF70_LooneyLumberjacks[i].rot.z = D_800FD474_FE074.z;
    D_8010AFC0_26FF70_LooneyLumberjacks[i].zoom = D_800FA610_FB210;
    D_8010AFC0_26FF70_LooneyLumberjacks[i].unk1C = D_8010AFC0_26FF70_LooneyLumberjacks[i].unk20 = 0.0f;
}

void func_801040C4_269074_LooneyLumberjacks(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        D_8010B008_26FFB8_LooneyLumberjacks = time - 1;
        D_8010B00C_26FFBC_LooneyLumberjacks = time;
        if (x != 65535.0f) {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].center.x = x;
        } else {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].center.x = D_8010274C_10334C.x;
        }
        if (y != 65535.0f) {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].center.y = y;
        } else {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].center.y = D_8010274C_10334C.y;
        }
        if (z != 65535.0f) {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].center.z = z;
        } else {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].center.z = D_8010274C_10334C.z;
        }
        if (rx != 65535.0f) {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.x = rx;
        } else {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.x = D_800FD474_FE074.x;
        }
        if (ry != 65535.0f) {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.y = ry;
        } else {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.y = D_800FD474_FE074.y;
        }
        if (rz != 65535.0f) {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.z = rz;
        } else {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].rot.z = D_800FD474_FE074.z;
        }
        if (zoom != 65535.0f) {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].zoom = zoom;
        } else {
            D_8010AFC0_26FF70_LooneyLumberjacks[0].zoom = D_800FA610_FB210;
        }
        func_80103ED8_268E88_LooneyLumberjacks(1);
    }
}

void func_801042B4_269264_LooneyLumberjacks(s32 camIndex) {
    HuCamera *camera = &D_800C9B80_CA780[camIndex];
    f32 rx = D_800FD474_FE074.x;
    f32 ry = D_800FD474_FE074.y;

    camera->pos.x = D_8010274C_10334C.x + func_800B83C0_B8FC0(ry) * func_800B7890_B8490(rx) * D_800FA610_FB210;
    camera->pos.y = D_8010274C_10334C.y + -func_800B83C0_B8FC0(rx) * D_800FA610_FB210;
    camera->pos.z = D_8010274C_10334C.z + func_800B7890_B8490(ry) * func_800B7890_B8490(rx) * D_800FA610_FB210;
    camera->at.x = D_8010274C_10334C.x;
    camera->at.y = D_8010274C_10334C.y;
    camera->at.z = D_8010274C_10334C.z;
    camera->up.x = func_800B83C0_B8FC0(ry) * func_800B83C0_B8FC0(rx);
    camera->up.y = func_800B7890_B8490(rx);
    camera->up.z = func_800B7890_B8490(ry) * func_800B83C0_B8FC0(rx);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80104410_2693C0_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_801044B8_269468_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_801046F4_2696A4_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80104940_2698F0_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_801049C0_269970_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80104A40_2699F0_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80104B5C_269B0C_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80104C48_269BF8_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_801053C8_26A378_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80105EB0_26AE60_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80106288_26B238_LooneyLumberjacks);

void func_80106C0C_26BBBC_LooneyLumberjacks(void) {
    func_8000C578_D178(1);
    func_8000C460_D060();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80106C30_26BBE0_LooneyLumberjacks);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", D_8010AD90_26FD40_LooneyLumberjacks);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", D_8010ADA4_26FD54_LooneyLumberjacks);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", D_8010ADB4_26FD64_LooneyLumberjacks);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", D_8010ADC4_26FD74_LooneyLumberjacks);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", D_8010ADDC_26FD8C_LooneyLumberjacks);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", D_8010ADF0_26FDA0_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80106F9C_26BF4C_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_801071A8_26C158_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_8010730C_26C2BC_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_801073C4_26C374_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_801077F0_26C7A0_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80107ADC_26CA8C_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80107C3C_26CBEC_LooneyLumberjacks);

void func_80107C8C_26CC3C_LooneyLumberjacks(void) {
    omObjData *obj = omAddObj(1, 3, 0, -1, func_80107CE4_26CC94_LooneyLumberjacks);

    D_800FC7B0_FD3B0[D_800F8FE0_F9BE0++] = obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80107CE4_26CC94_LooneyLumberjacks);

void func_80107D48_26CCF8_LooneyLumberjacks(void) {
}

s32 func_80107D50_26CD00_LooneyLumberjacks(s32 arg0) {
    s16 temp_s1;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s1 = SprAnimRead(temp_v0);
    DataClose(temp_v0);
    return temp_s1 & 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80107D94_26CD44_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80107F24_26CED4_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80107FE8_26CF98_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_8010815C_26D10C_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_801082E8_26D298_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80108418_26D3C8_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80108550_26D500_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80108728_26D6D8_LooneyLumberjacks);

void func_801088FC_26D8AC_LooneyLumberjacks(f32 *from, f32 *to, f32 *out, f32 t) {
    s32 i;

    for (i = 0; i < 16; i++) {
        out[i] = from[i] + t * (to[i] - from[i]);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80108944_26D8F4_LooneyLumberjacks);

f32 func_801089C0_26D970_LooneyLumberjacks(f32 a, f32 b, f32 step) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80108B80_26DB30_LooneyLumberjacks);

u32 func_80108BA0_26DB50_LooneyLumberjacks(omObjData *obj) {
    RockinRacewayColor color;

    color.c.r = obj->work[0];
    color.c.g = obj->work[1];
    color.c.b = obj->work[2];
    color.c.a = obj->work[3];
    return color.rgba;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80108BF4_26DBA4_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80108C40_26DBF0_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80108D58_26DD08_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80108F50_26DF00_LooneyLumberjacks);

s32 func_80109164_26E114_LooneyLumberjacks(HuSprite_Unk84_Struct *anim, f32 alpha) {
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
    hmf->unk60->unk50 |= 0x1010000;
    func_800271D8_27DD8(hmf->unk3C);
    hmf->unk3C = func_80027154_27D54(0x18, D_800FA1AA_FADAA);
    func_8010A1FC_26F1AC_LooneyLumberjacks(anim, hmf, 1.0f, 0, 0);
    gSPDisplayList(gfx++, osVirtualToPhysical(D_8010AA20_26F9D0_LooneyLumberjacks));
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80109D94_26ED44_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_8010A014_26EFC4_LooneyLumberjacks);

void func_8010A1E4_26F194_LooneyLumberjacks(s8 r, s8 g, s8 b) {
    D_8010AFA8_26FF58_LooneyLumberjacks[0] = r;
    D_8010AFA8_26FF58_LooneyLumberjacks[1] = g;
    D_8010AFA8_26FF58_LooneyLumberjacks[2] = b;
}

s32 func_8010A1FC_26F1AC_LooneyLumberjacks(HuSprite_Unk84_Struct *anim, HmfData *hmf, f32 scale, u16 x, u16 y) {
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
    if ((anim->unk18 & 0xFFF) == 4) {
        size = ((w + 1) & 0xFFFE) * h * 4;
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
