#include "common.h"
#include "types.h"

extern u8 D_80106EB0_1B9000_SpeedHockey;
extern s16 D_80106EC2_1B9012_SpeedHockey;

s32 func_80106548_1B8698_SpeedHockey(void);
s16 func_8010658C_1B86DC_SpeedHockey(void);
void func_80105934_1B7A84_SpeedHockey(void);
void func_801057B0_1B7900_SpeedHockey(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_801057B0_1B7900_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_801057CC_1B791C_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_801058A4_1B79F4_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80105934_1B7A84_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_801059C4_1B7B14_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80105A18_1B7B68_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80105B00_1B7C50_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80105B6C_1B7CBC_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80105C28_1B7D78_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80105ED4_1B8024_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80105F90_1B80E0_SpeedHockey);

void func_80106044_1B8194_SpeedHockey(void) {
    if (D_80106EB0_1B9000_SpeedHockey != 2) {
        func_80105934_1B7A84_SpeedHockey();
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80106074_1B81C4_SpeedHockey);

void func_801060C0_1B8210_SpeedHockey(void) {
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_801057B0_1B7900_SpeedHockey();
    func_80020D20_21920(30);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_801060F8_1B8248_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_801062EC_1B843C_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_801064A0_1B85F0_SpeedHockey);

void func_8010650C_1B865C_SpeedHockey(s32 port, s8 stickX, s8 stickY, u16 arg3, u16 arg4) {
    D_800F870C_F930C[port] = stickX;
    D_800FDC94_FE894[port] = stickY;
    D_800F9D24_FA924[port] = arg4;
    D_8010163C_10223C[port] = arg3;
}

s32 func_80106548_1B8698_SpeedHockey(void) {
    return D_80106EB0_1B9000_SpeedHockey;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80106554_1B86A4_SpeedHockey);

void func_80106580_1B86D0_SpeedHockey(s16 arg0) {
    D_80106EC2_1B9012_SpeedHockey = arg0;
}

s16 func_8010658C_1B86DC_SpeedHockey(void) {
    return D_80106EC2_1B9012_SpeedHockey;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B7900", func_80106598_1B86E8_SpeedHockey);
