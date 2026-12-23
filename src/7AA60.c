#include "common.h"
#include "types.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
} UnkStruct_800D6A78;

extern UnkStruct_800D6A78 D_8010270C_10330C;
extern UnkStruct_800D6A78 D_800F9518_FA118[4];
extern Gfx *D_800FDBCC_FE7CC;

void func_8007A2CC_7AECC(s32, s16, s32, f32, Vec *, Vec *);
void func_8007A4A0_7B0A0(u8, s32, s32, s32, f32, s32, s32);
void func_8007B658_7C258(UnkStruct_800D6A78 *, UnkStruct_800D6A78 *);

extern omObjData *D_800FA5D4_FB1D4;
extern s32 D_80102748_103348;

void func_8007BA14_7C614(omObjData *arg0);
void func_8007B818_7C418(Vec *, Vec *, f32 *, Vec *, Vec *);

INCLUDE_ASM("asm/nonmatchings/7AA60", func_80079E60_7AA60);

INCLUDE_ASM("asm/nonmatchings/7AA60", func_80079FF4_7ABF4);

void func_8007A27C_7AE7C(s32 arg0, s16 arg1, s32 arg2, f32 arg3, Vec *arg4, Vec *arg5) {
    D_8010270C_10330C.unk0 = 0;
    D_8010270C_10330C.unk4 = 1.0f;
    D_8010270C_10330C.unk8 = 0;
    func_8007A2CC_7AECC(arg0, arg1, arg2, arg3, arg4, arg5);
}

INCLUDE_ASM("asm/nonmatchings/7AA60", func_8007A2CC_7AECC);

void func_8007A420_7B020(u8 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F9518_FA118[i].unk0 = 0;
        D_800F9518_FA118[i].unk4 = 1.0f;
        D_800F9518_FA118[i].unk8 = 0;
    }
    func_8007A4A0_7B0A0(arg0, arg1, arg2, arg3, arg4, arg5, arg6);
}

INCLUDE_ASM("asm/nonmatchings/7AA60", func_8007A4A0_7B0A0);

void func_8007A718_7B318(void) {
    gDPPipeSync(D_800FDBCC_FE7CC++);
    gDPSetCycleType(D_800FDBCC_FE7CC++, G_CYC_1CYCLE);
    gDPSetCombineLERP(D_800FDBCC_FE7CC++, TEXEL0, 0, TEXEL0_ALPHA, 0, TEXEL0, 0, PRIM_LOD_FRAC, 0, TEXEL0, 0, TEXEL0_ALPHA, 0, TEXEL0, 0, PRIM_LOD_FRAC, 0);
    gDPSetRenderMode(D_800FDBCC_FE7CC++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
    gDPSetAlphaCompare(D_800FDBCC_FE7CC++, G_AC_THRESHOLD);
    gDPSetTextureFilter(D_800FDBCC_FE7CC++, G_TF_BILERP);
    gDPSetTexturePersp(D_800FDBCC_FE7CC++, G_TP_NONE);
}

INCLUDE_ASM("asm/nonmatchings/7AA60", func_8007A7FC_7B3FC);

INCLUDE_ASM("asm/nonmatchings/7AA60", func_8007AFDC_7BBDC);

INCLUDE_ASM("asm/nonmatchings/7AA60", func_8007B284_7BE84);

void func_8007B658_7C258(UnkStruct_800D6A78 *out, UnkStruct_800D6A78 *normal) {
    Vec eye;
    f32 rotX;
    f32 rotY;
    f32 dx, dy, dz;
    f32 dist;
    f32 t;

    rotX = D_800FD474_FE074.x;
    rotY = D_800FD474_FE074.y;
    eye.x = D_8010274C_10334C.x + func_800B83C0_B8FC0(rotY) * func_800B7890_B8490(rotX) * D_800FA610_FB210;
    eye.y = -func_800B83C0_B8FC0(rotX) * D_800FA610_FB210 + D_8010274C_10334C.y;
    eye.z = func_800B7890_B8490(rotY) * func_800B7890_B8490(rotX) * D_800FA610_FB210 + D_8010274C_10334C.z;
    dist = func_800B1830_B2430((D_8010274C_10334C.x - eye.x) * (D_8010274C_10334C.x - eye.x) + (D_8010274C_10334C.y - eye.y) * (D_8010274C_10334C.y - eye.y) + (D_8010274C_10334C.z - eye.z) * (D_8010274C_10334C.z - eye.z));
    dx = (eye.x - D_8010274C_10334C.x) / dist;
    dy = (eye.y - D_8010274C_10334C.y) / dist;
    dz = (eye.z - D_8010274C_10334C.z) / dist;
    dist = dx * normal->unk0 + dy * normal->unk4 + dz * normal->unk8;
    t = (-eye.x * normal->unk0 + -eye.y * normal->unk4 + -eye.z * normal->unk8) / dist;
    out->unk0 = dx * t + eye.x;
    out->unk4 = dy * t + eye.y;
    out->unk8 = dz * t + eye.z;
}

void func_8007B818_7C418(Vec *eye, Vec *target, f32 *zoom, Vec *rot, Vec *center) {
    f32 m[4][4];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 x;
    f32 y;

    dx = eye->x - target->x;
    dy = eye->y - target->y;
    dz = eye->z - target->z;
    *zoom = func_800B1830_B2430(dx * dx + dy * dy + dz * dz);
    angle = func_800B75A8_B81A8(dz, dx);
    rot->y = -(angle - 90.0f);
    angle = -angle;
    m[0][0] = m[2][2] = func_800B7890_B8490(angle);
    m[2][0] = -func_800B83C0_B8FC0(angle);
    m[0][2] = func_800B83C0_B8FC0(angle);
    m[1][1] = m[3][3] = 1.0f;
    m[1][0] = m[3][0] = m[0][1] = m[2][1] = m[3][1] = m[1][2] = m[3][2] = m[0][3] = m[1][3] = m[2][3] = 0.0f;
    x = dx * m[0][0] + dy * m[1][0] + dz * m[2][0];
    y = dx * m[0][1] + dy * m[1][1] + dz * m[2][1];
    rot->x = -func_800B75A8_B81A8(y, x);
    rot->z = 0.0f;
    center->x = target->x;
    center->y = target->y;
    center->z = target->z;
}

void func_8007B9B8_7C5B8(void) {
    D_800FA5D4_FB1D4 = omAddObj(0x7FD8, 0, 0, -1, func_8007BA14_7C614);
    omSetStatBit(D_800FA5D4_FB1D4, 0xA0);
    *OM_GET_WORK_PTR(D_800FA5D4_FB1D4, u32) = D_80102748_103348;
}

void func_8007BA14_7C614(omObjData *arg0) {
    u32 *timer = OM_GET_WORK_PTR(arg0, u32);

    if (*timer == 0) {
        D_801011FC_101DFC = 1;
        return;
    }
    *timer -= 1;
}

INCLUDE_ASM("asm/nonmatchings/7AA60", func_8007BA44_7C644);

INCLUDE_ASM("asm/nonmatchings/7AA60", func_8007BB74_7C774);
