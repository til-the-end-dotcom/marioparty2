#include "common.h"
#include "game/malloc.h"
#include "game/board.h"

#define MG_ROT_X(x,y,z,a,vx,vy,vz) ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * func_800B7890_B8490(a)) + (vy) * ((x) * (y) * (1.0f - func_800B7890_B8490(a)) - (z) * func_800B83C0_B8FC0(a)) + (vz) * ((x) * (z) * (1.0f - func_800B7890_B8490(a)) + (y) * func_800B83C0_B8FC0(a)))
#define MG_ROT_Y(x,y,z,a,vx,vy,vz) ((vx) * ((x) * (y) * (1.0f - func_800B7890_B8490(a)) + (z) * func_800B83C0_B8FC0(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * func_800B7890_B8490(a)) + (vz) * ((y) * (z) * (1.0f - func_800B7890_B8490(a)) - (x) * func_800B83C0_B8FC0(a)))
#define MG_ROT_Z(x,y,z,a,vx,vy,vz) ((vx) * ((x) * (z) * (1.0f - func_800B7890_B8490(a)) - (y) * func_800B83C0_B8FC0(a)) + (vy) * ((y) * (z) * (1.0f - func_800B7890_B8490(a)) + (x) * func_800B83C0_B8FC0(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * func_800B7890_B8490(a)))
typedef struct SharksPathPoint {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 dist;
} SharksPathPoint;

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

extern s16 D_8010CC8C_3AA67C_name_5D;
extern s16 D_8010CC8E_3AA67E_name_5D;
extern s16 D_8010CC90_3AA680_name_5D;
extern s16 D_8010CC92_3AA682_name_5D;
extern s16 D_8010CC4C_3AA63C_name_5D;
extern s16 D_8010CDF6_3AA7E6_name_5D;
extern s16 D_8010CCE4_3AA6D4_name_5D;
extern s16 D_8010CCA4_3AA694_name_5D;
extern MgmodePair *D_8010CCA0_3AA690_name_5D;
extern s16 D_8010CCA6_3AA696_name_5D;
extern s16 D_8010CCAA_3AA69A_name_5D;
extern s16 D_8010CCA8_3AA698_name_5D;
extern s16 D_8010CCAE_3AA69E_name_5D;
extern void *D_8010CCC0_3AA6B0_name_5D;
extern s16 D_8010CCAC_3AA69C_name_5D;
extern u16 *D_8010CCB4_3AA6A4_name_5D[3];
extern s16 D_8010CCB0_3AA6A0_name_5D;
extern s16 D_8010CCD0_3AA6C0_name_5D[];
extern s16 D_8010CDC0_3AA7B0_name_5D[];
extern s8 D_8010B614_3A9004_name_5D;
extern Vec D_8010CE1C_3AA80C_name_5D;
extern Vec D_8010CDD8_3AA7C8_name_5D;
extern f32 D_800FA5BC_FB1BC[];
extern f32 D_80101078_101C78;
extern f32 D_800F8410_F9010;
extern u16 D_8010CDE4_3AA7D4_name_5D;
extern s16 D_8010CE2A_3AA81A_name_5D;
// "CZoom  %f CFovy %f\n"
extern Vec D_8010CDE8_3AA7D8_name_5D;
extern f32 D_8010B610_3A9000_name_5D;
extern f32 D_8010CDD4_3AA7C4_name_5D;
extern f32 D_8010CDBC_3AA7AC_name_5D;
extern u16 D_8010163C_10223C[];
// "CRot   (%f,%f,%f)\n"
// "Center (%f,%f,%f)\n"
extern s16 D_8010CE28_3AA818_name_5D;
extern s16 D_8010CDF4_3AA7E4_name_5D;
extern s16 D_8010CDB8_3AA7A8_name_5D;
extern s16 D_8010CC4E_3AA63E_name_5D;

void func_8001A6BC_1B2BC(u16, s16);
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);
void func_80025884_26484(f32 (*)[4], f32, f32, f32);
void func_80025830_26430(f32 (*)[4], f32, f32, f32);
void func_80025BA4_267A4(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_8010A230_3A7C20_name_5D(SharksModelPose *poses, s16 index, s16 model);
s16 func_80029E14_2AA14(s16);
void func_80107FE4_3A59D4_name_5D(omObjData *);
void func_80109398_3A6D88_name_5D(void);
void func_80104224_3A1C14_name_5D(void *ptr);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80102800_3A01F0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801029EC_3A03DC_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010336C_3A0D5C_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801034C0_3A0EB0_name_5D);

void func_80103580_3A0F70_name_5D(void *ptr) {
    func_80104224_3A1C14_name_5D(ptr);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010359C_3A0F8C_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80103E58_3A1848_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80103FF0_3A19E0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80104224_3A1C14_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801045F0_3A1FE0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801049A8_3A2398_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010543C_3A2E2C_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80105648_3A3038_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010608C_3A3A7C_name_5D);

void func_80106208_3A3BF8_name_5D(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_8010CC8C_3AA67C_name_5D = arg0;
    D_8010CC8E_3AA67E_name_5D = arg2;
    D_8010CC90_3AA680_name_5D = arg1;
    D_8010CC92_3AA682_name_5D = arg3;
    D_8010CC4C_3AA63C_name_5D = 1;
}

void func_80106238_3A3C28_name_5D(void) {
    s8 cur = 0;
    s16 active = 0;
    u16 spr1;
    u16 spr2;
    s16 alpha;
    s16 prev;
    s16 delta;
    s16 id1;
    s16 id2;

    D_8010CC4E_3AA63E_name_5D = 0;
    D_8010CC4C_3AA63C_name_5D = 0;
    id1 = func_8001A2F8_1AEF8(0x900C7);
    id2 = func_8001A2F8_1AEF8(0x900C8);
    spr1 = func_8001AAAC_1B6AC(id1, 0, 1);
    spr2 = func_8001AAAC_1B6AC(id2, 0, 1);
    func_8001A788_1B388(spr1, 0x4800);
    func_8001A788_1B388(spr2, 0x4800);
    espPosSet(spr1, 160, 120);
    espPosSet(spr2, 160, 120);
    espDispOff(spr1);
    espDispOff(spr2);
    alpha = 0;
    delta = 0;
    while (1) {
        HuPrcVSleep();
        if (cur != D_8010CC4E_3AA63E_name_5D) {
            cur = D_8010CC4E_3AA63E_name_5D;
            active = 1;
            delta = (D_8010CC4E_3AA63E_name_5D != 0) ? 63 : -63;
        }
        if (active) {
            prev = alpha;
            alpha += delta;
            if (alpha >= 255) {
                active = 0;
                alpha = 255;
            } else if (alpha <= 0) {
                active = 0;
                alpha = 0;
            }
            if (alpha != 0) {
                if (prev == 0) {
                    espDispOn(spr1);
                    espDispOn(spr2);
                }
                func_8001A6BC_1B2BC(spr1, alpha);
                func_8001A6BC_1B2BC(spr2, alpha);
            } else {
                espDispOff(spr1);
                espDispOff(spr2);
            }
        }
        if (D_8010CC4C_3AA63C_name_5D != 0) {
            espPosSet(spr1, D_8010CC8C_3AA67C_name_5D, D_8010CC90_3AA680_name_5D);
            espPosSet(spr2, D_8010CC8E_3AA67E_name_5D, D_8010CC92_3AA682_name_5D);
            D_8010CC4C_3AA63C_name_5D = 0;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80106468_3A3E58_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80106CC4_3A46B4_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80106F5C_3A494C_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801075D0_3A4FC0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801077B8_3A51A8_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80107B20_3A5510_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80107B8C_3A557C_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80107BE0_3A55D0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80107C20_3A5610_name_5D);

void func_80107F70_3A5960_name_5D(omObjData *obj) {
    if (D_8010CDE4_3AA7D4_name_5D != 0 || D_801011FC_101DFC != 0) {
        if (D_8010CE2A_3AA81A_name_5D == 0) {
            InitFadeOut(0, 8);
            func_800794A8_7A0A8(30);
            func_80079614_7A214(30);
        }
        obj->func = func_80107FE4_3A59D4_name_5D;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80107FE4_3A59D4_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801080C0_3A5AB0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801082A0_3A5C90_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80108B68_3A6558_name_5D);

void func_80109104_3A6AF4_name_5D(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    D_8010CDF6_3AA7E6_name_5D = 0;
    D_8010CCE4_3AA6D4_name_5D = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(0x900F8), 0, 1);
    func_8001A788_1B388(D_8010CCE4_3AA6D4_name_5D, 1);
    espPosSet(D_8010CCE4_3AA6D4_name_5D, 0xA0, 0x78);
    espDispOff(D_8010CCE4_3AA6D4_name_5D);
    D_8010CCA4_3AA694_name_5D = 0xA0;
    D_8010CCA6_3AA696_name_5D = 0x78;
    D_8010CCA8_3AA698_name_5D = 10;
    omAddPrcObj(func_80109398_3A6D88_name_5D, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (D_8010CDF6_3AA7E6_name_5D != 0) {
            if (prev != D_8010CCAA_3AA69A_name_5D && D_8010CCAA_3AA69A_name_5D != -1) {
                x0 = D_8010CCA4_3AA694_name_5D;
                y0 = D_8010CCA6_3AA696_name_5D;
                dx = D_8010CCA0_3AA690_name_5D[D_8010CCAA_3AA69A_name_5D].unk00 - D_8010CCA4_3AA694_name_5D;
                dy = D_8010CCA0_3AA690_name_5D[D_8010CCAA_3AA69A_name_5D].unk02 - D_8010CCA6_3AA696_name_5D;
                for (i = 1; i <= D_8010CCA8_3AA698_name_5D; i++) {
                    s = func_800B83C0_B8FC0(90.0f / D_8010CCA8_3AA698_name_5D * i);
                    D_8010CCA4_3AA694_name_5D = x0 + dx * s;
                    D_8010CCA6_3AA696_name_5D = y0 + dy * s;
                    espPosSet(D_8010CCE4_3AA6D4_name_5D, D_8010CCA4_3AA694_name_5D, D_8010CCA6_3AA696_name_5D);
                    HuPrcVSleep();
                }
                prev = D_8010CCAA_3AA69A_name_5D;
            }
        } else {
            prev = D_8010CCAA_3AA69A_name_5D;
        }
        espPosSet(D_8010CCE4_3AA6D4_name_5D, D_8010CCA4_3AA694_name_5D, D_8010CCA6_3AA696_name_5D);
    }
}

void func_80109398_3A6D88_name_5D(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == D_8010CDF6_3AA7E6_name_5D) {
            continue;
        }
        if (D_8010CDF6_3AA7E6_name_5D != 0) {
            espDispOn(D_8010CCE4_3AA6D4_name_5D);
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_8010CCE4_3AA6D4_name_5D, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_8010CCE4_3AA6D4_name_5D, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(D_8010CCE4_3AA6D4_name_5D);
        }
        prev = D_8010CDF6_3AA7E6_name_5D;
    }
}

void func_801094E8_3A6ED8_name_5D(s16 index) {
    D_8010CCA4_3AA694_name_5D = D_8010CCA0_3AA690_name_5D[index].unk00;
    D_8010CCA6_3AA696_name_5D = D_8010CCA0_3AA690_name_5D[index].unk02;
    D_8010CCAA_3AA69A_name_5D = index;
}

void func_80109520_3A6F10_name_5D(MgmodePair *arg0) {
    D_8010CCA0_3AA690_name_5D = arg0;
}

void func_8010952C_3A6F1C_name_5D(s16 arg0) {
    D_8010CCA8_3AA698_name_5D = arg0;
}

void func_80109538_3A6F28_name_5D(s16 arg0) {
    D_8010CCAA_3AA69A_name_5D = arg0;
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B62C_3A901C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B63C_3A902C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B64C_3A903C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B65C_3A904C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B66C_3A905C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B67C_3A906C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B68C_3A907C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B69C_3A908C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6AC_3A909C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6BC_3A90AC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6CC_3A90BC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6DC_3A90CC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6EC_3A90DC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6FC_3A90EC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B70C_3A90FC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B71C_3A910C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B72C_3A911C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B73C_3A912C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B74C_3A913C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B75C_3A914C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B76C_3A915C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B77C_3A916C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B78C_3A917C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B79C_3A918C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7AC_3A919C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7BC_3A91AC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7CC_3A91BC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7DC_3A91CC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7EC_3A91DC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7FC_3A91EC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B80C_3A91FC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B81C_3A920C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B82C_3A921C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B83C_3A922C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B84C_3A923C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B85C_3A924C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B86C_3A925C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B87C_3A926C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B88C_3A927C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B89C_3A928C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8AC_3A929C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8BC_3A92AC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8CC_3A92BC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8DC_3A92CC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8EC_3A92DC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8FC_3A92EC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B90C_3A92FC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B91C_3A930C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B92C_3A931C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B93C_3A932C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B94C_3A933C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B95C_3A934C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B96C_3A935C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B97C_3A936C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B98C_3A937C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B99C_3A938C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9AC_3A939C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9BC_3A93AC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9CC_3A93BC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9DC_3A93CC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9EC_3A93DC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9FC_3A93EC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010BA0C_3A93FC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010BA1C_3A940C_name_5D);

void func_80109544_3A6F34_name_5D(void) {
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
    rx = D_8010CDE8_3AA7D8_name_5D.x;
    ry = D_8010CDE8_3AA7D8_name_5D.y;
    spd = (D_800F9D24_FA924[1] & 0x2000) ? 5.0f : 2.0f;
    ry += (-D_800F870C_F930C[1] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    D_8010CDE8_3AA7D8_name_5D.y = ry;
    rx += (s8)(D_800FDC94_FE894[1] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    D_8010CDE8_3AA7D8_name_5D.x = rx;
    D_800FD474_FE074.x = (s16)D_8010CDE8_3AA7D8_name_5D.x;
    D_800FD474_FE074.y = (s16)D_8010CDE8_3AA7D8_name_5D.y;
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
        D_8010B610_3A9000_name_5D += 1.0f;
    }
    if (D_800F9D24_FA924[1] & 1) {
        D_8010B610_3A9000_name_5D -= 1.0f;
    }
    func_800202DC_20EDC(0, D_8010B610_3A9000_name_5D, D_8010CDD4_3AA7C4_name_5D, D_8010CDBC_3AA7AC_name_5D);
    if (D_8010163C_10223C[1] & 0x4000) {
        osSyncPrintf("CRot   (%f,%f,%f)\n", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
        osSyncPrintf("Center (%f,%f,%f)\n", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
        osSyncPrintf("CZoom  %f CFovy %f\n", D_800FA610_FB210, D_8010B610_3A9000_name_5D);
    }
}

void func_80109B68_3A7558_name_5D(void) {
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
        if (D_8010B614_3A9004_name_5D == 0) {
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
            pos = D_8010CE1C_3AA80C_name_5D;
            at = D_8010CDD8_3AA7C8_name_5D;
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

void func_8010A13C_3A7B2C_name_5D(SharksModelPose *poses) {
    SharksModelPose *pose = poses;
    s16 model;
    s16 i;

    for (i = 0; pose->file != -1; pose++, i++) {
        model = func_80018A98_19698(pose->file, pose->attr | 0x288);
        D_8010CCD0_3AA6C0_name_5D[i] = model;
        func_8010A230_3A7C20_name_5D(poses, i, model);
        D_8010CDC0_3AA7B0_name_5D[i] = func_80029E14_2AA14(model);
        if (D_8010CDC0_3AA7B0_name_5D[i] != -1) {
            func_80029E80_2AA80(model, -1, pose->motAttr);
        }
    }
}

void func_8010A230_3A7C20_name_5D(SharksModelPose *poses, s16 index, s16 model) {
    SharksModelPose *pose = &poses[index];

    func_80029714_2A314(model, pose->rot.x * 5.0f * 0.5f, pose->rot.y * 5.0f * 0.5f, pose->rot.z * 5.0f * 0.5f);
    func_8002979C_2A39C(model, pose->scale.x, pose->scale.y, pose->scale.z);
    func_800297E8_2A3E8(model, 0.5f, 0.5f, 0.5f);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010A2FC_3A7CEC_name_5D);

void func_8010A3E4_3A7DD4_name_5D(s16 model, Vec *out, f32 (*mtx)[4]) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010A4E4_3A7ED4_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010A524_3A7F14_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010A82C_3A821C_name_5D);

s16 func_8010AAE4_3A84D4_name_5D(void) {
    s16 sprGrp;
    s16 i;

    D_8010CCAC_3AA69C_name_5D = func_8001A2F8_1AEF8(0x900C9);
    sprGrp = func_8001AAAC_1B6AC(D_8010CCAC_3AA69C_name_5D, 0, 1);
    D_8010CCAE_3AA69E_name_5D = sprGrp;
    for (i = 0; i < ARRAY_COUNT(D_8010CCB4_3AA6A4_name_5D); i++) {
        D_8010CCB4_3AA6A4_name_5D[i] = func_80027154_27D54(0x6000, 0x7918);
    }
    D_8010CCC0_3AA6B0_name_5D = func_80082550_83150(D_800F93FC_F9FFC[sprGrp].unk04, 0)->unk_84->unk00->unk00;
    D_8010CCB0_3AA6A0_name_5D = 0;
    espDispOff(sprGrp);
    return sprGrp;
}

void func_8010ABDC_3A85CC_name_5D(s16 arg0) {
    HvqImageHeader *imageData;
    HvqFileHeader *decodeData;
    u8 *workBuffer;

    imageData = DataRead(arg0 | 0xB0000);
    decodeData = DataRead((arg0 + 1) | 0xB0000);
    func_80096C10_97810(0xFF);
    func_80096708_97308(decodeData);
    workBuffer = HuMemMemoryAllocPerm(0xC00);
    func_80096188_96D88(imageData, D_8010CCB4_3AA6A4_name_5D[D_8010CCB0_3AA6A0_name_5D], 0x80, workBuffer);
    HuMemMemoryFreePerm(workBuffer);
    DataClose(imageData);
    DataClose(decodeData);
    func_80082550_83150(D_800F93FC_F9FFC[D_8010CCAE_3AA69E_name_5D].unk04, 0)->unk_84->unk00->unk00 =
        D_8010CCB4_3AA6A4_name_5D[D_8010CCB0_3AA6A0_name_5D];
    D_8010CCB0_3AA6A0_name_5D++;
    if (D_8010CCB0_3AA6A0_name_5D >= ARRAY_COUNT(D_8010CCB4_3AA6A4_name_5D)) {
        D_8010CCB0_3AA6A0_name_5D = 0;
    }
    espDispOn(D_8010CCAE_3AA69E_name_5D);
}

void func_8010AD10_3A8700_name_5D(void) {
    s16 i;

    func_80082550_83150(D_800F93FC_F9FFC[D_8010CCAE_3AA69E_name_5D].unk04, 0)->unk_84->unk00->unk00 = D_8010CCC0_3AA6B0_name_5D;
    func_8001AC44_1B844(D_8010CCAE_3AA69E_name_5D);
    SprAnimKill(D_8010CCAC_3AA69C_name_5D);
    for (i = 0; i < ARRAY_COUNT(D_8010CCB4_3AA6A4_name_5D); i++) {
        func_800271D8_27DD8(D_8010CCB4_3AA6A4_name_5D[i]);
    }
}
