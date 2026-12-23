#include "common.h"

extern Process *D_8010D5B0_1E1C90_ShellShocked;
extern s32 D_8010D5B4_1E1C94_ShellShocked;
extern s32 D_8010D5B8_1E1C98_ShellShocked;
extern Process *D_8010D5BC_1E1C9C_ShellShocked;
extern Process *D_8010D5C0_1E1CA0_ShellShocked;

void func_80102824_1D6F04_ShellShocked(void);
static void func_80102800_1D6EE0_ShellShocked(void);
Process* func_80103898_1D7F78_ShellShocked();
Process* func_801038B0_1D7F90_ShellShocked();
Process* func_801038F8_1D7FD8_ShellShocked();
Process* func_80103938_1D8018_ShellShocked();
Process* func_80103944_1D8024_ShellShocked();
void func_8010281C_1D6EFC_ShellShocked(omObjData *object);

static void func_80102800_1D6EE0_ShellShocked(void) {
    func_80102824_1D6F04_ShellShocked();
}

void func_8010281C_1D6EFC_ShellShocked(omObjData *obj) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80102824_1D6F04_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80102B8C_1D726C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80102BC8_1D72A8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801031A4_1D7884_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801031BC_1D789C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103500_1D7BE0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103518_1D7BF8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_8010386C_1D7F4C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103884_1D7F64_ShellShocked);

Process *func_80103898_1D7F78_ShellShocked() {
    return D_8010D5B0_1E1C90_ShellShocked;
}

void func_801038A4_1D7F84_ShellShocked(s32 arg0) {
    D_8010D5B4_1E1C94_ShellShocked = arg0;
}

Process *func_801038B0_1D7F90_ShellShocked() {
    return D_8010D5B4_1E1C94_ShellShocked;
}

void func_801038BC_1D7F9C_ShellShocked(s32 arg0) {
    D_8010D5B8_1E1C98_ShellShocked = arg0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801038C8_1D7FA8_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801038E0_1D7FC0_ShellShocked);

Process *func_801038F8_1D7FD8_ShellShocked() {
    return D_8010D5B8_1E1C98_ShellShocked;
}

void func_80103904_1D7FE4_ShellShocked(void) {
    D_8010D5BC_1E1C9C_ShellShocked = _CheckFlag(14);
    D_8010D5C0_1E1CA0_ShellShocked = _CheckFlag(12);
}

Process *func_80103938_1D8018_ShellShocked() {
    return D_8010D5BC_1E1C9C_ShellShocked;
}

Process *func_80103944_1D8024_ShellShocked() {
    return D_8010D5C0_1E1CA0_ShellShocked;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103950_1D8030_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_80103998_1D8078_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801039BC_1D809C_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D6EE0", func_801039F8_1D80D8_ShellShocked);
