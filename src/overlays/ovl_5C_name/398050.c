#include "common.h"
#include "types.h"
#include "game/sprite.h"
#include "game/hvq.h"
#include "game/board.h"

extern u16 D_801123F6_3A02B6_name_5C[5];
extern s16 D_801123F0_3A02B0_name_5C;
extern u16 D_801123F4_3A02B4_name_5C;
extern s16 D_801123F2_3A02B2_name_5C;

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/398050", D_801122CC_3A018C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010A190_398050_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010B050_398F10_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010B08C_398F4C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010B16C_39902C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010B96C_39982C_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/398050", D_8011230C_3A01CC_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010BA98_399958_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010D93C_39B7FC_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010DAD4_39B994_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/398050", D_80112314_3A01D4_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010DD00_39BBC0_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010DF5C_39BE1C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010E2AC_39C16C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010E318_39C1D8_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/398050", D_80112318_3A01D8_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010E560_39C420_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010E6D4_39C594_name_5C);

void func_8010E7C4_39C684_name_5C(void) {
    s16 i;

    func_8001AC44_1B844(D_801123F4_3A02B4_name_5C);
    SprAnimKill(D_801123F0_3A02B0_name_5C);
    for (i = 0; i < 5; i++) {
        func_8001AC44_1B844(D_801123F6_3A02B6_name_5C[i]);
    }
    SprAnimKill(D_801123F2_3A02B2_name_5C);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010E848_39C708_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010E8CC_39C78C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010EE64_39CD24_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010FB28_39D9E8_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010FBDC_39DA9C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010FC20_39DAE0_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010FFDC_39DE9C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_80110020_39DEE0_name_5C);
