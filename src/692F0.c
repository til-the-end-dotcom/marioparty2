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

INCLUDE_ASM("asm/nonmatchings/692F0", func_800686F0_692F0);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068720_69320);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068744_69344);

INCLUDE_ASM("asm/nonmatchings/692F0", func_8006877C_6937C);

void func_800687B8_693B8(void) {
    func_80067D90_68990();
    func_8001CA48_1D648();
    D_800F8C60.unk_70 = 300;
    func_800689A0_695A0();
    func_80068A20_69620();
    func_8006877C_6937C();
}

INCLUDE_ASM("asm/nonmatchings/692F0", func_800687FC_693FC);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068964_69564);

INCLUDE_ASM("asm/nonmatchings/692F0", func_800689A0_695A0);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068A20_69620);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068A84_69684);

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068AE0_696E0);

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

INCLUDE_ASM("asm/nonmatchings/692F0", func_80068CD4_698D4);

void func_80068D24_69924(void *ptr) {
    if (ptr != NULL) {
        HuMemMemoryFreePerm(ptr);
    }
}
