#include "common.h"

void func_80107240_22DD10_HoneycombHavoc(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    func_80018E30_19A30(1);
    func_80018E78_19A78();
    D_800FA610_FB210 = zoom;
    D_800FD474_FE074.x = rotX;
    D_800FD474_FE074.y = rotY;
    D_800FD474_FE074.z = rotZ;
    D_8010274C_10334C.x = x;
    D_8010274C_10334C.y = y;
    D_8010274C_10334C.z = z;
    D_800C9B80_CA780->fov = fov;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2D_HoneycombHavoc/22DD10", func_801072F8_22DDC8_HoneycombHavoc);

void func_80107330_22DE00_HoneycombHavoc(void) {
    omOvlReturnEx(1);
}
