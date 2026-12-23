#include "common.h"
#include "game/mgplayer.h"

extern s32 D_801084A8_253B18_SneakNSnore;
extern f32 D_800BF7A0_C03A0;

void func_8000C460_D060(void);
void func_80106EA4_252514_SneakNSnore(omObjData *);

void func_80106DE0_252450_SneakNSnore(void) {
    s32 i;

    D_801084A8_253B18_SneakNSnore = rand8() >> 6;
    func_8000C460_D060();
    D_800BF7A0_C03A0 = 0.5f;
    for (i = 0; i < 4; i++) {
        D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(2, 11, 60, -1, func_80106EA4_252514_SneakNSnore);
        omSetStatBit(D_800FFFD8_100BD8[i], 0xA0);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/252450", func_80106EA4_252514_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/252450", func_801072E8_252958_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/252450", func_8010807C_2536EC_SneakNSnore);
