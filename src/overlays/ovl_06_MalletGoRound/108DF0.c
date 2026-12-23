#include "common.h"
#include "types.h"

extern s8 D_801084BC_10BC7C_MalletGoRound;
void func_801083F8_10BBB8_MalletGoRound(void);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", D_801085B0_10BD70_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", D_801085DC_10BD9C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_80105630_108DF0_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_80105EEC_1096AC_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_801062EC_109AAC_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_80106C7C_10A43C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_801079EC_10B1AC_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_80107F50_10B710_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_801082A8_10BA68_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_801083D8_10BB98_MalletGoRound);

void func_801083F8_10BBB8_MalletGoRound(void) {
    D_801084BC_10BC7C_MalletGoRound = 0;
}

void func_80108404_10BBC4_MalletGoRound(s16 model, s32 value) {
    HmfModel *m = &D_800FC834_FD434[model];

    m->hmf->unk98->unk08 = (s16)value;
}
