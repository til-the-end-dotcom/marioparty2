/* libultra: io/cartrominit.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/piint.h"
#include "PR/os_internal_reg.h"
extern s32 __osCartRomFirstF;
extern OSPiHandle __CartRomHandle;

OSPiHandle *osCartRomInit(void) {
    u32 value = 0;
    u32 saveMask;
    register u32 stat;
    u32 latency;
    u32 pulse;
    u32 pageSize;
    u32 relDuration;

    __osPiGetAccess();
    if (!__osCartRomFirstF) {
        __osPiRelAccess();
        return &__CartRomHandle;
    }
    __osCartRomFirstF = 0;
    __CartRomHandle.type = 0;
    __CartRomHandle.baseAddress = 0xB0000000;
    __CartRomHandle.domain = 0;
    __CartRomHandle.speed = 0;
    bzero(&__CartRomHandle.transferInfo, sizeof(__OSTranxInfo));
    stat = IO_READ(PI_STATUS_REG);
    while (stat & (PI_STATUS_IO_BUSY | PI_STATUS_DMA_BUSY)) {
        stat = IO_READ(PI_STATUS_REG);
    }
    latency = IO_READ(PI_BSD_DOM1_LAT_REG);
    pageSize = IO_READ(PI_BSD_DOM1_PGS_REG);
    relDuration = IO_READ(PI_BSD_DOM1_RLS_REG);
    pulse = IO_READ(PI_BSD_DOM1_PWD_REG);
    IO_WRITE(PI_BSD_DOM1_LAT_REG, 0xFF);
    IO_WRITE(PI_BSD_DOM1_PGS_REG, 0);
    IO_WRITE(PI_BSD_DOM1_RLS_REG, 3);
    IO_WRITE(PI_BSD_DOM1_PWD_REG, 0xFF);
    value = IO_READ(__CartRomHandle.baseAddress);
    IO_WRITE(PI_BSD_DOM1_LAT_REG, latency);
    IO_WRITE(PI_BSD_DOM1_PGS_REG, pageSize);
    IO_WRITE(PI_BSD_DOM1_RLS_REG, relDuration);
    IO_WRITE(PI_BSD_DOM1_PWD_REG, pulse);
    __CartRomHandle.latency = value & 0xFF;
    __CartRomHandle.pageSize = (value >> 16) & 0xF;
    __CartRomHandle.relDuration = (value >> 20) & 0xF;
    __CartRomHandle.pulse = (value >> 8) & 0xFF;
    saveMask = __osDisableInt();
    __CartRomHandle.next = __osPiTable;
    __osPiTable = &__CartRomHandle;
    __osRestoreInt(saveMask);
    __osPiRelAccess();
    return &__CartRomHandle;
}
