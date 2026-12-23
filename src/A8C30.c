#include "common.h"
#include "types.h"

typedef struct {
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 address;
    u8 data[8];
} __OSContEepromFormat;

#define OS_IM_RCP 0x401

extern u8 D_800FC8B0_FD4B0[];
extern s32 D_800FC8EC_FD4EC;
extern u32 D_800CF0B0_CFCB0;

void func_800A81C8_A8DC8(u8 address);

INCLUDE_ASM("asm/nonmatchings/A8C30", osEepromRead);

void func_800A81C8_A8DC8(u8 address) {
    u8 *ptr = (u8 *)&D_800FC8B0_FD4B0;
    __OSContEepromFormat eepromformat;
    int i;

    D_800FC8EC_FD4EC = 1;
    eepromformat.txsize = 2;
    eepromformat.rxsize = 8;
    eepromformat.cmd = 4;
    eepromformat.address = address;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    *(__OSContEepromFormat *)ptr = eepromformat;
    ptr += sizeof(__OSContEepromFormat);
    *ptr = 0xFE;
}

void __osSetGlobalIntMask(u32 mask) {
    register u32 saveMask = __osDisableInt();

    D_800CF0B0_CFCB0 |= mask;
    __osRestoreInt(saveMask);
}

void __osResetGlobalIntMask(u32 mask) {
    register u32 saveMask = __osDisableInt();

    D_800CF0B0_CFCB0 &= ~(mask & ~OS_IM_RCP);
    __osRestoreInt(saveMask);
}
