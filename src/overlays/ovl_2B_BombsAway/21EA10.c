#include "common.h"
#include "types.h"

extern s16 D_8010DFE2_2243D2_BombsAway;
extern s16 D_8010E520_224910_BombsAway;
extern void *D_8010E524_224914_BombsAway;
extern u8 D_800FDBE0_FE7E0;

void func_80109164_21F554_BombsAway();
f32 func_80108A4C_21EE3C_BombsAway(f32 x, f32 y);
void func_80109118_21F508_BombsAway(omObjData *);
void func_80109128_21F518_BombsAway();
void func_8010A4BC_2208AC_BombsAway(void);
void func_8010AC2C_22101C_BombsAway(s32);
void func_8010A298_220688_BombsAway(void);
void func_8010BFAC_22239C_BombsAway(void);
void func_8010A4CC_2208BC_BombsAway(void);
void func_8010AD18_221108_BombsAway(void);
void func_80109908_21FCF8_BombsAway(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80108620_21EA10_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_801086A0_21EA90_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80108794_21EB84_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80108810_21EC00_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010883C_21EC2C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80108868_21EC58_BombsAway);

void func_801088FC_21ECEC_BombsAway(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

void func_80108998_21ED88_BombsAway(Vec *vec) {
    f32 length = vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;

    length = sqrtf(length);
    if (length != 0.0f) {
        length = 1.0 / length;
        vec->x = length * vec->x;
        vec->y = length * vec->y;
        vec->z = length * vec->z;
    }
}

f32 func_80108A4C_21EE3C_BombsAway(f32 x, f32 y) {
    f32 angle = func_800B75A8_B81A8(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

void func_80108ACC_21EEBC_BombsAway(Vec *dir, f32 *out) {
    f32 xz = sqrtf(dir->x * dir->x + dir->z * dir->z);

    *out++ = func_80108A4C_21EE3C_BombsAway(xz, -dir->y);
    *out++ = func_80108A4C_21EE3C_BombsAway(dir->z, dir->x);
    *out = 0.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80108B54_21EF44_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80108CFC_21F0EC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80108DE0_21F1D0_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80108E98_21F288_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80108F40_21F330_BombsAway);

void func_80109118_21F508_BombsAway(omObjData *arg0) {
    arg0->func = func_80109128_21F518_BombsAway;
}

void func_80109128_21F518_BombsAway(void) {
    func_80109908_21FCF8_BombsAway();
    func_8010A298_220688_BombsAway();
    func_8010A4CC_2208BC_BombsAway();
    func_8010BFAC_22239C_BombsAway();
    func_8010AD18_221108_BombsAway();
}

void func_80109164_21F554_BombsAway(s32 arg0) {
    func_8010AC2C_22101C_BombsAway(arg0);
}

void func_80109180_21F570_BombsAway(void) {
    D_800FD474_FE074.x = -22.0f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_8010274C_10334C.x = -5.0f;
    D_8010274C_10334C.y = 254.5f;
    D_8010274C_10334C.z = 1.0f;
    D_800FA610_FB210 = 1378.0f;
}

void func_801091F4_21F5E4_BombsAway(void) {
    D_800FD474_FE074.x = 3.0f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_8010274C_10334C.x = -5.0f;
    D_8010274C_10334C.y = 133.2f;
    D_8010274C_10334C.z = -1000.0f;
    D_800FA610_FB210 = 1200.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80109264_21F654_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80109810_21FC00_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80109908_21FCF8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_801099C4_21FDB4_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_80109A68_21FE58_BombsAway);

void func_8010A0D0_2204C0_BombsAway(s32 modelId, HuSprite_Unk84_Struct *anim, s32 frame) {
    HmfModel *model = &D_800FC834_FD434[modelId];
    HmfData *hmf = model->hmf;
    Gfx *gfx = hmf->unk3C->unk00[D_800FDBE0_FE7E0 + 1];

    hmf->unk3C->unk00[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x02, osVirtualToPhysical(anim->unk00[frame].unk00));
    gSPDisplayList(&gfx[2], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPPipeSync(&gfx[3]);
    gSPEndDisplayList(&gfx[4]);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010A198_220588_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010A1EC_2205DC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010A298_220688_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010A350_220740_BombsAway);

void func_8010A4BC_2208AC_BombsAway(void) {
    D_8010DFE2_2243D2_BombsAway = TRUE;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010A4CC_2208BC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010AA9C_220E8C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010AB08_220EF8_BombsAway);

void func_8010AC2C_22101C_BombsAway(s32 arg0) {
    func_800298A4_2A4A4(D_8010E520_224910_BombsAway, 4, 4);
    func_800271D8_27DD8(D_8010E524_224914_BombsAway);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010AC60_221050_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010AD18_221108_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010ADF8_2211E8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010B1AC_22159C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010B214_221604_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010B3B8_2217A8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010B6FC_221AEC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010B7BC_221BAC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010BD44_222134_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010BE7C_22226C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010BFAC_22239C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010C444_222834_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010C8A0_222C90_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/21EA10", func_8010CBF0_222FE0_BombsAway);
