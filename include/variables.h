#ifndef _VARIABLES_H_
#define _VARIABLES_H_

#include "ultra64.h"
#include "common_structs.h"

extern s16 omovlhisidx;
extern omOvlHisData omovlhis[12];
extern GW_SYSTEM GwSystem;
extern GW_PLAYER gPlayers[4]; // the four players. Mario Party 3: GwPlayer

extern s16 HuAudFXVolTbl[];
extern s16 omVideoModeChangeF;
extern u16 HuGfxBufNum;
extern u16 omOvlChangeDelay;
extern u16 HuGfxVtxBufNum;
extern u16 HuGfxMtxBufNum;
extern u8 omOvlKillWaitCnt;
extern u16 omOvlAudWaitTimer;
extern u16 omOvlAudWaitTime;
extern u8 omMgReverbTbl[][2]; // reverb type and amount of each minigame
extern u8 omBoardReverbTbl[][2]; // reverb type and amount of each board
extern u16 omOvlPrev;
extern u32 omPrevOvlMain; // overlay before this one, without the result and instruction screens (0x5F, 0x6F, 0x70)
extern s16 omovlevtno; // event number that the overlay was started with
extern s16 omovlstat;
extern u8 omOvlChangeF;
extern s8 omReverbAmount;
extern s16 omReverbTypeNext;
extern s16 HuAudBankNext; // sound bank to use for the next overlay
extern u8 omVideoModeCur;
extern s32 omovl;
extern u16 omOvlEvent; // event number of the running overlay
extern MgInfo mgInfoTbl[]; // overlay, type and picture of each minigame
extern f32 CZoom;
extern Vec CRot;
extern Vec Center;

extern s32 mbStatusMgSoloPlayerNo;
extern s16 mbOvlBoardF; // load the board once the list of overlays is empty; 0 leaves the game
extern s16 mbOvlReturnF; // the board is running again after another overlay
extern s16 mbBoardMusicNo;
extern s16 mbCameraFocusMode;
extern s16 mbReturnWipeType;
extern u8 HuWinPauseF; // pause

extern s16 mbBranchHelpF;
extern s16 coasterCameraFocusMode;

extern s16 HuAudSeqId;


extern char omDbgStrBuf[];

extern u16 omSysExitReq; // the minigame or scene has to end
extern Hu3DMotionInfo* Hu3DMotionData;

extern s16 mbItemUseBtnF;

extern u16 HuPadBtnDown[]; // pad

extern u8 Hu3DBGColorF; // clear the screen with the background color

extern u16 mgItemTbl[]; // items that can be won in an item minigame
extern u16 mgItemOddsTbl[]; // chance of each item, in percent
extern s16 mgVariantSelNo; // version chosen last on the screen before a minigame, -1 for none
extern u8 mbItemPriceTbl[]; // price of each item in the shop
extern s32 mbCharNameMesTbl[]; // names of the characters, for messages
extern s32 mbKettouLoser; // player who lost the duel, -1 for a draw
extern s32 instPracticeF; // practice was chosen on the screen before a minigame
extern u8 mgPlayerOrder[];
extern u8 mgVariantNo; // which version of the minigame is played
extern s32 mbKettouWinner; // player who won the duel, -1 for a draw
extern s16 mgmodeType; // minigame type that was selected last, -1 for none

#endif
