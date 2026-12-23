#include "common.h"
#include "types.h"

extern s32 D_80111D30_3E4250_TitleScreenAndIntro;

void func_80102830_3D4D50_TitleScreenAndIntro(void);
void func_80102A38_3D4F58_TitleScreenAndIntro(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4D20", func_80102830_3D4D50_TitleScreenAndIntro);

void func_80102998_3D4EB8_TitleScreenAndIntro(void) {
    D_80111D30_3E4250_TitleScreenAndIntro = 0;
    func_80102830_3D4D50_TitleScreenAndIntro();
    func_80102A38_3D4F58_TitleScreenAndIntro();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4D20", func_801029C0_3D4EE0_TitleScreenAndIntro);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_TitleScreenAndIntro/3D4D20", func_801029EC_3D4F0C_TitleScreenAndIntro);
