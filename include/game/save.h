#ifndef _GAME_SAVE_H
#define _GAME_SAVE_H

#include "ultra64.h"
#include "common_structs.h"

// src/692F0.c
void MBSaveSettingsWrite(void);
void MBSaveCommonWrite(void);
void MBSaveBoardWrite(void);
void HuStrInit(u8 *stringsRomPtr);
void HuStrReload(u8 *ptr);
void *HuStrRead(s32 strId);
void HuStrFree(void *ptr);

// src/eeprom.c
s32 InitEeprom(s8 *isNew);
void WriteEepromData(u16 addr, void *data, s16 size);
s32 ReadEepromData(u16 addr, void *data, s16 size);
u16 GetSaveFileChecksum(u16 checksumAddrOffset, u16 size);

// src/68990.c
void GWInit(void);
void GWMgNoSet(s32 mgNo);
void GWMgUnlockSet(s16 bitPos);
s16 GWMgUnlockCheck(s16 bitPos);
void GWMgPlayedSet(s16 bitPos);
s16 GWMgPlayedCheck(s16 bitPos);
void GWMgRecordSet(s16 record, u16 value);
u16 GWMgRecordGet(s16 record);
void GWPlayNumInc(s16 board);
void GWCharPlayNumInc(s16 board, s16 character);
s32 _CheckFlag(s32 flag);
void _SetFlag(s32 input);
void _ClearFlag(s32 input);
void GWContErrorSet(void);
s32 GWContErrorGet(void);

extern s8 slInitF; // the save system has been set up

#endif
