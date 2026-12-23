#include "common.h"
#include "game/mgmode.h"
#include "types.h"

extern s16 D_801148A0_391550_name_5B;
extern s16 D_8011473C_3913EC_name_5B;
extern u16 D_80113A1C_3906CC_name_5B;
extern u16 D_80113A1E_3906CE_name_5B;
extern s16 D_80113A22_3906D2_name_5B;
extern MgmodePair *D_80113A14_3906C4_name_5B;
extern s16 D_80113A20_3906D0_name_5B;

void func_8001A6BC_1B2BC(u16, s16);
void func_801091EC_385E9C_name_5B(void);
void func_80109374_386024_name_5B(s32*);
void func_80025830_26430(f32 (*)[4], f32, f32, f32);
void func_80025884_26484(f32 (*)[4], f32, f32, f32);
void func_80025BA4_267A4(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);
extern u16 D_80112690_38F340_name_5B;
extern s16 D_8011269A_38F34A_name_5B;
extern s16 D_80113A1A_3906CA_name_5B;
void func_80109408_3860B8_name_5B(omObjData *);
void func_8010A1E4_386E94_name_5B(ModelPose *, s16, s16);
extern s16 D_80114758_391408_name_5B[];
extern s16 D_801147D0_391480_name_5B[];
extern f32 D_800FA5BC_FB1BC[];
extern f32 D_80101078_101C78;
extern f32 D_800F8410_F9010;
extern u16 D_8010163C_10223C[4];
extern Vec D_80114744_3913F4_name_5B;
extern f32 D_80112694_38F344_name_5B;
extern f32 D_8011485C_39150C_name_5B;
extern f32 D_80114858_391508_name_5B;
extern s8 D_80112698_38F348_name_5B;
extern Vec D_80114844_3914F4_name_5B;
extern Vec D_80114864_391514_name_5B;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80102830_37F4E0_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80102BD0_37F880_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80102C34_37F8E4_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80102C88_37F938_name_5B);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", D_801138AC_39055C_name_5B);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", jtbl_801138B0_390560_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80103984_380634_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_801039BC_38066C_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80103A94_380744_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80103B54_380804_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80103EB4_380B64_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80104300_380FB0_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80105410_3820C0_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80105530_3821E0_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010607C_382D2C_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80106868_383518_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_801068C4_383574_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80106D2C_3839DC_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80107748_3843F8_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_801085A8_385258_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_801086E0_385390_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80108788_385438_name_5B);

void func_80108F18_385BC8_name_5B(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    D_8011473C_3913EC_name_5B = 0;
    D_801148A0_391550_name_5B = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(0x900F8), 0, 1);
    func_8001A788_1B388(D_801148A0_391550_name_5B, 1);
    espPosSet(D_801148A0_391550_name_5B, 160, 120);
    espDispOff(D_801148A0_391550_name_5B);
    D_80113A1C_3906CC_name_5B = 160;
    D_80113A1E_3906CE_name_5B = 120;
    D_80113A20_3906D0_name_5B = 10;
    omAddPrcObj(func_801091EC_385E9C_name_5B, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (D_8011473C_3913EC_name_5B != 0) {
            if (prev != D_80113A22_3906D2_name_5B && D_80113A22_3906D2_name_5B != -1) {
                if ((s16)D_80113A14_3906C4_name_5B[D_80113A22_3906D2_name_5B].unk00 != (s16)D_80113A1C_3906CC_name_5B || (s16)D_80113A14_3906C4_name_5B[D_80113A22_3906D2_name_5B].unk02 != (s16)D_80113A1E_3906CE_name_5B) {
                    x0 = D_80113A1C_3906CC_name_5B;
                    y0 = D_80113A1E_3906CE_name_5B;
                    dx = D_80113A14_3906C4_name_5B[D_80113A22_3906D2_name_5B].unk00 - D_80113A1C_3906CC_name_5B;
                    dy = D_80113A14_3906C4_name_5B[D_80113A22_3906D2_name_5B].unk02 - D_80113A1E_3906CE_name_5B;
                    for (i = 1; i <= D_80113A20_3906D0_name_5B; i++) {
                        s = func_800B83C0_B8FC0(90.0f / D_80113A20_3906D0_name_5B * i);
                        D_80113A1C_3906CC_name_5B = (s16)(x0 + dx * s);
                        D_80113A1E_3906CE_name_5B = (s16)(y0 + dy * s);
                        espPosSet(D_801148A0_391550_name_5B, D_80113A1C_3906CC_name_5B, D_80113A1E_3906CE_name_5B);
                        HuPrcVSleep();
                    }
                }
                prev = D_80113A22_3906D2_name_5B;
            }
        } else {
            prev = D_80113A22_3906D2_name_5B;
        }
        espPosSet(D_801148A0_391550_name_5B, D_80113A1C_3906CC_name_5B, D_80113A1E_3906CE_name_5B);
    }
}

void func_801091EC_385E9C_name_5B(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == D_8011473C_3913EC_name_5B) {
            continue;
        }
        if (D_8011473C_3913EC_name_5B != 0) {
            espDispOn(D_801148A0_391550_name_5B);
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_801148A0_391550_name_5B, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_801148A0_391550_name_5B, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(D_801148A0_391550_name_5B);
        }
        prev = D_8011473C_3913EC_name_5B;
    }
}

void func_8010933C_385FEC_name_5B(s16 index) {
    D_80113A1C_3906CC_name_5B = D_80113A14_3906C4_name_5B[index].unk00;
    D_80113A1E_3906CE_name_5B = D_80113A14_3906C4_name_5B[index].unk02;
    D_80113A22_3906D2_name_5B = index;
}

/* Set pointer to swapchain task's ucode addresses */
void func_80109374_386024_name_5B(s32 *uCodeAdresses) {
    D_80113A14_3906C4_name_5B = uCodeAdresses;
}

void func_80109380_386030_name_5B(s16 arg0) {
    D_80113A20_3906D0_name_5B = arg0;
}

void func_8010938C_38603C_name_5B(s16 arg0) {
    D_80113A22_3906D2_name_5B = arg0;
}

void func_80109398_386048_name_5B(omObjData *obj) {
    if (D_80112690_38F340_name_5B != 0 || D_801011FC_101DFC != 0) {
        if (D_8011269A_38F34A_name_5B == 0) {
            InitFadeOut(D_80113A1A_3906CA_name_5B, 8);
            func_800794A8_7A0A8(15);
        }
        obj->func = func_80109408_3860B8_name_5B;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80109408_3860B8_name_5B);

void func_801094F8_3861A8_name_5B(omObjData *obj) {
    f32 spd;
    f32 rx;
    f32 ry;
    f32 len;
    f32 s;

    if (D_800F9D24_FA924[1] & 0x20) {
        D_800FA610_FB210 = (D_800F9D24_FA924[0] & 0x2000) ? D_800FA610_FB210 + 30.0f : D_800FA610_FB210 + 10.0f;
    }
    if ((D_800F9D24_FA924[1] & 0x10) && D_800FA610_FB210 - 10.0f != 0.0f) {
        D_800FA610_FB210 = (D_800F9D24_FA924[1] & 0x2000) ? D_800FA610_FB210 - 30.0f : D_800FA610_FB210 - 10.0f;
    }
    rx = D_80114744_3913F4_name_5B.x;
    ry = D_80114744_3913F4_name_5B.y;
    spd = (D_800F9D24_FA924[1] & 0x2000) ? 5.0f : 2.0f;
    ry += (-D_800F870C_F930C[1] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    D_80114744_3913F4_name_5B.y = ry;
    rx += (s8)(D_800FDC94_FE894[1] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    D_80114744_3913F4_name_5B.x = rx;
    D_800FD474_FE074.x = (s16)D_80114744_3913F4_name_5B.x;
    D_800FD474_FE074.y = (s16)D_80114744_3913F4_name_5B.y;
    spd = (D_800F9D24_FA924[1] & 0x2000) ? 10.0f : 2.0f;
    if (D_800F9D24_FA924[1] & 0x800) {
        D_8010274C_10334C.x += func_800B83C0_B8FC0(ry) * func_800B83C0_B8FC0(rx) * -spd;
        D_8010274C_10334C.y += func_800B7890_B8490(rx) * -spd;
        D_8010274C_10334C.z += func_800B7890_B8490(ry) * func_800B83C0_B8FC0(rx) * -spd;
    } else if (D_800F9D24_FA924[1] & 0x400) {
        D_8010274C_10334C.x += func_800B83C0_B8FC0(ry) * func_800B83C0_B8FC0(rx) * spd;
        D_8010274C_10334C.y += func_800B7890_B8490(rx) * spd;
        D_8010274C_10334C.z += func_800B7890_B8490(ry) * func_800B83C0_B8FC0(rx) * spd;
    } else if (D_800F9D24_FA924[1] & 0x200) {
        rx = D_800C9B80_CA780->pos.z - D_8010274C_10334C.z;
        s = -(D_800C9B80_CA780->pos.x - D_8010274C_10334C.x);
        len = 1.0f / func_800B1830_B2430(rx * rx + s * s);
        D_8010274C_10334C.x += rx * len * spd;
        D_8010274C_10334C.y += 0.0f;
        D_8010274C_10334C.z += s * len * spd;
    } else if (D_800F9D24_FA924[1] & 0x100) {
        rx = -(D_800C9B80_CA780->pos.z - D_8010274C_10334C.z);
        s = D_800C9B80_CA780->pos.x - D_8010274C_10334C.x;
        len = 1.0f / func_800B1830_B2430(rx * rx + s * s);
        D_8010274C_10334C.x += rx * len * spd;
        D_8010274C_10334C.y += 0.0f;
        D_8010274C_10334C.z += s * len * spd;
    }
    if (D_800F9D24_FA924[1] & 2) {
        D_80112694_38F344_name_5B += 1.0f;
    }
    if (D_800F9D24_FA924[1] & 1) {
        D_80112694_38F344_name_5B -= 1.0f;
    }
    func_800202DC_20EDC(0, D_80112694_38F344_name_5B, D_8011485C_39150C_name_5B, D_80114858_391508_name_5B);
    if (D_8010163C_10223C[1] & 0x4000) {
        osSyncPrintf("CRot   (%f,%f,%f)\n", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
        osSyncPrintf("Center (%f,%f,%f)\n", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
        osSyncPrintf("CZoom  %f CFovy %f\n", D_800FA610_FB210, D_80112694_38F344_name_5B);
    }
}

void func_80109B1C_3867CC_name_5B(void) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    while (TRUE) {
        if (D_80112698_38F348_name_5B == 0) {
            rx = D_800FD474_FE074.x;
            ry = D_800FD474_FE074.y;
            rz = D_800FD474_FE074.z;
            pos.x = D_8010274C_10334C.x + func_800B83C0_B8FC0(ry) * func_800B7890_B8490(rx) * D_800FA610_FB210;
            pos.y = -func_800B83C0_B8FC0(rx) * D_800FA610_FB210 + D_8010274C_10334C.y;
            pos.z = func_800B7890_B8490(ry) * func_800B7890_B8490(rx) * D_800FA610_FB210 + D_8010274C_10334C.z;
            at.x = D_8010274C_10334C.x;
            at.y = D_8010274C_10334C.y;
            at.z = D_8010274C_10334C.z;
            ux = func_800B83C0_B8FC0(ry) * func_800B83C0_B8FC0(rx);
            uy = func_800B7890_B8490(rx);
            uz = func_800B7890_B8490(ry) * func_800B83C0_B8FC0(rx);
            dx = at.x - pos.x;
            dy = at.y - pos.y;
            dz = at.z - pos.z;
            len = func_800B1830_B2430(dx * dx + dy * dy + dz * dz);
            dx /= len;
            dy /= len;
            dz /= len;
            up.x = MS_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MS_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MS_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = D_80114844_3914F4_name_5B;
            at = D_80114864_391514_name_5B;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
        }
        D_800FA5BC_FB1BC[0] = pos.x;
        D_800FA5BC_FB1BC[1] = pos.z;
        D_800FA5BC_FB1BC[-1] = D_800FD474_FE074.y;
        D_800FA5BC_FB1BC[2] = D_800C9B80_CA780->fov;
        D_800FA5BC_FB1BC[3] = D_80101078_101C78;
        D_800FA5BC_FB1BC[4] = D_800F8410_F9010;
        func_80020260_20E60(0, &pos, &at, &up);
        func_800203DC_20FDC(0);
        HuPrcVSleep();
    }
}

void func_8010A0F0_386DA0_name_5B(ModelPose *poses) {
    ModelPose *pose = poses;
    s16 model;
    s16 i;

    for (i = 0; pose->file != -1; pose++, i++) {
        model = func_80018A98_19698(pose->file, pose->attr | 0x288);
        D_80114758_391408_name_5B[i] = model;
        func_8010A1E4_386E94_name_5B(poses, i, model);
        D_801147D0_391480_name_5B[i] = func_80029E14_2AA14(model);
        if (D_801147D0_391480_name_5B[i] != -1) {
            func_80029E80_2AA80(model, -1, pose->motAttr);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010A1E4_386E94_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010A53C_3871EC_name_5B);

void func_8010A7F4_3874A4_name_5B(s16 mdl, Vec *out, f32 (*hook)[4]) {
    f32 mtx[4][4];
    f32 res[4][4];
    HmfModel *m;

    m = &D_800FC834_FD434[mdl];
    func_800B1F50_B2B50(mtx, m->pos.x, m->pos.y, m->pos.z);
    func_80025884_26484(mtx, m->rot.x, m->rot.y, m->rot.z);
    func_80025830_26430(mtx, m->scale.x, m->scale.y, m->scale.z);
    func_80025BA4_267A4(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010A8F4_3875A4_name_5B);
