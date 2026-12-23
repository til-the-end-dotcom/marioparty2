#include "common.h"

void func_80102830_37F2C0_name_5A(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5A_name/37F290", func_80102830_37F2C0_name_5A);

void func_801029C8_37F458_name_5A(void) {
    omInitObjMan(0xA, 0xA);
    func_80079128_79D28();
    omAddPrcObj(func_80102830_37F2C0_name_5A, 0x1005, 0, 0);
}
