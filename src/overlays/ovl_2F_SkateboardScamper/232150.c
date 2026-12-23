#include "common.h"

typedef struct UnkTiltWork {
    /* 0x00 */ char unk00[0x9C];
    /* 0x9C */ Vec tilt;
} UnkTiltWork;

extern f32 D_800FA5BC_FB1BC[];

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", D_80108CB0_238600_SkateboardScamper);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80102800_232150_SkateboardScamper);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2F_SkateboardScamper/232150", func_80106358_235CA8_SkateboardScamper);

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
