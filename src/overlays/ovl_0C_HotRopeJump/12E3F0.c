#include "common.h"
#include "types.h"

typedef struct UnkStruct_80016784 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
} UnkStruct_80016784;

typedef struct UnkRopeEffect {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ u8 flags;
    /* 0x11 */ char unk11[0xF];
    /* 0x20 */ Vec unk20;
    /* 0x2C */ Vec unk2C;
} UnkRopeEffect;

typedef union UnkMtxParts {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } part;
} UnkMtxParts;

extern void *D_801113A4_13CF94_HotRopeJump;
extern void *D_801113A0_13CF90_HotRopeJump;
extern s16 D_8011139C_13CF8C_HotRopeJump;
extern void func_800A4150_A4D50(float mf[4][4]);
extern f32 D_801016D0_1022D0[][4][4];
extern s16 D_800FD470_FE070;
extern UnkRopeEffect *D_80111394_13CF84_HotRopeJump;
extern void *D_801113BC_13CFAC_HotRopeJump[3];
extern void *D_801113C8_13CFB8_HotRopeJump[3];
extern void *D_801113AC_13CF9C_HotRopeJump[3];
extern s16 D_800FFFD6_100BD6;

void func_80105694_131284_HotRopeJump(s16, s16, UnkStruct_80016784 *, s16);
void func_80039B54_3A754(HmfData *, f32, D_800CCF58_main_Struct *, s32);
void func_801057B4_1313A4_HotRopeJump(HmfData *, s16, s16);
void func_800B1FA0_B2BA0(Mtx *, f32, f32, f32);
void func_800A3F10_A4B10(Mtx *, Mtx *, Mtx *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80102800_12E3F0_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80102C10_12E800_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80102D84_12E974_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80102DD0_12E9C0_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80102F18_12EB08_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80103060_12EC50_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_801031A8_12ED98_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_801032F0_12EEE0_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80103620_12F210_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80104518_130108_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_8010515C_130D4C_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80105214_130E04_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_8010530C_130EFC_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80105410_131000_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_801054E4_1310D4_HotRopeJump);

UnkStruct_80016784 *func_80105570_131160_HotRopeJump(s16 arg0, s16 arg1) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    D_800CCF58_main_Struct *s = &D_800F92B4_F9EB4[D_800FC834_FD434[arg0].unk02];
    UnkStruct_80016784 *p = HuMemMemoryAllocPerm(sizeof(UnkStruct_80016784));

    p->unk08 = HuMemMemoryAllocPerm(((s->unk02 + arg1) / arg1) * (s32)sizeof(Mtx) * hmf->unk16);
    p->unk04 = HuMemMemoryAllocPerm(hmf->unk16 * sizeof(s16));
    p->unk00 = s->unk02;
    p->unk02 = arg1;
    func_80105694_131284_HotRopeJump(arg0, arg1, p, -1);
    return p;
}

void func_80105694_131284_HotRopeJump(s16 arg0, s16 arg1, UnkStruct_80016784 *arg2, s16 arg3) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    D_800CCF58_main_Struct *s = &D_800F92B4_F9EB4[D_800FC834_FD434[arg0].unk02];
    s16 i;

    D_801113A4_13CF94_HotRopeJump = arg2->unk08;
    D_801113A0_13CF90_HotRopeJump = arg2->unk04;
    D_8011139C_13CF8C_HotRopeJump = 0;
    func_800A4150_A4D50(D_801016D0_1022D0[0]);
    for (i = 0; i < s->unk02; i += arg1) {
        func_80039B54_3A754(hmf, i, s, 1);
        D_800FD470_FE070 = 0;
        func_801057B4_1313A4_HotRopeJump(hmf, 0, arg3);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_801057B4_1313A4_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80105AB8_1316A8_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80105CD4_1318C4_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80105D74_131964_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80105D94_131984_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80105DC0_1319B0_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80105F80_131B70_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80106034_131C24_HotRopeJump);

void func_8010605C_131C4C_HotRopeJump(s16 arg0, f32 x, f32 y, f32 z) {
    UnkRopeEffect *effect = &D_80111394_13CF84_HotRopeJump[arg0];

    effect->unk20.x = x;
    effect->unk20.y = y;
    effect->unk20.z = z;
}

void func_8010608C_131C7C_HotRopeJump(s16 arg0, f32 x, f32 y, f32 z) {
    UnkRopeEffect *effect = &D_80111394_13CF84_HotRopeJump[arg0];

    effect->unk2C.x = x;
    effect->unk2C.y = y;
    effect->unk2C.z = z;
}

void func_801060BC_131CAC_HotRopeJump(s16 arg0, s32 flags) {
    UnkRopeEffect *effect = &D_80111394_13CF84_HotRopeJump[arg0];

    effect->flags |= flags;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_801060EC_131CDC_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80106124_131D14_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_801061B0_131DA0_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80107424_133014_HotRopeJump);

void func_8010777C_13336C_HotRopeJump(void) {
    s32 i;

    HuMemMemoryFreePerm(D_80111394_13CF84_HotRopeJump);
    for (i = 0; i < 3; i++) {
        HuMemMemoryFreePerm(D_801113BC_13CFAC_HotRopeJump[i]);
        HuMemMemoryFreePerm(D_801113C8_13CFB8_HotRopeJump[i]);
        HuMemMemoryFreePerm(D_801113AC_13CF9C_HotRopeJump[i]);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_8010781C_13340C_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_801078A4_133494_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80107928_133518_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80107A84_133674_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80107AE8_1336D8_HotRopeJump);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80107B4C_13373C_HotRopeJump);

void func_80107CA4_133894_HotRopeJump(s32 index, Vec *in, f32 *out) {
    HuCamera *camera = &D_800C9B80_CA780[index];
    Mtx *lookAt = &camera->mtxs[D_800FFFD6_100BD6].lookAtMtx;
    UnkMtxParts mtx;
    f32 viewX;
    f32 viewY;
    f32 viewZ;
    f32 depth;
    Mtx *m = &mtx.m;

    func_800B1FA0_B2BA0(m, in->x, in->y, in->z);
    func_800A3F10_A4B10(m, lookAt, m);
    viewX = (s32)((mtx.part.i[3][0] << 16) | mtx.part.f[3][0]) >> 16;
    viewY = (s32)((mtx.part.i[3][1] << 16) | mtx.part.f[3][1]) >> 16;
    viewZ = (s32)((mtx.part.i[3][2] << 16) | mtx.part.f[3][2]) >> 16;
    viewZ = viewZ * sinf(D_800C9B80_CA780[index].fov * (3.14 / 180.0) / 2.0) / cosf(D_800C9B80_CA780[index].fov * (3.14 / 180.0) / 2.0);
    depth = fabs(viewZ);
    if (depth != 0.0) {
        out[0] = (s16)(camera->viewports[D_800FFFD6_100BD6].vp.vscale[0] / 4.0 * viewX / depth / 1.3333333730697632) + camera->viewports[D_800FFFD6_100BD6].vp.vtrans[0] / 4.0;
        out[1] = (s16)(camera->viewports[D_800FFFD6_100BD6].vp.vscale[1] / 4.0 * -viewY / depth) + camera->viewports[D_800FFFD6_100BD6].vp.vtrans[1] / 4.0;
        out[2] = depth;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0C_HotRopeJump/12E3F0", func_80107F54_133B44_HotRopeJump);
