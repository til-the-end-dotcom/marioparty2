#include "common.h"

void func_80104D38_1D9418_ShellShocked(omObjData *);
void func_80104CE0_1D93C0_ShellShocked(omObjData *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", func_80103B90_1D8270_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", D_8010CFAC_1E168C_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", D_8010D0A0_1E1780_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", jtbl_8010D0B8_1E1798_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", jtbl_8010D118_1E17F8_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", D_8010D190_1E1870_ShellShocked);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", D_8010D198_1E1878_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", func_80104CE0_1D93C0_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", func_80104D38_1D9418_ShellShocked);

void func_80105014_1D96F4_ShellShocked(omObjData *obj) {
    func_80104D38_1D9418_ShellShocked(obj);
    obj->func = func_80104CE0_1D93C0_ShellShocked;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", func_80105044_1D9724_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", func_80105068_1D9748_ShellShocked);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_22_ShellShocked/1D8270", func_801050D0_1D97B0_ShellShocked);
