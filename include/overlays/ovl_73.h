#ifndef _OVL_73_H
#define _OVL_73_H

// Debug minigame select menu. A second copy of overlay 00 with small differences;
// Mario Party 3 has the same screen (overlay selmenu).
//
// First screen: ten pages of up to ten games each. Up/down picks a game, left/right a page,
// A or Start selects, R changes the play mode, Z opens the player setup screen, B the page that clears the save data.
// Second screen: each controller picks a character, then the minigame starts.
// Holding L and R leaves the menu.
//
// selMenu_GameTbl state: 0 can be selected, 1 empty entry (skipped), others are drawn
// but cannot be started.

#include "ultra64.h"
#include "common_structs.h"
#include "game/object.h"

// selMenu_Input: a new press of any button or the stick that means this, or a direction that repeats while it is held
#define INPUT_UP 1
#define INPUT_DOWN 2
#define INPUT_LEFT 4
#define INPUT_RIGHT 8
#define INPUT_OK 0x10     // A
#define INPUT_CANCEL 0x20 // B
#define INPUT_OPTION 0x40 // Z
#define INPUT_START 0x80

typedef struct SelmenuItem {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ char *fmt;
} SelmenuItem;

typedef struct SelmenuSe {
    /* 0x00 */ s16 seNo;
    /* 0x02 */ s8 unk02;
    /* 0x03 */ s8 vol;
} SelmenuSe;

typedef struct SelmenuGame {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 mgNo;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ s32 ovl;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ char *name;
} SelmenuGame;

// data
extern SelmenuGame selMenu_GameTbl[];
extern u8 selMenu_GroupPatterns[][16]; // starts at the last game of the table: minigames count from 1
extern SelmenuSe selMenu_SoundTbl[];
extern u16 selMenu_TextColors[][2];
extern SelmenuItem selMenu_SetupRows[];
extern char *selMenu_ControlNames[];
extern char *selMenu_LevelNames[];
extern char *selMenu_CharNames[];
extern char *selMenu_ModeNames[];
extern u8 selMenu_CharSelectF;
extern char *selMenu_QuestLevelNames[];
extern s32 selMenu_TitleRise;
extern u16 selMenu_TitleRiseLow[]; // the low half of selMenu_TitleRise
extern s32 selMenu_SparkleNum;
extern s32 selMenu_SparkleWait;
extern char selMenu_CategoryFmt[];
extern char selMenu_ModeFmt[];
extern char selMenu_ClearTitle[];
extern char selMenu_ClearYes[];
extern char selMenu_ClearNo[];
extern char selMenu_SetupTitle[];
extern char selMenu_QuestLevelFmt[];
extern char selMenu_BoardFmt[];

// bss
extern s16 selMenu_Category;
extern s16 selMenu_Game;
extern s16 selMenu_CategoryCursor[10];
extern s16 selMenu_SetupRow;
extern s16 selMenu_SetupPlayer;
extern s16 selMenu_SetupEditF;
extern GW_PLAYER selMenu_PlayerSetup[];
extern u8 selMenu_ReadyF[];
extern u8 selMenu_CharUsedF[];
extern s16 selMenu_CharModels[];
extern s16 selMenu_IdleMotions[];
extern s16 selMenu_ReadyMotions[];
extern s16 selMenu_InitCharNo[4];
extern s8 selMenu_PrevStickX[];
extern s8 selMenu_PrevStickY[];
extern u8 selMenu_StartF;
extern s16 selMenu_BackSprId;
extern s16 selMenu_CursorSprId;
extern u16 selMenu_CursorSlot;
extern s16 selMenu_SparkleSprId;
extern s16 selMenu_SparkleSlots[];
extern f32 selMenu_CharRotY[];
extern u8 selMenu_Input[];
extern u16 selMenu_RepeatDir[];
extern u16 selMenu_RepeatTimer[];
extern u16 selMenu_RepeatWait[];

// kept in the shared memory of the game, so that the menu remembers them
extern u8 selMenuMode; // 0 GAME, 1 BOARD, 2 QUEST
extern s16 selMenuExplainF; // the debug menu shows the explanation before the minigame

void selMenu_OverlayMain(void);
void selMenu_SetCamera(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 centerX, f32 centerY, f32 centerZ);
void selMenu_UpdateInput(void);
void selMenu_Init(omObjData *obj);
void selMenu_UpdateGameList(omObjData *obj);
void selMenu_UpdateSaveClear(omObjData *obj);
void selMenu_UpdatePlayerSetup(omObjData *obj);
void selMenu_UpdateTitleAnim(void);
void selMenu_StartCharSelect(omObjData *obj);
void selMenu_UpdateCharSelect(omObjData *obj);
void selMenu_PlaySound(u16 index);
void selMenu_MoveGameCursor(s32 dir);
void selMenu_MoveCategory(s32 dir);
void selMenu_DrawShadowText(u16 x, u16 y, char *str, u16 color, u16 shadow);
void selMenu_SetDefaultGroups(void);
void selMenu_ApplyPlayerSetup(void);
void selMenu_ShuffleGroups(void);
void selMenu_ShufflePads(void);

#endif
