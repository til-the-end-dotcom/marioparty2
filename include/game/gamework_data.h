#ifndef _GAME_GAMEWORK_DATA_H
#define _GAME_GAMEWORK_DATA_H

#include "ultra64.h"
#include "common_structs.h"

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4
};

typedef struct GwCommon_s {
/* 0x00 */ u8 unk_00;
/* 0x01 */ u8 languageIndex;
/* 0x02 */ u16 mgRecord[13];
/* 0x1C */ u8 mgUnlock[9];
/* 0x25 */ u8 unk_25[9]; //second set of minigame flags, indexed like mgUnlock
/* 0x2E */ u8 boardRecord[8][8]; //first two bytes: play count in the low 10 bits; then one count per character
/* 0x6E */ char unk_6E[2];
/* 0x70 */ s32 unk_70;
/* 0x74 */ char unk_74[4];
} GW_COMMON; //sizeof 0x78

extern GW_COMMON D_800F8C60;

#endif
