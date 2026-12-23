#include "common.h"
#include "types.h"

s16 func_8003DF08_3EB08(void *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_80106610_339250_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_801066A4_3392E4_name_4F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4F_name/339250", D_801103BC_342FFC_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_80106840_339480_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_801072C0_339F00_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010763C_33A27C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_801078B0_33A4F0_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_801079D4_33A614_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_80107BE8_33A828_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_80107DD8_33AA18_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_80107FC8_33AC08_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_801084F4_33B134_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_80108900_33B540_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_801089AC_33B5EC_name_4F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4F_name/339250", D_801103C8_343008_name_4F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4F_name/339250", D_801103DC_34301C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_80108B30_33B770_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010A150_33CD90_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010A4A8_33D0E8_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010A6A0_33D2E0_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010A8AC_33D4EC_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010ADA0_33D9E0_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010AED4_33DB14_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010B4E8_33E128_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010B620_33E260_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010C7CC_33F40C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010CA90_33F6D0_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010CC2C_33F86C_name_4F);

s16 func_8010CDD4_33FA14_name_4F(s32 id) {
    void *data = DataRead(id);
    s16 ret = func_8003DF08_3EB08(data);

    HuMemMemoryFreePerm(data);
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010CE1C_33FA5C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010CFC4_33FC04_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010D114_33FD54_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/339250", func_8010D15C_33FD9C_name_4F);
