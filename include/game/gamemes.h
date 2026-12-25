#ifndef _GAME_GAMEMES_H
#define _GAME_GAMEMES_H

#include "ultra64.h"

#define GMES_ID_NONE -1

#define GMES_MAX 8

#define GMES_STRMAX 16

// Messages for GMesCreate. Mario Party 3 has other numbers.
enum GMES_MES {
    GMES_MES_START_A, // "START": the letters open vertically
    GMES_MES_START_B, // "START", another animation
    GMES_MES_START_C, // "START", another animation
    GMES_MES_FINISH_A, // "FINISH"
    GMES_MES_FINISH_B, // "FINISH", another animation
    GMES_MES_FINISH_C, // "FINISH", bounces twice
    GMES_MES_WINNER, // name of the character and "WON!"
    GMES_MES_LOSER, // name of a character and "LOSES"; no minigame shows it
    GMES_MES_TEXT_ZOOM, // given text that stretches in and shrinks out
    GMES_MES_TEXT, // given text, shown still
    GMES_MES_TIMER, // two digits that count down
    GMES_MES_GREAT, // "GREAT!"
    GMES_MES_BRAVO, // "BRAVO!"
    GMES_MES_STRIKE, // "STRIKE!"
    GMES_MES_RECORD, // "NEW RECORD"
    GMES_MES_READY_GO, // "READY", then "GO!"
    GMES_MES_GAME_OVER, // "GAME OVER"
    GMES_MES_WINNERS_2, // two names and "WON!"
    GMES_MES_TIME_UP, // "TIME UP"
    GMES_MES_DRAW, // "DRAW"
    GMES_MES_GOAL, // "GOAL"
    GMES_MES_WINNERS_3, // three names and "WON!"
    GMES_MES_WINNERS_4, // four names and "WON!"
    GMES_MES_GOT_ITEM_A, // "GOT ITEM!"
    GMES_MES_GOT_ITEM_B // "GOT ITEM", with a different mark
};

#define GMES_STAT_NONE 0
#define GMES_STAT_EXIST (1 << 0)
#define GMES_STAT_DONE (1 << 1) // the game may go on, although the message can still be seen
#define GMES_STAT_KILL (1 << 2)

typedef struct GAMEMES {
    /* 0x00 */ u8 mesNo;
    /* 0x01 */ u8 stat;
    /* 0x02 */ s8 color;
    /* 0x03 */ u8 alpha;
    /* 0x04 */ s16 time;
    /* 0x06 */ s16 maxTime;
    /* 0x08 */ s16 step;
    /* 0x0A */ s16 angle;
    /* 0x0C */ s16 alphaAngle;
    /* 0x0E */ s16 angleSpeed;
    /* 0x10 */ f32 scaleBase;
    /* 0x14 */ f32 velY;
    /* 0x18 */ f32 bobAngle;
    /* 0x1C */ void *str;
    /* 0x20 */ s16 strGId[16];
    /* 0x40 */ s16 strSprId[16];
    /* 0x60 */ f32 x;
    /* 0x64 */ f32 y;
    /* 0x68 */ f32 scaleX;
    /* 0x6C */ f32 scaleY;
    /* 0x70 */ f32 rot;
} GAMEMES;

// src/69950.c
void GMesInit(void);
void GMesExec(Gfx **gfx);
s16 GMesCreate(s16 mesNo, ...);
s32 GMesStatGet(void);
void GMesDurationSet(s16 mesId, s16 frames);
void GMesPosSet(s16 mesId, f32 x, f32 y);
void GMesKill(s16 mesId);
void GMesClose(void);
s32 GMesBusyCheck(void);
void GMesDelaySet(s16 frames);
void GMesGlyphKill(void);
void GMesSprKill(GAMEMES *gMes);
s16 GMesStrCreateFirst(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y);
s16 GMesStrCreateScale(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y);
void GMesKillAllSpr(GAMEMES *gMes);
void GMesTimerValueSet(s16 value);
void GMesTimerEnd(void);
void GMesPreload(const void *str, s32 flags);

extern GAMEMES gMesData[];
extern u8 omPauseDisableF;

#endif
