#include "common.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"

typedef struct UnkTiltWork {
    /* 0x00 */ char unk00[0x9C];
    /* 0x9C */ Vec tilt;
} UnkTiltWork;

extern f32 D_800FA5BC_FB1BC[];
extern u8 D_800BF794_C0394;
extern u8 D_800BF798_C0398;
extern f32 D_800BF7A4_C03A4;
extern f32 D_800F94A0_FA0A0;
extern f32 D_80101308_101F08;
extern s32 D_800F9D30_FA930[];
extern u16 D_800FA606_FB206;
extern f32 D_800BF7C0_C03C0;
extern f32 D_800BF7C4_C03C4;
extern f32 D_800BF7C8_C03C8;
extern f32 D_800BF7CC_C03CC;
extern f32 D_800BF7D8_C03D8;
extern f32 D_8010105C_101C5C;
extern f32 D_80101300_101F00;
extern omObjData *D_800F9CE0_FA8E0[];
extern const s16 D_80108CB0_238600_SkateboardScamper[];
extern s32 D_80108B68_2384B8_SkateboardScamper;
extern s32 D_80108B74_2384C4_SkateboardScamper;
extern s32 D_80108B6C_2384BC_SkateboardScamper;
extern s32 D_80108B70_2384C0_SkateboardScamper;
extern s32 D_80108B78_2384C8_SkateboardScamper;
extern s32 D_80108B7C_2384CC_SkateboardScamper;

f32 func_800023CC_2FCC(omObjData *, f32, f32, f32, Vec *);
void func_80005110_5D10(void);
void func_80006F34_7B34(omObjData *, f32 *, f32);
s32 func_8000DC10_E810(f32 *, MgObjWork *);
s32 func_80019CA4_1A8A4(omObjData *, u16);
void func_8002DA3C_2E63C(s16 *, s16 *, s16 *, Vec *);
f32 func_8002DBA4_2E7A4(f32, f32, f32, s16 (*)[3], s16 *);
void func_8002F2C4_2FEC4(s16, void *, void *, f32 *);
s16 *func_8002F848_30448(void *);
void func_8003C984_3D584(s16, Vec *);
f32 func_80106300_235C50_SkateboardScamper(f32);
void func_80029708_2A308(s32);
void func_8002F290_2FE90(void *, s32);
void func_8000C018_CC18(u16);
void func_8000C38C_CF8C(void);
void func_8002CD6C_2D96C(s32);
void func_8000C460_D060(void);
void func_801054BC_234E0C_SkateboardScamper(omObjData *);
void func_80105D10_235660_SkateboardScamper(omObjData *);
void func_80105D5C_2356AC_SkateboardScamper(omObjData *);
void func_80105DA4_2356F4_SkateboardScamper(omObjData *);
void func_80105DF0_235740_SkateboardScamper(omObjData *);
void func_80105E38_235788_SkateboardScamper(omObjData *);
void func_80105E84_2357D4_SkateboardScamper(omObjData *);
void func_80105EDC_23582C_SkateboardScamper(omObjData *);
void func_80105F28_235878_SkateboardScamper(omObjData *);
void func_80105F7C_2358CC_SkateboardScamper(omObjData *);
void func_80105FC8_235918_SkateboardScamper(omObjData *);
void func_80107D30_237680_SkateboardScamper(omObjData *);
void func_80107DAC_2376FC_SkateboardScamper(omObjData *);
void func_80107E2C_23777C_SkateboardScamper(omObjData *);
void func_80107EAC_2377FC_SkateboardScamper(omObjData *);
void func_801084D8_237E28_SkateboardScamper(omObjData *);
void func_80108528_237E78_SkateboardScamper(omObjData *);
void func_8010857C_237ECC_SkateboardScamper(omObjData *);
void func_801085CC_237F1C_SkateboardScamper(omObjData *);
void func_80102F64_2328B4_SkateboardScamper(void);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", D_80108CB0_238600_SkateboardScamper);

void func_80102800_232150_SkateboardScamper(void) {
    func_8002D4D0_2E0D0(50);
    func_8002F290_2FE90(D_800F9D30_FA930, 0x40);
    func_80020D20_21920(32);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_8000C38C_CF8C();
    func_80018E30_19A30(1);
    func_80018E78_19A78(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 20.0f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    func_80029708_2A308(1);
    func_8000C460_D060();
    D_800BF7D8_C03D8 = 1.0f;
    D_800BF7C0_C03C0 = 24.0f;
    D_800BF7CC_C03CC = 6.0f;
    D_800BF7C8_C03C8 = 12.0f;
    D_800BF7C4_C03C4 = 18.0f;
    func_8000C578_D178(1);
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_8010105C_101C5C = 0.5f;
    D_80101300_101F00 = 0.5f;
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 9, 0, -1, func_801054BC_234E0C_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105D10_235660_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105D5C_2356AC_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105DA4_2356F4_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105DF0_235740_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105E38_235788_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105E84_2357D4_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105EDC_23582C_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105F28_235878_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105F7C_2358CC_SkateboardScamper);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(200, 2, 0, -1, func_80105FC8_235918_SkateboardScamper);
    D_8010105C_101C5C = 0.4f;
    D_80101300_101F00 = 0.4f;
    D_800F9CE0_FA8E0[D_800FA606_FB206++] = omAddObj(400, 4, 0, -1, func_801084D8_237E28_SkateboardScamper);
    D_800F9CE0_FA8E0[D_800FA606_FB206++] = omAddObj(400, 4, 0, -1, func_80108528_237E78_SkateboardScamper);
    D_800F9CE0_FA8E0[D_800FA606_FB206++] = omAddObj(400, 4, 0, -1, func_8010857C_237ECC_SkateboardScamper);
    D_800F9CE0_FA8E0[D_800FA606_FB206++] = omAddObj(400, 4, 0, -1, func_801085CC_237F1C_SkateboardScamper);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(300, 11, 60, -1, func_80107D30_237680_SkateboardScamper);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(300, 11, 60, -1, func_80107DAC_2376FC_SkateboardScamper);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(300, 11, 60, -1, func_80107E2C_23777C_SkateboardScamper);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(300, 11, 60, -1, func_80107EAC_2377FC_SkateboardScamper);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, (omObjFunc)func_80102F64_2328B4_SkateboardScamper), 0xA0);
    func_8002CD6C_2D96C(4);
    func_8007273C_7333C(D_80108CB0_238600_SkateboardScamper, 1);
    func_80026DAC_279AC(0, D_80108B68_2384B8_SkateboardScamper, D_80108B6C_2384BC_SkateboardScamper, D_80108B70_2384C0_SkateboardScamper);
    func_80026E00_27A00(1, D_80108B74_2384C4_SkateboardScamper, D_80108B78_2384C8_SkateboardScamper, D_80108B7C_2384CC_SkateboardScamper);
    func_80026DAC_279AC(1, 128, 64, 255);
}

void func_80102F64_2328B4_SkateboardScamper(void) {
    Vec pos, at, up;
    f32 rotX = D_800FD474_FE074.x;
    f32 rotY = D_800FD474_FE074.y;

    pos.x = D_8010274C_10334C.x + func_800B83C0_B8FC0(rotY) * func_800B7890_B8490(rotX) * D_800FA610_FB210;
    pos.y = D_8010274C_10334C.y + -func_800B83C0_B8FC0(rotX) * D_800FA610_FB210;
    pos.z = D_8010274C_10334C.z + func_800B7890_B8490(rotY) * func_800B7890_B8490(rotX) * D_800FA610_FB210;
    at.x = D_8010274C_10334C.x;
    at.y = D_8010274C_10334C.y;
    at.z = D_8010274C_10334C.z;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    D_800FA5BC_FB1BC[0] = pos.x;
    D_800FA5BC_FB1BC[1] = pos.z;
    D_800FA5BC_FB1BC[-1] = D_800FD474_FE074.y;
    D_800FA5BC_FB1BC[2] = 50.0f;
    D_800FA5BC_FB1BC[3] = 20000.0f;
    D_800FA5BC_FB1BC[4] = 10000.0f;
    func_80020260_20E60(0, &pos, &at, &up);
    func_800203DC_20FDC(0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_801030D8_232A28_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_8010311C_232A6C_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_8010337C_232CCC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_801035C8_232F18_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80103BAC_2334FC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80103BF4_233544_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80103C38_233588_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80103D80_2336D0_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80103F6C_2338BC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80104258_233BA8_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_801043E4_233D34_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80104BAC_2344FC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80104DB4_234704_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105100_234A50_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_801054BC_234E0C_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_801057C8_235118_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105984_2352D4_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105B40_235490_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105C28_235578_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105D10_235660_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105D5C_2356AC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105DA4_2356F4_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105DF0_235740_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105E38_235788_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105E84_2357D4_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105EDC_23582C_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105F28_235878_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105F7C_2358CC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80105FC8_235918_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80106010_235960_SkateboardScamper);

void func_8010618C_235ADC_SkateboardScamper(omObjData *obj, Vec *vel) {
    UnkTiltWork *work = obj->data;
    f32 rotX = -(func_800B75A8_B81A8(vel->y, vel->z) - 90.0f);
    f32 rotZ = func_800B75A8_B81A8(vel->y, vel->x) - 90.0f;
    f32 curX = work->tilt.x;
    f32 curZ = work->tilt.z;

    if (curX < rotX) {
        work->tilt.x += 6.0f;
        if (work->tilt.x > rotX) {
            work->tilt.x = rotX;
        }
    } else if (curX > rotX) {
        work->tilt.x -= 6.0f;
        if (work->tilt.x < rotX) {
            work->tilt.x = rotX;
        }
    }
    if (curZ < rotZ) {
        work->tilt.z += 6.0f;
        if (work->tilt.z > rotZ) {
            work->tilt.z = rotZ;
        }
    } else if (curZ > rotZ) {
        work->tilt.z -= 6.0f;
        if (work->tilt.z < rotZ) {
            work->tilt.z = rotZ;
        }
    }
    obj->rot.x = work->tilt.x;
    obj->rot.z = work->tilt.z;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80106300_235C50_SkateboardScamper);

f32 func_80106358_235CA8_SkateboardScamper(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    s8 index = -1;
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    MgPlayerData *work = obj->data;
    MgObjWork *floor;
    MgObjWork *standing;
    s16 (*verts)[3];
    s16 *face;
    Vec *normal = NULL;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    f32 rate;
    f32 power;
    s16 model;

    work->unk53 = work->unk54 = -1;
    if (fabs(work->unk90) > 1.0) {
        D_800F94A0_FA0A0 += work->unk90;
    }
    if (fabs(work->unk98) > 1.0) {
        D_80101308_101F08 += work->unk98;
    }
    ceiling = -65536.0f;
    top = -65536.0f;
    speed = work->unk40;
    rate = work->unkB4;
    if (work->unk50 & 6) {
        power = speed * 0.6f * rate;
    } else {
        power = speed * rate;
    }
    nx = x + func_800B83C0_B8FC0(angle) * power;
    nz = func_80106300_235C50_SkateboardScamper(z + func_800B7890_B8490(angle) * power);
    pos[0] = nx + D_800F94A0_FA0A0;
    pos[1] = y;
    pos[2] = func_80106300_235C50_SkateboardScamper(nz + D_80101308_101F08);
    pos[3] = work->unk48;
    func_80006F34_7B34(obj, pos, 0.0f);
    if (!(work->unk00[D_800BF794_C0394] & 1)) {
        floor = D_800FC7B0_FD3B0[D_800BF794_C0394]->data;
        if (floor->flags & 0x1A) {
            if (func_8000DC10_E810(pos, floor) == 1) {
                height = floor->unk14;
                if (height > top && height < y + 150.0f) {
                    top = height;
                    index = D_800BF794_C0394;
                    if (top > ceiling && ceiling < y + 35.0f) {
                        ceiling = top;
                        faceNormal.x = 0.0f;
                        faceNormal.y = 1.0f;
                        faceNormal.z = 0.0f;
                        normal = &faceNormal;
                    }
                }
            }
        } else {
            model = D_800FC7B0_FD3B0[D_800BF794_C0394]->model[0];
            verts = D_800FC834_FD434[model].hmf->unk50;
            func_8002F2C4_2FEC4(model, D_800F9D30_FA930, func_80005110_5D10, pos);
            face = func_8002F848_30448(D_800F9D30_FA930);
            while (face != NULL) {
                height = func_8002DBA4_2E7A4(nx, y, nz, verts, face);
                if (height > top) {
                    top = height;
                    index = D_800BF794_C0394;
                }
                if (height > ceiling && ceiling < y + 35.0f) {
                    ceiling = height;
                    func_8002DA3C_2E63C(verts[face[1]], verts[face[2]], verts[face[3]], &faceNormal);
                    normal = &faceNormal;
                }
                face = func_8002F848_30448(D_800F9D30_FA930);
            }
            if (top == -65536.0f) {
                top = -65536.0f;
            }
        }
    }
    height = func_800023CC_2FCC(obj, nx + D_800F94A0_FA0A0, y, nz + D_80101308_101F08, &wallNormal);
    if (height > top && height < y + 35.0f) {
        index = D_800BF798_C0398;
        top = height;
    } else {
        if (height < y + 150.0f && height > y + 35.0f) {
            top = 65536.0f;
        }
        work->unk53 = -1;
    }
    if (height > ceiling && height < y + 35.0f) {
        ceiling = height;
        normal = &wallNormal;
    }
    if (top > y - 35.0f && top < y + 35.0f) {
        if (index != -1) {
            work->unk53 = index;
        }
        y = top;
        work->unk38 = 1000.0f;
    } else {
        func_80019CA4_1A8A4(obj, 6);
        work->unk38 = -D_800BF7A4_C03A4 * 0.1f;
        work->unk53 = -1;
        return 65536.0f;
    }
    if (obj->model[1] != 0) {
        if (ceiling != -65536.0f) {
            func_80029714_2A314(obj->model[1], nx, ceiling, nz);
            func_8003C984_3D584(obj->model[1], normal);
            func_800298A4_2A4A4(obj->model[1], 4, 0);
        } else {
            func_800298A4_2A4A4(obj->model[1], 4, 4);
        }
    }
    if (work->unk53 >= 0) {
        standing = D_800FC7B0_FD3B0[work->unk53]->data;
        work->unk90 = normal->x * standing->unk10;
        work->unk94 = normal->y;
        work->unk98 = normal->z * standing->unk10;
        func_8010618C_235ADC_SkateboardScamper(obj, normal);
    } else {
        work->unk90 = work->unk94 = work->unk98 = 0.0f;
        work->unk9C = work->unkA4 = 0.0f;
        obj->rot.x = obj->rot.z = 0.0f;
    }
    return y;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80106A04_236354_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80106A58_2363A8_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80106A94_2363E4_SkateboardScamper);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", D_80108D30_238680_SkateboardScamper);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", D_80108D3C_23868C_SkateboardScamper);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", D_80108D48_238698_SkateboardScamper);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", D_80108D54_2386A4_SkateboardScamper);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", D_80108D60_2386B0_SkateboardScamper);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", D_80108D6C_2386BC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80107994_2372E4_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80107D30_237680_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80107DAC_2376FC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80107E2C_23777C_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80107EAC_2377FC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80107F2C_23787C_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_8010813C_237A8C_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_801082C0_237C10_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_801084D8_237E28_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80108528_237E78_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_8010857C_237ECC_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_801085CC_237F1C_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80108624_237F74_SkateboardScamper);
