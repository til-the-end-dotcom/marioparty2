/* libultra: io/epirawwrite.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/piint.h"

// Libultra __osEPiRawWriteIo.
s32 __osEPiRawWriteIo(OSPiHandle *pihandle, u32 devAddr, u32 data) {
    register u32 stat;
    register u32 domain;

    stat = IO_READ(PI_STATUS_REG);
    while (stat & (PI_STATUS_IO_BUSY | PI_STATUS_DMA_BUSY)) {
        stat = IO_READ(PI_STATUS_REG);
    }
    domain = pihandle->domain;
    if (__osCurrentHandle[domain]->type != pihandle->type) {
        OSPiHandle *cHandle = __osCurrentHandle[domain];

        if (domain == 0) {
            if (cHandle->latency != pihandle->latency) {
                IO_WRITE(PI_BSD_DOM1_LAT_REG, pihandle->latency);
            }
            if (cHandle->pageSize != pihandle->pageSize) {
                IO_WRITE(PI_BSD_DOM1_PGS_REG, pihandle->pageSize);
            }
            if (cHandle->relDuration != pihandle->relDuration) {
                IO_WRITE(PI_BSD_DOM1_RLS_REG, pihandle->relDuration);
            }
            if (cHandle->pulse != pihandle->pulse) {
                IO_WRITE(PI_BSD_DOM1_PWD_REG, pihandle->pulse);
            }
        } else {
            if (cHandle->latency != pihandle->latency) {
                IO_WRITE(PI_BSD_DOM2_LAT_REG, pihandle->latency);
            }
            if (cHandle->pageSize != pihandle->pageSize) {
                IO_WRITE(PI_BSD_DOM2_PGS_REG, pihandle->pageSize);
            }
            if (cHandle->relDuration != pihandle->relDuration) {
                IO_WRITE(PI_BSD_DOM2_RLS_REG, pihandle->relDuration);
            }
            if (cHandle->pulse != pihandle->pulse) {
                IO_WRITE(PI_BSD_DOM2_PWD_REG, pihandle->pulse);
            }
        }
        cHandle->type = pihandle->type;
        cHandle->latency = pihandle->latency;
        cHandle->pageSize = pihandle->pageSize;
        cHandle->relDuration = pihandle->relDuration;
        cHandle->pulse = pihandle->pulse;
    }
    IO_WRITE(pihandle->baseAddress | devAddr, data);
    return 0;
}
