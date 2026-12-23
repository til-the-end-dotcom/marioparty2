#include "common.h"
#include "game/board.h"

void func_80055A38_56638(s32 arg0, s32 arg1);
s16 func_80055A88_56688(s16 arg0, s16 *arg1, s16 arg2);
void func_800559E0_565E0(s16 arg0);
void func_80057DA4_589A4(s32 arg0);
void func_80057730_58330(s32 arg0, s32 arg1);
void func_80057DC0_589C0(s32 arg0);
void func_8005774C_5834C(s32 arg0, s32 arg1);

extern s16 D_800CC590_CD190;
extern s16 D_800CC592_CD192;

void func_800559E0_565E0(s16 arg0) {
    if ((GwSystem.current_player_index == 4) || (D_800CC592_CD192 != 0)) {
        func_80057DA4_589A4(arg0);
        return;
    }
    func_80057730_58330(arg0, GwSystem.current_player_index);
}

void func_80055A38_56638(s32 arg0, s32 arg1) {
    if (GwSystem.current_player_index == 4 || D_800CC592_CD192 != 0) {
        func_80057DC0_589C0((s16)arg0);
    } else {
        func_8005774C_5834C((s16)arg0, arg1);
    }
}

s16 func_80055A88_56688(s16 arg0, s16 *arg1, s16 arg2) {
    s32 result;

    if (arg2 == -1) {
        if (arg0 == arg2) {
            result = func_8008E73C_8F33C(-1, 0, 0, arg1[0], arg1[1], 2);
        } else {
            result = func_8008E73C_8F33C(arg0, 0, 0, arg1[0], arg1[1], 2);
        }
    } else {
        if (arg0 == -1) {
            result = func_8008E73C_8F33C(-1, 0xA0 - arg1[0] / 2, arg2, arg1[0], arg1[1], 0);
        } else {
            result = func_8008E73C_8F33C(arg0, 0xA0 - arg1[0] / 2, arg2, arg1[0], arg1[1], 0);
        }
    }

    if (D_800F851A_F911A == 0) {
        func_80089284_89E84(result, 0x40, 0x40);
    }

    return result;
}

void func_80055BD4_567D4(s32 arg0) {
    s16 sp18[2];
    s16 temp_v0;

    func_8008DACC_8E6CC(1, sp18, arg0);
    temp_v0 = func_8008E73C_8F33C(-1, 0, 0, sp18[0], sp18[1], 2);
    D_800FD80A_FE40A = temp_v0;

    if (D_800F851A_F911A == 0) {
        func_80089284_89E84(temp_v0, 0x40, 0x40);
    }

    func_800890CC_89CCC(temp_v0, arg0, -1, -1);
    func_8008E978_8F578(temp_v0);
}

void func_80055C88_56888(s32 arg0, char *arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s16 sp18[2];
    s16 temp_v0;

    // if arg isn't a pointer, treat as ID and return pointer to message from dynamic memory
    if (arg1 != NULL) {
        func_8008D974_8E574((u32)arg1, 0);
    }
    if (arg2 != NULL) {
        func_8008D974_8E574(arg2, 1);
    }
    if (arg3 != NULL) {
        func_8008D974_8E574(arg3, 2);
    }
    if (arg4 != NULL) {
        func_8008D974_8E574(arg4, 3);
    }
    if (arg5 != NULL) {
        func_8008D974_8E574(arg5, 4);
    }

    func_8008DACC_8E6CC(1, sp18, arg0);
    temp_v0 = func_8008E73C_8F33C(-1, 0, 0, sp18[0], sp18[1], 2);
    D_800FD80A_FE40A = temp_v0;

    if (D_800F851A_F911A == 0) {
        func_80089284_89E84(temp_v0, 0x40, 0x40);
    }
    if (arg1 != NULL) {
        func_80089308_89F08(temp_v0, (u32)arg1, 0);
    }
    if (arg2 != 0) {
        func_80089308_89F08(temp_v0, arg2, 1);
    }
    if (arg3 != 0) {
        func_80089308_89F08(temp_v0, arg3, 2);
    }
    if (arg4 != 0) {
        func_80089308_89F08(temp_v0, arg4, 3);
    }
    if (arg5 != 0) {
        func_80089308_89F08(temp_v0, arg5, 4);
    }
    func_800890CC_89CCC(temp_v0, arg0, -1, -1);
    func_8008E978_8F578(temp_v0);
}

void func_80055E3C_56A3C(s32 arg0) {
    func_80055A38_56638(D_800FD80A_FE40A, arg0);
}

void func_80055E60_56A60(void) {
    func_8008EED8_8FAD8(D_800FD80A_FE40A, 0);
    func_8008CCA8_8D8A8(D_800FD80A_FE40A);
}

void func_80055E90_56A90(s32 arg0) {
    s16 sp18[2];
    s16 temp_v0;

    func_8008DACC_8E6CC(1, sp18, arg0);
    temp_v0 = func_8008E73C_8F33C(-1, 0, 0, sp18[0], sp18[1], 2);
    D_800F9052_F9C52 = temp_v0;

    if (D_800F851A_F911A == 0) {
        func_80089284_89E84(temp_v0, 0x40, 0x40);
    }

    func_800890CC_89CCC(temp_v0, arg0, -1, -1);
    func_8008E978_8F578(temp_v0);
    func_800559E0_565E0(temp_v0);
    func_8008EED8_8FAD8(temp_v0, 0);
    func_8008CCA8_8D8A8(temp_v0);
}

void func_80055F60_56B60(s16 arg0, s32 arg1, s32 arg2) {
    s16 sp10[2];
    s16 temp_v0;

    func_8008DACC_8E6CC(1, sp10, arg1);
    temp_v0 = func_80055A88_56688(arg0, sp10, arg2);
    D_800F9052_F9C52 = temp_v0;
    func_800890CC_89CCC(temp_v0, arg1, -1, -1);
    func_8008E978_8F578(temp_v0);
    func_800559E0_565E0(temp_v0);
    func_8008EED8_8FAD8(temp_v0, 0);
    func_8008CCA8_8D8A8(temp_v0);
}

void func_8005600C_56C0C(s32 arg0, s32 arg1) {
    func_80055F60_56B60(arg0, arg1, -1);
}

void func_80056030_56C30(s16 arg0, s32 arg1) {
    D_800CC592_CD192 = 1;
    func_80055F60_56B60(arg0, arg1, -1);
    D_800CC592_CD192 = 0;
}

void func_80056068_56C68(s16 arg0, s32 arg1, s16 arg2) {
    D_800CC592_CD192 = 1;
    func_80055F60_56B60(arg0, arg1, arg2);
    D_800CC592_CD192 = 0;
}

void func_800560A4_56CA4(s32 arg0, s32 arg1) {
    s16 sp10[2];
    s16 temp_v0;

    func_8008DACC_8E6CC(1, sp10, arg1);
    temp_v0 = func_80055A88_56688(arg0, sp10, -1);
    D_800F9052_F9C52 = temp_v0;
    func_800890CC_89CCC(temp_v0, arg1, -1, -1);
    func_8008E978_8F578(temp_v0);
}

void func_80056124_56D24(void) {
    func_8008E978_8F578(D_800F9052_F9C52);
}

void func_80056144_56D44(void) {
    func_8008EED8_8FAD8(D_800F9052_F9C52, 0);
}

void func_80056168_56D68(void) {
    func_8008CCA8_8D8A8(D_800F9052_F9C52);
}

void func_80056188_56D88(s16 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s16 arg7) {
    char sp10[8];
    s16 temp_v0;

    if (arg2 != 0) {
        func_8008D974_8E574(arg2, 0);
    }
    if (arg3 != 0) {
        func_8008D974_8E574(arg3, 1);
    }
    if (arg4 != 0) {
        func_8008D974_8E574(arg4, 2);
    }
    if (arg5 != 0) {
        func_8008D974_8E574(arg5, 3);
    }
    if (arg6 != 0) {
        func_8008D974_8E574(arg6, 4);
    }
    func_8008DACC_8E6CC(1, sp10, arg1);
    temp_v0 = func_80055A88_56688(arg0, sp10, arg7);
    D_800F9052_F9C52 = temp_v0;
    if (arg2 != 0) {
        func_80089308_89F08(temp_v0, arg2, 0);
    }
    if (arg3 != 0) {
        func_80089308_89F08(temp_v0, arg3, 1);
    }
    if (arg4 != 0) {
        func_80089308_89F08(temp_v0, arg4, 2);
    }
    if (arg5 != 0) {
        func_80089308_89F08(temp_v0, arg5, 3);
    }
    if (arg6 != 0) {
        func_80089308_89F08(temp_v0, arg6, 4);
    }
    if (D_800CC590_CD190 != 0) {
        func_8008BB18_8C718(temp_v0, D_800CC590_CD190);
    }
    func_800890CC_89CCC(temp_v0, arg1, -1, -1);
    
    if (arg0 == -1) {
        func_8008E978_8F578(temp_v0);
    } else {
        func_8008E978_8F578(temp_v0);
    }
    
    func_80055A38_56638(temp_v0, GwSystem.current_player_index);
}

void func_80056368_56F68(s16 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    func_80056188_56D88(arg0, arg1, arg2, arg3, arg4, arg5, arg6, -1);
}

void func_800563A8_56FA8(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    D_800CC592_CD192 = 1;
    func_80056188_56D88(arg0, arg1, arg2, arg3, arg4, arg5, arg6, -1);
    D_800CC592_CD192 = 0;
}

void func_800563FC_56FFC(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, s16 arg7) {
    D_800CC592_CD192 = 1;
    func_80056188_56D88(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    D_800CC592_CD192 = 0;
}

void func_80056458_57058(void) {
    D_800F920C_F9E0C[D_800F9052_F9C52].unk20 = 1;
    HuPrcVSleep();
    func_80055A38_56638(D_800F9052_F9C52, GwSystem.current_player_index);
}

void func_800564B4_570B4(void) {
    D_800CC592_CD192 = 1;
    D_800F920C_F9E0C[D_800F9052_F9C52].unk20 = 1;
    HuPrcVSleep();
    func_80055A38_56638(D_800F9052_F9C52, GwSystem.current_player_index);
    D_800CC592_CD192 = 0;
}

void func_80056524_57124(s32 arg0) {
    D_800CC590_CD190 = arg0;
}

void func_80056530_57130(void) {
    D_800CC590_CD190 = 0;
    D_800CC592_CD192 = 0;
}
