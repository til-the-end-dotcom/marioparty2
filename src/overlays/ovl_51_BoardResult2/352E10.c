/*
 * The results at the end of a board: the places with stars and coins are shown, then the coins and the stars of all
 * players go to the Coin Box of the Mini-Game Land. START opens the pages with the records of this game.
 * In the Mini-Game Stadium (FLAG_STADIUM) only the coins count and there are no records.
 * Mario Party 3 has the same scene (overlay boardresult2).
 */
#include "common.h"
#include "rom.h"
#include "types.h"
#include "PR/os_libc.h"
#include "engine/input.h"
#include "game/audio.h"
#include "game/board.h"
#include "game/gamemes.h"
#include "game/gamework_data.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/window.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define RECORD_MAX 11 /* rows of the record table */
#define COIN_MODEL_MAX 20
#define STAR_MODEL_MAX 7
#define COINS_MAX 99999
#define ORDER(i) (mbBoardData.data[i])       /* the player on place i */
#define BONUS_STARS(player) (mbBoardData.data[(player) + 10])

typedef struct SpritePos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} SpritePos; // sizeof 0x04

extern s32 boardResult2_StarCoins; // coins for the stars, 50 each
extern s32 boardResult2_CoinSeCount; // a coin is heard when this has reached 3
extern Vec boardResult2_BankPos; // place of the bank
extern Vec boardResult2_BankCameraPos; // place of the camera at the bank
extern Vec boardResult2_CoinBankPos[3]; // where the coins fall into the bank or fly out of it
extern Vec boardResult2_StarStartPos[4]; // where the stars of each player start
extern Vec boardResult2_StarGoalPos; // where the stars fly
extern s32 boardResult2_BackTbl[7]; // background of each board
extern s32 boardResult2_StatusMoveTbl[4]; // how the player windows of the four places leave
extern s32 boardResult2_BoardFlagTbl[6]; // flag of each board
extern f32 boardResult2_ArrowOfs[2]; // how far the arrows are moved
extern s32 boardResult2_RecordTopRow; // first visible row of the records
extern s32 boardResult2_RecordCursorRow; /* the row of the cursor */
extern SpritePos boardResult2_RecordCursorPos[4]; // places of the cursor
extern SpritePos boardResult2_RecordTitlePos[4]; // places of the names of the rows
extern SpritePos boardResult2_RecordNumPos[4]; // places of the numbers
extern SpritePos boardResult2_RecordNamePos[4]; // places of the names of the players
extern SpritePos boardResult2_RecordFacePos[4]; // places of the faces
extern SpritePos boardResult2_RecordBoardPos[1]; // place of the name of the board
extern SpritePos boardResult2_RecordLengthPos[1]; // place of the number of turns
extern SpritePos boardResult2_RecordArrowPos[2]; // places of the arrows
extern f32 boardResult2_RecordTitleScale[12]; // size of the names of the rows
extern s32 boardResult2_RecordTitleFile[12]; // pictures of the names of the rows
extern s32 boardResult2_RecordArrowFile[2]; // pictures of the arrows
extern s32 boardResult2_RecordLengthFile[3]; // pictures of the number of turns
extern s32 boardResult2_RecordBoardFile[6]; // pictures of the names of the boards
extern s32 boardResult2_RecordNameFile[6]; // names of the characters
extern s32 boardResult2_RecordFaceFile[6]; // faces of the characters
extern s32 boardResult2_RecordMesTbl[12]; // explanation of each row
extern char *boardResult2_RankTitleText; // title of the ranking
extern SpritePos boardResult2_RankTitlePos[1]; // place of this title
extern SpritePos boardResult2_RankPlacePosA[4]; // places of the numbers 1 to 4
extern SpritePos boardResult2_RankPlacePosB[4]; // places of the numbers 1 to 4, second layout
extern SpritePos boardResult2_RankFacePosA[4]; // places of the faces
extern SpritePos boardResult2_RankFacePosB[4]; // places of the faces, second layout
extern SpritePos boardResult2_RankStarPos[4]; // places of the stars
extern SpritePos boardResult2_RankCoinPosA[4]; // places of the coins
extern SpritePos boardResult2_RankCoinPosB[4]; // places of the coins, second layout
extern SpritePos boardResult2_RankNumPosA[8]; // places of the numbers
extern SpritePos boardResult2_RankNumPosB[8]; // places of the numbers, second layout
extern s32 boardResult2_RankFaceFile[6]; // faces of the characters
extern s16 boardResult2_RankSlideX[4]; // how far each row still has to slide
extern s32 boardResult2_CoinDropNo; // the next coin
extern s32 *boardResult2_PlayerMotionTbl[6]; // motions of each character
extern Vec boardResult2_PlayerStartPos[4]; // where the players start
extern Vec boardResult2_PlayerGoalPos[4]; // where they walk
extern Object *boardResult2_BankObj; // the bank
extern Object *boardResult2_CoinModels[COIN_MODEL_MAX]; // the coins
extern Object *boardResult2_StarModels[STAR_MODEL_MAX]; // the stars
extern Object *boardResult2_PlayerModels[4]; // the players, in the order of the ranking
extern Process *boardResult2_BankProcs[3]; // tasks of the bank
extern s32 boardResult2_CoinsLeft[4]; /* coins left to count */
extern s32 boardResult2_CoinTotal; // coins that still have to go to the bank
extern s32 boardResult2_CoinRoom; // coins that still fit into the bank; not used
extern s32 boardResult2_StarTotal; // stars of all players
extern s32 boardResult2_StarShown; // stars shown at the counter
extern s32 boardResult2_CounterEsp[3]; // pictures of the counter
extern s32 boardResult2_CounterGroup[3]; // numbers of the counter
extern s32 boardResult2_CounterAnim[1]; // picture of the digits
extern MBTrail *boardResult2_StarEffects[STAR_MODEL_MAX]; // effects around the stars
extern s32 boardResult2_PlayerStarsSave[4]; // stars of the players, put back at the end
extern GAMEMES boardResult2_BankMes[3]; // texts at the bank
extern omObjData *boardResult2_BankBounceObj; // lets the bank bounce
extern s32 boardResult2_RecordFaceGroup; // faces of the players
extern s32 boardResult2_RecordFaceAnim[4]; // pictures of the faces
extern s32 boardResult2_RecordNameGroup; // names of the players
extern s32 boardResult2_RecordNameAnim[4]; // pictures of the names
extern s32 boardResult2_RecordBoardGroup; // name of the board
extern s32 boardResult2_RecordBoardAnim; // its picture
extern s32 boardResult2_RecordCursorGroup; // the cursor behind a column
extern s32 boardResult2_RecordCursorAnim; // its picture
extern s32 boardResult2_RecordLengthGroup; // number of turns
extern s32 boardResult2_RecordLengthAnim; // its picture
extern s32 boardResult2_RecordArrowGroup; // the arrows
extern s32 boardResult2_RecordArrowAnim[2]; // their pictures
extern s32 boardResult2_RecordTitleGroup; // names of the rows
extern s32 boardResult2_RecordTitleAnim[12]; // their pictures
extern MBGuide *boardResult2_RecordGuide; // the guide who explains a row
extern s32 boardResult2_RecordWin[RECORD_MAX]; // windows with the numbers
extern u8 boardResult2_RecordText[RECORD_MAX + 1][4][8]; // numbers as text, by row and player
extern omObjData *boardResult2_ArrowObj; // object that moves the arrows
extern s32 boardResult2_RankNumLine[8]; // lines of the numbers
extern GAMEMES boardResult2_RankTitleMes; // title as sprites
extern s32 boardResult2_RankPlaceGroup; // numbers 1 to 4
extern s32 boardResult2_RankPlaceAnim[4]; // their pictures
extern s32 boardResult2_RankFaceBackEsp[4]; // background of the faces
extern s32 boardResult2_RankFaceEsp[4]; // faces
extern s32 boardResult2_RankStarGroup; // stars
extern s32 boardResult2_RankStarAnim; // their picture
extern s32 boardResult2_RankCoinGroup; // coins
extern s32 boardResult2_RankCoinAnim; // their picture
extern GAMEMES boardResult2_RankNumMes[8]; // numbers as sprites
extern s32 boardResult2_RankWin; // window below the ranking

void boardResult2_OvlEntry(void);
void boardResult2_ArrowsUpdate(omObjData *obj);
void boardResult2_RecordShow(void);
void boardResult2_PadSpaces(u8 *str);
void boardResult2_RecordCreate(void);
void boardResult2_RecordUpdate(void);
void boardResult2_RecordOpen(void);
void boardResult2_RecordMain(void);
void boardResult2_RecordClose(void);
void boardResult2_RankCreate(void);
void boardResult2_RankSlideIn(void);
void boardResult2_RankKill(void);
void boardResult2_RankDispOff(void);
void boardResult2_RankDispOn(void);
void boardResult2_CounterMain(void);
void boardResult2_StarCounterMain(void);
void boardResult2_CoinMain(omObjData *obj);
void boardResult2_CoinDropMain(omObjData *obj);
void boardResult2_StarCoinDropMain(omObjData *obj);
void boardResult2_StarMain(omObjData *obj);
void boardResult2_Wait(s32 num);
void boardResult2_BankScene(void);
void boardResult2_Main(void);
void boardResult2_Exit(omObjData *obj);
void boardResult2_QuitCheck(omObjData *obj);
void boardResult2_BankInit(void);
void boardResult2_BankKill(void);
void boardResult2_CameraInit(void);
void boardResult2_CameraKill(void);
void boardResult2_PlayerInit(void);
void boardResult2_PlayerWalkIn(void);
void boardResult2_BankBounce(omObjData *obj);

// Overlay entry: the results at the end of a board.
void boardResult2_OvlEntry(void) {
    s32 i;

    omInitObjMan(100, 80);
    if (GwSystem.current_board_index < 6) {
        _SetFlag(boardResult2_BoardFlagTbl[GwSystem.current_board_index]);
    }
    boardResult2_CoinTotal = 0;
    for (i = 0; i < 4; i++) {
        boardResult2_CoinsLeft[ORDER(i)] = gPlayers[ORDER(i)].coins;
        boardResult2_CoinTotal += boardResult2_CoinsLeft[ORDER(i)];
    }
    boardResult2_StarTotal = 0;
    for (i = 0; i < 4; i++) {
        boardResult2_StarTotal += gPlayers[ORDER(i)].stars + BONUS_STARS(ORDER(i));
    }
    boardResult2_StarShown = 0;
    boardResult2_CameraInit();
    HuWinInit();
    MBSprSetInit();
    MBModelInit();
    MBSprSlotInit();
    omAddPrcObj(boardResult2_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, boardResult2_QuitCheck);
}

// Lets the cursor flash and the arrows move to and fro.
void boardResult2_ArrowsUpdate(omObjData *obj) {
    obj->trans.x += 10.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
    HuSprColorSet(boardResult2_RecordCursorGroup, 0, 0x40, 0x40, (sindf(obj->trans.x) * 32.0f) + 223.0f);
    obj->trans.y += 20.0f;
    if (obj->trans.y >= 360.0f) {
        obj->trans.y -= 360.0f;
    }
    boardResult2_ArrowOfs[0] += sindf(obj->trans.y) * 0.75f;
    SprPosSet(boardResult2_RecordArrowGroup, 1, boardResult2_RecordArrowPos[0].x + boardResult2_ArrowOfs[0], boardResult2_RecordArrowPos[0].y);
    SprPosSet(boardResult2_RecordArrowGroup, 2, boardResult2_RecordArrowPos[1].x - boardResult2_ArrowOfs[0], boardResult2_RecordArrowPos[1].y);
}

// Shows the four rows that are chosen, with the text for the one under the cursor.
void boardResult2_RecordShow(void) {
    s32 i;
    s32 no;

    boardResult2_RecordUpdate();
    if (boardResult2_RecordTopRow == 0) {
        SprAttrSet(boardResult2_RecordArrowGroup, 1, HUSPR_ATTR_DISPOFF);
    } else {
        SprAttrReset(boardResult2_RecordArrowGroup, 1, HUSPR_ATTR_DISPOFF);
    }
    if (boardResult2_RecordTopRow == 8) {
        SprAttrSet(boardResult2_RecordArrowGroup, 2, HUSPR_ATTR_DISPOFF);
    } else {
        SprAttrReset(boardResult2_RecordArrowGroup, 2, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        SprAttrSet(boardResult2_RecordTitleGroup, i + 1, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        SprAttrReset(boardResult2_RecordTitleGroup, i + (s16)(boardResult2_RecordTopRow + 1), HUSPR_ATTR_DISPOFF);
        SprPosSet(boardResult2_RecordTitleGroup, i + (s16)(boardResult2_RecordTopRow + 1), boardResult2_RecordTitlePos[i].x / boardResult2_RecordTitleScale[i + boardResult2_RecordTopRow],
                  boardResult2_RecordTitlePos[i].y / boardResult2_RecordTitleScale[i + boardResult2_RecordTopRow]);
    }
    SprPosSet(boardResult2_RecordCursorGroup, 0, boardResult2_RecordCursorPos[boardResult2_RecordCursorRow].x, boardResult2_RecordCursorPos[boardResult2_RecordCursorRow].y);
    for (i = 0; i < RECORD_MAX; i++) {
        HuWinDispOff(boardResult2_RecordWin[i]);
    }
    for (i = 0; i < 4; i++) {
        no = i + boardResult2_RecordTopRow;
        no = (no == RECORD_MAX) ? 0 : no;
        HuWinDispOn(boardResult2_RecordWin[no]);
        HuWinPosSet(boardResult2_RecordWin[no], boardResult2_RecordNumPos[i].x, boardResult2_RecordNumPos[i].y);
    }
    HuWinMesClear(boardResult2_RecordGuide->winId);
    HuWinMesSpeedSet(boardResult2_RecordGuide->winId, 0);
    HuWinMesSet(boardResult2_RecordGuide->winId, boardResult2_RecordMesTbl[boardResult2_RecordTopRow + boardResult2_RecordCursorRow], -1, -1);
}

// Replaces spaces by the wide space of the font.
void boardResult2_PadSpaces(u8 *str) {
    for (; *str != 0; str++) {
        if (*str == 0x20) {
            *str = 0x1A;
        }
    }
}

// Writes the numbers of the record table.
void boardResult2_RecordCreate(void) {
    s32 row;
    s32 i;
    s32 j;

    for (row = 0; row < RECORD_MAX; row++) {
        switch (row) {
            case 0:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].stars);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
            case 1:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].coins);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
            case 2:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%4d", gPlayers[ORDER(i)].coins_total);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    for (j = 0; j < 4; j++) {
                        if (boardResult2_RecordText[row][i][j] == '-') {
                            boardResult2_RecordText[row][i][j] = '=';
                        }
                    }
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 4;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 3, 4);
                break;
            case 3:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].coins_max);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
            case 4:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].blue_spaces_landed_on);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
            case 5:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].red_spaces_landed_on);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
            case 6:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].happening_spaces_landed_on);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
            case 7:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].chance_spaces_landed_on);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
            case 8:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].bowser_spaces_landed_on);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
            case 9:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].battle_spaces_landed_on);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
            case 10:
                for (i = 0; i < 4; i++) {
                    sprintf((char *)boardResult2_RecordText[row][i], "%3d", gPlayers[ORDER(i)].item_spaces_landed_on);
                    boardResult2_PadSpaces(boardResult2_RecordText[row][i]);
                    HuWinInsertMesSet(boardResult2_RecordWin[row], (u32)boardResult2_RecordText[row][i], i);
                }
                HuWinData[boardResult2_RecordWin[row]].textX = 8;
                HuWinMesSet(boardResult2_RecordWin[row], 0x61B, 8, 4);
                break;
        }
    }
}

// Writes the row of the stars, or on the last pages the bank spaces, into the same window.
void boardResult2_RecordUpdate(void) {
    s32 i;

    if (boardResult2_RecordTopRow >= 4 && boardResult2_RecordTopRow < 6) {
        HuWinMesClear(boardResult2_RecordWin[0]);
        if (boardResult2_RecordTopRow == 5) {
            for (i = 0; i < 4; i++) {
                sprintf((char *)boardResult2_RecordText[0][i], "%3d", gPlayers[ORDER(i)].bank_spaces_landed_on);
                boardResult2_PadSpaces(boardResult2_RecordText[0][i]);
                HuWinInsertMesSet(boardResult2_RecordWin[0], (u32)boardResult2_RecordText[0][i], i);
            }
        } else {
            for (i = 0; i < 4; i++) {
                sprintf((char *)boardResult2_RecordText[0][i], "%3d", gPlayers[ORDER(i)].stars);
                boardResult2_PadSpaces(boardResult2_RecordText[0][i]);
                HuWinInsertMesSet(boardResult2_RecordWin[0], (u32)boardResult2_RecordText[0][i], i);
            }
        }
        HuWinData[boardResult2_RecordWin[0]].textX = 8;
        HuWinMesSet(boardResult2_RecordWin[0], 0x61B, 8, 4);
    }
}

// Creates the record table.
void boardResult2_RecordOpen(void) {
    s32 i;
    void *data;

    boardResult2_RecordFaceGroup = SprCreate(5, 5);
    SprPosSet(boardResult2_RecordFaceGroup, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(boardResult2_RecordFaceFile[gPlayers[ORDER(i)].character]);
        boardResult2_RecordFaceAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(boardResult2_RecordFaceGroup, i + 1, boardResult2_RecordFaceAnim[i], 0);
        HuSprAnmModeSet(boardResult2_RecordFaceGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(boardResult2_RecordFaceGroup, i + 1, 0x10);
        SprAttrSet(boardResult2_RecordFaceGroup, i + 1, HUSPR_ATTR_XLU);
        SprPosSet(boardResult2_RecordFaceGroup, i + 1, boardResult2_RecordFacePos[i].x, boardResult2_RecordFacePos[i].y);
    }
    boardResult2_RecordNameGroup = SprCreate(5, 5);
    SprPosSet(boardResult2_RecordNameGroup, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(boardResult2_RecordNameFile[gPlayers[ORDER(i)].character]);
        boardResult2_RecordNameAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(boardResult2_RecordNameGroup, i + 1, boardResult2_RecordNameAnim[i], 0);
        HuSprAnmModeSet(boardResult2_RecordNameGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(boardResult2_RecordNameGroup, i + 1, 0x10);
        SprAttrSet(boardResult2_RecordNameGroup, i + 1, HUSPR_ATTR_XLU);
        SprPosSet(boardResult2_RecordNameGroup, i + 1, boardResult2_RecordNamePos[i].x, boardResult2_RecordNamePos[i].y);
    }
    boardResult2_RecordBoardGroup = SprCreate(1, 5);
    SprPosSet(boardResult2_RecordBoardGroup, 0, 0, 0);
    data = DataRead(boardResult2_RecordBoardFile[GwSystem.current_board_index]);
    boardResult2_RecordBoardAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(boardResult2_RecordBoardGroup, 0, boardResult2_RecordBoardAnim, 0);
    HuSprAnmModeSet(boardResult2_RecordBoardGroup, 0, HUSPR_ANM_FRAMES);
    SprPrioSet(boardResult2_RecordBoardGroup, 0, 0x10);
    SprAttrSet(boardResult2_RecordBoardGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(boardResult2_RecordBoardGroup, 0, boardResult2_RecordBoardPos[0].x, boardResult2_RecordBoardPos[0].y);
    SprScaleSet(boardResult2_RecordBoardGroup, 0, 1.0f, 0.8f);
    boardResult2_RecordLengthGroup = SprCreate(1, 5);
    SprPosSet(boardResult2_RecordLengthGroup, 0, 0, 0);
    data = DataRead(boardResult2_RecordLengthFile[GwSystem.current_game_length]);
    boardResult2_RecordLengthAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(boardResult2_RecordLengthGroup, 0, boardResult2_RecordLengthAnim, 0);
    HuSprAnmModeSet(boardResult2_RecordLengthGroup, 0, HUSPR_ANM_FRAMES);
    SprPrioSet(boardResult2_RecordLengthGroup, 0, 0x10);
    SprAttrSet(boardResult2_RecordLengthGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(boardResult2_RecordLengthGroup, 0, boardResult2_RecordLengthPos[0].x, boardResult2_RecordLengthPos[0].y);
    HuSprColorSet(boardResult2_RecordLengthGroup, 0, 0xFF, 0xFF, 0xFF);
    boardResult2_RecordCursorGroup = SprCreate(1, 5);
    SprPosSet(boardResult2_RecordCursorGroup, 0, 0, 0);
    data = DataRead(0xA0118);
    boardResult2_RecordCursorAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(boardResult2_RecordCursorGroup, 0, boardResult2_RecordCursorAnim, 0);
    HuSprAnmModeSet(boardResult2_RecordCursorGroup, 0, HUSPR_ANM_FRAMES);
    SprPrioSet(boardResult2_RecordCursorGroup, 0, 0x8000);
    SprAttrSet(boardResult2_RecordCursorGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(boardResult2_RecordCursorGroup, 0, boardResult2_RecordCursorPos[boardResult2_RecordCursorRow].x, boardResult2_RecordCursorPos[boardResult2_RecordCursorRow].y);
    HuSprColorSet(boardResult2_RecordCursorGroup, 0, 0x40, 0x40, 0x80);
    boardResult2_ArrowObj = omAddObj(0x1000, 0, 0, -1, boardResult2_ArrowsUpdate);
    boardResult2_ArrowObj->trans.x = 0.0f;
    boardResult2_ArrowObj->trans.y = 0.0f;
    boardResult2_ArrowOfs[0] = boardResult2_ArrowOfs[1] = boardResult2_ArrowObj->trans.y;
    boardResult2_RecordArrowGroup = SprCreate(3, 5);
    SprPosSet(boardResult2_RecordArrowGroup, 0, 0, 0);
    for (i = 0; i < 2; i++) {
        data = DataRead(boardResult2_RecordArrowFile[i]);
        boardResult2_RecordArrowAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(boardResult2_RecordArrowGroup, i + 1, boardResult2_RecordArrowAnim[i], 0);
        HuSprAnmModeSet(boardResult2_RecordArrowGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(boardResult2_RecordArrowGroup, i + 1, 0x10);
        SprAttrSet(boardResult2_RecordArrowGroup, i + 1, HUSPR_ATTR_XLU);
        SprPosSet(boardResult2_RecordArrowGroup, i + 1, boardResult2_RecordArrowPos[i].x, boardResult2_RecordArrowPos[i].y);
        HuSprColorSet(boardResult2_RecordArrowGroup, i + 1, 0xFF, 0, 0);
    }
    boardResult2_RecordTitleGroup = SprCreate(13, 5);
    SprPosSet(boardResult2_RecordTitleGroup, 0, 0, 0);
    for (i = 0; i < 12; i++) {
        data = DataRead(boardResult2_RecordTitleFile[i]);
        boardResult2_RecordTitleAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(boardResult2_RecordTitleGroup, i + 1, boardResult2_RecordTitleAnim[i], 0);
        HuSprAnmModeSet(boardResult2_RecordTitleGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(boardResult2_RecordTitleGroup, i + 1, 0xF);
        SprAttrSet(boardResult2_RecordTitleGroup, i + 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(boardResult2_RecordTitleGroup, i + 1, boardResult2_RecordTitlePos[0].x, boardResult2_RecordTitlePos[0].y);
        SprScaleSet(boardResult2_RecordTitleGroup, i + 1, boardResult2_RecordTitleScale[i], boardResult2_RecordTitleScale[i]);
        HuSprAnmSpeedSet(boardResult2_RecordTitleGroup, i + 1, 0.0f);
    }
    for (i = 0; i < RECORD_MAX; i++) {
        boardResult2_RecordWin[i] = MBWinBlankCharCreate(boardResult2_RecordNumPos[0].x, boardResult2_RecordNumPos[0].y, 4, 6);
        HuWinPriSet(boardResult2_RecordWin[i], 0x1000);
        HuWinMesSpeedSet(boardResult2_RecordWin[i], 0);
        HuWinBGTPLvlSet(boardResult2_RecordWin[i], 0);
        HuWinData[boardResult2_RecordWin[i]].spaceY = 8;
        HuWinAttrChange(boardResult2_RecordWin[i], 0, WIN_ATTR_ALT_DIGITS);
        HuWinDispOff(boardResult2_RecordWin[i]);
    }
    boardResult2_RecordCreate();
    if (GwSystem.current_board_index == 5) {
        GwSystem.current_board_index = 9;
    }
    boardResult2_RecordGuide = MBGuideCreate(NULL, 0);
    if (GwSystem.current_board_index == 9) {
        GwSystem.current_board_index = 5;
    }
    HuWinStyledDispOn(boardResult2_RecordGuide->winId);
    HuWinStyledPriSet(boardResult2_RecordGuide->winId, 0x1000);
    boardResult2_RecordShow();
    boardResult2_RecordGuide->obj->scale.x = boardResult2_RecordGuide->obj->scale.y = boardResult2_RecordGuide->obj->scale.z = 0.1f;
}

// Moves through the record table with left and right until START.
void boardResult2_RecordMain(void) {
    s32 i;

    HuPrcSleep(2);
    while (TRUE) {
        for (i = 0; i < 4; i++) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                continue;
            }
            if (ContBtnDown[gPlayers[i].port] & START_BUTTON) {
                break;
            }
            if (ContBtnRep[gPlayers[i].port] & L_JPAD) {
                if (boardResult2_RecordCursorRow != 0) {
                    boardResult2_RecordCursorRow--;
                    boardResult2_RecordShow();
                } else if (boardResult2_RecordTopRow != 0) {
                    boardResult2_RecordTopRow--;
                    boardResult2_RecordShow();
                }
                i = 4;
                break;
            }
            if (ContBtnRep[gPlayers[i].port] & R_JPAD) {
                if (boardResult2_RecordCursorRow < 3) {
                    boardResult2_RecordCursorRow++;
                    boardResult2_RecordShow();
                } else if (boardResult2_RecordTopRow < 8) {
                    boardResult2_RecordTopRow++;
                    boardResult2_RecordShow();
                }
                i = 4;
                break;
            }
        }
        if (i != 4) {
            break;
        }
        HuPrcVSleep();
    }
}

// Removes the record table.
void boardResult2_RecordClose(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        SprAnimKill(boardResult2_RecordNameAnim[i]);
        SprAnimKill(boardResult2_RecordFaceAnim[i]);
    }
    SprKill(boardResult2_RecordFaceGroup);
    SprKill(boardResult2_RecordNameGroup);
    SprAnimKill(boardResult2_RecordBoardAnim);
    SprKill(boardResult2_RecordBoardGroup);
    SprAnimKill(boardResult2_RecordLengthAnim);
    SprKill(boardResult2_RecordLengthGroup);
    SprAnimKill(boardResult2_RecordCursorAnim);
    SprKill(boardResult2_RecordCursorGroup);
    omDelObj(boardResult2_ArrowObj);
    for (i = 0; i < 2; i++) {
        SprAnimKill(boardResult2_RecordArrowAnim[i]);
    }
    SprKill(boardResult2_RecordArrowGroup);
    for (i = 0; i < 12; i++) {
        SprAnimKill(boardResult2_RecordTitleAnim[i]);
    }
    SprKill(boardResult2_RecordTitleGroup);
    for (i = 0; i < RECORD_MAX; i++) {
        HuWinKill(boardResult2_RecordWin[i]);
    }
    MBGuideKill(boardResult2_RecordGuide);
}

// Text that the tables of this overlay point to
const char boardResult2_Str_RESULTS[] = "RESULTS";

// Creates the table with stars and coins.
void boardResult2_RankCreate(void) {
    char text[16];
    s16 size[2];
    s32 i;
    s32 prio;
    void *data;

    boardResult2_RankPlaceGroup = SprCreate(5, 5);
    SprPosSet(boardResult2_RankPlaceGroup, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(0xA0000 | (i + 0xD1));
        boardResult2_RankPlaceAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(boardResult2_RankPlaceGroup, i + 1, boardResult2_RankPlaceAnim[i], 0);
        HuSprAnmModeSet(boardResult2_RankPlaceGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(boardResult2_RankPlaceGroup, i + 1, 0x10);
        SprAttrSet(boardResult2_RankPlaceGroup, i + 1, HUSPR_ATTR_XLU);
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(boardResult2_RankPlaceGroup, i + 1, boardResult2_RankPlacePosA[i].x + boardResult2_RankSlideX[i], boardResult2_RankPlacePosA[i].y);
        } else {
            SprPosSet(boardResult2_RankPlaceGroup, i + 1, boardResult2_RankPlacePosB[i].x + boardResult2_RankSlideX[i], boardResult2_RankPlacePosB[i].y);
        }
    }
    for (i = 0; i < 4; i++) {
        prio = 0x10;
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            boardResult2_RankFaceEsp[i] = MBSprSlotCreate(boardResult2_RankFaceFile[gPlayers[ORDER(i)].character], prio, boardResult2_RankFacePosA[i].x + boardResult2_RankSlideX[i], boardResult2_RankFacePosA[i].y);
        } else {
            boardResult2_RankFaceEsp[i] = MBSprSlotCreate(boardResult2_RankFaceFile[gPlayers[ORDER(i)].character], prio, boardResult2_RankFacePosB[i].x + boardResult2_RankSlideX[i], boardResult2_RankFacePosB[i].y);
        }
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            boardResult2_RankFaceBackEsp[i] = MBSprSlotCreate(0xA010E, prio + 1, boardResult2_RankFacePosA[i].x + boardResult2_RankSlideX[i], boardResult2_RankFacePosA[i].y);
        } else {
            boardResult2_RankFaceBackEsp[i] = MBSprSlotCreate(0xA010E, prio + 1, boardResult2_RankFacePosB[i].x + boardResult2_RankSlideX[i], boardResult2_RankFacePosB[i].y);
        }
        MBSprSlotScaleSet(boardResult2_RankFaceBackEsp[i], 0.5f, 0.5f);
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        boardResult2_RankStarGroup = SprCreate(5, 5);
        SprPosSet(boardResult2_RankStarGroup, 0, 0, 0);
        data = DataRead(0xA0011);
        boardResult2_RankStarAnim = SprAnimRead(data);
        DataClose(data);
        for (i = 0; i < 4; i++) {
            SprAnimSet(boardResult2_RankStarGroup, i + 1, boardResult2_RankStarAnim, 0);
            HuSprAnmModeSet(boardResult2_RankStarGroup, i + 1, HUSPR_ANM_FRAMES);
            SprPrioSet(boardResult2_RankStarGroup, i + 1, 0x10);
            SprAttrSet(boardResult2_RankStarGroup, i + 1, HUSPR_ATTR_XLU);
            SprPosSet(boardResult2_RankStarGroup, i + 1, boardResult2_RankStarPos[i].x + boardResult2_RankSlideX[i], boardResult2_RankStarPos[i].y);
            HuSprAnmSpeedSet(boardResult2_RankStarGroup, i + 1, 0.0f);
        }
    }
    boardResult2_RankCoinGroup = SprCreate(5, 5);
    SprPosSet(boardResult2_RankCoinGroup, 0, 0, 0);
    data = DataRead(0xA0010);
    boardResult2_RankCoinAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        SprAnimSet(boardResult2_RankCoinGroup, i + 1, boardResult2_RankCoinAnim, 0);
        HuSprAnmModeSet(boardResult2_RankCoinGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(boardResult2_RankCoinGroup, i + 1, 0x10);
        SprAttrSet(boardResult2_RankCoinGroup, i + 1, HUSPR_ATTR_XLU);
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(boardResult2_RankCoinGroup, i + 1, boardResult2_RankCoinPosA[i].x + boardResult2_RankSlideX[i], boardResult2_RankCoinPosA[i].y);
        } else {
            SprPosSet(boardResult2_RankCoinGroup, i + 1, boardResult2_RankCoinPosB[i].x + boardResult2_RankSlideX[i], boardResult2_RankCoinPosB[i].y);
        }
        HuSprAnmSpeedSet(boardResult2_RankCoinGroup, i + 1, 0.0f);
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        for (i = 0; i < 8; i++) {
            if (i < 4) {
                if (gPlayers[ORDER(i)].stars + BONUS_STARS(ORDER(i)) >= 10) {
                    sprintf((char *)text, "%d", gPlayers[ORDER(i)].stars + BONUS_STARS(ORDER(i)));
                } else {
                    sprintf((char *)text, "X%d", gPlayers[ORDER(i)].stars + BONUS_STARS(ORDER(i)));
                }
            } else {
                if (gPlayers[ORDER(i - 4)].coins >= 100) {
                    sprintf((char *)text, "%d", gPlayers[ORDER(i - 4)].coins);
                } else {
                    sprintf((char *)text, "X%2d", gPlayers[ORDER(i - 4)].coins);
                }
            }
            boardResult2_RankNumLine[i] = GMesStrCreateFirst(&boardResult2_RankNumMes[i], text, 0, 0, -1);
            SprPosSet(boardResult2_RankNumMes[i].strGId[boardResult2_RankNumLine[i]], 0, boardResult2_RankNumPosA[i].x + boardResult2_RankSlideX[i % 4], boardResult2_RankNumPosA[i].y);
        }
    } else {
        for (i = 4; i < 8; i++) {
            if (gPlayers[ORDER(i - 4)].coins >= 100) {
                sprintf((char *)text, "%d", gPlayers[ORDER(i - 4)].coins);
            } else {
                sprintf((char *)text, "X%2d", gPlayers[ORDER(i - 4)].coins);
            }
            boardResult2_RankNumLine[i] = GMesStrCreateFirst(&boardResult2_RankNumMes[i], text, 0, 0, -1);
            SprPosSet(boardResult2_RankNumMes[i].strGId[boardResult2_RankNumLine[i]], 0, boardResult2_RankNumPosB[i].x + boardResult2_RankSlideX[i % 4], boardResult2_RankNumPosB[i].y);
        }
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        HuWinMesMaxSizeGet(1, size, 0x619);
        boardResult2_RankWin = MBWinBlankCreate(0x46, 0xD0, size[0], size[1]);
        HuWinBGTPLvlSet(boardResult2_RankWin, 0);
        HuWinMesSpeedSet(boardResult2_RankWin, 0);
        HuWinMesSet(boardResult2_RankWin, 0x619, -1, -1);
    } else {
        HuWinMesMaxSizeGet(1, size, 0x61A);
        boardResult2_RankWin = MBWinBlankCreate(0x82, 0xD0, size[0], size[1]);
        HuWinBGTPLvlSet(boardResult2_RankWin, 0);
        HuWinMesSpeedSet(boardResult2_RankWin, 0);
        HuWinMesSet(boardResult2_RankWin, 0x61A, -1, -1);
    }
    HuPrcVSleep();
    HuWinDispOff(boardResult2_RankWin);
}

// The rows of the table slide in one after another.
void boardResult2_RankSlideIn(void) {
    s32 i;
    s32 done;

    while (TRUE) {
        done = 0;
        for (i = 0; i < 4; i++) {
            boardResult2_RankSlideX[i] -= 16;
            if (boardResult2_RankSlideX[i] <= 0) {
                done++;
                boardResult2_RankSlideX[i] = 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                SprPosSet(boardResult2_RankPlaceGroup, i + 1, boardResult2_RankPlacePosA[i].x + boardResult2_RankSlideX[i], boardResult2_RankPlacePosA[i].y);
            } else {
                SprPosSet(boardResult2_RankPlaceGroup, i + 1, boardResult2_RankPlacePosB[i].x + boardResult2_RankSlideX[i], boardResult2_RankPlacePosB[i].y);
            }
        }
        for (i = 0; i < 4; i++) {
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                MBSprSlotPosSet(boardResult2_RankFaceEsp[i], boardResult2_RankFacePosA[i].x + boardResult2_RankSlideX[i], boardResult2_RankFacePosA[i].y);
            } else {
                MBSprSlotPosSet(boardResult2_RankFaceEsp[i], boardResult2_RankFacePosB[i].x + boardResult2_RankSlideX[i], boardResult2_RankFacePosB[i].y);
            }
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                MBSprSlotPosSet(boardResult2_RankFaceBackEsp[i], boardResult2_RankFacePosA[i].x + boardResult2_RankSlideX[i], boardResult2_RankFacePosA[i].y);
            } else {
                MBSprSlotPosSet(boardResult2_RankFaceBackEsp[i], boardResult2_RankFacePosB[i].x + boardResult2_RankSlideX[i], boardResult2_RankFacePosB[i].y);
            }
        }
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            for (i = 0; i < 4; i++) {
                SprPosSet(boardResult2_RankStarGroup, i + 1, boardResult2_RankStarPos[i].x + boardResult2_RankSlideX[i], boardResult2_RankStarPos[i].y);
            }
        }
        for (i = 0; i < 4; i++) {
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                SprPosSet(boardResult2_RankCoinGroup, i + 1, boardResult2_RankCoinPosA[i].x + boardResult2_RankSlideX[i], boardResult2_RankCoinPosA[i].y);
            } else {
                SprPosSet(boardResult2_RankCoinGroup, i + 1, boardResult2_RankCoinPosB[i].x + boardResult2_RankSlideX[i], boardResult2_RankCoinPosB[i].y);
            }
        }
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            for (i = 0; i < 8; i++) {
                SprPosSet(boardResult2_RankNumMes[i].strGId[boardResult2_RankNumLine[i]], 0, boardResult2_RankNumPosA[i].x + boardResult2_RankSlideX[i % 4], boardResult2_RankNumPosA[i].y);
            }
        } else {
            for (i = 4; i < 8; i++) {
                SprPosSet(boardResult2_RankNumMes[i].strGId[boardResult2_RankNumLine[i]], 0, boardResult2_RankNumPosB[i].x + boardResult2_RankSlideX[i % 4], boardResult2_RankNumPosB[i].y);
            }
        }
        if (done == 4) {
            break;
        }
        HuPrcVSleep();
    }
}

// Removes the table.
void boardResult2_RankKill(void) {
    s32 i;

    GMesKillAllSpr(&boardResult2_RankTitleMes);
    for (i = 0; i < 4; i++) {
        SprAnimKill(boardResult2_RankPlaceAnim[i]);
        MBSprSlotKill(boardResult2_RankFaceEsp[i]);
        MBSprSlotKill(boardResult2_RankFaceBackEsp[i]);
    }
    SprKill(boardResult2_RankPlaceGroup);
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        SprAnimKill(boardResult2_RankStarAnim);
        SprKill(boardResult2_RankStarGroup);
    }
    SprAnimKill(boardResult2_RankCoinAnim);
    SprKill(boardResult2_RankCoinGroup);
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        for (i = 0; i < 8; i++) {
            GMesKillAllSpr(&boardResult2_RankNumMes[i]);
        }
    } else {
        for (i = 4; i < 8; i++) {
            GMesKillAllSpr(&boardResult2_RankNumMes[i]);
        }
    }
    HuWinKill(boardResult2_RankWin);
}

// Moves the table off the screen while the records are shown.
void boardResult2_RankDispOff(void) {
    s32 i;
    s32 x;

    x = 320;
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        SprPosSet(boardResult2_RankTitleMes.strGId[0], 0, boardResult2_RankTitlePos[0].x + x, boardResult2_RankTitlePos[0].y);
        SprPosSet(boardResult2_RankPlaceGroup, 0, x, 0);
        for (i = 0; i < 4; i++) {
            MBSprSlotPosSet(boardResult2_RankFaceEsp[i], boardResult2_RankFacePosA[i].x + x, boardResult2_RankFacePosA[i].y);
            MBSprSlotPosSet(boardResult2_RankFaceBackEsp[i], boardResult2_RankFacePosA[i].x + x, boardResult2_RankFacePosA[i].y);
        }
        SprPosSet(boardResult2_RankStarGroup, 0, x, 0);
        SprPosSet(boardResult2_RankCoinGroup, 0, x, 0);
        for (i = 0; i < 8; i++) {
            SprPosSet(boardResult2_RankNumMes[i].strGId[0], 0, boardResult2_RankNumPosA[i].x + x, boardResult2_RankNumPosA[i].y);
        }
    } else {
        SprPosSet(boardResult2_RankTitleMes.strGId[0], 0, boardResult2_RankTitlePos[0].x + x, boardResult2_RankTitlePos[0].y);
        SprPosSet(boardResult2_RankPlaceGroup, 0, x, 0);
        for (i = 0; i < 4; i++) {
            MBSprSlotPosSet(boardResult2_RankFaceEsp[i], boardResult2_RankFacePosB[i].x + x, boardResult2_RankFacePosB[i].y);
            MBSprSlotPosSet(boardResult2_RankFaceBackEsp[i], boardResult2_RankFacePosB[i].x + x, boardResult2_RankFacePosB[i].y);
        }
        SprPosSet(boardResult2_RankCoinGroup, 0, x, 0);
        for (i = 4; i < 8; i++) {
            SprPosSet(boardResult2_RankNumMes[i].strGId[0], 0, boardResult2_RankNumPosB[i].x + x, boardResult2_RankNumPosB[i].y);
        }
    }
    HuWinKill(boardResult2_RankWin);
}

// Puts the table back.
void boardResult2_RankDispOn(void) {
    s16 size[2];
    s32 i;
    s32 x;

    x = 0;
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        SprPosSet(boardResult2_RankTitleMes.strGId[0], 0, boardResult2_RankTitlePos[0].x + x, boardResult2_RankTitlePos[0].y);
        SprPosSet(boardResult2_RankPlaceGroup, 0, x, 0);
        for (i = 0; i < 4; i++) {
            MBSprSlotPosSet(boardResult2_RankFaceEsp[i], boardResult2_RankFacePosA[i].x + x, boardResult2_RankFacePosA[i].y);
            MBSprSlotPosSet(boardResult2_RankFaceBackEsp[i], boardResult2_RankFacePosA[i].x + x, boardResult2_RankFacePosA[i].y);
        }
        SprPosSet(boardResult2_RankStarGroup, 0, x, 0);
        SprPosSet(boardResult2_RankCoinGroup, 0, x, 0);
        for (i = 0; i < 8; i++) {
            SprPosSet(boardResult2_RankNumMes[i].strGId[0], 0, boardResult2_RankNumPosA[i].x + x, boardResult2_RankNumPosA[i].y);
        }
    } else {
        SprPosSet(boardResult2_RankTitleMes.strGId[0], 0, boardResult2_RankTitlePos[0].x + x, boardResult2_RankTitlePos[0].y);
        SprPosSet(boardResult2_RankPlaceGroup, 0, x, 0);
        for (i = 0; i < 4; i++) {
            MBSprSlotPosSet(boardResult2_RankFaceEsp[i], boardResult2_RankFacePosB[i].x + x, boardResult2_RankFacePosB[i].y);
            MBSprSlotPosSet(boardResult2_RankFaceBackEsp[i], boardResult2_RankFacePosB[i].x + x, boardResult2_RankFacePosB[i].y);
        }
        SprPosSet(boardResult2_RankCoinGroup, 0, x, 0);
        for (i = 4; i < 8; i++) {
            SprPosSet(boardResult2_RankNumMes[i].strGId[0], 0, boardResult2_RankNumPosB[i].x + x, boardResult2_RankNumPosB[i].y);
        }
    }
    HuWinMesMaxSizeGet(1, size, 0x619);
    boardResult2_RankWin = MBWinBlankCreate(0x46, 0xD0, size[0], size[1]);
    HuWinBGTPLvlSet(boardResult2_RankWin, 0);
    HuWinMesSpeedSet(boardResult2_RankWin, 0);
    HuWinMesSet(boardResult2_RankWin, 0x619, -1, -1);
}

// Shows the coins of the bank (counter 0) or the coins for the stars (counter 2).
void boardResult2_CounterMain(void) {
    u8 text[8];
    s32 i;
    s32 found;
    s32 coins;
    s32 no;

    no = (s32)HuPrcCurrentGet()->user_data;
    while (TRUE) {
        coins = (no == 0) ? GwCommon.totalCoins : boardResult2_StarCoins;
        found = 0;
        sprintf((char *)text, "%5d", coins);
        for (i = 0; i < 5; i++) {
            HuSprAnmModeSet(boardResult2_CounterGroup[no], i, HUSPR_ANM_FRAMES);
            if (found == 0 && text[i] == ' ' && i != 4) {
                HuSprAnmSet(boardResult2_CounterGroup[no], i, 0, 0);
                SprAttrSet(boardResult2_CounterGroup[no], i, HUSPR_ATTR_DISPOFF);
            } else {
                found = 1;
                HuSprAnmSet(boardResult2_CounterGroup[no], i, text[i] - '0', 0);
                SprAttrReset(boardResult2_CounterGroup[no], i, HUSPR_ATTR_DISPOFF);
            }
        }
        HuPrcVSleep();
    }
}

// Shows the number of stars (counter 1).
void boardResult2_StarCounterMain(void) {
    u8 text[8];
    s32 i;
    s32 found;

    while (TRUE) {
        found = 0;
        sprintf((char *)text, "%5d", boardResult2_StarShown);
        for (i = 0; i < 5; i++) {
            HuSprAnmModeSet(boardResult2_CounterGroup[1], i, HUSPR_ANM_FRAMES);
            if (found == 0 && text[i] == ' ' && i != 4) {
                HuSprAnmSet(boardResult2_CounterGroup[1], i, 0, 0);
                SprAttrSet(boardResult2_CounterGroup[1], i, HUSPR_ATTR_DISPOFF);
            } else {
                found = 1;
                HuSprAnmSet(boardResult2_CounterGroup[1], i, text[i] - '0', 0);
                SprAttrReset(boardResult2_CounterGroup[1], i, HUSPR_ATTR_DISPOFF);
            }
        }
        HuPrcVSleep();
    }
}

// A coin falls into the bank or flies out of it.
void boardResult2_CoinMain(omObjData *obj) {
    boardResult2_CoinModels[obj->work[0]]->rot.x = sindf(obj->rot.y);
    boardResult2_CoinModels[obj->work[0]]->rot.z = cosdf(obj->rot.y);
    obj->rot.y += obj->trans.y;
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (obj->trans.z < 0.0f) {
        boardResult2_CoinModels[obj->work[0]]->coords.y += 15.0f;
        if (boardResult2_CoinModels[obj->work[0]]->coords.y >= 35.0f) {
            if (obj->work[2] == 1) {
                obj->trans.x -= 2.0f;
            } else if (obj->work[2] == 2) {
                obj->trans.x += 2.0f;
            }
        }
    } else {
        boardResult2_CoinModels[obj->work[0]]->coords.y -= 15.0f;
        if (obj->trans.x > boardResult2_CoinBankPos[0].x) {
            obj->trans.x -= 2.0f;
            if (obj->trans.x < boardResult2_CoinBankPos[0].x) {
                obj->trans.x = boardResult2_CoinBankPos[0].x;
            }
        } else if (obj->trans.x < boardResult2_CoinBankPos[0].x) {
            obj->trans.x += 2.0f;
            if (obj->trans.x > boardResult2_CoinBankPos[0].x) {
                obj->trans.x = boardResult2_CoinBankPos[0].x;
            }
        }
    }
    boardResult2_CoinModels[obj->work[0]]->coords.x = obj->trans.x;
    if (boardResult2_CoinModels[obj->work[0]]->coords.y == 430.0f && obj->trans.z <= 0.0f) {
        GwCommon.totalCoins = (s32)obj->trans.z + GwCommon.totalCoins;
        if (boardResult2_CoinSeCount >= 3) {
            HuAudFXPlay(0x33C);
            boardResult2_CoinSeCount -= 3;
        } else {
            boardResult2_CoinSeCount += 2;
        }
    }
    if (boardResult2_CoinModels[obj->work[0]]->coords.y <= 280.0f || boardResult2_CoinModels[obj->work[0]]->coords.y >= 580.0f) {
        if (obj->trans.z > 0.0f) {
            GwCommon.totalCoins = (s32)obj->trans.z + GwCommon.totalCoins;
            if (GwCommon.totalCoins > COINS_MAX) {
                GwCommon.totalCoins = COINS_MAX;
            }
            if (boardResult2_CoinSeCount >= 3) {
                HuAudFXPlay(9);
                boardResult2_CoinSeCount -= 3;
            } else {
                boardResult2_CoinSeCount += 2;
            }
        }
        boardResult2_CoinModels[obj->work[0]]->coords.y = boardResult2_CoinBankPos[0].y;
        if (boardResult2_BankBounceObj == NULL) {
            boardResult2_BankBounceObj = omAddObj(0x1000, 0, 0, -1, boardResult2_BankBounce);
            boardResult2_BankBounceObj->scale.x = 0.05f;
            boardResult2_BankBounceObj->scale.y = 0.05f;
            boardResult2_BankBounceObj->scale.z = 0.05f;
            boardResult2_BankBounceObj->work[0] = 0;
            boardResult2_BankBounceObj->work[1] = boardResult2_BankBounceObj->work[2] = 3;
        }
        omDelObj(obj);
    }
}

// Drops the coins of all players, one player after the other.
void boardResult2_CoinDropMain(omObjData *obj) {
    omObjData *coin;
    s32 no;
    s32 num;
    s32 i;

    no = obj->work[0];
    num = 0;
    if (obj->scale.x >= 1.0f) {
        while (TRUE) {
            if (no >= 4) {
                if (boardResult2_CoinTotal > 0) {
                    boardResult2_CoinTotal--;
                    num++;
                }
                if (boardResult2_CoinTotal == 0) {
                    break;
                }
            } else {
                if (boardResult2_CoinsLeft[ORDER(no)] > 0) {
                    boardResult2_CoinsLeft[ORDER(no)]--;
                    gPlayers[ORDER(no)].coins--;
                    num++;
                }
                no = (no + 1) & 3;
                for (i = 0; i < 4; i++) {
                    if (boardResult2_CoinsLeft[ORDER(i)] > 0) {
                        break;
                    }
                }
                if (i == 4) {
                    break;
                }
            }
            if (obj->scale.x < num + 1.0f) {
                obj->scale.x -= num;
                break;
            }
        }
    }
    obj->scale.x += obj->trans.x;
    obj->work[0] = no;
    if (num != 0) {
        for (no = 1; num != 0 && no != 0; no--) {
            coin = omAddObj(0x1000, 0, 0, -1, boardResult2_CoinMain);
            coin->rot.y = rand8();
            coin->trans.y = 20.0f;
            coin->work[2] = rand8() % 3;
            coin->work[0] = boardResult2_CoinDropNo;
            coin->trans.x = boardResult2_CoinBankPos[coin->work[2]].x;
            coin->trans.z = num;
            coin->scale.z = 3.0f;
            if (obj->work[0] == 5) {
                boardResult2_CoinModels[boardResult2_CoinDropNo]->coords.y = 0.0f;
                coin->trans.z = -coin->trans.z;
                coin->trans.x = boardResult2_CoinBankPos[0].x;
            }
            boardResult2_CoinDropNo = (boardResult2_CoinDropNo + 1) % COIN_MODEL_MAX;
            num--;
        }
    } else {
        boardResult2_CoinSeCount += 2;
    }
    if (obj->work[0] >= 4) {
        if (boardResult2_CoinTotal == 0) {
            omDelObj(obj);
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (boardResult2_CoinsLeft[ORDER(i)] > 0) {
                break;
            }
        }
        if (i == 4) {
            omDelObj(obj);
        }
    }
}

// Drops the coins for the stars.
void boardResult2_StarCoinDropMain(omObjData *obj) {
    omObjData *coin;
    s32 num;
    s32 left;

    num = 0;
    while (boardResult2_CoinTotal != 0) {
        num++;
        boardResult2_CoinTotal--;
        if (obj->scale.x < num + 1.0f) {
            obj->scale.x -= num;
            break;
        }
    }
    obj->scale.x += obj->trans.x;
    if (num != 0) {
        for (left = 1; num != 0 && left != 0; left--) {
            coin = omAddObj(0x1000, 0, 0, -1, boardResult2_CoinMain);
            coin->rot.y = rand8();
            coin->trans.y = 20.0f;
            coin->work[2] = rand8() % 3;
            coin->work[0] = boardResult2_CoinDropNo;
            coin->trans.x = boardResult2_CoinBankPos[coin->work[2]].x;
            coin->trans.z = num;
            coin->scale.z = 3.0f;
            boardResult2_CoinDropNo = (boardResult2_CoinDropNo + 1) % COIN_MODEL_MAX;
            num--;
        }
    } else {
        boardResult2_CoinSeCount += 2;
    }
    if (boardResult2_CoinTotal == 0) {
        omDelObj(obj);
    }
}

// A star flies from a player to the middle and is counted.
void boardResult2_StarMain(omObjData *obj) {
    boardResult2_StarModels[obj->work[0]]->coords.x = obj->trans.x;
    boardResult2_StarModels[obj->work[0]]->coords.y = obj->trans.y;
    boardResult2_StarModels[obj->work[0]]->coords.z = obj->trans.z;
    boardResult2_StarModels[obj->work[0]]->rot.x = sindf(-obj->rot.y * 2.0f);
    boardResult2_StarModels[obj->work[0]]->rot.z = cosdf(-obj->rot.y * 2.0f);
    obj->trans.x += obj->scale.x;
    obj->trans.y += obj->scale.y;
    obj->trans.z += obj->scale.z;
    obj->work[1]++;
    obj->rot.y += 10.0f;
    obj->rot.x -= 1.25f;
    if (obj->rot.x < 0.0f) {
        obj->rot.x = 0.0f;
    }
    obj->trans.y -= 1.25f;
    if (--obj->work[2] == 0) {
        boardResult2_StarShown++;
        if (boardResult2_StarShown >= 1000) {
            boardResult2_StarShown = 999;
        }
        boardResult2_StarModels[obj->work[0]]->coords.y = boardResult2_CoinBankPos[0].y + 1000.0f;
        omDelObj(obj);
    }
}

// Waits as long as this number of coins needs.
void boardResult2_Wait(s32 num) {
    if (num == 1) {
        HuPrcSleep(30);
    } else if (num == 2) {
        HuPrcSleep(60);
    } else {
        HuPrcSleep(90);
    }
}

// The coins of all players and 50 coins for each star go to the bank.
void boardResult2_BankScene(void) {
    omObjData *obj;
    s32 i;
    s32 j;
    f32 speedX;
    f32 speedY;
    f32 speedZ;

    MBTweenMoveCreate(0, &boardResult2_BankCameraPos, 10, boardResult2_BankObj);
    HuPrcSleep(10);
    MBSprSlotPosSet(boardResult2_CounterEsp[0], 50, 190);
    SprPosSet(boardResult2_BankMes[0].strGId[0], 0, 80, 190);
    SprPosSet(boardResult2_CounterGroup[0], 0, 100, 190);
    boardResult2_CoinRoom = boardResult2_CoinTotal;
    if (boardResult2_CoinTotal + GwCommon.totalCoins > COINS_MAX) {
        boardResult2_CoinRoom = COINS_MAX - GwCommon.totalCoins;
    }
    HuPrcSleep(20);
    if (boardResult2_CoinTotal != 0) {
        boardResult2_BankBounceObj = NULL;
        obj = omAddObj(0x1000, 0, 0, -1, boardResult2_CoinDropMain);
        obj->trans.x = boardResult2_CoinTotal / 60.0f;
        obj->work[0] = 0;
        obj->scale.x = 1.0f;
        boardResult2_Wait(boardResult2_CoinTotal);
    }
    if (GwSystem.current_board_index != 6) {
        HuPrcSleep(20);
        MBSprSlotPosSet(boardResult2_CounterEsp[1], 50, 32);
        SprPosSet(boardResult2_BankMes[1].strGId[0], 0, 80, 32);
        SprPosSet(boardResult2_CounterGroup[1], 0, 100, 32);
        HuPrcSleep(20);
        for (i = 0; i < STAR_MODEL_MAX; i++) {
            boardResult2_StarEffects[i] = MBTrailCreate(boardResult2_StarModels[i], 2);
        }
        for (i = 0; i < boardResult2_StarTotal; i++) {
            for (j = 0; j < 4; j++) {
                if (gPlayers[ORDER(j)].stars != 0) {
                    gPlayers[ORDER(j)].stars--;
                    break;
                }
            }
            HuAudFXPlay(0x355);
            obj = omAddObj(0x1000, 0, 0, -1, boardResult2_StarMain);
            obj->rot.x = 100.0f;
            obj->rot.y = 0.0f;
            obj->trans.y = 160.0f;
            obj->work[0] = i % STAR_MODEL_MAX;
            obj->work[1] = 0;
            obj->work[2] = 20;
            speedX = boardResult2_StarGoalPos.x - boardResult2_StarStartPos[j].x;
            speedY = boardResult2_StarGoalPos.y - boardResult2_StarStartPos[j].y;
            speedZ = boardResult2_StarGoalPos.z - boardResult2_StarStartPos[j].z;
            speedX /= 20.0f;
            speedY /= 20.0f;
            speedZ /= 20.0f;
            obj->scale.x = speedX;
            obj->scale.y = speedY;
            obj->scale.z = speedZ;
            obj->trans.x = boardResult2_StarStartPos[j].x;
            obj->trans.y = boardResult2_StarStartPos[j].y;
            obj->trans.z = boardResult2_StarStartPos[j].z;
            HuPrcSleep(20);
        }
        for (i = 0; i < STAR_MODEL_MAX; i++) {
            MBTrailStop(boardResult2_StarEffects[i]);
        }
        MBSprSlotPosSet(boardResult2_CounterEsp[2], 50, 70);
        SprPosSet(boardResult2_BankMes[2].strGId[0], 0, 80, 70);
        SprPosSet(boardResult2_CounterGroup[2], 0, 100, 70);
        HuPrcSleep(20);
        boardResult2_StarCoins = 0;
        for (i = 0; i < boardResult2_StarTotal; i++) {
            boardResult2_StarShown--;
            boardResult2_StarCoins += 25;
            HuAudFXPlay(9);
            HuPrcVSleep();
            boardResult2_StarCoins += 25;
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        MBSprSlotPosSet(boardResult2_CounterEsp[2], 50, -170);
        SprPosSet(boardResult2_BankMes[2].strGId[0], 0, 80, -170);
        SprPosSet(boardResult2_CounterGroup[2], 0, 100, -170);
        MBSprSlotPosSet(boardResult2_CounterEsp[1], 50, -170);
        SprPosSet(boardResult2_BankMes[1].strGId[0], 0, 80, -170);
        SprPosSet(boardResult2_CounterGroup[1], 0, 100, -170);
    }
    boardResult2_CoinTotal = boardResult2_StarCoins;
    if (boardResult2_CoinTotal != 0) {
        boardResult2_BankBounceObj = NULL;
        obj = omAddObj(0x1000, 0, 0, -1, boardResult2_StarCoinDropMain);
        obj->trans.x = boardResult2_CoinTotal / 60.0f;
        obj->work[0] = 0;
        obj->scale.x = 1.0f;
        boardResult2_Wait(boardResult2_CoinTotal);
    }
    HuPrcSleep(20);
    omSysExitReq = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Runs the results.
void boardResult2_Main(void) {
    s32 i;
    s32 x;

    SprPosSet(boardResult2_RankTitleMes.strGId[GMesStrCreateFirst(&boardResult2_RankTitleMes, boardResult2_RankTitleText, 1, -1, -1)], 0, boardResult2_RankTitlePos[0].x, boardResult2_RankTitlePos[0].y);
    boardResult2_PlayerInit();
    boardResult2_RankCreate();
    InitFadeIn(0, 0x10);
    HuPrcSleep(16);
    if (HuSndMusStateGet(HuAudSeqId) == 0 || HuSndMusStateGet(HuAudSeqId) == 2) {
        PlayMusic(0x10);
    }
    HuPrcSleep(10);
    boardResult2_PlayerWalkIn();
    boardResult2_RankSlideIn();
    HuWinDispOn(boardResult2_RankWin);
    for (i = 0; i < 4; i++) {
        boardResult2_PlayerStarsSave[i] = gPlayers[i].stars;
        gPlayers[i].stars += BONUS_STARS(i);
    }
    HuPrcSleep(2);
    for (i = 0; i < 4; i++) {
        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
            break;
        }
    }
    if (i == 4) {
        HuPrcSleep(30);
    } else {
        while (TRUE) {
            for (i = 0; i < 4; i++) {
                if (gPlayers[i].flags & PLAYER_IS_CPU) {
                    continue;
                }
                if (HuPadBtnDown[gPlayers[i].port] & A_BUTTON) {
                    break;
                }
                if (_CheckFlag(FLAG_STADIUM) == 0 && (HuPadBtnDown[gPlayers[i].port] & START_BUTTON)) {
                    boardResult2_RankDispOff();
                    boardResult2_RecordOpen();
                    boardResult2_RecordMain();
                    boardResult2_RecordClose();
                    boardResult2_RankDispOn();
                    HuPrcSleep(5);
                    i = 4;
                    break;
                }
            }
            if (i != 4) {
                break;
            }
            HuPrcVSleep();
        }
    }
    HuWinDispOff(boardResult2_RankWin);
    for (x = 0; x >= -320; x -= 16) {
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(boardResult2_RankTitleMes.strGId[0], 0, boardResult2_RankTitlePos[0].x + x, boardResult2_RankTitlePos[0].y);
            SprPosSet(boardResult2_RankPlaceGroup, 0, x, 0);
            for (i = 0; i < 4; i++) {
                MBSprSlotPosSet(boardResult2_RankFaceEsp[i], boardResult2_RankFacePosA[i].x + x, boardResult2_RankFacePosA[i].y);
                MBSprSlotPosSet(boardResult2_RankFaceBackEsp[i], boardResult2_RankFacePosA[i].x + x, boardResult2_RankFacePosA[i].y);
            }
            SprPosSet(boardResult2_RankStarGroup, 0, x, 0);
            SprPosSet(boardResult2_RankCoinGroup, 0, x, 0);
            for (i = 0; i < 8; i++) {
                SprPosSet(boardResult2_RankNumMes[i].strGId[0], 0, boardResult2_RankNumPosA[i].x + x, boardResult2_RankNumPosA[i].y);
            }
        } else {
            SprPosSet(boardResult2_RankTitleMes.strGId[0], 0, boardResult2_RankTitlePos[0].x + x, boardResult2_RankTitlePos[0].y);
            SprPosSet(boardResult2_RankPlaceGroup, 0, x, 0);
            for (i = 0; i < 4; i++) {
                MBSprSlotPosSet(boardResult2_RankFaceEsp[i], boardResult2_RankFacePosB[i].x + x, boardResult2_RankFacePosB[i].y);
                MBSprSlotPosSet(boardResult2_RankFaceBackEsp[i], boardResult2_RankFacePosB[i].x + x, boardResult2_RankFacePosB[i].y);
            }
            SprPosSet(boardResult2_RankCoinGroup, 0, x, 0);
            for (i = 4; i < 8; i++) {
                SprPosSet(boardResult2_RankNumMes[i].strGId[0], 0, boardResult2_RankNumPosB[i].x + x, boardResult2_RankNumPosB[i].y);
            }
        }
        HuPrcVSleep();
    }
    boardResult2_RankKill();
    MBStatusInit();
    for (i = 0; i < 4; i++) {
        MBStatusSideSet(ORDER(i), i + 0x1C);
        MBStatusRankSet(ORDER(i), i);
    }
    for (i = 0; i < 4; i++) {
        MBStatusDispMoveSet(boardResult2_StatusMoveTbl[i]);
    }
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    boardResult2_BankInit();
    boardResult2_BankScene();
}

// Leaves the overlay.
void boardResult2_Exit(omObjData *obj) {
    s32 i;

    if (WipeStatGet() == 0) {
        for (i = 0; i < 4; i++) {
            gPlayers[i].stars = boardResult2_PlayerStarsSave[i];
        }
        GWPlayNumInc(-1);
        GWCharPlayNumInc(-1, gPlayers[ORDER(0)].character);
        _ClearFlag(FLAG_STADIUM);
        SLSaveCommon();
        boardResult2_CameraKill();
        boardResult2_BankKill();
        MBSprSlotKillAll();
        MBStatusClose();
        HuWinAllKill();
        MBSprSetCloseAll();
        MBModelClose();
        omOvlReturnEx(1);
    }
}

// Fades out when the overlay has to end.
void boardResult2_QuitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(0, 0x4B);
        if (GwSystem.current_board_index != 5 || _CheckFlag(FLAG_CREDITS_SEEN) != 0) {
            HuAudSeqFadeOut(120);
        }
        obj->func = boardResult2_Exit;
    }
}

// Loads the bank and the counters.
void boardResult2_BankInit(void) {
    s32 i;
    s32 j;
    void *data;
    Vec target;

    boardResult2_BankProcs[0] = omAddPrcObj(boardResult2_CounterMain, 0x1001, 0, 0);
    boardResult2_BankProcs[0]->user_data = NULL;
    boardResult2_BankProcs[1] = omAddPrcObj(boardResult2_StarCounterMain, 0x1001, 0, 0);
    boardResult2_BankProcs[2] = omAddPrcObj(boardResult2_CounterMain, 0x1001, 0, 0);
    boardResult2_BankProcs[2]->user_data = (void *)2;
    boardResult2_CounterEsp[0] = MBSprSlotCreate(0xA0010, 10, 370, 170);
    boardResult2_CounterEsp[1] = MBSprSlotCreate(0xA0011, 10, 370, 204);
    boardResult2_CounterEsp[2] = MBSprSlotCreate(0xA0010, 10, 370, 170);
    MBSprSlotAnmSpeedSet(boardResult2_CounterEsp[0], 0.0f);
    MBSprSlotAnmSpeedSet(boardResult2_CounterEsp[1], 0.0f);
    MBSprSlotAnmSpeedSet(boardResult2_CounterEsp[2], 0.0f);
    SprPosSet(boardResult2_BankMes[0].strGId[GMesStrCreateFirst(&boardResult2_BankMes[0], "X", 0, -1, -1)], 0, 400, 170);
    SprPosSet(boardResult2_BankMes[1].strGId[GMesStrCreateFirst(&boardResult2_BankMes[1], "X", 0, -1, -1)], 0, 400, 204);
    SprPosSet(boardResult2_BankMes[2].strGId[GMesStrCreateFirst(&boardResult2_BankMes[2], "X", 0, -1, -1)], 0, 400, 170);
    data = DataRead(0x38);
    boardResult2_CounterAnim[0] = SprAnimRead(data);
    DataClose(data);
    boardResult2_CounterGroup[0] = SprCreate(5, 5);
    for (i = 0; i < 5; i++) {
        SprAnimSet(boardResult2_CounterGroup[0], i, boardResult2_CounterAnim[0], 0);
        HuSprAnmModeSet(boardResult2_CounterGroup[0], i, HUSPR_ANM_FRAMES);
        SprPrioSet(boardResult2_CounterGroup[0], i, 10);
        SprAttrSet(boardResult2_CounterGroup[0], i, HUSPR_ATTR_XLU);
        if (i == 0) {
            SprPosSet(boardResult2_CounterGroup[0], 0, 420, 170);
        } else {
            SprPosSet(boardResult2_CounterGroup[0], i, i * 16, 0);
        }
    }
    boardResult2_CounterGroup[1] = SprCreate(5, 5);
    for (i = 0; i < 5; i++) {
        SprAnimSet(boardResult2_CounterGroup[1], i, boardResult2_CounterAnim[0], 0);
        HuSprAnmModeSet(boardResult2_CounterGroup[1], i, HUSPR_ANM_FRAMES);
        SprPrioSet(boardResult2_CounterGroup[1], i, 10);
        SprAttrSet(boardResult2_CounterGroup[1], i, HUSPR_ATTR_XLU);
        HuSprAnmSet(boardResult2_CounterGroup[1], i, 0, 0);
        HuSprAnmSpeedSet(boardResult2_CounterGroup[1], i, 0.0f);
        if (i == 0) {
            SprPosSet(boardResult2_CounterGroup[1], 0, 420, 204);
        } else {
            SprPosSet(boardResult2_CounterGroup[1], i, i * 16, 0);
        }
    }
    boardResult2_CounterGroup[2] = SprCreate(5, 5);
    for (i = 0; i < 5; i++) {
        SprAnimSet(boardResult2_CounterGroup[2], i, boardResult2_CounterAnim[0], 0);
        HuSprAnmModeSet(boardResult2_CounterGroup[2], i, HUSPR_ANM_FRAMES);
        SprPrioSet(boardResult2_CounterGroup[2], i, 10);
        SprAttrSet(boardResult2_CounterGroup[2], i, HUSPR_ATTR_XLU);
        if (i == 0) {
            SprPosSet(boardResult2_CounterGroup[2], 0, 420, 170);
        } else {
            SprPosSet(boardResult2_CounterGroup[2], i, i * 16, 0);
        }
    }
    boardResult2_BankObj = MBModelFileCreate(0xA013A, 0, 0.3f, 1.0f, NULL);
    boardResult2_BankObj->coords.x = boardResult2_BankPos.x;
    boardResult2_BankObj->coords.y = boardResult2_BankPos.y;
    boardResult2_BankObj->coords.z = boardResult2_BankPos.z;
    target.x = boardResult2_BankObj->coords.x;
    target.y = boardResult2_BankObj->coords.y;
    target.z = boardResult2_BankObj->coords.z + 2000.0f;
    MBVecDirGet(&boardResult2_BankObj->coords, &target, &boardResult2_BankObj->rot);
    for (j = 0; j < COIN_MODEL_MAX; j++) {
        if (j == 0) {
            boardResult2_CoinModels[j] = MBModelCreate(0x18, NULL);
        } else {
            boardResult2_CoinModels[j] = MBModelLinkCreate(boardResult2_CoinModels[0]);
        }
        boardResult2_CoinModels[j]->coords.x = boardResult2_CoinBankPos[0].x;
        boardResult2_CoinModels[j]->coords.y = boardResult2_CoinBankPos[0].y;
        boardResult2_CoinModels[j]->coords.z = boardResult2_CoinBankPos[0].z;
        boardResult2_CoinModels[j]->scale.x = boardResult2_CoinModels[j]->scale.y = boardResult2_CoinModels[j]->scale.z = 1.0f;
    }
    for (j = 0; j < STAR_MODEL_MAX; j++) {
        if (j == 0) {
            boardResult2_StarModels[j] = MBModelCreate(0x19, NULL);
        } else {
            boardResult2_StarModels[j] = MBModelLinkCreate(boardResult2_StarModels[0]);
        }
        boardResult2_StarModels[j]->coords.x = boardResult2_CoinBankPos[0].x;
        boardResult2_StarModels[j]->coords.y = boardResult2_CoinBankPos[0].y + 2000.0f;
        boardResult2_StarModels[j]->coords.z = boardResult2_CoinBankPos[0].z;
        boardResult2_StarModels[j]->scale.x = boardResult2_StarModels[j]->scale.y = boardResult2_StarModels[j]->scale.z = 0.5f;
    }
}

// Removes the bank and the counters.
void boardResult2_BankKill(void) {
    s32 i;

    if (boardResult2_BankObj != NULL) {
        MBModelKill(boardResult2_BankObj);
    }
    for (i = 0; i < COIN_MODEL_MAX; i++) {
        if (boardResult2_CoinModels[i] != NULL) {
            MBModelKill(boardResult2_CoinModels[i]);
        }
    }
    for (i = 0; i < STAR_MODEL_MAX; i++) {
        if (boardResult2_StarModels[i] != NULL) {
            MBModelKill(boardResult2_StarModels[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        omDelPrcObj(boardResult2_BankProcs[i]);
    }
    for (i = 0; i < 3; i++) {
        SprKill(boardResult2_CounterGroup[i]);
    }
    for (i = 0; i < 1; i++) {
        SprAnimKill(boardResult2_CounterAnim[i]);
    }
    GMesKillAllSpr(&boardResult2_BankMes[0]);
    GMesKillAllSpr(&boardResult2_BankMes[1]);
    GMesKillAllSpr(&boardResult2_BankMes[2]);
}

// Sets up the camera and the background.
void boardResult2_CameraInit(void) {
    omCameraInit(2);
    MBBackDataInit(hvq_data_ROM_START);
    MBBackLoad(boardResult2_BackTbl[GwSystem.current_board_index]);
    MBBackTPLvlSet(0x80);
}

// Removes the background.
void boardResult2_CameraKill(void) {
    MBBackKill();
    MBBackClose();
}

// Loads the figures of the players.
void boardResult2_PlayerInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, boardResult2_PlayerMotionTbl[gPlayers[i].character], 2);
        MBMotionSet(gPlayers[i].player_obj, 0, 2);
        gPlayers[i].player_obj->flags |= 1;
    }
    for (i = 0; i < 4; i++) {
        boardResult2_PlayerModels[i] = gPlayers[ORDER(i)].player_obj;
        boardResult2_PlayerModels[i]->coords.x = boardResult2_PlayerStartPos[i].x;
        boardResult2_PlayerModels[i]->coords.y = boardResult2_PlayerStartPos[i].y;
        boardResult2_PlayerModels[i]->coords.z = boardResult2_PlayerStartPos[i].z;
        MBVecDirGet(&boardResult2_PlayerModels[i]->coords, &boardResult2_PlayerGoalPos[i], &boardResult2_PlayerModels[i]->rot);
    }
}

// The players walk to their places.
void boardResult2_PlayerWalkIn(void) {
    s32 i;
    s32 done;

    while (TRUE) {
        done = 0;
        for (i = 0; i < 4; i++) {
            if (MBModelMoveStepKeep(boardResult2_PlayerModels[i], &boardResult2_PlayerGoalPos[i], 32.0f) == 1) {
                done++;
                MBModelDispOff(boardResult2_PlayerModels[i]);
            }
        }
        if (done == 4) {
            break;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
}

// The bank grows and shrinks when a coin arrives.
void boardResult2_BankBounce(omObjData *obj) {
    switch (obj->work[0]) {
        case 0:
            boardResult2_BankObj->scale.x += obj->scale.x;
            boardResult2_BankObj->scale.y += obj->scale.y;
            boardResult2_BankObj->scale.z += obj->scale.z;
            if (--obj->work[1] == 0) {
                obj->work[0] = 1;
                obj->work[1] = obj->work[2];
            }
            break;
        case 1:
            boardResult2_BankObj->scale.x -= obj->scale.x;
            boardResult2_BankObj->scale.y -= obj->scale.y;
            boardResult2_BankObj->scale.z -= obj->scale.z;
            if (--obj->work[1] == 0) {
                obj->work[0] = 2;
                obj->work[1] = obj->work[2];
            }
            break;
        case 2:
            boardResult2_BankBounceObj = NULL;
            omDelObj(obj);
            break;
    }
}
