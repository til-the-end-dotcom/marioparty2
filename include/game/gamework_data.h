#ifndef _GAME_GAMEWORK_DATA_H
#define _GAME_GAMEWORK_DATA_H

#include "ultra64.h"
#include "common_structs.h"

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4
};

typedef struct GwBoardRecord {
/* 0x00 */ u16 playCount; // low 10 bits, the others are flags
/* 0x02 */ u8 characterCount[6];
} GwBoardRecord; //sizeof 0x8

typedef struct GwCommon_s {
/* 0x00 */ u8 unk_00;
/* 0x01 */ u8 languageIndex;
/* 0x02 */ u16 mgRecord[13];
/* 0x1C */ u8 mgUnlock[9];
/* 0x25 */ u8 unk_25[9]; //second set of minigame flags, indexed like mgUnlock
/* 0x2E */ GwBoardRecord boardRecord[8];
/* 0x6E */ char unk_6E[2];
/* 0x70 */ s32 unk_70;
/* 0x74 */ s16 unk_74;
/* 0x76 */ s8 unk_76;
/* 0x77 */ s8 unk_77;
} GW_COMMON; //sizeof 0x78

extern GW_COMMON D_800F8C60;

#endif
