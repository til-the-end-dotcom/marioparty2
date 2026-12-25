/* libleo (64DD disk drive): command that gives the number of blocks of the disk. */
#include "ultra64.h"
#include "PR/leo_internal.h"

extern u16 LEORAM_START_LBA[]; // first block that can be written, by disk type
extern u32 LEORAM_BYTE[]; // bytes that can be written, by disk type

// Command: number of blocks of the disk.
void leoReadCapacity(void) {
    if (LEOcur_command->control & LEO_CONTROL_WRT) {
        LEOcur_command->data0 = LEORAM_START_LBA[LEOdisk_type] - LEO_SYSTEM_BLOCKS;
        LEOcur_command->data1 = LEO_LBA_MAX;
        LEOcur_command->data2 = LEORAM_BYTE[LEOdisk_type];
    } else {
        LEOcur_command->data0 = 0;
        LEOcur_command->data1 = LEO_LBA_MAX;
        LEOcur_command->data2 = 0x3D78F40;
    }
    LEOcur_command->status = LEO_STATUS_GOOD;
}
