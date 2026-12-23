#include "common.h"
#include "types.h"

typedef struct UnkSeqPlayParams {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} UnkSeqPlayParams;

s32 func_80104AD8_1EAC88_ToadInTheBox(s32 arg0);
s32 func_80104B48_1EACF8_ToadInTheBox(s32, UnkSeqPlayParams *);
void func_80104AF4_1EACA4_ToadInTheBox(s32 arg0);
void func_80104B10_1EACC0_ToadInTheBox(s32 arg0);
void func_80104B2C_1EACDC_ToadInTheBox(s32 arg0);
s32 func_80104CF4_1EAEA4_ToadInTheBox(s32 arg0);
s32 func_80104D64_1EAF14_ToadInTheBox(s32, UnkSeqPlayParams *);
void func_80104D10_1EAEC0_ToadInTheBox(s32 arg0);
void func_80104D2C_1EAEDC_ToadInTheBox(s32 arg0);
void func_80104D48_1EAEF8_ToadInTheBox(s32 arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80102800_1E89B0_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010AB90_1F0D40_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010ABA0_1F0D50_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010ABB0_1F0D60_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80102DCC_1E8F7C_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010ABF0_1F0DA0_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010AC00_1F0DB0_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_8010377C_1E992C_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_801049AC_1EAB5C_ToadInTheBox);

s32 func_80104AD8_1EAC88_ToadInTheBox(s32 arg0) {
    return func_80104B48_1EACF8_ToadInTheBox(arg0, 0);
}

void func_80104AF4_1EACA4_ToadInTheBox(s32 arg0) {
    func_80104B48_1EACF8_ToadInTheBox(arg0, 1);
}

void func_80104B10_1EACC0_ToadInTheBox(s32 arg0) {
    func_80104B48_1EACF8_ToadInTheBox(arg0, 2);
}

void func_80104B2C_1EACDC_ToadInTheBox(s32 arg0) {
    func_80104B48_1EACF8_ToadInTheBox(arg0, 3);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80104B48_1EACF8_ToadInTheBox);

s32 func_80104CF4_1EAEA4_ToadInTheBox(s32 arg0) {
    return func_80104D64_1EAF14_ToadInTheBox(arg0, 0);
}

void func_80104D10_1EAEC0_ToadInTheBox(s32 arg0) {
    func_80104D64_1EAF14_ToadInTheBox(arg0, 1);
}

void func_80104D2C_1EAEDC_ToadInTheBox(s32 arg0) {
    func_80104D64_1EAF14_ToadInTheBox(arg0, 2);
}

void func_80104D48_1EAEF8_ToadInTheBox(s32 arg0) {
    func_80104D64_1EAF14_ToadInTheBox(arg0, 3);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80104D64_1EAF14_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80104EFC_1EB0AC_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80104F90_1EB140_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80105288_1EB438_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_8010559C_1EB74C_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80105638_1EB7E8_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_801056D4_1EB884_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80105770_1EB920_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010AD10_1F0EC0_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010AD20_1F0ED0_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010AD30_1F0EE0_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80105834_1EB9E4_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010AD40_1F0EF0_ToadInTheBox);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", D_8010AD58_1F0F08_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80105950_1EBB00_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_801094FC_1EF6AC_ToadInTheBox);

void func_80109524_1EF6D4_ToadInTheBox(omObjData *obj, s16 value) {
    HmfModel *model = &D_800FC834_FD434[obj->model[0]];

    model->hmf->unk98->unk08 = value;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80109568_1EF718_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_80109798_1EF948_ToadInTheBox);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_24_ToadInTheBox/1E89B0", func_801097C4_1EF974_ToadInTheBox);
