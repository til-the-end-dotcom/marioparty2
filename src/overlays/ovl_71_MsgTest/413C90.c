#include "common.h"
#include "types.h"

extern u16 D_80103670_414B00_MsgTest;

extern void func_8010340C_41489C_MsgTest(omObjData *data);
extern void func_80103468_4148F8_MsgTest(omObjData *data);
extern u16 D_800CD410_CE010;
extern void func_8007C898_7D498(s16);
extern s16 D_800CD436_CE036;
extern void func_801029C4_413E54_MsgTest(void);
extern void func_80103548_4149D8_MsgTest(void);

void func_80103494_414924_MsgTest(void);

void func_80102800_413C90_MsgTest() {
    omObjData *temp_v0;

    func_80020070_20C70(1);
    func_8002D4D0_2E0D0(1);
    func_80020D20_21920(0x19);
    omInitObjMan(0x33, 10);
    func_80088640_89240();
    temp_v0 = omAddObj(0x7FDA, 0, 0, -1, func_80079E60_7AA60);
    D_8010274C_10334C.y = 100.0f;
    D_800FA610_FB210 = 600.0f;
    D_800FD474_FE074.x = -30.0f;
    omSetStatBit(temp_v0, 0xA0);
    if (D_800CD410_CE010 != 0) {
        D_800CD410_CE010 = 0;
        func_8007C898_7D498(D_800CD436_CE036);
        D_800CD436_CE036 = -1;
    }
    omAddObj(0x2710, 0, 0, -1, func_8010340C_41489C_MsgTest);
    func_80026D28_27928(3);
    func_80026DAC_279AC(0, 0x78, 0x78, 0x78);
    func_80026DAC_279AC(1, 0x40, 0x40, 0x60);
    func_80026E00_27A00(1, -100.0f, 100.0f, 100.0f);
    func_80026DAC_279AC(2, 0, 0, 0);
    func_80026DAC_279AC(3, 0, 0, 0);
    omAddPrcObj(func_801029C4_413E54_MsgTest, 0x3F00, 0x800, 0);
    omAddPrcObj(func_80103548_4149D8_MsgTest, 0x3F00, 0x800, 0);
    omAddPrcObj(func_80103494_414924_MsgTest, 0x3F00, 0x800, 0);
    InitFadeIn(0, 0);
    func_80029708_2A308(1);
    func_8002CA48_2D648(0xFF, 0xFF, 0xFF);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103B90_415020_MsgTest);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", func_801029C4_413E54_MsgTest);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", func_80102B68_413FF8_MsgTest);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", func_80102D58_4141E8_MsgTest);

void func_8010340C_41489C_MsgTest(omObjData *arg0) {
    if ((D_80103670_414B00_MsgTest != 0) || (D_801011FC_101DFC != 0)) {
        InitFadeOut(0, 8);
        arg0->func = &func_80103468_4148F8_MsgTest;
        func_800794A8_7A0A8(0x3C);
    }
}

void func_80103468_4148F8_MsgTest(omObjData *arg0) {
    if (func_8008F618_90218() == 0) {
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", func_80103494_414924_MsgTest);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", func_80103548_4149D8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D18_4151A8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D1C_4151AC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D2C_4151BC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D34_4151C4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D40_4151D0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D4C_4151DC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D58_4151E8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D64_4151F4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D74_415204_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D84_415214_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D90_415220_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DA0_415230_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DAC_41523C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DB8_415248_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DC4_415254_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DD4_415264_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DE8_415278_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DF4_415284_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E00_415290_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E10_4152A0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E1C_4152AC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E2C_4152BC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E38_4152C8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E44_4152D4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E50_4152E0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E5C_4152EC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E68_4152F8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E74_415304_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E80_415310_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E8C_41531C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E98_415328_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EA8_415338_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EB8_415348_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EC4_415354_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103ED0_415360_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EDC_41536C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EEC_41537C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EF8_415388_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F04_415394_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F14_4153A4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F20_4153B0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F34_4153C4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F44_4153D4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F54_4153E4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F60_4153F0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F6C_4153FC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F7C_41540C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F90_415420_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FA0_415430_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FAC_41543C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FBC_41544C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FCC_41545C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FD8_415468_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FE4_415474_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FF4_415484_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104000_415490_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104010_4154A0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010401C_4154AC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010402C_4154BC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010403C_4154CC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010404C_4154DC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104058_4154E8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104068_4154F8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104074_415504_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104084_415514_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104090_415520_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040A4_415534_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040B4_415544_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040C4_415554_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040D4_415564_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040E4_415574_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040F4_415584_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104104_415594_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104114_4155A4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104120_4155B0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010412C_4155BC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104140_4155D0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104150_4155E0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104160_4155F0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104170_415600_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010417C_41560C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010418C_41561C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010419C_41562C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041AC_41563C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041BC_41564C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041CC_41565C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041D8_415668_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041E8_415678_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041F8_415688_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104204_415694_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104210_4156A0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104220_4156B0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104230_4156C0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104238_4156C8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104248_4156D8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104254_4156E4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104264_4156F4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104270_415700_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010427C_41570C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010428C_41571C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010429C_41572C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042AC_41573C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042BC_41574C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042C8_415758_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042D8_415768_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042E8_415778_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042F4_415784_MsgTest);
