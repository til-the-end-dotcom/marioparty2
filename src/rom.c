/*
 * Copies data from the cartridge to RAM.
 *
 * Mario Party 3: src/rom.c.
 */
#include "common.h"
#include "rom.h"

#define DMA_BLOCK_SIZE 0x4000

extern OSMesgQueue HuRomDmaMesgQ;
extern OSMesgQueue HuRomPiMesgQ;
extern void* HuRomPiMesgBuf;
extern void* HuRomDmaMesgBuf;

// Start the PI manager and get the cartridge handle.
void dmaInit(void) {
    osCreatePiManager(OS_PRIORITY_PIMGR, &HuRomPiMesgQ, &HuRomPiMesgBuf, 0x2A);
    dmaPiHandle = osCartRomInit();
    osCreateMesgQueue(&HuRomDmaMesgQ, &HuRomDmaMesgBuf, 0xA);
}

// Start one DMA transfer. Mario Party 3: dmaStart
s32 HuStartDma(OSIoMesg * msg, u8 pri, s32 direction, u32 src, u8 *dest, u32 size, OSMesgQueue * retQueue) {
    msg->hdr.pri = pri;
    msg->hdr.retQueue = retQueue;
    msg->dramAddr = dest;
    msg->devAddr = src;
    msg->size = size;
    return osEPiStartDma(dmaPiHandle, msg, direction);
}

// Read from ROM into RAM in blocks of up to 16 KB, and wait for it.
s32 dmaRead(void *src, void *dest, s32 size)
{
    OSIoMesg msg;
    s32 curBlockOffset;
    u32 curBlockSize;
    s32 err;

    osInvalDCache(dest, OS_DCACHE_ROUNDUP_SIZE(size));

    curBlockOffset = 0;
    while (size > 0)
    {
        curBlockSize = size;
        if (size > DMA_BLOCK_SIZE) {
            curBlockSize = DMA_BLOCK_SIZE;
        }
        err = HuStartDma(&msg, OS_MESG_PRI_NORMAL, OS_READ, (u32)src + curBlockOffset, (u8 *)dest + curBlockOffset, curBlockSize, &HuRomDmaMesgQ);

        if (err != 0) {
            return err;
        }

        osRecvMesg(&HuRomDmaMesgQ, NULL, OS_MESG_BLOCK);
        size -= DMA_BLOCK_SIZE;
        curBlockOffset += DMA_BLOCK_SIZE;
    }
    return err;
}

// Like dmaRead, for code: the instruction cache is invalidated too. Mario Party 3: dmaReadOvl
s32 HuRomDmaCodeRead(void *src, void *dest, s32 size)
{
    OSIoMesg msg;
    s32 curBlockOffset;
    u32 curBlockSize;
    s32 err;

    osInvalICache(dest, OS_DCACHE_ROUNDUP_SIZE(size));
    osInvalDCache(dest, OS_DCACHE_ROUNDUP_SIZE(size));

    curBlockOffset = 0;
    while (size > 0)
    {
        curBlockSize = size;
        if (size > DMA_BLOCK_SIZE) {
            curBlockSize = DMA_BLOCK_SIZE;
        }
        err = HuStartDma(&msg, OS_MESG_PRI_NORMAL, OS_READ, (u32)src + curBlockOffset, (u8 *)dest + curBlockOffset, curBlockSize, &HuRomDmaMesgQ);

        if (err != 0) {
            return err;
        }

        osRecvMesg(&HuRomDmaMesgQ, NULL, OS_MESG_BLOCK);
        size -= DMA_BLOCK_SIZE;
        curBlockOffset += DMA_BLOCK_SIZE;
    }
    return err;
}
