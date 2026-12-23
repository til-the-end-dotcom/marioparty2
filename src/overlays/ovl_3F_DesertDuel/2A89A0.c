#include "common.h"
#include "game/board.h"

extern s32 D_80108C98_2AEE38_DesertDuel;
extern s32 D_80108C4C_2AEDEC_DesertDuel;
extern omObjData *D_80108CE0_2AEE80_DesertDuel;

void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80102D48_2A8EE8_DesertDuel(void);
void func_80104CE4_2AAE84_DesertDuel(omObjData *obj);
void func_80107350_2AD4F0_DesertDuel(omObjData *obj);
void func_80069764_6A364(s16 arg0);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_801089F0_2AEB90_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_801089FC_2AEB9C_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80102800_2A89A0_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_801029C0_2A8B60_DesertDuel);

void func_80102C3C_2A8DDC_DesertDuel(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80102C90_2A8E30_DesertDuel);

void func_80102D1C_2A8EBC_DesertDuel(void) {
    func_80102D48_2A8EE8_DesertDuel();
    while (TRUE) {
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108A14_2AEBB4_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80102D48_2A8EE8_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80104354_2AA4F4_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_801043E4_2AA584_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80104474_2AA614_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_801047AC_2AA94C_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80104844_2AA9E4_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108A44_2AEBE4_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_801049AC_2AAB4C_DesertDuel);

void func_80104C9C_2AAE3C_DesertDuel(void) {
    D_80108C4C_2AEDEC_DesertDuel = 210;
    D_80108CE0_2AEE80_DesertDuel = omAddObj(0x10, 0, 0, -1, func_80104CE4_2AAE84_DesertDuel);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80104CE4_2AAE84_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80104D28_2AAEC8_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80104DF4_2AAF94_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80104EF8_2AB098_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108A50_2AEBF0_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108A68_2AEC08_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108A78_2AEC18_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108A7C_2AEC1C_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80105054_2AB1F4_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_801058C8_2ABA68_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80105AAC_2ABC4C_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80105DB8_2ABF58_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80106040_2AC1E0_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80106328_2AC4C8_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108AB8_2AEC58_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108ABC_2AEC5C_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108AC0_2AEC60_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108AC4_2AEC64_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80106600_2AC7A0_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108AF0_2AEC90_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108B08_2AECA8_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108B20_2AECC0_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80106988_2ACB28_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108B38_2AECD8_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80106C94_2ACE34_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80107018_2AD1B8_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80107128_2AD2C8_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_801071C8_2AD368_DesertDuel);

void func_80107314_2AD4B4_DesertDuel(void) {
    omAddObj(0x10, 0, 0, -1, func_80107350_2AD4F0_DesertDuel);
    func_80069764_6A364(60);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80107350_2AD4F0_DesertDuel);

void func_801073A8_2AD548_DesertDuel(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108B50_2AECF0_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_801073FC_2AD59C_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80107940_2ADAE0_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80107A00_2ADBA0_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80107BF8_2ADD98_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108B68_2AED08_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108BE8_2AED88_DesertDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108BF8_2AED98_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80107EE4_2AE084_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80108580_2AE720_DesertDuel);

s32 func_80108720_2AE8C0_DesertDuel(void) {
    return D_80108C98_2AEE38_DesertDuel;
}
