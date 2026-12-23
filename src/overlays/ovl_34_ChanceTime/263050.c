#include "common.h"
#include "types.h"

typedef struct UnkSeqPlayParams {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} UnkSeqPlayParams;

s32 func_8010BF7C_26307C_ChanceTime(s32 arg0);
s32 func_8010C44C_26354C_ChanceTime(s32, UnkSeqPlayParams *);
s32 func_8010BF98_263098_ChanceTime(s32 arg0);
s32 func_8010CCF4_263DF4_ChanceTime(s32, UnkSeqPlayParams *);
void func_8010BFB4_2630B4_ChanceTime(s32 arg0);
void func_8010BFD0_2630D0_ChanceTime(s32 arg0);
void func_8010BFEC_2630EC_ChanceTime(s32 arg0);
void func_8010C008_263108_ChanceTime(s32 arg0);
void func_8010C080_263180_ChanceTime(s32 arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", func_8010BF50_263050_ChanceTime);

s32 func_8010BF7C_26307C_ChanceTime(s32 arg0) {
    return func_8010C44C_26354C_ChanceTime(arg0, 0);
}

s32 func_8010BF98_263098_ChanceTime(s32 arg0) {
    return func_8010CCF4_263DF4_ChanceTime(arg0, 0);
}

void func_8010BFB4_2630B4_ChanceTime(s32 arg0) {
    func_8010CCF4_263DF4_ChanceTime(arg0, 1);
}

void func_8010BFD0_2630D0_ChanceTime(s32 arg0) {
    func_8010C44C_26354C_ChanceTime(arg0, 1);
}

void func_8010BFEC_2630EC_ChanceTime(s32 arg0) {
    func_8010CCF4_263DF4_ChanceTime(arg0, 2);
}

void func_8010C008_263108_ChanceTime(s32 arg0) {
    func_8010C44C_26354C_ChanceTime(arg0, 2);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", func_8010C024_263124_ChanceTime);

void func_8010C080_263180_ChanceTime(s32 arg0) {
    func_8010C44C_26354C_ChanceTime(arg0, 3);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", func_8010C09C_26319C_ChanceTime);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", func_8010C268_263368_ChanceTime);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", func_8010C44C_26354C_ChanceTime);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", func_8010CCF4_263DF4_ChanceTime);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", func_8010DFF8_2650F8_ChanceTime);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", func_8010E0D4_2651D4_ChanceTime);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", func_8010E214_265314_ChanceTime);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", D_80110680_267780_ChanceTime);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", D_8011068C_26778C_ChanceTime);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", D_80110698_267798_ChanceTime);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_34_ChanceTime/263050", D_801106A4_2677A4_ChanceTime);
