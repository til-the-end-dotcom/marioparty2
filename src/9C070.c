/* libleo (64DD disk drive): commands for seeking, for the state of the drive and for converting blocks to bytes. */
#include "ultra64.h"
#include "PR/leo_internal.h"

/* command 7: moves the head to a block */
void leoSeek(void) {
    u8 retry;
    u8 sense;

    retry = 20;
    if (LEOcur_command->data0 >= LEO_USER_BLOCKS) {
        LEOcur_command->sense = LEO_SENSE_LBA_OUT_OF_RANGE;
        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    leoLba_to_phys(LEOcur_command->data0 + LEO_SYSTEM_BLOCKS);
    do {
        if ((sense = leoSeek_w()) == 0) {
            LEOcur_command->status = LEO_STATUS_GOOD;
            return;
        }
        if (leoChk_err_retry(sense)) {
            break;
        }
    } while (retry--);
    LEOcur_command->sense = sense;
    LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
}

/* command 3: reports whether there is a disk */
void leoTestUnitRdy(void) {
    ((LEOCmdTestUnitReady *)LEOcur_command)->test = leoChk_cur_drvmode();
    LEOcur_command->sense = 0;
    LEOcur_command->status = LEO_STATUS_GOOD;
}

/* command 10: translates a number of blocks to bytes, or the other way around */
void leoTranslate(void) {
    u32 lba;
    u32 bytes;
    u32 blocks;
    u32 blockBytes;
    u16 zone;
    u16 physZone;
    u32 first;

    if (LEOcur_command->data0 >= LEO_USER_BLOCKS) {
        LEOcur_command->sense = LEO_SENSE_LBA_OUT_OF_RANGE;
        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    blocks = 0;
    lba = LEOcur_command->data0 + LEO_SYSTEM_BLOCKS;
    bytes = 0;
    zone = 1;
    first = 1;
    if (LEOcur_command->control & LEO_CONTROL_TBL) {
        bytes = LEOcur_command->data1;
        while (bytes != 0) {
            if (first || LEOVZONE_TBL[LEOdisk_type][zone] == lba) {
                zone = leoLba_to_vzone(lba);
                physZone = LEOVZONE_PZONEHD_TBL[LEOdisk_type][zone];
                if (physZone > 7) {
                    physZone -= 7;
                }
                blockBytes = LEOBYTE_TBL2[physZone];
            }
            if (bytes < blockBytes) {
                bytes = 0;
            } else {
                bytes -= blockBytes;
            }
            blocks++;
            lba++;
            if (bytes != 0 && lba >= LEO_BLOCKS) {
                LEOcur_command->sense = LEO_SENSE_LBA_OUT_OF_RANGE;
                LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
                return;
            }
            first = 0;
        }
        LEOcur_command->data2 = blocks;
    } else {
        blocks = LEOcur_command->data1;
        while (blocks != 0) {
            if (first || LEOVZONE_TBL[LEOdisk_type][zone] == lba) {
                zone = leoLba_to_vzone(lba);
                physZone = LEOVZONE_PZONEHD_TBL[LEOdisk_type][zone];
                if (physZone > 7) {
                    physZone -= 7;
                }
                blockBytes = LEOBYTE_TBL2[physZone];
            }
            blocks--;
            bytes += blockBytes;
            lba++;
            if (blocks != 0 && lba >= LEO_BLOCKS) {
                LEOcur_command->sense = LEO_SENSE_LBA_OUT_OF_RANGE;
                LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
                return;
            }
            first = 0;
        }
        LEOcur_command->data2 = bytes;
    }
    LEOcur_command->status = LEO_STATUS_GOOD;
}
