#include "common.h"

typedef struct DuelObjWork {
    /* 0x000 */ char unk_00[0x180];
    /* 0x180 */ s16 unk_180[16];
    /* 0x1A0 */ s16 unk_1A0[16];
} DuelObjWork;

extern omObjData *D_80112638_352E98_name_50;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010D360_34DBC0_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010D3F4_34DC54_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010D614_34DE74_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010E164_34E9C4_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010E478_34ECD8_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010F1A8_34FA08_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010F79C_34FFFC_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_801100EC_35094C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8011039C_350BFC_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8011099C_3511FC_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_80110B1C_35137C_name_50);

s32 func_80110E5C_3516BC_name_50(void) {
    DuelObjWork *work = D_80112638_352E98_name_50->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->unk_180[i] != 0) {
            return 1;
        }
    }
    return 0;
}

void func_80110E9C_3516FC_name_50(void) {
    DuelObjWork *work = D_80112638_352E98_name_50->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        func_8002308C_23C8C(work->unk_1A0[i]);
    }
    omDelObj(D_80112638_352E98_name_50);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_80110EFC_35175C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_80110F10_351770_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_80110F20_351780_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_801112EC_351B4C_name_50);
