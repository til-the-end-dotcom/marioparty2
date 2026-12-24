/* libleo (64DD disk drive): LeoCACreateLeoManager, the American variant of LeoCJCreateLeoManager. */
#include "ultra64.h"
#include "PR/leo_internal.h"

/* starts the disk drive's threads, and checks the drive and its ROM */
s32 LeoCACreateLeoManager(OSPri comPri, OSPri intPri, OSMesg *cmdBuf, s32 cmdMsgCnt) {
    OSPiHandle *driveRom;
    u32 value;
    volatile LEOCmdInquiry cmd;
    u32 unused[16]; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    u32 data;
    vs32 sum;
    vs32 check;

    if (__leoQueuesCreated) {
        return 0;
    }
    if (!LeoDriveExist()) {
        return LEO_SENSE_DEVICE_COMMUNICATION_FAILURE;
    }
    osLeoDiskInit();
    driveRom = osDriveRomInit();
    __leoQueuesCreated = 1;
    __osSetHWIntrRoutine(1, __osLeoInterrupt, leoDiskStack);
    leoInitialize(comPri, intPri, cmdBuf, cmdMsgCnt);
    if (osResetType == 1) {
        __leoSetReset();
    }
    cmd.header.command = LEO_COMMAND_INQUIRY;
    cmd.header.reserve1 = 0;
    cmd.header.control = 0;
    cmd.header.reserve3 = 0;
    leoCommand((void *) &cmd);
    /* checks that this code was not changed */
    sum = (s32) __osSetHWIntrRoutine & 0xA48D3C;
    while (sum < 0xE00000) {
        sum += (((s32) leoCommand & 0xFF) | 0x8A) << 16;
    }
    while (cmd.header.status == LEO_STATUS_BUSY) {
    }
    if (cmd.header.status != LEO_STATUS_GOOD) {
        return cmd.header.sense;
    }
    leoVersion.drive = cmd.version;
    leoVersion.driver = 6;
    leoVersion.deviceType = cmd.dev_type;
    leoVersion.deviceNum = cmd.dev_num;
    value = leoVersion.drive;
    value &= 0xF;
    if (value == 4) {
        LEO_country_code = LEO_COUNTRY_NONE;
    } else if (value == 3 || value == 1) {
        osEPiReadIo(driveRom, 0x9FF00, &data);
        value = data;
        data = 0xFF000000;
        if (((value & data) >> 24) != 4) {
            while (TRUE) {
            }
        }
        check = 0x32F8EB20;
        LEO_country_code = LEO_COUNTRY_USA;
        check += (s32) &__leoQueuesCreated;
    } else {
        while (TRUE) {
        }
    }
    return 0;
}
