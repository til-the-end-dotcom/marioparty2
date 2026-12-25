/*
 * Board: button combinations and debug text with the state of the game.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/EE3B0.c.
 */
#include "common.h"
#include "game/board.h"
#include "types.h"
#include "engine/debug.h"

typedef struct MBDebugComboWork {
    Process *process;
    u16 *buttons;
    s16 no;
} MBDebugComboWork;

static void sMBDebugComboProc(void);

// Print text with a one-pixel drop shadow (debug font).
static void sMBDebugPrint(u16 x, u16 y, char *str, u8 color, u8 shadowColor) {
    fontcolor = shadowColor;
    DrawDebugText((x + 1), (y + 1), str);
    fontcolor = color;
    DrawDebugText(x, y, str);
}

// Follow the buttons as they are pressed. A wrong press starts the combination over; once every entry of the 0-terminated list has been pressed, no is set to -1.
static void sMBDebugComboProc(void) {
    MBDebugComboWork *work;

    work = HuPrcCurrentGet()->user_data;

    for (;; HuPrcVSleep()) {
        if (*HuPadBtnDown == 0) {
            continue;
        } else if (*HuPadBtnDown != work->buttons[work->no]) {
            work->no = 0;
            continue;
        } else if (work->buttons[++work->no] == 0) {
            work->no = -1;
            break;
        }
    }

    while (1) {
        HuPrcVSleep();
    }
}

// Start watching for the given 0-terminated button combination.
void MBDebugComboCreate(u16 *buttons) {
    Process *process;
    MBDebugComboWork *work;

    process = omAddPrcObj(sMBDebugComboProc, 0xEFFF, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(MBDebugComboWork));
    process->user_data = work;
    work->buttons = buttons;
    work->no = 0;
    work->process = process;
}

// Delete the process in the given process's next field.
void MBDebugComboKill(Process* process) {
    omDelPrcObj(process->next);
}

// 1 if the whole combination has been entered.
s32 MBDebugComboDoneCheck(MBDebugComboWork* work) {
    if (~work->no) {
        return 0;
    } else {
        return 1;
    }
}

// Debug text: the coins and the counted spaces of each player.
void MBDebugPlayerStatPrint(s16 x, s16 y) {
    GW_PLAYER *player;
    s32 i;

    sprintf(omDbgStrBuf, "   GAM COI  ?  R BL  !  K BTL I BN");
    sMBDebugPrint(x * 8, y * 8, omDbgStrBuf, 0xF, 9);
    for (i = 0; i < 4;) {
        player = BoardPlayerGet(i);
        i++;
        sprintf(omDbgStrBuf, "%d: %3d %3d %2d %2d %2d %2d %2d %2d %2d %2d", i, player->coins_total, player->coins_max, player->happening_spaces_landed_on, player->red_spaces_landed_on, player->blue_spaces_landed_on, player->chance_spaces_landed_on, player->bowser_spaces_landed_on, player->battle_spaces_landed_on, player->item_spaces_landed_on, player->bank_spaces_landed_on);
        sMBDebugPrint(x * 8, (y + i) * 8, omDbgStrBuf, 0xF, 9);
    }
}

// Debug text: the spaces with the hidden star and the hidden coins.
void MBDebugKakusiMasuPrint(s32 x, s16 y) {
    sprintf(omDbgStrBuf, "KMS: %d", starBlockSpaceIndex);
    x = (x * 8) & 0xFFF8;
    sMBDebugPrint(x, (y * 8), omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "KMC: %d", coinBlockSpaceIndex);
    sMBDebugPrint(x, ((y + 1) * 8), omDbgStrBuf, 0xF, 9);
}

// Debug text: the stars of all players together.
void MBDebugTotalStarPrint(s16 x, s16 y) {
    sprintf(omDbgStrBuf, "STAR:%2d", MBTotalStarGet());
    sMBDebugPrint(x * 8, y * 8, omDbgStrBuf, 0xF, 9);
}

// Debug text: how often each type of minigame was played.
void MBDebugMgCountPrint(s16 x, s16 y) {
    sprintf(omDbgStrBuf, "1VS3:%2d", mbMgNum1vs3);
    sMBDebugPrint(x * 8, (y + 1) * 8, omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "2VS2:%2d", mbMgNum2vs2);
    sMBDebugPrint(x * 8, (y + 2) * 8, omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "4   :%2d", mbMgNum4P);
    sMBDebugPrint(x * 8, (y + 3) * 8, omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "4   :%2d", mbMgNum4P);
    sMBDebugPrint(x * 8, (y + 3) * 8, omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "BTL :%2d", mbMgNumBattle);
    sMBDebugPrint(x * 8, (y + 4) * 8, omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "ITEM:%2d", mbMgNumItem);
    sMBDebugPrint(x * 8, (y + 5) * 8, omDbgStrBuf, 0xF, 9);
}

// Debug text: how often a hidden block with coins and one with a star was found.
void MBDebugYobidasiPrint(s32 x, s16 y) {
    sprintf(omDbgStrBuf, "YOBIDASI COIN:%2d", kakusiMasuCoin);
    x = (x * 8) & 0xFFF8;
    sMBDebugPrint(x, (y * 8), omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "YOBIDASI STAR:%2d", kakusiMasuStar);
    sMBDebugPrint(x, ((y + 1) * 8), omDbgStrBuf, 0xF, 9);
}

// Debug text: the stars of each player.
void MBDebugStarPrint(s16 x, s16 y) {
    sprintf(omDbgStrBuf, "1P STAR:%2d", gPlayers[0].stars);
    sMBDebugPrint(x * 8, y * 8, omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "2P STAR:%2d", gPlayers[1].stars);
    sMBDebugPrint(x * 8, (y + 1) * 8, omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "3P STAR:%2d", gPlayers[2].stars);
    sMBDebugPrint(x * 8, (y + 2) * 8, omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "4P STAR:%2d", gPlayers[3].stars);
    sMBDebugPrint(x * 8, (y + 3) * 8, omDbgStrBuf, 0xF, 9);
}

// Debug text: the board and the turn.
void MBDebugTurnPrint(s16 x, s16 y) {
    sprintf(omDbgStrBuf, "MAP: %d    TURN: %d", GwSystem.current_board_index + 1, GwSystem.current_turn - 1);
    sMBDebugPrint(x * 8, y * 8, omDbgStrBuf, 0xF, 9);
}
