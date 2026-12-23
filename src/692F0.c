#include "common.h"
#include "game/gamework_data.h"
#include "types.h"

s32 dmaRead(u32 src, u8 *dest, s32 size);
void func_80067D90_68990(void);
void func_8001CA48_1D648(void);
void func_800689A0_695A0(void);
void func_80068A20_69620(void);
void func_8006877C_6937C(void);

extern u32 D_800E2060_E2C60;
extern s32 D_800E2064_E2C64;
extern u32 *D_800E2068_E2C68;
extern s32 D_800E206C_E2C6C;

extern u8 D_800E2050_E2C50;
extern s8 D_800CCFBF_CDBBF;
extern u8 D_800F8CE0_F98E0[];
s32 func_8001AEDC_1BADC(void *);
s32 func_8001B078_1BC78(u16, void *, s16);

s32 func_800686F0_692F0(void) {
    s32 stick = D_800FC9E0_FD5E0[gPlayers[0].port] & 0xF00;

    return D_800F6098_F6C98[gPlayers[0].port] | stick;
}

u16 func_80068720_69320(void) {
    return GetSaveFileChecksum(0, 0x1F0);
}

u16 func_80068744_69344(void) {
    u16 checksum = 0;

    if (D_800E2050_E2C50 != 0) {
        func_8001B078_1BC78(0x1F0, &checksum, 2);
    }
    return checksum;
}

void func_8006877C_6937C(void) {
    u16 checksum = func_80068720_69320();

    if (D_800E2050_E2C50 != 0) {
        func_8001AFD8_1BBD8(0x1F0, &checksum, 2);
    }
}

void func_800687B8_693B8(void) {
    func_80067D90_68990();
    func_8001CA48_1D648();
    D_800F8C60.unk_70 = 300;
    func_800689A0_695A0();
    func_80068A20_69620();
    func_8006877C_6937C();
}

s32 func_800687FC_693FC(void) {
    s32 status;
    s32 i;
    s32 error;

    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 1) {
            break;
        }
    }
    if (i == 4) {
        D_800CCFBF_CDBBF = 1;
    }
    error = func_8001AEDC_1BADC(&status);
    if (error != 0) {
        D_800E2050_E2C50 = 0;
    } else {
        D_800E2050_E2C50 = 1;
    }
    if (D_800E2050_E2C50 != 0) {
        error = func_8001B078_1BC78(0, &D_800F8C60, 0xC4);
        error |= func_8001B078_1BC78(0xC4, gPlayers, 0x104);
        error |= func_8001B078_1BC78(0x1C8, &GwSystem, sizeof(GW_SYSTEM));
    }
    GwSystem.chosenMinigameIndex = 0;
    if (error == 0) {
        if (func_80068744_69344() != func_80068720_69320()) {
            error = 1;
        }
    }
    if (D_800F8C60.unk_00 != 5 || error != 0) {
        func_800687B8_693B8();
    }
    if (_CheckFlag(2) != 0) {
        func_8000EA88_F688(0);
    } else {
        func_8000EA88_F688(1);
    }
    return D_800F8C60.unk_00 == 5 && error != 0;
}

void func_80068964_69564(void) {
    if (D_800E2050_E2C50 != 0) {
        func_8001AFD8_1BBD8(0, &D_800F8C60, 0x80);
    }
    func_8006877C_6937C();
}

void func_800689A0_695A0(void) {
    if (_CheckFlag(0) != 0) {
        _ClearFlag(0x40);
        if (D_800E2050_E2C50 != 0) {
            func_8001AFD8_1BBD8(0, &D_800F8C60, 0xC4);
        }
    } else {
        if (D_800E2050_E2C50 != 0) {
            func_8001AFD8_1BBD8(0, &D_800F8C60, 0x80);
        }
    }
    _ClearFlag(0);
    func_8006877C_6937C();
}

void func_80068A20_69620(void) {
    if (D_800E2050_E2C50 != 0) {
        func_8001AFD8_1BBD8(0, &D_800F8C60, 0xC4);
        func_8001AFD8_1BBD8(0xC4, gPlayers, 0x104);
        func_8001AFD8_1BBD8(0x1C8, &GwSystem, sizeof(GW_SYSTEM));
    }
    func_8006877C_6937C();
}

void func_80068A84_69684(void) {
    if (D_800E2050_E2C50 != 0) {
        func_8001B078_1BC78(0x80, D_800F8CE0_F98E0, 0x44);
        func_8001B078_1BC78(0xC4, gPlayers, 0x104);
        func_8001B078_1BC78(0x1C8, &GwSystem, sizeof(GW_SYSTEM));
    }
}

s16 func_80068AE0_696E0(s16 win) {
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
    func_8008D59C_8E19C(win, mask);
    return i;
}

// string directory table size

void func_80068B80_69780(u32 stringsRomPtr) {
    s32 stringDirTableSize;
    u32 *stringDirTable;
    u32 *stringsHeader;

    D_800E2060_E2C60 = stringsRomPtr;
    stringsHeader = HuMemMemoryAllocPerm(16);
    dmaRead(stringsRomPtr, (u8 *)stringsHeader, 16);
    D_800E2064_E2C64 = *stringsHeader;
    HuMemMemoryFreePerm(stringsHeader);
    stringDirTableSize = D_800E2064_E2C64 * 4;
    D_800E206C_E2C6C = stringDirTableSize;
    stringDirTable = HuMemMemoryAllocPerm(stringDirTableSize);
    D_800E2068_E2C68 = stringDirTable;
    dmaRead(stringsRomPtr + 4, (u8 *)stringDirTable, D_800E206C_E2C6C);
}

void func_80068C14_69814(u32 ptr) {
    D_800E2060_E2C60 = ptr;
    dmaRead(ptr + 4, (u8 *)D_800E2068_E2C68, D_800E206C_E2C6C);
}

typedef struct StringDirInfo {
    /* 0x00 */ u32 romAddr;
    /* 0x04 */ u16 size;
} StringDirInfo;

void func_80068C48_69848(s32 arg0, StringDirInfo *arg1) {
    u32 romAddr;
    u16 *header;

    header = HuMemMemoryAllocPerm(16);
    romAddr = D_800E2060_E2C60 + D_800E2068_E2C68[arg0];
    arg1->romAddr = romAddr;
    dmaRead(romAddr, (u8 *)header, 16);
    arg1->romAddr = arg1->romAddr + 2;
    arg1->size = header[0];
    HuMemMemoryFreePerm(header);
}

void *func_80068CD4_698D4(s32 arg0) {
    StringDirInfo info;
    u8 *data;

    func_80068C48_69848(arg0, &info);
    data = HuMemMemoryAllocPerm(info.size);
    if (data != NULL) {
        dmaRead(info.romAddr, data, info.size);
    }
    return data;
}

void func_80068D24_69924(void *ptr) {
    if (ptr != NULL) {
        HuMemMemoryFreePerm(ptr);
    }
}
