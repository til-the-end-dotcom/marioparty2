#include "common.h"
#include "game/mgplayer.h"

extern u8 D_8010A4E3_11B963_LavaTileIsle;

void func_8000C460_D060(void);
void func_8010479C_115C1C_LavaTileIsle(omObjData *);

void func_801046E0_115B60_LavaTileIsle(void) {
    s32 i;
    omObjData *obj;

    D_8010A4E3_11B963_LavaTileIsle = (rand8() * 3u) / 32;
    func_8000C460_D060();
    D_800FC87A_FD47A = 0;
    for (i = 0; i < 4; i++) {
        obj = omAddObj(2, 13, 60, -1, func_8010479C_115C1C_LavaTileIsle);
        D_800FFFD8_100BD8[D_800FC87A_FD47A++] = obj;
        omSetStatBit(obj, 0xA0);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_8010479C_115C1C_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80104C94_116114_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_801052A8_116728_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80105400_116880_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_801057C0_116C40_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80105E34_1172B4_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80105E80_117300_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80105F6C_1173EC_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80106120_1175A0_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80106444_1178C4_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_801066D4_117B54_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_801069D8_117E58_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80106F2C_1183AC_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80107414_118894_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80107694_118B14_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80107B24_118FA4_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80107E3C_1192BC_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_801081C4_119644_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80108204_119684_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80108388_119808_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80108494_119914_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80108648_119AC8_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_801095BC_11AA3C_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80109E5C_11B2DC_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80109E70_11B2F0_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/115B60", func_80109F44_11B3C4_LavaTileIsle);
