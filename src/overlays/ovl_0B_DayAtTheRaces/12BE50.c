#include "common.h"
#include "types.h"

extern Process *D_8010AEC0_12E6A0_DayAtTheRaces;
extern u8 D_8010AE70_12E650_DayAtTheRaces;
extern s16 D_8010AE7C_12E65C_DayAtTheRaces[];
extern omObjData *D_8010AEBC_12E69C_DayAtTheRaces;

Process* func_80109B20_12D300_DayAtTheRaces();
s32 func_80109DA0_12D580_DayAtTheRaces(void);
s16 func_8010A018_12D7F8_DayAtTheRaces(s32 arg0);
void func_80109FC4_12D7A4_DayAtTheRaces(void);
void func_8010909C_12C87C_DayAtTheRaces(s32);
void func_80108670_12BE50_DayAtTheRaces(void);
extern u16 D_8010AE78_12E658_DayAtTheRaces;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80108670_12BE50_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_8010868C_12BE6C_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_8010873C_12BF1C_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_801087E0_12BFC0_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80108870_12C050_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80108900_12C0E0_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80108954_12C134_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_801089BC_12C19C_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80108AF4_12C2D4_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80108BB0_12C390_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80108E20_12C600_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80108FE4_12C7C4_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_8010909C_12C87C_DayAtTheRaces);

void func_80109104_12C8E4_DayAtTheRaces(void) {
    func_80109FC4_12D7A4_DayAtTheRaces();
    omDelObj(D_8010AEBC_12E69C_DayAtTheRaces);
    func_80023124_23D24();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109134_12C914_DayAtTheRaces);

void func_80109240_12CA20_DayAtTheRaces(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109248_12CA28_DayAtTheRaces);

void func_801092E4_12CAC4_DayAtTheRaces(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_801092EC_12CACC_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_801093E8_12CBC8_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_801094AC_12CC8C_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109570_12CD50_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_801095A4_12CD84_DayAtTheRaces);

void func_801095F0_12CDD0_DayAtTheRaces(void) {
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80108670_12BE50_DayAtTheRaces();
    func_8010909C_12C87C_DayAtTheRaces(30);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109628_12CE08_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_801098DC_12D0BC_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109A90_12D270_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109AFC_12D2DC_DayAtTheRaces);

Process *func_80109B20_12D300_DayAtTheRaces() {
    return D_8010AEC0_12E6A0_DayAtTheRaces;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109B2C_12D30C_DayAtTheRaces);

void func_80109BA4_12D384_DayAtTheRaces(s32 port, s8 stickX, s8 stickY, u16 arg3, u16 arg4) {
    D_800F870C_F930C[port] = stickX;
    D_800FDC94_FE894[port] = stickY;
    D_800F9D24_FA924[port] = arg4;
    D_8010163C_10223C[port] = arg3;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109BE0_12D3C0_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109BFC_12D3DC_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109C5C_12D43C_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109C98_12D478_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109D40_12D520_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109D7C_12D55C_DayAtTheRaces);

s32 func_80109DA0_12D580_DayAtTheRaces(void) {
    return D_8010AE70_12E650_DayAtTheRaces;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109DAC_12D58C_DayAtTheRaces);

u16 func_80109DD8_12D5B8_DayAtTheRaces(void) {
    return D_8010AE78_12E658_DayAtTheRaces;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109DE4_12D5C4_DayAtTheRaces);

void func_80109DFC_12D5DC_DayAtTheRaces(s16 arg0, s16 arg1) {
    D_8010AE7C_12E65C_DayAtTheRaces[arg0] = arg1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109E14_12D5F4_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109F64_12D744_DayAtTheRaces);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0B_DayAtTheRaces/12BE50", func_80109FC4_12D7A4_DayAtTheRaces);

s16 func_8010A018_12D7F8_DayAtTheRaces(s32 arg0) {
    void *temp_v0;
    s16 temp_s0;

    temp_v0 = DataReadTemp(arg0);
    temp_s0 = func_8003DF08_3EB08(temp_v0);
    DataCloseTemp(temp_v0);
    return temp_s0;
}
