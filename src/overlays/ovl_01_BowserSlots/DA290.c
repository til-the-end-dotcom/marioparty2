#include "common.h"
#include "types.h"
#include "game/mgplayer.h"

extern u16 D_8010163C_10223C[4];

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", D_8010BA80_E3510_BowserSlots);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", D_8010BA8C_E351C_BowserSlots);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", D_8010BA9C_E352C_BowserSlots);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80102800_DA290_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80102A70_DA500_BowserSlots);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80103B4C_DB5DC_BowserSlots);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010879C_E022C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80108EE4_E0974_BowserSlots);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_80109C5C_E16EC_BowserSlots);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010B1D4_E2C64_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010B2FC_E2D8C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010B38C_E2E1C_BowserSlots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_01_BowserSlots/DA290", func_8010B43C_E2ECC_BowserSlots);

void func_8010B60C_E309C_BowserSlots(HuMtx4F mtx, f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    *out++ = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    *out = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}
