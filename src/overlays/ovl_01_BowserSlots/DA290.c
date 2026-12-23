#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"

extern u16 D_8010163C_10223C[4];
void func_80102ACC_DA55C_BowserSlots(omObjData *);
void func_80102A70_DA500_BowserSlots(omObjData *);
void func_8010A0B8_E1B48_BowserSlots(void);
void func_80103D84_DB814_BowserSlots(void);
void func_8010475C_DC1EC_BowserSlots(void);
void func_8010A1F4_E1C84_BowserSlots(void);
void func_80103000_DAA90_BowserSlots(void);
void func_80103A9C_DB52C_BowserSlots(s32);
void func_8010B1D4_E2C64_BowserSlots(Vec *);
s32 func_80109C5C_E16EC_BowserSlots(HuSprite_Unk84_Struct *anim, HmfData *hmf, f32 scale, u16 x, u16 y);
extern LogJamCamSave D_8010C078_E3B08_BowserSlots[];
extern s32 D_8010C0C0_E3B50_BowserSlots;
extern s32 D_8010C0C4_E3B54_BowserSlots;
extern Gfx D_8010B9C0_E3450_BowserSlots[];
extern s16 D_800FA1AA_FADAA;
s32 func_80027FA4_28BA4(s32, void *, s32);
extern s16 D_8010C058_E3AE8_BowserSlots;
extern s16 D_8010C05A_E3AEA_BowserSlots;
extern s32 D_8010C040_E3AD0_BowserSlots;
extern void *D_8010C0D0_E3B60_BowserSlots;
extern void *D_8010C174_E3C04_BowserSlots;
extern void *D_8010C170_E3C00_BowserSlots;
extern s16 D_8010C17E_E3C0E_BowserSlots;
extern s16 D_8010C180_E3C10_BowserSlots;
extern s16 D_8010C18E_E3C1E_BowserSlots;
extern omObjData *D_8010C030_E3AC0_BowserSlots;
extern const s16 D_8010BA80_E3510_BowserSlots[];
extern const s16 D_8010BA8C_E351C_BowserSlots[];
extern const s16 D_8010BA9C_E352C_BowserSlots[];

const s16 D_8010BA80_E3510_BowserSlots[] = {0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0};

const s16 D_8010BA8C_E351C_BowserSlots[] = {0x8265, 0x8268, 0x826D, 0x8268, 0x8272, 0x8267, 0};

const s16 D_8010BA9C_E352C_BowserSlots[] = {0x8268, 0x8273, 0x8264, 0x826C, 0x8266, 0x8264, 0x8273, 0x8149, 0x8148, 0};

void func_80102F34_DA9C4_BowserSlots(void);
s32 func_8010A074_E1B04_BowserSlots(s32 arg0);
extern s32 D_8010B7C8_E3258_BowserSlots;
extern s32 D_8010B7CC_E325C_BowserSlots;
void func_80103B4C_DB5DC_BowserSlots(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time);
extern s32 D_8010B7D0_E3260_BowserSlots;
extern s32 D_8010B7D4_E3264_BowserSlots;
extern s32 D_800F8FD0_F9BD0;
extern s32 D_800F8420_F9020;
void func_80103DEC_DB87C_BowserSlots(omObjData *);
extern u8 D_800FDBE0_FE7E0;

void func_80102800_DA290_BowserSlots(void) {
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
    func_800202DC_20EDC(0, 30.0f, 80.0f, 4000.0f);
    func_80103000_DAA90_BowserSlots();
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    D_800FA606_FB206 = 0;
    D_8010C058_E3AE8_BowserSlots = 0;
    D_8010C05A_E3AEA_BowserSlots = 0;
    D_8010C040_E3AD0_BowserSlots = 0;
    D_8010C0D0_E3B60_BowserSlots = func_80027154_27D54(0xB4, D_800FA1AA_FADAA);
    func_800B0EF0_B1AF0(D_8010C0D0_E3B60_BowserSlots, 0, 0xB4);
    D_8010C174_E3C04_BowserSlots = func_80027154_27D54(0x1B0, D_800FA1AA_FADAA);
    func_800B0EF0_B1AF0(D_8010C174_E3C04_BowserSlots, 0, 0x1B0);
    D_8010C170_E3C00_BowserSlots = func_80027154_27D54(0x300, D_800FA1AA_FADAA);
    func_800B0EF0_B1AF0(D_8010C170_E3C00_BowserSlots, 0, 0x300);
    D_8010C17E_E3C0E_BowserSlots = 1;
    D_8010C180_E3C10_BowserSlots = -1;
    D_8010C18E_E3C1E_BowserSlots = -1;
    D_800F8FD0_F9BD0 = 0;
    D_8010C030_E3AC0_BowserSlots = omAddObj(0x20, 0, 0, -1, func_80102A70_DA500_BowserSlots);
    func_8007273C_7333C(D_8010BA80_E3510_BowserSlots, 1);
    func_8007273C_7333C(D_8010BA8C_E351C_BowserSlots, 1);
    func_8007273C_7333C(D_8010BA9C_E352C_BowserSlots, 1);
}

void func_80102A70_DA500_BowserSlots(omObjData *obj) {
    obj->func = func_80102ACC_DA55C_BowserSlots;
    func_8010A0B8_E1B48_BowserSlots();
    func_80103D84_DB814_BowserSlots();
    func_8010475C_DC1EC_BowserSlots();
    func_8010A1F4_E1C84_BowserSlots();
    if (_CheckFlag(0xC) != 0) {
        D_8010C058_E3AE8_BowserSlots = 1;
    }
    PlayMusic(40);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80102ACC_DA55C_BowserSlots);

void func_80102F34_DA9C4_BowserSlots(void) {
    func_80079464_7A064();
    omOvlReturnEx(1);
}

void func_80102F58_DA9E8_BowserSlots(omObjData *obj) {
    if (D_8010B7C8_E3258_BowserSlots != 0) {
        if (D_8010B7C8_E3258_BowserSlots == 1) {
            obj->func = (omObjFunc)func_80102F34_DA9C4_BowserSlots;
        }
        D_8010B7C8_E3258_BowserSlots--;
    } else if (D_801011FC_101DFC == 1 && func_8008F618_90218() == 0) {
        D_8010B7C8_E3258_BowserSlots = 20;
        InitFadeOut(0, D_8010B7C8_E3258_BowserSlots);
        func_800794A8_7A0A8(D_8010B7C8_E3258_BowserSlots);
        func_80079614_7A214(D_8010B7C8_E3258_BowserSlots);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80103000_DAA90_BowserSlots);

void func_801030C0_DAB50_BowserSlots(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd;

    spd = 1.0f;
    switch (D_8010B7CC_E325C_BowserSlots) {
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
                func_80103B4C_DB5DC_BowserSlots(v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            sprintf(D_80101080_101C80, "CAMERA TEST_MODE");
            DrawDebugText(D_8010B7D0_E3260_BowserSlots + 20, D_8010B7D4_E3264_BowserSlots + 80, D_80101080_101C80);
            sprintf(D_80101080_101C80, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
            DrawDebugText(D_8010B7D0_E3260_BowserSlots + 20, D_8010B7D4_E3264_BowserSlots + 88, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
            DrawDebugText(D_8010B7D0_E3260_BowserSlots + 20, D_8010B7D4_E3264_BowserSlots + 96, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ZOOM   %3.3f ", D_800FA610_FB210);
            DrawDebugText(D_8010B7D0_E3260_BowserSlots + 20, D_8010B7D4_E3264_BowserSlots + 104, D_80101080_101C80);
            D_800F8FD0_F9BD0 = 0;
            break;
        case 2:
            if ((D_800F9D24_FA924[0] & 0x100) || (D_800F9D24_FA924[0] & 1)) {
                D_8010B7D0_E3260_BowserSlots++;
            }
            if (D_800F9D24_FA924[0] & 0x202) {
                D_8010B7D0_E3260_BowserSlots--;
            }
            if (D_800F9D24_FA924[0] & 0x404) {
                D_8010B7D4_E3264_BowserSlots++;
            }
            if (D_800F9D24_FA924[0] & 0x808) {
                D_8010B7D4_E3264_BowserSlots--;
            }
            D_800F8420_F9020 = 8;
            sprintf(D_80101080_101C80, "CAMERA TEST_MODE ");
            DrawDebugText(D_8010B7D0_E3260_BowserSlots + 20, D_8010B7D4_E3264_BowserSlots + 80, D_80101080_101C80);
            sprintf(D_80101080_101C80, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
            DrawDebugText(D_8010B7D0_E3260_BowserSlots + 20, D_8010B7D4_E3264_BowserSlots + 88, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
            DrawDebugText(D_8010B7D0_E3260_BowserSlots + 20, D_8010B7D4_E3264_BowserSlots + 96, D_80101080_101C80);
            sprintf(D_80101080_101C80, " ZOOM   %3.3f ", D_800FA610_FB210);
            DrawDebugText(D_8010B7D0_E3260_BowserSlots + 20, D_8010B7D4_E3264_BowserSlots + 104, D_80101080_101C80);
            break;
        default:
            D_800F8FD0_F9BD0 = 1;
            break;
    }
    if (D_8010163C_10223C[0] & 0x10) {
        if (D_8010B7CC_E325C_BowserSlots & 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", D_800FA610_FB210);
        }
        if (++D_8010B7CC_E325C_BowserSlots >= 3) {
            D_8010B7CC_E325C_BowserSlots = 0;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801038FC_DB38C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80103A9C_DB52C_BowserSlots);

void func_80103B4C_DB5DC_BowserSlots(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        func_8010B1D4_E2C64_BowserSlots(&D_800FD474_FE074);
        D_8010C0C0_E3B50_BowserSlots = time - 1;
        D_8010C0C4_E3B54_BowserSlots = time;
        if (x != 65535.0f) {
            D_8010C078_E3B08_BowserSlots[0].center.x = x;
        } else {
            D_8010C078_E3B08_BowserSlots[0].center.x = D_8010274C_10334C.x;
        }
        if (y != 65535.0f) {
            D_8010C078_E3B08_BowserSlots[0].center.y = y;
        } else {
            D_8010C078_E3B08_BowserSlots[0].center.y = D_8010274C_10334C.y;
        }
        if (z != 65535.0f) {
            D_8010C078_E3B08_BowserSlots[0].center.z = z;
        } else {
            D_8010C078_E3B08_BowserSlots[0].center.z = D_8010274C_10334C.z;
        }
        if (rx != 65535.0f) {
            D_8010C078_E3B08_BowserSlots[0].rot.x = rx;
        } else {
            D_8010C078_E3B08_BowserSlots[0].rot.x = D_800FD474_FE074.x;
        }
        if (ry != 65535.0f) {
            D_8010C078_E3B08_BowserSlots[0].rot.y = ry;
        } else {
            D_8010C078_E3B08_BowserSlots[0].rot.y = D_800FD474_FE074.y;
        }
        if (rz != 65535.0f) {
            D_8010C078_E3B08_BowserSlots[0].rot.z = rz;
        } else {
            D_8010C078_E3B08_BowserSlots[0].rot.z = D_800FD474_FE074.z;
        }
        if (zoom != 65535.0f) {
            D_8010C078_E3B08_BowserSlots[0].zoom = zoom;
        } else {
            D_8010C078_E3B08_BowserSlots[0].zoom = D_800FA610_FB210;
        }
        func_80103A9C_DB52C_BowserSlots(1);
    }
}

void func_80103D84_DB814_BowserSlots(void) {
    omObjData *obj;

    func_8000C460_D060();
    func_8000C578_D178(1);
    obj = omAddObj(16, 9, 60, -1, func_80103DEC_DB87C_BowserSlots);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80103DEC_DB87C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80104460_DBEF0_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80104520_DBFB0_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010475C_DC1EC_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80104834_DC2C4_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80104914_DC3A4_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80104BAC_DC63C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80104DDC_DC86C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80105034_DCAC4_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80105088_DCB18_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801054E8_DCF78_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80105568_DCFF8_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80105AE4_DD574_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80105C28_DD6B8_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80105D5C_DD7EC_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80106084_DDB14_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801060A4_DDB34_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801060F0_DDB80_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80106110_DDBA0_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80106148_DDBD8_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80106254_DDCE4_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801063CC_DDE5C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010648C_DDF1C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80106524_DDFB4_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801065D8_DE068_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80106638_DE0C8_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80106750_DE1E0_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801067A4_DE234_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801067DC_DE26C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80106820_DE2B0_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80106B30_DE5C0_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801076EC_DF17C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010770C_DF19C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80107740_DF1D0_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801078F0_DF380_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_801079B8_DF448_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80107BCC_DF65C_BowserSlots);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", D_8010BE08_E3898_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80107D68_DF7F8_BowserSlots);

s32 func_8010879C_E022C_BowserSlots(HuSprite_Unk84_Struct *anim, f32 alpha) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    u32 num;
    s32 size;
    s32 tmem;
    s32 model;
    s32 i;

    start = gfx = func_80027138_27D38(0x10000);
    model = func_80027FA4_28BA4(0x4C1, start, 4);
    hmf = D_800FC834_FD434[model].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    num = func_80109C5C_E16EC_BowserSlots(anim, hmf, 1.0f, 0, 0x64);
    gSPDisplayList(gfx++, osVirtualToPhysical(D_8010B9C0_E3450_BowserSlots));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (anim->unk1A >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        tmem = 0x800;
        if (anim->unk18 == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, anim->unk0C);
        } else {
            gDPLoadTLUT_pal256(gfx++, anim->unk0C);
        }
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        tmem = 0x1000;
    }
    gDPPipeSync(gfx++);
    for (i = 0; i < num; i++) {
        gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->unk08 + tmem * i));
        gDPLoadTextureBlock(gfx++, 0x04000000, G_IM_FMT_CI, G_IM_SIZ_8b,
                            anim->unk00->unk04, anim->unk00->unk06 / num, 0,
                            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x01, osVirtualToPhysical(&hmf->unk44[0][i * 4]));
        gSPVertex(gfx++, 0x01000000, 4, 0);
        gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    }
    gSPClearGeometryMode(gfx++, 0xFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk00[0] = func_80027154_27D54(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk00[0], size);
    func_800271D8_27DD8(start);
    return model;
}

s32 func_80108EE4_E0974_BowserSlots(HuSprite_Unk84_Struct *anim, f32 alpha) {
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
    hmf->unk60->unk50 |= 0x01010000;
    func_800271D8_27DD8(hmf->unk3C);
    hmf->unk3C = func_80027154_27D54(0x14, D_800FA1AA_FADAA);
    func_80109C5C_E16EC_BowserSlots(anim, hmf, 1.0f, 0, 0x1E);
    gSPDisplayList(gfx++, osVirtualToPhysical(D_8010B9C0_E3450_BowserSlots));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (anim->unk1A >= 2) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    } else {
        if (anim->unk18 & 0x8000) {
            gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        }
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    }
    gDPPipeSync(gfx++);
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
    hmf->unk3C->unk00[0] = hmf->unk3C->unk10 = func_80027154_27D54(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk00[0], size);
    func_800271D8_27DD8(start);
    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        gfx = hmf->unk3C->unk00[i + 1] = func_80027154_27D54(0x100, hmf->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
        gSPEndDisplayList(gfx++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[D_800FDBE0_FE7E0 + 1];
    return model;
}

void func_80109AF8_E1588_BowserSlots(u16 modelId, HuSprite_Unk84_Struct *arg1, u16 arg2) {
    HmfModel *model = &D_800FC834_FD434[modelId];
    HmfData *temp_s2 = model->hmf;
    Gfx *temp_s0 = temp_s2->unk3C->unk00[D_800FDBE0_FE7E0 + 1];

    temp_s2->unk3C->unk00[0] = temp_s0;
    gDPPipeSync(&temp_s0[0]);
    gSPSegment(&temp_s0[1], 0x04, osVirtualToPhysical(arg1->unk00[arg2].unk00));
    gSPDisplayList(&temp_s0[2], osVirtualToPhysical(temp_s2->unk3C->unk10));
    gDPPipeSync(&temp_s0[3]);
    gSPEndDisplayList(&temp_s0[4]);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80109BC8_E1658_BowserSlots);

s32 func_80109C5C_E16EC_BowserSlots(HuSprite_Unk84_Struct *anim, HmfData *hmf, f32 scale, u16 x, u16 y) {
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

s32 func_8010A074_E1B04_BowserSlots(s32 arg0) {
    s16 temp_s1;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s1 = SprAnimRead(temp_v0);
    DataClose(temp_v0);
    return temp_s1 & 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010A0B8_E1B48_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010A0EC_E1B7C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010A138_E1BC8_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010A1F4_E1C84_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010A3CC_E1E5C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010A53C_E1FCC_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010B148_E2BD8_BowserSlots);

void func_8010B1D4_E2C64_BowserSlots(Vec *rot) {
    if (rot->x >= 360.0) {
        rot->x -= 360.0;
    } else if (rot->x < 0.0) {
        rot->x += 360.0;
    }
    if (rot->y >= 360.0) {
        rot->y -= 360.0;
    } else if (rot->y < 0.0) {
        rot->y += 360.0;
    }
    if (rot->z >= 360.0) {
        rot->z -= 360.0;
    } else if (rot->z < 0.0) {
        rot->z += 360.0;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010B2FC_E2D8C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010B38C_E2E1C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010B43C_E2ECC_BowserSlots);

void func_8010B60C_E309C_BowserSlots(HuMtx4F mtx, f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    *out++ = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    *out = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}
