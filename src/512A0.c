#include "common.h"
#include "game/board.h"
#include "types.h"

extern omObjData *D_800CC1F4_CCDF4;
extern s16 D_800DF9A0_E05A0;

INCLUDE_ASM("asm/nonmatchings/512A0", func_800506A0_512A0);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D38_D3938);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D4C_D394C);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D5C_D395C);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D6C_D396C);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D84_D3984);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D98_D3998);

INCLUDE_ASM("asm/nonmatchings/512A0", func_8005070C_5130C);

void func_80050860_51460(void) {
    if (D_800CC1F0_CCDF0 != NULL) {
        func_8004430C_44F0C(D_800CC1F0_CCDF0);
        D_800CC1F0_CCDF0 = NULL;
    }
    if (D_800CC1F4_CCDF4 != NULL) {
        omDelObj(D_800CC1F4_CCDF4);
        D_800CC1F4_CCDF4 = NULL;
    }
}

void func_800508B4_514B4(void) {
    D_800CC1F0_CCDF0 = NULL;
    D_800CC1F4_CCDF4 = NULL;
}

void func_800508C8_514C8(void) {
    func_80050860_51460();
}

void func_800508E4_514E4(s16 arg0, s32 arg1) {
    func_80044494_45094(D_800CC1F0_CCDF0, arg0, arg1);
}

void func_80050910_51510(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    func_80044530_45130(D_800CC1F0_CCDF0, arg0, arg1, arg2, arg3);
}

INCLUDE_ASM("asm/nonmatchings/512A0", func_80050950_51550);

void func_800509C4_515C4(s16 arg0) {
    D_800DF9A0_E05A0 = arg0;
}

void func_800509D0_515D0(void) {
    if (D_800CC1F0_CCDF0 != NULL) {
        func_800442DC_44EDC(D_800CC1F0_CCDF0);
    }
}

void func_800509FC_515FC(void) {
    if (D_800CC1F0_CCDF0 != NULL) {
        func_80044258_44E58(D_800CC1F0_CCDF0);
    }
}
