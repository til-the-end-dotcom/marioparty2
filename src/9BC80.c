/* libleo (64DD disk drive): command that reads the disk's ID. */
#include "ultra64.h"
#include "PR/leo_internal.h"

extern LEOCmd leoReadDiskIdCmd;
const u8 leoDiskIdLbaTbl[] = { 0x0E, 0x0F };
extern u32 LEO_TempBuffer[8];

// Command: reads the ID of the disk.
void leoReadDiskId(void) {
    LEOCmd cmd;
    u32 i;
    void *ptr;

    ptr = LEOcur_command;
    LEOcur_command = &cmd;
    for (i = 0; i < 2; i++) {
        LEOrw_flags = LEO_RW_ONE_BLOCK;
        cmd = leoReadDiskIdCmd;
        cmd.data0 = leoDiskIdLbaTbl[i];
        leoRead_common(0);
        if (cmd.sense != LEO_SENSE_UNRECOVERED_READ_ERROR) {
            break;
        }
    }
    LEOcur_command = ptr;
    ptr = (void *)LEOcur_command->data0;
    for (i = 0; i < 8; i++) {
        *(u32 *)ptr = LEO_TempBuffer[i];
        ptr = (u32 *)ptr + 1;
    }
    LEOcur_command->sense = cmd.sense;
    LEOcur_command->status = cmd.status;
    if (LEOcur_command->status == LEO_STATUS_GOOD) {
        leoClrUA_MEDIUM_CHANGED();
    } else {
        leoSetUA_MEDIUM_CHANGED();
    }
}
