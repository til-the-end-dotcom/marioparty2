/* libleo (64DD disk drive): thread that moves blocks between the disk and memory. */
#include "ultra64.h"
#include "PR/leo_internal.h"

extern OSMesg LEOc2ctrl_que_buf[];
extern u8 *LEOwrite_pointer; // where the next block goes
extern OSThread LEOinterruptThread;

/* thread that moves the blocks of a read or write command */
void leointerrupt(void *arg) {
    u32 result;
    u32 blocksLeft;

    osCreateMesgQueue(&LEOc2ctrl_que, LEOc2ctrl_que_buf, 1);
    while (TRUE) {
        osStopThread(&LEOinterruptThread);
        blocksLeft = LEOcur_command->data1;
        LEOwrite_pointer = (u8 *) LEOcur_command->data2;
        while (TRUE) {
            leoLba_to_phys(LEOtgt_param.lba);
            if (LEOrw_flags & LEO_RW_WRITE) {
                result = leoSeek_i(1);
            } else {
                result = leoSeek_i(0);
            }
            if (result != 0) {
                break;
            }
            if (LEOrw_flags & LEO_RW_ONE_BLOCK) {
                LEOtgt_param.blocks = 1;
            } else if (blocksLeft < LEOtgt_param.blocks) {
                LEOtgt_param.blocks = blocksLeft;
            }
            blocksLeft -= LEOtgt_param.blocks;
            LEOtgt_param.lba += LEOtgt_param.blocks;
            result = read_write_track();
            if (result != 0) {
                break;
            }
            LEOcur_command->data3 = (u32) LEOwrite_pointer - LEOcur_command->data2;
            if (blocksLeft == 0) {
                result = LEO_MESG_DONE;
                break;
            }
        }
        osSendMesg(&LEOcontrol_que, (OSMesg) result, OS_MESG_BLOCK);
    }
}

// GOTO-REVIEW: "error" is reached from inside the loop over the blocks, and "retry" repeats the error handling.
// About 60 other forms of the retry loop (for, while, do while, with return or break) swap two instructions or more.
/* moves one or two blocks between the disk and memory, and tries again after an error */
s32 read_write_track(void) {
    u32 sense;
    u32 retries;
    u32 block;
    LEOBlock info;
    u8 *c2;
    u32 c2Size;
    u32 blockNum;

    info.sectorBytes = LEOtgt_param.sectorBytes;
    info.blockBytes = LEOtgt_param.blockBytes;
    if (LEOrw_flags & LEO_RW_ONE_BLOCK) {
        info.blockBytes = info.sectorBytes;
    }
    info.data = LEOwrite_pointer;
    LEOwrite_pointer += info.blockBytes;
    if (LEOtgt_param.blocks == 2) {
        LEOwrite_pointer += info.blockBytes;
    }
    retries = 0;
    for (;;) {
        LEOPiInfo->transferInfo.transferMode = 1;
        LEOPiInfo->transferInfo.blockNum = 0;
        LEOPiInfo->transferInfo.block[0].C1ErrNum = 0;
        LEOPiInfo->transferInfo.block[0].sectorSize = info.sectorBytes;
        LEOPiInfo->transferInfo.block[0].dramAddr = info.data;
        LEOPiInfo->transferInfo.block[0].C2Addr = LEOC2_Syndrome[0];
        if (LEOrw_flags & LEO_RW_ONE_BLOCK) {
            LEOtgt_param.blocks = 1;
            LEOPiInfo->transferInfo.transferMode = 3;
        } else if (LEOtgt_param.blocks == 2) {
            LEOPiInfo->transferInfo.transferMode = 2;
            LEOPiInfo->transferInfo.block[1] = LEOPiInfo->transferInfo.block[0];
            LEOPiInfo->transferInfo.block[1].C2Addr = LEOC2_Syndrome[1];
            LEOPiInfo->transferInfo.block[1].dramAddr =
                (void *) ((u32) LEOPiInfo->transferInfo.block[1].dramAddr + info.blockBytes);
        }
        sense = leochk_mecha();
        if (sense == 0) {
            if (LEOrw_flags & LEO_RW_WRITE) {
                leoSet_mseq(1);
            } else {
                leoSet_mseq(0);
            }
            leosetup_BM();
            LEOPiInfo->transferInfo.bmCtlShadow = LEOasic_bm_ctl_shadow;
            LEOPiInfo->transferInfo.seqCtlShadow = LEOasic_seq_ctl_shadow;
            if (LEOrw_flags & LEO_RW_WRITE) {
                LEOPiInfo->transferInfo.cmdType = 1;
                osWritebackDCache(info.data, info.blockBytes * LEOtgt_param.blocks);
                osEPiStartDma(LEOPiInfo, &LEOPiDmaParam, OS_WRITE);
                osRecvMesg(&LEOdma_que, NULL, OS_MESG_BLOCK);
                LEOasic_bm_ctl_shadow = LEOPiInfo->transferInfo.bmCtlShadow;
                LEOasic_seq_ctl_shadow = LEOPiInfo->transferInfo.seqCtlShadow;
                blockNum = LEOPiInfo->transferInfo.blockNum;
                sense = LEOPiInfo->transferInfo.block[blockNum].errStatus;
                if (sense != 0) {
                    goto error;
                }
                return sense;
            }
            if (LEOrw_flags & LEO_RW_C2_BUSY) {
                osRecvMesg(&LEOc2ctrl_que, NULL, OS_MESG_BLOCK);
                osSendMesg(&LEOc2ctrl_que, NULL, OS_MESG_NOBLOCK);
            }
            LEOPiInfo->transferInfo.cmdType = 0;
            osInvalDCache(info.data, info.blockBytes * LEOtgt_param.blocks);
            osEPiStartDma(LEOPiInfo, &LEOPiDmaParam, OS_READ);
            block = 0;
            while (LEOtgt_param.blocks != 0) {
                osRecvMesg(&LEOdma_que, NULL, OS_MESG_BLOCK);
                LEOasic_bm_ctl_shadow = LEOPiInfo->transferInfo.bmCtlShadow;
                LEOasic_seq_ctl_shadow = LEOPiInfo->transferInfo.seqCtlShadow;
                sense = LEOPiInfo->transferInfo.block[block].errStatus;
                if (sense != 0) {
                    goto error;
                }
                if (LEOrw_flags & LEO_RW_ONE_BLOCK) {
                    return 0;
                }
                if (LEOPiInfo->transferInfo.block[block].C1ErrNum != 0) {
                    if (LEOPiInfo->transferInfo.block[block].C1ErrSector[0] < 85) {
                        if (LEOtgt_param.blocks == 1) {
                            osEPiReadIo(LEOPiInfo, ASIC_ERR_SECTOR, &sense);
                            if (sense & 0x10000000) {
                                sense = LEO_SENSE_DATA_PHASE_ERROR;
                                goto error;
                            }
                        }
                        if (block == 0) {
                            c2 = (u8 *) LEOC2_Syndrome[0];
                        } else {
                            c2 = (u8 *) LEOC2_Syndrome[1];
                        }
                        c2Size = info.sectorBytes * 4;
                        info.c2 = c2 + c2Size;
                        osInvalDCache(c2, c2Size);
                        info.errCount = LEOPiInfo->transferInfo.block[block].C1ErrNum;
                        info.errSector[0] = LEOPiInfo->transferInfo.block[block].C1ErrSector[0];
                        info.errSector[1] = LEOPiInfo->transferInfo.block[block].C1ErrSector[1];
                        info.errSector[2] = LEOPiInfo->transferInfo.block[block].C1ErrSector[2];
                        info.errSector[3] = LEOPiInfo->transferInfo.block[block].C1ErrSector[3];
                        osRecvMesg(&LEOc2ctrl_que, NULL, OS_MESG_BLOCK);
                        LEOrw_flags |= LEO_RW_C2_BUSY;
                        LEOC2_Param = info;
                        osSendMesg(&LEOcontrol_que, (OSMesg) LEO_MESG_CORRECT, OS_MESG_BLOCK);
                    }
                } else if (LEOtgt_param.blocks == 1) {
                    if ((LEOC2_Syndrome[block][0] | LEOC2_Syndrome[block][1] | LEOC2_Syndrome[block][2] |
                         LEOC2_Syndrome[block][3]) != 0) {
                        sense = LEO_SENSE_UNRECOVERED_READ_ERROR;
                        goto error;
                    }
                }
                block++;
                info.data += info.blockBytes;
                LEOtgt_param.startBlock ^= 1;
                LEOtgt_param.blocks--;
            }
            return 0;
        }

    error:
        if (sense == LEO_SENSE_WRITE_FAULT) {
            sense = leochk_err_reg();
        }
    retry:
        if (leoChk_err_retry(sense) != 0 || (LEOrw_flags & LEO_RW_NO_RETRY) || retries++ == 64) {
            break;
        }
        if ((retries & 7) == 0) {
            sense = leosend_asic_cmd_w(ASIC_CMD_RECALIBRATE, 0);
            if (sense != 0) {
                goto retry;
            }
        }
        if (sense == LEO_SENSE_NO_REFERENCE_POSITION_FOUND ||
            (sense == LEO_SENSE_UNRECOVERED_READ_ERROR && retries == 32)) {
            sense = leoDetect_index_w();
            if (sense != 0) {
                goto retry;
            }
        }
        if (LEOrw_flags & LEO_RW_WRITE) {
            sense = leoSeek_i(1);
        } else {
            sense = leoSeek_i(0);
        }
        if (sense != 0) {
            goto retry;
        }
    }
    return sense;
}

/* seeks to the target, and checks that the head is on the track */
u32 leochk_mecha(void) {
    u32 sense;
    u32 track;

    sense = leoWait_mecha_cmd_done(ASIC_CMD_SEEK_READ);
    if (sense == 0) {
        osEPiReadIo(LEOPiInfo, ASIC_CUR_TK, &track);
        if ((track & ASIC_CUR_TK_INDEX_LOCK) != ASIC_CUR_TK_INDEX_LOCK) {
            sense = LEO_SENSE_NO_REFERENCE_POSITION_FOUND;
        }
    }
    return sense;
}

/* resets and starts the buffer manager */
void leosetup_BM(void) {
    u32 control;

    control = LEOasic_bm_ctl_shadow | ASIC_BM_RESET;
    osEPiWriteIo(LEOPiInfo, ASIC_BM_STATUS, control);
    osEPiWriteIo(LEOPiInfo, ASIC_BM_STATUS, LEOasic_bm_ctl_shadow);
    if (LEOtgt_param.startBlock != 0) {
        LEOasic_bm_ctl_shadow = 0x5A0000;
    } else {
        LEOasic_bm_ctl_shadow = 0;
    }
    if (!(LEOrw_flags & LEO_RW_WRITE)) {
        LEOasic_bm_ctl_shadow |= ASIC_BM_READ;
    }
    if (LEOtgt_param.blocks == 2) {
        LEOasic_bm_ctl_shadow |= ASIC_BM_TWO_BLOCKS;
    }
    osEPiWriteIo(LEOPiInfo, ASIC_BM_STATUS, LEOasic_bm_ctl_shadow);
}

/* finds out why a transfer failed */
u32 leochk_err_reg(void) {
    u32 error;
    u32 track;

    osEPiReadIo(LEOPiInfo, ASIC_ERR_SECTOR, &error);
    osEPiWriteIo(LEOPiInfo, ASIC_BM_STATUS, LEOasic_bm_ctl_shadow | ASIC_BM_RESET);
    osEPiWriteIo(LEOPiInfo, ASIC_BM_STATUS, LEOasic_bm_ctl_shadow);
    if (error & 0x04000000) {
        return LEO_SENSE_EJECTED_ILLEGALLY_RESUME;
    }
    if (error & 0x10000000) {
        return LEO_SENSE_DATA_PHASE_ERROR;
    }
    if (error & 0x42000000) {
        if (LEOrw_flags & LEO_RW_WRITE) {
            return LEO_SENSE_WRITE_FAULT;
        }
        return LEO_SENSE_UNRECOVERED_READ_ERROR;
    }
    if (error & 0x80000000) {
        return LEO_SENSE_NO_REFERENCE_POSITION_FOUND;
    }
    osEPiReadIo(LEOPiInfo, ASIC_CUR_TK, &track);
    if ((track & ASIC_CUR_TK_INDEX_LOCK) == ASIC_CUR_TK_INDEX_LOCK) {
        return LEO_SENSE_TRACK_FOLLOWING_ERROR;
    }
    return LEO_SENSE_NO_REFERENCE_POSITION_FOUND;
}
