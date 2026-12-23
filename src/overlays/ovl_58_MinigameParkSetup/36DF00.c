#include "common.h"
#include "game/mgmode.h"
#include "types.h"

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
typedef struct UnkSaveSlot {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 unk06;
} UnkSaveSlot;
extern UnkSaveSlot *D_801137D0_37EED0_MinigameParkSetup[];
extern u16 D_80112B42_37E242_MinigameParkSetup;
extern s16 D_80112B44_37E244_MinigameParkSetup;
void func_80110350_37BA50_MinigameParkSetup(s32);
void func_8010ED54_37A454_MinigameParkSetup(void);
void func_80110A28_37C128_MinigameParkSetup(omObjData *);
void func_80112454_37DB54_MinigameParkSetup(ModelPose *, s16, s16);
extern s16 D_801138B0_37EFB0_MinigameParkSetup[];
extern s16 D_80113970_37F070_MinigameParkSetup[];
extern f32 D_800FA5BC_FB1BC[];
extern f32 D_80101078_101C78;
extern f32 D_800F8410_F9010;
extern u16 D_8010163C_10223C[4];
extern Vec D_80113BF8_37F2F8_MinigameParkSetup;
extern f32 D_801135C0_37ECC0_MinigameParkSetup;
extern f32 D_80113E24_37F524_MinigameParkSetup;
extern f32 D_80113BF4_37F2F4_MinigameParkSetup;
extern s8 D_801135C4_37ECC4_MinigameParkSetup;
extern Vec D_8011388C_37EF8C_MinigameParkSetup;
extern Vec D_80113930_37F030_MinigameParkSetup;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80102800_36DF00_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80102A60_36E160_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80102CAC_36E3AC_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80102F00_36E600_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80103140_36E840_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_801033E0_36EAE0_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_8010395C_36F05C_MinigameParkSetup);

void func_80103A88_36F188_MinigameParkSetup(void) {
    func_80110350_37BA50_MinigameParkSetup(0x53);
    if (func_801103A4_37BAA4_MinigameParkSetup() == 0) {
        func_8010ED54_37A454_MinigameParkSetup();
    }
}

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

void func_801070FC_3727FC_MinigameParkSetup(s16 arg0, u16 arg1) {
    D_801137D0_37EED0_MinigameParkSetup[arg0]->unk06 = arg1;
}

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

void func_8010B6B4_376DB4_MinigameParkSetup(s16 id, MgmodePair *pos) {
    pos->unk00 = D_800F93FC_F9FFC[id].unkA;
    pos->unk02 = D_800F93FC_F9FFC[id].unkC;
}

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

void func_801109C8_37C0C8_MinigameParkSetup(omObjData *obj) {
    if (D_80112B42_37E242_MinigameParkSetup != 0 || D_801011FC_101DFC != 0) {
        if (D_80112B44_37E244_MinigameParkSetup == 0) {
            InitFadeOut(0, 8);
        }
        obj->func = func_80110A28_37C128_MinigameParkSetup;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80110A28_37C128_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80110AF0_37C1F0_MinigameParkSetup);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_58_MinigameParkSetup/36DF00", func_80110B98_37C298_MinigameParkSetup);

void func_80111328_37CA28_MinigameParkSetup(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    D_8011392C_37F02C_MinigameParkSetup = 0;
    D_8011392A_37F02A_MinigameParkSetup = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(0x900F8), 0, 1);
    func_8001A788_1B388(D_8011392A_37F02A_MinigameParkSetup, 1);
    espPosSet(D_8011392A_37F02A_MinigameParkSetup, 160, 120);
    espDispOff(D_8011392A_37F02A_MinigameParkSetup);
    D_80113864_37EF64_MinigameParkSetup = 160;
    D_80113866_37EF66_MinigameParkSetup = 120;
    D_80113868_37EF68_MinigameParkSetup = 10;
    omAddPrcObj(func_801115BC_37CCBC_MinigameParkSetup, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (D_8011392C_37F02C_MinigameParkSetup != 0) {
            if (prev != D_8011386A_37EF6A_MinigameParkSetup && D_8011386A_37EF6A_MinigameParkSetup != -1) {
                x0 = D_80113864_37EF64_MinigameParkSetup;
                y0 = D_80113866_37EF66_MinigameParkSetup;
                dx = D_80113860_37EF60_MinigameParkSetup[D_8011386A_37EF6A_MinigameParkSetup].unk00 - D_80113864_37EF64_MinigameParkSetup;
                dy = D_80113860_37EF60_MinigameParkSetup[D_8011386A_37EF6A_MinigameParkSetup].unk02 - D_80113866_37EF66_MinigameParkSetup;
                for (i = 1; i <= D_80113868_37EF68_MinigameParkSetup; i++) {
                    s = func_800B83C0_B8FC0(90.0f / D_80113868_37EF68_MinigameParkSetup * i);
                    D_80113864_37EF64_MinigameParkSetup = (s16)(x0 + dx * s);
                    D_80113866_37EF66_MinigameParkSetup = (s16)(y0 + dy * s);
                    espPosSet(D_8011392A_37F02A_MinigameParkSetup, D_80113864_37EF64_MinigameParkSetup, D_80113866_37EF66_MinigameParkSetup);
                    HuPrcVSleep();
                }
                prev = D_8011386A_37EF6A_MinigameParkSetup;
            }
        } else {
            prev = D_8011386A_37EF6A_MinigameParkSetup;
        }
        espPosSet(D_8011392A_37F02A_MinigameParkSetup, D_80113864_37EF64_MinigameParkSetup, D_80113866_37EF66_MinigameParkSetup);
    }
}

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

void func_80111768_37CE68_MinigameParkSetup(omObjData *obj) {
    f32 spd;
    f32 rx;
    f32 ry;
    f32 len;
    f32 s;

    if (D_800F9D24_FA924[1] & 0x20) {
        D_800FA610_FB210 = (D_800F9D24_FA924[0] & 0x2000) ? D_800FA610_FB210 + 30.0f : D_800FA610_FB210 + 10.0f;
    }
    if ((D_800F9D24_FA924[1] & 0x10) && D_800FA610_FB210 - 10.0f != 0.0f) {
        D_800FA610_FB210 = (D_800F9D24_FA924[1] & 0x2000) ? D_800FA610_FB210 - 30.0f : D_800FA610_FB210 - 10.0f;
    }
    rx = D_80113BF8_37F2F8_MinigameParkSetup.x;
    ry = D_80113BF8_37F2F8_MinigameParkSetup.y;
    spd = (D_800F9D24_FA924[1] & 0x2000) ? 5.0f : 2.0f;
    ry += (-D_800F870C_F930C[1] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    D_80113BF8_37F2F8_MinigameParkSetup.y = ry;
    rx += (s8)(D_800FDC94_FE894[1] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    D_80113BF8_37F2F8_MinigameParkSetup.x = rx;
    D_800FD474_FE074.x = (s16)D_80113BF8_37F2F8_MinigameParkSetup.x;
    D_800FD474_FE074.y = (s16)D_80113BF8_37F2F8_MinigameParkSetup.y;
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
        D_801135C0_37ECC0_MinigameParkSetup += 1.0f;
    }
    if (D_800F9D24_FA924[1] & 1) {
        D_801135C0_37ECC0_MinigameParkSetup -= 1.0f;
    }
    func_800202DC_20EDC(0, D_801135C0_37ECC0_MinigameParkSetup, D_80113E24_37F524_MinigameParkSetup, D_80113BF4_37F2F4_MinigameParkSetup);
    if (D_8010163C_10223C[1] & 0x4000) {
        osSyncPrintf("CRot   (%f,%f,%f)\n", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
        osSyncPrintf("Center (%f,%f,%f)\n", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
        osSyncPrintf("CZoom  %f CFovy %f\n", D_800FA610_FB210, D_801135C0_37ECC0_MinigameParkSetup);
    }
}

void func_80111D8C_37D48C_MinigameParkSetup(void) {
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
        if (D_801135C4_37ECC4_MinigameParkSetup == 0) {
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
            up.x = MS_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MS_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MS_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = D_8011388C_37EF8C_MinigameParkSetup;
            at = D_80113930_37F030_MinigameParkSetup;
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

void func_80112360_37DA60_MinigameParkSetup(ModelPose *poses) {
    ModelPose *pose = poses;
    s16 model;
    s16 i;

    for (i = 0; pose->file != -1; pose++, i++) {
        model = func_80018A98_19698(pose->file, pose->attr | 0x288);
        D_801138B0_37EFB0_MinigameParkSetup[i] = model;
        func_80112454_37DB54_MinigameParkSetup(poses, i, model);
        D_80113970_37F070_MinigameParkSetup[i] = func_80029E14_2AA14(model);
        if (D_80113970_37F070_MinigameParkSetup[i] != -1) {
            func_80029E80_2AA80(model, -1, pose->motAttr);
        }
    }
}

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
