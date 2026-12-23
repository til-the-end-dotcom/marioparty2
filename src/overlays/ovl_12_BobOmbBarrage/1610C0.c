#include "common.h"
#include "types.h"

extern Process *D_80109310_167630_BobOmbBarrage;
extern s32 *D_80109318_167638_BobOmbBarrage;
extern Process *D_8010931C_16763C_BobOmbBarrage;

Process* func_801035B4_1618D4_BobOmbBarrage();
void func_801035F8_161918_BobOmbBarrage(s32*);
Process* func_80103604_161924_BobOmbBarrage();
Process* func_8010364C_16196C_BobOmbBarrage();
void func_80102E60_161180_BobOmbBarrage(omObjData *);
void func_801033F4_161714_BobOmbBarrage(omObjData *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_80102DA0_1610C0_BobOmbBarrage);

omObjData *func_80102E14_161134_BobOmbBarrage(void) {
    omObjData *obj = omAddObj(6, 16, 0, -1, func_80102E60_161180_BobOmbBarrage);

    func_80102E60_161180_BobOmbBarrage(obj);
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_80102E60_161180_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_80102E78_161198_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_80102EC8_1611E8_BobOmbBarrage);

omObjData *func_801033A8_1616C8_BobOmbBarrage(void) {
    omObjData *obj = omAddObj(6, 16, 0, -1, func_801033F4_161714_BobOmbBarrage);

    func_801033F4_161714_BobOmbBarrage(obj);
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_801033F4_161714_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_8010340C_16172C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_8010359C_1618BC_BobOmbBarrage);

Process *func_801035B4_1618D4_BobOmbBarrage() {
    return D_80109310_167630_BobOmbBarrage;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_801035C0_1618E0_BobOmbBarrage);

/* Set pointer to swapchain task's ucode addresses */
void func_801035F8_161918_BobOmbBarrage(s32 *uCodeAdresses) {
    D_80109318_167638_BobOmbBarrage = uCodeAdresses;
}

Process *func_80103604_161924_BobOmbBarrage() {
    return D_80109318_167638_BobOmbBarrage;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_80103610_161930_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/1610C0", func_80103628_161948_BobOmbBarrage);

Process *func_8010364C_16196C_BobOmbBarrage() {
    return D_8010931C_16763C_BobOmbBarrage;
}
