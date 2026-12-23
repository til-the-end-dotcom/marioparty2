#include "common.h"

extern s8 D_801077E0_27F310_QuicksandCache;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E2B0", func_80106780_27E2B0_QuicksandCache);

void func_801067C0_27E2F0_QuicksandCache(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        if (D_801077E0_27F310_QuicksandCache == 0) {
            InitFadeOut(0, 20);
            D_801077E0_27F310_QuicksandCache = 1;
        } else if (func_8008F618_90218() == 0) {
            func_800794A8_7A0A8(40);
            func_80069770_6A370();
            omOvlReturnEx(1);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E2B0", func_80106838_27E368_QuicksandCache);
