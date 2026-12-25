/* libultra: os/getmemsize.c and os/initialize.c. Mario Party 3: src/2.0L. */
#include "common.h"
#include "types.h"
#include "PR/os_internal_reg.h"
#include "PR/os_internal_rsp.h"
#include "PR/piint.h"
#include "PR/osint.h"

typedef struct {
    u32 inst1;
    u32 inst2;
    u32 inst3;
    u32 inst4;
} __osExceptionVector;

extern u32 __osFinalrom;
extern __osExceptionVector __osExceptionPreamble[];
extern u64 __osClockRate;

void createSpeedParam(void);

// Libultra osGetMemSize.
u32 osGetMemSize(void) {
    vu32 *ptr;
    u32 size = 0x400000;
    u32 data0;
    u32 data1;

    while (size < 0x800000) {
        ptr = (vu32 *)(0xA0000000 + size);
        data0 = *ptr;
        data1 = ptr[0x100000 / 4 - 1];
        *ptr ^= ~0;
        ptr[0x100000 / 4 - 1] ^= ~0;
        if ((*ptr != (data0 ^ ~0)) || (ptr[0x100000 / 4 - 1] != (data1 ^ ~0))) {
            return size;
        }
        *ptr = data0;
        ptr[0x100000 / 4 - 1] = data1;
        size += 0x100000;
    }
    return size;
}

void __osInitialize_common(void) {
    u32 pifdata;

    __osFinalrom = 1;
    __osSetSR(__osGetSR() | 0x20000000);
    __osSetFpcCsr(0x01000800);
    __osSetWatchLo(0x04900000);
    while (__osSpRawReadIo(0x1FC007FC, &pifdata)) {
    }
    while (__osSpRawWriteIo(0x1FC007FC, pifdata | 8)) {
    }
    *(__osExceptionVector *)0x80000000 = *__osExceptionPreamble;
    *(__osExceptionVector *)0x80000080 = *__osExceptionPreamble;
    *(__osExceptionVector *)0x80000100 = *__osExceptionPreamble;
    *(__osExceptionVector *)0x80000180 = *__osExceptionPreamble;
    osWritebackDCache((void *)0x80000000, 0x190);
    osInvalICache((void *)0x80000000, 0x190);
    createSpeedParam();
    osUnmapTLBAll();
    osMapTLBRdb();
    __osClockRate = __osClockRate * 3 / 4;
    if (osResetType == 0) {
        bzero(osAppNMIBuffer, 0x40);
    }
    if (osTvType == 0) {
        osViClock = 49656530;
    } else if (osTvType == 2) {
        osViClock = 48628316;
    } else {
        osViClock = 48681812;
    }
    if (__osGetCause() & 0x1000) {
        while (TRUE) {
        }
    }
    IO_WRITE(AI_CONTROL_REG, 1);
    IO_WRITE(AI_DACRATE_REG, 0x3FFF);
    IO_WRITE(AI_BITRATE_REG, 0xF);
}

void createSpeedParam(void) {
    __Dom1SpeedParam.type = 7;
    __Dom1SpeedParam.latency = IO_READ(PI_BSD_DOM1_LAT_REG);
    __Dom1SpeedParam.pulse = IO_READ(PI_BSD_DOM1_PWD_REG);
    __Dom1SpeedParam.pageSize = IO_READ(PI_BSD_DOM1_PGS_REG);
    __Dom1SpeedParam.relDuration = IO_READ(PI_BSD_DOM1_RLS_REG);
    __Dom2SpeedParam.type = 7;
    __Dom2SpeedParam.latency = IO_READ(PI_BSD_DOM2_LAT_REG);
    __Dom2SpeedParam.pulse = IO_READ(PI_BSD_DOM2_PWD_REG);
    __Dom2SpeedParam.pageSize = IO_READ(PI_BSD_DOM2_PGS_REG);
    __Dom2SpeedParam.relDuration = IO_READ(PI_BSD_DOM2_RLS_REG);
}
