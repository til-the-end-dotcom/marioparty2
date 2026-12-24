/* libleo (64DD disk drive): LeoCJCreateLeoManager, starts the library for a Japanese game on cartridge. */
#include "ultra64.h"
#include "PR/leo_internal.h"

/* starts the disk drive's threads for a cartridge game, and checks the drive and its ROM */
s32 LeoCJCreateLeoManager(OSPri comPri, OSPri intPri, OSMesg *cmdBuf, s32 cmdMsgCnt) {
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
    /* only takes time, the result is not used */
    sum = (u32) &cmd & 0xFFFFFF;
    while (sum > 0) {
        sum -= ((u32) __leoSetReset & 0xFFFFFF) | 0x403DF4;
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
        data = (data & 0xFF000000) >> 24;
        check = 0x3ED98F23;
        if (data != 0xC3) {
            while (TRUE) {
            }
        }
        check *= data;
        check -= (u32) &cmd;
        LEO_country_code = LEO_COUNTRY_JAPAN;
    } else {
        while (TRUE) {
        }
    }
    return 0;
}
