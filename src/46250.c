#include "common.h"
#include "game/board.h"

typedef struct UnkSharedBoard {
    s32 playerNo;
    s32 unk_04;
    char unk_08[8];
} UnkSharedBoard;

typedef struct UnkCoinProc {
    /* 0x00 */ s32  playerNo;
    /* 0x04 */ s32  state;
    /* 0x08 */ s32  unk_08;    // item ID; also indexes D_8010197C texture table
    /* 0x0C */ char unk_0C[4];
} UnkCoinProc;

extern u8 D_800DF646_E0246;
extern UnkDiceRelated D_800DF4C0_E00C0[5];
extern u8 D_800DF644_E0244;
extern f32 D_800DF640_E0240;
extern u8 D_800DF63D_E023D;
extern u8 D_800DF63F_E023F;
extern u8 D_800DF645_E0245;

s32 func_80046D2C_4792C(s32 arg0);
void func_80046E94_47A94(s32 arg0);
void func_80046EFC_47AFC(s32 arg0);
void func_80047A50_48650(s32 arg0);
static void func_80047EC0_48AC0(void);
static void func_80048860_49460(void);
static void func_80048E80_49A80(void);
static void func_80049090_49C90(void);
static void func_800491F0_49DF0(void);
static void func_800495E4_4A1E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
static void func_80049800_4A400(void);
static void func_80049760_4A360(void);

static void func_80048AA8_496A8(void);
extern s8 D_800DF63E_E023E;
void func_800479E4_485E4(s32 arg0);
void func_80059120_59D20(Object* arg0, f32 arg1, f32 arg2);
void func_80047BB8_487B8(s32 arg0);
void func_8005DDEC_5E9EC(s32 playerNo, s16 arg1, s16 arg2, s16 arg3, u16 arg4) ;

INCLUDE_ASM("asm/nonmatchings/46250", func_80045650_46250);

INCLUDE_ASM("asm/nonmatchings/46250", func_800456BC_462BC);

INCLUDE_ASM("asm/nonmatchings/46250", func_80045B40_46740);

INCLUDE_ASM("asm/nonmatchings/46250", func_80045F54_46B54);

void func_800461C8_46DC8(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < DICE_TOTAL; j++) {
            D_800DF4C0_E00C0[i].rollValue[j] = 0;
            D_800DF4C0_E00C0[i].predecidedRollValue[j] = 0;
        }
    }
    D_800DF646_E0246 = 0;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80046238_46E38);

INCLUDE_RODATA("asm/nonmatchings/46250", D_800D2528_D3128);

INCLUDE_ASM("asm/nonmatchings/46250", func_80046308_46F08);

INCLUDE_ASM("asm/nonmatchings/46250", func_8004655C_4715C);

INCLUDE_ASM("asm/nonmatchings/46250", func_80046918_47518);

void func_80046CD8_478D8(s32 arg0) {
    UnkDiceRelated* dice = &D_800DF4C0_E00C0[arg0];

    if (dice->omObj != NULL) {
        omDelObj(dice->omObj);
        dice->omObj = NULL;
    }
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80046D2C_4792C);

void func_80046E2C_47A2C(s32 arg0) {
    UnkDiceRelated* dice = &D_800DF4C0_E00C0[arg0];

    dice->rollValue[dice->rollValueIdx]--;
    if (dice->rollValue[dice->rollValueIdx] <= 0) {
        func_80046D2C_4792C(arg0);
    }
}

void func_80046E94_47A94(s32 arg0) {
    if (D_800DF4C0_E00C0[arg0].unk_16 != -1) {
        func_800298A4_2A4A4(D_800DF4C0_E00C0[arg0].unk_16, 4, 4);
    }
}

void func_80046EDC_47ADC(s32 arg0) {
    D_800DF644_E0244 = 0;
    func_80046E94_47A94(arg0);
}

void func_80046EFC_47AFC(s32 arg0) {
    if (D_800DF644_E0244 != 0) {
        if (D_800DF4C0_E00C0[arg0].unk_16 != -1) {
            func_800298A4_2A4A4(D_800DF4C0_E00C0[arg0].unk_16, 4, 0);
        }
    }
}

void func_80046F50_47B50(s32 arg0) {
    D_800DF644_E0244 = 1;
    func_80046EFC_47AFC(arg0);
}

void func_80046F74_47B74(s32 arg0, s8 arg1) {
    D_800DF4C0_E00C0[arg0].unk_09 = arg1;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80046F98_47B98);

INCLUDE_ASM("asm/nonmatchings/46250", func_80047580_48180);

INCLUDE_RODATA("asm/nonmatchings/46250", D_800D25C8_D31C8);

INCLUDE_RODATA("asm/nonmatchings/46250", D_800D25D8_D31D8);

INCLUDE_RODATA("asm/nonmatchings/46250", D_800D25E4_D31E4);

INCLUDE_ASM("asm/nonmatchings/46250", func_80047868_48468);

INCLUDE_ASM("asm/nonmatchings/46250", func_80047908_48508);

INCLUDE_RODATA("asm/nonmatchings/46250", D_800D25FC_D31FC);

INCLUDE_ASM("asm/nonmatchings/46250", func_80047978_48578);

INCLUDE_ASM("asm/nonmatchings/46250", func_800479E4_485E4);

void func_80047A50_48650(s32 arg0) {
    UnkDiceRelated *entry = &D_800DF4C0_E00C0[arg0];
    s16 id;
    s32 i;

    if (entry->unk_16 != -1) {
        func_800283DC_28FDC(entry->unk_16);
        for (i = 0; i < 6; i++) {
            if (entry->unk_1A[i] != -1) {
                func_8003E964_3F564(entry->unk_1A[i]);
            }
        }
        if (entry->unk_2C != NULL) {
            DataClose(entry->unk_2C);
        }
        omDelObj(entry->dice);
        entry->dice = NULL;
        entry->unk_16 = -1;
    }

    if (entry->unk_18 != -1) {
        func_800283DC_28FDC(entry->unk_18);
        entry->unk_18 = -1;
        if (entry->unk_38 != NULL) {
            omDelObj(entry->unk_38);
            entry->unk_38 = NULL;
        }
    }

    if (entry->unk_26 != -1) {
        func_8003E964_3F564(entry->unk_26);
        entry->unk_26 = -1;
    }

    if (entry->unk_30 != NULL) {
        DataClose(entry->unk_30);
        entry->unk_30 = NULL;
    }
}

void func_80047B78_48778(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        func_80047A50_48650(i);
        func_80046D2C_4792C(i);
    }
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80047BB8_487B8);

void func_80047D2C_4892C(void) {
    D_800DF63D_E023D = 1;
    D_800DF640_E0240 = 250.0f;
}

s32 func_80047D4C_4894C(s32 arg0) {
    if (~D_800DF4C0_E00C0[arg0].unk_16) {
        return 1;
    } else {
        return 0;
    }
}

void func_80047D78_48978(s32 arg0, s32 arg1) {
    D_800DF4C0_E00C0[arg0].rollValue[D_800DF4C0_E00C0[arg0].rollValueIdx] = arg1;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80047DB0_489B0);

s32 func_80047DE8_489E8(s32 arg0) {
    return D_800DF4C0_E00C0[arg0].rollValue[D_800DF4C0_E00C0[arg0].rollValueIdx];
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80047E20_48A20);

INCLUDE_ASM("asm/nonmatchings/46250", func_80047E48_48A48);

INCLUDE_ASM("asm/nonmatchings/46250", func_80047E70_48A70);

INCLUDE_ASM("asm/nonmatchings/46250", func_80047E98_48A98);

INCLUDE_ASM("asm/nonmatchings/46250", func_80047EC0_48AC0);

Process* func_80048800_49400(s32 playerNo) {
    Process* proc = omAddPrcObj(func_80047EC0_48AC0, 0, 0, 0x40);
    UnkSharedBoard* temp_v0_2 = HuMemMemoryAlloc(proc->heap, sizeof(UnkSharedBoard));

    proc->user_data = temp_v0_2;
    temp_v0_2->playerNo = playerNo;
    temp_v0_2->unk_04 = 0;
    return proc;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80048860_49460);

Process* func_80048A48_49648(s32 playerNo) {
    Process* proc = omAddPrcObj(func_80048860_49460, 0, 0, 0x40);
    UnkSharedBoard* temp_v0_2 = HuMemMemoryAlloc(proc->heap, sizeof(UnkSharedBoard));

    proc->user_data = temp_v0_2;
    temp_v0_2->playerNo = playerNo;
    temp_v0_2->unk_04 = 0;
    return proc;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80048AA8_496A8);

static void func_80048E0C_49A0C(void* arg0) {
    Process* temp_v0;

    D_800FC734_FD334 = 0;
    temp_v0 = omAddPrcObj(func_80048AA8_496A8, 0x4800U, 0, 0);
    temp_v0->user_data = arg0;
    HuPrcChildLink(HuPrcCurrentGet(), temp_v0);
    HuPrcChildWatch();
    D_800FC734_FD334 = 1;
}

void func_80048E80_49A80(void) {
    UnkCoinProc *work;
    s32 timer;

    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                D_800DF63E_E023E = 0;
                func_800479E4_485E4(work->playerNo);
                D_800DF63E_E023E = 1;
                work->state++;
                HuPrcSleep(20);
                break;

            case 1:
                if (D_800DF63F_E023F == 0) {
                    work->state++;
                    func_8005DD68_5E968(work->playerNo, 2, 0);
                    func_80059120_59D20(gPlayers[work->playerNo].player_obj, 2.0f, -0.3f);
                    D_800FA198_FAD98 = 0;
                    D_800FA1A4_FADA4 = 0;
                }
                break;

            case 2:
                timer++;
                if (timer >= 5) {
                    func_80047BB8_487B8(work->playerNo);
                    func_8005DDEC_5E9EC(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;

            case 3:
                func_80048E0C_49A0C(gPlayers[work->playerNo].player_obj);
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

Process* func_80049028_49C28(s32 arg0) {
    Process* temp_v0;
    UnkCoinProc* temp_v0_2;

    temp_v0 = omAddPrcObj(func_80048E80_49A80, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkCoinProc));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->playerNo = arg0;
    temp_v0_2->state = 0;
    D_800DF63F_E023F = 0;
    return temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80049090_49C90);

static void func_800491B4_49DB4(void* arg0) {
    omAddPrcObj(func_80049090_49C90, 0x4800, 0, 0)->user_data = arg0;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_800491F0_49DF0);

Process* func_80049408_4A008(s32 arg0) {
    Process* temp_v0;
    UnkCoinProc* temp_v0_2;

    temp_v0 = omAddPrcObj(func_800491F0_49DF0, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkCoinProc));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->playerNo = arg0;
    temp_v0_2->state = 0;
    D_800DF63F_E023F = 0;
    return temp_v0;
}

u8 func_80049470_4A070(void) {
    return D_800DF63F_E023F;
}

void func_8004947C_4A07C(void) {
    D_800DF63F_E023F = 1;
}

void func_8004948C_4A08C(void) {
    D_800DF63F_E023F = 0;
}

void func_80049498_4A098(s32 arg0) {
    UnkDiceRelated* temp_s0 = &D_800DF4C0_E00C0[arg0];

    if (temp_s0->unk28 != -1) {
        func_80079848_7A448(temp_s0->unk28);
        temp_s0->unk28 = -1;
    }
    temp_s0->unk2A = 1;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_800494FC_4A0FC);

void func_800495A8_4A1A8(s8 arg0) {
    D_800DF63D_E023D = arg0;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_800495B4_4A1B4);

void func_800495D8_4A1D8(s32 arg0, s32 arg1) {
    D_800DF645_E0245 = arg1;
}

static void func_800495E4_4A1E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    UnkDiceRelated *entry;

    entry = &D_800DF4C0_E00C0[arg0];

    if (entry->rollValue[arg1] >= 10) {
        SprAttrReset(entry->sprites[arg1], 1, 0x8000);
        SprPosSet(entry->sprites[arg1], 0, arg2 + 10, arg3);
        SprPosSet(entry->sprites[arg1], 1, -0x1C, 0);
    } else {
        SprAttrSet(entry->sprites[arg1], 1, 0x8000);
        SprPosSet(entry->sprites[arg1], 0, arg2, arg3);
    }
}

INCLUDE_ASM("asm/nonmatchings/46250", func_800496CC_4A2CC);

static void func_80049760_4A360(void) {
    f32 var_f20 = 96.0f;

    func_800794F0_7A0F0(0x60);

    while (var_f20 < 127.0f) {
        HuPrcVSleep();
        var_f20 += 1.9375f;
        if (var_f20 >= 127.0f) {
            var_f20 = 127.0f;
        }
        func_800794F0_7A0F0(var_f20);
    }
    omDelPrcObj(NULL);
}

static void func_80049800_4A400(void) {
    f32 var_f20 = 127.0f;
    
    func_800794F0_7A0F0(0x7F);
    while (var_f20 > 96.0f) {
        HuPrcVSleep();
        var_f20 -= 1.9375f;
        if (var_f20 <= 96.0f) {
            var_f20 = 96.0f;
        }
        func_800794F0_7A0F0(var_f20);
    }
    omDelPrcObj(NULL);
}

void func_800498A0_4A4A0(void) {
    omAddPrcObj(func_80049800_4A400, 0xEFFF, 0, 0);
}

void func_800498CC_4A4CC(void) {
    omAddPrcObj(func_80049760_4A360, 0xEFFF, 0, 0);
}
