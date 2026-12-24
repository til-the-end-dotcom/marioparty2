/* libleo (64DD disk drive): loads the microsequencer of the drive and clears its queue and reset state. */
#include "ultra64.h"
#include "PR/leo_internal.h"

extern u32 leoMseqBuf[16];

/* programs of the sequencer */
const u32 leoMseqTbl1[16] = {
    0x00010000, 0x00020200, 0x80030100, 0x82040000, 0xA8050000, 0xA0060600, 0x31760000, 0x00020300,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x04060000,
};
const u32 leoMseqTbl2[16] = {
    0x40020000, 0x00020000, 0x40130B00, 0x42140100, 0x68050000, 0x50060600, 0x401702FF, 0x01870000,
    0x40020000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x040F0000,
};

/* loads the program of the sequencer for a read or a write */
void leoSet_mseq(u16 write) {
    const u32 *program;
    u32 sectorBytes;
    u32 blockBytes;
    u32 data;
    u8 i;

    LEOasic_seq_ctl_shadow &= ~ASIC_SEQ_ENABLE;
    osEPiWriteIo(LEOPiInfo, ASIC_SEQ_CTL, LEOasic_seq_ctl_shadow);
    if (write == 1) {
        program = leoMseqTbl2;
    } else {
        program = leoMseqTbl1;
    }
    for (i = 0; i < 16; i++) {
        leoMseqBuf[i] = *program++;
    }
    blockBytes = LEOtgt_param.sectorBytes;
    blockBytes--;
    sectorBytes = blockBytes;
    blockBytes += 7;
    sectorBytes <<= 8;
    leoMseqBuf[4] |= sectorBytes;
    osWritebackDCache(leoMseqBuf, sizeof(leoMseqBuf));
    LEOPiDmaParam.dramAddr = leoMseqBuf;
    LEOPiDmaParam.devAddr = ASIC_MSEQ_RAM;
    LEOPiDmaParam.size = sizeof(leoMseqBuf);
    LEOPiInfo->transferInfo.cmdType = 2;
    osEPiStartDma(LEOPiInfo, &LEOPiDmaParam, OS_WRITE);
    osRecvMesg(&LEOdma_que, NULL, OS_MESG_BLOCK);
    data = blockBytes | 0x5900;
    data <<= 16;
    osEPiWriteIo(LEOPiInfo, ASIC_HOST_SECBYTE, data);
    if (LEOrw_flags & 0x800) {
        sectorBytes += 0x100;
    }
    osEPiWriteIo(LEOPiInfo, ASIC_C1_S0, sectorBytes << 8);
    LEOasic_seq_ctl_shadow |= ASIC_SEQ_ENABLE;
    osEPiWriteIo(LEOPiInfo, ASIC_SEQ_CTL, LEOasic_seq_ctl_shadow);
}

/* cancels the commands that are waiting */
void leoClr_queue(void) {
    LEOCmd *cmd;

    while (osRecvMesg(&LEOcommand_que, (OSMesg *) &cmd, OS_MESG_NOBLOCK) == 0) {
        cmd->sense = LEO_SENSE_COMMAND_TERMINATED;
        cmd->status = LEO_STATUS_CHECK_CONDITION;
        if (cmd->control & LEO_CONTROL_POST) {
            osSendMesg(cmd->post, (OSMesg) LEO_SENSE_COMMAND_TERMINATED, OS_MESG_BLOCK);
        }
    }
}

// Clears the reset state after a reset of the drive.
void leoClr_reset(void) {
    u32 sense;

    sense = leoAnalize_asic_status();
    if (sense == LEO_SENSE_COMMAND_PHASE_ERROR || sense == LEO_SENSE_DEVICE_COMMUNICATION_FAILURE ||
        sense == LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED) {
        LEOcur_command->sense = sense;
        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
    } else {
        LEOcur_command->sense = 0;
        LEOcur_command->status = LEO_STATUS_GOOD;
    }
}
