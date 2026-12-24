/* Shared declarations of the 64DD (libleo) driver: 97D60, 99370, 99FE0, 9A210 and 9C070. */
#ifndef _LEO_INTERNAL_H_
#define _LEO_INTERNAL_H_

#include "PR/os_internal.h"
#include "PR/leoappli.h"

/* registers of the disk drive's ASIC */
#define ASIC_DATA        0x05000500
#define ASIC_STATUS      0x05000508 /* write: command */
#define ASIC_CUR_TK      0x0500050C
#define ASIC_BM_STATUS   0x05000510 /* write: control */
#define ASIC_ERR_SECTOR  0x05000514
#define ASIC_SEQ_CTL     0x05000518
#define ASIC_HARD_RESET  0x05000520
#define ASIC_C1_S0       0x05000528
#define ASIC_HOST_SECBYTE 0x05000530
#define ASIC_ID_REG      0x05000540
#define ASIC_MSEQ_RAM    0x05000580

/* commands of the ASIC */
#define ASIC_CMD_SEEK_READ   0x00010001
#define ASIC_CMD_SEEK_WRITE  0x00020001
#define ASIC_CMD_RECALIBRATE 0x00030001
#define ASIC_CMD_SLEEP       0x00040000
#define ASIC_CMD_START       0x00050001
#define ASIC_CMD_SET_STANDBY 0x00060000
#define ASIC_CMD_SET_SLEEP   0x00070000
#define ASIC_CMD_CLR_DISK_CHANGE 0x00080000
#define ASIC_CMD_CLR_RESET   0x00090000
#define ASIC_CMD_SET_DISK_TYPE 0x000B0001
#define ASIC_CMD_REQ_STATUS  0x000C0000
#define ASIC_CMD_STANDBY     0x000D0000
#define ASIC_CMD_DETECT_INDEX 0x000E0001
#define ASIC_CMD_SET_YEAR_MONTH 0x000F0000
#define ASIC_CMD_SET_DAY_HOUR 0x00100000
#define ASIC_CMD_SET_MIN_SEC 0x00110000
#define ASIC_CMD_GET_YEAR_MONTH 0x00120000
#define ASIC_CMD_GET_DAY_HOUR 0x00130000
#define ASIC_CMD_GET_MIN_SEC 0x00140000
#define ASIC_CMD_SET_LED     0x00150000
#define ASIC_CMD_READ_VERSION 0x001B0000

/* bits of the ASIC's status */
#define ASIC_STATUS_DISK_CHANGE 0x00010000
#define ASIC_STATUS_MECHANIC_ERROR 0x00020000
#define ASIC_STATUS_HEAD_RETRACTED 0x00080000
#define ASIC_STATUS_MOTOR_STOPPED 0x00100000
#define ASIC_STATUS_RESET    0x00400000
#define ASIC_STATUS_BUSY     0x00800000
#define ASIC_STATUS_DISK     0x01000000

#define ASIC_CUR_TK_INDEX_LOCK 0x60000000 /* the index mark was found */

/* bits of the buffer manager's control */
#define ASIC_BM_RESET        0x10000000
#define ASIC_BM_READ         0x40000000
#define ASIC_BM_TWO_BLOCKS   0x02000000

#define ASIC_SEQ_ENABLE      0x40000000 /* runs the sequencer */

/* messages between the threads */
#define LEO_MESG_DRIVE       0x30000 /* interrupt of the drive */
#define LEO_MESG_CORRECT     0x80000 /* a block needs error correction */
#define LEO_MESG_DONE        0x90000 /* the transfer has ended */
#define LEO_MESG_RESET       0xA0000 /* LeoReset was called */

#define LEO_COMMAND_RESET_CLEAR 0x0F /* the only command that the SDK header leaves out */

/* values of LEO_country_code */
#define LEO_COUNTRY_NONE     0
#define LEO_COUNTRY_JAPAN    0xE848D316
#define LEO_COUNTRY_USA      0x2263EE56

/* flags of the current transfer */
#define LEO_RW_WRITE 0x8000
#define LEO_RW_C2_BUSY 0x4000
#define LEO_RW_ONE_BLOCK 0x2000
#define LEO_RW_NO_RETRY 0x1000

#define LEO_SYSTEM_BLOCKS 24   /* blocks before the first one that a game can use */
#define LEO_USER_BLOCKS 0x10C4
#define LEO_BLOCKS 0x10DC
#define LEO_ZONES 16

typedef struct LEOCmd {
    /* 0x00 */ u8 command;
    /* 0x01 */ u8 reserved1;
    /* 0x02 */ u8 control;
    /* 0x03 */ u8 reserved3;
    /* 0x04 */ u8 status;
    /* 0x05 */ u8 sense;
    /* 0x06 */ u8 reserved6;
    /* 0x07 */ u8 reserved7;
    /* 0x08 */ OSMesgQueue *post;
    /* 0x0C */ u32 data0; // first block
    /* 0x10 */ u32 data1; // number of blocks
    /* 0x14 */ u32 data2; // buffer
    /* 0x18 */ u32 data3; // bytes transferred
} LEOCmd;

/* a command that reads or sets the clock; the values are BCD */
typedef struct LEOCmdRtc {
    /* 0x00 */ u8 command;
    /* 0x01 */ u8 reserved1;
    /* 0x02 */ u8 control;
    /* 0x03 */ u8 reserved3;
    /* 0x04 */ u8 status;
    /* 0x05 */ u8 sense;
    /* 0x08 */ OSMesgQueue *post;
    /* 0x0C */ u8 reserved12;
    /* 0x0D */ u8 yearHi;
    /* 0x0E */ u8 yearLo;
    /* 0x0F */ u8 month;
    /* 0x10 */ u8 day;
    /* 0x11 */ u8 hour;
    /* 0x12 */ u8 minute;
    /* 0x13 */ u8 second;
} LEOCmdRtc;

/* the block that the drive moves to */
typedef struct LEOTarget {
    /* 0x00 */ u16 lba;
    /* 0x02 */ u16 cylinder;
    /* 0x04 */ u16 blockBytes;
    /* 0x06 */ u8 sectorBytes;
    /* 0x07 */ u8 head;
    /* 0x08 */ u8 zone;
    /* 0x09 */ u8 blocks;
    /* 0x0A */ u8 startBlock;
} LEOTarget;

/* what the error correction needs to know about a block */
typedef struct LEOBlock {
    /* 0x00 */ u8 *data;
    /* 0x04 */ u8 *c2;
    /* 0x08 */ u8 errSector[4];
    /* 0x0C */ u8 errCount;
    /* 0x0D */ u8 sectorBytes;
    /* 0x0E */ u16 blockBytes;
} LEOBlock;

/* the first sector of the disk */
typedef struct LEODiskInfo {
    /* 0x00 */ u32 id;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 diskType;
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ u8 defectEnd[24];
    /* 0x20 */ u8 defects[0xC8];
} LEODiskInfo;

typedef struct LEOVersion {
    /* 0x00 */ u8 drive;
    /* 0x01 */ u8 driver;
    /* 0x02 */ u8 deviceType;
    /* 0x03 */ u8 deviceNum;
} LEOVersion;

extern OSMesgQueue LEOc2ctrl_que;
extern u32 leoAsicStatus; // last status of the ASIC
extern u32 leoUnitAttention; // 1: disk changed, 2: drive reset
extern OSMesgQueue LEOcommand_que;
extern OSMesgQueue LEOevent_que;
extern OSMesgQueue LEOcontrol_que;
extern OSMesgQueue LEOdma_que;
extern LEOCmd *LEOcur_command;
extern u32 LEOasic_bm_ctl_shadow; // copy of the buffer manager control register
extern u32 LEOasic_seq_ctl_shadow; // copy of the sequencer control register
extern u8 LEOdrive_flag;  // the disk type is known
extern vu16 LEOrw_flags;
extern LEOTarget LEOtgt_param;
extern u8 LEOdisk_type; // disk type
extern u32 LEO_country_code; // LEO_COUNTRY_*
extern LEODiskInfo LEO_sys_data;
extern u32 LEOC2_Syndrome[2][0x3A0 / 4]; // C2 data of the two blocks
extern LEOBlock LEOC2_Param;
extern OSPiHandle *LEOPiInfo;
extern OSIoMesg LEOPiDmaParam;
extern u32 leoCommandNo; // command in progress

extern const u8 LEOBYTE_TBL1[];       // sector size of each physical zone
extern const u16 LEOBYTE_TBL2[];      // block size of each physical zone
extern const u16 LEOVZONE_TBL[][LEO_ZONES]; // first block after each zone, for each disk type
extern const u8 LEOVZONE_PZONEHD_TBL[][LEO_ZONES];  // physical zone of each zone, for each disk type

u32 leoLba_to_phys(u32 lba);
u16 leoLba_to_vzone(u32 lba);
s32 read_write_track(void);
u32 leochk_mecha(void);
void leosetup_BM(void);
u32 leochk_err_reg(void);
u32 leoAnalize_asic_status(void);
u8 leoChk_asic_ready(u32 cmd);
u8 leoChk_done_status(u32 cmd);
u8 leosend_asic_cmd_i(u32 cmd, u32 data);
u8 leoWait_mecha_cmd_done(u32 cmd);
u8 leosend_asic_cmd_w(u32 cmd, u32 data);
u8 leoDetect_index_w(void);
u8 leoSeek_i(u16 write);
u8 leoSeek_w(void);
u8 leoRecv_event_mesg(s32 flag);
s32 leoChk_err_retry(u32 sense);
u8 leoChk_cur_drvmode(void);
void leoDrive_reset(void);
u32 leoChkUnit_atten(void);
u32 leoRetUnit_atten(void);
void leoClrUA_RESET(void);
void leoInitUnit_atten(void);
void leoSet_mseq(u16 write);
void leoClr_queue(void);
void leoRead_common(u32 offset);
u8 leoRecal_w(void);
u8 leosend_asic_cmd_w_nochkDiskChange(u32 cmd, u32 data);
void leoClrUA_MEDIUM_CHANGED(void);
void leoSetUA_MEDIUM_CHANGED(void);
s32 leoC2_Correction(void);
void leointerrupt(void *arg);
void leomain(void *arg);

/* starting the driver */
extern s32 __leoQueuesCreated; // the driver was started
extern LEOVersion leoVersion;
extern u8 leoDiskStack[];

s32 LeoDriveExist(void);
OSPiHandle *osDriveRomInit(void);
s32 __osLeoInterrupt(void);
void __osSetHWIntrRoutine(OSHWIntr interrupt, s32 (*handler)(void), void *stack);
s32 __leoSetReset(void);

#endif
