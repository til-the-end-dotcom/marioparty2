#include "common.h"
#include "types.h"

extern u8 func_80102CD8_17AA88_FiletRelay[];
extern u8 func_80102CEC_17AA9C_FiletRelay[];
extern u8 D_80109678_181428_FiletRelay[];

s32 func_80102CFC_17AAAC_FiletRelay(u8 *sourceData, u8 *encodingScheme);
void func_8002F290_2FE90(void *, s32);
void func_80029708_2A308(s32);
void func_80103A30_17B7E0_FiletRelay(void);
void func_80103CF0_17BAA0_FiletRelay(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80102850_17A600_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_801028F4_17A6A4_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80102AD4_17A884_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80102CD8_17AA88_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80102CEC_17AA9C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80102CFC_17AAAC_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80102EB4_17AC64_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80102FC0_17AD70_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_8010307C_17AE2C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_8010309C_17AE4C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_8010317C_17AF2C_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_801033D8_17B188_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_8010354C_17B2FC_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_801036E8_17B498_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80103A30_17B7E0_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80103CF0_17BAA0_FiletRelay);

void func_80103DF0_17BBA0_FiletRelay(void) {
    func_8002D4D0_2E0D0(40);
    func_8002F290_2FE90(D_80109678_181428_FiletRelay, 192);
    func_80103A30_17B7E0_FiletRelay();
    func_80103CF0_17BAA0_FiletRelay();
    func_8002CA48_2D648(84, 96, 128);
    func_80029708_2A308(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80103E44_17BBF4_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80103EE0_17BC90_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80103FF8_17BDA8_FiletRelay);

s32 func_80104034_17BDE4_FiletRelay(u8 *sourceData) {
    return func_80102CFC_17AAAC_FiletRelay(sourceData, func_80102CD8_17AA88_FiletRelay);
}

s32 func_80104054_17BE04_FiletRelay(u8 *sourceData) {
    return func_80102CFC_17AAAC_FiletRelay(sourceData, func_80102CEC_17AA9C_FiletRelay);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_80104074_17BE24_FiletRelay);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17A600", func_801042D0_17C080_FiletRelay);
