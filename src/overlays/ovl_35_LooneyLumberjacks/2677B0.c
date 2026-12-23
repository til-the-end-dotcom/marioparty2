#include "common.h"
#include "types.h"
#include "game/mgplayer.h"

typedef struct LogJamCamSave {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
} LogJamCamSave;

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
void func_8000C460_D060(void);
void func_80106C0C_26BBBC_LooneyLumberjacks(omObjData *object);
void func_8000C578_D178(u8 groupId);
s32 func_80107D50_26CD00_LooneyLumberjacks(s32 arg0);
void func_801088FC_26D8AC_LooneyLumberjacks(f32 *from, f32 *to, f32 *out, f32 t);
f64 func_800B0D98_B1998(f64, f64);
f32 func_801089C0_26D970_LooneyLumberjacks(f32, f32, f32);
f32 func_8010C49C_log_jam(f32 arg0, f32 arg1, f32 arg2);
f32 func_8010C4B4_log_jam(f32 a, f32 b, f32 c);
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80102800_2677B0_LooneyLumberjacks);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", D_8010AA60_26FA10_LooneyLumberjacks);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", D_8010AA6C_26FA1C_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80102A68_267A18_LooneyLumberjacks);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80103A88_268A38_LooneyLumberjacks);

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

void func_80106C0C_26BBBC_LooneyLumberjacks(omObjData *object) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80109164_26E114_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_80109D94_26ED44_LooneyLumberjacks);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_8010A014_26EFC4_LooneyLumberjacks);

void func_8010A1E4_26F194_LooneyLumberjacks(s8 r, s8 g, s8 b) {
    D_8010AFA8_26FF58_LooneyLumberjacks[0] = r;
    D_8010AFA8_26FF58_LooneyLumberjacks[1] = g;
    D_8010AFA8_26FF58_LooneyLumberjacks[2] = b;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_35_LooneyLumberjacks/2677B0", func_8010A1FC_26F1AC_LooneyLumberjacks);
