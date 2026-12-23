#include "common.h"
#include "game/board.h"
#include "types.h"

typedef struct UnkData {
    Process *unk_00;
    u16 *unk_04;
    s16 unk_08;
} UnkData;

extern s16 D_800FDBD8_FE7D8;
extern s16 D_800FFDF8_1009F8;
extern s32 D_800F8420_F9020;
extern u16 D_8010163C_10223C[4];

static void func_80044E50_45A50(void);

extern s16 D_800F9560_FA160;
extern s16 D_800FA60A_FB20A;
extern s16 D_800FD2B4_FDEB4;
extern s16 D_800FD898_FE498;
extern s16 D_801026D6_1032D6;
s16 func_800568FC_574FC(void);

static void func_80044DD0_459D0(u16 arg0, u16 arg1, char *arg2, u8 arg3, u8 arg4) {
    D_800F8420_F9020 = arg4;
    DrawDebugText((arg0 + 1), (arg1 + 1), arg2);
    D_800F8420_F9020 = arg3;
    DrawDebugText(arg0, arg1, arg2);
}

static void func_80044E50_45A50(void) {
    s16 temp_v0;
    s16 temp_v0_2;
    UnkData *temp_s0;

    temp_s0 = HuPrcCurrentGet()->user_data;

    for (;; HuPrcVSleep()) {
        if (*D_8010163C_10223C == 0) {
            continue;
        } else if (*D_8010163C_10223C != temp_s0->unk_04[temp_s0->unk_08]) {
            temp_s0->unk_08 = 0;
            continue;
        } else if (temp_s0->unk_04[++temp_s0->unk_08] == 0) {
            temp_s0->unk_08 = -1;
            break;
        }
    }

    while (1) {
        HuPrcVSleep();
    }
}

void func_80044EFC_45AFC(u16 *arg0) {
    Process *process;
    UnkData *temp_v0_2;

    process = omAddPrcObj(func_80044E50_45A50, 0xEFFF, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(process->heap, sizeof(UnkData));
    process->user_data = temp_v0_2;
    temp_v0_2->unk_04 = arg0;
    temp_v0_2->unk_08 = 0;
    temp_v0_2->unk_00 = process;
}

void func_80044F5C_45B5C(Process* arg0) {
    omDelPrcObj(arg0->next);
}

s32 func_80044F78_45B78(UnkData* arg0) {
    if (~arg0->unk_08) {
        return 0;
    } else {
        return 1;
    }
}

void func_80044F88_45B88(s16 x, s16 y) {
    GW_PLAYER *player;
    s32 i;

    sprintf(D_80101080_101C80, "   GAM COI  ?  R BL  !  K BTL I BN");
    func_80044DD0_459D0(x * 8, y * 8, D_80101080_101C80, 0xF, 9);
    for (i = 0; i < 4;) {
        player = BoardPlayerGet(i);
        i++;
        sprintf(D_80101080_101C80, "%d: %3d %3d %2d %2d %2d %2d %2d %2d %2d %2d", i, player->coins_total, player->coins_max, player->happening_spaces_landed_on, player->red_spaces_landed_on, player->blue_spaces_landed_on, player->chance_spaces_landed_on, player->bowser_spaces_landed_on, player->battle_spaces_landed_on, player->item_spaces_landed_on, player->bank_spaces_landed_on);
        func_80044DD0_459D0(x * 8, (y + i) * 8, D_80101080_101C80, 0xF, 9);
    }
}

void func_800450C0_45CC0(s32 arg0, s16 arg1) {
    sprintf(D_80101080_101C80, "KMS: %d", starBlockSpaceIndex);
    arg0 = (arg0 * 8) & 0xFFF8;
    func_80044DD0_459D0(arg0, (arg1 * 8), D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "KMC: %d", coinBlockSpaceIndex);
    func_80044DD0_459D0(arg0, ((arg1 + 1) * 8), D_80101080_101C80, 0xF, 9);
}

void func_80045184_45D84(s16 x, s16 y) {
    sprintf(D_80101080_101C80, "STAR:%2d", func_800568FC_574FC());
    func_80044DD0_459D0(x * 8, y * 8, D_80101080_101C80, 0xF, 9);
}

void func_800451F8_45DF8(s16 x, s16 y) {
    sprintf(D_80101080_101C80, "1VS3:%2d", D_800FD898_FE498);
    func_80044DD0_459D0(x * 8, (y + 1) * 8, D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "2VS2:%2d", D_800FA60A_FB20A);
    func_80044DD0_459D0(x * 8, (y + 2) * 8, D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "4   :%2d", D_801026D6_1032D6);
    func_80044DD0_459D0(x * 8, (y + 3) * 8, D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "4   :%2d", D_801026D6_1032D6);
    func_80044DD0_459D0(x * 8, (y + 3) * 8, D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "BTL :%2d", D_800F9560_FA160);
    func_80044DD0_459D0(x * 8, (y + 4) * 8, D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "ITEM:%2d", D_800FD2B4_FDEB4);
    func_80044DD0_459D0(x * 8, (y + 5) * 8, D_80101080_101C80, 0xF, 9);
}

void func_800453C4_45FC4(s32 arg0, s16 arg1) {
    sprintf(D_80101080_101C80, "YOBIDASI COIN:%2d", D_800FDBD8_FE7D8);
    arg0 = (arg0 * 8) & 0xFFF8;
    func_80044DD0_459D0(arg0, (arg1 * 8), D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "YOBIDASI STAR:%2d", D_800FFDF8_1009F8);
    func_80044DD0_459D0(arg0, ((arg1 + 1) * 8), D_80101080_101C80, 0xF, 9);
}

void func_80045488_46088(s16 x, s16 y) {
    sprintf(D_80101080_101C80, "1P STAR:%2d", gPlayers[0].stars);
    func_80044DD0_459D0(x * 8, y * 8, D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "2P STAR:%2d", gPlayers[1].stars);
    func_80044DD0_459D0(x * 8, (y + 1) * 8, D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "3P STAR:%2d", gPlayers[2].stars);
    func_80044DD0_459D0(x * 8, (y + 2) * 8, D_80101080_101C80, 0xF, 9);
    sprintf(D_80101080_101C80, "4P STAR:%2d", gPlayers[3].stars);
    func_80044DD0_459D0(x * 8, (y + 3) * 8, D_80101080_101C80, 0xF, 9);
}

void func_800455CC_461CC(s16 x, s16 y) {
    sprintf(D_80101080_101C80, "MAP: %d    TURN: %d", GwSystem.current_board_index + 1, GwSystem.current_turn - 1);
    func_80044DD0_459D0(x * 8, y * 8, D_80101080_101C80, 0xF, 9);
}
