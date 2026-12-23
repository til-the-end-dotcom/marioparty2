#include "common.h"

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/113C80", func_80102800_113C80_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/113C80", func_8010291C_113D9C_LavaTileIsle);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/113C80", func_801029A8_113E28_LavaTileIsle);

void func_80102AB0_113F30_LavaTileIsle(void) {
    s32 camIndex;

    D_8010274C_10334C.x = 0.0f;
    D_8010274C_10334C.y = 150.0f;
    D_8010274C_10334C.z = 250.0f;
    D_800FD474_FE074.x = -45.0f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_800FA610_FB210 = 1600.0f;
    func_80018E30_19A30(1);
    camIndex = func_80018E78_19A78();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(camIndex, 30.0f, 80.0f, 8000.0f);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_08_LavaTileIsle/113C80", func_80102BD0_114050_LavaTileIsle);
