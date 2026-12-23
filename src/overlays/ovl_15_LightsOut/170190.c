#include "common.h"
#include "engine/graphics.h"
#include "types.h"

void func_8010B1C8_178B58_LightsOut(void);
f32 func_80103DFC_17178C_LightsOut(f32 x, f32 z);
s32 func_80105AF8_173488_LightsOut(void);
void func_8010ADA4_178734_LightsOut(void);
void func_8010ADC8_178758_LightsOut(omObjData *obj);

void func_80102800_170190_LightsOut(void) {
    func_8010B1C8_178B58_LightsOut();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010281C_1701AC_LightsOut);

void func_80102B50_1704E0_LightsOut(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102B58_1704E8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102BDC_17056C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102C18_1705A8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102CC4_170654_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102CF0_170680_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102EB8_170848_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102F00_170890_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80102F9C_17092C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103114_170AA4_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010335C_170CEC_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103620_170FB0_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103648_170FD8_LightsOut);

void func_80103670_171000_LightsOut(void) {
}

f32 func_80103678_171008_LightsOut(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801037C8_171158_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103968_1712F8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103CA8_171638_LightsOut);

f32 func_80103DFC_17178C_LightsOut(f32 x, f32 z) {
    f32 angle = func_800B75A8_B81A8(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80103E74_171804_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80104228_171BB8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801045DC_171F6C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80104990_172320_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80104D48_1726D8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80104EEC_17287C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801050E8_172A78_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105340_172CD0_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105438_172DC8_LightsOut);

s32 func_80105AF8_173488_LightsOut(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105B00_173490_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105B78_173508_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105BF0_173580_LightsOut);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", D_8010CAF8_17A488_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80105C14_1735A4_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801062A8_173C38_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801063E8_173D78_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80106BCC_17455C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801073B0_174D40_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80107BB4_175544_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801083A4_175D34_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80108530_175EC0_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010875C_1760EC_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801094B8_176E48_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_801099F0_177380_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80109B28_1774B8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80109C30_1775C0_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_80109F58_1778E8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A090_177A20_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A0CC_177A5C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A4C0_177E50_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A5D0_177F60_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A680_178010_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A6C4_178054_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010A980_178310_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010AAAC_17843C_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010ACD0_178660_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010AD1C_1786AC_LightsOut);

void func_8010ADA4_178734_LightsOut(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_8010ADC8_178758_LightsOut(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_8010ADA4_178734_LightsOut;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010AE00_178790_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010AE58_1787E8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010B04C_1789DC_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010B0CC_178A5C_LightsOut);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", D_8010CB90_17A520_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010B1C8_178B58_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010B3B8_178D48_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010B648_178FD8_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010BDE8_179778_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010BEA4_179834_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010C070_179A00_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010C0B0_179A40_LightsOut);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_15_LightsOut/170190", func_8010C1C8_179B58_LightsOut);
