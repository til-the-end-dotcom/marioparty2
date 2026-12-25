/*
 * The choices before a game: number of players, characters, level of the computer players, length, bonus stars, mode
 * and coins at the start. The scene is the inside of the warp pipe; every choice is on a panel that swings in.
 *
 * The event number picks the list of choices (msetup_Main): 0 board game (msetup_SequenceBoard), 1 Mini-Game Park
 * (msetup_SequencePlayers), 2 Mini-Game Stadium (msetup_SequenceMode), 3 Mini-Game Coaster (msetup_SequenceCoaster).
 * Rules Land (board 8) has no choices: msetup_SequenceRules only announces it. A choice returns FALSE after B and the
 * list goes one step back. msetup_Setup keeps the choices until msetup_SetupApply writes them to the players.
 *
 * Mario Party 3 has the same screen (overlay msetup).
 */
#include "common.h"
#include "game/mgmode.h"
#include "types.h"
#include "game/board.h"
#include "game/coaster.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"

typedef struct PathPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} PathPoint;

typedef struct PlayerCursor {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 port;
    /* 0x02 */ u8 count;
    /* 0x04 */ s16 index;
    /* 0x06 */ s16 state;
    /* 0x08 */ s16 next;
    /* 0x0A */ s16 current;
    /* 0x0C */ PathPoint *points;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
} PlayerCursor;

typedef struct FrameWork {
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 count;
    /* 0x04 */ char unk_04[0x28];
} FrameWork;

typedef struct CameraPose {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
} CameraPose;

typedef struct ParkSetup {
    /* 0x00 */ u8 port[4];
    /* 0x04 */ u8 character[4];
    /* 0x08 */ u8 level[4];
    /* 0x0C */ u8 coins[4];
    /* 0x10 */ u8 playerCount;
    /* 0x11 */ u8 comCount; // computer players
    /* 0x12 */ u8 length;
    /* 0x13 */ u8 bonus;
    /* 0x14 */ u8 padCount;
} ParkSetup;

typedef struct ModelMoveWork {
    /* 0x00 */ s8 index;
    /* 0x04 */ f32 speed;
    /* 0x08 */ Vec target;
    /* 0x14 */ Vec pos;
} ModelMoveWork;

typedef struct PanelText {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 height;
    /* 0x08 */ char *text;
} PanelText;

/* the fields of a saved coaster game that its panel shows */
typedef struct CoasterSummary {
    /* 0x00 */ u8 minigame;
    /* 0x01 */ u8 character[2];
    /* 0x03 */ u8 lives;
    /* 0x04 */ u8 coins;
    /* 0x05 */ u8 difficulty;
    /* 0x06 */ u8 stage;
} CoasterSummary;

typedef struct CpuLevels {
    /* 0x00 */ s16 values[4];
} CpuLevels;

extern s16 msetup_MesWin; // window of the messages
extern s16 msetup_CursorSpr; // the cursor
extern s16 msetup_CursorOnF; // the hand cursor is shown
extern u16 msetup_CursorX; // x of the cursor
extern u16 msetup_CursorY; // y of the cursor
extern s16 msetup_CursorPlaceNo; // place of the cursor
extern u16 (*msetup_CursorPlaces)[2];
extern s16 msetup_CursorSpeed; // frames of a move of the cursor
extern PlayerCursor *msetup_PlayerCursors[]; // cursors of the players
extern u16 msetup_ExitF; // the screen ends
extern s16 msetup_ExitReadyF; // can the screen be left
extern s16 D_800FD390_FDF90[];
extern void *msetup_HeapWork; // memory that is freed at the end
extern s16 msetup_Models[]; // models of the screen
extern s16 msetup_Motions[]; // motions of the models
extern Vec msetup_CameraRot; // direction of the camera
extern f32 msetup_CameraFov; // field of view
extern f32 msetup_CameraNear; // nearest distance that is drawn
extern f32 msetup_CameraFar; // farthest distance that is drawn
extern s8 msetup_CameraFixF; // the camera doesn't move
extern Vec msetup_CameraPos; // position of the camera
extern Vec msetup_CameraAt; // what the camera looks at
extern s16 msetup_CursorPlaceBuf[][2]; // places of the cursor
extern s8 msetup_CharacterUseF[]; // which characters are taken
extern Vec2f msetup_SignPos; // place of the sign on the screen
extern CameraPose *msetup_ViewWork; // places of the camera in use
extern s16 msetup_CharacterPos[][2]; // places of the faces
extern ParkSetup msetup_Setup; // all that was chosen
extern ModelMoveWork *msetup_PlayerModels[]; // models of the players
extern s16 msetup_VoicePan; // from which side a voice is heard
extern s16 msetup_ControlPort; // controller that chooses
extern s16 msetup_ExitMode; // how the screen is left
extern s16 msetup_NextOvl; // overlay that comes next
extern s16 msetup_NextEvent; // its event
extern s16 msetup_NextStat; // its status
extern s16 msetup_MesWinF; // does the window of the messages exist
extern s16 msetup_DropF; // the screen is left: window and guide go
extern s16 msetup_StartF; // the game starts
extern s16 msetup_FinishF; // all is chosen
extern s16 msetup_SequenceNo; // step of the setup
extern s16 msetup_SequenceBackF; // one step back
extern s16 msetup_PlayerCursorCount; // number for the next cursor
extern s16 msetup_PlayerModelCount; // number for the next model
extern s16 msetup_BoardNo; // the board, 7 for Rules Land, 6 when no board was chosen
extern s16 msetup_ModeNo; // mode that was chosen
extern s16 msetup_PlayerNumberPos[][2]; // places of the pictures
extern PanelText msetup_SavePanelText[]; // texts of the saved coaster game
extern s16 msetup_SaveWin[]; // windows of the saved game
extern s16 msetup_LevelNo[]; // level of the computer players, shown over the figures; -1 none
extern s16 msetup_CoinNo[]; // choice of the coins at the start, shown over the figures; -1 none
extern s16 msetup_ModeBackSpr[]; // background of each mode
extern s16 msetup_ModeSpr[]; // the modes
extern f32 msetup_BackgroundScroll; // how fast the pipe moves past
extern f32 msetup_BackgroundScrollStart; // speed at the start of the exit
extern s8 msetup_CoasterLoadF; // go on with the saved game
extern s16 msetup_TypeBoughtCount[]; // minigames of each type that were bought
extern s16 msetup_TypeTotal[]; // all minigames of each type
extern s16 msetup_TypeToBuyCount[]; // minigames of each type that are known but not bought
extern s16 msetup_GameBoughtCount; // minigames that were bought
extern s16 msetup_GameToBuyCount; // minigames that are known but not bought
extern s16 msetup_TypeBoughtList[][30]; // these minigames
extern s16 msetup_TypeToBuyList[][30]; // these minigames
extern ModelPose msetup_ModelTbl[]; // models of the screen
extern s32 msetup_HostFile[]; // host of each board
extern s32 msetup_HostMotionFile[]; // motion of each host
extern Process *msetup_PlayerProcs[]; // tasks of the cursors and models of the players
extern CameraPose msetup_ViewTbl[]; // places of the camera
extern u8 msetup_CursorPort; // controller of the next cursor
extern s32 msetup_LevelSignFile[]; // small pictures of the levels
extern s32 msetup_CoinSignFile[]; // small pictures of the coins
extern s16 msetup_CoasterStep; // step of the setup of the coaster
extern CoasterSummary msetup_CoasterSave; // the saved coaster game
extern s16 msetup_BackgroundF; // is the background moved
extern s32 msetup_SaveFaceFile[]; // faces of the characters
extern u32 msetup_SaveIconFile[]; // icons of the characters
extern s16 msetup_ModeAnim[]; // pictures of the modes
extern s16 msetup_ModeBackAnim; // picture behind the modes
extern s32 msetup_ModeFile[]; // pictures of the modes
extern Vec msetup_ModePos[][3]; // places of the modes, by their number
extern char *msetup_LengthNodeName[]; // parts of the clock with the numbers of turns
extern u8 msetup_CoinNumberTbl[]; // coins for each choice
extern s32 msetup_CoinNumberFile[]; // pictures of the coins for each choice
extern s16 msetup_SelectNo; // entry that was chosen
extern u8 msetup_PlayerNumberComTbl[]; // which places are played by the computer, by number of players
extern s32 msetup_LevelFile[]; // pictures of the levels
extern s16 msetup_BonusAnim[]; // pictures for bonus stars on and off
extern s16 msetup_BonusSpr[]; // the two pictures
extern CursorPlace msetup_BonusPos[]; // their places
extern s32 msetup_CharacterFaceFile[]; // faces of the characters
extern s32 msetup_CharacterNameFile[]; // names of the characters

void msetup_CursorJump(s16 index);
void msetup_CursorPlaceSet(s16 point);
void msetup_PlacePosSet(s16 index, Vec2f *pos, s16 x, s16 y);
void msetup_SaveWinFollow(s16 unused, s16 index);
s32 msetup_MesWait();
void msetup_MesClear();
void msetup_CursorFadeProc(void);
void msetup_CursorTableSet(u16 (*points)[2]);
void msetup_MesSet(s32);
void msetup_ExitStart(void);
void msetup_ExitWait(omObjData *);
void msetup_ModelPoseSet(ModelPose *, s16, s16);
void msetup_PlaceSprSet(s16 index, s16 sprite, s16 x, s16 y);
void msetup_PlacesClear(void);
void msetup_HookScreenPosGet(s16 model, Vec2f *out, f32 (*mtx)[4]);
void msetup_CameraMoveExec(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work));
void msetup_CameraSet(s16 index);
s16 msetup_PlaceNextGet(s16 from, s16 count, s16 stickX, s16 stickY);
s32 msetup_PlayerNumberSelect(void);
s32 msetup_CharacterSelect(void);
s32 msetup_LevelSelect(s16 count);
s32 msetup_LengthSelect(void);
s32 msetup_BonusSelect(void);
s32 msetup_ModeSelect(void);
s32 msetup_CoinNumberSelect(void);
void msetup_LengthModelMove(s16 reverse);
void msetup_ModeModelMove(s16 reverse);
void msetup_ExitDrop(void);
void msetup_Finish(void);
void msetup_ExitWipe(void);
void msetup_SetupApply(void);
void msetup_LevelSprPosSet(s16 sprite);
void msetup_PlayerModelMove(s16 index, f32 x, f32 y, f32 z);
void msetup_ExitCameraCallback(FrameWork *work);
void msetup_PadCheck(void);
void msetup_Main(void);
void msetup_SequenceBoard(void);
void msetup_SequencePlayers(void);
void msetup_SequenceMode(void);
void msetup_SequenceRules(void);
void msetup_SequenceCoaster(void);
void msetup_PlayerCursorProc(void);
void msetup_PlayerModelProc(void);
void msetup_LevelSignProc(void);
void msetup_CoinSignProc(void);
void msetup_BackgroundProc(void);
void msetup_GuideOpening(void);
void msetup_GamesCount(void);
void msetup_MesAskLeave(void);
s32 msetup_MesWaitChoice1(void);
void msetup_EspHookPosSet(s16 model, s16 sprite, char *node);
void msetup_ExitCheck(omObjData *obj);
void msetup_CursorProc(void);
void msetup_CursorSpeedSet(s16 time);
void msetup_CameraProc(void);
void msetup_ModelListCreate(ModelPose *poses);
s32 msetup_SaveShow(void);
void msetup_WinCreate(void);
void msetup_PlayerNumberSprPosSet(s16 sprite, s16 index, s16 columns);
void msetup_MesInsert(u32 mess, s32 index);
void msetup_SprPosGet(s16 id, CursorPlace *pos);
void msetup_CharacterSprPosSet(s16 sprite, s16 index);
void msetup_SpriteFollow(s16 sprite, s16 index);
void msetup_PlayerCursorActiveSet(s16 index, s8 active);
void msetup_PlayerCursorPlaceSet(s16 slot, s16 point);
s32 msetup_PlayerCursorStateGet(s16 index);
void msetup_PlayerCursorStateSet(s16 slot, u16 state);
s32 msetup_PlayerCursorNextGet(s16 index);
void msetup_PlayerCursorPlacesSet(PathPoint *points, s8 count);

// Overlay entry: creates the camera, the tasks and the music.
void msetup_OvlEntry(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(51, 25);
    HuWinInit();
    omSysObjInit();
    msetup_CameraFov = 49.0f;
    msetup_CameraNear = 80.0f;
    msetup_CameraFar = 8000.0f;
    Hu3DCamSetPerspective(0, msetup_CameraFov, msetup_CameraNear, msetup_CameraFar);
    omAddObj(10000, 0, 0, -1, msetup_ExitCheck);
    HmfLightMaxSet(3);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(3, 100, 100, 100);
    HmfLightDirSet(3, 0.0f, 100.0f, 0.0f);
    omAddPrcObj(msetup_Main, 0x3F00, 0x1800, 0);
    omPrcSetStatBit(omAddPrcObj(msetup_CameraProc, 0x1100, 0x800, 0), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    InitFadeIn(255, 16);
    PlayMusic(7);
    Hu3DBackClearSet(1);
    Hu3DBGColorSet(0, 0, 0);
    msetup_ViewWork = msetup_ViewTbl;
    msetup_ControlPort = HuBootPadNo;
    if (omovlevtno == 0) {
        msetup_BoardNo = GwSystem.current_board_index;
        if (msetup_BoardNo == 8) {
            msetup_BoardNo = 7;
        }
    } else if (omovlevtno == 3) {
        msetup_BoardNo = 6;
        GwSystem.current_board_index = 7;
        SLLoadCoaster();
        SLReadCoasterBackup(&coasterWorkSave);
    } else {
        msetup_BoardNo = 6;
        GwSystem.current_board_index = 0;
    }
    msetup_GamesCount();
    msetup_NextOvl = OVL_DEBUG_MENU;
    msetup_NextEvent = 0;
    msetup_ExitMode = 0;
    msetup_NextStat = 0;
    _ClearFlag(FLAG_COASTER);
    coaster_FlagClear(4);
    coaster_BackupFlagClear(4);
}

// Finds the controllers that are plugged in.
void msetup_PadCheck(void) {
    s16 i;
    s16 j;
    s16 k;
    s16 count;

    msetup_StartF = 0;
    msetup_SequenceNo = 0;
    msetup_SequenceBackF = 0;
    msetup_FinishF = 0;
    msetup_DropF = 0;
    for (i = 0; i < 4; i++) {
        msetup_Setup.port[i] = 0xFF;
    }
    for (i = 0, count = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            msetup_Setup.port[count] = i;
            count++;
        }
        msetup_Setup.character[i] = i;
        msetup_Setup.level[i] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        if (msetup_Setup.port[i] == 0xFF) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 4; k++) {
                    if (msetup_Setup.port[k] == j) {
                        break;
                    }
                }
                if (k == 4) {
                    break;
                }
            }
            if (j == 4) {
                osSyncPrintf("pad Error\n");
            }
            msetup_Setup.port[i] = j;
        }
    }
    msetup_Setup.length = 0;
    msetup_Setup.bonus = 0;
    msetup_Setup.padCount = count;
    msetup_ControlPort = msetup_Setup.port[0];
    for (i = 0; i < 4; i++) {
        msetup_Setup.coins[i] = 0;
    }
    msetup_ModeNo = -1;
}

// Runs the scene for the kind of game that was chosen.
void msetup_Main(void) {
    s16 i;

    msetup_PadCheck();
    msetup_ModelTbl[8].file = msetup_HostFile[msetup_BoardNo];
    msetup_ModelTbl[11].file = msetup_HostMotionFile[msetup_BoardNo];
    msetup_ModelListCreate(msetup_ModelTbl);
    msetup_CameraSet(0);
    omAddPrcObj(msetup_CursorProc, 0x3F00, 0x800, 0);
    msetup_CursorTableSet((u16 (*)[2])msetup_CursorPlaceBuf);
    msetup_PlayerCursorCount = 0;
    for (i = 0; i < 5; i++) {
        msetup_PlayerProcs[i] = omAddPrcObj(msetup_PlayerCursorProc, 0x3F00, 0x800, 0);
    }
    msetup_PlayerModelCount = 0;
    for (i = 0; i < 6; i++) {
        omAddPrcObj(msetup_PlayerModelProc, 0x3F00, 0x800, 0);
    }
    omAddPrcObj(msetup_LevelSignProc, 0x3F00, 0x800, 0);
    omAddPrcObj(msetup_CoinSignProc, 0x3F00, 0x800, 0);
    omAddPrcObj(msetup_BackgroundProc, 0x3F00, 0x400, 0);
    HuPrcSleep(20);
    msetup_MesWinF = 0;
    omAddPrcObj(msetup_GuideOpening, 0x3F00, 0x800, 0);
    while (msetup_MesWinF == 0) {
        HuPrcVSleep();
    }
    if (GwSystem.current_board_index == 8) {
        msetup_SequenceRules();
    }
    switch (omovlevtno) {
        case 0:
            msetup_SequenceBoard();
            break;
        case 1:
            msetup_SequencePlayers();
            break;
        case 2:
            msetup_SequenceMode();
            break;
        case 3:
            msetup_SequenceCoaster();
            break;
    }
}

// Choices of a board game: number of players, characters, level, length, bonus.
void msetup_SequenceBoard(void) {
    s16 result;

    msetup_MesSet(0x52);
    msetup_MesWait();
    msetup_CursorSpeedSet(5);
    while (TRUE) {
        switch (msetup_SequenceNo) {
            case 0:
                msetup_MesSet(0x54);
                msetup_MesWait();
                if (msetup_PlayerNumberSelect() == 0) {
                    msetup_MesSet(0x53);
                    if (msetup_MesWait() != 0) {
                        msetup_SequenceNo = 0;
                        msetup_SequenceBackF = 0;
                    } else {
                        msetup_ExitStart();
                    }
                } else {
                    msetup_SequenceNo++;
                    msetup_SequenceBackF = 0;
                }
                break;
            case 1:
                msetup_MesSet(0x59);
                msetup_MesWait();
                if (msetup_CharacterSelect() != 0) {
                    if (msetup_Setup.comCount == 0) {
                        msetup_SequenceNo += 2;
                    } else {
                        msetup_SequenceNo++;
                    }
                    msetup_SequenceBackF = 0;
                } else {
                    msetup_SequenceNo--;
                    msetup_SequenceBackF = 1;
                }
                break;
            case 2:
                if (msetup_LevelSelect(3) != 0) {
                    msetup_SequenceNo++;
                    msetup_SequenceBackF = 0;
                } else {
                    msetup_SequenceNo--;
                    msetup_SequenceBackF = 1;
                }
                break;
            case 3:
                msetup_MesSet(0x69);
                msetup_MesWait();
                if (msetup_LengthSelect() != 0) {
                    msetup_SequenceNo++;
                    msetup_SequenceBackF = 0;
                } else {
                    if (msetup_Setup.playerCount == 4) {
                        msetup_SequenceNo--;
                    }
                    msetup_SequenceNo--;
                    msetup_SequenceBackF = 1;
                }
                break;
            case 4:
                if (msetup_SequenceBackF == 0) {
                    msetup_MesSet(0x6D);
                    msetup_MesWait();
                }
                result = msetup_BonusSelect();
                if (result == 1) {
                    msetup_Finish();
                } else if (result == -1) {
                    msetup_SequenceNo--;
                    msetup_SequenceBackF = 1;
                } else if (msetup_SequenceBackF == 0) {
                    msetup_ExitDrop();
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Choices for the Mini-Game Park: number of players, characters and level.
void msetup_SequencePlayers(void) {
    s16 i;

    msetup_MesSet(0x366);
    msetup_MesWait();
    msetup_CursorSpeedSet(5);
    while (TRUE) {
        switch (msetup_SequenceNo) {
            case 0:
                msetup_MesSet(0x54);
                msetup_MesWait();
                if (msetup_PlayerNumberSelect() == 0) {
                    msetup_MesSet(0x53);
                    if (msetup_MesWait() != 0) {
                        msetup_SequenceNo = 0;
                        msetup_SequenceBackF = 0;
                    } else {
                        msetup_ExitStart();
                    }
                } else {
                    msetup_SequenceNo++;
                    msetup_SequenceBackF = 0;
                }
                break;
            case 1:
                msetup_MesSet(0x59);
                msetup_MesWait();
                if (msetup_CharacterSelect() != 0) {
                    if (msetup_Setup.playerCount == 4) {
                        msetup_SequenceNo = 5;
                    } else {
                        msetup_SequenceNo++;
                    }
                    msetup_SequenceBackF = 0;
                } else {
                    msetup_SequenceNo--;
                    msetup_SequenceBackF = 1;
                }
                break;
            case 2:
                if (msetup_LevelSelect(4) != 0) {
                    msetup_SequenceNo = 5;
                } else {
                    msetup_SequenceNo--;
                    msetup_SequenceBackF = 1;
                }
                break;
            case 5:
                msetup_MesSet(0x71);
                if (msetup_MesWait() != 0) {
                    for (i = msetup_Setup.playerCount; i < 4; i++) {
                        msetup_LevelNo[i] = -1;
                    }
                    msetup_MesSet(0x72);
                    if (msetup_MesWait() != 0) {
                        if (msetup_Setup.playerCount == 4) {
                            msetup_SequenceNo = 1;
                        } else {
                            msetup_SequenceNo = 2;
                        }
                        msetup_SequenceBackF = 1;
                    } else {
                        msetup_ExitDrop();
                    }
                } else {
                    for (i = msetup_Setup.playerCount; i < 4; i++) {
                        msetup_LevelNo[i] = -1;
                    }
                    HuAudFXPlay(0x125);
                    msetup_Finish();
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Choices for the Mini-Game Stadium: mode, players, coins at the start and length.
void msetup_SequenceMode(void) {
    s16 i;
    s16 result;

    msetup_MesSet(0x687);
    msetup_MesWait();
    msetup_CursorSpeedSet(5);
    msetup_SequenceNo = 6;
    while (TRUE) {
        switch (msetup_SequenceNo) {
            case 6:
                msetup_MesSet(0x68A);
                msetup_MesWait();
                if (msetup_ModeSelect() != 0) {
                    msetup_MesSet(msetup_ModeNo + 0x691);
                    if (msetup_MesWait() == 0) {
                        msetup_MesSet(0x694);
                        msetup_MesWait();
                        msetup_SequenceNo = 0;
                        msetup_SequenceBackF = 0;
                    } else {
                        msetup_SequenceBackF = 1;
                    }
                } else {
                    msetup_MesSet(0x68B);
                    if (msetup_MesWait() == 0) {
                        msetup_ExitStart();
                    } else {
                        msetup_SequenceNo = 6;
                        msetup_SequenceBackF = 0;
                    }
                }
                break;
            case 0:
                msetup_MesSet(0x54);
                msetup_MesWait();
                if (msetup_PlayerNumberSelect() != 0) {
                    msetup_SequenceNo++;
                    msetup_SequenceBackF = 0;
                } else {
                    msetup_SequenceNo = 6;
                    msetup_SequenceBackF = 1;
                }
                break;
            case 1:
                msetup_MesSet(0x59);
                msetup_MesWait();
                if (msetup_CharacterSelect() != 0) {
                    if (msetup_Setup.comCount == 0) {
                        if (msetup_ModeNo == 1) {
                            msetup_SequenceNo = 7;
                        } else {
                            msetup_SequenceNo = 5;
                        }
                        msetup_SequenceBackF = 0;
                    } else {
                        msetup_SequenceNo++;
                        msetup_SequenceBackF = 0;
                    }
                } else {
                    msetup_SequenceNo--;
                    msetup_SequenceBackF = 1;
                }
                break;
            case 2:
                if (msetup_LevelSelect((msetup_ModeNo == 1) ? 3 : 4) != 0) {
                    if (msetup_ModeNo == 1) {
                        msetup_SequenceNo = 7;
                        msetup_SequenceBackF = 0;
                    } else {
                        msetup_SequenceNo = 5;
                    }
                } else {
                    msetup_SequenceNo--;
                    msetup_SequenceBackF = 1;
                }
                break;
            case 7:
                msetup_MesSet(0x695);
                result = msetup_MesWaitChoice1();
                if (result == 0) {
                    if (msetup_CoinNumberSelect() == 0) {
                        msetup_SequenceNo = 7;
                        msetup_SequenceBackF = 1;
                        break;
                    }
                } else {
                    for (i = 0; i < 4; i++) {
                        msetup_Setup.coins[i] = 0;
                    }
                    for (i = 0; i < 4; i++) {
                        msetup_CoinNo[i] = -1;
                    }
                    if (result == -1) {
                        if (msetup_Setup.playerCount == 4) {
                            msetup_SequenceNo = 1;
                        } else {
                            msetup_SequenceNo = 2;
                        }
                        msetup_SequenceBackF = 1;
                        break;
                    }
                }
                msetup_SequenceNo = 3;
                msetup_SequenceBackF = 0;
                break;
            case 3:
                msetup_MesSet(0x69);
                msetup_MesWait();
                if (msetup_SequenceBackF != 0) {
                    HuPrcSleep(15);
                }
                if (msetup_LengthSelect() != 0) {
                    msetup_SequenceNo = 5;
                    msetup_SequenceBackF = 0;
                } else {
                    msetup_SequenceNo = 7;
                    msetup_SequenceBackF = 1;
                }
                break;
            case 5:
                msetup_MesSet(0x71);
                if (msetup_MesWait() != 0) {
                    if (msetup_ModeNo != 1) {
                        for (i = msetup_Setup.playerCount; i < 4; i++) {
                            msetup_LevelNo[i] = -1;
                        }
                    }
                    msetup_MesSet(0x72);
                    if (msetup_MesWait() != 0) {
                        if (msetup_ModeNo == 1) {
                            msetup_SequenceNo = 3;
                        } else if (msetup_Setup.comCount == 0) {
                            msetup_SequenceNo = 1;
                        } else {
                            msetup_SequenceNo = 2;
                        }
                        msetup_SequenceBackF = 1;
                    } else {
                        if (msetup_ModeNo == 1) {
                            for (i = msetup_Setup.playerCount; i < 4; i++) {
                                msetup_LevelNo[i] = -1;
                            }
                            for (i = 0; i < 4; i++) {
                                msetup_CoinNo[i] = -1;
                            }
                            msetup_LengthModelMove(0);
                            if (msetup_ModeNo == 1) {
                                msetup_ModeModelMove(0);
                            }
                        }
                        msetup_ExitDrop();
                    }
                } else {
                    for (i = msetup_Setup.playerCount; i < 4; i++) {
                        msetup_LevelNo[i] = -1;
                    }
                    for (i = 0; i < 4; i++) {
                        msetup_CoinNo[i] = -1;
                    }
                    HuAudFXPlay(0x125);
                    if (msetup_ModeNo == 1) {
                        msetup_LengthModelMove(1);
                    }
                    msetup_ModeModelMove(1);
                    msetup_Finish();
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Rules Land: explains what comes, then all go on without a choice.
void msetup_SequenceRules(void) {
    TextWindow *window = HuWinGet(msetup_MesWin);

    msetup_MesSet(0x96);
    msetup_MesWait();
    if (window->btn & 0x4000) {
        msetup_MesAskLeave();
    }
    msetup_MesSet(0x97);
    msetup_MesWait();
    if (window->btn & 0x4000) {
        msetup_MesAskLeave();
    }
    msetup_MesSet(0x98);
    msetup_MesWait();
    if (window->btn & 0x4000) {
        msetup_MesAskLeave();
    }
    msetup_MesSet(0x99);
    msetup_MesWait();
    msetup_PlayerModelMove(0, 50.0f, 0.0f, 70.0f);
    HuPrcSleep(3);
    msetup_PlayerModelMove(4, 0.0f, 0.0f, -70.0f);
    HuPrcSleep(3);
    msetup_PlayerModelMove(1, -100.0f, 0.0f, -210.0f);
    HuPrcSleep(3);
    msetup_PlayerModelMove(2, -150.0f, 0.0f, -350.0f);
    HuPrcSleep(10);
    msetup_Finish();
}

// Asks whether to leave and leaves after yes.
void msetup_MesAskLeave(void) {
    msetup_MesSet(0x53);
    if (msetup_MesWait() == 0) {
        msetup_ExitStart();
    }
}

// Choices for the Mini-Game Coaster: saved game, character and partner.
void msetup_SequenceCoaster(void) {
    s16 result;
    s16 hasSave;

    msetup_MesSet(0x58C);
    msetup_MesWait();
    msetup_CursorSpeedSet(5);
    msetup_Setup.playerCount = 1;
    msetup_Setup.level[0] = 0xFF;
    msetup_Setup.comCount = 1;
    msetup_Setup.level[1] = 0;
    if (coaster_FlagCheck(0) != 0 || coaster_BackupFlagCheck(0) != 0) {
        hasSave = TRUE;
        msetup_SequenceNo = 8;
    } else {
        hasSave = FALSE;
        msetup_SequenceNo = 1;
    }
    msetup_ModeNo = 2;
    while (TRUE) {
        switch (msetup_SequenceNo) {
            case 8:
                msetup_CoasterStep = 8;
                msetup_CoasterLoadF = -1;
                msetup_MesSet(0x58E);
                result = msetup_MesWait();
                if (result == -1) {
                    msetup_SequenceNo = 9;
                    msetup_SequenceBackF = 1;
                } else if (result == 1) {
                    coaster_FlagClear(4);
                    coaster_BackupFlagClear(4);
                    msetup_MesSet(0x591);
                    msetup_MesWait();
                    msetup_SequenceNo = 1;
                    msetup_SequenceBackF = 0;
                } else {
                    if (coaster_BackupFlagCheck(0) != 0 && coaster_FlagCheck(0) != 0) {
                        msetup_MesSet(0x58F);
                        result = msetup_MesWait();
                    } else {
                        result = coaster_FlagCheck(0) != 0;
                    }
                    if (result == -1) {
                        msetup_SequenceNo = 8;
                        msetup_SequenceBackF = 0;
                    } else {
                        if (result == 1) {
                            msetup_CoasterLoadF = 1;
                            msetup_CoasterSave.minigame = coasterWork.minigame;
                            msetup_CoasterSave.character[0] = coasterWork.character[0];
                            msetup_CoasterSave.character[1] = coasterWork.character[1];
                            msetup_CoasterSave.lives = coasterWork.lives;
                            msetup_CoasterSave.coins = coasterWork.coins;
                            msetup_CoasterSave.difficulty = coasterWork.difficulty;
                            msetup_CoasterSave.stage = coasterWork.mgLevel;
                        } else {
                            msetup_CoasterLoadF = 0;
                            msetup_CoasterSave.minigame = coasterWorkSave.minigame;
                            msetup_CoasterSave.character[0] = coasterWorkSave.character[0];
                            msetup_CoasterSave.character[1] = coasterWorkSave.character[1];
                            msetup_CoasterSave.lives = coasterWorkSave.lives;
                            msetup_CoasterSave.coins = coasterWorkSave.coins;
                            msetup_CoasterSave.difficulty = coasterWorkSave.difficulty;
                            msetup_CoasterSave.stage = coasterWorkSave.mgLevel;
                        }
                        msetup_Setup.character[0] = msetup_CoasterSave.character[0];
                        msetup_Setup.character[1] = msetup_CoasterSave.character[1];
                        coaster_FlagClear(4);
                        coaster_BackupFlagClear(4);
                        if (msetup_SaveShow() != 0) {
                            if (msetup_CoasterLoadF == 1) {
                                coaster_FlagSet(4);
                            } else {
                                coaster_BackupFlagSet(4);
                            }
                            msetup_SequenceNo = 5;
                            msetup_SequenceBackF = 0;
                        } else {
                            msetup_SequenceNo = 8;
                            msetup_SequenceBackF = 0;
                        }
                    }
                }
                break;
            case 9:
                msetup_MesSet(0x58D);
                if (msetup_MesWait() != 0) {
                    if (hasSave) {
                        msetup_SequenceNo = 8;
                    } else {
                        msetup_SequenceNo = 1;
                    }
                    msetup_SequenceBackF = 0;
                } else {
                    msetup_ExitStart();
                }
                break;
            case 1:
                msetup_CoasterStep = 1;
                msetup_CoasterLoadF = -1;
                msetup_MesSet(0x59);
                msetup_MesWait();
                if (msetup_CharacterSelect() != 0) {
                    msetup_SequenceNo = 5;
                    msetup_SequenceBackF = 0;
                } else {
                    if (hasSave) {
                        msetup_SequenceNo = 8;
                    } else {
                        msetup_SequenceNo = 9;
                    }
                    msetup_SequenceBackF = 1;
                }
                break;
            case 5:
                msetup_MesSet(0x71);
                if (msetup_MesWait() != 0) {
                    msetup_MesSet(0x72);
                    if (msetup_MesWait() != 0) {
                        msetup_PlayerModelMove(msetup_CoasterSave.character[0], 0.0f, 0.0f, -600.0f);
                        msetup_PlayerModelMove(msetup_CoasterSave.character[1], 0.0f, 0.0f, -600.0f);
                        msetup_SequenceNo = msetup_CoasterStep;
                        msetup_SequenceBackF = 1;
                    } else {
                        msetup_ExitDrop();
                    }
                } else {
                    if (msetup_CoasterLoadF == -1) {
                        coasterWork.character[0] = msetup_Setup.character[0];
                        coasterWork.character[1] = msetup_Setup.character[1];
                    }
                    HuAudFXPlay(0x125);
                    msetup_Finish();
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Choice of the number of players; FALSE after B.
s32 msetup_PlayerNumberSelect(void) {
    s16 models[4] = {
        msetup_Models[24],
        msetup_Models[25],
        msetup_Models[26],
        msetup_Models[27],
    };
    s16 order[4] = { 2, 0, 3, 1 };
    s16 reverseOrder[4] = { 0, 1, 2, 3 };
    s16 done[4];
    s16 panels[4];
    s16 icons[16];
    Vec home[4];
    Vec pos[4];
    s16 i;
    s16 j;
    s16 k;
    s16 count;
    s16 selected;
    s16 panelAnim;
    s16 result;
    s16 columns;
    s16 playerAnim;
    s16 comAnim;
    f32 time;
    f32 dir;

    count = msetup_Setup.padCount;
    if (msetup_ModeNo == 2) {
        if (count > 2) {
            count = 2;
        }
        columns = 2;
    } else {
        columns = 4;
    }
    for (i = 0; i < count; i++) {
        Hu3DModelAttrChange(models[i], HU3D_ATTR_DISPOFF, 0);
        if (msetup_SequenceBackF == 0) {
            Hu3DMotionSet(models[i], msetup_Motions[28]);
        } else {
            Hu3DMotionSet(models[i], msetup_Motions[29]);
        }
        Hu3DMotionTimeSet(models[i], 30.0f);
        Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        Hu3DModelPosGet(models[i], &home[i]);
        pos[i] = home[i];
        pos[i].z += 1200.0f;
        Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
        done[i] = FALSE;
    }
    playerAnim = espFileLoad(0x90082);
    comAnim = espFileLoad(0x90083);
    panelAnim = espFileLoad(0x90081);
    HuPrcVSleep();
    for (i = 0; i < count; i++) {
        panels[i] = InitEspriteSlot(panelAnim, 0, 1);
        espTPLvlSet(panels[i], 0x100);
        espPosSet(panels[i], -100, -100);
        for (j = 0; j < 4; j++) {
            if (msetup_PlayerNumberComTbl[i * 4 + j] == 0) {
                icons[i * 4 + j] = InitEspriteSlot(playerAnim, 0, 1);
            } else {
                icons[i * 4 + j] = InitEspriteSlot(comAnim, 0, 1);
            }
            espTPLvlSet(icons[i * 4 + j], 0x100);
            espPosSet(icons[i * 4 + j], -100, -100);
            espSpeedSet(icons[i * 4 + j], 0.5f);
        }
    }
    dir = msetup_SequenceBackF == 0 ? 1.0f : -1.0f;
    j = 0;
    while (TRUE) {
        for (i = 0; i < count; i++) {
            if (dir > 0.0f) {
                time = j - order[i] * 10;
            } else {
                time = j - reverseOrder[i] * 10;
            }
            if (time == 0.0f) {
                HuAudFXPlay(0xAB);
            }
            if (time > 0.0f && time <= 20.0f) {
                pos[i].z = home[i].z + (1.0f - sindf(time * 4.5f)) * 1200.0f * dir;
                if (time == 15.0f) {
                    Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, 0);
                    Hu3DMotionSpeedSet(models[i], 1.5f);
                }
                Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
            } else if (done[i] == FALSE && time > 20.0f) {
                if (Hu3DModelMotionGet(models[i]) != msetup_Motions[24]) {
                    if (Hu3DMotionTimeGet(models[i]) >= Hu3DModelMotionMaxTimeGet(models[i])) {
                        Hu3DMotionSet(models[i], msetup_Motions[24]);
                        HuAudFXPlay(0xB1);
                    }
                } else if (Hu3DMotionTimeGet(models[i]) > 30.0f) {
                    Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                    done[i] = TRUE;
                }
            }
        }
        for (i = 0; i < count; i++) {
            msetup_EspHookPosSet(models[i], panels[i], "p_panel");
            for (k = 0; k < 4; k++) {
                msetup_PlayerNumberSprPosSet(icons[i * 4 + k], i * 4 + k, columns);
            }
            msetup_PlaceSprSet(i, panels[i], 10, 20);
        }
        for (i = 0; i < count; i++) {
            if (!done[i]) {
                break;
            }
        }
        if (i == count) {
            break;
        }
        HuPrcVSleep();
        j++;
    }
    msetup_PlacesClear();
    msetup_SelectNo = 0;
    msetup_CursorJump(0);
    msetup_CursorOnF = 1;
    HuPrcSleep(5);
    if (columns == 4) {
        msetup_MesSet(0x55);
    } else {
        msetup_MesSet(0x69F);
    }
    msetup_MesWait();
    for (j = 0; j < 4; j++) {
        espSpeedSet(icons[j], 2.0f);
    }
    while (TRUE) {
        if (ABS(HuPadStkX[msetup_ControlPort]) > 30 ||
            ABS(HuPadStkY[msetup_ControlPort]) > 30) {
            i = msetup_PlaceNextGet(msetup_SelectNo, count,
                                                       -HuPadStkX[msetup_ControlPort],
                                                       HuPadStkY[msetup_ControlPort]);
            if (i != -1) {
                HuAudFXPlay(1);
                msetup_CursorPlaceSet(i);
                for (j = 0; j < 4; j++) {
                    espSpeedSet(icons[msetup_SelectNo * 4 + j], 0.5f);
                }
                HuPrcSleep(6);
                msetup_SelectNo = i;
                for (j = 0; j < 4; j++) {
                    espSpeedSet(icons[msetup_SelectNo * 4 + j], 2.0f);
                }
                if (columns == 4) {
                    msetup_MesSet(i + 0x55);
                } else {
                    msetup_MesSet(i + 0x69F);
                }
                msetup_MesWait();
            }
        }
        if (HuPadBtnDown[msetup_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            result = FALSE;
            selected = -1;
            break;
        }
        if (HuPadBtnDown[msetup_ControlPort] & A_BUTTON) {
            HuAudFXPlay(2);
            result = TRUE;
            selected = msetup_SelectNo;
            for (i = 0; i <= selected; i++) {
                RepeatVibrator(msetup_Setup.port[i], 2, 3, 10);
            }
            break;
        }
        HuPrcVSleep();
    }
    msetup_CursorOnF = 0;
    HuAudFXPlay(0xB1);
    for (i = 0; i < count; i++) {
        if (selected != i) {
            Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, 0);
        }
        Hu3DMotionSpeedSet(models[i], 2.0f);
        done[i] = FALSE;
    }
    if (result) {
        for (j = 0; j < 30; j++) {
            if (j == 15) {
                HuAudFXPlay(0xB1);
                Hu3DMotionAttrChange(models[selected], HU3D_MOTATTR_PAUSE, 0);
            }
            for (i = 0; i < count; i++) {
                msetup_EspHookPosSet(models[i], panels[i], "p_panel");
                for (k = 0; k < 4; k++) {
                    msetup_PlayerNumberSprPosSet(icons[i * 4 + k], i * 4 + k, columns);
                }
            }
            HuPrcVSleep();
        }
        for (i = 0; i < count; i++) {
            Hu3DMotionSet(models[i], msetup_Motions[28]);
            Hu3DMotionSpeedSet(models[i], 1.5f);
        }
        for (j = 1; j < 10; j++) {
            for (i = 0; i < count; i++) {
                HmfModelData[models[i]].pos.z = home[i].z - j * 100;
                msetup_EspHookPosSet(models[i], panels[i], "p_panel");
                for (k = 0; k < 4; k++) {
                    msetup_PlayerNumberSprPosSet(icons[i * 4 + k], i * 4 + k, columns);
                }
            }
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            if (i <= selected) {
                msetup_Setup.level[i] = 0xFF;
            } else {
                msetup_Setup.level[i] = 0;
            }
        }
        msetup_Setup.playerCount = selected + 1;
        msetup_Setup.comCount = columns - (selected + 1);
    } else {
        HuAudFXPlay(0xB1);
        for (j = 0; j < 15; j++) {
            for (i = 0; i < count; i++) {
                msetup_EspHookPosSet(models[i], panels[i], "p_panel");
                for (k = 0; k < 4; k++) {
                    msetup_PlayerNumberSprPosSet(icons[i * 4 + k], i * 4 + k, columns);
                }
            }
            HuPrcVSleep();
        }
        for (i = 0; i < count; i++) {
            Hu3DMotionSet(models[i], msetup_Motions[29]);
            Hu3DMotionSpeedSet(models[i], 1.5f);
        }
        for (j = 1; j < 11; j++) {
            for (i = 0; i < count; i++) {
                HmfModelData[models[i]].pos.z = home[i].z + (1.0f - cosdf(j * 9.0f)) * 1200.0f;
                msetup_EspHookPosSet(models[i], panels[i], "p_panel");
                for (k = 0; k < 4; k++) {
                    msetup_PlayerNumberSprPosSet(icons[i * 4 + k], i * 4 + k, columns);
                }
            }
            HuPrcVSleep();
        }
    }
    for (i = 0; i < count; i++) {
        Hu3DModelAttrChange(models[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        espKill(panels[i]);
        for (k = 0; k < 4; k++) {
            espKill(icons[i * 4 + k]);
        }
    }
    SprAnimKill(panelAnim);
    SprAnimKill(playerAnim);
    SprAnimKill(comAnim);
    for (i = 0; i < 4; i++) {
        msetup_ModelPoseSet(msetup_ModelTbl, i + 24, models[i]);
    }
    return result;
}

// Places a picture on the panels.
void msetup_PlayerNumberSprPosSet(s16 sprite, s16 index, s16 columns) {
    if (columns == 2) {
        index += 16;
        if (index & 2) {
            espDispOff(sprite);
        }
    }
    espPosSet(sprite, msetup_PlayerNumberPos[index][0] + msetup_SignPos.x - 32.0f, msetup_PlayerNumberPos[index][1] + msetup_SignPos.y - 4.0f);
}

// The players choose their characters; FALSE after B.
s32 msetup_CharacterSelect(void) {
    s16 anims[6];
    s16 sprites[6];
    s16 labelAnims[8];
    s16 labels[8];
    s16 cursors[4];
    s16 choice[4];
    Vec pos;
    s16 i;
    s16 j;
    s16 next;
    s16 character;
    s16 model;
    s16 panelAnim;
    s16 panel;
    s16 result;
    s16 state;
    s16 current;
    s16 last;
    s16 total;
    s16 cursorAnim;
    f32 dir;

    model = msetup_Models[30];
    current = 0;
    last = -1;
    total = msetup_ModeNo != 2 ? 4 : 2;
    if (msetup_SequenceBackF == 0) {
        Hu3DMotionSet(model, msetup_Motions[31]);
    } else {
        Hu3DMotionSet(model, msetup_Motions[32]);
    }
    Hu3DMotionTimeSet(model, 30.0f);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelPosGet(model, &pos);
    panelAnim = espFileLoad(0x90084);
    panel = InitEspriteSlot(panelAnim, 0, 1);
    espTPLvlSet(panel, 0x100);
    espPosSet(panel, -100, -100);
    HuPrcVSleep();
    for (i = 0; i < 6; i++) {
        anims[i] = espFileLoad(msetup_CharacterFaceFile[i]);
        sprites[i] = InitEspriteSlot(anims[i], 0, 1);
        espTPLvlSet(sprites[i], 0x100);
        espPosSet(sprites[i], -100, -100);
        msetup_PlayerModelMove(i, 0.0f, 0.0f, -600.0f);
        if (i & 1) {
            HuPrcVSleep();
        }
    }
    HuPrcVSleep();
    cursorAnim = espFileLoad(0x90093);
    for (i = 0; i < 4; i++) {
        cursors[i] = InitEspriteSlot(cursorAnim, 0, 1);
        espTPLvlSet(cursors[i], 0x80);
        espDispOff(cursors[i]);
    }
    HuPrcVSleep();
    for (i = 0; i < 8; i++) {
        labelAnims[i] = espFileLoad(msetup_CharacterNameFile[i]);
        labels[i] = InitEspriteSlot(labelAnims[i], 0, 1);
        espTPLvlSet(labels[i], 0xE0);
        espDispOff(labels[i]);
        if (i & 1) {
            HuPrcVSleep();
        }
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    HuAudFXPlay(0xAC);
    dir = msetup_SequenceBackF == 0 ? 1.0f : -1.0f;
    for (j = 0; j < 20; j++) {
        HmfModelData[model].pos.z = pos.z + (1.0f - sindf(j * 4.5f)) * 1200.0f * dir;
        if (j == 15) {
            Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
        }
        msetup_EspHookPosSet(model, panel, "c_panel");
        for (i = 0; i < 6; i++) {
            msetup_CharacterSprPosSet(sprites[i], i);
        }
        HuPrcVSleep();
    }
    while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
        msetup_EspHookPosSet(model, panel, "c_panel");
        for (i = 0; i < 6; i++) {
            msetup_CharacterSprPosSet(sprites[i], i);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0xB1);
    Hu3DMotionSet(model, msetup_Motions[30]);
    while (Hu3DMotionTimeGet(model) < 30.0f) {
        msetup_EspHookPosSet(model, panel, "c_panel");
        for (i = 0; i < 6; i++) {
            msetup_CharacterSprPosSet(sprites[i], i);
            msetup_PlaceSprSet(i, sprites[i], 10, -6);
        }
        HuPrcVSleep();
    }
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    msetup_PlacesClear();
    msetup_PlayerCursorPlacesSet((PathPoint *)msetup_CursorPlaceBuf, 6);
    for (i = 0; i < total; i++) {
        choice[i] = -1;
        if (i < msetup_Setup.playerCount) {
            msetup_PlayerCursorActiveSet(i, TRUE);
            msetup_PlayerCursorPlaceSet(i, i);
        }
    }
    state = 0;
    result = TRUE;
    while (TRUE) {
        switch (state) {
            case 0:
                for (i = 0, j = 0; i < msetup_Setup.playerCount; i++) {
                    j += msetup_PlayerCursorStateGet(i);
                    character = next = msetup_PlayerCursorNextGet(i);
                    if (choice[i] == -1 && msetup_PlayerCursorStateGet(i) == 1) {
                        HuAudFXPlay(2);
                        RepeatVibrator(msetup_Setup.port[i], 2, 3, 10);
                        choice[i] = msetup_Setup.character[i] = character;
                        msetup_PlayerModelMove(choice[i], 50 - i * 50, 0.0f, 70 - i * 140);
                        msetup_CharacterUseF[choice[i]] = 16;
                        msetup_PlayerCursorActiveSet(i, FALSE);
                        msetup_SpriteFollow(labels[i], sprites[next]);
                        espDispOn(labels[i]);
                        msetup_SpriteFollow(cursors[i], sprites[next]);
                        espDispOn(cursors[i]);
                    }
                }
                if (j >= msetup_Setup.playerCount) {
                    state++;
                    if (msetup_Setup.playerCount != total) {
                        if (omovlevtno != 3) {
                            if (total == 4) {
                                msetup_MesSet(msetup_Setup.playerCount + 0x59);
                            } else {
                                msetup_MesSet(0x5C);
                            }
                        } else {
                            msetup_MesSet(0x593);
                        }
                        msetup_MesWait();
                        msetup_PlayerCursorActiveSet(4, TRUE);
                        for (i = 0; i < 6; i++) {
                            if (msetup_CharacterUseF[i] == -1) {
                                break;
                            }
                        }
                        msetup_PlayerCursorPlaceSet(4, i);
                        last = -1;
                        current = msetup_Setup.playerCount;
                    }
                } else if (j == 0) {
                    for (i = 0; i < msetup_Setup.playerCount; i++) {
                        if (HuPadBtnDown[msetup_Setup.port[i]] & B_BUTTON) {
                            break;
                        }
                    }
                    if (i != msetup_Setup.playerCount) {
                        result = FALSE;
                    }
                } else {
                    for (i = 0; i < msetup_Setup.playerCount; i++) {
                        if (msetup_PlayerCursorStateGet(i) != 0 &&
                            (HuPadBtnDown[msetup_Setup.port[i]] & B_BUTTON)) {
                            HuAudFXPlay(4);
                            msetup_PlayerCursorStateSet(i, 0);
                            msetup_PlayerModelMove(msetup_Setup.character[i], 0.0f, 0.0f, -600.0f);
                            msetup_CharacterUseF[choice[i]] = 0;
                            choice[i] = -1;
                            msetup_PlayerCursorActiveSet(i, TRUE);
                            espDispOff(labels[i]);
                            espDispOff(cursors[i]);
                        }
                    }
                }
                break;
            case 1:
                if (msetup_PlayerCursorNextGet(4) != last) {
                    last = msetup_PlayerCursorNextGet(4);
                    if (omovlevtno == 0) {
                        msetup_MesSet(msetup_PlayerCursorNextGet(4) + 0x5D);
                    } else {
                        msetup_MesSet(msetup_PlayerCursorNextGet(4) + 0x360);
                    }
                    msetup_MesWait();
                }
                if (choice[current] == -1 && msetup_PlayerCursorStateGet(4) == 1) {
                    HuAudFXPlay(2);
                    choice[current] = msetup_Setup.character[current] = msetup_PlayerCursorNextGet(4);
                    msetup_PlayerModelMove(choice[current], 50 - current * 50, 0.0f, 70 - current * 140);
                    msetup_CharacterUseF[choice[current]] = 16;
                    msetup_SpriteFollow(labels[current + 4], sprites[choice[current]]);
                    espDispOn(labels[current + 4]);
                    msetup_SpriteFollow(cursors[current], sprites[choice[current]]);
                    espDispOn(cursors[current]);
                    current++;
                    if (current < total) {
                        for (i = 0; i < 6; i++) {
                            if (msetup_CharacterUseF[i] == -1) {
                                break;
                            }
                        }
                        msetup_PlayerCursorPlaceSet(4, i);
                        msetup_PlayerCursorStateSet(4, 0);
                        HuPrcSleep(2);
                    }
                }
                if (HuPadBtnDown[msetup_ControlPort] & B_BUTTON) {
                    HuAudFXPlay(4);
                    msetup_CharacterUseF[choice[current - 1]] = -1;
                    current--;
                    if (current < msetup_Setup.playerCount) {
                        msetup_PlacesClear();
                        state--;
                        msetup_PlayerCursorActiveSet(4, FALSE);
                        for (i = 0; i < msetup_Setup.playerCount; i++) {
                            msetup_PlayerCursorActiveSet(i, TRUE);
                            msetup_PlayerCursorPlaceSet(i, choice[i]);
                            msetup_PlayerModelMove(choice[i], 0.0f, 0.0f, -600.0f);
                            choice[i] = -1;
                            espDispOff(labels[i]);
                            espDispOff(cursors[i]);
                        }
                        msetup_MesSet(0x59);
                        msetup_MesWait();
                    } else {
                        msetup_PlayerModelMove(choice[current], 0.0f, 0.0f, -600.0f);
                        espDispOff(labels[current + 4]);
                        espDispOff(cursors[current]);
                        msetup_MesSet(current - msetup_Setup.playerCount + 0x63);
                        msetup_MesWait();
                        choice[current] = -1;
                    }
                }
                break;
        }
        for (i = 0; i < 6; i++) {
            if (msetup_CharacterUseF[i] == -1) {
                espAnimFrameSet(sprites[i], 0, 0);
            } else {
                espAnimFrameSet(sprites[i], 1, 0);
            }
            espAnimTypeSet(sprites[i], 1);
        }
        for (i = 0; i < total; i++) {
            if (choice[i] == -1) {
                break;
            }
        }
        if (i == total || !result) {
            for (i = 0; i < 5; i++) {
                msetup_PlayerCursorActiveSet(i, FALSE);
            }
            break;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < total; i++) {
        msetup_PlayerCursorActiveSet(i, FALSE);
    }
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionSpeedSet(model, 2.0f);
    HuAudFXPlay(0xB1);
    if (result) {
        for (j = 0; j < 15; j++) {
            msetup_EspHookPosSet(model, panel, "c_panel");
            for (i = 0; i < 6; i++) {
                msetup_CharacterSprPosSet(sprites[i], i);
            }
            for (i = 0; i < total; i++) {
                if (i < msetup_Setup.playerCount) {
                    msetup_SpriteFollow(labels[i], sprites[choice[i]]);
                } else {
                    msetup_SpriteFollow(labels[i + 4], sprites[choice[i]]);
                }
                msetup_SpriteFollow(cursors[i], sprites[choice[i]]);
            }
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, msetup_Motions[31]);
        Hu3DMotionSpeedSet(model, 1.5f);
        for (j = 0; j < 10; j++) {
            HmfModelData[model].pos.z = pos.z - j * 100;
            msetup_EspHookPosSet(model, panel, "c_panel");
            for (i = 0; i < 6; i++) {
                msetup_CharacterSprPosSet(sprites[i], i);
            }
            for (i = 0; i < total; i++) {
                if (i < msetup_Setup.playerCount) {
                    msetup_SpriteFollow(labels[i], sprites[choice[i]]);
                } else {
                    msetup_SpriteFollow(labels[i + 4], sprites[choice[i]]);
                }
                msetup_SpriteFollow(cursors[i], sprites[choice[i]]);
            }
            HuPrcVSleep();
        }
        for (i = 0; i < total; i++) {
            msetup_Setup.character[i] = choice[i];
        }
    } else {
        for (j = 0; j < 15; j++) {
            msetup_EspHookPosSet(model, panel, "c_panel");
            for (i = 0; i < 6; i++) {
                msetup_CharacterSprPosSet(sprites[i], i);
            }
            for (i = 0; i < total; i++) {
                if (i < msetup_Setup.playerCount) {
                    msetup_SpriteFollow(labels[i], sprites[choice[i]]);
                } else {
                    msetup_SpriteFollow(labels[i + 4], sprites[choice[i]]);
                }
                msetup_SpriteFollow(cursors[i], sprites[choice[i]]);
            }
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, msetup_Motions[32]);
        Hu3DMotionSpeedSet(model, 1.5f);
        for (j = 0; j < 11; j++) {
            HmfModelData[model].pos.z = pos.z + (1.0f - cosdf(j * 9.0f)) * 1200.0f;
            msetup_EspHookPosSet(model, panel, "c_panel");
            for (i = 0; i < 6; i++) {
                msetup_CharacterSprPosSet(sprites[i], i);
            }
            for (i = 0; i < total; i++) {
                if (i < msetup_Setup.playerCount) {
                    msetup_SpriteFollow(labels[i], sprites[choice[i]]);
                } else {
                    msetup_SpriteFollow(labels[i + 4], sprites[choice[i]]);
                }
                msetup_SpriteFollow(cursors[i], sprites[choice[i]]);
            }
            HuPrcVSleep();
        }
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    espKill(panel);
    SprAnimKill(panelAnim);
    for (i = 0; i < 6; i++) {
        espKill(sprites[i]);
        SprAnimKill(anims[i]);
    }
    for (i = 0; i < 8; i++) {
        espKill(labels[i]);
        SprAnimKill(labelAnims[i]);
    }
    SprAnimKill(cursorAnim);
    for (i = 0; i < 4; i++) {
        espKill(cursors[i]);
    }
    msetup_ModelPoseSet(msetup_ModelTbl, 30, model);
    return result;
}

// Places the picture of a character or of a number of coins on the big panel.
void msetup_CharacterSprPosSet(s16 sprite, s16 index) {
    espPosSet(sprite, msetup_CharacterPos[index][0] + msetup_SignPos.x - 68.0f, msetup_CharacterPos[index][1] + msetup_SignPos.y - 3.0f);
}

// Places a sprite on another one.
void msetup_SpriteFollow(s16 sprite, s16 index) {
    EspData *data = &espData[index];

    espPosSet(sprite, data->x, data->y);
}

// Moves the cursor of a player between the characters.
void msetup_PlayerCursorProc(void) {
    PlayerCursor *work;
    s16 index;
    s16 sprite;
    s16 shown;
    s16 i;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 rate;

    msetup_PlayerCursors[msetup_PlayerCursorCount] = HuMemAllocTag(sizeof(PlayerCursor), OM_OBJ_TAG);
    work = msetup_PlayerCursors[msetup_PlayerCursorCount];
    index = msetup_PlayerCursorCount++;
    work->index = index;
    if (index < msetup_Setup.padCount) {
        work->port = msetup_Setup.port[index];
    } else {
        work->port = msetup_CursorPort;
    }
    shown = FALSE;
    work->active = FALSE;
    sprite = InitEspriteSlot(espFileLoad(0x900F9), work->index, 1);
    espPriSet(sprite, 1);
    espPosSet(sprite, 160, 120);
    espDispOff(sprite);
    work->x = 160.0f;
    work->y = 120.0f;
    work->state = 0;
    work->next = 0;
    work->current = 0;
    while (TRUE) {
        HuPrcVSleep();
        espPosSet(sprite, work->x, work->y);
        if (shown && !work->active) {
            work->current = work->next;
            for (i = 0; i < 3; i++) {
                espTPLvlSet(sprite, 255.0f - i * 127.5f);
                HuPrcVSleep();
            }
            espDispOff(sprite);
            shown = FALSE;
        }
        if (work->active) {
            if (!shown && work->active) {
                work->state = 0;
                espDispOn(sprite);
                for (i = 0; i < 5; i++) {
                    espTPLvlSet(sprite, i * 63.75f);
                    HuPrcVSleep();
                }
                shown = TRUE;
                continue;
            }
            if (HuPadBtnDown[work->port] & A_BUTTON) {
                work->state = 1;
                continue;
            }
            if (work->state != 1) {
                if (ABS(HuPadStkX[work->port]) > 30 || ABS(HuPadStkY[work->port]) > 30) {
                    u16 port = work->port;

                    i = msetup_PlaceNextGet(work->next, work->count, -HuPadStkX[port], HuPadStkY[port]);
                    if (i != -1) {
                        HuAudFXPlay(1);
                        work->next = i;
                    }
                }
            }
            if (work->current == work->next) {
                continue;
            }
            if (msetup_CharacterUseF[work->current] != 16) {
                msetup_CharacterUseF[work->current] = -1;
            }
            msetup_CharacterUseF[work->next] = index;
            x = work->x;
            y = work->y;
            dx = work->points[work->next].x - x;
            dy = work->points[work->next].y - y;
            for (i = 1; i < 6; i++) {
                rate = sindf(i * 18.0f);
                work->x = x + dx * rate;
                work->y = y + dy * rate;
                espPosSet(sprite, work->x, work->y);
                HuPrcVSleep();
            }
        }
        work->current = work->next;
    }
}

// Switches a cursor on or off.
void msetup_PlayerCursorActiveSet(s16 index, s8 active) {
    msetup_PlayerCursors[index]->active = active;
}

// Puts a cursor to a place at once.
void msetup_PlayerCursorPlaceSet(s16 slot, s16 point) {
    PlayerCursor *obj = msetup_PlayerCursors[slot];

    obj->x = obj->points[point].x;
    obj->y = obj->points[point].y;
    obj->next = obj->current = point;
    msetup_PlayerCursors[slot]->state = 0;
    msetup_CharacterUseF[point] = slot;
}

// Sends a cursor to a place.
void msetup_PlayerCursorNextSet(s16 index, s16 next) {
    msetup_PlayerCursors[index]->next = next;
    msetup_CharacterUseF[next] = index;
}

// State of a cursor.
s32 msetup_PlayerCursorStateGet(s16 index) {
    return msetup_PlayerCursors[index]->state;
}

// Sets the state of a cursor.
void msetup_PlayerCursorStateSet(s16 slot, u16 state) {
    msetup_PlayerCursors[slot]->state = state;
}

// Place a cursor is going to.
s32 msetup_PlayerCursorNextGet(s16 index) {
    return msetup_PlayerCursors[index]->next;
}

// Sets the list of places for all cursors.
void msetup_PlayerCursorPlacesSet(PathPoint *points, s8 count) {
    s16 i;

    for (i = 0; i < 5; i++) {
        msetup_PlayerCursors[i]->points = points;
        msetup_PlayerCursors[i]->count = count;
    }
}

// Moves the figure of a player to its goal.
void msetup_PlayerModelProc(void) {
    ModelMoveWork *work;
    Vec *pos;
    Vec *target;
    s16 index;
    s16 model;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    msetup_PlayerModels[msetup_PlayerModelCount] = HuMemAllocTag(sizeof(ModelMoveWork), OM_OBJ_TAG);
    work = msetup_PlayerModels[msetup_PlayerModelCount];
    index = msetup_PlayerModelCount++;
    work->index = index;
    pos = &work->pos;
    target = &work->target;
    model = msetup_Models[index * 2 + 12];
    Hu3DMatColScale = 0.1f;
    Hu3DAmbColScale = 0.3f;
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    Hu3DModelLightCreate(model, 1);
    Hu3DModelLightColorSet(model, 255, 255, 192);
    Hu3DModelLightDirSet(model, 0.0f, 100.0f, 0.0f);
    Hu3DAmbColScale = 1.0f;
    Hu3DMatColScale = 1.0f;
    Hu3DMotionSet(model, msetup_Motions[index * 2 + 13]);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(model, 0.0f, 0.0f, -600.0f);
    Hu3DModelPosGet(model, pos);
    work->target = work->pos;
    while (TRUE) {
        if (pos->z < 500.0f && pos->z > -500.0f) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (pos->x != target->x || pos->y != target->y || pos->z != target->z) {
            dx = target->x - pos->x;
            dy = target->y - pos->y;
            dz = target->z - pos->z;
            dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist < work->speed) {
                work->pos = work->target;
            } else {
                pos->x += dx / dist * work->speed;
                pos->y += dy / dist * work->speed;
                pos->z += dz / dist * work->speed;
            }
            work->speed += 1.0f;
        }
        Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
        HuPrcVSleep();
    }
}

// Sends a figure to a place.
void msetup_PlayerModelMove(s16 index, f32 x, f32 y, f32 z) {
    if (z > -400.0f && msetup_PlayerModels[index]->target.z != z) {
        HuAudFXPlayPlayer(index + 0x107, msetup_VoicePan);
        msetup_VoicePan = (msetup_VoicePan + 1) & 3;
    }
    msetup_PlayerModels[index]->target.x = x;
    msetup_PlayerModels[index]->target.y = y;
    msetup_PlayerModels[index]->target.z = z;
    msetup_PlayerModels[index]->speed = 10.0f;
}

// Puts a figure to a place at once.
void msetup_PlayerModelPosSet(s16 index, f32 x, f32 y, f32 z) {
    ModelMoveWork *work = msetup_PlayerModels[index];

    work->pos.x = work->target.x = x;
    work->pos.y = work->target.y = y;
    work->pos.z = work->target.z = z;
}

// Allows all places.
void msetup_PlacesClear(void) {
    s16 i;

    for (i = 0; i < 16; i++) {
        msetup_CharacterUseF[i] = -1;
    }
}

// Choice of the level of the computer players; FALSE after B.
s32 msetup_LevelSelect(s16 count) {
    s16 models[4] = {
        msetup_Models[33],
        msetup_Models[34],
        msetup_Models[35],
        msetup_Models[36],
    };
    s16 done[4];
    Vec threePos[3] = { { -60.0f, 97.5f, 30.0f }, { -60.0f, 97.5f, -20.0f }, { -60.0f, 97.5f, -70.0f } };
    Vec fourPos[4] = { { -60.0f, 97.5f, 70.0f }, { -60.0f, 97.5f, 23.0f }, { -60.0f, 97.5f, -23.0f }, { -60.0f, 97.5f, -70.0f } };
    s16 panelAnims[4];
    s16 panels[4];
    s16 icons[4];
    s16 iconAnims[4];
    Vec home[4];
    Vec pos[4];
    s16 i;
    s16 j;
    s16 index;
    s16 result;
    s16 setAll = TRUE;
    s16 selected = -1;
    s8 message[3] = { 0x18, 0, 0 };
    s16 total;
    f32 time;
    f32 dir;
    f32 angle;
    f32 scale;

    total = msetup_ModeNo != 2 ? 4 : 2;
    if (count == 3) {
        for (i = 0; i < 3; i++) {
            msetup_ModelTbl[i + 33].pos = threePos[i];
            msetup_ModelPoseSet(msetup_ModelTbl, i + 33, models[i]);
        }
    } else {
        for (i = 0; i < 4; i++) {
            msetup_ModelTbl[i + 33].pos = fourPos[i];
            msetup_ModelPoseSet(msetup_ModelTbl, i + 33, models[i]);
        }
    }
    for (i = 0; i < count; i++) {
        Hu3DModelAttrChange(models[i], HU3D_ATTR_DISPOFF, 0);
        if (msetup_SequenceBackF == 0) {
            Hu3DMotionSet(models[i], msetup_Motions[37]);
        } else {
            Hu3DMotionSet(models[i], msetup_Motions[38]);
        }
        Hu3DMotionTimeSet(models[i], 30.0f);
        Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        Hu3DModelPosGet(models[i], &home[i]);
        pos[i] = home[i];
        pos[i].z += 1250.0f;
        Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
        done[i] = FALSE;
    }
    for (i = 0; i < count; i++) {
        panelAnims[i] = espFileLoad(0x90088);
        panels[i] = InitEspriteSlot(panelAnims[i], 0, 1);
        espTPLvlSet(panels[i], 0x100);
        espPosSet(panels[i], -200, -100);
        iconAnims[i] = espFileLoad(msetup_LevelFile[i]);
        icons[i] = InitEspriteSlot(iconAnims[i], 0, 1);
        espTPLvlSet(icons[i], 0x100);
        espPosSet(icons[i], -200, -100);
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        msetup_LevelNo[i] = -1;
    }
    if (msetup_ModeNo != 2) {
        msetup_MesSet(0x67);
    } else {
        msetup_MesClear();
    }
    dir = msetup_SequenceBackF == 0 ? 1.0f : -1.0f;
    j = 0;
    while (TRUE) {
        for (i = 0; i < count; i++) {
            if (dir > 0.0f) {
                time = j - (count - 1 - i) * 10;
            } else {
                time = j - i * 10;
            }
            if (time == 0.0f) {
                HuAudFXPlay(0xAB);
            }
            if (time > 0.0f && time <= 20.0f) {
                pos[i].z = home[i].z + (1.0f - sindf(time * 4.5f)) * 1250.0f * dir;
                if (time == 10.0f) {
                    Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, 0);
                    Hu3DMotionSpeedSet(models[i], 1.5f);
                }
                Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
            } else if (done[i] == FALSE && time > 25.0f) {
                if (Hu3DModelMotionGet(models[i]) != msetup_Motions[33]) {
                    if (Hu3DMotionTimeGet(models[i]) >= Hu3DModelMotionMaxTimeGet(models[i])) {
                        HuAudFXPlay(0xB1);
                        Hu3DMotionSet(models[i], msetup_Motions[33]);
                    }
                } else if (Hu3DMotionTimeGet(models[i]) >= Hu3DModelMotionMaxTimeGet(models[i])) {
                    Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                    done[i] = TRUE;
                }
            }
        }
        for (i = 0; i < count; i++) {
            msetup_EspHookPosSet(models[i], panels[i], "cl_panel");
            msetup_LevelSprPosSet(icons[i]);
            msetup_PlaceSprSet(i, panels[i], 10, 20);
        }
        for (i = 0; i < count; i++) {
            if (!done[i]) {
                break;
            }
        }
        if (i == count) {
            break;
        }
        HuPrcVSleep();
        j++;
    }
    do {
        result = 0;
        if (msetup_ModeNo != 2) {
            result = msetup_MesWait();
        }
        if (result == -1) {
            for (i = msetup_Setup.playerCount; i < 4; i++) {
                msetup_LevelNo[i] = -1;
            }
            result = 0;
            break;
        }
        msetup_PlacesClear();
        msetup_SelectNo = 1;
        msetup_CursorJump(1);
        msetup_CursorOnF = 1;
        HuPrcSleep(5);
        index = msetup_Setup.playerCount;
        if (result == 0) {
            setAll = TRUE;
            msetup_MesSet(0x68);
        } else {
            setAll = FALSE;
            message[1] = msetup_Setup.character[index];
            msetup_MesInsert((u32)message, 0);
            msetup_MesSet(0x66);
        }
        msetup_MesWait();
        angle = 0.0f;
        while (TRUE) {
            if (ABS(HuPadStkX[msetup_ControlPort]) > 30 ||
                ABS(HuPadStkY[msetup_ControlPort]) > 30) {
                i = msetup_PlaceNextGet(msetup_SelectNo, count,
                                                           -HuPadStkX[msetup_ControlPort],
                                                           HuPadStkY[msetup_ControlPort]);
                if (i != -1) {
                    HuAudFXPlay(1);
                    msetup_CursorPlaceSet(i);
                    angle = 0.0f;
                    espScaleSet(icons[msetup_SelectNo], 1.0f, 1.0f);
                    HuPrcSleep(6);
                    msetup_SelectNo = i;
                }
            }
            if (HuPadBtnDown[msetup_ControlPort] & B_BUTTON) {
                HuAudFXPlay(4);
                index--;
                msetup_LevelNo[index] = -1;
                if (index < msetup_Setup.playerCount || setAll) {
                    if (setAll) {
                        for (i = msetup_Setup.playerCount; i < 4; i++) {
                            msetup_LevelNo[i] = -1;
                        }
                    }
                    result = 0;
                    selected = -1;
                    if (msetup_ModeNo != 2) {
                        msetup_MesSet(0x67);
                    }
                    break;
                }
                if (!setAll) {
                    message[1] = msetup_Setup.character[index];
                    msetup_MesInsert((u32)message, 0);
                    msetup_MesSet(0x66);
                    msetup_MesWait();
                }
            }
            if (HuPadBtnDown[msetup_ControlPort] & A_BUTTON) {
                HuAudFXPlay(2);
                selected = msetup_SelectNo;
                if (!setAll) {
                    msetup_LevelNo[index] = selected;
                } else {
                    for (i = msetup_Setup.playerCount; i < total; i++) {
                        msetup_LevelNo[i] = selected;
                    }
                }
                index++;
                if (index > 3 || setAll) {
                    result = 1;
                    break;
                }
                message[1] = msetup_Setup.character[index];
                msetup_MesInsert((u32)message, 0);
                msetup_MesSet(0x66);
                msetup_MesWait();
            }
            scale = cosdf(angle) * 0.1f + 0.9f;
            espScaleSet(icons[msetup_SelectNo], scale, scale);
            angle += 20.0f;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            HuPrcVSleep();
        }
        espScaleSet(icons[msetup_SelectNo], 1.0f, 1.0f);
        msetup_CursorOnF = 0;
        HuPrcSleep(5);
        if (msetup_ModeNo == 2 && selected == -1) {
            break;
        }
    } while (result != 1);
    HuAudFXPlay(0xB1);
    for (i = 0; i < count; i++) {
        Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
        Hu3DMotionSpeedSet(models[i], 2.0f);
    }
    if (result) {
        if (setAll) {
            Hu3DMotionAttrChange(models[selected], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            for (j = 0; j < 30; j++) {
                if (j == 15) {
                    Hu3DMotionAttrChange(models[selected], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
                    HuAudFXPlay(0xB1);
                }
                for (i = 0; i < count; i++) {
                    msetup_EspHookPosSet(models[i], panels[i], "cl_panel");
                    msetup_LevelSprPosSet(icons[i]);
                }
                HuPrcVSleep();
            }
        } else {
            for (j = 0; j < 15; j++) {
                for (i = 0; i < count; i++) {
                    msetup_EspHookPosSet(models[i], panels[i], "cl_panel");
                    msetup_LevelSprPosSet(icons[i]);
                }
                HuPrcVSleep();
            }
        }
        for (i = 0; i < count; i++) {
            Hu3DMotionSet(models[i], msetup_Motions[37]);
            Hu3DMotionSpeedSet(models[i], 1.5f);
        }
        for (j = 0; j < 10; j++) {
            for (i = 0; i < count; i++) {
                pos[i].z = home[i].z - j * 100;
                Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
                msetup_EspHookPosSet(models[i], panels[i], "cl_panel");
                msetup_LevelSprPosSet(icons[i]);
            }
            HuPrcVSleep();
        }
        for (i = 0; i < total; i++) {
            msetup_Setup.level[i] = msetup_LevelNo[i];
        }
    } else {
        for (i = msetup_Setup.playerCount; i < total; i++) {
            msetup_LevelNo[i] = -1;
        }
        HuAudFXPlay(0xB1);
        for (j = 0; j < 15; j++) {
            for (i = 0; i < count; i++) {
                msetup_EspHookPosSet(models[i], panels[i], "cl_panel");
                msetup_LevelSprPosSet(icons[i]);
            }
            HuPrcVSleep();
        }
        for (i = 0; i < count; i++) {
            Hu3DMotionSet(models[i], msetup_Motions[38]);
            Hu3DMotionSpeedSet(models[i], 1.5f);
        }
        for (j = 0; j < 11; j++) {
            for (i = 0; i < count; i++) {
                pos[i].z = home[i].z + (1.0f - cosdf(j * 9.0f)) * 1250.0f;
                Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
                msetup_EspHookPosSet(models[i], panels[i], "cl_panel");
                msetup_LevelSprPosSet(icons[i]);
            }
            HuPrcVSleep();
        }
    }
    for (i = 0; i < count; i++) {
        Hu3DModelAttrChange(models[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < count; i++) {
        espKill(panels[i]);
        SprAnimKill(panelAnims[i]);
        espKill(icons[i]);
        SprAnimKill(iconAnims[i]);
    }
    for (i = 0; i < count; i++) {
        msetup_ModelPoseSet(msetup_ModelTbl, i + 33, models[i]);
    }
    return result;
}

// Places a picture on its panel.
void msetup_LevelSprPosSet(s16 sprite) {
    espPosSet(sprite, msetup_SignPos.x, msetup_SignPos.y + 24.0f);
}

// Shows the level of each computer player over the figure.
void msetup_LevelSignProc(void) {
    s16 anims[4];
    s16 sprites[4];
    s16 shown[4];
    Vec pos;
    Vec2f screen;
    s16 angle[4];
    s16 state[4];
    s16 frame[4];
    s16 i;
    f32 scale;

    for (i = 0; i < 4; i++) {
        anims[i] = espFileLoad(msetup_LevelSignFile[i]);
    }
    for (i = 0; i < 4; i++) {
        sprites[i] = -1;
        msetup_LevelNo[i] = shown[i] = -1;
        angle[i] = i * 45;
        state[i] = -1;
    }
    while (TRUE) {
        HuPrcVSleep();
        for (i = 0; i < 4; i++) {
            if (msetup_LevelNo[i] != -1 && shown[i] == -1) {
                if (sprites[i] != -1) {
                    espKill(sprites[i]);
                }
                sprites[i] = InitEspriteSlot(anims[msetup_LevelNo[i]], 0, 1);
                espTPLvlSet(sprites[i], 0x100);
                espPriSet(sprites[i], 5);
                shown[i] = msetup_LevelNo[i];
                frame[i] = 0;
                state[i] = 0;
            }
            if (msetup_LevelNo[i] == -1 && shown[i] != -1) {
                shown[i] = msetup_LevelNo[i];
                state[i] = 1;
                frame[i] = 0;
            }
            switch (state[i]) {
                case 0:
                    if (frame[i] >= 10) {
                        state[i] = -1;
                    }
                    scale = sindf(frame[i] * 9.0f);
                    espScaleSet(sprites[i], scale, scale);
                    frame[i]++;
                    break;
                case 1:
                    if (frame[i] >= 10) {
                        state[i] = -1;
                        espKill(sprites[i]);
                        sprites[i] = -1;
                    } else {
                        scale = sindf(frame[i] * 9.0f + 90.0f);
                        espScaleSet(sprites[i], scale, scale);
                        frame[i]++;
                    }
                    break;
            }
            if (msetup_LevelNo[i] != -1) {
                Hu3DModelPosGet(msetup_Models[msetup_Setup.character[i] * 2 + 12], &pos);
                pos.y += 130.0f;
                Hu3DCam3DToScreen(0, &pos, &screen);
                screen.x += 2.0f * sindf(angle[i]);
                screen.y += 2.0f * sindf(angle[i]);
                angle[i] += 20;
                if (angle[i] > 360) {
                    angle[i] -= 360;
                }
                espPosSet(sprites[i], screen.x, screen.y);
            }
        }
    }
}

// Shows the coins at the start over each figure.
void msetup_CoinSignProc(void) {
    s16 anims[6];
    s16 sprites[4];
    s16 shown[4];
    Vec pos;
    Vec2f screen;
    s16 angle[4];
    s16 state[4];
    s16 frame[4];
    s16 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        anims[i] = espFileLoad(msetup_CoinSignFile[i]);
    }
    for (i = 0; i < 4; i++) {
        sprites[i] = -1;
        msetup_CoinNo[i] = shown[i] = -1;
        angle[i] = i * 45;
        state[i] = -1;
    }
    while (TRUE) {
        HuPrcVSleep();
        for (i = 0; i < 4; i++) {
            if (msetup_CoinNo[i] > 0 && shown[i] == -1) {
                if (sprites[i] != -1) {
                    espKill(sprites[i]);
                }
                sprites[i] = InitEspriteSlot(anims[msetup_CoinNo[i]], 0, 1);
                espTPLvlSet(sprites[i], 0x100);
                espPriSet(sprites[i], 5);
                shown[i] = msetup_CoinNo[i];
                frame[i] = 0;
                state[i] = 0;
            }
            if (msetup_CoinNo[i] == -1 && shown[i] > 0) {
                shown[i] = msetup_CoinNo[i];
                state[i] = 1;
                frame[i] = 0;
            }
            switch (state[i]) {
                case 0:
                    if (frame[i] >= 10) {
                        state[i] = -1;
                    }
                    scale = sindf(frame[i] * 9.0f);
                    espScaleSet(sprites[i], scale, scale);
                    frame[i]++;
                    break;
                case 1:
                    if (frame[i] >= 10) {
                        state[i] = -1;
                        espKill(sprites[i]);
                        sprites[i] = -1;
                    } else {
                        scale = sindf(frame[i] * 9.0f + 90.0f);
                        espScaleSet(sprites[i], scale, scale);
                        frame[i]++;
                    }
                    break;
            }
            if (msetup_CoinNo[i] > 0) {
                Hu3DModelPosGet(msetup_Models[msetup_Setup.character[i] * 2 + 12], &pos);
                pos.z -= 40.0f;
                pos.y += 150.0f;
                Hu3DCam3DToScreen(0, &pos, &screen);
                screen.x += 2.0f * sindf(angle[i]);
                screen.y += 2.0f * sindf(angle[i]);
                angle[i] += 30;
                if (angle[i] > 360) {
                    angle[i] -= 360;
                }
                espPosSet(sprites[i], screen.x, screen.y);
            }
        }
    }
}

// Text that the tables of this overlay point to
const char msetup_Str_time30[] = "time30";
const char msetup_Str_time10[] = "time10";
const char msetup_Str_time50[] = "time50";
const char msetup_Str_time35[] = "time35";
const char msetup_Str_time20[] = "time20";

// Choice of the number of turns; FALSE after B.
s32 msetup_LengthSelect(void) {
    Vec pos;
    Vec cur;
    f32 mtx[4][4];
    Vec2f screen;
    HmfNodeData *nodes[3];
    s16 motion = msetup_Motions[39];
    s16 model;
    s16 frame;
    s16 i;
    s16 set;
    s16 choice;
    s16 result;
    f32 angle;

    if (omovlevtno != 2) {
        model = msetup_Models[39];
    } else {
        model = msetup_Models[47];
    }
    if (msetup_SequenceBackF == 0) {
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        Hu3DMotionSet(model, motion);
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        Hu3DModelPosGet(model, &pos);
        cur = pos;
        cur.z += 1200.0f;
        HuAudFXPlay(0xAC);
        Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
        for (frame = 0; frame < 21; frame++) {
            cur.z = (1.0f - sindf(frame * 4.5f)) * 1200.0f + pos.z;
            Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
            HuPrcVSleep();
        }
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
        HuAudFXPlay(0xB8);
        while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
            HuPrcVSleep();
        }
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    } else {
        if (omovlevtno != 2) {
            Hu3DModelPosGet(model, &pos);
            for (frame = 0; frame < 21; frame++) {
                Hu3DModelPosSet(model, pos.x, pos.y, pos.z - sindf(frame * 4.5f) * 300.0f);
                HuPrcVSleep();
            }
        }
        msetup_ModelPoseSet(msetup_ModelTbl, 39, model);
        Hu3DModelPosGet(model, &pos);
        cur = pos;
    }
    set = omovlevtno == 2 ? 3 : 0;
    for (i = 0; i < 3; i++) {
        Hu3DMotionObjMtxGet(model, Hu3DMotionTimeGet(model), msetup_LengthNodeName[set + i], mtx);
        msetup_HookScreenPosGet(model, &screen, mtx);
        msetup_PlacePosSet(i, &screen, 5, 0);
        nodes[i] = Hu3DModelObjGroupGet(model, msetup_LengthNodeName[set + i]);
    }
    msetup_PlacesClear();
    msetup_SelectNo = 0;
    msetup_CursorJump(0);
    msetup_CursorOnF = 1;
    HuPrcSleep(5);
    if (omovlevtno != 2) {
        msetup_MesSet(msetup_SelectNo + 0x6A);
    } else {
        msetup_MesSet(msetup_SelectNo + 0x6A1);
    }
    msetup_MesWait();
    angle = 0.0f;
    while (TRUE) {
        if (ABS(HuPadStkX[msetup_ControlPort]) > 30 || ABS(HuPadStkY[msetup_ControlPort]) > 30) {
            i = msetup_PlaceNextGet(msetup_SelectNo, 3, -HuPadStkX[msetup_ControlPort], HuPadStkY[msetup_ControlPort]);
            if (i != -1) {
                HuAudFXPlay(1);
                nodes[msetup_SelectNo]->scale.x = nodes[msetup_SelectNo]->scale.y = 1.0f;
                msetup_CursorPlaceSet(i);
                HuPrcSleep(5);
                if (omovlevtno != 2) {
                    msetup_MesSet(i + 0x6A);
                } else {
                    msetup_MesSet(i + 0x6A1);
                }
                msetup_MesWait();
                msetup_SelectNo = i;
                angle = 0.0f;
            }
        }
        if (HuPadBtnDown[msetup_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            result = FALSE;
            choice = -1;
            break;
        }
        if (HuPadBtnDown[msetup_ControlPort] & A_BUTTON) {
            RepeatVibrator(msetup_ControlPort, 2, 3, 10);
            choice = msetup_SelectNo;
            result = TRUE;
            break;
        }
        angle += 30.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        nodes[msetup_SelectNo]->scale.x = cosdf(angle) * 0.2f + 1.0f;
        nodes[msetup_SelectNo]->scale.y = cosdf(angle) * 0.2f + 1.0f;
        HuPrcVSleep();
    }
    msetup_CursorOnF = 0;
    nodes[msetup_SelectNo]->scale.x = nodes[msetup_SelectNo]->scale.y = 1.0f;
    if (result) {
        HmfNodeData *arrow;
        HmfNodeData *longHand;
        HmfNodeData *shortHand;
        f32 target;
        f32 diff;
        f32 turn;

        HuAudFXPlay(0xB2);
        arrow = Hu3DModelObjGroupGet(model, "tokei_hari");
        longHand = Hu3DModelObjGroupGet(model, "tokei_hari2");
        shortHand = Hu3DModelObjGroupGet(model, "tokei_hari3");
        if (choice == 0) {
            target = 0.0f;
        } else if (choice == 1) {
            target = 240.0f;
        } else {
            target = 120.0f;
        }
        diff = arrow->rot.z - target;
        if (ABS(diff) > 120.0f) {
            diff = -(diff / 2.0f);
        }
        if (diff < 0.0f) {
            diff = 240.0f;
        }
        turn = diff + 360.0f;
        for (frame = 0; frame < 21; frame++) {
            arrow->rot.z -= turn / 20.0f;
            if (arrow->rot.z < 0.0f) {
                arrow->rot.z += 360.0f;
            }
            longHand->rot.z -= turn / 40.0f;
            if (longHand->rot.z < 0.0f) {
                longHand->rot.z += 360.0f;
            }
            shortHand->rot.z -= turn / 10.0f;
            if (shortHand->rot.z < 0.0f) {
                shortHand->rot.z += 360.0f;
            }
            HuPrcVSleep();
        }
        arrow->rot.z = target;
        HuAudFXPlay(0xB3);
        for (frame = 0; frame < 11; frame++) {
            arrow->scale.x = arrow->scale.y = arrow->scale.z = sindf(frame * 18.0f) * 0.5f + 1.0f;
            HuPrcVSleep();
        }
        arrow->scale.x = arrow->scale.y = arrow->scale.z = 1.0f;
        if (omovlevtno != 2) {
            for (frame = 0; frame < 11; frame++) {
                cur.z = sindf(frame * 9.0f) * 300.0f + pos.z;
                Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
                HuPrcVSleep();
            }
        }
        if (choice == 0) {
            msetup_Setup.length = 0;
        } else if (choice == 1) {
            msetup_Setup.length = 1;
        } else {
            msetup_Setup.length = 2;
        }
    } else {
        HuAudFXPlay(0xB8);
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
        Hu3DMotionSpeedSet(model, 2.0f);
        while (Hu3DMotionTimeGet(model) > 0.0f) {
            HuPrcVSleep();
        }
        for (frame = 0; frame < 11; frame++) {
            cur.z = (1.0f - cosdf(frame * 9.0f)) * 1200.0f + pos.z;
            Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        msetup_ModelPoseSet(msetup_ModelTbl, 39, model);
    }
    return result;
}

// Moves the clock with the lengths out, up or down.
void msetup_LengthModelMove(s16 reverse) {
    Vec start;
    Vec pos;
    f32 dir;
    s16 model;
    s16 i;

    if (omovlevtno != 2) {
        model = msetup_Models[39];
    } else {
        model = msetup_Models[47];
    }
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
    Hu3DMotionSpeedSet(model, 2.0f);
    while (Hu3DMotionTimeGet(model) > 0.0f) {
        HuPrcVSleep();
    }
    Hu3DModelPosGet(model, &pos);
    start = pos;
    if (reverse != 0) {
        dir = -1.0f;
    } else {
        dir = 1.0f;
    }
    for (i = 0; i < 16; i++) {
        pos.z = (1.0f - cosdf(i * 6.0f)) * (dir * 1200.0f - start.z) + start.z;
        Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
}

// Choice with or without bonus stars: 1 start, 0 choose again or leave, -1 after B.
s32 msetup_BonusSelect(void) {
    s16 models[2] = { msetup_Models[40], msetup_Models[41] };
    s16 done[2];
    Vec home[2];
    Vec pos[2];
    s16 i;
    s16 j;
    s16 result;
    s16 selected;
    s16 model;
    f32 offset;

    if (msetup_SequenceBackF == 0) {
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrChange(models[i], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionSet(models[i], msetup_Motions[42]);
            Hu3DMotionTimeSet(models[i], 30.0f);
            Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            home[i].x = pos[i].x = HmfModelData[models[i]].pos.x;
            home[i].y = pos[i].y = HmfModelData[models[i]].pos.y;
            home[i].z = pos[i].z = HmfModelData[models[i]].pos.z;
            pos[i].z += 1200.0f;
            Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
            done[i] = FALSE;
        }
        msetup_BonusAnim[0] = espFileLoad(0x90089);
        msetup_BonusSpr[0] = InitEspriteSlot(msetup_BonusAnim[0], 0, 1);
        espTPLvlSet(msetup_BonusSpr[0], 0x100);
        espPriSet(msetup_BonusSpr[0], 100);
        msetup_BonusAnim[1] = espFileLoad(0x9008A);
        msetup_BonusSpr[1] = InitEspriteSlot(msetup_BonusAnim[1], 0, 1);
        espTPLvlSet(msetup_BonusSpr[1], 0x100);
        espPriSet(msetup_BonusSpr[1], 100);
        j = 0;
        while (TRUE) {
            for (i = 0; i < 2; i++) {
                offset = j - (2 - i) * 10;
                if (offset == 0.0f) {
                    HuAudFXPlay(0xAB);
                }
                if (offset > 0.0f && offset <= 20.0f) {
                    pos[i].z = home[i].z + (1.0f - sindf(offset * 4.5f)) * 1200.0f;
                    if (offset == 10.0f) {
                        HuAudFXPlay(0xB1);
                        Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, 0);
                        Hu3DMotionSpeedSet(models[i], 1.5f);
                    }
                    Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
                } else if (done[i] == FALSE && offset > 20.0f) {
                    if (Hu3DModelMotionGet(models[i]) != msetup_Motions[40]) {
                        if (Hu3DMotionTimeGet(models[i]) >= Hu3DModelMotionMaxTimeGet(models[i])) {
                            Hu3DMotionSet(models[i], msetup_Motions[40]);
                        }
                    } else if (Hu3DMotionTimeGet(models[i]) >= Hu3DModelMotionMaxTimeGet(models[i])) {
                        Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        done[i] = TRUE;
                    }
                }
            }
            for (i = 0; i < 2; i++) {
                msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
                msetup_PlaceSprSet(i, msetup_BonusSpr[i], 0, 8);
                msetup_SprPosGet(msetup_BonusSpr[i], &msetup_BonusPos[i]);
            }
            if (done[0] && done[1]) {
                break;
            }
            HuPrcVSleep();
            j++;
        }
    } else {
        for (i = 0; i < 2; i++) {
            Hu3DModelPosGet(models[i], &pos[i]);
            msetup_ModelPoseSet(msetup_ModelTbl, i + 40, models[i]);
            Hu3DModelPosGet(models[i], &home[i]);
            Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
        }
    }
    msetup_SequenceBackF = 0;
    msetup_PlacesClear();
    msetup_SelectNo = 0;
    msetup_CursorJump(0);
    msetup_CursorOnF = 1;
    HuPrcSleep(5);
    espPosSet(msetup_BonusSpr[msetup_SelectNo], msetup_BonusPos[msetup_SelectNo].x, msetup_BonusPos[msetup_SelectNo].y - 3);
    msetup_MesSet(msetup_SelectNo + 0x6F);
    msetup_MesWait();
    while (TRUE) {
        if (ABS(HuPadStkX[msetup_ControlPort]) > 30 ||
            ABS(HuPadStkY[msetup_ControlPort]) > 30) {
            i = msetup_PlaceNextGet(msetup_SelectNo, 2,
                                                       -HuPadStkX[msetup_ControlPort],
                                                       HuPadStkY[msetup_ControlPort]);
            if (i != -1) {
                HuAudFXPlay(1);
                msetup_CursorPlaceSet(i);
                for (j = 1; j < 4; j++) {
                    espPosSet(msetup_BonusSpr[msetup_SelectNo], msetup_BonusPos[msetup_SelectNo].x, j + msetup_BonusPos[msetup_SelectNo].y);
                    HuPrcVSleep();
                }
                for (j = 1; j < 4; j++) {
                    espPosSet(msetup_BonusSpr[i], msetup_BonusPos[i].x, msetup_BonusPos[i].y - j);
                    HuPrcVSleep();
                }
                msetup_MesSet(i + 0x6F);
                msetup_MesWait();
                msetup_SelectNo = i;
            }
        }
        if (HuPadBtnDown[msetup_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            result = 0;
            selected = -1;
            break;
        }
        if (HuPadBtnDown[msetup_ControlPort] & A_BUTTON) {
            HuAudFXPlay(2);
            RepeatVibrator(msetup_ControlPort, 2, 3, 10);
            result = 1;
            selected = msetup_SelectNo;
            break;
        }
        HuPrcVSleep();
    }
    msetup_CursorOnF = 0;
    espPosSet(msetup_BonusSpr[msetup_SelectNo], msetup_BonusPos[msetup_SelectNo].x, msetup_BonusPos[msetup_SelectNo].y);
    if (result) {
        HuAudFXPlay(0xB1);
        for (i = 0; i < 2; i++) {
            if (selected != i) {
                Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
            }
            Hu3DMotionSpeedSet(models[i], 2.0f);
        }
        for (j = 0; j < 15; j++) {
            for (i = 0; i < 2; i++) {
                msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
            }
            HuPrcVSleep();
        }
        offset = selected == 0 ? -1200.0f : 1200.0f;
        for (j = 0; j < 11; j++) {
            i = selected;
            HmfModelData[models[i]].pos.z = home[i].z + (1.0f - cosdf(j * 9.0f)) * (-150.0f - home[i].z);
            msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
            i ^= 1;
            HmfModelData[models[i]].pos.z = home[i].z + (1.0f - cosdf(j * 9.0f)) * offset;
            msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
            HuPrcVSleep();
        }
        msetup_MesSet(0x71);
        if (msetup_MesWait() != 0) {
            msetup_MesSet(0x72);
            if (msetup_MesWait() != 0) {
                msetup_MesSet(0x6E);
                msetup_MesWait();
                model = models[selected ^ 1];
                if (selected == 0) {
                    offset = -1200.0f;
                    Hu3DMotionSet(model, msetup_Motions[42]);
                } else {
                    offset = 1200.0f;
                    Hu3DMotionSet(model, msetup_Motions[43]);
                }
                Hu3DMotionSpeedSet(model, 1.5f);
                Hu3DMotionTimeSet(model, 30.0f);
                for (j = 0; j < 11; j++) {
                    i = selected;
                    HmfModelData[models[i]].pos.z = home[i].z + cosdf(j * 9.0f) * (-150.0f - home[i].z);
                    msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
                    i ^= 1;
                    HmfModelData[models[i]].pos.z = home[i].z + (1.0f - sindf(j * 9.0f)) * offset;
                    msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
                    HuPrcVSleep();
                }
                while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
                    msetup_EspHookPosSet(model, msetup_BonusSpr[selected ^ 1], "bns_panel");
                    HuPrcVSleep();
                }
                HuAudFXPlay(0xB1);
                Hu3DMotionSet(model, msetup_Motions[40]);
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, 0);
                for (j = 0; j < 15; j++) {
                    for (i = 0; i < 2; i++) {
                        msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
                    }
                    HuPrcVSleep();
                }
                msetup_SequenceBackF = 1;
                return 0;
            }
            result = 0;
        } else {
            HuAudFXPlay(GwSystem.current_board_index != 5 ? 0x125 : 0xC4);
        }
        Hu3DMotionAttrChange(models[selected], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
        Hu3DMotionAttrChange(msetup_Models[39], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
        Hu3DMotionSpeedSet(msetup_Models[39], 2.0f);
        for (j = 0; j < 15; j++) {
            for (i = 0; i < 2; i++) {
                msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
            }
            HuPrcVSleep();
        }
        HuAudFXPlay(0xB8);
        for (i = 0; i < 2; i++) {
            Hu3DMotionSet(models[i], msetup_Motions[42]);
            Hu3DMotionSpeedSet(models[i], 1.5f);
        }
        for (j = 1; j < 11; j++) {
            HmfModelData[models[selected]].pos.z -= j * 100;
            msetup_EspHookPosSet(models[selected], msetup_BonusSpr[selected], "bns_panel");
            if (result == 0) {
                HmfModelData[models[selected ^ 1]].pos.z -= j * 100;
                msetup_EspHookPosSet(models[selected ^ 1], msetup_BonusSpr[selected ^ 1], "bns_panel");
            }
            HmfModelData[msetup_Models[39]].pos.z -= 100.0f;
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(msetup_Models[39], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        msetup_ModelPoseSet(msetup_ModelTbl, 39, msetup_Models[39]);
        for (i = msetup_Setup.playerCount; i < 4; i++) {
            msetup_LevelNo[i] = -1;
        }
        msetup_Setup.bonus = selected != 1;
    } else {
        HuAudFXPlay(0xB1);
        for (i = 0; i < 2; i++) {
            Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
            Hu3DMotionSpeedSet(models[i], 2.0f);
        }
        for (j = 0; j < 15; j++) {
            for (i = 0; i < 2; i++) {
                msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
            }
            HuPrcVSleep();
        }
        HuAudFXPlay(0xB8);
        for (i = 0; i < 2; i++) {
            Hu3DMotionSet(models[i], msetup_Motions[43]);
            Hu3DMotionSpeedSet(models[i], 1.5f);
        }
        for (j = 0; j < 11; j++) {
            for (i = 0; i < 2; i++) {
                pos[i].z = home[i].z + (1.0f - cosdf(j * 9.0f)) * 1200.0f;
                Hu3DModelPosSet(models[i], pos[i].x, pos[i].y, pos[i].z);
                msetup_EspHookPosSet(models[i], msetup_BonusSpr[i], "bns_panel");
            }
            HuPrcVSleep();
        }
        result = -1;
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrChange(models[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 2; i++) {
        espKill(msetup_BonusSpr[i]);
        SprAnimKill(msetup_BonusAnim[i]);
    }
    for (i = 0; i < 2; i++) {
        msetup_ModelPoseSet(msetup_ModelTbl, i + 40, models[i]);
    }
    return result;
}

// Position of a sprite.
void msetup_SprPosGet(s16 id, CursorPlace *pos) {
    pos->x = espData[id].x;
    pos->y = espData[id].y;
}

// Choice of the modes that are open; FALSE after B.
s32 msetup_ModeSelect(void) {
    s16 models[3] = { msetup_Models[44], msetup_Models[45], msetup_Models[46] };
    s16 done[3];
    Vec pos[3];
    Vec cur[3];
    s16 result;
    s16 choice;
    s16 count;
    s16 i;
    s16 frame;
    f32 dir;
    f32 t;
    f32 angle;
    f32 scale;

    count = 1;
    if (msetup_GameBoughtCount >= 20) {
        count = 2;
    }
    if (msetup_GameBoughtCount >= 30 && (msetup_TypeToBuyCount[7] != 0 || msetup_TypeBoughtCount[7] != 0)) {
        count++;
    }
    for (i = 0; i < count; i++) {
        Hu3DModelAttrChange(models[i], HU3D_ATTR_DISPOFF, 0);
        Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(models[i], 2.0f);
        pos[i] = msetup_ModePos[count - 1][i];
        cur[i] = pos[i];
        cur[i].z += 1200.0f;
        if (msetup_SequenceBackF == 0 || i != msetup_ModeNo) {
            Hu3DModelPosSet(models[i], cur[i].x, cur[i].y, cur[i].z);
        }
        done[i] = FALSE;
    }
    if (msetup_ModeBackAnim == -1) {
        msetup_ModeBackAnim = espFileLoad(0x90088);
        for (i = 0; i < count; i++) {
            msetup_ModeBackSpr[i] = InitEspriteSlot(msetup_ModeBackAnim, 0, 1);
            espPriSet(msetup_ModeBackSpr[i], 5);
            espTPLvlSet(msetup_ModeBackSpr[i], 0x100);
            msetup_ModeAnim[i] = espFileLoad(msetup_ModeFile[i]);
            msetup_ModeSpr[i] = InitEspriteSlot(msetup_ModeAnim[i], 0, 1);
            espPriSet(msetup_ModeSpr[i], 5);
            espTPLvlSet(msetup_ModeSpr[i], 0x100);
        }
    }
    if (msetup_SequenceBackF != 0) {
        Hu3DModelPosGet(models[msetup_ModeNo], &pos[msetup_ModeNo]);
        for (frame = 0; frame < 16; frame++) {
            t = 1.0f - cosdf(frame * 6.0f);
            Hu3DModelPosSet(models[msetup_ModeNo], pos[msetup_ModeNo].x, pos[msetup_ModeNo].y, t * (-1200.0f - pos[msetup_ModeNo].z) + pos[msetup_ModeNo].z);
            msetup_EspHookPosSet(models[msetup_ModeNo], msetup_ModeBackSpr[msetup_ModeNo], "mode_panel");
            msetup_LevelSprPosSet(msetup_ModeSpr[msetup_ModeNo]);
            HuPrcVSleep();
        }
        pos[msetup_ModeNo] = msetup_ModePos[count - 1][msetup_ModeNo];
    }
    HuAudFXPlay(0xBD);
    dir = msetup_SequenceBackF == 0 ? 1.0f : -1.0f;
    for (frame = 0;; frame++) {
        for (i = 0; i < count; i++) {
            t = frame - (dir > 0.0f ? 2 - i : i) * 10;
            if (t > 0.0f && t <= 20.0f) {
                cur[i].z = pos[i].z + (1.0f - sindf(t * 4.5f)) * 1200.0f * dir;
                Hu3DModelPosSet(models[i], cur[i].x, cur[i].y, cur[i].z);
            } else if (!done[i] && t > 25.0f) {
                done[i] = TRUE;
            }
        }
        for (i = 0, result = 0; i < count; i++) {
            msetup_EspHookPosSet(models[i], msetup_ModeBackSpr[i], "mode_panel");
            msetup_LevelSprPosSet(msetup_ModeSpr[i]);
            msetup_PlaceSprSet(i, msetup_ModeBackSpr[i], 10, 20);
            if (done[i]) {
                result++;
            }
        }
        if (result == count) {
            break;
        }
        HuPrcVSleep();
    }
    msetup_PlacesClear();
    msetup_SelectNo = 0;
    msetup_CursorJump(0);
    msetup_CursorOnF = 1;
    msetup_MesSet(0x68C);
    HuPrcSleep(5);
    angle = 0.0f;
    while (TRUE) {
        if (ABS(HuPadStkX[msetup_ControlPort]) > 30 || ABS(HuPadStkY[msetup_ControlPort]) > 30) {
            i = msetup_PlaceNextGet(msetup_SelectNo, count, -HuPadStkX[msetup_ControlPort], HuPadStkY[msetup_ControlPort]);
            if (i != -1) {
                HuAudFXPlay(1);
                msetup_CursorPlaceSet(i);
                angle = 0.0f;
                espScaleSet(msetup_ModeSpr[msetup_SelectNo], 1.0f, 1.0f);
                HuPrcSleep(6);
                msetup_SelectNo = i;
                msetup_MesSet(i + 0x68C);
                msetup_MesWait();
            }
        }
        if (HuPadBtnDown[msetup_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            result = FALSE;
            choice = -1;
            break;
        }
        if (HuPadBtnDown[msetup_ControlPort] & A_BUTTON) {
            HuAudFXPlay(2);
            choice = msetup_SelectNo;
            result = TRUE;
            break;
        }
        scale = cosdf(angle) * 0.1f + 0.9f;
        espScaleSet(msetup_ModeSpr[msetup_SelectNo], scale, scale);
        angle += 20.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();
    }
    espScaleSet(msetup_ModeSpr[msetup_SelectNo], 1.0f, 1.0f);
    msetup_CursorOnF = 0;
    if (result) {
        for (frame = 0; frame < 21; frame++) {
            for (i = 0; i < count; i++) {
                if (i == choice) {
                    if (frame < 16) {
                        t = 1.0f - cosdf(frame * 6.0f);
                        cur[i].y = t * (550.0f - pos[i].y) + pos[i].y;
                        cur[i].z = t * (380.0f - pos[i].z) + pos[i].z;
                    }
                } else if (frame > 5) {
                    t = 1.0f - cosdf((frame - 5) * 6.0f);
                    cur[i].z = t * (-1200.0f - pos[i].z) + pos[i].z;
                }
                Hu3DModelPosSet(models[i], cur[i].x, cur[i].y, cur[i].z);
                msetup_EspHookPosSet(models[i], msetup_ModeBackSpr[i], "mode_panel");
                msetup_LevelSprPosSet(msetup_ModeSpr[i]);
            }
            HuPrcVSleep();
        }
        msetup_ModeNo = choice;
    } else {
        for (frame = 0; frame < 11; frame++) {
            for (i = 0; i < count; i++) {
                cur[i].z = pos[i].z + (1.0f - cosdf(frame * 9.0f)) * 1200.0f;
                Hu3DModelPosSet(models[i], cur[i].x, cur[i].y, cur[i].z);
                msetup_EspHookPosSet(models[i], msetup_ModeBackSpr[i], "mode_panel");
                msetup_LevelSprPosSet(msetup_ModeSpr[i]);
            }
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 3; i++) {
        if (choice != i) {
            Hu3DModelAttrChange(models[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    return result;
}

// Moves the panel of the mode out.
void msetup_ModeModelMove(s16 reverse) {
    s16 models[3] = { msetup_Models[44], msetup_Models[45], msetup_Models[46] };
    Vec start;
    Vec pos;
    f32 dir;
    s16 i;

    Hu3DModelPosGet(models[msetup_ModeNo], &pos);
    start = pos;
    if (reverse != 0) {
        dir = -1.0f;
    } else {
        dir = 1.0f;
    }
    for (i = 0; i < 16; i++) {
        pos.z = (1.0f - cosdf(i * 6.0f)) * (dir * 1200.0f - start.z) + start.z;
        Hu3DModelPosSet(models[msetup_ModeNo], pos.x, pos.y, pos.z);
        msetup_EspHookPosSet(models[msetup_ModeNo], msetup_ModeBackSpr[msetup_ModeNo], "mode_panel");
        msetup_LevelSprPosSet(msetup_ModeSpr[msetup_ModeNo]);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(models[msetup_ModeNo], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    espDispOff(msetup_ModeBackSpr[msetup_ModeNo]);
    espDispOff(msetup_ModeSpr[msetup_ModeNo]);
}

// Choice of the coins each player starts with; FALSE after B.
s32 msetup_CoinNumberSelect(void) {
    s16 choice[4];
    s16 anims[6];
    s16 sprites[6];
    Vec pos;
    s16 model = msetup_Models[30];
    s16 titleAnim;
    s16 title;
    s16 result;
    s16 i;
    s16 j;
    s16 frame;
    f32 dir;

    if (msetup_SequenceBackF == 0) {
        Hu3DMotionSet(model, msetup_Motions[31]);
    } else {
        for (i = 0; i < 4; i++) {
            msetup_CoinNo[i] = -1;
        }
        Hu3DMotionSet(model, msetup_Motions[32]);
    }
    msetup_MesClear();
    Hu3DMotionTimeSet(model, 30.0f);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelPosGet(model, &pos);
    titleAnim = espFileLoad(0x90084);
    title = InitEspriteSlot(titleAnim, 0, 1);
    espTPLvlSet(title, 0x100);
    espPosSet(title, -100, -100);
    for (j = 0; j < 6; j++) {
        anims[j] = espFileLoad(msetup_CoinNumberFile[j]);
        sprites[j] = InitEspriteSlot(anims[j], 0, 1);
        espTPLvlSet(sprites[j], 0x100);
        espPosSet(sprites[j], -100, -100);
        if (j & 1) {
            HuPrcVSleep();
        }
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    HuAudFXPlay(0xAC);
    dir = msetup_SequenceBackF == 0 ? 1.0f : -1.0f;
    for (frame = 0; frame < 20; frame++) {
        HmfModelData[model].pos.z = (1.0f - sindf(frame * 4.5f)) * 1200.0f * dir + pos.z;
        if (frame == 15) {
            Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
        }
        msetup_EspHookPosSet(model, title, "c_panel");
        for (j = 0; j < 6; j++) {
            msetup_CharacterSprPosSet(sprites[j], j);
        }
        HuPrcVSleep();
    }
    while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
        msetup_EspHookPosSet(model, title, "c_panel");
        for (j = 0; j < 6; j++) {
            msetup_CharacterSprPosSet(sprites[j], j);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0xB1);
    Hu3DMotionSet(model, msetup_Motions[30]);
    while (Hu3DMotionTimeGet(model) < 30.0f) {
        msetup_EspHookPosSet(model, title, "c_panel");
        for (j = 0; j < 6; j++) {
            msetup_CharacterSprPosSet(sprites[j], j);
            msetup_PlaceSprSet(j, sprites[j], 0, 2);
        }
        HuPrcVSleep();
    }
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    msetup_PlacesClear();
    msetup_CursorJump(0);
    msetup_SelectNo = 0;
    msetup_CursorOnF = 1;
    HuPrcSleep(5);
    for (i = 0; i < 4; i++) {
        choice[i] = 0;
    }
    j = 0;
    msetup_MesSet(msetup_Setup.character[0] + 0x696);
    msetup_MesWait();
    while (TRUE) {
        if (ABS(HuPadStkX[msetup_ControlPort]) > 30 || ABS(HuPadStkY[msetup_ControlPort]) > 30) {
            i = msetup_PlaceNextGet(msetup_SelectNo, 6, -HuPadStkX[msetup_ControlPort], HuPadStkY[msetup_ControlPort]);

            if (i != -1) {
                HuAudFXPlay(1);
                msetup_CursorPlaceSet(i);
                HuPrcSleep(6);
                msetup_SelectNo = i;
            }
        }
        if (HuPadBtnDown[msetup_ControlPort] & A_BUTTON) {
            HuAudFXPlay(2);
            choice[j] = msetup_SelectNo;
            msetup_CoinNo[j] = choice[j];
            j++;
            if (j >= 4) {
                result = TRUE;
                break;
            }
            msetup_MesSet(msetup_Setup.character[j] + 0x696);
            msetup_MesWait();
        }
        if (HuPadBtnDown[msetup_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            if (j == 0) {
                result = FALSE;
                break;
            }
            j--;
            msetup_CoinNo[j] = -1;
            msetup_MesSet(msetup_Setup.character[j] + 0x696);
            msetup_MesWait();
        }
        HuPrcVSleep();
    }
    msetup_CursorOnF = 0;
    HuAudFXPlay(0xB1);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionSpeedSet(model, 2.0f);
    if (result) {
        for (frame = 0; frame < 15; frame++) {
            msetup_EspHookPosSet(model, title, "c_panel");
            for (j = 0; j < 6; j++) {
                msetup_CharacterSprPosSet(sprites[j], j);
            }
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, msetup_Motions[31]);
        Hu3DMotionSpeedSet(model, 1.5f);
        for (frame = 0; frame < 10; frame++) {
            HmfModelData[model].pos.z = pos.z - frame * 100;
            msetup_EspHookPosSet(model, title, "c_panel");
            for (j = 0; j < 6; j++) {
                msetup_CharacterSprPosSet(sprites[j], j);
            }
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            msetup_Setup.coins[i] = msetup_CoinNumberTbl[choice[i]];
        }
    } else {
        for (frame = 0; frame < 15; frame++) {
            msetup_EspHookPosSet(model, title, "c_panel");
            for (j = 0; j < 6; j++) {
                msetup_CharacterSprPosSet(sprites[j], j);
            }
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, msetup_Motions[32]);
        Hu3DMotionSpeedSet(model, 1.5f);
        for (frame = 0; frame < 11; frame++) {
            HmfModelData[model].pos.z = (1.0f - cosdf(frame * 9.0f)) * 600.0f + pos.z;
            msetup_EspHookPosSet(model, title, "c_panel");
            for (j = 0; j < 6; j++) {
                msetup_CharacterSprPosSet(sprites[j], j);
            }
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            msetup_Setup.coins[i] = 0;
        }
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    espKill(title);
    SprAnimKill(titleAnim);
    for (j = 0; j < 6; j++) {
        espKill(sprites[j]);
        SprAnimKill(anims[j]);
    }
    msetup_ModelPoseSet(msetup_ModelTbl, 30, model);
    return result;
}

// Shows the saved coaster game; FALSE if another one is wanted.
s32 msetup_SaveShow(void) {
    s16 icons[2];
    char text[3][8];
    Vec pos;
    s16 size[2];
    s16 model = msetup_Models[30];
    s16 titleAnim;
    s16 title;
    s16 result;
    s16 faceAnim;
    s16 face;
    s16 i;
    s16 j;
    s16 frame;
    s16 window;
    f32 dir;

    if (msetup_SequenceBackF == 0) {
        Hu3DMotionSet(model, msetup_Motions[31]);
    } else {
        Hu3DMotionSet(model, msetup_Motions[32]);
    }
    Hu3DMotionTimeSet(model, 30.0f);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelPosGet(model, &pos);
    titleAnim = espFileLoad(0x90084);
    title = InitEspriteSlot(titleAnim, 0, 1);
    espTPLvlSet(title, 0x100);
    espPosSet(title, -100, -100);
    for (i = 0; i < 4; i++) {
        HuPrcVSleep();
        window = HuWinCreate(msetup_SavePanelText[i].x, msetup_SavePanelText[i].y, msetup_SavePanelText[i].width,
                             msetup_SavePanelText[i].height, 0, WIN_CREATE_FREE);
        msetup_SaveWin[i] = window;
        HuWinAttrChange(window, WIN_ATTR_ALT_DIGITS, WIN_ATTR_ALT_DIGITS);
        HuWinPriSet(window, 5);
        HuWinBGTPLvlSet(window, 0);
        HuWinMesSpeedSet(window, 0);
        HuWinMesColSet(window, 1);
        HuWinMesPalFirstSet(window, 192, 192, 192);
    }
    HuPrcVSleep();
    faceAnim = espFileLoad(msetup_SaveFaceFile[msetup_CoasterSave.character[0]]);
    face = InitEspriteSlot(faceAnim, 0, 1);
    espTPLvlSet(face, 0x100);
    espPosSet(face, -100, 68);
    HuPrcVSleep();
    if (msetup_CoasterLoadF == 0) {
        sprintf(text[0], "%d=%d", msetup_CoasterSave.minigame, msetup_CoasterSave.stage);
    } else {
        sprintf(text[0], "%d", msetup_CoasterSave.minigame);
    }
    HuWinInsertMesSet(msetup_SaveWin[0], (u32)text[0], 0);
    HuWinInsertMesSizeSet((u32)text[0], 0);
    HuWinMesMaxSizeGet(1, size, msetup_SavePanelText[0].text);
    msetup_SavePanelText[0].x = (136 - size[0]) / 2;
    HuWinMesSet(msetup_SaveWin[0], (s32)msetup_SavePanelText[0].text, -1, -1);
    HuWinMesMaxSizeGet(1, size, msetup_SavePanelText[1].text + (2 - msetup_CoasterSave.difficulty));
    msetup_SavePanelText[1].x = (136 - size[0]) / 2;
    HuWinMesSet(msetup_SaveWin[1], (s32)(msetup_SavePanelText[1].text + (2 - msetup_CoasterSave.difficulty)), -1, -1);
    icons[0] = HuWinSprAdd(msetup_SaveWin[2], msetup_SaveIconFile[msetup_CoasterSave.character[0]], -9, 10, 0);
    sprintf(text[2], "%2d", msetup_CoasterSave.lives);
    HuWinInsertMesSet(msetup_SaveWin[2], (u32)text[2], 0);
    HuWinInsertMesSizeSet((u32)text[2], 0);
    HuWinMesMaxSizeGet(1, size, msetup_SavePanelText[2].text);
    msetup_SavePanelText[2].x = 80;
    HuWinMesSet(msetup_SaveWin[2], (s32)msetup_SavePanelText[2].text, -1, -1);
    icons[1] = HuWinSprAdd(msetup_SaveWin[3], 0xA0172, -9, 10, 0);
    HuSprAnmModeSet(HuWinData[msetup_SaveWin[3]].sprGrp, icons[1], HUSPR_ANM_STOP);
    sprintf(text[3], "%2d", msetup_CoasterSave.coins);
    HuWinInsertMesSizeSet((u32)text[3], 0);
    HuWinMesMaxSizeGet(1, size, msetup_SavePanelText[3].text);
    msetup_SavePanelText[3].x = 80;
    HuWinInsertMesSet(msetup_SaveWin[3], (u32)text[3], 0);
    HuWinMesSet(msetup_SaveWin[3], (s32)msetup_SavePanelText[3].text, -1, -1);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    HuAudFXPlay(0xAC);
    dir = msetup_SequenceBackF == 0 ? 1.0f : -1.0f;
    msetup_PlayerModelMove(msetup_CoasterSave.character[0], 50.0f, 0.0f, 70.0f);
    for (frame = 0; frame < 20; frame++) {
        if (frame == 10) {
            msetup_PlayerModelMove(msetup_CoasterSave.character[1], 0.0f, 0.0f, -70.0f);
        }
        HmfModelData[model].pos.z = (1.0f - sindf(frame * 4.5f)) * 1200.0f * dir + pos.z;
        if (frame == 15) {
            Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
        }
        msetup_EspHookPosSet(model, title, "c_panel");
        espPosSet(face, msetup_SignPos.x + 40.0f - 68.0f, msetup_SignPos.y + 70.0f - 3.0f);
        for (j = 0; j < 4; j++) {
            msetup_SaveWinFollow(msetup_SaveWin[j], j);
        }
        HuPrcVSleep();
    }
    while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
        msetup_EspHookPosSet(model, title, "c_panel");
        espPosSet(face, msetup_SignPos.x + 40.0f - 68.0f, msetup_SignPos.y + 70.0f - 3.0f);
        for (j = 0; j < 4; j++) {
            msetup_SaveWinFollow(msetup_SaveWin[j], j);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0xB1);
    Hu3DMotionSet(model, msetup_Motions[30]);
    while (Hu3DMotionTimeGet(model) < 30.0f) {
        msetup_EspHookPosSet(model, title, "c_panel");
        espPosSet(face, msetup_SignPos.x + 40.0f - 68.0f, msetup_SignPos.y + 70.0f - 3.0f);
        for (j = 0; j < 4; j++) {
            msetup_SaveWinFollow(msetup_SaveWin[j], j);
        }
        HuPrcVSleep();
    }
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    msetup_MesSet(0x590);
    result = msetup_MesWait();
    if (result == -1) {
        msetup_SequenceBackF = 1;
    } else {
        msetup_SequenceBackF = 0;
    }
    HuAudFXPlay(0xB1);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionSpeedSet(model, 2.0f);
    if (result == 0) {
        result = TRUE;
        for (frame = 0; frame < 15; frame++) {
            msetup_EspHookPosSet(model, title, "c_panel");
            espPosSet(face, msetup_SignPos.x + 40.0f - 68.0f, msetup_SignPos.y + 70.0f - 3.0f);
            for (j = 0; j < 4; j++) {
                msetup_SaveWinFollow(msetup_SaveWin[j], j);
            }
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, msetup_Motions[31]);
        Hu3DMotionSpeedSet(model, 1.5f);
        for (frame = 0; frame < 10; frame++) {
            HmfModelData[model].pos.z = pos.z - frame * 100;
            msetup_EspHookPosSet(model, title, "c_panel");
            espPosSet(face, msetup_SignPos.x + 40.0f - 68.0f, msetup_SignPos.y + 70.0f - 3.0f);
            for (j = 0; j < 4; j++) {
                msetup_SaveWinFollow(msetup_SaveWin[j], j);
            }
            HuPrcVSleep();
        }
    } else {
        result = FALSE;
        msetup_PlayerModelMove(msetup_CoasterSave.character[0], 0.0f, 0.0f, -600.0f);
        msetup_PlayerModelMove(msetup_CoasterSave.character[1], 0.0f, 0.0f, -600.0f);
        for (frame = 0; frame < 15; frame++) {
            msetup_EspHookPosSet(model, title, "c_panel");
            espPosSet(face, msetup_SignPos.x + 40.0f - 68.0f, msetup_SignPos.y + 70.0f - 3.0f);
            for (j = 0; j < 4; j++) {
                msetup_SaveWinFollow(msetup_SaveWin[j], j);
            }
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, msetup_Motions[32]);
        Hu3DMotionSpeedSet(model, 1.5f);
        for (frame = 0; frame < 11; frame++) {
            HmfModelData[model].pos.z = (1.0f - cosdf(frame * 9.0f)) * 600.0f + pos.z;
            msetup_EspHookPosSet(model, title, "c_panel");
            espPosSet(face, msetup_SignPos.x + 40.0f - 68.0f, msetup_SignPos.y + 70.0f - 3.0f);
            for (j = 0; j < 4; j++) {
                msetup_SaveWinFollow(msetup_SaveWin[j], j);
            }
            HuPrcVSleep();
        }
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    espKill(title);
    SprAnimKill(titleAnim);
    espKill(face);
    SprAnimKill(faceAnim);
    for (j = 0; j < 4; j++) {
        HuWinKill(msetup_SaveWin[j]);
    }
    msetup_ModelPoseSet(msetup_ModelTbl, 30, model);
    return result;
}

// Keeps a text window of the save panel on the sign.
void msetup_SaveWinFollow(s16 unused, s16 index) {
    HuWinPosSet(msetup_SaveWin[index], msetup_SavePanelText[index].x + msetup_SignPos.x - 68.0f, msetup_SavePanelText[index].y + msetup_SignPos.y - 3.0f);
}

// Writes the choices of the screen to the players and the game settings.
void msetup_SetupApply(void) {
    s16 levels[4] = { 0, 1, 2, 3 };
    s16 i;

    GwSystem.current_game_length = msetup_Setup.length;
    if (msetup_Setup.bonus != 0) {
        _SetFlag(FLAG_BONUS_STARS);
    } else {
        _ClearFlag(FLAG_BONUS_STARS);
    }
    for (i = 0; i < 4; i++) {
        if (i < msetup_Setup.playerCount) {
            gPlayers[i].cpu_difficulty2 = 1;
            gPlayers[i].flags = 0;
        } else {
            gPlayers[i].cpu_difficulty2 = levels[msetup_Setup.level[i]];
            gPlayers[i].flags = 1;
        }
        gPlayers[i].port = msetup_Setup.port[i];
        gPlayers[i].character = msetup_Setup.character[i];
        gPlayers[i].coins = msetup_Setup.coins[i];
    }
    D_800FD390_FDF90[3] = 1;
}

// No is the answer to the settings: the pipe shakes, all are thrown out and the screen starts again.
void msetup_ExitDrop(void) {
    s16 models[5];
    s16 start[5];
    Vec pos[5];
    Vec center;
    f32 height[5];
    f32 speedZ[5];
    f32 fall[5];
    s16 shake[4][2] = { { 5, 10 }, { -5, 2 }, { 8, -5 }, { -2, -1 } };
    s16 i;
    s16 frame;
    s16 j;
    s16 time;
    s16 shakeNo = 0;
    f32 rate;

    msetup_DropF = 1;
    if (msetup_ModeNo == -1) {
        HuPrcSleep(10);
    } else {
        msetup_ModeModelMove(0);
    }
    HuAudFXPlay(0xBB);
    center = Center;
    for (i = 0; i < 20; i++) {
        if ((i & 7) == 0) {
            for (j = 0; j < msetup_Setup.playerCount; j++) {
                RepeatVibrator(msetup_Setup.port[j], 5, 0, 5);
            }
        }
        rate = i * 0.1f;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        Center.y = shake[shakeNo & 3][0] * rate + center.y;
        Center.z = shake[shakeNo & 3][1] * rate + center.z;
        shakeNo++;
        HuPrcVSleep();
    }
    Center = center;
    for (i = 0; i < 5; i++) {
        if (i != 4) {
            models[i] = msetup_Models[msetup_Setup.character[i] * 2 + 12];
        } else {
            models[i] = msetup_Models[8];
        }
        Hu3DModelPosGet(models[i], &pos[i]);
        height[i] = rand8() + 200;
        speedZ[i] = rand8() / 40.0f + (i + 1) * 3;
        start[i] = (rand8() & 7) + 45;
        fall[i] = -5.0f;
    }
    for (frame = 0; frame < 90; frame++) {
        if ((frame & 15) == 0) {
            for (j = 0; j < msetup_Setup.playerCount; j++) {
                RepeatVibrator(msetup_Setup.port[j], 10, 0, 10);
            }
        }
        if (frame < 81) {
            CRot.z = frame * -1.125f;
        }
        msetup_BackgroundScroll -= 3.0f;
        if (frame < 50) {
            for (i = 0; i < 4; i++) {
                if (!(pos[i].z < -500.0f)) {
                    msetup_PlayerModelPosSet(msetup_Setup.character[i], pos[i].x, pos[i].y, pos[i].z + speedZ[i]);
                    Hu3DModelPosGet(models[i], &pos[i]);
                }
            }
        }
        HuAudSeqTempoSet((90 - frame) * 0.9111111f + 100.0f);
        for (i = 0; i < 4; i++) {
            if (!(pos[i].z < -500.0f) && frame >= start[i]) {
                time = frame - start[i];
                if (time == 10) {
                    HuAudFXVolSet(HuAudFXPlayPlayer(msetup_Setup.character[i] + 0x115, i), 0x7A);
                }
                msetup_PlayerModelPosSet(msetup_Setup.character[i], pos[i].x, pos[i].y + (1.0f - cosdf(time * 2.25f)) * height[i], pos[i].z - fall[i]);
                fall[i] += time * 0.9f;
            }
        }
        if (start[4] <= frame) {
            time = frame - start[4];
            if (time == 10 && GwSystem.current_board_index != 5) {
                HuAudFXVolSet(HuAudFXPlay(0x124), 0x7A);
            }
            Hu3DModelPosSet(models[4], pos[4].x, pos[4].y + (1.0f - cosdf(time * 2.25f)) * height[4], pos[4].z - fall[4]);
            fall[4] += time * 0.9f;
        }
        Center.y = shake[shakeNo & 3][0] + center.y;
        Center.z = shake[shakeNo & 3][1] + center.z;
        shakeNo++;
        if (frame == 87) {
            WipeColorSet(255, 255, 255);
            InitFadeOut(0, 10);
            HuAudSeqFadeOut(60);
            HuAudFXFadeOutAll(60);
        }
        HuPrcVSleep();
    }
    for (j = 0; j < msetup_Setup.playerCount; j++) {
        RepeatVibrator(msetup_Setup.port[j], 10, 0, 10);
    }
    msetup_ExitReadyF = 1;
    msetup_NextOvl = OVL_MINIGAME_SETUP;
    msetup_ExitMode = 1;
    msetup_NextEvent = omovlevtno;
    msetup_NextStat = 0x1000;
    msetup_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The camera moves to the exit and the picture fades out.
void msetup_ExitStart(void) {
    s16 played = FALSE;

    msetup_BackgroundScrollStart = msetup_BackgroundScroll;
    msetup_DropF = 1;
    msetup_StartF = 1;
    HuPrcSleep(10);
    msetup_CameraFar = 13000.0f;
    Hu3DCamSetPerspective(0, msetup_CameraFov, msetup_CameraNear, msetup_CameraFar);
    msetup_CameraMoveExec(1, 20, 1, msetup_ExitCameraCallback);
    while (TRUE) {
        if (HmfModelData[msetup_Models[6]].pos.z > -2000.0f && !played) {
            played = TRUE;
            HuAudFXPlay(0xBC);
        }
        if (HmfModelData[msetup_Models[6]].pos.z > -500.0f) {
            break;
        }
        HuPrcVSleep();
    }
    msetup_ExitMode = 0;
    if (omovlevtno == 0) {
        msetup_NextOvl = OVL_MODE_SELECT;
        msetup_NextEvent = 0;
    } else if (omovlevtno == 1) {
        msetup_NextOvl = OVL_MINIGAME_LAND;
        msetup_NextEvent = 0;
    }
    HuAudSeqFadeOut(60);
    msetup_ExitWipe();
}

// Slows the pipe down and moves it back during the last camera move.
void msetup_ExitCameraCallback(FrameWork *work) {
    msetup_BackgroundScroll = cosdf(180.0f / work->count * work->frame) * msetup_BackgroundScrollStart;
}

// Fades out white and ends the players' tasks.
void msetup_ExitWipe(void) {
    s16 i;

    msetup_ExitReadyF = 1;
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 10);
    for (i = 0; i < msetup_Setup.playerCount; i++) {
        RepeatVibrator(msetup_Setup.port[i], 2, 3, 10);
    }
    HuPrcSleep(10);
    for (i = 0; i < msetup_Setup.playerCount; i++) {
        RepeatVibrator(msetup_Setup.port[i], 2, 3, 10);
    }
    if (omovlevtno == 3 && msetup_CoasterLoadF == 0) {
        SLLoadCoasterBackup();
        coaster_BackupFlagSet(4);
    }
    msetup_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Last question, then the game starts.
void msetup_Finish(void) {
    if (msetup_BoardNo != 7) {
        if (omovlevtno == 0) {
            msetup_MesSet(0x73);
        } else if (omovlevtno == 1) {
            msetup_MesSet(0x369);
        } else if (omovlevtno == 3) {
            msetup_MesSet(0x594);
        } else if (msetup_ModeNo == 0) {
            msetup_MesSet(0x69C);
        } else if (msetup_ModeNo == 1) {
            msetup_MesSet(0x69D);
        } else if (msetup_ModeNo == 2) {
            msetup_MesSet(0x69E);
        }
        msetup_MesWait();
        HuPrcSleep(30);
    }
    msetup_BackgroundScrollStart = msetup_BackgroundScroll;
    msetup_DropF = 1;
    HuPrcSleep(10);
    while (TRUE) {
        if (HmfModelData[msetup_Models[5]].pos.z < 8000.0f) {
            break;
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0xAD);
    HuAudSeqFadeOut(120);
    msetup_CameraMoveExec(2, 30, 1, (void *)-1);
    HuPrcSleep(10);
    msetup_FinishF = 1;
    msetup_CameraMoveExec(3, 20, 2, (void *)-1);
    while (TRUE) {
        if (HmfModelData[msetup_Models[5]].pos.z < 500.0f) {
            break;
        }
        HuPrcVSleep();
    }
    msetup_SetupApply();
    msetup_ExitMode = 1;
    if (omovlevtno == 0) {
        msetup_NextOvl = OVL_BOARD_START;
        msetup_NextEvent = 0;
    } else if (omovlevtno == 1) {
        msetup_NextOvl = OVL_MINIGAME_PARK;
        msetup_NextEvent = 3;
    } else if (omovlevtno == 3) {
        msetup_NextOvl = OVL_COASTER_BOOT;
        msetup_NextEvent = 0;
    } else {
        switch (msetup_ModeNo) {
            case 0:
                msetup_NextOvl = OVL_BATTLE_MODE;
                msetup_NextEvent = 0;
                break;
            case 1:
                msetup_NextOvl = OVL_BOARD_START;
                msetup_NextEvent = 0;
                _SetFlag(FLAG_STADIUM);
                GwSystem.current_board_index = 6;
                break;
            case 2:
                msetup_NextOvl = OVL_BATTLE_MODE;
                msetup_NextEvent = 1;
                break;
        }
    }
    msetup_ExitWipe();
}

// Moves the parts of the pipe past, and brings its end when the screen is left.
void msetup_BackgroundProc(void) {
    f32 pos[8];
    s16 stopped;
    s16 model;
    s16 i;
    Vec *base;
    f32 dist;

    stopped = FALSE;
    pos[0] = -3000.0f;
    pos[1] = -1000.0f;
    pos[2] = 1000.0f;
    pos[3] = 3000.0f;
    pos[4] = 3000.0f;
    pos[5] = 0.0f;
    pos[6] = 0.0f;
    Hu3DModelAttrChange(msetup_Models[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(msetup_Models[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    msetup_BackgroundScroll = 120.0f;
    while (TRUE) {
        for (i = 0; i < 7; i++) {
            model = msetup_Models[i + 1];
            base = &msetup_ModelTbl[i + 1].pos;
            pos[i] -= msetup_BackgroundScroll;
            if (pos[i] < -3000.0f && !stopped) {
                pos[i] += 8000.0f;
            }
            if (pos[i] > 5000.0f && !stopped) {
                pos[i] -= 8000.0f;
            }
            Hu3DModelPosSet(model, base->x, base->y, pos[i]);
        }
        if (msetup_StartF != 0 && msetup_BackgroundScroll <= 0.0f && !stopped) {
            stopped = TRUE;
            msetup_BackgroundF = 1;
            pos[0] -= (s16)(pos[0] / 2000.0f) * 2000.0f;
            HmfModelData[msetup_Models[1]].pos.z = pos[0];
            if (pos[0] <= 0.0f) {
                pos[3] = pos[0] + 2000.0f;
                HmfModelData[msetup_Models[4]].pos.z = pos[3];
            } else {
                Hu3DModelAttrChange(msetup_Models[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            pos[1] = pos[0] - 2000.0f;
            HmfModelData[msetup_Models[2]].pos.z = pos[1];
            pos[2] = pos[1] - 2000.0f;
            HmfModelData[msetup_Models[3]].pos.z = pos[2];
            pos[5] = pos[2] - 2000.0f;
            HmfModelData[msetup_Models[6]].pos.z = pos[5];
            Hu3DModelAttrChange(msetup_Models[6], HU3D_ATTR_DISPOFF, 0);
        }
        if (msetup_FinishF != 0 && !stopped) {
            stopped = TRUE;
            pos[0] -= (s16)(pos[0] / 2000.0f) * 2000.0f;
            HmfModelData[msetup_Models[1]].pos.z = pos[0];
            if (pos[0] >= 0.0f) {
                pos[3] = pos[0] - 2000.0f;
                HmfModelData[msetup_Models[4]].pos.z = pos[3];
            } else {
                Hu3DModelAttrChange(msetup_Models[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            pos[1] = pos[0] + 2000.0f;
            HmfModelData[msetup_Models[2]].pos.z = pos[1];
            pos[2] = pos[1] + 2000.0f;
            HmfModelData[msetup_Models[3]].pos.z = pos[2];
            pos[4] = pos[2] + 2000.0f;
            HmfModelData[msetup_Models[5]].pos.z = pos[4];
            Hu3DModelAttrChange(msetup_Models[5], HU3D_ATTR_DISPOFF, 0);
        }
        for (i = 0; i < 1; i++) {
            model = msetup_Models[i + 8];
            dist = pos[0] + 3000.0f + 500.0f;
            dist = 1000.0f - (dist - (s16)(dist / 1000.0f) * 1000 + HmfModelData[model].pos.z);
            if (dist > 500.0f) {
                dist = 1000.0f - dist;
            }
            dist = ABS(dist);
            if (i == 1) {
                dist = 500.0f - dist;
            }
            dist = (dist - 200.0f) / 300.0f;
            if (dist > 1.0f) {
                dist = 1.0f;
            }
            if (dist < 0.0f) {
                dist = 0.0f;
            }
            Hu3DModelLightColorSet(model, dist * 255.0f, dist * 255.0f, dist * 192.0f);
        }
        HuPrcVSleep();
    }
}

// The guide greets the players.
void msetup_GuideOpening(void) {
    s16 model;
    s16 i;
    f32 x;
    f32 y;
    f32 startZ;
    f32 z;
    f32 base;
    f32 bounce;
    HmfNodeData *head;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    char unused[152];

    model = msetup_Models[8];
    Hu3DMatColScale = 0.1f;
    Hu3DAmbColScale = 0.3f;
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    Hu3DModelLightCreate(model, 1);
    Hu3DModelLightColorSet(model, 255, 255, 192);
    Hu3DModelLightDirSet(model, 0.0f, 100.0f, 0.0f);
    Hu3DMotionSet(model, msetup_Motions[11]);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DAmbColScale = 1.0f;
    Hu3DMatColScale = 1.0f;
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    x = HmfModelData[model].pos.x;
    y = HmfModelData[model].pos.y;
    startZ = HmfModelData[model].pos.z;
    if (GwSystem.current_board_index != 5) {
        base = 1.0f;
        if (GwSystem.current_board_index == 2 || GwSystem.current_board_index == 3) {
            bounce = 0.0f;
        } else {
            bounce = 1.0f;
        }
    } else {
        base = 1.0f;
        bounce = 0.5f;
    }
    Hu3DMotionSpeedSet(model, base + bounce * 3.0f);
    HuAudFXPlay((GwSystem.current_board_index != 5) ? 0x123 : 0xC4);
    for (i = 0; i < 41; i++) {
        z = startZ - (1.0f - sindf(i * 2.25f)) * 1000.0f;
        Hu3DModelPosSet(model, x, y, z);
        HuPrcVSleep();
    }
    if (GwSystem.current_board_index != 5) {
        Hu3DMotionTrackOff(model, Hu3DModelMotionGet(model), "c100_1-atama", 0x4C, 0x45);
        Hu3DMotionTrackOff(model, Hu3DModelMotionGet(model), "c100_1-atama", 0x4C, 0x46);
        head = Hu3DModelObjGroupGet(model, "c100_1-atama");
    } else {
        Hu3DMotionTrackOff(model, Hu3DModelMotionGet(model), "c162_000-atama", 0x4C, 0x45);
        Hu3DMotionTrackOff(model, Hu3DModelMotionGet(model), "c162_000-atama", 0x4C, 0x46);
        head = Hu3DModelObjGroupGet(model, "c162_000-atama");
    }
    head->baseRot.y = 80.0f;
    head->baseRot.x = -10.0f;
    Hu3DMotionSpeedSet(model, base + bounce);
    if ((rand8() & 7) == 0 && bounce != 0.0f) {
        for (i = 0; i < 21; i++) {
            z -= 10.0f;
            Hu3DModelPosSet(model, x, y, z);
            HuPrcVSleep();
        }
        head->baseRot.y = 0.0f;
        head->baseRot.x = 0.0f;
        z = startZ - z;
        Hu3DMotionSpeedSet(model, base + bounce);
        HuPrcSleep(10);
        for (i = 0; i < 21; i++) {
            f32 newZ = startZ - z / 20.0f * (20.0f - i);

            Hu3DModelPosSet(model, x, y, newZ);
            HuPrcVSleep();
        }
        Hu3DMotionSpeedSet(model, base);
        head->baseRot.y = 90.0f;
        head->baseRot.x = -10.0f;
    }
    omAddPrcObj(msetup_WinCreate, 0x3F00, 0x800, 0);
    HuPrcVSleep();
    while (TRUE) {
        if (msetup_DropF != 0) {
            if (GwSystem.current_board_index != 5) {
                Hu3DMotionTrackOn(model, msetup_Motions[11], "c100_1-atama", 0x4C, 0x45);
                Hu3DMotionTrackOn(model, msetup_Motions[11], "c100_1-atama", 0x4C, 0x46);
            } else {
                Hu3DMotionTrackOn(model, msetup_Motions[11], "c162_000-atama", 0x4C, 0x45);
                Hu3DMotionTrackOn(model, msetup_Motions[11], "c162_000-atama", 0x4C, 0x46);
            }
            HuPrcSleep(10);
            if (msetup_StartF != 0) {
                Hu3DMotionSpeedSet(model, base + bounce);
                x = HmfModelData[model].pos.x;
                for (i = 0; i < 11; i++) {
                    Hu3DModelRotSet(model, 0.0f, i * -18.0f, -cosdf(i * 9.0f) * 10.0f);
                    HmfModelData[model].pos.x = x / 20.0f * (10 - i);
                    HuPrcVSleep();
                }
                z = HmfModelData[model].pos.z;
                for (i = 0; i < 21; i++) {
                    HmfModelData[model].pos.z = cosdf(i * 4.5f) * z;
                    HuPrcVSleep();
                }
            }
            break;
        }
        HuPrcVSleep();
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Creates the window for messages.
void msetup_WinCreate(void) {
    s16 window;

    msetup_MesWin = window = HuWinStyledCreate(64, 204, 2);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinPadMaskSet(window, 1 << msetup_ControlPort);
    HuWinStyledTPLvlSet(window, 0xC0);
    HuWinStyledOpen(window, 1);
    msetup_MesWinF = 1;
    while (TRUE) {
        if (msetup_DropF != 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuWinStyledClose(window, 1);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows a message, on board 5 the other version.
void msetup_MesSet(s32 mess) {
    if (mess >= 0 && GwSystem.current_board_index == 5 && omovlevtno == 0) {
        mess += 0x22;
    }
    HuWinMesSet(msetup_MesWin, mess, -1, -1);
}

// Waits until the message was read; the cursor starts on the first choice.
s32 msetup_MesWait(void) {
    while (HuWinStatGet(msetup_MesWin) != 0) {
        HuPrcVSleep();
    }
    if (HuWinData[msetup_MesWin].choiceNum != 0) {
        return HuWinChoiceWait(msetup_MesWin, 0, 0);
    }
    return 0;
}

// The same, with the cursor on the second choice.
s32 msetup_MesWaitChoice1(void) {
    while (HuWinStatGet(msetup_MesWin) != 0) {
        HuPrcVSleep();
    }
    if (HuWinData[msetup_MesWin].choiceNum != 0) {
        return HuWinChoiceWait(msetup_MesWin, 1, 0);
    }
    return 0;
}

// Sets a text to insert into the message.
void msetup_MesInsert(u32 mess, s32 index) {
    HuWinInsertMesSet(msetup_MesWin, mess, 0);
}

// Clears the window.
void msetup_MesClear(void) {
    HuWinMesClear(msetup_MesWin);
}

// Places an esprite on a part of a model.
void msetup_EspHookPosSet(s16 model, s16 sprite, char *node) {
    f32 mtx[4][4];

    Hu3DMotionObjMtxGet(model, Hu3DMotionTimeGet(model), node, mtx);
    msetup_HookScreenPosGet(model, &msetup_SignPos, mtx);
    espPosSet(sprite, msetup_SignPos.x, msetup_SignPos.y);
}

// Adds a place for the cursor from an esprite.
void msetup_PlaceSprSet(s16 index, s16 sprite, s16 x, s16 y) {
    msetup_CursorPlaceBuf[index][0] = espData[sprite].x + x;
    msetup_CursorPlaceBuf[index][1] = espData[sprite].y + y;
}

// Adds a place for the cursor.
void msetup_PlacePosSet(s16 index, Vec2f *pos, s16 x, s16 y) {
    msetup_CursorPlaceBuf[index][0] = x + pos->x;
    msetup_CursorPlaceBuf[index][1] = y + pos->y;
}

// Next place in the direction of the stick.
s16 msetup_PlaceNextGet(s16 from, s16 count, s16 stickX, s16 stickY) {
    Vec2f dirs[16];
    f32 dists[16];
    f32 dx;
    f32 dy;
    f32 dirX;
    f32 dirY;
    f32 len;
    s16 i;
    s16 best;

    for (i = 0; i < count; i++) {
        if (i == from || msetup_CharacterUseF[i] != -1) {
            dists[i] = -1.0f;
        } else {
            dx = msetup_CursorPlaceBuf[from][0] - msetup_CursorPlaceBuf[i][0];
            dy = msetup_CursorPlaceBuf[from][1] - msetup_CursorPlaceBuf[i][1];
            dists[i] = kmc_sqrtf(dx * dx + dy * dy);
            len = dists[i];
            dirs[i].x = dx / len;
            dirs[i].y = dy / len;
        }
    }
    len = kmc_sqrtf(stickX * stickX + stickY * stickY);
    dirX = stickX / len;
    dirY = stickY / len;
    for (i = 0; i < count; i++) {
        if (!(dists[i] < 0.0f)) {
            dx = dirX - dirs[i].x;
            dy = dirY - dirs[i].y;
            if (kmc_sqrtf(dx * dx + dy * dy) > 0.5f) {
                dists[i] = -1.0f;
            }
        }
    }
    len = 100000.0f;
    best = -1;
    for (i = 0; i < count; i++) {
        if (!(dists[i] < 0.0f) && dists[i] < len) {
            len = dists[i];
            best = i;
        }
    }
    return best;
}

// Fades out when the scene ends.
void msetup_ExitCheck(omObjData *obj) {
    if (msetup_ExitF != 0 || omSysExitReq != 0) {
        if (msetup_ExitReadyF == 0) {
            InitFadeOut(0, 8);
        }
        obj->func = msetup_ExitWait;
    }
}

// Leaves the overlay or starts the chosen one.
void msetup_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        if (msetup_HeapWork != 0) {
            Hu3DMotionBakeKill(msetup_HeapWork);
        }
        espKill(msetup_CursorSpr);
        HuWinAllKill();
        if (msetup_ExitMode == 0) {
            omOvlReturnEx(1);
        } else if (msetup_ExitMode == 1) {
            omOvlGotoEx(msetup_NextOvl, msetup_NextEvent, msetup_NextStat | OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
        } else {
            omOvlCallEx(msetup_NextOvl, msetup_NextEvent, msetup_NextStat | OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
        }
    }
}

// Puts the camera to a stored view.
void msetup_CameraSet(s16 index) {
    msetup_CameraRot = CRot = msetup_ViewWork[index].rot;
    Center = msetup_ViewWork[index].center;
    CZoom = msetup_ViewWork[index].zoom;
}

// Moves the camera to a stored view.
void msetup_CameraMoveExec(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work)) {
    void (*func)(FrameWork *) = callback;
    Vec rotDiff;
    Vec centerDiff;
    Vec rot;
    Vec center;
    FrameWork work;
    f32 zoomDiff;
    f32 zoom;
    f32 diff;
    f32 rate;
    s16 i;

    diff = msetup_ViewWork[index].rot.x - CRot.x;
    if (ABS(diff) > 180.0f) {
        if (msetup_ViewWork[index].rot.x < CRot.x) {
            rotDiff.x = diff + 360.0f;
        } else {
            rotDiff.x = diff - 360.0f;
        }
    } else {
        rotDiff.x = diff;
    }
    diff = msetup_ViewWork[index].rot.y - CRot.y;
    if (ABS(diff) > 180.0f) {
        if (msetup_ViewWork[index].rot.y < CRot.y) {
            rotDiff.y = diff + 360.0f;
        } else {
            rotDiff.y = diff - 360.0f;
        }
    } else {
        rotDiff.y = diff;
    }
    diff = msetup_ViewWork[index].rot.z - CRot.z;
    if (ABS(diff) > 180.0f) {
        if (msetup_ViewWork[index].rot.z < CRot.z) {
            rotDiff.z = diff + 360.0f;
        } else {
            rotDiff.z = diff - 360.0f;
        }
    } else {
        rotDiff.z = diff;
    }
    centerDiff.x = msetup_ViewWork[index].center.x - Center.x;
    centerDiff.y = msetup_ViewWork[index].center.y - Center.y;
    centerDiff.z = msetup_ViewWork[index].center.z - Center.z;
    zoomDiff = msetup_ViewWork[index].zoom - CZoom;
    center = Center;
    rot = CRot;
    zoom = CZoom;
    work.count = count;
    if (mode == 1 || mode == 2) {
        for (i = 0; i < count; i++) {
            if (mode != 2) {
                rate = sindf(i * 90.0f / count);
            } else if (i <= count / 2) {
                rate = (1.0f - cosdf(i * 180.0f / count)) * 0.5f;
            } else {
                rate = -cosdf(i * 180.0f / count) * 0.5f + 0.5f;
            }
            msetup_CameraRot.x = CRot.x = rate * rotDiff.x + rot.x;
            msetup_CameraRot.y = CRot.y = rate * rotDiff.y + rot.y;
            msetup_CameraRot.z = CRot.z = rate * rotDiff.z + rot.z;
            Center.x = rate * centerDiff.x + center.x;
            Center.y = rate * centerDiff.y + center.y;
            Center.z = rate * centerDiff.z + center.z;
            CZoom = rate * zoomDiff + zoom;
            if (callback != (void *)-1) {
                work.frame = i;
                func(&work);
            }
            HuPrcVSleep();
        }
    } else {
        for (i = 0; i <= count; i++) {
            rate = 1.0f / count * i;
            msetup_CameraRot.x = CRot.x = rate * rotDiff.x + rot.x;
            msetup_CameraRot.y = CRot.y = rate * rotDiff.y + rot.y;
            msetup_CameraRot.z = CRot.z = rate * rotDiff.z + rot.z;
            Center.x = rate * centerDiff.x + center.x;
            Center.y = rate * centerDiff.y + center.y;
            Center.z = rate * centerDiff.z + center.z;
            CZoom = rate * zoomDiff + zoom;
            if (callback != (void *)-1) {
                work.frame = i;
                func(&work);
            }
            HuPrcVSleep();
        }
    }
    msetup_CameraSet(index);
}

// Moves the hand cursor to its place.
void msetup_CursorProc(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    msetup_CursorOnF = 0;
    msetup_CursorSpr = InitEspriteSlot(espFileLoad(0x900F8), 0, 1);
    espPriSet(msetup_CursorSpr, 1);
    espPosSet(msetup_CursorSpr, 160, 120);
    espDispOff(msetup_CursorSpr);
    msetup_CursorX = 160;
    msetup_CursorY = 120;
    msetup_CursorSpeed = 10;
    omAddPrcObj(msetup_CursorFadeProc, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (msetup_CursorOnF != 0) {
            if (prev != msetup_CursorPlaceNo && msetup_CursorPlaceNo != -1) {
                x0 = msetup_CursorX;
                y0 = msetup_CursorY;
                dx = msetup_CursorPlaces[msetup_CursorPlaceNo][0] - msetup_CursorX;
                dy = msetup_CursorPlaces[msetup_CursorPlaceNo][1] - msetup_CursorY;
                for (i = 1; i <= msetup_CursorSpeed; i++) {
                    s = sindf(90.0f / msetup_CursorSpeed * i);
                    msetup_CursorX = (s16)(x0 + dx * s);
                    msetup_CursorY = (s16)(y0 + dy * s);
                    espPosSet(msetup_CursorSpr, msetup_CursorX, msetup_CursorY);
                    HuPrcVSleep();
                }
                prev = msetup_CursorPlaceNo;
            }
        } else {
            prev = msetup_CursorPlaceNo;
        }
        espPosSet(msetup_CursorSpr, msetup_CursorX, msetup_CursorY);
    }
}

// Shows and hides the hand cursor.
void msetup_CursorFadeProc(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == msetup_CursorOnF) {
            continue;
        }
        if (msetup_CursorOnF != 0) {
            espDispOn(msetup_CursorSpr);
            for (i = 0; i < 5; i++) {
                espTPLvlSet(msetup_CursorSpr, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                espTPLvlSet(msetup_CursorSpr, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(msetup_CursorSpr);
        }
        prev = msetup_CursorOnF;
    }
}

// Puts the cursor to a place.
void msetup_CursorJump(s16 index) {
    msetup_CursorX = msetup_CursorPlaces[index][0];
    msetup_CursorY = msetup_CursorPlaces[index][1];
    msetup_CursorPlaceNo = index;
}

// Sets the list of places for the cursor.
void msetup_CursorTableSet(u16 (*points)[2]) {
    msetup_CursorPlaces = points;
}

// Frames for a move of the cursor.
void msetup_CursorSpeedSet(s16 time) {
    msetup_CursorSpeed = time;
}

// Chooses the place of the cursor.
void msetup_CursorPlaceSet(s16 point) {
    msetup_CursorPlaceNo = point;
}

// Moves the camera with controller 2.
void msetup_DebugCameraControl(omObjData *obj) {
    f32 spd;
    f32 rx;
    f32 ry;
    f32 len;
    f32 s;

    if (HuPadBtn[1] & L_TRIG) {
        // original bug: this looks at Z of controller 1
        CZoom = (HuPadBtn[0] & Z_TRIG) ? CZoom + 30.0f : CZoom + 10.0f;
    }
    if ((HuPadBtn[1] & R_TRIG) && CZoom - 10.0f != 0.0f) {
        CZoom = (HuPadBtn[1] & Z_TRIG) ? CZoom - 30.0f : CZoom - 10.0f;
    }
    rx = msetup_CameraRot.x;
    ry = msetup_CameraRot.y;
    spd = (HuPadBtn[1] & Z_TRIG) ? 5.0f : 2.0f;
    ry += (-HuPadStkX[1] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    msetup_CameraRot.y = ry;
    rx += (HuPadStkY[1] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    msetup_CameraRot.x = rx;
    CRot.x = (s16)msetup_CameraRot.x;
    CRot.y = (s16)msetup_CameraRot.y;
    spd = (HuPadBtn[1] & Z_TRIG) ? 10.0f : 2.0f;
    if (HuPadBtn[1] & U_JPAD) {
        Center.x += sindf(ry) * sindf(rx) * -spd;
        Center.y += cosdf(rx) * -spd;
        Center.z += cosdf(ry) * sindf(rx) * -spd;
    } else if (HuPadBtn[1] & D_JPAD) {
        Center.x += sindf(ry) * sindf(rx) * spd;
        Center.y += cosdf(rx) * spd;
        Center.z += cosdf(ry) * sindf(rx) * spd;
    } else if (HuPadBtn[1] & L_JPAD) {
        rx = gCameraList->pos.z - Center.z;
        s = -(gCameraList->pos.x - Center.x);
        len = 1.0f / kmc_sqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    } else if (HuPadBtn[1] & R_JPAD) {
        rx = -(gCameraList->pos.z - Center.z);
        s = gCameraList->pos.x - Center.x;
        len = 1.0f / kmc_sqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    }
    if (HuPadBtn[1] & L_CBUTTONS) {
        msetup_CameraFov += 1.0f;
    }
    if (HuPadBtn[1] & R_CBUTTONS) {
        msetup_CameraFov -= 1.0f;
    }
    Hu3DCamSetPerspective(0, msetup_CameraFov, msetup_CameraNear, msetup_CameraFar);
    if (HuPadBtnDown[1] & B_BUTTON) {
        osSyncPrintf("CRot   (%f,%f,%f)\n", CRot.x, CRot.y, CRot.z);
        osSyncPrintf("Center (%f,%f,%f)\n", Center.x, Center.y, Center.z);
        osSyncPrintf("CZoom  %f CFovy %f\n", CZoom, msetup_CameraFov);
    }
}

// Sets the camera each frame.
void msetup_CameraProc(void) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    while (TRUE) {
        if (msetup_CameraFixF == 0) {
            rx = CRot.x;
            ry = CRot.y;
            rz = CRot.z;
            pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
            pos.y = -sindf(rx) * CZoom + Center.y;
            pos.z = cosdf(ry) * cosdf(rx) * CZoom + Center.z;
            at.x = Center.x;
            at.y = Center.y;
            at.z = Center.z;
            ux = sindf(ry) * sindf(rx);
            uy = cosdf(rx);
            uz = cosdf(ry) * sindf(rx);
            dx = at.x - pos.x;
            dy = at.y - pos.y;
            dz = at.z - pos.z;
            len = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            dx /= len;
            dy /= len;
            dz /= len;
            up.x = MS_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MS_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MS_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = msetup_CameraPos;
            at = msetup_CameraAt;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
        }
        omOutViewDataSingle.x = pos.x;
        omOutViewDataSingle.z = pos.z;
        omOutViewDataSingle.rot = CRot.y;
        omOutViewDataSingle.fov = gCameraList->fov;
        omOutViewDataSingle.len = omOutViewDist;
        omOutViewDataSingle.dist = omOutViewBack;
        Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}

// Loads a list of models.
void msetup_ModelListCreate(ModelPose *poses) {
    ModelPose *pose = poses;
    s16 model;
    s16 i;

    for (i = 0; pose->file != -1; pose++, i++) {
        model = ModelRead3(pose->file, pose->attr | 0x288);
        msetup_Models[i] = model;
        msetup_ModelPoseSet(poses, i, model);
        msetup_Motions[i] = Hu3DModelMotionGet(model);
        if (msetup_Motions[i] != -1) {
            Hu3DMotionAttrChange(model, -1, pose->motAttr);
        }
    }
}

// Places a model of the list.
void msetup_ModelPoseSet(ModelPose *poses, s16 index, s16 model) {
    ModelPose *pose = &poses[index];
    f32 x;
    f32 z;

    switch (pose->scene) {
        case 1:
            Hu3DModelPosSet(model, pose->pos.x * 5.0f, pose->pos.y * 5.0f, pose->pos.z * 5.0f);
            Hu3DModelRotSet(model, pose->rot.x, pose->rot.y, pose->rot.z);
            break;
        case 3:
            x = cosdf(-119.289f) * pose->pos.x + sindf(-119.289f) * pose->pos.z;
            z = pose->pos.x * -sindf(-119.289f) + cosdf(-119.289f) * pose->pos.z;
            Hu3DModelPosSet(model, (-sindf(-119.289f) * 136.8f + 259.0f) * 5.0f + x * 5.0f, pose->pos.y * 5.0f, (-cosdf(-119.289f) * 136.8f + 147.0f) * 5.0f + z * 5.0f);
            Hu3DModelRotSet(model, pose->rot.x, pose->rot.y + -119.289f, pose->rot.z);
            break;
        case 2:
            x = cosdf(119.289f) * pose->pos.x + sindf(119.289f) * pose->pos.z;
            z = pose->pos.x * -sindf(119.289f) + cosdf(119.289f) * pose->pos.z;
            Hu3DModelPosSet(model, (-sindf(119.289f) * 136.8f - 259.0f) * 5.0f + x * 5.0f, pose->pos.y * 5.0f, (-cosdf(119.289f) * 136.8f + 150.0f) * 5.0f + z * 5.0f);
            Hu3DModelRotSet(model, pose->rot.x, pose->rot.y + 119.289f, pose->rot.z);
            break;
    }
}

// Position of a node in the world.
void msetup_HookPosGet(s16 mdl, Vec *out, f32 (*hook)[4]) {
    f32 mtx[4][4];
    f32 res[4][4];
    HmfModel *m;

    m = &HmfModelData[mdl];
    HuMtxTransF(mtx, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(mtx, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(mtx, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

// Position of a node on the screen.
void msetup_HookScreenPosGet(s16 model, Vec2f *out, f32 (*mtx)[4]) {
    Vec pos;

    msetup_HookPosGet(model, &pos, mtx);
    Hu3DCam3DToScreen(0, &pos, out);
}

// Counts the minigames of each type that are known and those that were bought.
void msetup_GamesCount(void) {
    s16 i;
    s16 type;

    for (i = 0; i < 9; i++) {
        msetup_TypeToBuyCount[i] = msetup_TypeTotal[i] = msetup_TypeBoughtCount[i] = 0;
    }
    msetup_GameToBuyCount = msetup_GameBoughtCount = 0;
    for (i = 0; i < 72; i++) {
        type = mgInfoTbl[i].type;
        if (GWMgUnlockCheck(i) != 0) {
            if (GWMgPlayedCheck(i) != 0) {
                msetup_TypeBoughtList[type][msetup_TypeBoughtCount[type]] = i;
                msetup_TypeBoughtCount[type]++;
                msetup_GameBoughtCount++;
            } else {
                msetup_TypeToBuyList[type][msetup_TypeToBuyCount[type]] = i;
                msetup_TypeToBuyCount[type]++;
                msetup_GameToBuyCount++;
            }
        }
        msetup_TypeTotal[type]++;
    }
}
