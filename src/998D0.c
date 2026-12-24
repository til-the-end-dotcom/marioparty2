/* libleo (64DD disk drive): LeoBootGame, starts the game on a disk. Mario Party 3: src/72750.c. */
#include "ultra64.h"
#include "PR/leo_internal.h"
#include "PR/rcp.h"
#include "engine/siman.h"

/*
 * libleo's boot code. LeoBootGame changes the third and the fourth byte of every word of the two functions after it by
 * a key before it calls them. The key is the byte sum of __LeoBootGame2's address.
 */

#define LOADER_SIZE 0x13C
#define BOOT_SIZE 0x344
#define JUMP_SIZE 0x50

void __LeoBootGame2(void *entry);
void __LeoBootGame3(void *entry);

void LeoBootGame(void *entry) {
    u8 *p;
    u32 i;
    u8 key;

    key = ((((u32)__LeoBootGame2 & 0xFF000000) >> 24) + (((u32)__LeoBootGame2 & 0xFF0000) >> 16) +
           (((u32)__LeoBootGame2 & 0xFF00) >> 8) + ((u32)__LeoBootGame2 & 0xFF)) & 0xFF;

    p = (u8 *)__LeoBootGame2;
    for (i = 0; i < BOOT_SIZE; i += 4) {
        p[2] -= key;
        p[3] += key;
        p += 4;
    }
    osWritebackDCacheAll();
    osInvalICache((void *)__LeoBootGame2, BOOT_SIZE);

    p = (u8 *)__LeoBootGame3;
    for (i = 0; i < JUMP_SIZE; i += 4) {
        p[2] -= key;
        p[3] += key;
        p += 4;
    }
    osWritebackDCacheAll();
    osInvalICache((void *)__LeoBootGame3, JUMP_SIZE);

    __LeoBootGame2(entry);
}

/*
 * Quiet the hardware, copy the new program's first 0x100 bytes over in scrambled order and back, wipe the
 * loader, the RSP memories and this function, then jump to the new entry point.
 */
void __LeoBootGame2(void *entry) {
    u32 j;
    vu32 *p;
    s32 i = 0;
    u8 buf[0x100];
    u8 *code = entry;

    bzero((void *)LeoBootGame, LOADER_SIZE);
    osWritebackDCache((void *)LeoBootGame, LOADER_SIZE);
    __osSetSR(SR_CU1 | SR_CU0);
    if (_osPreNMI != 0) {
        while (1) {
        }
    }

    *(vu8 *)0xA0000010 = (LEO_country_code & 0xFF000000) >> 24;
    while (!IO_READ(SP_STATUS_REG) & SP_STATUS_HALT) {
    }
    IO_WRITE(SP_STATUS_REG, SP_SET_HALT | SP_CLR_INTR);
    while (i < 0x50) {
        buf[(i * 17) % 256] = code[i];
        i++;
    }
    while (IO_READ(SP_DMA_BUSY_REG) & 1) {
    }
    IO_WRITE(PI_STATUS_REG, PI_SET_RESET | PI_CLR_INTR);
    while (i < 0xAA) {
        buf[(i * 17) % 256] = code[i];
        i++;
    }
    while (IO_READ(VI_CURRENT_REG) > 10) {
    }
    IO_WRITE(VI_INTR_REG, 0x3FF);
    IO_WRITE(VI_H_START_REG, 0);
    IO_WRITE(VI_CURRENT_REG, 0);
    *(vu8 *)0xA0000190 = LEO_country_code & 0xFF;
    IO_WRITE(AI_DRAM_ADDR_REG, 0);
    IO_WRITE(AI_LEN_REG, 0);
    while (i < 0x100) {
        buf[(i * 17) % 256] = code[i];
        i++;
    }
    bcopy(buf, code, 0x100);

    *(vu8 *)0xA0000110 = (LEO_country_code & 0xFF00) >> 8;
    __osSetCause(0);
    __osSetCount(0);
    __osSetCompare(0);
    IO_WRITE(SP_STATUS_REG, SP_SET_HALT | SP_CLR_BROKE | SP_CLR_INTR | SP_CLR_SSTEP | SP_CLR_INTR_BREAK | SP_CLR_SIG0 |
                                SP_CLR_SIG1 | SP_CLR_SIG2 | SP_CLR_SIG3 | SP_CLR_SIG4 | SP_CLR_SIG5 | SP_CLR_SIG6 |
                                SP_CLR_SIG7);
    *(vu8 *)0xA0000090 = (LEO_country_code & 0xFF0000) >> 16;
    IO_WRITE(MI_INTR_MASK_REG, 0);
    IO_WRITE(SI_STATUS_REG, 0);
    IO_WRITE(AI_STATUS_REG, 0);
    IO_WRITE(MI_MODE_REG, MI_CLR_DP_INTR);
    IO_WRITE(PI_STATUS_REG, PI_CLR_INTR);
    osResetType = 2;

    p = (vu32 *)PHYS_TO_K1(SP_IMEM_START);
    for (j = 0; j < 0x100; j++) {
        *p = 0;
        p++;
    }
    p = (vu32 *)PHYS_TO_K1(SP_DMEM_START);
    for (j = 0; j < 0x100; j++) {
        *p = 0;
        p++;
    }

    bzero((void *)__LeoBootGame2, 0x304);
    osWritebackDCache((void *)__LeoBootGame2, 0x304);
    __LeoBootGame3(code);
}
