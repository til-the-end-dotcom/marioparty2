/* libleo (64DD disk drive): LeoLBAToByte, size of a number of blocks in bytes. */
#include "ultra64.h"
#include "PR/leo_internal.h"


// Size of a number of blocks in bytes.
s32 LeoLBAToByte(u32 startLba, u32 count, s32 *bytes) {
    u32 total;
    u32 blockSize;
    u16 zone;
    u16 physZone;
    s32 first;

    if (!__leoQueuesCreated) {
        return -1;
    }
    total = 0;
    zone = 1;
    first = 1;
    startLba += LEO_SYSTEM_BLOCKS;
    while (count != 0) {
        if (first || LEOVZONE_TBL[LEOdisk_type][zone] == startLba) {
            zone = leoLba_to_vzone(startLba);
            physZone = LEOVZONE_PZONEHD_TBL[LEOdisk_type][zone];
            if (physZone > 7) {
                physZone -= 7;
            }
            blockSize = LEOBYTE_TBL2[physZone];
        }
        total += blockSize;
        startLba++;
        count--;
        if (count != 0 && startLba >= LEO_BLOCKS) {
            return LEO_SENSE_LBA_OUT_OF_RANGE;
        }
        first = 0;
    }
    *bytes = total;
    return 0;
}
