/* libleo (64DD disk drive): commands for the drive's type and for its standby times. */
#include "ultra64.h"
#include "PR/leo_internal.h"

#define INQUIRY_CMD ((LEOCmdInquiry *)LEOcur_command)
#define MODE_CMD ((LEOCmdModeSelect *)LEOcur_command)

// Command: type and version of the drive.
void leoInquiry(void) {
    u32 data;
    u32 status;

    osEPiReadIo(LEOPiInfo, ASIC_ID_REG, &data);
    if (leosend_asic_cmd_w(ASIC_CMD_READ_VERSION, 0) == 0) {
        osEPiReadIo(LEOPiInfo, ASIC_DATA, &status);
        if (status & 0x10000) {
            data |= 0x100000;
        }
    }
    INQUIRY_CMD->dev_type = 0;
    INQUIRY_CMD->version = data >> 16;
    INQUIRY_CMD->dev_num = 1;
    INQUIRY_CMD->leo_bios_ver = 0;
    LEOcur_command->status = LEO_STATUS_GOOD;
}

// Command: sets the standby and sleep times and the blinking of the light.
void leoMode_sel(void) {
    u8 sense;

    if ((sense = leosend_asic_cmd_w_nochkDiskChange(ASIC_CMD_SET_STANDBY, MODE_CMD->standby_time << 16)) != 0 ||
        (sense = leosend_asic_cmd_w_nochkDiskChange(ASIC_CMD_SET_SLEEP, MODE_CMD->sleep_time << 16)) != 0 ||
        (sense = leosend_asic_cmd_w_nochkDiskChange(ASIC_CMD_SET_LED, LEOcur_command->data1)) != 0) {
        LEOcur_command->sense = sense;
        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    LEOcur_command->sense = sense;
    LEOcur_command->status = LEO_STATUS_GOOD;
}
