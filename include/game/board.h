#ifndef _GAME_BOARD_H
#define _GAME_BOARD_H

#include "common.h"

#include "game/hvq.h"

#define CUR_PLAYER -1

typedef struct event_list_entry {
    s16 activation_type;
    s16 execution_type;
    void (*event_fn)();
} event_list_entry;

typedef struct event_table_entry {
    s16 space_index;
    event_list_entry *event_list;
} event_table_entry;

/* node of a CPU player's decision tree */
typedef struct DecisionTreeNonLeafNode {
    u8 type;
    union {
        s32 (*func)();
        u32 data;
        s32 signed_data;
        u16 data_u16[2];
        u8 data_u8[4];
        s8 data_s8[4];
    } node_data1;
    union {
        u32 data;
        struct DecisionTreeNonLeafNode *node_data;
        u16 data_u16[2];
        u8 data_u8[4];
    } node_data2;
} DecisionTreeNonLeafNode; // sizeof 0x0C

typedef struct MBVibrateWork {
    s16 playerNo;
    s16 vibrateStrength;
    s16 sleepTime;
    Process *proc;
} MBVibrateWork;

#define STARS_MAX 99

#define COINS_MAX 999

#define MINIGAME_ID(id) ((id) + 1)

typedef struct LinkData {
/* 0x00 */ s16 chainIndicies;
/* 0x02 */ s16 unk2;
/* 0x04 */ s16* spaces;
} LinkData;

typedef struct MBGuide {
    Object* obj;
    Process* process;
    s16 winId;
    s16 y;
} MBGuide;
typedef struct MBSprSet {
    struct MBSprSet* prev;
    struct MBSprSet* next;
    s16 amount; // members of the group and entries of model
    s16 spriteGroup;
    s16* model;
} MBSprSet;

typedef struct MBMotionShift {
/* 0x00 */ s16 motionNo;
/* 0x02 */ s16 attr;
/* 0x04 */ Object* object;
/* 0x08 */ omObjData* obj;
} MBMotionShift;

typedef struct MBArrow {
/* 0x00 */ s16 flags;
/* 0x04 */ Object* obj;
} MBArrow;

typedef struct MBArrowSel {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 num;
    /* 0x04 */ MBArrow** arrows;
    /* 0x08 */ Process* proc;
    /* 0x0C */ s16 selected;
    /* 0x0E */ s16 padNo;                            /* inferred */
    /* 0x10 */ OSMesgQueue mesgQueue;                   /* inferred */
    /* 0x28 */ OSMesg mesgBuf[16];
    /* 0x68 */ GW_PLAYER* player;
} MBArrowSel;

typedef struct MBModelPath {
    /* 0x00 */ Object *obj;
    /* 0x04 */ u16 num;
    /* 0x06 */ u16 no;
    /* 0x08 */ f32 speed;
    /* 0x0C */ Vec *points;
} MBModelPath;

typedef struct BoardStatus {
    /* 0x00 */ s8 itemDispF;
    /* 0x01 */ s8 rankOverride;
    /* 0x02 */ u8 popTimer[2];
    /* 0x04 */ u8 spaceType;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 uiVisible;
    /* 0x07 */ char pad7[1];
    /* 0x08 */ s16 spriteGroup;
    /* 0x0A */ char padA[2];
    /* 0x0C */ s16 moveFrames;
    /* 0x0E */ char padE[2];
    /* 0x10 */ f32 xPos;
    /* 0x14 */ f32 yPos;
    /* 0x18 */ f32 targetX;
    /* 0x1C */ f32 targetY;
    /* 0x20 */ f32 speedX;
    /* 0x24 */ f32 speedY;
    /* 0x28 */ f32 accelX;
    /* 0x2C */ f32 accelY;
    /* 0x30 */ omObjData* pulseObj;
    /* 0x34 */ char pad34[2];
    /* 0x36 */ s16 itemAnim[2];
    /* 0x3A */ s16 numAnim;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ char unk_3E[4];
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ s16 counts[2];
} BoardStatus; // sizeof 0x48

typedef struct HvqHeader {
    u32 magic;
    /* The compressed payload follows the tag inline. */
    union {
        HvqImageHeader image;
        /* SLIDE metadata word; the compressed byte stream follows it. */
        u8 slide[4];
    } data;
} HvqHeader;

typedef struct OverlayBgEntry {
    /* 0x00 */ u8 usedF;
    /* 0x01 */ u8 animNo;
    /* 0x02 */ s16 tileNo;
    /* 0x04 */ u16 *pixels;
    /* 0x08 */ HvqHeader *compressedData;
    /* 0x0C */ s32 compressedSize;
    /* 0x10 */ u8 *romAddr;
} OverlayBgEntry;

typedef struct MBBoardSpr {
    /* 0x00 */ s8  flags;
    /* 0x01 */ s8  parallax;
    /* 0x02 */ s16 sprGrp;
    /* 0x04 */ s16 anim;
    /* 0x06 */ s16 tpLvl;
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec vel;
} MBBoardSpr;


extern u8 Hu3DObjDitherModeLast;
extern s16 mbDlgWinId; // window of the current board message
extern s16 mbovlhisidx;
extern s32 mbGameMode;
extern s16 mbWinId;
extern omOvlHisData mbovlhis[5];
extern Object* mbKSuitModel;
extern s8 HmfPauseF;
extern s16 coinBlockSpaceIndex;
extern s16 starBlockSpaceIndex;
extern s8 mbStarLampF; // the star is reached with the lamp of the genie
extern s16 mbCameraBtnF;
extern s16 mbItemBtnF;

typedef struct BoardData {
    /* 0x00 */ s16 data[23]; // meaning depends on the board
    /* 0x2E */ s16 starModeF; // there is a true and a false star
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 koopaTalkF;
    /* 0x34 */ s16 miniKoopaCoins; // coins that Baby Bowser took, a player in the Bowser Suit gets them
    /* 0x36 */ s16 duelRivalMask;
    /* 0x38 */ s16 duelPlayerMask;
    /* 0x3A */ s16 bank_coins;
    /* 0x3C */ s16 unk_3C;
} BoardData;
extern BoardData mbBoardData;

extern s32 coasterExitOvlId;
extern s16 coasterExitOvlEvent;

extern void (*MBItemSubFunctions[14])(void); // item event hooks, set by the board overlays

extern s32 mbBackAnimNo;

/* work of the process that MBTrailCreate starts to follow an object */
typedef struct MBTrail {
    /* 0x00 */ Process *process;
    /* 0x04 */ Object *object;
    /* 0x08 */ Object *target;
    /* 0x0C */ Vec ofs;
    /* 0x18 */ f32 scale;
    /* 0x1C */ s16 type;
    /* 0x1E */ u16 flags;
} MBTrail;    /* 0x20 */

// src/512A0.c
Object *MBKSuitCreate(void);
void MBKSuitKill(void);
void MBKSuitInit(void);
void MBKSuitClose(void);
void MBKSuitMotionSet(s16 motionNo, s32 attr);
void MBKSuitMotionShiftSet(s16 motionNo, s16 start, s16 blendTime, s32 attr);
void MBKSuitMasuPut(void);
void MBKSuitMasuSet(s16 masuNo);
void MBKSuitDispOn(void);

// src/5F3B0.c
void MBStatusAllSprHide(void);
void MBStatusInit(void);
void MBStatusClose(void);
void MBStatusColorSet(u32 playerNo, s32 spaceType);
s32 MBStatusColorGet(s32 playerNo);
void MBStatusRankSet(s32 playerNo, s32 value);
void MBStatusPosSet(s32 playerIndex, s16 x, s16 y);
void MBStatusDispSideSet(s32 playerNo, s32 layout);
void MBStatusSideSet(s32 playerNo, s32 posNo);
s32 MBStatusDispMoveSet(s32 mode);
s32 MBStatusMoveCheck(void);
s32 MBStatusMgTypeGet(void);
void MBVsSprCreate(void);
void MBVsSprCreateY(f32 x, f32 y);
void MBVsSprKill(void);
void MBStatusPulseStart(s32 playerNo);
void MBStatusPulseStop(s32 playerNo);
void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF);
void MBCoinTakeCreate(s32 playerNo, s32 coinAmount);
void MBCoinTakeStop(); // one caller passes a different number of arguments
s32 MBStatusHideCheck(void);
void MBStatusHideAll(void);
void MBStatusShowAll(void);
void MBStatusDuelRivalSet(s32 playerNo);
void MBStatusDuelMapInit(); // one caller passes a different number of arguments
void MBStatusDuelClose(void);
void MBStatusDuelPlayerSet(s32 playerNo1, s32 playerNo2);
void MBStatusTradeFirstMove(void);
void MBStatusTradeSecondMove(void);
void coasterStatus_WorldCreate(void);
void coasterStatus_LifeCreate(void);
void coasterStatus_CoinCreate(void);
void coasterStatus_Create(void);
void coasterStatus_WorldKill(void);
void coasterStatus_LifeKill(void);
void coasterStatus_CoinKill(void);
void coasterStatus_Kill(void);
void MBStatusItemSprReinit(s32 playerNo);
void MBStatusItemDispSetAll(s32 dispF);
s32 MBStatusItemDispGet(s32 playerNo);
void MBStatusItemOfsApply(s32 playerNo, f32 xOfs, f32 yOfs);
void MBStatusItemSprPosGet(s32 playerNo, f32 *x, f32 *y);
void MBStatusItemPosSet(s32 playerNo, s16 x, s16 y);
void MBStatusItemTPLvlSet(s32 playerNo, s16 alpha);
void MBStatusItemRotSet(s32 playerNo, f32 rot);

// src/50E70.c
MBGuide *MBGuideCreate(s32 *motions, s32 y);
void MBGuideKill(MBGuide *guide);
void MBGuidePosSet(MBGuide *guide, s16 winY, s16 ofsY);

// src/4D660.c
MBHelpWin *MBHelpWinCreate(s16 type, s16 y, u8 hideable);
void MBHelpWinKill(MBHelpWin *work);
void MBItemWarpBlockSwapInit(void);
s32 sMBItemWarpBlockRivalGet(void);
void MBItemWarpBlockSwapCreate(void);
void MBItemHookSet(s32 idx, void (*func)());
void MBItemSelExec(s32 playerNo);
void MBItemViewExec(s32 playerNo);
void MBItemDescExec(s32 playerNo);
void MBItemKSuitWalkExec(void);
void MBItemMajinLampStarExec(void);
void MBItemKoopaBombGetExec(void);
s32 MBItemKoopaBombCheck(void);
void MBKoopaTurnStartExec(void);
void MBKoopaTurnEndExec(void);
void MBKoopaWalkExec(void);

// src/58080.c
s32 MBWinBlankCharCreate(s16 x, s16 y, s32 w, s32 h);
void MBWinSpinOpen(s32 win);
void MBWinSpinClose(s32 win);
void MBWinComWaitSet(s32 speed);
s32 MBWinComWaitGet(void);
void MBWinInputWait(s32 winId, s32 playerNo);
void MBWinInputTextWait(s32 winId, s32 playerNo);
void MBWinPairInputWait(s32 winId, s32 playerNo1, s32 playerNo2);
void MBWinAnyInputWait(s32 winId);
void MBPlayerChoiceExec(s32 winId);
void MBDlgWinChoiceWait(s32 winId);
void MBTweenInit(void);
void MBTweenStoppedKill(void);
omObjData *MBTweenMoveCreate(s32 player, Vec *pos, s32 time, Object *target);
omObjData *MBTweenArcCreate(s32 target, Vec *pos, s32 time, Vec *rot);
omObjData *MBTweenTurnCreate(s32 player, Vec *target, s32 time, Object *model);
void MBModelJumpSet(Object *obj, f32 speed, f32 gravity);
void MBModelJumpWait(Object *obj);
void MBCameraProcKill(void);
s32 MBStarModelCreate(void);
s32 MBCoinModelCreate(void);
void MBMotionEndShiftInit(void);
void MBMotionEndShiftClose(void);
u32 MBMotionEndShiftSet(Object *model, s16 motion, s16 attr);
void MBMotionShiftSetQuick(Object *obj, s16 motion, s32 attr);
void MBModelMotionWait(Object *obj);
void MBSprSlotInit(void);
void MBSprSlotKill(s32 index);
void MBSprSlotKillAll(void);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);
void MBSprSlotPosSet(s32 index, s32 x, s16 y);
void MBSprSlotTPLvlSet(s32 index, u8 alpha);
void MBSprSlotScaleSet(s32 index, f32 x, f32 y);
void MBSprSlotAttrSet(s32 index, s32 attr);
void MBSprSlotAnmSpeedSet(s32 index, f32 speed);
void MBSprSlotColorSet(s32 index, u8 r, u8 g, u8 b);
void MBEffSlotInit(void);
s32 MBEffSlotCreate(s32 dataNum, s16 count);
void MBEffSlotStart(s32 index, f32 x, f32 y, f32 z, s16 mode);
void MBEffSlotKill(s32 index);
void MBTexAnimSlotInit(void);
void MBTexAnimSlotKillAll(void);
s32 MBCameraPosMoveStart(Vec *from, Vec *to, f32 speed);
s32 MBPlayerRankGet(s32 player);
void MBPlayerButtonWait(void);
void MBMusicPauseFadeDown(void);
s32 MBRand(f32 max);
void MBPlayerVibrateSet(s32 player, s32 strength);
s32 MBModelMoveStepKeep(Object *obj, Vec *target, f32 speed);
s32 MBModelMoveStep(Object *obj, Vec *target, f32 speed);
MBModelPath *MBModelPathCreate(Object *obj, f32 speed, u16 num, Vec *points);
s32 MBModelPathStep(MBModelPath *p);
s32 MBModelTurnStep(Object *obj, Vec *target, f32 speed);
void MBCameraZoomPosMove(Vec *pos, f32 from, f32 to, u32 time);
void MBModelHookSet(Object *obj, const char *hook, s16 model);
void MBModelHookReset(s16 model);
s32 MBWinBlankCreate(s32 x, s32 y, s16 w, s16 h);
void MBGuideFaceCreate(Object *obj, s16 motion, s16 chr, s32 dataNum);
void MBPlayerEyeMotionCreate(GW_PLAYER *player, s16 anim, s16 motion);
void MBGuideFaceSet(Object *obj, s32 dataNum);
void MBPlayerEyeMotionSet(GW_PLAYER *player, s16 motion);
void MBGuideFaceStop(Object *obj);
void MBGuideFaceStart(Object *obj);

// src/4F650.c
void MBTelopInit(void);
void MBTelopClose(void);
void MBTelopMgTypeCreate(s32 forceType);
s32 MBTelopMgTypeStatGet(void);
void MBTelopMgTypeKill(void);
Process *MBTelopCreate(s32 playerNo);

// src/57150.c
void MBPlayerPosMasuSet(s16 playerNo, s16 spaceIdx);
void MBVecDirGet(Vec *from, Vec *to, Vec *dir);
void MBVecForwardSet(Vec *out);
void MBPlayerForwardSet(s16 playerNo);
void MBModelCameraFace(Object *obj);
void MBPlayerMasuSwap(s16 playerNo1, s16 playerNo2);
void MBPlayerMasuColorSet(s16 playerNo, s16 spaceType);
s16 MBTotalStarGet(void);
s16 MBRandCheck100(s8 percent);
s16 MBTurnRemain(void);
s16 MBPadStickTiltCheck(s16 padNo, f32 min);
void MBWinComWaitSpeedSet(s16 index);
Process *MBVecTurnCreate(Vec *from, Vec *to, Vec *out, s32 frames);
void MBPlayerTurnMasu(s16 playerNo, s32 frames, s16 masuAbsIndex);
Process *MBPlayerPosMoveCreate(Vec *from, Vec *to, Vec *outVec, s32 interpolationTime);
void MBPlayerPosMoveSet(s16 playerNo, s32 interpolationFrameTotal);
Process *MBPosStepCreate(Vec *from, Vec *to, Vec *out, f32 speed);
Process *MBPosStepEndCreate(Vec *from, Vec *to, Vec *out, f32 speed);
void MBMoveMasuSet(s16 playerNo, s16 link, s16 idx);
void MBMoveNextMasuSet(s16 playerNo, s16 link, s16 idx);
s32 MBStarGetExitCheck(void);
void MBMasuStarModeSet(void);

// src/67FA0.c
void MBPlayerMapModelSet(void);
void MBPlayerMapModelReset(void);
void MBMapScrollExec(s32 padNo);

// src/459D0.c
void MBDebugPlayerStatPrint(s16 x, s16 y);
void MBDebugTotalStarPrint(s16 x, s16 y);
void MBDebugMgCountPrint(s16 x, s16 y);
void MBDebugYobidasiPrint(s32 x, s16 y);
void MBDebugStarPrint(s16 x, s16 y);
void MBDebugTurnPrint(s16 x, s16 y);

// src/43E90.c
void MBModelInit(void);
void MBModelClose(void);
Object *MBModelCreate(u8 type, s32 *dataPtr);
Object *MBModelFileCreate(s32 dataNum, s32 shadowDataNum, f32 scale, f32 shadowScale, s32 *motionList);
void MBModelTempAllocFree(Object *object);
void MBModelChange(Object *object, u8 type);
Object *MBModelLinkCreate(Object *src);
void MBModelDispOn(Object *object);
void MBModelDispOff(Object *object);
void MBModelKill(Object *object);
void MBMotionSet(Object *object, s16 motionNo, u16 attr);
void MBMotionShiftSet(Object *object, s16 motionNo, s32 start, s32 blendTime, u16 attr);
u16 MBMotionCheck(Object *obj);
omObjData *MBModelTurnCreate(Object *model, Vec *target, s32 frames);

// src/5B9B0.c
void sMBPauseGuideHeadSet(MBGuide *guide);
void sMBPauseGuideMove(MBGuide *guide, s16 x);
void MBPauseCreate(s32 padNo);
s16 GetCurrentPlayerIndex(void);
GW_PLAYER *BoardPlayerGet(s32 player);
s32 MBPlayerComCheck(s16 player);
void MBPlayerCoinAdd(s32 playerNo, s32 amount);
s32 BoardSpaceGet(s32 playerNo, s32 coins);
void MBPlayerMotionSet(s32 playerNo, s16 motionNo, u16 attr);
void MBPlayerMotionShiftSet(s32 playerNo, s16 motionNo, s16 start, s16 blendTime, u16 attr);
void MBPlayerComLevelReset(s32 playerNo);
void MBPlayerModelCreate(s16 playerNo, s32 *motions, s32 type);
void MBPlayerModelMotCreate(s16 playerNo, s32 *motionList);
void MBPlayerModelDefaultCreate(s16 playerNo);
void MBPlayerModelNoMotCreate(s16 playerNo);
void MBPlayerModelKill(s16 playerIndex);
void MBPlayerModelInit(void);
void MBPlayerModelClose(void);
void MBGuideStub(void);

// src/54CB0.c
void MBMasuInit(void);
void MBMasuArrowAngleAdd(f32 angle);
void MBMasuClose(void);
void MBMasuBmpChange(s16 modeNo);
void MBMasuStarSet(s32 starNo, s16 spaceIdx);
s32 MBMasuCreate(s32 dirId, s32 fileId);
void MBMasuKill(void);
SpaceData *GetSpaceData(s16 spaceIdx);
s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx);
s16 MBMasuLinkNumGet(u16 linkIdx);
void MBMasuLinkFind(s16 spaceIdx, s16 *link, s16 *index);
s16 MBMasuLinkFindOther(s16 spaceIdx, s16 *linkNo, s16 *idxOut);
void MBMasuTypeSet(s16 spaceIdx, s32 newSpaceType);
void MBMasuPopStart(s16 spaceIdx);
void MBMasuEventTblAdd(event_table_entry *tbl);
s32 MBMasuEventCall(s16 spaceIdx, s16 type);
void MBMasuEventResultSet(s32 result);
void MBMasuCurSet(s16 spaceIdx);
s16 MBMasuCurGet(void);
s16 MBMasuKakusiBlockGet(u8 blockNo);
void MBMasuBlockTblSet(s16 *tbl);
void MBMasuBlockTblExtSet(s16 *tbl);

// src/437E0.c
f32 MBVecAngleGet(Vec *vec);
void MBVecNormalize(Vec *vec);
void MBVecRotateY(Vec *vec, f32 angle);
f32 MBVecAngleBetweenGet(Vec *a, Vec *b);

// src/5EF10.c
void MBScissorFullSet(void);
void MBScissorClosedSet(void);
Process *MBScissorWipeOut(void);
Process *MBScissorWipeIn(void);
void MBSprSetInit(void);
void MBSprSetCloseAll(void);
MBSprSet *MBSprSetCreate(s16 memberNum, s16 type);
void MBSprSetKill(MBSprSet *set);

// src/74AA0.c
void coaster_OvlCallInit(void);
void coaster_OvlCallExec(void);
void coaster_OvlEnd(void);
void coaster_WorldStart(void);
void coaster_ObjectSetup(s32 backNo, s16 masuNo);
void coaster_Exit(void);
void coaster_MapStart(s32 mode);
void coaster_ExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF);
void coaster_ExitWorldSet(s32 world, s32 event, s32 wipeType, s32 musFadeF);
void coaster_CarAngleModeSet(s32 mode);
void coaster_ExitMapSet(void);
void coaster_PosSave(void);
void coaster_PosLoad(void);
void coaster_WorkBackup(void);
void coaster_WorkRestore(void);
s32 coaster_FlagCheck(s32 flag);
void coaster_FlagSet(s32 flag);
void coaster_FlagClear(s32 flag);
s32 coaster_BackupFlagCheck(s32 flag);
void coaster_BackupFlagSet(s32 flag);
void coaster_BackupFlagClear(s32 flag);
void LightDebugOpen(void);
void LightDebugClose(void);

// src/41B20.c
void MBArrowSelKill(MBArrowSel *sel);
// Messages for MBArrowSelMesgSend; 0 and up pick the arrow with that number.
enum {
    MB_ARROW_NONE = -6, // no arrow is picked
    MB_ARROW_CANCEL,
    MB_ARROW_CONFIRM,
    MB_ARROW_PREV,
    MB_ARROW_NEXT
};
s32 MBArrowSelMesgSend(MBArrowSel *sel, s32 mesg);
s32 MBArrowSelStart(MBArrowSel *sel, s16 playerNo, s32 flags);
s32 MBArrowSelWait(MBArrowSel *work);
MBArrowSel *sMBArrowSelSpacesCreate(s16 playerNo, s16 *spaces, s32 modelNo);
MBArrowSel *MBArrowSelSpacesCreate(s16 playerNo, s16 *spaces);

// src/4A500.c
MBTrail *MBTrailCreate(Object *target, s16 param);
void MBTrailStop(MBTrail *work);
void MBTrailKillAll(void);

// src/4ABB0.c
void MBMgCallHisInit(void);
void MBMgCallInit(void);
void MBMgCallClose(void);
void MBMgCallListCreate(s32 type);
void MBMgCallListStart(void);
void MBArrayShuffle(u8 *output, s32 count);
Process *MBMgCallCreate(void);
Process *MBMgCallBattleCreate(s32 playerNo);
Process *MBMgCallTutorialCreate(void);
void MBCoinChangeInit(void);
void MBCoinChangeKillAll(void);
void MBCoinChangeStatusCreate(s32 player, s32 coins);
void MBCoinChangeCreate(s32 player, s32 coins);

// src/63670.c
void MBOvlCall(s32 overlayID, s16 event, s16 stat);
void MBOvlCallInit(void);
void MBOvlCallExec(void);
void MBOvlBoardEnd(void);
s16 MBOvlReturnCheck(void);
void sMBOvlEventCall(s16 event);
s32 MBGameModeGet(void);
void MBObjectSetup(s32 bgNo, s16 mapNo, s32 mapArg, s32 unused);
void MBExit(void);
void MBExitHookSet(void (*arg0)(void));
void MBBoardMusicNoSet(s32 value);
s16 MBBoardMusicNoGet(void);
void MBCameraFocusModeSet(s32 value);
void MBCameraFocusStaticPosSet(Vec *pos);
void MBCameraFocusVecSet(Vec *focus);
void MBNextPlayerTurn(void);
s32 MBLast5Check(void);
void MBPlayerPosFixSet(s32 playerNo, s32 frames);
s32 MBPlayerJumpCheck(s32 playerNo);
s32 MBKettouExec(GW_PLAYER *player);
void MBHelpBoardCreate(void);
void MBHelpBoardKill(void);
void MBGameModeWarpSet(void);
void MBGameModeMajinLampSet(void);
void MBStart(u32 startNo);
void ovlEventCall(OvlEntrypoint *table, s16 event);
void MBExitReloadSet(s16 wipeType);
void MBExitWipeSet(s32 value);
void MBExitOvlSet(s32 ovlId, s16 event, s16 wipeType);
void MBExitReqSet(s32 unused);
s16 MBExitTypeGet(void);
void MBCameraViewSnap(Vec *pos);
void MBPlayerVibrate(s16 playerIndex, s16 vibrationStrength);
MBVibrateWork *MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
void MBPlayerVibrateObjKill(MBVibrateWork *work);

// src/743F0.c
void coasterPause_Create(s32 playerNo);

// src/426A0.c
void MBMapFullInit(s32 backNo);
void MBMapFullClose(void);
s32 MBMapFullIconObjAdd(s8 type, Object *obj, s16 ofsX, s16 ofsY);
void MBMapFullIconKill(s32 iconNo);
void MBMapFullIconPosAdd(s8 type, Vec *pos, s16 ofsX, s16 ofsY);
void MBMapFullExec(s32 playerPadNo);

// src/69060.c
void *HuMemHeapInit(void *ptr, u32 size);
void *HuMemMemoryAlloc(HeapNode *heap, s32 size);
void HuMemMemoryFree(void *ptr);
void *HuMemMemoryRealloc(HeapNode *heap, void *mem, u32 new_size);
u32 HuMemUsedMemorySizeGet(HeapNode *heap);
u32 HuMemUsedMemoryBlockGet(HeapNode *heap);
s32 HuMemMemoryAllocSizeGet(s32 value);

// src/565E0.c
void sMBDlgWinTextWait(s32 winId, s32 playerNo);
s16 MBWinCreate(s16 portrait, s16 *size, s16 y);
void MBWinInsertOpen(s32 mesNo, char *str0, u32 str1, u32 str2, u32 str3, u32 str4);
void MBWinTextWait(s32 playerNo);
void MBWinCloseKill(void);
void MBDlgResultWinExec(s32 mesNo);
void MBDlgWinExecY(s16 portrait, s32 mesNo, s32 y);
void MBDlgWinExec(s32 portrait, s32 mesNo);
void MBDlgWinExecAny(s16 portrait, s32 mesNo);
void MBDlgWinExecYAny(s16 portrait, s32 mesNo, s16 y);
void MBDlgWinCreate(s32 portrait, s32 mesNo);
void MBDlgWinReopen(void);
void MBDlgWinClose(void);
void MBDlgWinKill(void);
void sMBDlgWinInsertCreate(s16 portrait, u32 mess, s32 insert0, s32 insert1, s32 insert2, s32 insert3, s32 insert4, s16 winType);
void MBDlgWinInsertCreate(s16 portrait, u32 mess, s32 insert0, s32 insert1, s32 insert2, s32 insert3, s32 insert4);
void MBDlgWinInsertCreateYAny(s16 portrait, s32 mess, const char *insert0, const char *insert1, const char *insert2, const char *insert3, const char *insert4, s16 y);
void MBDlgWinPromptWait(void);
void MBDlgWinPromptWaitAny(void);
void MBDlgWinTabWidthSet(s32 value);
void MBDlgWinFlagInit(void);

// src/45400.c
s16 MBComTreeExec(DecisionTreeNonLeafNode *node);
void MBItemSelNoSet(s32 (*func)(void));
s32 MBComItemDecide(void);

// src/51630.c
void MBBackDataInit(u8 *romAddr);
void MBBackStateInit(void);
void MBBackClose(void);
void MBBackLoad(s32 backNo);
void MBBackKill(void);
void MBBackDecodeFast(void);
void MBBackDecodeSlow(void);
void MBBackDecodeStart(void);
void MBBackDecodeStop(void);
void MBBackDecodeOff(void);
f32 MBBackMdlScaleGet(void);
f32 MBCameraZoomGet(void);
void MBCameraZoomSet(f32 zoom);
Process *MBCameraZoomMotStart(f32 zoom);
void MBBackScaleProcKill(void);
void MBCameraNearFarSet(f32 nearZ, f32 farZ);
void MBCameraScrollDivSet(f32 div);
f32 MBCameraScrollDivGet(void);
u16 MBCameraPos3DSet(Vec *pos);
u16 MBCameraPos2DSet(Vec2f *pos);
void MBCameraPos3DGet(Vec2f *pos);
void MBCameraPos2DGet(Vec2f *pos);
void MBCamera3Dto2D(Vec *pos, Vec2f *screen);
void MBBackTPLvlSet(u8 alpha);
void MBCameraSpeedSet(f32 speed);
f32 MBCameraSpeedGet(void);
s32 MBCameraStopCheck(void);
void MBBackAnimInit(void);
void MBBackAnimCreate(s32 index);
void MBBackAnimKill(void);
void MBBackAnimClose(void);
void MBBackAnimOn(void);
void MBBackAnimOff(void);
void MBBackAnimStart(void);
void MBBackAnimStop(void);
void MBBackHvqDataInit(void);
void MBBackChange(s32 backNo);
void MBCameraOffsetSet(s16 x, s16 y);
void MBCameraScrPosSet(s16 x, s16 y);

// src/46250.c
void MBDiceSoundStart(s32 playerNo);
void MBDiceValInit(void);
void MBDiceInit(void);
void MBDiceNumberSprCreate(s32 diceNo);
void MBDiceNumberDisp(s32 playerNo);
void MBDiceNumberObjKill(s32 playerNo);
s32 MBDiceNumberKill(s32 playerNo);
void MBDiceNumberDec(s32 playerNo);
void MBDiceBlockDispOff(s32 playerNo);
void MBDiceBlockHide(s32 playerNo);
void MBDiceBlockDispOn(s32 playerNo);
void MBDiceBlockShow(s32 playerNo);
s16 MBDiceBlockCreate(s32 playerNo);
void MBDiceBlockKill(s32 playerNo);
void MBDiceKillAll(void);
void MBDiceBlockHit(s32 diceNo);
void MBDiceTurnOrderSet(void);
void MBDiceValSet(s32 playerNo, s32 val);
void MBDiceValForceSet(s32 playerNo, s32 val);
s32 MBDiceValGet(s32 playerNo);
s32 sMBDiceValEventGet(s32 diceNo);
Process *MBDiceRollCreate(s32 playerNo);
Process *MBDiceStarRollCreate(s32 playerNo);
Process *MBKakusiStarCreate(s32 playerNo);
Process *MBKakusiCoinCreate(s32 playerNo);
u8 MBHitBlockWaitGet(void);
void MBHitBlockWaitSet(void);
void MBHitBlockWaitReset(void);
void MBDiceSoundStop(s32 playerNo);
void MBDiceSoundResume(s32 playerNo);
void MBDiceModeSet(s8 mode);
void MBDiceNumSet(s32 playerNo, s32 num);
void MBMusicFadeUp(void);

extern u8 mbMgColorTbl[]; // text color of each minigame's name
extern s32 *mbGuideMotionTblTbl[]; // motion list of the guide on each board
extern f32 mbGuideRotXTbl[]; // tilt of the guide on each board, in degrees
extern s32 *mbPlayerMotionTbl[];
extern s32 mbItemIconFileTbl[]; // small picture of each item
extern s8 mbExplainSetting; // explanation setting of the last game, -1 if there was none
extern s8 mbMesSpeedSetting; // message speed of the last game, -1 if there was none
extern s32 mbTurnVoiceOffF; // the player whose turn it is can't call out with L
extern s32 coasterFinalCnt; // counts frames in coasterFinal_ExitWait
extern u8 omKeepSoundF;
extern s16 mbSubMusId;
extern Object *mbStarGuideObj; // the guide that stands next to the star
extern u16 mbBattleCoins; // coins that the battle minigame is played for
extern s16 mbMgNumBattle; // battle minigames played in this game
extern s16 mbStatusMoveTime;
extern s16 mbMgNum2vs2; // 2 vs 2 minigames played in this game
extern Object *coasterCarObj;
extern Vec2f mbStatusMoveAccel;
extern s16 coasterMgIndex;
extern s16 HuSprReplayHookModelId;
extern s16 mbMgNumItem; // item minigames played in this game
extern s16 coasterMgLevel;
extern Vec2f mbVsSprVel;
extern s16 mbMgNum1vs3; // 1 vs 3 minigames played in this game
extern s16 kakusiMasuCoin;
extern s16 kakusiMasuStar;
extern s32 mbDiceMoveNum; // spaces that the player still has to move
extern s16 mbMapFullStat;
extern BoardStatus mbStatusData[]; // status boxes of the players
extern s16 mbMgNum4P; // 4 player minigames played in this game
extern s32 mbBackNo;
extern MBMotionShift mbMotionEndShiftObjs[16];

#endif
