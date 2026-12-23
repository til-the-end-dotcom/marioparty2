#include "common.h"
#include "types.h"

extern omObjData *D_80107DB4_1BE3A4_CakeFactory[2];
extern f32 D_800FC8F8_FD4F8[][6];
extern f32 D_80100018_100C18[];

void func_80025830_26430(f32 (*)[4], f32, f32, f32);
void func_80025884_26484(f32 (*)[4], f32, f32, f32);
void func_80025BA4_267A4(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);
void func_80104388_1BA978_CakeFactory(omObjData *);
void func_80103190_1B9780_CakeFactory();
void func_801036E8_1B9CD8_CakeFactory(s32);
void func_801043F0_1BA9E0_CakeFactory(omObjData *);
void func_80105A80_1BC070_CakeFactory(omObjData *);
void func_80105BE0_1BC1D0_CakeFactory(omObjData *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80102800_1B8DF0_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107C00_1BE1F0_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107C10_1BE200_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80102978_1B8F68_CakeFactory);

void func_80102CF8_1B92E8_CakeFactory(void) {
    s16 i;

    for (i = 0; i < 1; i++) {
        Vec pos, at, up;
        f32 rotX = D_80102770_103370[i].x;
        f32 rotY = D_80102770_103370[i].y;

        pos.x = D_801013B0_101FB0[i].x + func_800B83C0_B8FC0(rotY) * func_800B7890_B8490(rotX) * D_800F94A8_FA0A8[i];
        pos.y = D_801013B0_101FB0[i].y + -func_800B83C0_B8FC0(rotX) * D_800F94A8_FA0A8[i];
        pos.z = D_801013B0_101FB0[i].z + func_800B7890_B8490(rotY) * func_800B7890_B8490(rotX) * D_800F94A8_FA0A8[i];
        at.x = D_801013B0_101FB0[i].x;
        at.y = D_801013B0_101FB0[i].y;
        at.z = D_801013B0_101FB0[i].z;
        up.x = func_800B83C0_B8FC0(rotY) * func_800B83C0_B8FC0(rotX);
        up.y = func_800B7890_B8490(rotX);
        up.z = func_800B7890_B8490(rotY) * func_800B83C0_B8FC0(rotX);
        D_800FC8F8_FD4F8[i][1] = pos.x;
        D_800FC8F8_FD4F8[i][2] = pos.z;
        D_800FC8F8_FD4F8[i][0] = D_80102770_103370[i].y;
        D_800FC8F8_FD4F8[i][3] = D_800C9B80_CA780[i].fov;
        D_800FC8F8_FD4F8[i][4] = 2.0f;
        D_800FC8F8_FD4F8[i][5] = D_80100018_100C18[i];
        func_80020260_20E60(i, &pos, &at, &up);
        func_800203DC_20FDC(i);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80102F64_1B9554_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80103114_1B9704_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107C18_1BE208_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107C28_1BE218_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80103190_1B9780_CakeFactory);

void func_801035E8_1B9BD8_CakeFactory(s16 mdl, Vec *out, f32 (*hook)[4]) {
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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107C2C_1BE21C_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_801036E8_1B9CD8_CakeFactory);

void func_80104388_1BA978_CakeFactory(omObjData *obj) {
    func_80103190_1B9780_CakeFactory(obj, 0);
    obj->func = (void *)func_801036E8_1B9CD8_CakeFactory;
}

void func_801043BC_1BA9AC_CakeFactory(omObjData *obj) {
    func_80103190_1B9780_CakeFactory(obj, 1);
    obj->func = func_801036E8_1B9CD8_CakeFactory;
}

void func_801043F0_1BA9E0_CakeFactory(omObjData *obj) {
    func_80103190_1B9780_CakeFactory(obj, 2);
    obj->func = (void *)func_801036E8_1B9CD8_CakeFactory;
}

void func_80104424_1BAA14_CakeFactory(omObjData *obj) {
    func_80103190_1B9780_CakeFactory(obj, 3);
    obj->func = func_801036E8_1B9CD8_CakeFactory;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80104458_1BAA48_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80104544_1BAB34_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80105074_1BB664_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80105128_1BB718_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_8010518C_1BB77C_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107C70_1BE260_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107C88_1BE278_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107CA4_1BE294_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107CBC_1BE2AC_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_801055EC_1BBBDC_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80105A80_1BC070_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80105BE0_1BC1D0_CakeFactory);

void func_80105D40_1BC330_CakeFactory(void) {
    D_80107DB4_1BE3A4_CakeFactory[0] = omAddObj(1, 4, 0, -1, func_80105A80_1BC070_CakeFactory);
    D_80107DB4_1BE3A4_CakeFactory[1] = omAddObj(1, 4, 0, -1, func_80105BE0_1BC1D0_CakeFactory);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107CF4_1BE2E4_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107D04_1BE2F4_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107D14_1BE304_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107D24_1BE314_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80105DAC_1BC39C_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_8010633C_1BC92C_CakeFactory);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", D_80107D28_1BE318_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_801064A4_1BCA94_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_80106EE4_1BD4D4_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_801072F4_1BD8E4_CakeFactory);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_CakeFactory/1B8DF0", func_8010740C_1BD9FC_CakeFactory);
