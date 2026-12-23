#include "common.h"
#include "game/gamework_data.h"

void func_80067E78_68A78(s16 bitPos, s16 *byteIdx, s16 *bitIdx);
u8 *func_800680F8_68CF8(s16 board);

extern u8 D_800F8CD8[];
extern s32 D_800E2040_E2C40;

INCLUDE_ASM("asm/nonmatchings/68990", func_80067D90_68990);

void func_80067E6C_68A6C(s16 arg0) {
    GwSystem.chosenMinigameIndex = arg0;
}

INCLUDE_ASM("asm/nonmatchings/68990", func_80067E78_68A78);

void func_80067EF8_68AF8(s16 bitPos) {
    s16 outBytePos;
    s16 outBitPos;

    func_80067E78_68A78(bitPos, &outBytePos, &outBitPos);
    D_800F8C60.mgUnlock[outBytePos] |= (1 << outBitPos);
}

s16 func_80067F4C_68B4C(s16 arg0) {
    s16 sp10;
    s16 sp12;

    func_80067E78_68A78(arg0, &sp10, &sp12);
    return D_800F8C60.mgUnlock[sp10] & (1 << sp12);
}

void func_80067F94_68B94(s16 bitPos) {
    s16 outBytePos;
    s16 outBitPos;

    func_80067E78_68A78(bitPos, &outBytePos, &outBitPos);
    D_800F8C60.unk_25[outBytePos] |= (1 << outBitPos);
}

void func_80067FE8_68BE8(s16 bitPos) {
    s16 outBytePos;
    s16 outBitPos;

    func_80067E78_68A78(bitPos, &outBytePos, &outBitPos);
    D_800F8C60.unk_25[outBytePos] &= ~(1 << outBitPos);
}

s16 func_80068040_68C40(s16 arg0) {
    s16 sp10;
    s16 sp12;

    func_80067E78_68A78(arg0, &sp10, &sp12);
    return D_800F8C60.unk_25[sp10] & (1 << sp12);
}

void func_80068088_68C88(s16 arg0, u16 arg1) {
    if (_CheckFlag(0x15) == 0) {
        D_800F8C60.mgRecord[arg0] = arg1;
    }
}

u16 func_800680D4_68CD4(s16 arg0) {
    return D_800F8C60.mgRecord[arg0];
}

void func_800680EC_68CEC(s16 arg0) {
    GwSystem.current_board_index = arg0;
}

u8 *func_800680F8_68CF8(s16 board) {
    if (board < 0) {
        board = GwSystem.current_board_index;
    }
    return D_800F8C60.boardRecord[board];
}

INCLUDE_ASM("asm/nonmatchings/68990", func_80068128_68D28);

void func_80068150_68D50(s16 board) {
    u16 *record = (u16 *)func_800680F8_68CF8(board);
    u16 flags;
    u16 num;

    if (board < 0) {
        board = GwSystem.current_board_index;
    }
    if (board < 8) {
        flags = *record & 0xFC00;
        num = *record & 0x3FF;
        if (++num >= 1000) {
            num = 999;
        }
        *record = num | flags;
    }
}

void func_800681D8_68DD8(s16 board, s16 character) {
    u8 *record = func_800680F8_68CF8(board);

    if (board < 0) {
        board = GwSystem.current_board_index;
    }
    if (board < 8) {
        record += character;
        if (record[2] < 99) {
            record[2]++;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/68990", func_80068268_68E68);

INCLUDE_ASM("asm/nonmatchings/68990", func_800682A4_68EA4);

INCLUDE_ASM("asm/nonmatchings/68990", func_800682E0_68EE0);

void func_80068320_68F20(void) {
}

s32 _CheckFlag(s32 arg0) {
    return D_800F8CD8[arg0 / 8] & (1 << (arg0 % 8));
}

void _SetFlag(s32 input) {
    s32 adjustedInput;
    s32 byteIndex;
    s32 bitIndex;

    // Adjust input if negative to handle division by 8 correctly
    if (input < 0) {
        adjustedInput = input + 7;
    } else {
        adjustedInput = input;
    }
    
    // Calculate the byte index in the array
    byteIndex = adjustedInput >> 3; // Same as dividing by 8
    
    // Temporary variable to handle bit position calculation
    bitIndex = input;
    
    if (input < 0) {
        bitIndex = input + 7;
    }
    
    // Calculate the bit position within the byte
    bitIndex = bitIndex >> 3 << 3;
    
    // Set the specific bit in the byte at byteIndex
    D_800F8CD8[byteIndex] = D_800F8CD8[byteIndex] | (1 << (input - (bitIndex)));
}

void _ClearFlag(s32 input) {
    s32 adjustedInput;
    s32 byteIndex;
    s32 bitIndex;

    // Adjust input if negative to handle division by 8 correctly
    if (input < 0) {
        adjustedInput = input + 7;
    } else {
        adjustedInput = input;
    }
    
    // Calculate the byte index in the array
    byteIndex = adjustedInput >> 3; // Same as dividing by 8
    
    // Temporary variable to handle bit position calculation
    bitIndex = input;
    
    if (input < 0) {
        bitIndex = input + 7;
    }
    
    // Calculate the bit position within the byte
    bitIndex = bitIndex >> 3 << 3;
    
    // Set the specific bit in the byte at byteIndex
    D_800F8CD8[byteIndex] = D_800F8CD8[byteIndex] & ~(1 << (input - (bitIndex)));
}

void func_80068410_69010(void) {
    if (HuGetPadInserted(0) != FALSE) {
        D_800E2040_E2C40 = TRUE;
        return;
    }
    D_800E2040_E2C40 = FALSE;
}

s32 func_80068448_69048(void) {
    return D_800E2040_E2C40;
}
