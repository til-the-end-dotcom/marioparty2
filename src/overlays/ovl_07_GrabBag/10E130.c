#include "common.h"
#include "game/mgplayer.h"

void func_8000C018_CC18(u16);
void func_80104BC0_10E1D0_GrabBag(omObjData *);
void func_80105DEC_10F3FC_GrabBag(omObjData *);

void func_80104B20_10E130_GrabBag(void) {
    omObjData *obj;

    D_800F8FE0_F9BE0 = 0;
    func_8000C018_CC18(0);
    obj = omAddObj(5, 1, 0, -1, func_80104BC0_10E1D0_GrabBag);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = obj;
    omSetStatBit(obj, 0xA0);
    omSetStatBit(omAddObj(1, 1, 0, -1, func_80105DEC_10F3FC_GrabBag), 0xA0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10E130", func_80104BC0_10E1D0_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10E130", func_80104CB8_10E2C8_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10E130", func_80104D40_10E350_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10E130", func_80104D8C_10E39C_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10E130", func_801054D4_10EAE4_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10E130", func_80105D44_10F354_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10E130", func_80105DEC_10F3FC_GrabBag);
