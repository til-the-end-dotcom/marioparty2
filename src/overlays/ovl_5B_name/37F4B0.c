#include "common.h"
#include "types.h"

typedef struct MgmodePair {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} MgmodePair;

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80108F18_385BC8_name_5B);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80109398_386048_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80109408_3860B8_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_801094F8_3861A8_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80109B1C_3867CC_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010A0F0_386DA0_name_5B);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010A940_3875F0_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010ACBC_38796C_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010B5A8_388258_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010B654_388304_name_5B);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", D_801139A4_390654_name_5B);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", D_801139AC_39065C_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010C5D4_389284_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010C828_3894D8_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010CB88_389838_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010D6E8_38A398_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010D8B0_38A560_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010DA34_38A6E4_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010DCAC_38A95C_name_5B);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", D_801139B4_390664_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010DF24_38ABD4_name_5B);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", D_801139C0_390670_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010E618_38B2C8_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010ED80_38BA30_name_5B);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", D_801139C8_390678_name_5B);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", D_801139D0_390680_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8010F734_38C3E4_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_801101E8_38CE98_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80110770_38D420_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_8011083C_38D4EC_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80110908_38D5B8_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80110AF8_38D7A8_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80112094_38ED44_name_5B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5B_name/37F4B0", func_80112304_38EFB4_name_5B);
