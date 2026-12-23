#include "common.h"
#include "types.h"
#include "game/mgplayer.h"

extern u16 D_8010163C_10223C[4];

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_80112440_F3680_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_8011244C_F368C_RollOutTheBarrels);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", D_8011245C_F369C_RollOutTheBarrels);

typedef struct LogJamCamSave {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
} LogJamCamSave;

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
void func_8010BF6C_slot_synch(s32 camIndex);
f32 func_8010C384_slot_synch(f32, f32, f32);
f32 func_8010C39C_slot_synch(f32 a, f32 b, f32 c);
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
extern RrSave30 *D_80111B50_rockin_raceway;
extern s16 D_80111B54_rockin_raceway;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_80102800_E3A40_RollOutTheBarrels);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_801039F0_E4C30_RollOutTheBarrels);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010EBE8_EFE28_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010F81C_F0A5C_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010FA9C_F0CDC_RollOutTheBarrels);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_02_RollOutTheBarrels/E3A40", func_8010FC44_F0E84_RollOutTheBarrels);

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
