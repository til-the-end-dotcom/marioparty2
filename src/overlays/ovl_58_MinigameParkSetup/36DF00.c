#include "common.h"
#include "types.h"

typedef struct MgmodePair {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} MgmodePair;

extern s16 D_80113818_37EF18_MinigameParkSetup;
extern s16 D_8011392A_37F02A_MinigameParkSetup;
extern s16 D_8011392C_37F02C_MinigameParkSetup;
extern u16 D_80113864_37EF64_MinigameParkSetup;
extern u16 D_80113866_37EF66_MinigameParkSetup;
extern s16 D_8011386A_37EF6A_MinigameParkSetup;
extern MgmodePair *D_80113860_37EF60_MinigameParkSetup;
extern s16 D_80113868_37EF68_MinigameParkSetup;

s32 func_801103A4_37BAA4_MinigameParkSetup();
void func_801104DC_37BBDC_MinigameParkSetup();
void func_8001A6BC_1B2BC(u16, s16);
void func_801115BC_37CCBC_MinigameParkSetup(void);
void func_80111744_37CE44_MinigameParkSetup(s32*);
void func_80025830_26430(f32 (*)[4], f32, f32, f32);
void func_80025884_26484(f32 (*)[4], f32, f32, f32);
void func_80025BA4_267A4(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80102800_36DF00_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80102A60_36E160_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80102CAC_36E3AC_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80102F00_36E600_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80103140_36E840_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801033E0_36EAE0_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010395C_36F05C_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80103A88_36F188_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80103ABC_36F1BC_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_80113618_37ED18_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_80113620_37ED20_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80103F38_36F638_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801051BC_3708BC_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_80113630_37ED30_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801052B4_3709B4_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80106A00_372100_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80106AB4_3721B4_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80106AF8_3721F8_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80107014_372714_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80107030_372730_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801070B0_3727B0_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801070E0_3727E0_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801070FC_3727FC_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80107118_372818_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80107134_372834_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80107180_372880_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801074CC_372BCC_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801075C8_372CC8_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80107604_372D04_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_80113638_37ED38_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_8011365C_37ED5C_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_8011368C_37ED8C_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80107644_372D44_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80108BA8_3742A8_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80108C0C_37430C_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010903C_37473C_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_8011369C_37ED9C_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_801136A4_37EDA4_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_801136AC_37EDAC_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_801136B4_37EDB4_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_801136BC_37EDBC_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80109478_374B78_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010A02C_37572C_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010A1E8_3758E8_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010B6B4_376DB4_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_801136F4_37EDF4_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010B6E8_376DE8_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010C4B4_377BB4_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010C6C8_377DC8_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010D260_378960_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010E1F0_3798F0_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010E2B8_3799B8_MinigameParkSetup);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", D_80113710_37EE10_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010E460_379B60_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010ED54_37A454_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010EEF8_37A5F8_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010EF58_37A658_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010F0A4_37A7A4_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010F358_37AA58_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010FB00_37B200_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80110278_37B978_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80110350_37BA50_MinigameParkSetup);

s32 func_801103A4_37BAA4_MinigameParkSetup(void) {
    while (func_8008BA30_8C630(D_80113818_37EF18_MinigameParkSetup) != 0) {
        HuPrcVSleep();
    }
    if (D_800F920C_F9E0C[D_80113818_37EF18_MinigameParkSetup].unk_30 != 0) {
        return func_8008BB48_8C748(D_80113818_37EF18_MinigameParkSetup, 0, 0);
    }
    return 0;
}

s32 func_8011042C_37BB2C_MinigameParkSetup(void) {
    while (func_8008BA30_8C630(D_80113818_37EF18_MinigameParkSetup) != 0) {
        HuPrcVSleep();
    }
    if (D_800F920C_F9E0C[D_80113818_37EF18_MinigameParkSetup].unk_30 != 0) {
        return func_8008BB48_8C748(D_80113818_37EF18_MinigameParkSetup, 1, 0);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801104B4_37BBB4_MinigameParkSetup);

void func_801104DC_37BBDC_MinigameParkSetup(void) {
    func_8008AD44_8B944(D_80113818_37EF18_MinigameParkSetup);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801104FC_37BBFC_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801105B8_37BCB8_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8011060C_37BD0C_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80110678_37BD78_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801109C8_37C0C8_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80110A28_37C128_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80110AF0_37C1F0_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80110B98_37C298_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80111328_37CA28_MinigameParkSetup);

void func_801115BC_37CCBC_MinigameParkSetup(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == D_8011392C_37F02C_MinigameParkSetup) {
            continue;
        }
        if (D_8011392C_37F02C_MinigameParkSetup != 0) {
            espDispOn(D_8011392A_37F02A_MinigameParkSetup);
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_8011392A_37F02A_MinigameParkSetup, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_8011392A_37F02A_MinigameParkSetup, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(D_8011392A_37F02A_MinigameParkSetup);
        }
        prev = D_8011392C_37F02C_MinigameParkSetup;
    }
}

void func_8011170C_37CE0C_MinigameParkSetup(s16 index) {
    D_80113864_37EF64_MinigameParkSetup = D_80113860_37EF60_MinigameParkSetup[index].unk00;
    D_80113866_37EF66_MinigameParkSetup = D_80113860_37EF60_MinigameParkSetup[index].unk02;
    D_8011386A_37EF6A_MinigameParkSetup = index;
}

/* Set pointer to swapchain task's ucode addresses */
void func_80111744_37CE44_MinigameParkSetup(s32 *uCodeAdresses) {
    D_80113860_37EF60_MinigameParkSetup = uCodeAdresses;
}

void func_80111750_37CE50_MinigameParkSetup(s16 arg0) {
    D_80113868_37EF68_MinigameParkSetup = arg0;
}

void func_8011175C_37CE5C_MinigameParkSetup(s16 arg0) {
    D_8011386A_37EF6A_MinigameParkSetup = arg0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80111768_37CE68_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80111D8C_37D48C_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80112360_37DA60_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80112454_37DB54_MinigameParkSetup);

void func_80112810_37DF10_MinigameParkSetup(s16 mdl, Vec *out, f32 (*hook)[4]) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80112910_37E010_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80112950_37E050_MinigameParkSetup);
