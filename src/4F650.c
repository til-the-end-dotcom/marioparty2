#include "common.h"

typedef struct UnkSize10 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 curPlayerNo;
    /* 0x08 */ char unk_08[0x08];
} UnkSize10;

typedef struct TelopData {
    s32 unk_00;
    s32 playerNo;
    char unk_08[8];
} TelopData;

void func_8004FE88_50A88(void);
void func_8004F5E8_501E8(void);
void func_8004F7F0_503F0(s32 arg0);
void func_80050144_50D44(void);
void func_8004EE40_4FA40(omObjData *obj);

extern s16 D_800DF7C4_E03C4;
extern u8 D_800DF7C6_E03C6;
extern s16 D_800DF7C8_E03C8;
extern s16 D_800DF7CA_E03CA[];
extern omObjData* D_800DF7D0_E03D0;
extern omObjData* D_800DF7D4_E03D4;
extern GAMEMES D_800DF750_E0350;
extern u8 D_800DF7D8_E03D8;
extern s32 D_800DF944_E0544;
extern s16 D_800DF948_E0548;
extern s16 D_800DF94A_E054A;
extern s16 D_800DF94C_E054C[5];
extern s16 D_800DF956_E0556;

void func_8004EA50_4F650(void) {
    D_800DF7C4_E03C4 = -1;
    D_800DF7C6_E03C6 = 0;
    D_800DF7C8_E03C8 = -1;
    D_800DF7CA_E03CA[0] = D_800DF7CA_E03CA[1] = -1;
    D_800DF7D0_E03D0 = NULL;
    D_800DF7D4_E03D4 = NULL;
}

void func_8004EA90_4F690(void) {
    if (D_800DF7C6_E03C6 & 0x20) {
        func_8006AE14_6BA14(&D_800DF750_E0350);
    }
    if (D_800DF7C6_E03C6 & 0x10) {
        SprKill(D_800DF7C8_E03C8);
        SprAnimKill(D_800DF7CA_E03CA[0]);
        SprAnimKill(D_800DF7CA_E03CA[1]);
    }
    if (D_800DF7D0_E03D0 != NULL) {
        omDelObj(D_800DF7D0_E03D0);
        D_800DF7D0_E03D0 = NULL;
    }
    if (D_800DF7D4_E03D4 != NULL) {
        omDelObj(D_800DF7D4_E03D4);
        D_800DF7D4_E03D4 = NULL;
    }
    D_800DF7C6_E03C6 &= ~(0x20 | 0x10);
}

INCLUDE_ASM("asm/nonmatchings/4F650", func_8004EB58_4F758);

INCLUDE_ASM("asm/nonmatchings/4F650", func_8004EE40_4FA40);

void func_8004F1A4_4FDA4(void) {
    D_800DF7D8_E03D8 = 1;
}

INCLUDE_ASM("asm/nonmatchings/4F650", func_8004F1B4_4FDB4);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CAC_D38AC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CBC_D38BC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CCC_D38CC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CDC_D38DC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CEC_D38EC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CFC_D38FC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2D0C_D390C);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2D14_D3914);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2D1C_D391C);

INCLUDE_ASM("asm/nonmatchings/4F650", func_8004F5E8_501E8);

void func_8004F7F0_503F0(s32 arg0) {
    omObjData *obj;
    void *data;
    u16 files[8] = { 0x133, 0x134, 0x135, 0x136, 0x137, 0x138, 0x138, 0x139 };

    D_800DF7C8_E03C8 = SprCreate(1, 5);
    if (arg0 >= 6) {
        data = DataRead(files[arg0] | 0xA0000);
    } else {
        data = DataRead(files[gPlayers[arg0].character] | 0xA0000);
    }
    D_800DF7CA_E03CA[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_800DF7C8_E03C8, 0, D_800DF7CA_E03CA[0], 0);
    SprPrioSet(D_800DF7C8_E03C8, 0, 0x10);
    SprAttrSet(D_800DF7C8_E03C8, 0, 0x1000);
    SprPosSet(D_800DF7C8_E03C8, 0, 0xA0, 0x78);
    obj = omAddObj(-0x8000, 0, 0, -1, func_8004EE40_4FA40);
    D_800DF7D0_E03D0 = obj;
    obj->scale.x = 0;
    obj->rot.x = 180.0f;
    obj->work[2] = 30;
    obj->work[0] = 1;
    obj->work[1] = 12;
    if (D_800DF7D4_E03D4 != NULL) {
        obj->work[1] = 24;
    }
    obj->work[3] = arg0;
    if (arg0 >= 4) {
        obj->work[3] = 4;
    }
}

s32 func_8004F9C8_505C8(void) {
    return D_800DF7C6_E03C6 & 4;
}

void func_8004F9D8_505D8(void) {
    SprKill(D_800DF7C8_E03C8);
    SprAnimKill(D_800DF7CA_E03CA[0]);
    SprAnimKill(D_800DF7CA_E03CA[1]);
    omDelObj(D_800DF7D0_E03D0);
    D_800DF7D0_E03D0 = 0;
    D_800DF7C6_E03C6 &= ~(0x20 | 0x10 | 0x08 | 0x04);
}

INCLUDE_ASM("asm/nonmatchings/4F650", func_8004FA40_50640);

s32 func_8004FDD0_509D0(void) {
    return D_800DF7C6_E03C6 & (8 | 4);
}

void func_8004FDE0_509E0(void) {
    s32 i;

    SprKill(D_800DF948_E0548);
    SprAnimKill(D_800DF94A_E054A);
    for (i = 0; i < 5; i++) {
        SprKill(D_800DF94C_E054C[i]);
    }
    SprAnimKill(D_800DF956_E0556);
    omDelObj(D_800DF7D0_E03D0);
    D_800DF7D0_E03D0 = NULL;
    func_8006AE14_6BA14(&D_800DF750_E0350);
    D_800DF7C6_E03C6 &= ~0x3C;
}

INCLUDE_ASM("asm/nonmatchings/4F650", func_8004FE88_50A88);

Process *func_8004FF20_50B20(void) {
    Process *temp_v0;
    UnkSize10 *temp_v0_2;

    temp_v0 = omAddPrcObj(&func_8004FE88_50A88, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkSize10));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk_00 = 0;
    temp_v0_2->curPlayerNo = 6;
    return temp_v0;
}

Process *func_8004FF78_50B78(void) {
    Process *temp_v0;
    UnkSize10 *temp_v0_2;

    temp_v0 = omAddPrcObj(&func_8004FE88_50A88, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkSize10));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk_00 = 0;
    temp_v0_2->curPlayerNo = 5;
    return temp_v0;
}

void func_8004FFD0_50BD0(void) {
    s32 temp_v0;
    s32 temp_v1;
    TelopData* temp_s0;

    temp_s0 = HuPrcCurrentGet()->user_data;
    while (1) {
        temp_v0 = temp_s0->unk_00;
        switch (temp_v0) {
        case 0:
            func_8007959C_7A19C(0x340);
            if (temp_s0->playerNo == 0) {
                s32 turnsRemaining = GwSystem.total_turns - GwSystem.current_turn;
                D_800DF944_E0544 = turnsRemaining;
                if (turnsRemaining >= 0) {
                    if (turnsRemaining < 5) {
                        func_8004F5E8_501E8();
                    } else if (turnsRemaining == 9) {
                        func_8004F5E8_501E8();
                    }
                }
            }
            func_8004F7F0_503F0(temp_s0->playerNo);
            temp_s0->unk_00++;
            break;
        case 1:
            if (D_800DF7C8_E03C8 == -1) {
                omDelPrcObj(NULL);
            }
            break;
        }
        HuPrcVSleep();
    }
}

Process *func_800500CC_50CCC(s32 playerNo) {
    Process *process = omAddPrcObj(func_8004FFD0_50BD0, 0, 0, 0x40);
    TelopData *work = HuMemMemoryAlloc(process->heap, sizeof(TelopData));

    process->user_data = work;
    work->unk_00 = 0;
    if (playerNo >= 0 && playerNo < 4) {
        work->playerNo = playerNo;
    } else {
        work->playerNo = 7;
    }
    return process;
}

INCLUDE_ASM("asm/nonmatchings/4F650", func_80050144_50D44);

Process *func_80050218_50E18(void) {
    Process *proc;
    UnkSize10 *data;

    proc = omAddPrcObj(&func_80050144_50D44, 0, 0, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(UnkSize10));
    proc->user_data = data;
    data->unk_00 = 0;
    return proc;
}
