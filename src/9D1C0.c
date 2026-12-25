/* libultra: io/driverominit.c. */
#include "ultra64.h"
#include "PR/os_internal.h"
#include "PR/rcp.h"
#include "PR/piint.h"

extern OSPiHandle DriveRomHandle;

OSPiHandle *osDriveRomInit(void) {
    static s32 driveRomFirstF = 1;
    u32 value = 0;
    u32 saveMask;
    register u32 stat;
    register u32 lat;
    register u32 pgs;
    register u32 rls;
    register u32 pwd;

    __osPiGetAccess();
    if (!driveRomFirstF) {
        __osPiRelAccess();
        return &DriveRomHandle;
    }
    driveRomFirstF = 0;
    DriveRomHandle.type = 1;
    DriveRomHandle.baseAddress = 0xA6000000;
    DriveRomHandle.domain = 0;
    DriveRomHandle.speed = 0;
    bzero(&DriveRomHandle.transferInfo, sizeof(__OSTranxInfo));
    while (stat = IO_READ(PI_STATUS_REG), stat & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    lat = IO_READ(PI_BSD_DOM1_LAT_REG);
    pgs = IO_READ(PI_BSD_DOM1_PGS_REG);
    rls = IO_READ(PI_BSD_DOM1_RLS_REG);
    pwd = IO_READ(PI_BSD_DOM1_PWD_REG);
    IO_WRITE(PI_BSD_DOM1_LAT_REG, 0xFF);
    IO_WRITE(PI_BSD_DOM1_PGS_REG, 0);
    IO_WRITE(PI_BSD_DOM1_RLS_REG, 3);
    IO_WRITE(PI_BSD_DOM1_PWD_REG, 0xFF);
    value = IO_READ(DriveRomHandle.baseAddress);
    DriveRomHandle.latency = value & 0xFF;
    DriveRomHandle.pageSize = (value >> 16) & 0xF;
    DriveRomHandle.relDuration = (value >> 20) & 0xF;
    DriveRomHandle.pulse = (value >> 8) & 0xFF;
    IO_WRITE(PI_BSD_DOM1_LAT_REG, lat);
    IO_WRITE(PI_BSD_DOM1_PGS_REG, pgs);
    IO_WRITE(PI_BSD_DOM1_RLS_REG, rls);
    IO_WRITE(PI_BSD_DOM1_PWD_REG, pwd);
    saveMask = __osDisableInt();
    DriveRomHandle.next = __osPiTable;
    __osPiTable = &DriveRomHandle;
    __osRestoreInt(saveMask);
    __osPiRelAccess();
    return &DriveRomHandle;
}
