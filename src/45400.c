#include "common.h"

extern void (*D_800DF4B0_E00B0)(void);

#include "game/board.h"

extern s16 D_800CBC80_CC880[];
extern s32 D_80100028_100C28;
s16 func_80056994_57594(void);
s32 func_80059FD0_5ABD0(s32);

s16 func_80044800_45400(DecisionTreeNonLeafNode *node) {
    GW_PLAYER *player;
    s32 i;
    u32 arg;
    s32 index;
    s16 value;
    s16 *flags;
    s8 chance;
    s32 unused[8];

    for (;; node++) {
        switch (node->type) {
            case 0:
                break;
            case 1:
                if (BoardSpaceGet(-1, node->node_data1.data) != 0) {
                    break;
                }
                continue;
            case 2:
                for (i = 0, flags = D_800CBC80_CC880; i < 7; i++) {
                    if (((1 << i) & node->node_data1.data) && _CheckFlag(flags[i]) == 0) {
                        break;
                    }
                }
                if (i == 7) {
                    continue;
                }
                break;
            case 3:
                if ((1 << (D_80100028_100C28 - 1)) & node->node_data1.data) {
                    break;
                }
                continue;
            case 4:
                arg = node->node_data1.data;
                index = (arg >> 20) & 0xFF;
                value = node->node_data1.data_u16[1];
                switch ((arg >> 16) & 0xF) {
                    case 0:
                        if (D_800F8CE4_F98E4.data[index] == value) {
                            break;
                        }
                        continue;
                    case 1:
                        if (D_800F8CE4_F98E4.data[index] != value) {
                            break;
                        }
                        continue;
                    case 2:
                        if (D_800F8CE4_F98E4.data[index] < value) {
                            break;
                        }
                        continue;
                    case 3:
                        if (D_800F8CE4_F98E4.data[index] <= value) {
                            break;
                        }
                        continue;
                    case 4:
                        if (D_800F8CE4_F98E4.data[index] > value) {
                            break;
                        }
                        continue;
                    case 5:
                        if (D_800F8CE4_F98E4.data[index] >= value) {
                            break;
                        }
                        continue;
                }
                break;
            case 5:
                if ((1 << func_80059FD0_5ABD0(GetCurrentPlayerIndex())) & node->node_data1.data) {
                    break;
                }
                continue;
            case 6:
                if (node->node_data1.func() != 0) {
                    break;
                }
                continue;
            case 7:
                if (func_80056994_57594() >= node->node_data1.data) {
                    break;
                }
                continue;
            case 8:
                if (gPlayers[GwSystem.current_player_index].item == node->node_data1.data) {
                    break;
                }
                continue;
            case 9:
                for (i = 0; i < 7; i++) {
                    if (((1 << i) & node->node_data1.data) && GwSystem.unk_1C == i) {
                        break;
                    }
                }
                if (i == 7) {
                    continue;
                }
                break;
            case 10:
                if (node->node_data1.data <= D_80100028_100C28) {
                    break;
                }
                continue;
            case 11: {
                s32 link = node->node_data1.data_u8[2];
                s32 min = node->node_data1.data_u8[3];

                player = BoardPlayerGet(-1);
                if (player->cur_chain_index == link && player->cur_space_index == min) {
                    break;
                }
                continue;
            }
            case 12: {
                s32 i = 0;
                s32 link = node->node_data1.data_u8[2];
                s32 min = node->node_data1.data_u8[3];

                for (; i < 4; i++) {
                    if (i != GetCurrentPlayerIndex()) {
                        player = BoardPlayerGet(i);
                        if (player->cur_chain_index == link && player->cur_space_index == min) {
                            break;
                        }
                    }
                }
                continue;
            }
            case 13: {
                s32 link = node->node_data1.data_u8[1];
                s32 min = node->node_data1.data_u8[2];
                s32 max = node->node_data1.data_u8[3];

                player = BoardPlayerGet(-1);
                if (player->cur_chain_index == link && player->cur_space_index >= min && player->cur_space_index <= max) {
                    break;
                }
                continue;
            }
            case 14: {
                s32 i = 0;
                s32 link = node->node_data1.data_u8[1];
                s32 min = node->node_data1.data_u8[2];
                s32 max = node->node_data1.data_u8[3];

                for (; i < 4; i++) {
                    if (i != GetCurrentPlayerIndex()) {
                        player = BoardPlayerGet(i);
                        if (player->cur_chain_index == link && player->cur_space_index >= min && player->cur_space_index <= max) {
                            break;
                        }
                    }
                }
                continue;
            }
            case 15:
                if (BoardSpaceGet(-1, node->node_data1.data) == 0) {
                    break;
                }
                continue;
            case 16:
                if (gPlayers[GetCurrentPlayerIndex()].character == node->node_data1.data) {
                    break;
                }
                continue;
            case 17: {
                s32 link = node->node_data1.data_u8[1];
                s32 min = node->node_data1.data_u8[2];
                s32 max = node->node_data1.data_u8[3];

                player = BoardPlayerGet(node->node_data1.data_u8[0]);
                if (player->cur_chain_index == link && player->cur_space_index >= min && player->cur_space_index <= max) {
                    break;
                }
                continue;
            }
        }
        if (node->node_data2.data & 0x80000000) {
            node = node->node_data2.node_data - 1;
            continue;
        }
        switch (BoardPlayerGet(-1)->cpu_difficulty2) {
            case 0:
                chance = node->node_data2.data & 0xFF;
                break;
            case 1:
            case 2:
                chance = node->node_data2.data >> 8;
                break;
            default:
                chance = 0;
                break;
        }
        if (func_8005694C_5754C(chance)) {
            value = node->node_data2.data_u16[0] & 1;
        } else {
            value = (node->node_data2.data_u16[0] ^ 1) & 1;
        }
        return value;
    }
}

void func_80044D98_45998(void *arg0) {
    D_800DF4B0_E00B0 = arg0;
}

void func_80044DA4_459A4(void) {
    D_800DF4B0_E00B0();
}
