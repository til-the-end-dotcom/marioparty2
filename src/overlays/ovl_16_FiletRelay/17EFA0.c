#include "common.h"
#include "types.h"

extern u8 D_801096A0_181450_FiletRelay;
extern s16 D_801096B4_181464_FiletRelay;
extern omObjData *D_801096D8_181488_FiletRelay;

s32 func_80108990_180740_FiletRelay(void);
s16 func_801089D4_180784_FiletRelay(void);
s16 func_80108C20_1809D0_FiletRelay(s32 arg0);
void func_80108BCC_18097C_FiletRelay(void);
void func_8010729C_17F04C_FiletRelay(void);
void func_80107438_17F1E8_FiletRelay(s32);
void func_801071F0_17EFA0_FiletRelay(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_801071F0_17EFA0_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_8010720C_17EFBC_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_8010729C_17F04C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_8010732C_17F0DC_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80107380_17F130_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80107438_17F1E8_FiletRelay);

void func_801074A0_17F250_FiletRelay(void) {
    func_80108BCC_18097C_FiletRelay();
    omDelObj(D_801096D8_181488_FiletRelay);
    func_80023124_23D24();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_801074D0_17F280_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_801075BC_17F36C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80107618_17F3C8_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_801076EC_17F49C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80107A3C_17F7EC_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80107AF8_17F8A8_FiletRelay);

void func_80107BAC_17F95C_FiletRelay(void) {
    if (D_801096A0_181450_FiletRelay != 2) {
        func_8010729C_17F04C_FiletRelay();
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80107BDC_17F98C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80107C44_17F9F4_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80107C4C_17F9FC_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80107EBC_17FC6C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_801080E0_17FE90_FiletRelay);

void func_8010812C_17FEDC_FiletRelay(void) {
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_801071F0_17EFA0_FiletRelay();
    func_80107438_17F1E8_FiletRelay(30);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80108164_17FF14_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80108458_180208_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_8010860C_1803BC_FiletRelay);

void func_80108678_180428_FiletRelay(s32 port, s8 stickX, s8 stickY, u16 arg3, u16 arg4) {
    D_800F870C_F930C[port] = stickX;
    D_800FDC94_FE894[port] = stickY;
    D_800F9D24_FA924[port] = arg4;
    D_8010163C_10223C[port] = arg3;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_801086B4_180464_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80108714_1804C4_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80108770_180520_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_801088A4_180654_FiletRelay);

s32 func_80108990_180740_FiletRelay(void) {
    return D_801096A0_181450_FiletRelay;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_8010899C_18074C_FiletRelay);

void func_801089C8_180778_FiletRelay(s16 arg0) {
    D_801096B4_181464_FiletRelay = arg0;
}

s16 func_801089D4_180784_FiletRelay(void) {
    return D_801096B4_181464_FiletRelay;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_801089E0_180790_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80108A1C_1807CC_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80108B6C_18091C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17EFA0", func_80108BCC_18097C_FiletRelay);

s16 func_80108C20_1809D0_FiletRelay(s32 arg0) {
    void *temp_v0;
    s16 temp_s0;

    temp_v0 = DataReadTemp(arg0);
    temp_s0 = func_8003DF08_3EB08(temp_v0);
    DataCloseTemp(temp_v0);
    return temp_s0;
}
