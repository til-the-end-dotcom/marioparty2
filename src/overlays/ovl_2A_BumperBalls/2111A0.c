#include "common.h"
#include "types.h"

extern s16 D_8010A25E_218BFE_BumperBalls;
extern u16 D_8010A260_218C00_BumperBalls;
extern u16 D_8010A264_218C04_BumperBalls;
extern u16 D_8010A266_218C06_BumperBalls;
extern s32 D_8010A294_218C34_BumperBalls;
extern s32 D_8010A298_218C38_BumperBalls;
extern u16 D_8010A562_218F02_BumperBalls;

void func_80102CB0_211650_BumperBalls(omObjData *);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", D_8010A0A0_218A40_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", D_8010A0AC_218A4C_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", D_8010A0B8_218A58_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", D_8010A0C4_218A64_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", D_8010A0D0_218A70_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", D_8010A0DC_218A7C_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", D_8010A0E8_218A88_BumperBalls);

typedef struct MinigameVtx16 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} MinigameVtx16;

void func_80109868_218208_BumperBalls(void *ptr);
void func_80103414_211DB4_BumperBalls(void *ptr);
void func_80103558_211EF8_BumperBalls(omObjData *obj);
void func_801035AC_211F4C_BumperBalls(omObjData *, s16);
void func_80103574_211F14_BumperBalls(omObjData *obj);
void func_80103590_211F30_BumperBalls(omObjData *obj);
void func_80105690_214030_BumperBalls(omObjData *obj);
void func_80105700_2140A0_BumperBalls(omObjData *, s16);
void func_801056AC_21404C_BumperBalls(omObjData *obj);
void func_801056C8_214068_BumperBalls(omObjData *obj);
void func_801056E4_214084_BumperBalls(omObjData *obj);
void func_80106FCC_21596C_BumperBalls(s32, s32, s32, s32);
s32 func_80106FEC_21598C_BumperBalls(Vec *pos, s16 *indices, MinigameVtx16 *verts);
f32 func_8002DB3C_2E73C(f32, f32, MinigameVtx16 *, MinigameVtx16 *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80102800_2111A0_BumperBalls);

void func_80102C5C_2115FC_BumperBalls(omObjData *obj) {
    D_8010A562_218F02_BumperBalls = 0;
    D_8010A298_218C38_BumperBalls = 0;
    D_8010A294_218C34_BumperBalls = 0;
    D_8010A266_218C06_BumperBalls = 60;
    D_8010A264_218C04_BumperBalls = 30;
    D_8010A25E_218BFE_BumperBalls = 0;
    D_8010A260_218C00_BumperBalls = 4;
    obj->func = func_80102CB0_211650_BumperBalls;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80102CB0_211650_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80102F98_211938_BumperBalls);

void func_80103414_211DB4_BumperBalls(void *ptr) {
    func_80109868_218208_BumperBalls(ptr);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80103430_211DD0_BumperBalls);

void func_8010351C_211EBC_BumperBalls(omObjData *obj) {
    func_80018A98_19698(0x3A0007, 0x69D);
    func_801035AC_211F4C_BumperBalls(obj, 0);
}

void func_80103558_211EF8_BumperBalls(omObjData *obj) {
    func_801035AC_211F4C_BumperBalls(obj, 1);
}

void func_80103574_211F14_BumperBalls(omObjData *obj) {
    func_801035AC_211F4C_BumperBalls(obj, 2);
}

void func_80103590_211F30_BumperBalls(omObjData *obj) {
    func_801035AC_211F4C_BumperBalls(obj, 3);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_801035AC_211F4C_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80103D68_212708_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_801046B8_213058_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80104950_2132F0_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80104B70_213510_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80104E04_2137A4_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_8010515C_213AFC_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80105244_213BE4_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_8010545C_213DFC_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_801054DC_213E7C_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80105604_213FA4_BumperBalls);

void func_80105690_214030_BumperBalls(omObjData *obj) {
    func_80105700_2140A0_BumperBalls(obj, 0);
}

void func_801056AC_21404C_BumperBalls(omObjData *obj) {
    func_80105700_2140A0_BumperBalls(obj, 1);
}

void func_801056C8_214068_BumperBalls(omObjData *obj) {
    func_80105700_2140A0_BumperBalls(obj, 2);
}

void func_801056E4_214084_BumperBalls(omObjData *obj) {
    func_80105700_2140A0_BumperBalls(obj, 3);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80105700_2140A0_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80105948_2142E8_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80105EBC_21485C_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80105FB0_214950_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80106730_2150D0_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_801067D8_215178_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80106AD8_215478_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80106C88_215628_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80106E94_215834_BumperBalls);

void func_80106FCC_21596C_BumperBalls(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_80106FEC_21598C_BumperBalls(arg3, arg1 - 2, arg2);
}

s32 func_80106FEC_21598C_BumperBalls(Vec *pos, s16 *indices, MinigameVtx16 *verts) {
    f32 x = pos->x;
    f32 z = pos->z;
    s32 count = ((u16)*indices >> 14) + 2;
    MinigameVtx16 *a;
    MinigameVtx16 *b;
    s32 next;
    s32 i;

    indices++;

    if (func_8002DB3C_2E73C(x, z, &verts[indices[0]], &verts[indices[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (func_8002DB3C_2E73C(x, z, a, b) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (func_8002DB3C_2E73C(x, z, a, b) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80107204_215BA4_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80107254_215BF4_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_801076A0_216040_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_801076D4_216074_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80107868_216208_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_801078FC_21629C_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80107C3C_2165DC_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80107DD4_216774_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80108074_216A14_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80108384_216D24_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80108410_216DB0_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_801084C8_216E68_BumperBalls);

void func_80108500_216EA0_BumperBalls(void) {
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_8010851C_216EBC_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80108C70_217610_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80109868_218208_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2A_BumperBalls/2111A0", func_80109D80_218720_BumperBalls);
