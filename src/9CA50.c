/* libultra: interrupt handling and start of the 64DD disk drive. */
#include "ultra64.h"
#include "PR/os_internal.h"
#include "PR/osint.h"
#include "PR/piint.h"
#include "PR/leo.h"

#define SECTORS_PER_BLOCK 85
#define C2_SECTORS 4
#define FIRST_C2_SECTOR (SECTORS_PER_BLOCK + 2)

extern OSPiHandle LeoDiskHandle;        // LeoDiskHandle


static void __osLeoAbnormalResume(void);
static void __osLeoResume(void);

s32 __osLeoInterrupt(void) {
    u32 stat = 0;
    volatile u32 piStat;
    u32 bmStat;
    __OSTranxInfo *info = &__osDiskHandle->transferInfo;
    __OSBlockInfo *block = &info->block[info->blockNum];

    piStat = IO_READ(PI_STATUS_REG);
    if (piStat & PI_STATUS_DMA_BUSY) {
        __OSGlobalIntMask = __OSGlobalIntMask & ~SR_IBIT4;
        block->errStatus = LEO_ERROR_29;
        __osLeoResume();
        return 1;
    }
    WAIT_ON_IOBUSY(piStat);
    stat = IO_READ(LEO_STATUS);
    if (stat & LEO_STATUS_MECHANIC_INTERRUPT) {
        WAIT_ON_IOBUSY(piStat);
        IO_WRITE(LEO_BM_CTL, info->bmCtlShadow | LEO_BM_CTL_CLR_MECHANIC_INTR);
        block->errStatus = LEO_ERROR_GOOD;
        return 0;
    }
    if (info->cmdType == LEO_CMD_TYPE_2) {
        return 1;
    }
    if (stat & LEO_STATUS_BUFFER_MANAGER_ERROR) {
        WAIT_ON_IOBUSY(piStat);
        stat = IO_READ(LEO_STATUS);
        block->errStatus = LEO_ERROR_22;
        __osLeoResume();
        IO_WRITE(PI_STATUS_REG, PI_STATUS_CLR_INTR);
        __OSGlobalIntMask |= OS_IM_PI;
        return 1;
    }
    if (info->cmdType == LEO_CMD_TYPE_1) {
        if ((stat & LEO_STATUS_DATA_REQUEST) == 0) {
            if (info->sectorNum + 1 != info->transferMode * SECTORS_PER_BLOCK) {
                block->errStatus = LEO_ERROR_24;
                __osLeoAbnormalResume();
                return 1;
            }
            IO_WRITE(PI_STATUS_REG, PI_STATUS_CLR_INTR);
            __OSGlobalIntMask |= OS_IM_PI;
            block->errStatus = LEO_ERROR_GOOD;
            __osLeoResume();
            return 1;
        }
        block->dramAddr = (void *) ((u32) block->dramAddr + block->sectorSize);
        info->sectorNum++;
        osEPiRawStartDma(__osDiskHandle, OS_WRITE, LEO_SECTOR_BUFF, block->dramAddr, block->sectorSize);
        return 1;
    }
    if (info->cmdType == LEO_CMD_TYPE_0) {
        if (info->transferMode == LEO_SECTOR_MODE) {
            if (info->sectorNum > (s32) (block->C1ErrNum + 17)) {
                block->errStatus = LEO_ERROR_GOOD;
                __osLeoAbnormalResume();
                return 1;
            }
            if ((stat & LEO_STATUS_DATA_REQUEST) == 0) {
                block->errStatus = LEO_ERROR_23;
                __osLeoAbnormalResume();
                return 1;
            }
        } else {
            block->dramAddr = (void *) ((u32) block->dramAddr + block->sectorSize);
        }
        bmStat = IO_READ(LEO_BM_STATUS);
        if (((bmStat & LEO_BM_STATUS_C1SINGLE) && (bmStat & LEO_BM_STATUS_C1DOUBLE)) ||
            (bmStat & LEO_BM_STATUS_MICRO)) {
            if (block->C1ErrNum > 3) {
                if (info->transferMode != LEO_SECTOR_MODE || info->sectorNum > 82) {
                    block->errStatus = LEO_ERROR_23;
                    __osLeoAbnormalResume();
                    return 1;
                }
            } else {
                s32 errNum = block->C1ErrNum;

                block->C1ErrSector[errNum] = info->sectorNum + 1;
            }
            block->C1ErrNum++;
        }
        if (stat & LEO_STATUS_C2_TRANSFER) {
            if (info->sectorNum != FIRST_C2_SECTOR) {
                block->errStatus = LEO_ERROR_24;
                __osLeoAbnormalResume();
                return 1;
            }
            if (info->transferMode == LEO_TRACK_MODE && info->blockNum == 0) {
                info->blockNum = 1;
                info->sectorNum = -1;
                info->block[1].dramAddr = (void *) ((u32) info->block[1].dramAddr - info->block[1].sectorSize);
                block->errStatus = LEO_ERROR_22;
            } else {
                IO_WRITE(PI_STATUS_REG, PI_STATUS_CLR_INTR);
                __OSGlobalIntMask |= OS_IM_PI;
                info->cmdType = LEO_CMD_TYPE_2;
                block->errStatus = LEO_ERROR_GOOD;
            }
            osEPiRawStartDma(__osDiskHandle, OS_READ, LEO_C2_BUFF, block->C2Addr, block->sectorSize * C2_SECTORS);
            return 1;
        }
        if (info->sectorNum == -1 && info->transferMode == LEO_TRACK_MODE && info->blockNum == 1) {
            __OSBlockInfo *first = &info->block[0];

            if (first->C1ErrNum == 0) {
                if (((u32 *) first->C2Addr)[0] | ((u32 *) first->C2Addr)[1] | ((u32 *) first->C2Addr)[2] |
                    ((u32 *) first->C2Addr)[3]) {
                    first->errStatus = LEO_ERROR_23;
                    __osLeoAbnormalResume();
                    return 1;
                }
            }
            first->errStatus = LEO_ERROR_GOOD;
            __osLeoResume();
        }
        info->sectorNum++;
        if (stat & LEO_STATUS_DATA_REQUEST) {
            if (info->sectorNum >= SECTORS_PER_BLOCK) {
                block->errStatus = LEO_ERROR_24;
                __osLeoAbnormalResume();
                return 1;
            }
            osEPiRawStartDma(__osDiskHandle, OS_READ, LEO_SECTOR_BUFF, block->dramAddr, block->sectorSize);
            block->errStatus = LEO_ERROR_GOOD;
            return 1;
        }
        if (info->sectorNum < SECTORS_PER_BLOCK) {
            block->errStatus = LEO_ERROR_24;
            __osLeoAbnormalResume();
            return 1;
        }
        return 1;
    }
    block->errStatus = LEO_ERROR_4;
    __osLeoAbnormalResume();
    return 1;
}

static void __osLeoAbnormalResume(void) {
    __OSTranxInfo *info = &__osDiskHandle->transferInfo;
    u32 piStat;

    WAIT_ON_IOBUSY(piStat);
    IO_WRITE(LEO_BM_CTL, info->bmCtlShadow | LEO_BM_CTL_RESET);
    WAIT_ON_IOBUSY(piStat);
    IO_WRITE(LEO_BM_CTL, info->bmCtlShadow);
    __osLeoResume();
    IO_WRITE(PI_STATUS_REG, PI_STATUS_CLR_INTR);
    __OSGlobalIntMask |= OS_IM_PI;
}

static void __osLeoResume(void) {
    __OSEventState *event = &__osEventStateTab[OS_EVENT_PI];
    OSMesgQueue *queue = event->messageQueue;
    s32 last;

    if (queue == NULL || MQ_IS_FULL(queue)) {
        return;
    }
    last = (queue->first + queue->validCount) % queue->msgCount;
    queue->msg[last] = event->message;
    queue->validCount++;
    if (queue->mtqueue->next != NULL) {
        __osEnqueueThread(&__osRunQueue, __osPopThread(&queue->mtqueue));
    }
}

OSPiHandle *osLeoDiskInit(void) {
    u32 saveMask;

    LeoDiskHandle.type = DEVICE_TYPE_64DD;
    LeoDiskHandle.baseAddress = PHYS_TO_K1(PI_DOM2_ADDR1);
    LeoDiskHandle.latency = 3;
    LeoDiskHandle.pulse = 6;
    LeoDiskHandle.pageSize = 6;
    LeoDiskHandle.relDuration = 2;
    LeoDiskHandle.domain = PI_DOMAIN2;
    LeoDiskHandle.speed = 0;
    bzero(&LeoDiskHandle.transferInfo, sizeof(__OSTranxInfo));
    saveMask = __osDisableInt();
    LeoDiskHandle.next = __osPiTable;
    __osPiTable = &LeoDiskHandle;
    __osDiskHandle = &LeoDiskHandle;
    __osRestoreInt(saveMask);
    return &LeoDiskHandle;
}
