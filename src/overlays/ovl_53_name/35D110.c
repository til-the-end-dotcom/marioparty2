#include "common.h"
#include "types.h"

extern s32 D_80105DC4_3606D4_name_53;
extern s32 D_80105DC8_3606D8_name_53;
extern s16 D_80105DBA_3606CA_name_53;
extern s16 D_80105DBC_3606CC_name_53;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102800_35D110_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102A08_35D318_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102D28_35D638_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102D54_35D664_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102E84_35D794_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102ED0_35D7E0_name_53);

s32 func_80103ECC_35E7DC_name_53(void) {
    return D_80105DC4_3606D4_name_53;
}

s32 func_80103ED8_35E7E8_name_53(void) {
    return D_80105DC8_3606D8_name_53;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80103EE4_35E7F4_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80103F00_35E810_name_53);

void func_80103FB8_35E8C8_name_53(void) {
    if (D_80105DBA_3606CA_name_53 != -1) {
        SprKill(D_80105DBA_3606CA_name_53);
        D_80105DBA_3606CA_name_53 = -1;
    }
    if (D_80105DBC_3606CC_name_53 != -1) {
        SprAnimKill(D_80105DBC_3606CC_name_53);
        D_80105DBC_3606CC_name_53 = -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_8010401C_35E92C_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_801041E4_35EAF4_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_801044A8_35EDB8_name_53);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_53_name/35D110", D_80105D58_360668_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104570_35EE80_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104A30_35F340_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104A40_35F350_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104AEC_35F3FC_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104D6C_35F67C_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105088_35F998_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105150_35FA60_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_8010565C_35FF6C_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105870_360180_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105948_360258_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105A10_360320_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105B24_360434_name_53);
