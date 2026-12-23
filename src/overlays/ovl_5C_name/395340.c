#include "common.h"
#include "types.h"
#include "game/sprite.h"
#include "game/hvq.h"
#include "game/board.h"

#define MG_ROT_X(x,y,z,a,vx,vy,vz) ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * func_800B7890_B8490(a)) + (vy) * ((x) * (y) * (1.0f - func_800B7890_B8490(a)) - (z) * func_800B83C0_B8FC0(a)) + (vz) * ((x) * (z) * (1.0f - func_800B7890_B8490(a)) + (y) * func_800B83C0_B8FC0(a)))
#define MG_ROT_Y(x,y,z,a,vx,vy,vz) ((vx) * ((x) * (y) * (1.0f - func_800B7890_B8490(a)) + (z) * func_800B83C0_B8FC0(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * func_800B7890_B8490(a)) + (vz) * ((y) * (z) * (1.0f - func_800B7890_B8490(a)) - (x) * func_800B83C0_B8FC0(a)))
#define MG_ROT_Z(x,y,z,a,vx,vy,vz) ((vx) * ((x) * (z) * (1.0f - func_800B7890_B8490(a)) - (y) * func_800B83C0_B8FC0(a)) + (vy) * ((y) * (z) * (1.0f - func_800B7890_B8490(a)) + (x) * func_800B83C0_B8FC0(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * func_800B7890_B8490(a)))
typedef struct MgmodePair {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} MgmodePair;

typedef struct SharksModelPose {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 attr;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 motAttr;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ Vec rot;
    /* 0x1C */ Vec scale;
} SharksModelPose;

typedef struct SharksPathPoint2 {
    /* 0x00 */ Vec rot;
    /* 0x0C */ s32 unk_0C[4];
} SharksPathPoint2;

typedef struct MenuModel {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 flags;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 scene;
    /* 0x10 */ s32 unk_10[6];
} MenuModel;

extern s16 D_80112424_3A02E4_name_5C;
extern s16 D_80112F38_3A0DF8_name_5C;
extern s16 D_80112374_3A0234_name_5C;
extern MgmodePair *D_80112370_3A0230_name_5C;
extern s16 D_80112376_3A0236_name_5C;
extern s16 D_8011237A_3A023A_name_5C;
extern s16 D_80112378_3A0238_name_5C;
extern s16 D_8011237C_3A023C_name_5C;
extern s16 D_8011237E_3A023E_name_5C;
extern u16 *D_80112384_3A0244_name_5C[3];
extern void *D_80112390_3A0250_name_5C;
extern s8 D_80111C44_39FB04_name_5C;
extern Vec D_80112FA0_3A0E60_name_5C;
extern Vec D_80112F2C_3A0DEC_name_5C;
extern f32 D_800FA5BC_FB1BC[];
extern f32 D_80101078_101C78;
extern f32 D_800F8410_F9010;
extern s16 D_80112F60_3A0E20_name_5C[];
extern s16 D_80112380_3A0240_name_5C;
extern s16 D_80112498_3A0358_name_5C[];
extern f32 D_80111C40_39FB00_name_5C;
extern f32 D_80112F24_3A0DE4_name_5C;
extern f32 D_80112F54_3A0E14_name_5C;
// "CRot   (%f,%f,%f)\n"
// "Center (%f,%f,%f)\n"
// "CZoom  %f CFovy %f\n"
extern Vec D_801129F4_3A08B4_name_5C;
extern u16 D_8010163C_10223C[];
extern s16 D_80112428_3A02E8_name_5C[];
extern s16 D_80112440_3A0300_name_5C[];
extern Vec D_80112A04_3A08C4_name_5C;
extern s16 D_80112366_3A0226_name_5C;
extern s16 D_801124D6_3A0396_name_5C;
extern s16 D_80112368_3A0228_name_5C;
extern s16 D_80113028_3A0EE8_name_5C;
extern s16 D_801106D0_39E590_name_5C;
extern SharksPathPoint2 *D_801129F0_3A08B0_name_5C;

void func_801098E4_3977A4_name_5C(s16 camera, Vec *pos, Vec *out);

void func_8001A6BC_1B2BC(u16, s16);
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);
void func_80025884_26484(f32 (*)[4], f32, f32, f32);
void func_80025830_26430(f32 (*)[4], f32, f32, f32);
void func_80025BA4_267A4(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_801095F0_3974B0_name_5C(SharksModelPose *poses, s16 index, s16 model);
void func_80108758_396618_name_5C(void);
s16 func_80029E14_2AA14(s16);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/395340", func_80107480_395340_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/395340", func_80107660_395520_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/395340", func_80107F28_395DE8_name_5C);

void func_801084C4_396384_name_5C(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    D_80112424_3A02E4_name_5C = 0;
    D_80112F38_3A0DF8_name_5C = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(0x900F8), 0, 1);
    func_8001A788_1B388(D_80112F38_3A0DF8_name_5C, 1);
    espPosSet(D_80112F38_3A0DF8_name_5C, 0xA0, 0x78);
    espDispOff(D_80112F38_3A0DF8_name_5C);
    D_80112374_3A0234_name_5C = 0xA0;
    D_80112376_3A0236_name_5C = 0x78;
    D_80112378_3A0238_name_5C = 10;
    omAddPrcObj(func_80108758_396618_name_5C, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (D_80112424_3A02E4_name_5C != 0) {
            if (prev != D_8011237A_3A023A_name_5C && D_8011237A_3A023A_name_5C != -1) {
                x0 = D_80112374_3A0234_name_5C;
                y0 = D_80112376_3A0236_name_5C;
                dx = D_80112370_3A0230_name_5C[D_8011237A_3A023A_name_5C].unk00 - D_80112374_3A0234_name_5C;
                dy = D_80112370_3A0230_name_5C[D_8011237A_3A023A_name_5C].unk02 - D_80112376_3A0236_name_5C;
                for (i = 1; i <= D_80112378_3A0238_name_5C; i++) {
                    s = func_800B83C0_B8FC0(90.0f / D_80112378_3A0238_name_5C * i);
                    D_80112374_3A0234_name_5C = x0 + dx * s;
                    D_80112376_3A0236_name_5C = y0 + dy * s;
                    espPosSet(D_80112F38_3A0DF8_name_5C, D_80112374_3A0234_name_5C, D_80112376_3A0236_name_5C);
                    HuPrcVSleep();
                }
                prev = D_8011237A_3A023A_name_5C;
            }
        } else {
            prev = D_8011237A_3A023A_name_5C;
        }
        espPosSet(D_80112F38_3A0DF8_name_5C, D_80112374_3A0234_name_5C, D_80112376_3A0236_name_5C);
    }
}

void func_80108758_396618_name_5C(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == D_80112424_3A02E4_name_5C) {
            continue;
        }
        if (D_80112424_3A02E4_name_5C != 0) {
            espDispOn(D_80112F38_3A0DF8_name_5C);
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_80112F38_3A0DF8_name_5C, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_80112F38_3A0DF8_name_5C, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(D_80112F38_3A0DF8_name_5C);
        }
        prev = D_80112424_3A02E4_name_5C;
    }
}

void func_801088A8_396768_name_5C(s16 index) {
    D_80112374_3A0234_name_5C = D_80112370_3A0230_name_5C[index].unk00;
    D_80112376_3A0236_name_5C = D_80112370_3A0230_name_5C[index].unk02;
    D_8011237A_3A023A_name_5C = index;
}

void func_801088E0_3967A0_name_5C(MgmodePair *arg0) {
    D_80112370_3A0230_name_5C = arg0;
}

void func_801088EC_3967AC_name_5C(s16 arg0) {
    D_80112378_3A0238_name_5C = arg0;
}

void func_801088F8_3967B8_name_5C(s16 arg0) {
    D_8011237A_3A023A_name_5C = arg0;
}

void func_80108904_3967C4_name_5C(void) {
    f32 spd;
    f32 rx;
    f32 ry;
    f32 len;
    f32 s;

    if (D_800F9D24_FA924[1] & 4) {
        D_800FA610_FB210 = (D_800F9D24_FA924[0] & 0x2000) ? D_800FA610_FB210 + 30.0f : D_800FA610_FB210 + 10.0f;
    }
    if ((D_800F9D24_FA924[1] & 8) && D_800FA610_FB210 - 10.0f != 0.0f) {
        D_800FA610_FB210 = (D_800F9D24_FA924[1] & 0x2000) ? D_800FA610_FB210 - 30.0f : D_800FA610_FB210 - 10.0f;
    }
    rx = D_801129F4_3A08B4_name_5C.x;
    ry = D_801129F4_3A08B4_name_5C.y;
    spd = (D_800F9D24_FA924[1] & 0x2000) ? 5.0f : 2.0f;
    ry += (-D_800F870C_F930C[1] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    D_801129F4_3A08B4_name_5C.y = ry;
    rx += (s8)(D_800FDC94_FE894[1] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    D_801129F4_3A08B4_name_5C.x = rx;
    D_800FD474_FE074.x = (s16)D_801129F4_3A08B4_name_5C.x;
    D_800FD474_FE074.y = (s16)D_801129F4_3A08B4_name_5C.y;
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
        D_80111C40_39FB00_name_5C += 1.0f;
    }
    if (D_800F9D24_FA924[1] & 1) {
        D_80111C40_39FB00_name_5C -= 1.0f;
    }
    func_800202DC_20EDC(0, D_80111C40_39FB00_name_5C, D_80112F24_3A0DE4_name_5C, D_80112F54_3A0E14_name_5C);
    if (D_8010163C_10223C[1] & 0x4000) {
        osSyncPrintf("CRot   (%f,%f,%f)\n", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
        osSyncPrintf("Center (%f,%f,%f)\n", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
        osSyncPrintf("CZoom  %f CFovy %f\n", D_800FA610_FB210, D_80111C40_39FB00_name_5C);
    }
}

void func_80108F28_396DE8_name_5C(void) {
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
        if (D_80111C44_39FB04_name_5C == 0) {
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
            up.x = MG_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MG_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MG_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = D_80112FA0_3A0E60_name_5C;
            at = D_80112F2C_3A0DEC_name_5C;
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

void func_801094FC_3973BC_name_5C(SharksModelPose *poses) {
    SharksModelPose *pose = poses;
    s16 model;
    s16 i;

    for (i = 0; pose->file != -1; pose++, i++) {
        model = func_80018A98_19698(pose->file, pose->attr | 0x288);
        D_80112F60_3A0E20_name_5C[i] = model;
        func_801095F0_3974B0_name_5C(poses, i, model);
        D_80112498_3A0358_name_5C[i] = func_80029E14_2AA14(model);
        if (D_80112498_3A0358_name_5C[i] != -1) {
            func_80029E80_2AA80(model, -1, pose->motAttr);
        }
    }
}

void func_801095F0_3974B0_name_5C(SharksModelPose *poses, s16 index, s16 model) {
    SharksModelPose *pose = &poses[index];

    func_80029714_2A314(model, pose->rot.x * 5.0f * 0.5f, pose->rot.y * 5.0f * 0.5f, pose->rot.z * 5.0f * 0.5f);
    func_8002979C_2A39C(model, pose->scale.x, pose->scale.y, pose->scale.z);
    func_800297E8_2A3E8(model, 0.5f, 0.5f, 0.5f);
}

void func_801096BC_39757C_name_5C(MenuModel *models, s16 scene) {
    s32 i;

    for (i = 0; models->file != -1; models++, i++) {
        if (models->scene == scene && !(models->flags & 4) && D_800FC834_FD434[D_80112F60_3A0E20_name_5C[(s16)i]].hmf->unk14 != 0) {
            func_800298A4_2A4A4(D_80112F60_3A0E20_name_5C[(s16)i], 4, 0);
        } else {
            func_800298A4_2A4A4(D_80112F60_3A0E20_name_5C[(s16)i], 4, 4);
        }
    }
}

void func_801097A4_397664_name_5C(s16 model, Vec *out, f32 (*mtx)[4]) {
    f32 xform[4][4];
    f32 world[4][4];
    HmfModel *m;

    m = &D_800FC834_FD434[model];
    func_800B1F50_B2B50(xform, m->pos.x, m->pos.y, m->pos.z);
    func_80025884_26484(xform, m->rot.x, m->rot.y, m->rot.z);
    func_80025830_26430(xform, m->scale.x, m->scale.y, m->scale.z);
    func_80025BA4_267A4(mtx, xform, world);
    out->x = world[0][0] + world[1][0] + world[2][0] + world[3][0];
    out->y = world[0][1] + world[1][1] + world[2][1] + world[3][1];
    out->z = world[0][2] + world[1][2] + world[2][2] + world[3][2];
}

void func_801098A4_397764_name_5C(s16 model, Vec *out, f32 (*mtx)[4]) {
    Vec pos;

    func_801097A4_397664_name_5C(model, &pos, mtx);
    func_801098E4_3977A4_name_5C(0, &pos, out);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/395340", func_801098E4_3977A4_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/395340", func_80109BEC_397AAC_name_5C);

s16 func_80109EA4_397D64_name_5C(void) {
    s16 sprGrp;
    s16 i;

    D_8011237C_3A023C_name_5C = func_8001A2F8_1AEF8(0x900C9);
    sprGrp = func_8001AAAC_1B6AC(D_8011237C_3A023C_name_5C, 0, 1);
    D_8011237E_3A023E_name_5C = sprGrp;
    for (i = 0; i < ARRAY_COUNT(D_80112384_3A0244_name_5C); i++) {
        D_80112384_3A0244_name_5C[i] = func_80027154_27D54(0x6000, 0x7918);
    }
    D_80112390_3A0250_name_5C = func_80082550_83150(D_800F93FC_F9FFC[sprGrp].unk04, 0)->unk_84->unk00->unk00;
    D_80112380_3A0240_name_5C = 0;
    espDispOff(sprGrp);
    return sprGrp;
}

void func_80109F9C_397E5C_name_5C(s16 arg0) {
    HvqImageHeader *imageData;
    HvqFileHeader *decodeData;
    u8 *workBuffer;

    imageData = DataRead(arg0 | 0xB0000);
    decodeData = DataRead((arg0 + 1) | 0xB0000);
    func_80096C10_97810(0xFF);
    func_80096708_97308(decodeData);
    workBuffer = HuMemMemoryAllocPerm(0xC00);
    func_80096188_96D88(imageData, D_80112384_3A0244_name_5C[D_80112380_3A0240_name_5C], 0x80, workBuffer);
    HuMemMemoryFreePerm(workBuffer);
    DataClose(imageData);
    DataClose(decodeData);
    func_80082550_83150(D_800F93FC_F9FFC[D_8011237E_3A023E_name_5C].unk04, 0)->unk_84->unk00->unk00 =
        D_80112384_3A0244_name_5C[D_80112380_3A0240_name_5C];
    D_80112380_3A0240_name_5C++;
    if (D_80112380_3A0240_name_5C >= ARRAY_COUNT(D_80112384_3A0244_name_5C)) {
        D_80112380_3A0240_name_5C = 0;
    }
    espDispOn(D_8011237E_3A023E_name_5C);
}

void func_8010A0D0_397F90_name_5C(void) {
    s16 i;

    func_80082550_83150(D_800F93FC_F9FFC[D_8011237E_3A023E_name_5C].unk04, 0)->unk_84->unk00->unk00 = D_80112390_3A0250_name_5C;
    func_8001AC44_1B844(D_8011237E_3A023E_name_5C);
    SprAnimKill(D_8011237C_3A023C_name_5C);
    for (i = 0; i < ARRAY_COUNT(D_80112384_3A0244_name_5C); i++) {
        func_800271D8_27DD8(D_80112384_3A0244_name_5C[i]);
    }
}
