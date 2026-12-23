#include "common.h"
#include "types.h"

extern void *D_8010A8CC_24E1DC_ShyGuySays;

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", D_8010A200_24DB10_ShyGuySays);

f32 func_801038B8_2471C8_ShyGuySays(f32 x, f32 z);
s32 func_80106258_249B68_ShyGuySays(s32 arg0);
extern s32 D_80109DC4_24D6D4_ShyGuySays;
void func_80102BE4_2464F4_ShyGuySays(void);
extern s16 D_80109DC6_24D6D6_ShyGuySays[];

void func_8010369C_246FAC_ShyGuySays(void);
void func_80106250_249B60_ShyGuySays(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80102800_246110_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80102A04_246314_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80102AFC_24640C_ShyGuySays);

void func_80102BE4_2464F4_ShyGuySays(void) {
    func_8010369C_246FAC_ShyGuySays();
    func_80106250_249B60_ShyGuySays();
    func_80079464_7A064();
    omOvlReturnEx(1);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", D_8010A20C_24DB1C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80102C18_246528_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80102F7C_24688C_ShyGuySays);

void func_80103104_246A14_ShyGuySays(omObjData *obj) {
    if (D_80109DC4_24D6D4_ShyGuySays != 0) {
        if (D_80109DC4_24D6D4_ShyGuySays == 1) {
            obj->func = (void (*)(omObjData *))func_80102BE4_2464F4_ShyGuySays;
        }
        D_80109DC4_24D6D4_ShyGuySays--;
        return;
    }
    if (D_801011FC_101DFC == 1 && func_8008F618_90218() == 0) {
        D_80109DC4_24D6D4_ShyGuySays = 20;
        InitFadeOut(0, D_80109DC6_24D6D6_ShyGuySays[0]);
        func_800794A8_7A0A8(D_80109DC6_24D6D6_ShyGuySays[0]);
        func_80079614_7A214(D_80109DC6_24D6D6_ShyGuySays[0]);
    }
}

void func_801031AC_246ABC_ShyGuySays(void) {
    D_800FD474_FE074.x = -14.5f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_8010274C_10334C.x = 0.0f;
    D_8010274C_10334C.y = 241.2f;
    D_8010274C_10334C.z = 0.2f;
    D_800FA610_FB210 = 1069.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103218_246B28_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801033E0_246CF0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103448_246D58_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801034C0_246DD0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010361C_246F2C_ShyGuySays);

void func_8010369C_246FAC_ShyGuySays(void) {
    HuMemMemoryFreePerm(D_8010A8CC_24E1DC_ShyGuySays);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801036BC_246FCC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010372C_24703C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103750_247060_ShyGuySays);

f32 func_801038B8_2471C8_ShyGuySays(f32 x, f32 z) {
    f32 angle = func_800B75A8_B81A8(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103930_247240_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103A3C_24734C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103AB4_2473C4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103B28_247438_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103BC0_2474D0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103C2C_24753C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103CC4_2475D4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103EB0_2477C0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103FC0_2478D0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801040CC_2479DC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80104564_247E74_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80104990_2482A0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80104D00_248610_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80104FF4_248904_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105154_248A64_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105278_248B88_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105348_248C58_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801053C8_248CD8_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801054AC_248DBC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801055D0_248EE0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010568C_248F9C_ShyGuySays);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", D_8010A378_24DC88_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105740_249050_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105844_249154_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105908_249218_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105974_249284_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105A2C_24933C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105B10_249420_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105B70_249480_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105E50_249760_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80106130_249A40_ShyGuySays);

void func_80106250_249B60_ShyGuySays(void) {
}

s32 func_80106258_249B68_ShyGuySays(s32 arg0) {
    s16 temp_s1;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s1 = SprAnimRead(temp_v0);
    DataClose(temp_v0);
    return temp_s1 & 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010629C_249BAC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801063B4_249CC4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801064B0_249DC0_ShyGuySays);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", D_8010A3C8_24DCD8_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80106690_249FA0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80106A94_24A3A4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010794C_24B25C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801081B8_24BAC8_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108310_24BC20_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108340_24BC50_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801083B4_24BCC4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108430_24BD40_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108828_24C138_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801088EC_24C1FC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801089A8_24C2B8_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108A78_24C388_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108DCC_24C6DC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108FD4_24C8E4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80109170_24CA80_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010924C_24CB5C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80109280_24CB90_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801092C8_24CBD8_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801099BC_24D2CC_ShyGuySays);
