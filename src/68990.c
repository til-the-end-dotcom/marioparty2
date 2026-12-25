/*
 * Settings and records of the game that are kept in the save data (GW): unlocked minigames, minigame
 * records, records of the boards, and flags.
 *
 * Mario Party 3: src/save.c.
 */
#include "common.h"
#include "game/coaster.h"
#include "game/gamework_data.h"
#include "game/save.h"
#include "game/sysflag.h"

extern s32 GWContConnectedF;

void GWMgBitGet(s16 bitPos, s16 *byteIdx, s16 *bitIdx);
GwBoardRecord *GWBoardRecordGet(s16 board);

// Clears the saved settings and records and sets their starting values.
void GWInit(void) {
    GW_COMMON *common = &GwCommon;
    s32 i;
    s32 j;

    bzero(common, sizeof(GW_COMMON));
    common->saveVersion = 5;
    common->totalCoins = 0;
    common->unk_74 = 0;
    common->wipeNo = -1;
    common->unk_77 = 0;
    _SetFlag(FLAG_STEREO);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
            common->boardRecord[i].characterCount[j] = 0;
        }
        common->boardRecord[i].playCount = 0;
    }
    GwSystem.current_board_index = 0;
    GwSystem.chosenMinigameIndex = 0;
    GwSystem.current_game_length = 0;
    bzero(&coasterWork, sizeof(coasterWork));
    bzero(&coasterWorkSave, sizeof(coasterWorkSave));
}

// Set the current minigame number.
void GWMgNoSet(s32 mgNo) {
    GwSystem.chosenMinigameIndex = mgNo;
}

// Byte and bit for a minigame. A negative number means the current minigame.
void GWMgBitGet(s16 bitPos, s16 *byteIdx, s16 *bitIdx) {
    if (bitPos < 0 && GwSystem.chosenMinigameIndex > 0) {
        bitPos = GwSystem.chosenMinigameIndex - 1;
    } else if (bitPos < 0) {
        bitPos = 0;
    }
    *byteIdx = bitPos / 8;
    *bitIdx = bitPos % 8;
}

// Unlock a minigame.
void GWMgUnlockSet(s16 bitPos) {
    s16 outBytePos;
    s16 outBitPos;

    GWMgBitGet(bitPos, &outBytePos, &outBitPos);
    GwCommon.mgUnlock[outBytePos] |= (1 << outBitPos);
}

// Nonzero if the minigame is unlocked.
s16 GWMgUnlockCheck(s16 bitPos) {
    s16 byteIdx;
    s16 bitIdx;

    GWMgBitGet(bitPos, &byteIdx, &bitIdx);
    return GwCommon.mgUnlock[byteIdx] & (1 << bitIdx);
}

// Marks a minigame as played.
void GWMgPlayedSet(s16 bitPos) {
    s16 outBytePos;
    s16 outBitPos;

    GWMgBitGet(bitPos, &outBytePos, &outBitPos);
    GwCommon.mgPlayed[outBytePos] |= (1 << outBitPos);
}

// Unused in the game: marks a minigame as not played. The name is wrong, the list of unlocked minigames stays as it is.
void GWMgUnlockReset(s16 bitPos) {
    s16 outBytePos;
    s16 outBitPos;

    GWMgBitGet(bitPos, &outBytePos, &outBitPos);
    GwCommon.mgPlayed[outBytePos] &= ~(1 << outBitPos);
}

// Nonzero if a minigame is marked as played.
s16 GWMgPlayedCheck(s16 bitPos) {
    s16 byteIdx;
    s16 bitIdx;

    GWMgBitGet(bitPos, &byteIdx, &bitIdx);
    return GwCommon.mgPlayed[byteIdx] & (1 << bitIdx);
}

// Store a minigame record, unless the minigame is only practiced.
void GWMgRecordSet(s16 record, u16 value) {
    if (_CheckFlag(FLAG_PRACTICE) == 0) {
        GwCommon.mgRecord[record] = value;
    }
}

// A minigame record.
u16 GWMgRecordGet(s16 record) {
    return GwCommon.mgRecord[record];
}

// Set the current board.
void GWBoardNoSet(s16 board) {
    GwSystem.current_board_index = board;
}

// The record of a board (negative: the current one).
GwBoardRecord *GWBoardRecordGet(s16 board) {
    if (board < 0) {
        board = GwSystem.current_board_index;
    }
    return &GwCommon.boardRecord[board];
}

// Times a board has been played.
s32 GWPlayNumGet(s16 board) {
    GwBoardRecord *record = GWBoardRecordGet(board);

    return record->playCount & 0x3FF;
}

// Counts a play of a board, up to 999.
void GWPlayNumInc(s16 board) {
    GwBoardRecord *record = GWBoardRecordGet(board);
    u16 flags;
    u16 num;

    if (board < 0) {
        board = GwSystem.current_board_index;
    }
    if (board < 8) {
        flags = record->playCount & 0xFC00;
        num = record->playCount & 0x3FF;
        if (++num >= 1000) {
            num = 999;
        }
        record->playCount = num | flags;
    }
}

// Count a play of a board by a character, up to 99.
void GWCharPlayNumInc(s16 board, s16 character) {
    GwBoardRecord *record = GWBoardRecordGet(board);

    if (board < 0) {
        board = GwSystem.current_board_index;
    }
    if (board < 8) {
        if (record->characterCount[character] < 99) {
            record->characterCount[character]++;
        }
    }
}

// Tests flag bits in the record of a board.
s32 GWBoardRecordFlagCheck(s16 board, u16 flags) {
    GwBoardRecord *record = GWBoardRecordGet(board);
    s32 cur = record->playCount & 0xFC00;

    return cur & flags;
}

// Sets flag bits in the record of a board.
void GWBoardRecordFlagSet(s16 board, u16 flags) {
    GwBoardRecord *record = GWBoardRecordGet(board);

    record->playCount |= flags & 0xFC00;
}

// Clears flag bits in the record of a board.
void GWBoardRecordFlagClear(s16 board, u16 flags) {
    GwBoardRecord *record = GWBoardRecordGet(board);

    record->playCount &= ~(flags & 0xFC00);
}

// Does nothing.
void func_80068320_68F20(void) {
}

// Test a flag kept in the common work.
s32 _CheckFlag(s32 flag) {
    return GwCommon.flag[flag / 8] & (1 << (flag % 8));
}

// Set a common flag.
void _SetFlag(s32 flag) {
    GwCommon.flag[flag / 8] |= 1 << (flag % 8);
}

// Clear a common flag.
void _ClearFlag(s32 flag) {
    GwCommon.flag[flag / 8] &= ~(1 << (flag % 8));
}

// Remember whether controller 1 is answering. TRUE means it is, despite the name.
void GWContErrorSet(void) {
    if (HuGetPadInserted(0) != FALSE) {
        GWContConnectedF = TRUE;
        return;
    }
    GWContConnectedF = FALSE;
}

// The result of the last GWContErrorSet.
s32 GWContErrorGet(void) {
    return GWContConnectedF;
}
