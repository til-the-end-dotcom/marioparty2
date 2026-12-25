/* libleo (64DD disk drive): LeoDriveExist, checks whether a drive is connected. */
#include "ultra64.h"
#include "PR/os_internal.h"
#include "PR/rcp.h"
#include "PR/piint.h"


// Checks whether a disk drive is connected.
s32 LeoDriveExist(void) {
    u32 data;
    register u32 stat;
    register u32 lat;
    register u32 pgs;
    register u32 rls;
    register u32 pwd;

    __osPiGetAccess();
    stat = IO_READ(PI_STATUS_REG);
    while (stat & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        stat = IO_READ(PI_STATUS_REG);
    }
    lat = IO_READ(PI_BSD_DOM1_LAT_REG);
    pgs = IO_READ(PI_BSD_DOM1_PGS_REG);
    rls = IO_READ(PI_BSD_DOM1_RLS_REG);
    pwd = IO_READ(PI_BSD_DOM1_PWD_REG);
    IO_WRITE(PI_BSD_DOM1_LAT_REG, 0xFF);
    IO_WRITE(PI_BSD_DOM1_PGS_REG, 0);
    IO_WRITE(PI_BSD_DOM1_RLS_REG, 3);
    IO_WRITE(PI_BSD_DOM1_PWD_REG, 0xFF);
    data = *(vu32 *)0xA6001010;
    IO_WRITE(PI_BSD_DOM1_LAT_REG, lat);
    IO_WRITE(PI_BSD_DOM1_PGS_REG, pgs);
    IO_WRITE(PI_BSD_DOM1_RLS_REG, rls);
    IO_WRITE(PI_BSD_DOM1_PWD_REG, pwd);
    __osPiRelAccess();
    if (data == 0x2129FFF8) {
        return 1;
    }
    return 0;
}
