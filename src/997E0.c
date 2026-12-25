/* libleo (64DD disk drive): LeoReadDiskID and LeoReadWrite, which queue a command. */
#include "ultra64.h"
#include "PR/leo_internal.h"

// Queues a command that reads the ID of the disk.
s32 LeoReadDiskID(LEOCmd *cmd, u32 data, OSMesgQueue *mq) {
    if (!__leoQueuesCreated) {
        return -1;
    }
    cmd->command = LEO_COMMAND_READ_DISK_ID;
    cmd->reserved1 = 0;
    cmd->control = 0;
    cmd->reserved3 = 0;
    cmd->data0 = data;
    if (mq != NULL) {
        cmd->control |= LEO_CONTROL_POST;
        cmd->post = mq;
    }
    leoCommand(cmd);
    return 0;
}

// Queues a command that reads or writes blocks.
s32 LeoReadWrite(LEOCmd *cmd, s32 direction, u32 lba, void *vaddr, u32 count, OSMesgQueue *mq) {
    if (!__leoQueuesCreated) {
        return -1;
    }
    if (direction == 0) {
        cmd->command = LEO_COMMAND_READ;
    } else {
        cmd->command = LEO_COMMAND_WRITE;
    }
    cmd->reserved1 = 0;
    if (mq != NULL) {
        cmd->control = LEO_CONTROL_POST;
    } else {
        cmd->control = 0;
    }
    cmd->reserved3 = 0;
    cmd->post = mq;
    cmd->data0 = lba;
    cmd->data1 = count;
    cmd->data2 = (u32)vaddr;
    leoCommand(cmd);
    return 0;
}
