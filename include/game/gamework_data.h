#ifndef _GAME_GAMEWORK_DATA_H
#define _GAME_GAMEWORK_DATA_H

#include "ultra64.h"
#include "common_structs.h"

typedef struct GwBoardRecord {
/* 0x00 */ u16 playCount; // low 10 bits, the others are flags
/* 0x02 */ u8 characterCount[6];
} GwBoardRecord; //sizeof 0x8

typedef struct GwCommon_s {
/* 0x00 */ u8 saveVersion;
/* 0x01 */ u8 languageIndex;
/* 0x02 */ u16 mgRecord[13];
/* 0x1C */ u8 mgUnlock[9];
/* 0x25 */ u8 mgPlayed[9]; //second set of minigame flags, indexed like mgUnlock
/* 0x2E */ GwBoardRecord boardRecord[8];
/* 0x6E */ char unk_6E[2];
/* 0x70 */ s32 totalCoins;
/* 0x74 */ s16 unk_74;
/* 0x76 */ s8 wipeNo;
/* 0x77 */ s8 unk_77;
/* 0x78 */ u8 flag[0x4C]; // bits of _SetFlag and _CheckFlag
} GW_COMMON; //sizeof 0xC4

extern GW_COMMON GwCommon;

#endif
