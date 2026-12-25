/*
 * Board: decisions of the computer players, read from tables of nodes, and their choice of an item.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/EDDB0.c.
 */
#include "common.h"
#include "game/board.h"
#include "game/save.h"

// Conditions of the nodes in the decision tables.
enum {
    COM_NODE_ALWAYS,
    COM_NODE_COINS,        // the player has at least this many coins
    COM_NODE_FLAGS,        // one of these flags is not set
    COM_NODE_MOVE_NUM,     // the steps that are left are among these
    COM_NODE_BOARD_DATA,   // compares a value of the board
    COM_NODE_RANK,         // the player's rank is among these
    COM_NODE_FUNC,
    COM_NODE_TURNS_LEFT,
    COM_NODE_ITEM,         // the player holds this item
    COM_NODE_STAR_POS,     // GwSystem.current_star_space is among these
    COM_NODE_MOVE_MIN,     // at least this many steps are left
    COM_NODE_SPACE,        // the player is on this space
    COM_NODE_SPACE_OTHER,  // for another player on this space, but it never matches
    COM_NODE_RANGE,        // the player is between two spaces of a chain
    COM_NODE_RANGE_OTHER,  // for another player in the range, but it never matches
    COM_NODE_COINS_LESS,
    COM_NODE_CHARACTER,
    COM_NODE_RANGE_PLAYER  // the given player is in the range
};

// How COM_NODE_BOARD_DATA compares.
enum {
    COM_CMP_EQ,
    COM_CMP_NE,
    COM_CMP_LT,
    COM_CMP_LE,
    COM_CMP_GT,
    COM_CMP_GE
};

extern s32 (*mbItemSelNo)(void);

extern s16 mbComTreeFlagTbl[]; // flags that a node of the CPU's decision tree can ask for

// Walk a table of decision nodes and return the answer (0 or 1). Each node has a condition type (coins, items, position, turns left, a callback and so on). When it matches, the node either jumps to another part of the table or answers with a random chance that depends on the computer player's difficulty.
s16 MBComTreeExec(DecisionTreeNonLeafNode *node) {
    GW_PLAYER *player;
    s32 i;
    u32 arg;
    s32 index;
    s16 value;
    s16 *flags;
    s8 chance;
    s32 unused[8]; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.

    for (;; node++) {
        switch (node->type) {
            case COM_NODE_ALWAYS:
                break;
            case COM_NODE_COINS:
                if (BoardSpaceGet(-1, node->node_data1.data) != 0) {
                    break;
                }
                continue;
            case COM_NODE_FLAGS:
                for (i = 0, flags = mbComTreeFlagTbl; i < 7; i++) {
                    if (((1 << i) & node->node_data1.data) && _CheckFlag(flags[i]) == 0) {
                        break;
                    }
                }
                if (i == 7) {
                    continue;
                }
                break;
            case COM_NODE_MOVE_NUM:
                if ((1 << (mbDiceMoveNum - 1)) & node->node_data1.data) {
                    break;
                }
                continue;
            case COM_NODE_BOARD_DATA:
                arg = node->node_data1.data;
                index = (arg >> 20) & 0xFF;
                value = node->node_data1.data_u16[1];
                switch ((arg >> 16) & 0xF) {
                    case COM_CMP_EQ:
                        if (mbBoardData.data[index] == value) {
                            break;
                        }
                        continue;
                    case COM_CMP_NE:
                        if (mbBoardData.data[index] != value) {
                            break;
                        }
                        continue;
                    case COM_CMP_LT:
                        if (mbBoardData.data[index] < value) {
                            break;
                        }
                        continue;
                    case COM_CMP_LE:
                        if (mbBoardData.data[index] <= value) {
                            break;
                        }
                        continue;
                    case COM_CMP_GT:
                        if (mbBoardData.data[index] > value) {
                            break;
                        }
                        continue;
                    case COM_CMP_GE:
                        if (mbBoardData.data[index] >= value) {
                            break;
                        }
                        continue;
                }
                break;
            case COM_NODE_RANK:
                if ((1 << MBPlayerRankGet(GetCurrentPlayerIndex())) & node->node_data1.data) {
                    break;
                }
                continue;
            case COM_NODE_FUNC:
                if (node->node_data1.func() != 0) {
                    break;
                }
                continue;
            case COM_NODE_TURNS_LEFT:
                if (MBTurnRemain() >= node->node_data1.data) {
                    break;
                }
                continue;
            case COM_NODE_ITEM:
                if (gPlayers[GwSystem.current_player_index].item == node->node_data1.data) {
                    break;
                }
                continue;
            case COM_NODE_STAR_POS:
                for (i = 0; i < 7; i++) {
                    if (((1 << i) & node->node_data1.data) && GwSystem.current_star_space == i) {
                        break;
                    }
                }
                if (i == 7) {
                    continue;
                }
                break;
            case COM_NODE_MOVE_MIN:
                if (node->node_data1.data <= mbDiceMoveNum) {
                    break;
                }
                continue;
            case COM_NODE_SPACE: {
                s32 link = node->node_data1.data_u8[2];
                s32 min = node->node_data1.data_u8[3];

                player = BoardPlayerGet(-1);
                if (player->cur_chain_index == link && player->cur_space_index == min) {
                    break;
                }
                continue;
            }
            case COM_NODE_SPACE_OTHER: {
                s32 i = 0;
                s32 link = node->node_data1.data_u8[2];
                s32 min = node->node_data1.data_u8[3];

                // The break only leaves this loop, so the node never matches. The same goes for COM_NODE_RANGE_OTHER.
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
            case COM_NODE_RANGE: {
                s32 link = node->node_data1.data_u8[1];
                s32 min = node->node_data1.data_u8[2];
                s32 max = node->node_data1.data_u8[3];

                player = BoardPlayerGet(-1);
                if (player->cur_chain_index == link && player->cur_space_index >= min && player->cur_space_index <= max) {
                    break;
                }
                continue;
            }
            case COM_NODE_RANGE_OTHER: {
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
            case COM_NODE_COINS_LESS:
                if (BoardSpaceGet(-1, node->node_data1.data) == 0) {
                    break;
                }
                continue;
            case COM_NODE_CHARACTER:
                if (gPlayers[GetCurrentPlayerIndex()].character == node->node_data1.data) {
                    break;
                }
                continue;
            case COM_NODE_RANGE_PLAYER: {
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
        // A matching node either points to more nodes, or holds the answer (bit 16) and its chance in percent: the low byte for the easy level, the next one for the others.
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
        if (MBRandCheck100(chance)) {
            value = node->node_data2.data_u16[0] & 1;
        } else {
            value = (node->node_data2.data_u16[0] ^ 1) & 1;
        }
        return value;
    }
}

// Set the board's function that picks the item for a computer player.
void MBItemSelNoSet(s32 (*func)(void)) {
    mbItemSelNo = func;
}

// Ask the board which item the computer player should use.
s32 MBComItemDecide(void) {
    return mbItemSelNo();
}
