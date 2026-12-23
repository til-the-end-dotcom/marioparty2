#include "common.h"
#include "types.h"

typedef struct BoardResultSprSlot {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 group;
} BoardResultSprSlot;

extern Vec D_80106B78_35D158_name_52;
extern omObjData *D_801067FC_35CDDC_name_52[];
extern BoardResultSprSlot D_80106B60_35D140_name_52[];
extern s16 D_80106B72_35D152_name_52;

void func_80102EDC_3594BC_name_52(void);
void func_80103338_359918_name_52(void);
void func_80105C24_35C204_name_52(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80102800_358DE0_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_801028C4_358EA4_name_52);

void func_80102978_358F58_name_52(void) {
    func_8006AE14_6BA14(&D_80106B78_35D158_name_52);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AA0_35D080_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80102998_358F78_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80102AA0_359080_name_52);

void func_80102EDC_3594BC_name_52(void) {
    s32 i = 0;
    omObjData **objs = D_801067FC_35CDDC_name_52;
    BoardResultSprSlot *slots = D_80106B60_35D140_name_52;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i].group);
    }
    SprAnimKill(D_80106B72_35D152_name_52);
    HuPrcVSleep();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80102F78_359558_name_52);

void func_80103338_359918_name_52(void) {
    s32 i = 0;
    omObjData **objs = D_801067FC_35CDDC_name_52;
    BoardResultSprSlot *slots = D_80106B60_35D140_name_52;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i].group);
    }
    SprAnimKill(D_80106B72_35D152_name_52);
    HuPrcVSleep();
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AC8_35D0A8_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_801033D4_3599B4_name_52);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AD8_35D0B8_name_52);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AE8_35D0C8_name_52);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AF8_35D0D8_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80103814_359DF4_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105574_35BB54_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105640_35BC20_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105674_35BC54_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105A48_35C028_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105B8C_35C16C_name_52);

void func_80105C24_35C204_name_52(void) {
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105C48_35C228_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_8010604C_35C62C_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_8010670C_35CCEC_name_52);
