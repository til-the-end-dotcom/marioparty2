#include "common.h"

typedef struct UnkShell {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ s32 unk10[4];
    /* 0x20 */ char unk20[0xB0];
} UnkShell;

// sizeof 0xD0
extern UnkShell D_8010D740_1E1E20_ShellShocked[4];

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80105190_1D9870_ShellShocked);

void func_80105304_1D99E4_ShellShocked(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        UnkShell *shell = &D_8010D740_1E1E20_ShellShocked[i];

        for (j = 0; j < 4; j++) {
            shell->unk10[j] = 0;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80105360_1D9A40_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80105428_1D9B08_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80105648_1D9D28_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80105758_1D9E38_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80105960_1DA040_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_801060D0_1DA7B0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80106770_1DAE50_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80106D84_1DB464_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80106E4C_1DB52C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80107044_1DB724_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_801072FC_1DB9DC_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80107714_1DBDF4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80107738_1DBE18_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80107A90_1DC170_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80107AB8_1DC198_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80107B60_1DC240_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80107C04_1DC2E4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80107EF8_1DC5D8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80107FB4_1DC694_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80108034_1DC714_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_801080C0_1DC7A0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80108100_1DC7E0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80108190_1DC870_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_801083C4_1DCAA4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_8010856C_1DCC4C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80108714_1DCDF4_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_801087F8_1DCED8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_8010895C_1DD03C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_80108E68_1DD548_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D9870", func_8010913C_1DD81C_ShellShocked);
