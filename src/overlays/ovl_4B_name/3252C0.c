#include "common.h"
#include "game/board.h"

void func_801028DC_32539C_name_4B(void);
void func_80102C6C_32572C_name_4B(s16 arg0);

extern Object *D_80103108_325BC8_name_4B;
extern Object *D_80103110_325BD0_name_4B[];

void func_801029BC_32547C_name_4B(void);
void func_80102A2C_3254EC_name_4B(void);
void func_80102D64_325824_name_4B(void);

void func_80102830_3252F0_name_4B(void) {
    GwSystem.current_board_index = 6;
    _SetFlag(13);
    omInitObjMan(10, 0);
    omOvlGotoEx(0x3D, 0, 0x192);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102874_325334_name_4B);

void func_801028DC_32539C_name_4B(void) {
    omInitObjMan(160, 80);
    func_80026DAC_279AC(1, 100, 100, 100);
    func_80026DAC_279AC(2, 200, 200, 200);
    func_80062E10_63A10(43, 70, 45, 0);
    func_801029BC_32547C_name_4B();
    func_80102A2C_3254EC_name_4B();
    func_80102D64_325824_name_4B();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102950_325410_name_4B);

void func_80102990_325450_name_4B(void) {
    func_80020070_20C70(1U);
    func_801028DC_32539C_name_4B();
    func_80066C34_67834(1U);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_801029BC_32547C_name_4B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102A2C_3254EC_name_4B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102A9C_32555C_name_4B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102B0C_3255CC_name_4B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102C6C_32572C_name_4B);

void func_80102D64_325824_name_4B(void) {
    s32 i;

    D_80103108_325BC8_name_4B = NULL;
    for (i = 0; i < 9; i++) {
        D_80103110_325BD0_name_4B[i] = 0;
        func_80102C6C_32572C_name_4B(i);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102DC4_325884_name_4B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102DE8_3258A8_name_4B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102FC8_325A88_name_4B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102FF4_325AB4_name_4B);
