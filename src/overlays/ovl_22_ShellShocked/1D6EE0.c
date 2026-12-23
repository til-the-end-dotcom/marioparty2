#include "common.h"

#define UNK_SIZE 4

extern Process *D_8010D5B0_1E1C90_ShellShocked;
extern s32 D_8010D5B4_1E1C94_ShellShocked;
extern s32 D_8010D5B8_1E1C98_ShellShocked;
extern Process *D_8010D5BC_1E1C9C_ShellShocked;
extern Process *D_8010D5C0_1E1CA0_ShellShocked;

void func_80102824_1D6F04_ShellShocked(void);
static void func_80102800_1D6EE0_ShellShocked(void);
Process* func_80103898_1D7F78_ShellShocked();
Process* func_801038B0_1D7F90_ShellShocked();
Process* func_801038F8_1D7FD8_ShellShocked();
Process* func_80103938_1D8018_ShellShocked();
Process* func_80103944_1D8024_ShellShocked();
void func_801091E0_1DD8C0_ShellShocked(omObjData *);
void func_8010281C_1D6EFC_ShellShocked(omObjData *object);
static void func_8010C66C_1E0D4C_ShellShocked(s32 arg0);

static void func_80102800_1D6EE0_ShellShocked(void) {
    func_80102824_1D6F04_ShellShocked();
}

void func_8010281C_1D6EFC_ShellShocked(omObjData *obj) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80102824_1D6F04_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80102B8C_1D726C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80102BC8_1D72A8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801031A4_1D7884_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801031BC_1D789C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103500_1D7BE0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103518_1D7BF8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010386C_1D7F4C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103884_1D7F64_ShellShocked);

Process *func_80103898_1D7F78_ShellShocked() {
    return D_8010D5B0_1E1C90_ShellShocked;
}

void func_801038A4_1D7F84_ShellShocked(s32 arg0) {
    D_8010D5B4_1E1C94_ShellShocked = arg0;
}

Process *func_801038B0_1D7F90_ShellShocked() {
    return D_8010D5B4_1E1C94_ShellShocked;
}

void func_801038BC_1D7F9C_ShellShocked(s32 arg0) {
    D_8010D5B8_1E1C98_ShellShocked = arg0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801038C8_1D7FA8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801038E0_1D7FC0_ShellShocked);

Process *func_801038F8_1D7FD8_ShellShocked() {
    return D_8010D5B8_1E1C98_ShellShocked;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103904_1D7FE4_ShellShocked);

Process *func_80103938_1D8018_ShellShocked() {
    return D_8010D5BC_1E1C9C_ShellShocked;
}

Process *func_80103944_1D8024_ShellShocked() {
    return D_8010D5C0_1E1CA0_ShellShocked;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103950_1D8030_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103998_1D8078_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801039BC_1D809C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801039F8_1D80D8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103B90_1D8270_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010CFAC_1E168C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D0A0_1E1780_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", jtbl_8010D0B8_1E1798_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", jtbl_8010D118_1E17F8_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D190_1E1870_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D198_1E1878_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80104CE0_1D93C0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80104D38_1D9418_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105014_1D96F4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105044_1D9724_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105068_1D9748_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801050D0_1D97B0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105190_1D9870_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105304_1D99E4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105360_1D9A40_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105428_1D9B08_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105648_1D9D28_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105758_1D9E38_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80105960_1DA040_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801060D0_1DA7B0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80106770_1DAE50_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80106D84_1DB464_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80106E4C_1DB52C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80107044_1DB724_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801072FC_1DB9DC_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80107714_1DBDF4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80107738_1DBE18_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80107A90_1DC170_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80107AB8_1DC198_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80107B60_1DC240_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80107C04_1DC2E4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80107EF8_1DC5D8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80107FB4_1DC694_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80108034_1DC714_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801080C0_1DC7A0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80108100_1DC7E0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80108190_1DC870_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801083C4_1DCAA4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010856C_1DCC4C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80108714_1DCDF4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801087F8_1DCED8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010895C_1DD03C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80108E68_1DD548_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010913C_1DD81C_ShellShocked);

void func_801091E0_1DD8C0_ShellShocked(omObjData *arg0) {
    arg0->func = func_8010281C_1D6EFC_ShellShocked;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801091F0_1DD8D0_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D2A0_1E1980_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D2B4_1E1994_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D2CC_1E19AC_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D2E0_1E19C0_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D2F8_1E19D8_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D310_1E19F0_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D324_1E1A04_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D338_1E1A18_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D34C_1E1A2C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D360_1E1A40_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D374_1E1A54_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D384_1E1A64_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D394_1E1A74_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D3A8_1E1A88_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D3B8_1E1A98_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D3C8_1E1AA8_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D3DC_1E1ABC_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D3EC_1E1ACC_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D3F4_1E1AD4_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D408_1E1AE8_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D418_1E1AF8_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D42C_1E1B0C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D440_1E1B20_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D450_1E1B30_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D458_1E1B38_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D46C_1E1B4C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D47C_1E1B5C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D48C_1E1B6C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D49C_1E1B7C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D4AC_1E1B8C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D4BC_1E1B9C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D4D0_1E1BB0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010991C_1DDFFC_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80109D08_1DE3E8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80109F4C_1DE62C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010A19C_1DE87C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010A1E4_1DE8C4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010A368_1DEA48_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", D_8010D510_1E1BF0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010A954_1DF034_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010B08C_1DF76C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010B0B4_1DF794_ShellShocked);

void func_8010B0DC_1DF7BC_ShellShocked(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010B0E4_1DF7C4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010B3EC_1DFACC_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010B494_1DFB74_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010B618_1DFCF8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010BB0C_1E01EC_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010BEB4_1E0594_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C000_1E06E0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C0A0_1E0780_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C100_1E07E0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C124_1E0804_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C1F0_1E08D0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C218_1E08F8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C57C_1E0C5C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C5C0_1E0CA0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C604_1E0CE4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C66C_1E0D4C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C6C4_1E0DA4_ShellShocked);

void func_8010C7AC_1E0E8C_ShellShocked(void) {
    s32 i;

    for (i = 0; i < UNK_SIZE; i++) {
        func_8010C66C_1E0D4C_ShellShocked(i);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C7E4_1E0EC4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C808_1E0EE8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C848_1E0F28_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C86C_1E0F4C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C890_1E0F70_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010C8AC_1E0F8C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010CA20_1E1100_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010CA68_1E1148_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010CAA4_1E1184_ShellShocked);
