/*
 * Board: saving and loading a game in progress in the EEPROM, and reading strings from the message
 * archive (HuStr).
 */
#include "common.h"
#include "game/gamework_data.h"
#include "types.h"
#include "game/save.h"
#include "rom.h"
#include "game/sysflag.h"

typedef struct StringDirInfo {
    /* 0x00 */ u8 *romAddr;
    /* 0x04 */ u16 size;
} StringDirInfo;

extern u8 *messDataRomAddr; // strings ROM pointer
extern s32 messDirNum; // string directory count
extern u32 *messDirTable; // string directory table
extern s32 messDirTableSize; // string directory table size

extern u8 mbSaveEepromF; // there is a usable EEPROM; without it saving does nothing
extern u8 mbSaveBuf[];

void MBSaveChecksumWrite(void);

// Buttons of the first player, with the stick as d-pad.
s32 MBSavePadGet(void) {
    s32 stick = ContBtnRep[gPlayers[0].port] & (U_JPAD | D_JPAD | L_JPAD | R_JPAD);

    return ContBtnDown[gPlayers[0].port] | stick;
}

// Checksum of the saved data.
u16 MBSaveChecksumCalc(void) {
    return GetSaveFileChecksum(0, 0x1F0);
}

// Reads the checksum from the EEPROM.
u16 MBSaveChecksumRead(void) {
    u16 checksum = 0;

    if (mbSaveEepromF != 0) {
        ReadEepromData(0x1F0, &checksum, 2);
    }
    return checksum;
}

// Writes the checksum to the EEPROM.
void MBSaveChecksumWrite(void) {
    u16 checksum = MBSaveChecksumCalc();

    if (mbSaveEepromF != 0) {
        WriteEepromData(0x1F0, &checksum, 2);
    }
}

// Sets the game data to its defaults and saves it.
void MBSaveInitData(void) {
    GWInit();
    GWInitSaveData();
    GwCommon.totalCoins = 300;
    MBSaveCommonWrite();
    MBSaveBoardWrite();
    MBSaveChecksumWrite();
}

// Looks for the EEPROM and checks its data.
s32 MBSaveInitCheck(void) {
    s8 isNew;
    s32 i;
    s32 error;

    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 1) {
            break;
        }
    }
    if (i == 4) {
        slInitF = 1;
    }
    error = InitEeprom(&isNew);
    if (error != 0) {
        mbSaveEepromF = 0;
    } else {
        mbSaveEepromF = 1;
    }
    if (mbSaveEepromF != 0) {
        error = ReadEepromData(0, &GwCommon, sizeof(GwCommon));
        error |= ReadEepromData(0xC4, gPlayers, 0x104);
        error |= ReadEepromData(0x1C8, &GwSystem, sizeof(GW_SYSTEM));
    }
    GwSystem.chosenMinigameIndex = 0;
    if (error == 0) {
        if (MBSaveChecksumRead() != MBSaveChecksumCalc()) {
            error = 1;
        }
    }
    if (GwCommon.saveVersion != 5 || error != 0) {
        MBSaveInitData();
    }
    if (_CheckFlag(FLAG_STEREO) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
    return GwCommon.saveVersion == 5 && error != 0;
}

// Saves the settings and records.
void MBSaveSettingsWrite(void) {
    if (mbSaveEepromF != 0) {
        WriteEepromData(0, &GwCommon, 0x80);
    }
    MBSaveChecksumWrite();
}

// Saves the settings and records. All flags are saved only together with a board game, otherwise just the first 8 bytes of them.
void MBSaveCommonWrite(void) {
    if (_CheckFlag(FLAG_BOARD_SAVED) != 0) {
        _ClearFlag(FLAG_BOARD_SAVE_EXISTS);
        if (mbSaveEepromF != 0) {
            WriteEepromData(0, &GwCommon, sizeof(GwCommon));
        }
    } else {
        if (mbSaveEepromF != 0) {
            WriteEepromData(0, &GwCommon, 0x80);
        }
    }
    _ClearFlag(FLAG_BOARD_SAVED);
    MBSaveChecksumWrite();
}

// Saves the settings, the four players and the state of the game.
void MBSaveBoardWrite(void) {
    if (mbSaveEepromF != 0) {
        WriteEepromData(0, &GwCommon, sizeof(GwCommon));
        WriteEepromData(0xC4, gPlayers, 0x104);
        WriteEepromData(0x1C8, &GwSystem, sizeof(GW_SYSTEM));
    }
    MBSaveChecksumWrite();
}

// Loads what MBSaveBoardWrite saved.
void MBSaveBoardRead(void) {
    if (mbSaveEepromF != 0) {
        ReadEepromData(0x80, mbSaveBuf, 0x44);
        ReadEepromData(0xC4, gPlayers, 0x104);
        ReadEepromData(0x1C8, &GwSystem, sizeof(GW_SYSTEM));
    }
}

// Lets the first connected controller answer a window. Returns its number.
s16 MBSaveWinPadSet(s16 win) {
    s16 mask = 1;
    s16 i;

    for (i = 0; i < 4; i++, mask <<= 1) {
        if (HuGetPadInserted(i) != 0) {
            break;
        }
    }
    if (i == 4) {
        i = 0;
    }
    HuWinPadMaskSet(win, mask);
    return i;
}

// Read the directory table of the string data at this ROM address.
void HuStrInit(u8 *stringsRomPtr) {
    s32 stringDirTableSize;
    u32 *stringDirTable;
    u32 *stringsHeader;

    messDataRomAddr = stringsRomPtr;
    stringsHeader = HuMemMemoryAllocPerm(16);
    dmaRead(stringsRomPtr, stringsHeader, 16);
    messDirNum = *stringsHeader;
    HuMemMemoryFreePerm(stringsHeader);
    stringDirTableSize = messDirNum * 4;
    messDirTableSize = stringDirTableSize;
    stringDirTable = HuMemMemoryAllocPerm(stringDirTableSize);
    messDirTable = stringDirTable;
    dmaRead(stringsRomPtr + 4, stringDirTable, messDirTableSize);
}

// Switch to another string data (for example another language) and reread the table.
void HuStrReload(u8 *ptr) {
    messDataRomAddr = ptr;
    dmaRead(ptr + 4, messDirTable, messDirTableSize);
}

// Get the ROM address, size and compression type of one string directory.
void HuStrDirInfoGet(s32 dir, StringDirInfo *info) {
    u8 *romAddr;
    u16 *header;

    header = HuMemMemoryAllocPerm(16);
    romAddr = messDataRomAddr + messDirTable[dir];
    info->romAddr = romAddr;
    dmaRead(romAddr, header, 16);
    info->romAddr = info->romAddr + 2;
    info->size = header[0];
    HuMemMemoryFreePerm(header);
}

// Return a newly allocated copy of the string with this id, or NULL. Free it with HuStrFree.
void *HuStrRead(s32 strId) {
    StringDirInfo info;
    u8 *data;

    HuStrDirInfoGet(strId, &info);
    data = HuMemMemoryAllocPerm(info.size);
    if (data != NULL) {
        dmaRead(info.romAddr, data, info.size);
    }
    return data;
}

// Free a string returned by HuStrRead.
void HuStrFree(void *ptr) {
    if (ptr != NULL) {
        HuMemMemoryFreePerm(ptr);
    }
}
