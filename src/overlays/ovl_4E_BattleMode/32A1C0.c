/*
 * Battle Mode and Duel Mode of the Mini-Game Stadium: the choice of the number of wins and of the type of minigame,
 * the start of the minigames and the score between them.
 *
 * The bits of the event number tell what to do: 1 Duel Mode (two players) instead of Battle Mode (four), 4 return from
 * a minigame. battleMode_Main goes through the choices: match (number of wins), type of minigame, teams, start; after
 * a minigame battleMode_ResultShow gives out the stars. battleMode_BattleF is 0 in the Duel Mode.
 * The choice of the minigame, the camera and the cursor are in 331200.c.
 *
 * Mario Party 3 has no such screen.
 */
#include "common.h"
#include "rom.h"
#include "types.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/mgno.h"

typedef struct MatchScore {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 wins[4];
} MatchScore;

// win stars dropping onto the score board
typedef struct StarDrop {
    /* 0x00 */ s8 players[4][4];
    /* 0x10 */ s16 sprite[4];
    /* 0x18 */ s16 alpha[4];
    /* 0x20 */ f32 scale[4];
} StarDrop;

extern s16 battleMode_MesWin; // window of the messages
extern s16 battleMode_MesWinReadyF; // can the window be used
extern s16 battleMode_ArrowLeftX; // x of the left arrow
extern s16 battleMode_ArrowRightX; // x of the right arrow
extern s16 battleMode_ArrowLeftY; // y of the left arrow
extern s16 battleMode_ArrowRightY; // y of the right arrow
extern s8 battleMode_ArrowsMoveF; // the arrows have got a new place
extern s16 battleMode_CursorSpr; // the cursor
extern s16 battleMode_ExitMode; // how the screen ends: 0 returns, 1 goes to the next overlay, 2 calls it
extern s16 battleMode_NextOvl; // overlay that comes next
extern s16 battleMode_EntryMode; // how the screen was entered
extern s16 battleMode_CursorPlaceBuf[][2]; // places of the cursor
extern s8 battleMode_CursorLockF[]; // places the cursor can't go to; -1 is free
extern Vec battleMode_NodePos; // place of a part of a model on the screen
extern s16 battleModeType;
extern s32 mbKettouWinner; // winner of the last duel, or -1
extern MatchScore pauseInfoIconSpr1; // in Battle Mode the wins of each player are here
extern s16 battleModeWinGoalNo; // which number of wins was chosen as the goal
extern u8 battleModeMusicF; // the music of the duel room is playing
extern s16 battleMode_SelectNo; // entry that was chosen
extern s16 battleMode_BattleF; // 1 in the Battle Mode, 0 in the Duel Mode
extern u16 battleMode_TitleAnim; // picture of the title
extern s16 battleMode_TitleSpr; // the title
extern s16 battleMode_WinSignAnim[]; // pictures of the numbers of wins
extern s16 battleMode_WinSignSpr[]; // signs of the numbers of wins
extern s16 battleMode_TypeSignAnim[]; // pictures of the types of minigame
extern s16 battleMode_TypeSignSpr[]; // signs of the types of minigame
extern s16 battleMode_CursorDispF; // is the hand cursor shown
extern s16 battleMode_TypeTbl[]; // types of minigame in the order of the signs
extern f32 battleMode_PipeY; // y of the pipe
extern f32 battleMode_PipeZ; // z of the pipe
extern Vec battleMode_GuideJumpPos; // where the guide lands
extern s16 battleMode_IconOfsOne[]; // places of the signs for one against three
extern s16 battleMode_IconOfsTeam[]; // places of the signs for two against two
extern s8 battleMode_OrderOneTbl[][4]; // orders for one against three
extern s8 battleMode_OrderTeamTbl[][4]; // orders for two against two
extern s8 battleMode_PlaceOneTbl[][4]; // places for one against three
extern s8 battleMode_PlaceTeamTbl[][4]; // places for two against two
extern s32 battleMode_WinMesTbl2[]; // messages for the names of two winners
extern s32 battleMode_WinMesTbl3[]; // messages for the names of three winners
extern s32 battleMode_FaceFile[]; // faces of the characters
extern u8 battleMode_ScoreRowY[]; // distance of the rows, by type
extern s32 *battleMode_ScoreFile[]; // pictures of the score, by type
extern s16 battleMode_ScoreY[]; // y of the score, by type
extern s16 battleMode_ScoreX[]; // x of the score, by the wins that are needed
extern char battleMode_WinMatchText[]; // "...=WIN MATCH"
extern Vec battleMode_PlayerJumpPos[]; // where the players land
extern s16 battleMode_PlayerSignAnim[]; // pictures for the players
extern s16 battleMode_PlayerSignSpr[]; // signs for the players
extern s16 battleMode_FaceAnim[]; // faces of the score
extern s16 battleMode_FaceSpr[]; // faces of the score
extern s16 battleMode_ScoreBackAnim; // background of the score
extern s16 battleMode_ScoreBackSpr; // background of the score
extern s16 battleMode_ScoreFrameAnim[]; // frames of the score
extern s16 battleMode_ScoreFrameSpr[]; // frames of the score
extern s16 battleMode_StarAnim; // star of the score
extern s16 battleMode_StarSpr[]; // stars of the score
extern GAMEMES battleMode_WinMatchMes; // text with the goal
extern s16 battleMode_WinMatchGroup[]; // sprites of that text
extern s16 battleMode_WinMatchLine; // line of that text
extern s16 battleMode_NewStarNo; // star that drops next
extern s16 battleMode_PlayerNum; // players of the match
extern u8 battleMode_PlayerMoveMask; // which players still walk
extern u8 battleMode_PlayerMoveTime; // frames of their walk
extern Vec battleMode_PlayerGoal[]; // where the players walk to
extern u8 battleMode_PlayerWalkF[]; // does a player walk
extern s16 battleMode_WinCloseF; // the window has to close; never set in the game
extern Vec battleMode_CameraPos; // position of the camera
extern Vec battleMode_CameraAt; // what the camera looks at
extern Vec battleMode_CameraUp; // where up is
extern Vec battleMode_CameraViewport; // part of the screen
extern f32 battleMode_CameraFov; // field of view
extern f32 battleMode_CameraFar; // farthest distance that is drawn
extern f32 battleMode_CameraNear; // nearest distance that is drawn
extern u8 battleMode_WinGoalTbl[]; // how many wins are needed
extern u16 battleMode_ExitF; // the screen ends
extern s16 battleMode_WipeNo; // wipe at the end of the screen
extern char *battleMode_CharNameTbl[]; // names of the characters
extern s32 battleMode_WinSignFile[]; // pictures of the numbers of wins
extern s32 battleMode_TypeSignFile[]; // pictures of the types of minigame
extern s32 battleMode_PlayerSignFile[]; // pictures for the players
extern Vec battleMode_PlayerPosAll[]; // places of the players in a row
extern Vec battleMode_PlayerPosDuel[]; // places for a duel
extern Vec battleMode_PlayerPosOne[]; // places for one against three
extern Vec battleMode_PlayerPosTeam[]; // places for two against two
extern omObjData *battleMode_SpotlightObj; // the spotlights
extern s8 battleMode_ArrowsDispF; // are the arrows and the title shown
extern s16 battleModeLotF; // the minigame is drawn by lot
extern s16 battleModeNextF; // 0 in the first round
extern s16 battleMode_WinnerNo; // winner of the match, or 0
extern u8 battleMode_ViewTbl[]; // places of the camera
extern s32 battleMode_ModelTbl[]; // models of the room
extern s32 *battleMode_PlayerMotionTblA[]; // motions of each character
extern s32 *battleMode_PlayerMotionTblB[]; // motions of each character
extern Vec battleMode_PipePos; // place of the pipe
extern s32 battleMode_GuideMesTblBattle[]; // messages of the Battle Mode
extern s32 battleMode_GuideMesTblDuel[]; // messages of the Duel Mode
extern s16 battleMode_BoardTbl[]; // board for each duel minigame
extern s16 battleMode_PipeSceneF; // the players come out of the pipe first
extern u8 battleMode_FirstTimeF; // first visit
extern s16 battleMode_BackAnim; // picture behind the scene
extern s16 battleMode_BackSpr; // picture behind the scene
extern s32 *battleMode_GuideMes; // list of messages in use
extern s16 battleMode_Models[]; // models of the room
extern s16 battleMode_Motions[]; // their motions
extern s16 battleMode_TypePoolCount[]; // number of games of each type that can be played
extern s16 battleMode_TypePool[][72]; // games of each type that can be played
extern void *battleMode_ViewWork; // places of the camera in use
extern s16 battleMode_ControlPort; // controller that chooses

void battleMode_MesSet(s32);
s32 battleMode_MesWait(void);
void battleMode_WinReady(void);
void battleMode_CursorAddEsp(s16 index, s16 sprite, s16 x, s16 y);
void battleMode_CursorClear(void);
void battleMode_ModelNodeScreen(s16 model, Vec *out, f32 (*mtx)[4]);
s16 battleMode_CursorMove(s16 from, s16 count, s16 stickX, s16 stickY);
void battleMode_CursorJump(s16);
void battleMode_ScoreCreate(void);
void battleMode_SpotlightNop(omObjData *obj);
void battleMode_Exit(omObjData *obj);
void battleMode_Main(void);
s32 battleMode_WinsSelect(void);
s32 battleMode_TypeSelect(void);
s32 battleMode_TeamSelect(void);
s32 battleMode_GameStart(void);
s32 battleMode_ResultShow(void);
void battleMode_IntroMain(void);
void battleMode_PipeScene(void);
void battleMode_HistoryClear(void);
void battleMode_LotInit(void);
void battleMode_LotCreate(u32 type);
void battleMode_LotStart(void);
s16 battleMode_LotBgGet(void);
void battleMode_MenuCreate(void);
void battleMode_GamesCount(void);
void battleMode_CursorMain(void);
void battleMode_CursorTableSet(s16 (*points)[2]);
void battleMode_ModelLoadAll(s32 *poses);
void battleMode_ArrowsUpdate(void);
void battleMode_PlayerMain(void);
s16 battleMode_WinReached(void);
void battleMode_WinCreate(void);
void battleMode_MesInsert(u32 str, s16 index);
void battleMode_ExitCheck(omObjData *obj);
void battleMode_TitleShow(void);
void battleMode_TitleCreate(void);
void battleMode_CameraMain(void);
void battleMode_CursorSelect(s16 value);
void battleMode_CursorSpeedSet(s16 value);
void battleMode_CursorIndexSet(s16 value);
void battleMode_ArrowsPosSet(s16 leftX, s16 leftY, s16 rightX, s16 rightY);
void battleMode_PlayerKeepPos(void);
s32 battleMode_WinnersFind(u8 *wins);
void battleMode_StarsDrop(u8 *wins);
void battleMode_BoardSlideIn(void);
void battleMode_BoardSlideOut(void);
void battleMode_SpotlightCreate(u8 *winners, s16 count);
void battleMode_WinnerNameShow(s16 player);
void battleMode_TitleFade(void);

// Overlay entry: creates the camera, the tasks and the music.
void battleMode_OvlEntry(void) {
    s32 i;

    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(51, 25);
    HuWinInit();
    omAddObj(10000, 0, 0, -1, battleMode_ExitCheck);
    HmfLightMaxSet(3);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(3, 100, 100, 100);
    HmfLightDirSet(3, 0.0f, 100.0f, 0.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    MBSprSlotInit();
    for (i = 0; i < 4; i++) {
        gPlayers[i].cpu_difficulty = gPlayers[i].cpu_difficulty2;
    }
    omAddPrcObj(battleMode_Main, 0x3F00, 0x1800, 0);
    battleMode_CameraNear = 80.0f;
    battleMode_CameraFar = 8000.0f;
    battleMode_CameraFov = 20.0f;
    Hu3DCamSetPositionOrientation(0, &battleMode_CameraPos, &battleMode_CameraAt, &battleMode_CameraUp);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    CameraViewportSet(0, &battleMode_CameraViewport, &battleMode_CameraViewport);
    Hu3DCamSetPerspective(0, battleMode_CameraFov, battleMode_CameraNear, battleMode_CameraFar);
    Hu3DCamUpdateMtx(0);
    omAddPrcObj(battleMode_CameraMain, 0x1001, 0x800, 0);
    Hu3DBackClearSet(0);
    Hu3DBGColorSet(255, 255, 255);
    Hu3DFogSet(990, 1000, 255, 255, 255);
    battleMode_ViewWork = battleMode_ViewTbl;
    battleMode_ControlPort = 0;
    if (!(omovlevtno & 1)) {
        battleMode_BattleF = 1;
        battleMode_PlayerNum = 4;
        if (!(omovlevtno & 4)) {
            battleModeType = 0;
        }
    } else {
        battleMode_BattleF = 0;
        battleMode_PlayerNum = 2;
        battleModeType = 7;
    }
    if (omovlevtno < 4) {
        battleMode_HistoryClear();
        for (i = 0; i < 4; i++) {
            mgPlayerOrder[i] = i;
            pauseInfoIconSpr1.wins[i] = 0;
        }
        battleModeNextF = 0;
        battleMode_FirstTimeF = 1;
        if (omovlevtno & 2) {
            battleMode_PipeSceneF = 0;
            PlayMusic(0x35);
        } else {
            battleMode_PipeSceneF = 1;
        }
    } else {
        battleMode_PipeSceneF = 0;
        battleMode_WinnerNo = battleMode_WinReached();
        if (battleMode_WinnerNo == 0) {
            PlayMusic(0x35);
        }
        battleMode_FirstTimeF = 0;
    }
    battleMode_ExitMode = 0;
    battleMode_NextOvl = OVL_DEBUG_MENU;
    battleMode_EntryMode = 0;
}

// Empty function.
void battleMode_Nop(void) {
}

// Runs the scene from the choice of the game to the winner.
void battleMode_Main(void) {
    s16 state;
    s16 i;
    s16 quit;

    battleMode_Nop();
    if (battleMode_BattleF != 0) {
        battleMode_GuideMes = battleMode_GuideMesTblBattle;
    } else {
        battleMode_GuideMes = battleMode_GuideMesTblDuel;
    }
    battleMode_LotInit();
    battleMode_ModelLoadAll(battleMode_ModelTbl);
    omAddPrcObj(battleMode_CursorMain, 0x3F00, 0x800, 0);
    battleMode_CursorTableSet(battleMode_CursorPlaceBuf);
    omAddPrcObj(battleMode_WinCreate, 0x3F00, 0x800, 0);
    omAddPrcObj(battleMode_ArrowsUpdate, 0x3F00, 0x800, 0);
    battleMode_PlayerMoveMask = 0;
    omAddPrcObj(battleMode_PlayerMain, 0x3F00, 0x800, 0);
    battleMode_SelectNo = 0;
    battleMode_TitleCreate();
    battleMode_IntroMain();
    espDispOn(battleMode_TitleSpr);
    if (omovlevtno < 4) {
        battleMode_WinReady();
        if (omovlevtno < 2) {
            espPosSet(battleMode_TitleSpr, 160, 46);
            for (i = 0; i < 11; i++) {
                espPosSet(battleMode_TitleSpr, 160, 36.0f - (1.0f - sindf(i * 9.0f)) * 80.0f);
                HuPrcVSleep();
            }
        }
        state = 0;
    } else {
        state = 4;
    }
    quit = FALSE;
    while (TRUE) {
        switch (state) {
            case 0:
                if (battleMode_WinsSelect() != 0) {
                    state = 1;
                    if (battleMode_BattleF == 0) {
                        if (omovlevtno & 4) {
                            HuWinAttrChange(battleMode_MesWin, WIN_ATTR_NO_CANCEL, WIN_ATTR_NO_CANCEL);
                        }
                        battleMode_MesSet(0xA2);
                        i = battleMode_MesWait();
                        if (i < 0) {
                            for (i = 0; i < 3; i++) {
                                espPosSet(battleMode_WinSignSpr[i], -80, i * 36 + 79);
                                espDispOff(battleMode_WinSignSpr[i]);
                            }
                            HuPrcVSleep();
                            HuPrcVSleep();
                            state = 0;
                        } else {
                            if (i != 0) {
                                battleModeLotF = 0;
                            } else {
                                battleModeLotF = 1;
                            }
                            battleModeType = 7;
                            state = 3;
                        }
                    }
                } else {
                    quit = TRUE;
                }
                break;
            case 1:
                if (battleMode_TypeSelect() != 0) {
                    state = 3;
                    if (battleModeType < 3) {
                        state = (battleModeType < 1) ? 3 : 2;
                    }
                } else {
                    state = 0;
                }
                break;
            case 2:
                state = (battleMode_TeamSelect() != 0) ? 3 : 1;
                break;
            case 3:
                battleMode_GameStart();
                state = 0;
                break;
            case 4:
                switch (battleMode_ResultShow()) {
                    case 0:
                        state = 3;
                        break;
                    case 1:
                        battleMode_ExitMode = 1;
                        battleMode_NextOvl = OVL_BATTLE_MODE;
                        battleMode_EntryMode = (omovlevtno & 1) | 2;
                        battleMode_ExitF = 1;
                        InitFadeOut(0, 10);
                        while (TRUE) {
                            HuPrcVSleep();
                        }
                        break;
                    case 2:
                    default:
                        state = 5;
                        break;
                }
                break;
            case 5:
            default:
                battleMode_ExitMode = 0;
                battleMode_NextOvl = OVL_MINIGAME_LAND;
                battleMode_EntryMode = 0;
                battleMode_ExitF = 1;
                HuPrcVSleep();
                break;
        }
        if (quit) {
            quit = FALSE;
            battleMode_MesSet(battleMode_GuideMes[1]);
            if (battleMode_MesWait() == 0) {
                battleMode_ExitF = 1;
                state = 5;
            }
        }
    }
}

// The choice of the match: how many wins are needed.
s32 battleMode_WinsSelect(void) {
    s16 i;
    s16 frame;

    s16 result;

    if (battleMode_FirstTimeF != 0) {
        HuAudFXPlay(0x11E);
        battleMode_FirstTimeF = 0;
    }
    battleMode_MesSet(battleMode_GuideMes[0]);
    for (frame = 0; frame < 21; frame++) {
        for (i = 0; i < 3; i++) {
            if (frame >= i * 5 && frame <= i * 5 + 10) {
                espDispOn(battleMode_WinSignSpr[i]);
                espPosSet(battleMode_WinSignSpr[i], 160.0f - (1.0f - sindf((frame - i * 5) * 9.0f)) * 240.0f, i * 36 + 79);
                battleMode_CursorAddEsp(i, battleMode_WinSignSpr[i], 0, 0);
            }
        }
        HuPrcVSleep();
    }
    battleMode_CursorClear();
    battleMode_CursorSelect(0);
    battleMode_CursorSpeedSet(5);
    battleMode_CursorDispF = 1;
    while (TRUE) {
        if (ABS(HuPadStkX[battleMode_ControlPort]) > 30 || ABS(HuPadStkY[battleMode_ControlPort]) > 30) {
            frame = battleMode_CursorMove(battleMode_SelectNo, 3, -HuPadStkX[battleMode_ControlPort], HuPadStkY[battleMode_ControlPort]);
            if (frame != -1) {
                HuAudFXPlay(1);
                battleMode_CursorIndexSet(frame);
                HuPrcSleep(6);
                battleMode_SelectNo = frame;
            }
        }
        if (HuPadBtnDown[battleMode_ControlPort] & A_BUTTON) {
            HuAudFXPlay(3);
            battleModeWinGoalNo = battleMode_SelectNo;
            battleModeNextF = 0;
            battleMode_CursorDispF = 0;
            result = TRUE;
            break;
        }
        if (HuPadBtnDown[battleMode_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            battleMode_CursorDispF = 0;
            result = FALSE;
            break;
        }
        HuPrcVSleep();
    }
    if (result) {
        for (frame = 0; frame < 11; frame++) {
            for (i = 0; i < 3; i++) {
                if (i != battleModeWinGoalNo) {
                    espPosSet(battleMode_WinSignSpr[i], (1.0f - cosdf(frame * 9.0f)) * 240.0f + 160.0f, i * 36 + 79);
                    if (frame == 10) {
                        espDispOff(battleMode_WinSignSpr[i]);
                    }
                }
            }
            HuPrcVSleep();
        }
        for (frame = 0; frame < 11; frame++) {
            espPosSet(battleMode_WinSignSpr[battleModeWinGoalNo], 160, battleModeWinGoalNo * 36 + 79 + sindf(frame * 9.0f) * (-9 - battleModeWinGoalNo * 36));
            HuPrcVSleep();
        }
    } else {
        for (i = 0; i < 3; i++) {
            espPosSet(battleMode_WinSignSpr[i], -80, i * 36 + 79);
            espDispOff(battleMode_WinSignSpr[i]);
        }
        HuPrcVSleep();
    }
    return result;
}

// The choice of the type of minigame.
s32 battleMode_TypeSelect(void) {
    s16 i;
    s16 frame;

    s16 result;
    s16 count;
    s16 locked;

    battleMode_MesSet(0x26);
    battleMode_GamesCount();
    count = 4;
    if (battleMode_TypePoolCount[3] <= 0) {
        count = 3;
    }
    for (frame = 0; frame < 26; frame++) {
        for (i = 0; i < count; i++) {
            if (frame >= i * 5 && frame <= i * 5 + 10) {
                espDispOn(battleMode_TypeSignSpr[i]);
                espPosSet(battleMode_TypeSignSpr[i], 160.0f - (1.0f - sindf((frame - i * 5) * 9.0f)) * 240.0f, i * 20 + 100);
                battleMode_CursorAddEsp(i, battleMode_TypeSignSpr[i], 0, 0);
            }
        }
        HuPrcVSleep();
    }
    locked = FALSE;
    battleMode_CursorClear();
    battleMode_CursorSelect(0);
    battleMode_CursorDispF = 1;
    while (TRUE) {
        if (ABS(HuPadStkX[battleMode_ControlPort]) > 30 || ABS(HuPadStkY[battleMode_ControlPort]) > 30) {
            frame = battleMode_CursorMove(battleMode_SelectNo, count, -HuPadStkX[battleMode_ControlPort], HuPadStkY[battleMode_ControlPort]);
            if (frame != -1) {
                HuAudFXPlay(1);
                battleMode_CursorIndexSet(frame);
                HuPrcSleep(6);
                battleMode_SelectNo = frame;
                if (locked) {
                    battleMode_MesSet(0x26);
                }
            }
        }
        if (HuPadBtnDown[battleMode_ControlPort] & A_BUTTON) {
            if (battleMode_TypePoolCount[battleMode_SelectNo] < 3) {
                HuAudFXPlay(5);
                battleMode_MesSet(0x27);
                locked = TRUE;
            } else {
                HuAudFXPlay(3);
                battleModeType = battleMode_TypeTbl[battleMode_SelectNo];
                battleMode_CursorDispF = 0;
                result = TRUE;
                break;
            }
        }
        if (HuPadBtnDown[battleMode_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            battleMode_CursorDispF = 0;
            result = FALSE;
            break;
        }
        HuPrcVSleep();
    }
    if (result) {
        for (frame = 0; frame < 11; frame++) {
            for (i = 0; i < count; i++) {
                if (i != battleMode_SelectNo) {
                    espPosSet(battleMode_TypeSignSpr[i], (1.0f - cosdf(frame * 9.0f)) * 240.0f + 160.0f, i * 20 + 100);
                    if (frame == 10) {
                        espDispOff(battleMode_TypeSignSpr[i]);
                    }
                }
            }
            HuPrcVSleep();
        }
        if (battleMode_SelectNo != 0) {
            for (frame = 0; frame < 11; frame++) {
                espPosSet(battleMode_TypeSignSpr[battleMode_SelectNo], 160, battleMode_SelectNo * 24 + 100 + sindf(frame * 9.0f) * (-10 - battleMode_SelectNo * 20));
                HuPrcVSleep();
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            espPosSet(battleMode_TypeSignSpr[i], -80, i * 20 + 100);
            espDispOff(battleMode_TypeSignSpr[i]);
        }
        for (i = 0; i < 3; i++) {
            espPosSet(battleMode_WinSignSpr[i], -80, i * 36 + 79);
            espDispOff(battleMode_WinSignSpr[i]);
        }
        HuPrcVSleep();
        HuPrcVSleep();
    }
    return result;
}

// The choice of the teams.
s32 battleMode_TeamSelect(void) {
    s8 *order;
    s8 *places;
    s16 *offsets;
    Vec *positions;
    s16 type;
    s16 result;
    s8 running;
    s8 forward;
    s8 last;
    s16 frame;
    s16 i;
    s16 x;
    s16 next;
    u16 sprite;
    s32 player;
    s16 stickX;
    s16 stickY;

    type = 0;
    result = FALSE;
    running = TRUE;
    forward = TRUE;
    order = NULL;
    battleMode_MesSet(0x28);
    battleMode_ArrowsPosSet(80, 116, 240, 116);
    if (battleModeType == MG_TYPE_1VS3) {
        last = 3;
        offsets = battleMode_IconOfsOne;
    } else {
        last = 2;
        offsets = battleMode_IconOfsTeam;
    }
    battleMode_PlayerKeepPos();
    battleMode_PlayerMoveMask = 0xF;
    if (battleModeType == MG_TYPE_1VS3) {
        places = battleMode_PlaceOneTbl[type];
        positions = battleMode_PlayerPosOne;
    } else {
        places = battleMode_PlaceTeamTbl[type];
        positions = battleMode_PlayerPosTeam;
    }
    for (frame = 0; frame < 4; frame++) {
        player = places[frame];
        battleMode_PlayerGoal[player].x = positions[frame].x;
        battleMode_PlayerGoal[player].y = positions[frame].y;
        battleMode_PlayerGoal[player].z = positions[frame].z;
    }
    while (running) {
        if (battleModeType == MG_TYPE_1VS3) {
            order = battleMode_OrderOneTbl[type];
        } else {
            order = battleMode_OrderTeamTbl[type];
        }
        for (frame = 0; frame < 11; frame++) {
            if (forward) {
                x = 160.0f - (1.0f - sindf(frame * 9.0f)) * 240.0f;
            } else {
                x = 400.0f - sindf(frame * 9.0f) * 240.0f;
            }
            sprite = battleMode_PlayerSignSpr[0];
            espDispOn(sprite);
            espPosSet(sprite, x, 116);
            sprite = battleMode_PlayerSignSpr[5];
            espDispOn(sprite);
            espPosSet(sprite, x + offsets[5], 116);
            for (i = 0; i < 4; i++) {
                sprite = battleMode_PlayerSignSpr[order[i] + 1];
                espDispOn(sprite);
                espPosSet(sprite, x + offsets[i + 1], 116);
            }
            HuPrcVSleep();
        }
        battleMode_ArrowsDispF = 1;
        while (TRUE) {
            stickX = HuPadStkX[battleMode_ControlPort];
            stickY = HuPadStkY[battleMode_ControlPort];
            if (ABS(stickX) > 30 || ABS(stickY) > 30) {
                if (stickX > 30 || stickY > 30) {
                    HuAudFXPlay(1);
                    next = type + 1;
                    type = (next <= last) ? next : 0;
                    forward = TRUE;
                    break;
                }
                HuAudFXPlay(1);
                type--;
                if (type < 0) {
                    type = last;
                }
                forward = FALSE;
                break;
            }
            if (HuPadBtnDown[battleMode_ControlPort] & A_BUTTON) {
                HuAudFXPlay(3);
                result = TRUE;
                running = FALSE;
                forward = TRUE;
                break;
            }
            if (HuPadBtnDown[battleMode_ControlPort] & B_BUTTON) {
                HuAudFXPlay(4);
                result = FALSE;
                running = FALSE;
                break;
            }
            HuPrcVSleep();
        }
        battleMode_ArrowsDispF = 0;
        HuPrcVSleep();
        if (running || result) {
            if (battleModeType == MG_TYPE_1VS3) {
                places = battleMode_PlaceOneTbl[type];
                positions = battleMode_PlayerPosOne;
            } else {
                places = battleMode_PlaceTeamTbl[type];
                positions = battleMode_PlayerPosTeam;
            }
            for (frame = 0; frame < 4; frame++) {
                player = places[frame];
                battleMode_PlayerGoal[player].x = positions[frame].x;
                battleMode_PlayerGoal[player].y = positions[frame].y;
                battleMode_PlayerGoal[player].z = positions[frame].z;
            }
            for (frame = 0; frame < 11; frame++) {
                if (forward) {
                    x = (1.0f - sindf((10 - frame) * 9.0f)) * 240.0f + 160.0f;
                } else {
                    x = 160.0f - (1.0f - sindf((10 - frame) * 9.0f)) * 240.0f;
                }
                espPosSet(battleMode_PlayerSignSpr[0], x, 116);
                espPosSet(battleMode_PlayerSignSpr[5], x + offsets[5], 116);
                for (i = 0; i < 4; i++) {
                    espPosSet(battleMode_PlayerSignSpr[order[i] + 1], x + offsets[i + 1], 116);
                }
                HuPrcVSleep();
            }
            espDispOff(battleMode_PlayerSignSpr[0]);
            espDispOff(battleMode_PlayerSignSpr[5]);
            for (i = 0; i < 4; i++) {
                espDispOff(battleMode_PlayerSignSpr[order[i] + 1]);
            }
        }
    }
    battleMode_ArrowsDispF = 0;
    if (result) {
        for (i = 0; i < 4; i++) {
            mgPlayerOrder[i] = order[i];
        }
        switch (battleModeType) {
            case MG_TYPE_1VS3:
                for (i = 0; i < 4; i++) {
                    gPlayers[i].group = 1;
                }
                gPlayers[mgPlayerOrder[0]].group = 0;
                break;
            case MG_TYPE_2VS2:
                gPlayers[mgPlayerOrder[0]].group = 0;
                gPlayers[mgPlayerOrder[1]].group = 0;
                gPlayers[mgPlayerOrder[2]].group = 1;
                gPlayers[mgPlayerOrder[3]].group = 1;
                break;
            case MG_TYPE_4P:
            case MG_TYPE_BATTLE:
                for (i = 0; i < 4; i++) {
                    gPlayers[i].group = i;
                }
                break;
        }
    } else {
        for (frame = 0; frame < 4; frame++) {
            battleMode_PlayerGoal[frame].x = battleMode_PlayerPosAll[frame].x;
            battleMode_PlayerGoal[frame].y = battleMode_PlayerPosAll[frame].y;
            battleMode_PlayerGoal[frame].z = battleMode_PlayerPosAll[frame].z;
        }
        for (i = 0; i < 6; i++) {
            sprite = battleMode_PlayerSignSpr[i];
            espPosSet(sprite, -80, 120);
            espDispOff(sprite);
        }
        for (i = 0; i < 4; i++) {
            espPosSet(battleMode_TypeSignSpr[i], -80, i * 20 + 100);
            espDispOff(battleMode_TypeSignSpr[i]);
        }
        HuPrcVSleep();
        battleMode_PlayerMoveMask = 0;
    }
    return result;
}

// Places the two arrows at the sides of the picture.
void battleMode_ArrowsPosSet(s16 leftX, s16 leftY, s16 rightX, s16 rightY) {
    battleMode_ArrowLeftX = leftX;
    battleMode_ArrowRightX = rightX;
    battleMode_ArrowLeftY = leftY;
    battleMode_ArrowRightY = rightY;
    battleMode_ArrowsMoveF = 1;
}

// Shows the two arrows and the title.
void battleMode_ArrowsUpdate(void) {
    s8 shown;
    s16 active;
    s16 step;
    s16 alpha;
    s16 oldAlpha;
    s16 leftAnim;
    s16 rightAnim;
    u16 left;
    u16 right;
    u16 title;

    shown = FALSE;
    active = FALSE;
    battleMode_ArrowsDispF = 0;
    battleMode_ArrowsMoveF = 0;
    leftAnim = espFileLoad(0x900C7);
    rightAnim = espFileLoad(0x900C8);
    left = InitEspriteSlot(leftAnim, 0, 1);
    right = InitEspriteSlot(rightAnim, 0, 1);
    espPriSet(left, 0x4800);
    espPriSet(right, 0x4800);
    espPosSet(left, 160, 120);
    espPosSet(right, 160, 120);
    espDispOff(left);
    espDispOff(right);
    title = InitEspriteSlot(espFileLoad(0xA0160), 0, 1);
    espPriSet(title, 0x4800);
    espDispOff(title);
    alpha = 0;
    step = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (shown != battleMode_ArrowsDispF) {
            shown = battleMode_ArrowsDispF;
            active = TRUE;
            step = (battleMode_ArrowsDispF != 0) ? 63 : -63;
        }
        if (active) {
            oldAlpha = alpha;
            alpha += step;
            if (alpha >= 255) {
                active = FALSE;
                alpha = 255;
            } else if (alpha <= 0) {
                active = FALSE;
                alpha = 0;
            }
            if (alpha != 0) {
                if (oldAlpha == 0) {
                    espDispOn(left);
                    espDispOn(right);
                    if (battleModeType == MG_TYPE_1VS3) {
                        espPosSet(title, 150, 152);
                    } else {
                        espPosSet(title, 160, 152);
                    }
                    espDispOn(title);
                }
                espTPLvlSet(left, alpha);
                espTPLvlSet(right, alpha);
                espTPLvlSet(title, alpha);
            } else {
                espDispOff(left);
                espDispOff(right);
                espDispOff(title);
            }
        }
        if (battleMode_ArrowsMoveF != 0) {
            espPosSet(left, battleMode_ArrowLeftX, battleMode_ArrowLeftY);
            espPosSet(right, battleMode_ArrowRightX, battleMode_ArrowRightY);
            battleMode_ArrowsMoveF = 0;
        }
    }
}

// Copies the wins to the players for the result screen.
void battleMode_WinsKeep(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        s16 wins = pauseInfoIconSpr1.wins[i];

        gPlayers[i].stars = wins;
        gPlayers[i].coins_mg_bonus = wins;
    }
}

// Chooses a minigame by lot and starts it.
s32 battleMode_GameStart(void) {
    s32 i;

    battleMode_GamesCount();
    if (battleMode_BattleF == 0 && battleMode_TypePoolCount[battleModeType] == 0) {
        return 0;
    }
    HuWinSizeBreakIgnoreF = 0;
    if (battleMode_TypePoolCount[battleModeType] >= 2 && (battleModeLotF != 0 || battleMode_BattleF != 0)) {
        if (battleModeNextF == 0 && !(omovlevtno & 4)) {
            battleMode_MesSet(battleMode_GuideMes[2]);
        } else {
            battleMode_MesSet(battleMode_GuideMes[3]);
        }
        battleMode_MesWait();
    }
    if (battleMode_BattleF != 0) {
        battleMode_LotCreate(battleModeType);
        battleMode_LotStart();
        while (TRUE) {
            if (battleMode_LotBgGet() == -1) {
                break;
            }
            HuPrcVSleep();
        }
    } else if (battleMode_TypePoolCount[battleModeType] == 1) {
        battleMode_MesSet(0xA3);
        battleMode_MesWait();
        GwSystem.chosenMinigameIndex = battleMode_TypePool[battleModeType][0];
    } else if (battleModeLotF != 0) {
        battleMode_LotCreate(battleModeType);
        battleMode_LotStart();
        while (TRUE) {
            if (battleMode_LotBgGet() == -1) {
                break;
            }
            HuPrcVSleep();
        }
    } else {
        battleMode_MesSet(0xA6);
        battleMode_MesWait();
        battleMode_MenuCreate();
        battleMode_LotStart();
        while (TRUE) {
            if (battleMode_LotBgGet() == -1) {
                break;
            }
            HuPrcVSleep();
        }
        if (GwSystem.chosenMinigameIndex < 0) {
            return 0;
        }
    }
    battleMode_WipeNo = 9;
    switch (battleModeType) {
        case MG_TYPE_1VS3:
            for (i = 0; i < 4; i++) {
                gPlayers[i].group = 1;
            }
            gPlayers[mgPlayerOrder[0]].group = 0;
            break;
        case MG_TYPE_2VS2:
            gPlayers[mgPlayerOrder[0]].group = 0;
            gPlayers[mgPlayerOrder[1]].group = 0;
            gPlayers[mgPlayerOrder[2]].group = 1;
            gPlayers[mgPlayerOrder[3]].group = 1;
            break;
        case MG_TYPE_BATTLE:
            battleMode_WipeNo = 11;
            /* fall through */
        case MG_TYPE_4P:
            for (i = 0; i < 4; i++) {
                gPlayers[i].group = i;
            }
            if (GwSystem.chosenMinigameIndex == MG_DAY_AT_THE_RACES + 1 || GwSystem.chosenMinigameIndex == MG_BOWSERS_BIG_BLAST + 1) {
                battleMode_WinsKeep();
            }
            break;
    }
    battleMode_MesInsert(GwSystem.chosenMinigameIndex + 0x3D8, 0);
    battleMode_MesSet(battleMode_GuideMes[4]);
    battleMode_MesWait();
    if (battleMode_BattleF != 0) {
        HuWinAttrChange(battleMode_MesWin, WIN_ATTR_NO_CANCEL, WIN_ATTR_NO_CANCEL);
        battleMode_MesSet(battleMode_GuideMes[5]);
        _SetFlag(FLAG_MG_FREE);
        if (battleMode_MesWait() != 0) {
            GwSystem.show_minigame_explanations = 0;
        } else {
            GwSystem.show_minigame_explanations = 1;
        }
        HuWinAttrChange(battleMode_MesWin, WIN_ATTR_NO_CANCEL, 0);
        battleMode_ExitMode = 2;
        battleMode_NextOvl = MgExplanationOvlGet(GwSystem.chosenMinigameIndex);
        battleMode_EntryMode = 0;
        omOvlHisChg(0, OVL_BATTLE_MODE, 4, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
    } else {
        battleMode_WipeNo = 11;
        mbBoardData.duelPlayerMask = 1 << mgPlayerOrder[0];
        mbBoardData.duelRivalMask = 1 << mgPlayerOrder[1];
        GwSystem.current_board_index = battleMode_BoardTbl[GwSystem.chosenMinigameIndex];
        _SetFlag(FLAG_MG_FREE);
        battleMode_ExitMode = 2;
        battleMode_NextOvl = mgInfoTbl[GwSystem.chosenMinigameIndex - 1].ovlNo;
        battleMode_EntryMode = 0;
        omOvlHisChg(0, OVL_BATTLE_MODE, 5, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
    }
    battleMode_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Takes the positions of the players as their goals, so that nobody walks.
void battleMode_PlayerKeepPos(void) {
    s32 i;
    for (i = 0; i < battleMode_PlayerNum; i++) {
        battleMode_PlayerGoal[i].x = gPlayers[i].player_obj->coords.x;
        battleMode_PlayerGoal[i].y = gPlayers[i].player_obj->coords.y;
        battleMode_PlayerGoal[i].z = gPlayers[i].player_obj->coords.z;
    }
    battleMode_PlayerMoveMask = 0;
    battleMode_PlayerMoveTime = 20;
}

// Moves and turns the players.
void battleMode_PlayerMain(void) {
    s32 i;

    for (i = 0; i < battleMode_PlayerNum; i++) {
        battleMode_PlayerWalkF[i] = 0;
    }
    battleMode_PlayerMoveMask = 0;
    battleMode_PlayerMoveTime = 20;
    while (TRUE) {
        for (i = 0; i < battleMode_PlayerNum; i++) {
            if (battleMode_PlayerWalkF[i] != 0) {
                if (MBModelMoveStepKeep(gPlayers[i].player_obj, &battleMode_PlayerGoal[i], battleMode_PlayerMoveTime) == 1) {
                    gPlayers[i].player_obj->coords.x = battleMode_PlayerGoal[i].x;
                    gPlayers[i].player_obj->coords.y = battleMode_PlayerGoal[i].y;
                    gPlayers[i].player_obj->coords.z = battleMode_PlayerGoal[i].z;
                    MBMotionSet(gPlayers[i].player_obj, 0, 2);
                    MBVecDirGet(&gPlayers[i].player_obj->coords, &Hu3DCameraCur->pos, &gPlayers[i].player_obj->rot);
                    battleMode_PlayerWalkF[i] = 0;
                }
            } else if ((battleMode_PlayerMoveMask >> i) & 1) {
                if (gPlayers[i].player_obj->coords.x != battleMode_PlayerGoal[i].x || gPlayers[i].player_obj->coords.y != battleMode_PlayerGoal[i].y || gPlayers[i].player_obj->coords.z != battleMode_PlayerGoal[i].z) {
                    MBMotionSet(gPlayers[i].player_obj, 1, 2);
                    battleMode_PlayerWalkF[i] = 1;
                }
            }
        }
        HuPrcVSleep();
    }
}

// Starts a motion of a player, with a voice for motion 2.
void battleMode_PlayerMotionSet(s32 player, s16 motion, u16 attr) {
    MBMotionSet(gPlayers[player].player_obj, motion, attr);
    if (motion == 2) {
        CharFXPlayPlayer(0x103, player);
    }
}

// Shows the stars that were won and the winner.
s32 battleMode_ResultShow(void) {
    u8 winners[4];
    s16 count;
    s32 result;
    s32 goal;
    s32 *mes;
    s32 start;
    s32 i;
    s32 j;
    s32 end;

    battleMode_BoardSlideIn();
    goal = battleMode_WinGoalTbl[battleModeWinGoalNo];
    count = 0;
    result = 0;
    for (i = 0; i < 4; i++) {
        winners[i] = 0;
    }
    if (battleMode_WinnersFind(winners) != 0) {
        battleMode_StarsDrop(winners);
        battleModeNextF++;
        for (i = 0; i < battleMode_PlayerNum; i++) {
            if (pauseInfoIconSpr1.wins[i] >= goal) {
                winners[count] = i;
                count++;
            }
        }
    }
    i = 150;
    do {
        for (j = 0; j < 4; j++) {
            if (HuPadBtnDown[j] & (A_BUTTON | B_BUTTON)) {
                i = 1;
                break;
            }
        }
        HuPrcVSleep();
    } while (--i != 0);
    battleMode_BoardSlideOut();
    battleMode_WinReady();
    for (i = 0; i < 15; i++) {
        HuPrcVSleep();
    }
    if (count != 0) {
        battleMode_TitleFade();
        battleMode_SpotlightCreate(winners, count);
        switch (battleModeType) {
            case MG_TYPE_4P:
            case MG_TYPE_BATTLE:
                for (i = 0; i < count; i++) {
                    j = winners[i];
                    battleMode_MesInsert(gPlayers[j].character + 0x1BA, i);
                }
                switch (count) {
                    case 1:
                        battleMode_MesSet(battleMode_GuideMes[7]);
                        j = winners[0];
                        for (i = 0; i < 4; i++) {
                            if (i == j) {
                                battleMode_PlayerMotionSet(i, 2, 0);
                            } else {
                                battleMode_PlayerMotionSet(i, 3, 0);
                            }
                        }
                        battleMode_WinnerNameShow(j);
                        battleMode_MesWait();
                        j = 90;
                        do {
                            HuPrcVSleep();
                        } while (--j != 0);
                        break;
                    case 2:
                        battleMode_MesSet(0x38);
                        battleMode_MesWait();
                        mes = battleMode_WinMesTbl2;
                        for (i = 0; i < count; i++) {
                            battleMode_MesSet(*mes++);
                            battleMode_MesWait();
                        }
                        battleMode_MesSet(0x3B);
                        for (i = 0; i < 4; i++) {
                            for (j = 0; j < count; j++) {
                                if (i == winners[j]) {
                                    break;
                                }
                            }
                            if (j < count) {
                                battleMode_PlayerMotionSet(i, 2, 0);
                            } else {
                                battleMode_PlayerMotionSet(i, 3, 0);
                            }
                        }
                        GMesCreate(GMES_MES_WINNERS_2, gPlayers[winners[0]].character, gPlayers[winners[1]].character);
                        battleMode_MesWait();
                        while (TRUE) {
                            if (GMesStatGet() == 2) {
                                break;
                            }
                            HuPrcVSleep();
                        }
                        break;
                    case 3:
                        battleMode_MesSet(0x33);
                        battleMode_MesWait();
                        mes = battleMode_WinMesTbl3;
                        for (i = 0; i < count; i++) {
                            battleMode_MesSet(*mes++);
                            battleMode_MesWait();
                        }
                        battleMode_MesSet(0x37);
                        for (i = 0; i < 4; i++) {
                            for (j = 0; j < count; j++) {
                                if (i == winners[j]) {
                                    break;
                                }
                            }
                            if (j < count) {
                                battleMode_PlayerMotionSet(i, 2, 0);
                            } else {
                                battleMode_PlayerMotionSet(i, 3, 0);
                            }
                        }
                        GMesCreate(GMES_MES_WINNERS_3, gPlayers[winners[0]].character, gPlayers[winners[1]].character, gPlayers[winners[2]].character);
                        battleMode_MesWait();
                        while (TRUE) {
                            if (GMesStatGet() == 2) {
                                break;
                            }
                            HuPrcVSleep();
                        }
                        break;
                    case 4:
                        battleMode_MesSet(0x31);
                        for (i = 0; i < count; i++) {
                            battleMode_PlayerMotionSet(winners[i], 2, 0);
                        }
                        battleMode_MesWait();
                        battleMode_MesSet(0x32);
                        for (i = 0; i < count; i++) {
                            battleMode_PlayerMotionSet(winners[i], 3, 0);
                        }
                        GMesCreate(GMES_MES_DRAW);
                        battleMode_MesWait();
                        while (TRUE) {
                            if (GMesStatGet() == 2) {
                                break;
                            }
                            HuPrcVSleep();
                        }
                        break;
                }
                break;
            case MG_TYPE_1VS3:
                j = mgPlayerOrder[0];
                if (pauseInfoIconSpr1.wins[j] >= goal) {
                    battleMode_MesInsert(gPlayers[j].character + 0x1BA, 0);
                    battleMode_MesSet(0x2D);
                    battleMode_PlayerMotionSet(j, 2, 0);
                    for (i = 1; i < 4; i++) {
                        battleMode_PlayerMotionSet(mgPlayerOrder[i], 3, 0);
                    }
                    battleMode_WinnerNameShow(mgPlayerOrder[0]);
                    battleMode_MesWait();
                    j = 90;
                    do {
                        HuPrcVSleep();
                    } while (--j != 0);
                }
                end = 0;
                for (i = 1; i < 4; i++) {
                    j = mgPlayerOrder[i];
                    if (end < pauseInfoIconSpr1.wins[j]) {
                        end = pauseInfoIconSpr1.wins[j];
                    }
                }
                if (end >= goal) {
                    for (i = 1; i < 4; i++) {
                        j = mgPlayerOrder[i];
                        battleMode_MesInsert(gPlayers[j].character + 0x1BA, i - 1);
                    }
                    battleMode_MesSet(0x2E);
                    battleMode_PlayerMotionSet(mgPlayerOrder[0], 3, 0);
                    for (i = 1; i < 4; i++) {
                        battleMode_PlayerMotionSet(mgPlayerOrder[i], 2, 0);
                    }
                    GMesCreate(GMES_MES_WINNERS_3, gPlayers[mgPlayerOrder[1]].character, gPlayers[mgPlayerOrder[2]].character, gPlayers[mgPlayerOrder[3]].character);
                    battleMode_MesWait();
                    while (TRUE) {
                        if (GMesStatGet() == 2) {
                            break;
                        }
                        HuPrcVSleep();
                    }
                    j = 90;
                    do {
                        HuPrcVSleep();
                    } while (--j != 0);
                }
                break;
            case MG_TYPE_2VS2:
                for (start = 0, end = 2; end < 5; end += 2, start += 2) {
                    for (i = start; i < end; i++) {
                        if (pauseInfoIconSpr1.wins[mgPlayerOrder[i]] >= goal) {
                            break;
                        }
                    }
                    if (i < end) {
                        for (i = 0, j = start; j < end; j++, i++) {
                            battleMode_MesInsert(gPlayers[mgPlayerOrder[j]].character + 0x1BA, i);
                        }
                        battleMode_MesSet(0x2F);
                        for (i = 0; i < 4; i++) {
                            j = mgPlayerOrder[i];
                            if (i >= start && i < end) {
                                battleMode_PlayerMotionSet(j, 2, 0);
                            } else {
                                battleMode_PlayerMotionSet(j, 3, 0);
                            }
                        }
                        GMesCreate(GMES_MES_WINNERS_2, gPlayers[mgPlayerOrder[start]].character, gPlayers[mgPlayerOrder[start + 1]].character);
                        battleMode_MesWait();
                        while (TRUE) {
                            if (GMesStatGet() == 2) {
                                break;
                            }
                            HuPrcVSleep();
                        }
                        j = 90;
                        do {
                            HuPrcVSleep();
                        } while (--j != 0);
                    }
                }
                break;
            case MG_TYPE_BOARD_DUEL:
                for (i = 0; i < battleMode_PlayerNum; i++) {
                    j = mgPlayerOrder[i];
                    if (pauseInfoIconSpr1.wins[j] >= goal) {
                        battleMode_MesInsert(gPlayers[j].character + 0x1BA, 0);
                        battleMode_MesSet(battleMode_GuideMes[7]);
                        battleMode_PlayerMotionSet(j, 2, 0);
                        battleMode_WinnerNameShow(j);
                        if (j != 0) {
                            j = 0;
                        } else {
                            j = 1;
                        }
                        battleMode_PlayerMotionSet(j, 3, 0);
                        battleMode_MesWait();
                        j = 90;
                        do {
                            HuPrcVSleep();
                        } while (--j != 0);
                    }
                }
                break;
        }
        HuWinAttrChange(battleMode_MesWin, WIN_ATTR_NO_CANCEL, WIN_ATTR_NO_CANCEL);
        battleMode_MesSet(battleMode_GuideMes[6]);
        result = 1;
        if (battleMode_MesWait() != 0) {
            result = 2;
        }
    }
    return result;
}

// How many winners of the last minigame reach the goal with it.
s16 battleMode_WinReached(void) {
    s16 winners[4];
    s32 count;
    s16 reached;
    s16 best;
    s16 goal;
    s16 coins;
    s32 i;

    count = 0;
    goal = battleMode_WinGoalTbl[battleModeWinGoalNo];
    reached = 0;
    if (battleModeType == MG_TYPE_BATTLE) {
        for (i = 0; i < 4; i++) {
            if (gPlayers[i].coins_mg_bonus == 0) {
                winners[count++] = i;
            }
        }
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (pauseInfoIconSpr1.wins[winners[i]] + 1 >= goal) {
                    reached++;
                }
            }
        }
    } else if (battleModeType == MG_TYPE_BOARD_DUEL) {
        if (mbKettouWinner != -1 && mbKettouWinner < 4) {
            winners[count++] = mbKettouWinner;
        }
        if (count != 0 && count != battleMode_PlayerNum) {
            for (i = 0; i < count; i++) {
                if (pauseInfoIconSpr1.wins[winners[i]] + 1 >= goal) {
                    reached++;
                }
            }
        }
    } else {
        best = 1;
        for (i = 0; i < 4; i++) {
            switch (GwSystem.chosenMinigameIndex) {
                case MG_UNUSED_24 + 1:
                case MG_MAGNET_CARTA + 1:
                case MG_UNUSED_55 + 1:
                case MG_QUICKSAND_CACHE + 1:
                case MG_DEEP_SEA_SALVAGE + 1:
                    coins = gPlayers[i].coins_mg;
                    break;
                default:
                    coins = gPlayers[i].coins_mg_bonus;
                    break;
            }
            if (best <= coins) {
                if (best < coins) {
                    best = coins;
                    count = 0;
                }
                winners[count++] = i;
            }
        }
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (pauseInfoIconSpr1.wins[winners[i]] + 1 >= goal) {
                    reached++;
                }
            }
        }
    }
    return reached;
}

// Gives a win to the winners of the last minigame and marks them; returns how many there are.
s32 battleMode_WinnersFind(u8 *wins) {
    s16 winners[4];
    s32 count;
    s16 best;
    s16 coins;
    s32 i;

    count = 0;
    if (battleModeType == MG_TYPE_BATTLE) {
        for (i = 0; i < 4; i++) {
            if (gPlayers[i].coins_mg_bonus == 0) {
                winners[count++] = i;
            }
        }
        if (count != 0) {
            for (i = 0; i < count; i++) {
                pauseInfoIconSpr1.wins[winners[i]]++;
                wins[winners[i]]++;
            }
        }
    } else if (battleModeType == MG_TYPE_BOARD_DUEL) {
        if (mbKettouWinner != -1 && mbKettouWinner < 4) {
            winners[count++] = mbKettouWinner;
        }
        if (count == 0 || count == battleMode_PlayerNum) {
            count = 0;
        } else {
            for (i = 0; i < count; i++) {
                pauseInfoIconSpr1.wins[winners[i]]++;
                wins[winners[i]]++;
            }
        }
    } else {
        best = 1;
        for (i = 0; i < 4; i++) {
            switch (GwSystem.chosenMinigameIndex) {
                case MG_UNUSED_24 + 1:
                case MG_MAGNET_CARTA + 1:
                case MG_UNUSED_55 + 1:
                case MG_QUICKSAND_CACHE + 1:
                case MG_DEEP_SEA_SALVAGE + 1:
                    coins = gPlayers[i].coins_mg;
                    break;
                default:
                    coins = gPlayers[i].coins_mg_bonus;
                    break;
            }
            if (best <= coins) {
                if (best < coins) {
                    best = coins;
                    count = 0;
                }
                winners[count++] = i;
            }
        }
        if (count != 0) {
            for (i = 0; i < count; i++) {
                pauseInfoIconSpr1.wins[winners[i]]++;
                wins[winners[i]]++;
            }
        }
    }
    return count;
}

// Lets the new stars fall to the players.
void battleMode_StarsDrop(u8 *wins) {
    StarDrop drop;
    s16 count;
    s16 x;
    s16 y;
    s16 most;
    s16 found;
    s16 sprite;
    s32 player;
    s32 i;
    s32 j;
    f32 delay;

    for (count = 0; count < 4; count++) {
        for (player = 0; player < 4; player++) {
            drop.players[count][player] = -1;
        }
    }
    delay = 4.0f;
    x = battleMode_ScoreX[battleModeWinGoalNo] + 36;
    y = (battleModeType == MG_TYPE_2VS2) ? 0x56 : 0x40;
    count = 0;
    switch (battleModeType) {
        case MG_TYPE_4P:
        case MG_TYPE_BATTLE:
        case MG_TYPE_BOARD_DUEL:
            for (i = 0; i < battleMode_PlayerNum; i++) {
                player = mgPlayerOrder[i];
                if (wins[player] != 0) {
                    s32 offset;

                    sprite = battleMode_StarSpr[battleMode_NewStarNo];
                    battleMode_NewStarNo++;
                    offset = (pauseInfoIconSpr1.wins[player] - 1) * 32;
                    espPosSet(sprite, x + offset, y);
                    espTPLvlSet(sprite, 0);
                    espScaleSet(sprite, 4.0f, 4.0f);
                    drop.players[count][0] = player;
                    drop.sprite[count] = sprite;
                    drop.alpha[count] = 0;
                    drop.scale[count] = delay;
                    delay += 1.0f;
                    count++;
                }
                y += 44;
            }
            break;
        case MG_TYPE_1VS3:
            player = mgPlayerOrder[0];
            if (wins[player] != 0) {
                s32 offset;

                sprite = battleMode_StarSpr[battleMode_NewStarNo];
                battleMode_NewStarNo++;
                offset = (pauseInfoIconSpr1.wins[player] - 1) * 32;
                espPosSet(sprite, x + offset, y);
                espTPLvlSet(sprite, 0);
                espScaleSet(sprite, 4.0f, 4.0f);
                drop.players[count][0] = player;
                drop.sprite[count] = sprite;
                drop.alpha[count] = 0;
                drop.scale[count] = delay;
                delay += 1.0f;
                count++;
            }
            y += battleMode_ScoreRowY[battleModeType];
            most = 0;
            found = 0;
            for (i = 1; i < 4; i++) {
                player = mgPlayerOrder[i];
                if (wins[player] != 0) {
                    drop.players[count][i - 1] = player;
                    found++;
                }
                if (most < pauseInfoIconSpr1.wins[player]) {
                    most = pauseInfoIconSpr1.wins[player];
                }
            }
            if (found != 0) {
                sprite = battleMode_StarSpr[battleMode_NewStarNo];
                battleMode_NewStarNo++;
                most = (most - 1) * 32;
                espPosSet(sprite, x + most, y);
                espTPLvlSet(sprite, 0);
                espScaleSet(sprite, 4.0f, 4.0f);
                drop.sprite[count] = sprite;
                drop.alpha[count] = 0;
                drop.scale[count] = delay;
                delay += 1.0f;
                count++;
            }
            break;
        case MG_TYPE_2VS2:
            i = 0;
            for (j = 2; j < 5; j += 2) {
                most = 0;
                found = 0;
                for (; i < j; i++) {
                    player = mgPlayerOrder[i];
                    if (wins[player] != 0) {
                        drop.players[count][i + 2 - j] = player;
                        found++;
                    }
                    if (most < pauseInfoIconSpr1.wins[player]) {
                        most = pauseInfoIconSpr1.wins[player];
                    }
                }
                if (found != 0) {
                    s32 offset;

                    sprite = battleMode_StarSpr[battleMode_NewStarNo];
                    battleMode_NewStarNo++;
                    offset = (most - 1) * 32;
                    espPosSet(sprite, x + offset, y);
                    espTPLvlSet(sprite, 0);
                    espScaleSet(sprite, 4.0f, 4.0f);
                    drop.sprite[count] = sprite;
                    drop.alpha[count] = 0;
                    drop.scale[count] = delay;
                    delay += 1.0f;
                    count++;
                }
                y += battleMode_ScoreRowY[battleModeType];
            }
            break;
    }
    do {
        HuPrcVSleep();
        player = count;
        for (i = 0; i < count; i++) {
            sprite = drop.sprite[i];
            if (drop.alpha[i] >= 256) {
                if (drop.scale[i] <= 0.0f) {
                    espTPLvlSet(sprite, 255);
                    espScaleSet(sprite, 1.0f, 1.0f);
                    HuAudFXPlay(0x37A);
                    for (j = 0; j < 4; j++) {
                        x = drop.players[i][j];
                        if (x < 0) {
                            break;
                        }
                        MBPlayerVibrateSet(x, 3);
                    }
                    drop.scale[i] = 180.0f;
                }
                player--;
            } else {
                drop.scale[i] -= 0.25f;
                if (drop.scale[i] < 4.0f) {
                    drop.alpha[i] += 16;
                    espTPLvlSet(sprite, drop.alpha[i]);
                    espScaleSet(sprite, drop.scale[i], drop.scale[i]);
                }
            }
        }
    } while (player != 0);
    HuPrcVSleep();
}

// Moves an esprite.
void battleMode_EspMove(u16 sprite, s32 x, s32 y) {
    EspData *entry = &espData[sprite];

    entry->x += x;
    entry->y += y;
}

// Moves a sprite.
void battleMode_SprMove(s16 group, s16 member, s16 x, s16 y) {
    HuSprite *sprite = HuSprGet(group, member);

    sprite->posX += x;
    sprite->posY += y;
}

// Moves the score board into the picture.
void battleMode_BoardSlideIn(void) {
    s32 frame;
    s32 i;

    for (frame = 16; frame != 0; frame--) {
        battleMode_EspMove(battleMode_ScoreBackSpr, 0, 16);
        battleMode_SprMove(battleMode_WinMatchGroup[battleMode_WinMatchLine], 0, 0, 16);
        for (i = 0; i < 5; i++) {
            if (battleMode_ScoreFrameSpr[i] >= 0) {
                battleMode_EspMove(battleMode_ScoreFrameSpr[i], 0, 16);
            }
        }
        for (i = 0; i < 32; i++) {
            if (i >= battleMode_NewStarNo) {
                break;
            }
            if (battleMode_StarSpr[i] >= 0) {
                battleMode_EspMove(battleMode_StarSpr[i], 0, 16);
            }
        }
        for (i = 0; i < battleMode_PlayerNum; i++) {
            battleMode_EspMove(battleMode_FaceSpr[i], 0, 16);
        }
        HuPrcVSleep();
    }
}

// Moves the score board out of the picture.
void battleMode_BoardSlideOut(void) {
    s32 frame;
    s32 i;

    for (frame = 16; frame != 0; frame--) {
        battleMode_EspMove(battleMode_ScoreBackSpr, 0, -16);
        battleMode_SprMove(battleMode_WinMatchGroup[battleMode_WinMatchLine], 0, 0, -16);
        for (i = 0; i < 5; i++) {
            if (battleMode_ScoreFrameSpr[i] >= 0) {
                battleMode_EspMove(battleMode_ScoreFrameSpr[i], 0, -16);
            }
        }
        for (i = 0; i < 32; i++) {
            if (battleMode_StarSpr[i] >= 0) {
                battleMode_EspMove(battleMode_StarSpr[i], 0, -16);
            }
        }
        for (i = 0; i < battleMode_PlayerNum; i++) {
            battleMode_EspMove(battleMode_FaceSpr[i], 0, -16);
        }
        HuPrcVSleep();
    }
    espKill(battleMode_ScoreBackSpr);
    SprAnimKill(battleMode_ScoreBackAnim);
    GMesKill(battleMode_WinMatchLine);
    GMesSprKill(&battleMode_WinMatchMes);
    for (i = 0; i < 5; i++) {
        if (battleMode_ScoreFrameSpr[i] >= 0) {
            espKill(battleMode_ScoreFrameSpr[i]);
        }
        if (battleMode_ScoreFrameAnim[i] >= 0) {
            SprAnimKill(battleMode_ScoreFrameAnim[i]);
        }
    }
    for (i = 0; i < 32; i++) {
        if (battleMode_StarSpr[i] >= 0) {
            espKill(battleMode_StarSpr[i]);
        }
    }
    SprAnimKill(battleMode_StarAnim);
    for (i = 0; i < battleMode_PlayerNum; i++) {
        espKill(battleMode_FaceSpr[i]);
        SprAnimKill(battleMode_FaceAnim[i]);
    }
    for (i = 5; i != 0; i--) {
        HuPrcVSleep();
    }
}

// Puts a spotlight on each winner.
void battleMode_SpotlightCreate(u8 *winners, s16 count) {
    Vec *positions;
    s16 modelCount;
    s16 player;
    s16 base;
    s16 model;
    s16 i;
    s32 j;

    if (count > 0) {
        battleMode_SpotlightObj = omAddObj(6096, 6, 0, -1, battleMode_SpotlightNop);
        battleMode_SpotlightObj->model[0] = -1;
        positions = battleMode_PlayerPosAll;
        switch (battleModeType) {
            case MG_TYPE_4P:
            case MG_TYPE_BATTLE:
                positions = battleMode_PlayerPosAll;
                break;
            case MG_TYPE_BOARD_DUEL:
                positions = battleMode_PlayerPosDuel;
                break;
            case MG_TYPE_1VS3:
                positions = battleMode_PlayerPosOne;
                break;
            case MG_TYPE_2VS2:
                positions = battleMode_PlayerPosTeam;
                break;
        }
        modelCount = 1;
        base = -1;
        for (i = 0; i < battleMode_PlayerNum; i++) {
            player = mgPlayerOrder[i];
            for (j = 0; j < count; j++) {
                if (winners[j] == player) {
                    break;
                }
            }
            if (j < count) {
                if (base < 0) {
                    model = ModelRead3(0x340007, 0x4A9);
                    base = model;
                } else {
                    model = Hu3DModelLink(base);
                }
                battleMode_SpotlightObj->model[modelCount] = model;
                modelCount++;
                Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(model, 0.3f, 0.5f, 0.7f);
                Hu3DModelPosSet(model, positions[i].x, positions[i].y, positions[i].z - 64.0f);
            }
        }
        battleMode_SpotlightObj->work[0] = modelCount;
    }
}

// Empty function.
void battleMode_SpotlightNop(omObjData *obj) {
}

// Text that the tables of this overlay point to
const char battleMode_Str_ALL[] = "  ALL  ";
const char battleMode_Str_DK[] = "  DK   ";
const char battleMode_Str_WARIO[] = " WARIO ";
const char battleMode_Str_YOSHI[] = " YOSHI ";
const char battleMode_Str_PEACH[] = " PEACH ";
const char battleMode_Str_LUIGI[] = " LUIGI ";
const char battleMode_Str_MARIO[] = " MARIO ";

// Writes who won.
void battleMode_WinnerNameShow(s16 player) {
    char suffix[] = "WON\xC4 ";
    GAMEMES mes;
    char *name;
    f32 nameLen;
    f32 suffixLen;
    f32 x;

    name = battleMode_CharNameTbl[gPlayers[player].character];
    nameLen = strlen(name);
    suffixLen = strlen(suffix);
    GMesStrCreateFirst(&mes, name, 1, -1, -1);
    GMesStrCreateScale(&mes, suffix, 1, -1, -1);
    x = 160.0f - (nameLen + suffixLen + 1.0f) * 22.0f / 2.0f + nameLen * 22.0f / 2.0f;
    mes.x = x;
    mes.y = 100.0f;
    SprPosSet(mes.strGId[0], 0, mes.x, mes.y);
    x += nameLen * 22.0f;
    mes.alphaAngle = x;
    mes.x = mes.alphaAngle;
    SprPosSet(mes.strGId[1], 0, mes.x, mes.y);
}

// Creates the window for messages.
void battleMode_WinCreate(void) {
    s16 window;

    window = HuWinStyledCreate(65, 200, 2);
    battleMode_MesWin = window;
    HuWinStyledTPLvlSet(window, 0xC0);
    battleMode_MesWinReadyF = 0;
    while (TRUE) {
        if (battleMode_MesWinReadyF == 1) {
            HuWinStyledOpen(battleMode_MesWin, 1);
            battleMode_MesWinReadyF = 0;
        }
        if (battleMode_WinCloseF != 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuWinStyledClose(battleMode_MesWin, 1);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows a message.
void battleMode_MesSet(s32 mes) {
    HuWinMesSet(battleMode_MesWin, mes, -1, -1);
}

// Waits for the answer of the window.
s32 battleMode_MesWait(void) {
    while (HuWinStatGet(battleMode_MesWin) != 0) {
        HuPrcVSleep();
    }
    if (HuWinData[battleMode_MesWin].choiceNum != 0) {
        return HuWinChoiceWait(battleMode_MesWin, 0, 0);
    }
    return 0;
}

// Makes the window ready for input.
void battleMode_WinOpen(void) {
    HuWinStyledOpen(battleMode_MesWin, 1);
}

// Tells that the window is ready.
void battleMode_WinReady(void) {
    battleMode_MesWinReadyF = TRUE;
}

// Closes the window.
void battleMode_WinClose(void) {
    HuWinStyledClose(battleMode_MesWin, 1);
}

// Sets a text to insert into the message.
void battleMode_MesInsert(u32 str, s16 index) {
    HuWinInsertMesSetStrip(battleMode_MesWin, str, index);
}

// Places an esprite on a part of a model.
void battleMode_EspOnNode(s16 model, u16 sprite, char *node) {
    f32 mtx[4][4];

    Hu3DMotionObjMtxGet(model, Hu3DMotionTimeGet(model), node, mtx);
    battleMode_ModelNodeScreen(model, &battleMode_NodePos, mtx);
    espPosSet(sprite, battleMode_NodePos.x, battleMode_NodePos.y);
}

// Places an esprite on a node, found by its matrix.
void battleMode_EspOnBone(s16 model, s16 sprite, char *node) {
    if (HmfModelData[model].hmf->nodes != -1) {
        battleMode_ModelNodeScreen(model, &battleMode_NodePos, ((HmfNodeData *)Hu3DModelObjGroupGet(model, node))->mtx);
    } else {
        battleMode_ModelNodeScreen(model, &battleMode_NodePos, (f32 (*)[4])((HmfHierNode *)Hu3DModelObjGroupGet(model, node))->mtx);
    }
    espPosSet(sprite, battleMode_NodePos.x, battleMode_NodePos.y);
}

// Adds a place for the cursor from an esprite.
void battleMode_CursorAddEsp(s16 index, s16 sprite, s16 x, s16 y) {
    battleMode_CursorPlaceBuf[index][0] = espData[sprite].x + x;
    battleMode_CursorPlaceBuf[index][1] = espData[sprite].y + y;
}

// Adds a place for the cursor.
void battleMode_CursorAddPos(s16 index, Vec2f *pos, s16 x, s16 y) {
    battleMode_CursorPlaceBuf[index][0] = x + pos->x;
    battleMode_CursorPlaceBuf[index][1] = y + pos->y;
}

// Allows all places of the cursor.
void battleMode_CursorClear(void) {
    s16 i;

    for (i = 0; i < 20; i++) {
        battleMode_CursorLockF[i] = -1;
    }
}

// Next place of the cursor in the direction of the stick.
s16 battleMode_CursorMove(s16 from, s16 count, s16 stickX, s16 stickY) {
    Vec2f dirs[30];
    f32 dists[30];
    f32 dx;
    f32 dy;
    f32 dirX;
    f32 dirY;
    f32 len;
    s16 i;
    s16 best;

    for (i = 0; i < count; i++) {
        if (i == from || battleMode_CursorLockF[i] != -1) {
            dists[i] = -1.0f;
        } else {
            dx = battleMode_CursorPlaceBuf[from][0] - battleMode_CursorPlaceBuf[i][0];
            dy = battleMode_CursorPlaceBuf[from][1] - battleMode_CursorPlaceBuf[i][1];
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
void battleMode_ExitCheck(omObjData *obj) {
    if (battleMode_ExitF != 0 || omSysExitReq != 0) {
        switch (battleMode_WipeNo) {
            case 0:
                InitFadeOut(battleMode_WipeNo, 8);
                break;
            case 9:
            case 11:
                InitFadeOut(battleMode_WipeNo, 20);
                break;
        }
        obj->func = battleMode_Exit;
        if (battleMode_NextOvl != OVL_BATTLE_MODE) {
            HuAudSeqFadeOut(60);
            battleModeMusicF = 0;
        } else {
            if (battleMode_EntryMode & 2) {
                HuAudSeqFadeOut(45);
            }
            battleModeMusicF = 1;
        }
    }
}

// Leaves the overlay or starts the chosen one.
void battleMode_Exit(omObjData *obj) {
    if (WipeStatGet() == 0) {
        espKill(battleMode_CursorSpr);
        HuWinAllKill();
        MBBackKill();
        MBBackClose();
        switch (battleMode_ExitMode) {
            case 0:
                _ClearFlag(FLAG_MG_FREE);
                omOvlReturnEx(1);
                break;
            case 2:
                omOvlCallEx(battleMode_NextOvl, battleMode_EntryMode, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
                break;
            case 1:
                _ClearFlag(FLAG_MG_FREE);
                omOvlGotoEx(battleMode_NextOvl, battleMode_EntryMode, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
                break;
        }
    }
}

// Loads the title picture and fades in.
void battleMode_IntroMain(void) {
    s32 **motions;
    Vec *positions;
    s32 model;
    s32 i;
    s32 player;
    s32 file;

    file = (battleMode_BattleF == 0) ? 0xF7 : 0xF6;

    battleMode_BackAnim = espFileLoad(0x90000 | file);
    battleMode_BackSpr = InitEspriteSlot(battleMode_BackAnim, 0, 0);
    espAttrSet(battleMode_BackSpr, 0x4000);
    espPosSet(battleMode_BackSpr, 160, 120);
    if (omovlevtno & 4) {
        motions = battleMode_PlayerMotionTblB;
    } else {
        motions = battleMode_PlayerMotionTblA;
    }
    for (i = 0; i < battleMode_PlayerNum; i++) {
        gPlayers[i].player_obj = MBModelCreate(gPlayers[i].character + 15, motions[gPlayers[i].character]);
        HuPrcVSleep();
    }
    if (battleMode_PipeSceneF != 0) {
        for (i = 0; i < battleMode_PlayerNum; i++) {
            gPlayers[i].player_obj->coords.x = battleMode_PipePos.x;
            gPlayers[i].player_obj->coords.y = battleMode_PipePos.y;
            gPlayers[i].player_obj->coords.z = battleMode_PipePos.z;
            MBVecDirGet(&gPlayers[i].player_obj->coords, &Hu3DCameraCur->pos, &gPlayers[i].player_obj->rot);
            MBModelDispOff(gPlayers[i].player_obj);
        }
    } else {
        switch (battleModeType) {
            case MG_TYPE_4P:
            case MG_TYPE_BATTLE:
            case MG_TYPE_ITEM:
            case MG_TYPE_DUEL:
            case MG_TYPE_CHANCE_TIME:
            default:
                positions = battleMode_PlayerPosAll;
                break;
            case MG_TYPE_1VS3:
                positions = battleMode_PlayerPosOne;
                break;
            case MG_TYPE_2VS2:
                positions = battleMode_PlayerPosTeam;
                break;
            case MG_TYPE_BOARD_DUEL:
                positions = battleMode_PlayerPosDuel;
                break;
        }
        for (i = 0; i < battleMode_PlayerNum; i++) {
            player = mgPlayerOrder[i];
            gPlayers[player].player_obj->coords.x = positions[i].x;
            gPlayers[player].player_obj->coords.y = positions[i].y;
            gPlayers[player].player_obj->coords.z = positions[i].z;
            MBVecDirGet(&gPlayers[player].player_obj->coords, &Hu3DCameraCur->pos, &gPlayers[player].player_obj->rot);
            MBMotionSet(gPlayers[player].player_obj, 0, 2);
            MBModelDispOn(gPlayers[player].player_obj);
        }
    }
    model = battleMode_Models[0];
    if (battleMode_PipeSceneF != 0) {
        Hu3DModelPosSet(model, battleMode_PipePos.x, battleMode_PipePos.y, battleMode_PipePos.z);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelPosSet(model, -274.0f, 0.0f, 2476.0f);
        Hu3DMotionSet(model, battleMode_Motions[0]);
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    }
    if (battleMode_PipeSceneF == 0) {
        battleMode_TitleShow();
    }
    InitFadeIn(2, 16);
    HuPrcSleep(16);
    if (battleMode_WinnerNo != 0) {
        PlayMusic(0x13);
    }
    if (battleMode_PipeSceneF != 0) {
        battleMode_PipeScene();
    }
}

// The players come out of the pipe.
void battleMode_PipeScene(void) {
    f32 speeds[4];
    Vec dir;
    Object *pipe;
    Vec *positions;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 model;
    s32 i;
    s32 j;
    s32 landed;

    pipe = MBModelCreate(14, NULL);
    pipe->coords.x = battleMode_PipePos.x;
    pipe->coords.y = battleMode_PipeY;
    pipe->coords.z = battleMode_PipeZ;
    pipe->scale.y = 0.0f;
    HuAudFXPlay(0x326);
    for (i = 0; i < 6; i++) {
        pipe->scale.y += 1.0f / 6.0f;
        HuPrcVSleep();
    }
    model = battleMode_Models[0];
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    dx = (battleMode_GuideJumpPos.x - HmfModelData[model].pos.x) / 6.0f;
    dy = (battleMode_GuideJumpPos.y - HmfModelData[model].pos.y) / 6.0f;
    dz = (battleMode_GuideJumpPos.z - HmfModelData[model].pos.z) / 6.0f;
    for (i = 0; i < 6; i++) {
        HmfModelData[model].pos.x += dx;
        HmfModelData[model].pos.y += dy;
        HmfModelData[model].pos.z += dz;
        HuPrcVSleep();
    }
    for (i = 0; i < battleMode_PlayerNum; i++) {
        MBMotionSet(gPlayers[i].player_obj, 2, 0);
        MBModelDispOn(gPlayers[i].player_obj);
        dist = HuVecDistance(&gPlayers[i].player_obj->coords, &battleMode_PlayerJumpPos[i]) / 6.0f;
        MBVecDirGet(&gPlayers[i].player_obj->coords, &battleMode_PlayerJumpPos[i], &dir);
        HuAudFXPlay(0x328);
        for (j = 0; j < 6; j++) {
            gPlayers[i].player_obj->coords.x += dist * dir.x;
            gPlayers[i].player_obj->velocity.x += dist * dir.y;
            gPlayers[i].player_obj->coords.z += dist * dir.z;
            HuPrcVSleep();
        }
    }
    HuAudFXPlay(0x327);
    for (i = 0; i < 6; i++) {
        pipe->scale.y -= 1.0f / 6.0f;
        HuPrcVSleep();
    }
    MBModelKill(pipe);
    speeds[0] = 0.59f;
    speeds[1] = 1.21f;
    speeds[2] = 0.77f;
    speeds[3] = 1.0f;
    positions = (battleMode_BattleF != 0) ? battleMode_PlayerPosAll : battleMode_PlayerPosDuel;
    for (i = 0; i < battleMode_PlayerNum; i++) {
        gPlayers[i].player_obj->coords.x = positions[i].x;
        gPlayers[i].player_obj->coords.z = positions[i].z;
    }
    while (TRUE) {
        landed = 0;
        for (i = 0; i < battleMode_PlayerNum; i++) {
            gPlayers[i].player_obj->velocity.x -= speeds[i];
            if (gPlayers[i].player_obj->velocity.x <= 0.0f) {
                gPlayers[i].player_obj->velocity.x = 0.0f;
                if (speeds[i] != 0.0f) {
                    MBMotionShiftSet(gPlayers[i].player_obj, 0, 0, 5, 2);
                }
                speeds[i] = 0.0f;
                MBPlayerVibrateSet(i, 1);
                landed++;
            }
            if (battleModeMusicF == 0 && gPlayers[i].player_obj->velocity.x < 350.0f) {
                PlayMusic(0x35);
                battleModeMusicF = 1;
            }
            speeds[i] *= 1.1f;
        }
        if (landed == battleMode_PlayerNum) {
            break;
        }
        HuPrcVSleep();
    }
    speeds[0] = 1.0f;
    model = battleMode_Models[0];
    HmfModelData[model].pos.x = -274.0f;
    HmfModelData[model].pos.z = 2476.0f;
    while (HmfModelData[model].pos.y -= speeds[0], HmfModelData[model].pos.y <= 0.0f ? (HmfModelData[model].pos.y = 0.0f, FALSE) : TRUE) {
        speeds[0] *= 1.2f;
        HuPrcVSleep();
    }
    Hu3DMotionSet(model, battleMode_Motions[0]);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
}

// Shows the pictures of the title.
void battleMode_TitleShow(void) {
    u16 sprite;

    espDispOn(battleMode_TitleSpr);
    if (!(omovlevtno & 2)) {
        sprite = battleMode_WinSignSpr[battleModeWinGoalNo];
        espDispOn(sprite);
        espPosSet(sprite, 160, 68);
        if (battleMode_BattleF != 0) {
            sprite = battleMode_TypeSignSpr[battleModeType];
            espDispOn(sprite);
            espPosSet(sprite, 160, 90);
        }
    }
}

// Fades the pictures of the title out.
void battleMode_TitleFade(void) {
    s32 i;
    s16 alpha;

    alpha = 255;
    for (i = 10; i != 0; i--) {
        alpha -= 25;
        espTPLvlSet(battleMode_TitleSpr, alpha);
        espTPLvlSet(battleMode_WinSignSpr[battleModeWinGoalNo], alpha);
        if (battleMode_BattleF != 0) {
            espTPLvlSet(battleMode_TypeSignSpr[battleModeType], alpha);
        }
        HuPrcVSleep();
    }
    espDispOff(battleMode_TitleSpr);
    espDispOff(battleMode_WinSignSpr[battleModeWinGoalNo]);
    if (battleMode_BattleF != 0) {
        espDispOff(battleMode_TypeSignSpr[battleModeType]);
    }
    HuPrcVSleep();
    espKill(battleMode_TitleSpr);
    SprAnimKill(battleMode_TitleAnim);
    for (i = 0; i < 3; i++) {
        espKill(battleMode_WinSignSpr[i]);
        SprAnimKill(battleMode_WinSignAnim[i]);
    }
    if (battleMode_BattleF != 0) {
        for (i = 0; i < 4; i++) {
            espKill(battleMode_TypeSignSpr[i]);
            SprAnimKill(battleMode_TypeSignAnim[i]);
        }
    }
}

// Creates the pictures of the title.
void battleMode_TitleCreate(void) {
    s16 anim;
    u16 sprite;
    s32 i;

    if (battleMode_BattleF != 0) {
        battleMode_TitleAnim = espFileLoad(0x900D6);
    } else {
        battleMode_TitleAnim = espFileLoad(0x900D7);
    }
    battleMode_TitleSpr = InitEspriteSlot(battleMode_TitleAnim, 0, 1);
    espPriSet(battleMode_TitleSpr, 0x4900);
    espPosSet(battleMode_TitleSpr, 160, 36);
    espDispOff(battleMode_TitleSpr);
    for (i = 0; i < 3; i++) {
        battleMode_WinSignAnim[i] = anim = espFileLoad(battleMode_WinSignFile[i]);
        battleMode_WinSignSpr[i] = sprite = InitEspriteSlot(anim, 0, 1);
        espPriSet(sprite, 0x4900);
        espDispOff(sprite);
    }
    if (battleMode_BattleF != 0) {
        for (i = 0; i < 4; i++) {
            battleMode_TypeSignAnim[i] = anim = espFileLoad(battleMode_TypeSignFile[i]);
            battleMode_TypeSignSpr[i] = sprite = InitEspriteSlot(anim, 0, 1);
            espPriSet(sprite, 0x4900);
            espDispOff(sprite);
        }
    }
    if (omovlevtno < 4) {
        for (i = 0; i < 6; i++) {
            battleMode_PlayerSignAnim[i] = anim = espFileLoad(battleMode_PlayerSignFile[i]);
            battleMode_PlayerSignSpr[i] = sprite = InitEspriteSlot(anim, 0, 1);
            espPriSet(sprite, 0x4900);
            espDispOff(sprite);
        }
    } else {
        battleMode_ScoreCreate();
    }
    HuPrcVSleep();
}

// Places a row of stars.
s16 battleMode_ScoreStarRow(s16 index, s16 x, s16 y, s16 count) {
    if (count > battleMode_WinGoalTbl[battleModeWinGoalNo]) {
        count = battleMode_WinGoalTbl[battleModeWinGoalNo];
    }
    while (count != 0) {
        if (battleMode_StarSpr[index] < 0) {
            break;
        }
        espPosSet(battleMode_StarSpr[index++], x, y);
        count--;
        x += 32;
    }
    return index;
}

// Creates the score board.
void battleMode_ScoreCreate(void) {
    s32 *files;
    s32 pos;
    s16 top;
    s16 base;
    s16 sprite;
    s16 anim;
    s16 y;
    s16 x;
    s16 type;
    s32 count;
    s32 player;
    s32 i;

    // Unused in the game: both cases give -228 as an s16. The ROM selects between -228 and 0 and then ORs in 0xFF1C.
    pos = (battleMode_BattleF == 0) ? -228 : 0;
    pos |= 0xFF1C;
    top = pos;
    anim = espFileLoad(0x900E5);
    battleMode_ScoreBackAnim = anim;
    sprite = InitEspriteSlot(anim, 0, 1);
    battleMode_ScoreBackSpr = sprite;
    espPriSet(sprite, 0x4900);
    espPosSet(sprite, 160, top);
    sprintf(battleMode_WinMatchText, "%d=WIN MATCH", battleMode_WinGoalTbl[battleModeWinGoalNo]);
    battleMode_WinMatchLine = GMesStrCreateFirst(&battleMode_WinMatchMes, battleMode_WinMatchText, 0, -1, -1);
    SprPosSet(battleMode_WinMatchGroup[battleMode_WinMatchLine], 0, 160, top);
    HuPrcVSleep();
    if (battleMode_BattleF != 0) {
        y = top;
    } else {
        y = top - 44;
    }
    type = battleModeWinGoalNo;
    if (battleMode_BattleF == 0) {
        type += 3;
    }
    files = battleMode_ScoreFile[type];
    for (i = 0; i < 5; i++) {
        battleMode_ScoreFrameAnim[i] = battleMode_ScoreFrameSpr[i] = -1;
    }
    anim = espFileLoad(files[0]);
    sprite = InitEspriteSlot(anim, 0, 1);
    espScaleSet(sprite, 4.0f, 4.0f);
    espPriSet(sprite, 0x1000);
    espTPLvlSet(sprite, 128);
    espPosSet(sprite, 180, y + 100);
    battleMode_ScoreFrameAnim[0] = anim;
    battleMode_ScoreFrameSpr[0] = sprite;
    HuPrcVSleep();
    anim = espFileLoad(files[1]);
    sprite = InitEspriteSlot(anim, 0, 1);
    espPriSet(sprite, 0x1000);
    espPosSet(sprite, 160, y + 102);
    battleMode_ScoreFrameAnim[1] = anim;
    battleMode_ScoreFrameSpr[1] = sprite;
    if (battleMode_BattleF != 0) {
        count = 3;
        if (battleModeType == MG_TYPE_4P || battleModeType == MG_TYPE_BATTLE) {
            count = 5;
        }
        y = battleMode_ScoreY[battleModeType];
        anim = espFileLoad(files[2]);
        battleMode_ScoreFrameAnim[2] = anim;
        for (i = 2; i < count; i++) {
            sprite = InitEspriteSlot(anim, 0, 1);
            espPriSet(sprite, 0x1000);
            espScaleSet(sprite, 4.0f, 4.0f);
            espPosSet(sprite, 180, y);
            battleMode_ScoreFrameSpr[i] = sprite;
            y += 44;
        }
    }
    HuPrcVSleep();
    y = top + 36;
    x = battleMode_ScoreX[battleModeWinGoalNo];
    for (i = 0; i < battleMode_PlayerNum; i++) {
        anim = espFileLoad(battleMode_FaceFile[gPlayers[mgPlayerOrder[i]].character]);
        battleMode_FaceAnim[i] = anim;
        sprite = InitEspriteSlot(anim, 0, 1);
        battleMode_FaceSpr[i] = sprite;
        espPriSet(sprite, 0x1004);
        espPosSet(sprite, x, y);
        y += 44;
    }
    battleMode_StarAnim = -1;
    for (i = 0; i < 32; i++) {
        battleMode_StarSpr[i] = -1;
    }
    count = battleMode_WinGoalTbl[battleModeWinGoalNo] * 4;
    anim = espFileLoad(0x900E6);
    battleMode_StarAnim = anim;
    for (i = 0; i < count; i++) {
        sprite = InitEspriteSlot(anim, 0, 1);
        battleMode_StarSpr[i] = sprite;
        espPriSet(sprite, 1);
        espPosSet(sprite, -100, -100);
    }
    sprite = 0;
    x = battleMode_ScoreX[battleModeWinGoalNo] + 36;
    switch (battleModeType) {
        case MG_TYPE_4P:
        case MG_TYPE_BATTLE:
            y = top + 36;
            for (i = 0; i < 4; i++) {
                player = mgPlayerOrder[i];
                sprite = battleMode_ScoreStarRow(sprite, x, y, pauseInfoIconSpr1.wins[player]);
                y += battleMode_ScoreRowY[battleModeType];
            }
            break;
        case MG_TYPE_1VS3:
            base = top + 36;
            player = mgPlayerOrder[0];
            sprite = battleMode_ScoreStarRow(sprite, x, base, pauseInfoIconSpr1.wins[player]);
            y = base + battleMode_ScoreRowY[battleModeType];
            type = 0;
            for (i = 1; i < 4; i++) {
                count = pauseInfoIconSpr1.wins[mgPlayerOrder[i]];
                if (type < count) {
                    type = count;
                }
            }
            sprite = battleMode_ScoreStarRow(sprite, x, y, type);
            break;
        case MG_TYPE_2VS2:
            y = top + 58;
            type = 0;
            for (i = 0; i < 2; i++) {
                count = pauseInfoIconSpr1.wins[mgPlayerOrder[i]];
                if (type < count) {
                    type = count;
                }
            }
            sprite = battleMode_ScoreStarRow(sprite, x, y, type);
            y += battleMode_ScoreRowY[battleModeType];
            type = 0;
            for (; i < 4; i++) {
                count = pauseInfoIconSpr1.wins[mgPlayerOrder[i]];
                if (type < count) {
                    type = count;
                }
            }
            sprite = battleMode_ScoreStarRow(sprite, x, y, type);
            break;
        case MG_TYPE_BOARD_DUEL:
            y = top + 36;
            for (i = 0; i < battleMode_PlayerNum; i++) {
                player = mgPlayerOrder[i];
                sprite = battleMode_ScoreStarRow(sprite, x, y, pauseInfoIconSpr1.wins[player]);
                y += battleMode_ScoreRowY[0];
            }
            break;
    }
    battleMode_NewStarNo = sprite;
    HuPrcVSleep();
}

// Chooses the place of the cursor.
void battleMode_CursorSelect(s16 value) {
    battleMode_SelectNo = value;
    battleMode_CursorJump(value);
}

// Sets the camera each frame.
void battleMode_CameraMain(void) {
    while (TRUE) {
        Hu3DCamSetPositionOrientation(0, &battleMode_CameraPos, &battleMode_CameraAt, &battleMode_CameraUp);
        ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
        CameraViewportSet(0, &battleMode_CameraViewport, &battleMode_CameraViewport);
        Hu3DCamSetPerspective(0, battleMode_CameraFov, battleMode_CameraNear, battleMode_CameraFar);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}
