#include "common.h"
#include "types.h"

void func_800A2D30_A3930(f32 mf[4][4], LookAt *l, Hilite *h,
                     f32 xEye, f32 yEye, f32 zEye,
                     f32 xAt, f32 yAt, f32 zAt,
                     f32 xUp, f32 yUp, f32 zUp,
                     f32 xl1, f32 yl1, f32 zl1, /* light 1 direction */
                     f32 xl2, f32 yl2, f32 zl2, /* light 2 direction */
                     int twidth, int theight);

INCLUDE_ASM("asm/nonmatchings/A3930", func_800A2D30_A3930);

void func_800A36B4_A42B4(Mtx *m, LookAt *l, Hilite *h,
                    f32 xEye, f32 yEye, f32 zEye,
                    f32 xAt, f32 yAt, f32 zAt,
                    f32 xUp, f32 yUp, f32 zUp,
                    f32 xl1, f32 yl1, f32 zl1, /* light 1 direction */
                    f32 xl2, f32 yl2, f32 zl2, /* light 2 direction */
                    int twidth, int theight) { /* highlight txtr size*/
    f32 mf[4][4];

    func_800A2D30_A3930(mf, l, h, xEye, yEye, zEye, xAt, yAt, zAt,
                    xUp, yUp, zUp, xl1, yl1, zl1, xl2, yl2, zl2,
                    twidth, theight);

    func_800A4010_A4C10(mf, m);
}
