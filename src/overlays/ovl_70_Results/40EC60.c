/*
 * The results of a minigame on a board: the coins that were won are added to the players, then the rows change places.
 * A or START makes everything go fast. Mario Party 3 has the same screen (overlay mgresultboard).
 */
#include "common.h"
#include "rom.h"
#include "game/board.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"


/* the animations with the four place numbers follow each other */
#define PLACE_ANIM(place) ((0xA << 16) | ((place) + 0xD1))

/* waits until the time is over or a player skips the results */
#define WAIT_OR_SKIP(i, time)                   \
    if (mgResultBoard_SkipF == 0) {                      \
        for (i = time; i > 0; i--) {          \
            HuPrcVSleep();                      \
            if (mgResultBoard_SkipF != 0) {              \
                break;                          \
            }                                   \
        }                                       \
    }

/* splits a number into three digits */
#define SPLIT_DIGITS(value, digits)                                         \
    (digits)[0] = (value) / 100;                                            \
    (digits)[1] = ((value) - (digits)[0] * 100) / 10;                       \
    (digits)[2] = (value) - (digits)[0] * 100 - (digits)[1] * 10

/* selects the column layout: 0 for one digit, 1 for two digits, 2 for three digits */
#define COUNT_COLUMNS(value, columns)                                       \
    (columns) = 0;                                                          \
    if ((value) >= 10) {                                                    \
        (columns) = 1;                                                      \
    }                                                                       \
    if ((value) >= 100) {                                                   \
        (columns) = 2;                                                      \
    }

/* true when the player's place on the screen or the place number changed */
#define PLACE_CHANGED(i)                                                                                          \
    (newRanks[mgResultBoard_RankOld[i].player] != oldRanks[mgResultBoard_RankOld[i].player] || mgResultBoard_RankOld[i].rank != mgResultBoard_Rank[i].rank)

typedef struct ScreenPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} ScreenPos; // sizeof 0x04

typedef struct ResultRank {
    /* 0x00 */ s8 rank;
    /* 0x01 */ s8 player;
} ResultRank; // sizeof 0x02

extern s8 mgResultBoard_ExitF; // the screen ends
extern s8 mgResultBoard_SkipF; // the player skips the rest
extern s8 mgResultBoard_SkipOkF; // can the rest be skipped
extern s32 mgResultBoard_FaceFile[]; // faces of the characters
extern char *mgResultBoard_TitleText; // title of the screen
extern ScreenPos mgResultBoard_TitlePos; // place of the title
extern ScreenPos mgResultBoard_PlacePosA[4]; // places of the numbers 1 to 4
extern ScreenPos mgResultBoard_PlacePosB[4]; // places of the numbers 1 to 4, second layout
extern ScreenPos mgResultBoard_FacePosA[4]; // places of the faces
extern ScreenPos mgResultBoard_FacePosB[4]; // places of the faces, second layout
extern ScreenPos mgResultBoard_StarPos[4]; // places of the stars
extern ScreenPos mgResultBoard_CoinPosA[4]; // places of the coins
extern ScreenPos mgResultBoard_CoinPosB[4]; // places of the coins, second layout
extern ScreenPos mgResultBoard_NumPosA[4]; // places of the numbers
extern ScreenPos mgResultBoard_NumPosB[4]; // places of the numbers, second layout
extern s16 mgResultBoard_PlusDigitPos[2][3][4]; // x of the parts of the added coins, by their count
extern s8 mgResultBoard_ReadyF; // is all shown
extern s32 mgResultBoard_BoardModelTbl[]; // figures of each board
extern s16 mgResultBoard_BonusDigitPos[3][3]; // x of the digits, by their count
extern s16 mgResultBoard_BonusDigitPos2[3][3]; // x of the digits, by their count
extern s16 mgResultBoard_MgCoinDigitPos[3][3]; // x of the digits, by their count
extern s8 mgResultBoard_BonusSeTimer; // frames since the last sound
extern s8 mgResultBoard_CoinSeTimer; // frames since the last sound
extern s16 mgResultBoard_BonusLimit[4]; // coins from the minigame that still fit under 999
extern s16 mgResultBoard_MgCoinLimit[4]; // coins that still fit under 999
extern s16 mgResultBoard_BonusCoins[4]; // coins a player picked up in the minigame
extern s16 mgResultBoard_MgCoins[4]; // coins a player won in the minigame
extern ResultRank mgResultBoard_Rank[4]; // place and player, from first to last
extern ResultRank mgResultBoard_RankOld[4]; // the same before the coins were added
extern s16 mgResultBoard_CoinsOld[4]; // coins before
extern s32 mgResultBoard_BackWin; // window behind the ranking
extern GAMEMES mgResultBoard_TitleMes; // title as sprites
extern s32 mgResultBoard_PlaceGroup; // numbers 1 to 4
extern s32 mgResultBoard_PlaceAnim[4]; // their pictures
extern s32 mgResultBoard_FaceGroup; // faces of the players
extern s32 mgResultBoard_FaceAnim[4]; // their pictures
extern s32 mgResultBoard_StarGroup; // stars
extern s32 mgResultBoard_StarAnim; // their picture
extern s32 mgResultBoard_CoinGroup; // coins
extern s32 mgResultBoard_CoinAnim; // their picture
extern GAMEMES mgResultBoard_NumMes[8]; // stars and coins of the players as sprites
extern s32 mgResultBoard_NumGroup[8]; // the groups of these texts
extern s32 mgResultBoard_PlusGroup; // coins that are added
extern s32 mgResultBoard_PlusAnim; // their picture
extern s32 mgResultBoard_FaceFrameGroup; // frames of the faces
extern s32 mgResultBoard_FaceFrameAnim; // their picture
extern s32 mgResultBoard_BonusGroup[4]; // coins that were picked up, by player
extern s32 mgResultBoard_MgCoinGroup[4]; // coins that were won, by player
extern s32 mgResultBoard_BonusGroupLast; // last group that was made
extern s32 mgResultBoard_MgCoinGroupLast; // last group that was made
extern s32 mgResultBoard_BonusIconAnim[4]; // picture beside the coins
extern s32 mgResultBoard_MgCoinIconAnim[4]; // picture beside the coins
extern s32 mgResultBoard_BonusSignAnim[4]; // picture of plus and minus
extern s32 mgResultBoard_MgCoinSignAnim[4]; // picture of plus and minus
extern s32 mgResultBoard_BonusDigitAnim[4][3]; // pictures of the digits
extern s32 mgResultBoard_MgCoinDigitAnim[4][3]; // pictures of the digits
extern s16 mgResultBoard_CoinAddStep[4]; // 1 or -1: coins are added or taken
extern s16 mgResultBoard_CoinAddCount[4]; // coins that were added so far

int sprintf(char *s, const char *fmt, ...);
void mgResultBoard_SkipCheck(omObjData *obj);
void mgResultBoard_SprCreate(void);
void mgResultBoard_CoinNumUpdate(void);
void mgResultBoard_SprKill(void);
void mgResultBoard_Main(void);
void mgResultBoard_ExitWait(omObjData *obj);
void mgResultBoard_ObjInit(void);
void mgResultBoard_ObjKill(void);
void mgResultBoard_CameraInit(void);
void mgResultBoard_MapKill(void);
void mgResultBoard_SprPosAdd(s16 group, s16 member, s16 x, s16 y);
void mgResultBoard_SprPosXSet(s16 group, s16 member, s16 x);
void mgResultBoard_SprPosYSet(s16 group, s16 member, s16 y);
void mgResultBoard_SprAttrMask(s16 group, s16 member, s32 mask);
void mgResultBoard_BonusClose(void);
void mgResultBoard_BonusOpen(void);
void mgResultBoard_RankSet(void);
void mgResultBoard_BonusSet(void);
void mgResultBoard_BonusSprCreate(void);
void mgResultBoard_BonusNumUpdate(void);
void mgResultBoard_MgCoinNumUpdate(void);
void mgResultBoard_RankMoveExec(void);
void mgResultBoard_CoinAddInit(s16 time, s32 which);
s8 mgResultBoard_CoinAddUpdate(s32 which);
void mgResultBoard_BonusSprKill(void);

// Text that the tables of this overlay point to
const char mgResultBoard_Str_RESULTS[] = "RESULTS";

// Entry of the results after a minigame on the board.
void mgResultBoard_OvlEntry(void) {
    omInitObjMan(0x14, 0x14);
    mgResultBoard_RankSet();
    mgResultBoard_ObjInit();
    mgResultBoard_BonusSet();
    mgResultBoard_BonusSprCreate();
    omAddPrcObj(mgResultBoard_Main, 0x300, 0x3000, 0);
    PlayMusic(0x14);
    omAddObj(5, 0, 0, -1, mgResultBoard_ExitWait);
    omAddObj(5, 0, 0, -1, mgResultBoard_SkipCheck);
}

// A or START makes everything go fast.
void mgResultBoard_SkipCheck(omObjData *obj) {
    s8 i;

    if (mgResultBoard_SkipOkF != 1) {
        for (i = 0; i < 4; i++) {
            if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                if (HuPadBtn[gPlayers[i].port] & (A_BUTTON | START_BUTTON)) {
                    mgResultBoard_SkipF = 1;
                }
            }
        }
    }
}

// creates the whole page: places, faces, frames, stars and coins of the four players.
void mgResultBoard_SprCreate(void) {
    char text[16];
    s16 coins[4];
    s8 digits[4][3];
    s8 columns[4];
    void *data;
    s32 i;
    s32 j;
    s32 member;
    s32 line;

    mgResultBoard_CameraInit();
    HuWinInit();
    mgResultBoard_BackWin = HuWinCreate(0, 0, 320, 240, 0, WIN_CREATE_FREE);
    HuWinBGTPLvlSet(mgResultBoard_BackWin, 200);
    HuWinBGColSet(mgResultBoard_BackWin, 0, 0, 0);
    line = GMesStrCreateFirst(&mgResultBoard_TitleMes, mgResultBoard_TitleText, 1, -1, -1);
    SprPosSet(mgResultBoard_TitleMes.strGId[line], 0, mgResultBoard_TitlePos.x, mgResultBoard_TitlePos.y);
    for (i = 0; i < 7; i++) {
        SprPrioSet(mgResultBoard_TitleMes.strGId[line], i + 1, 6);
    }

    mgResultBoard_PlaceGroup = SprCreate(17, 5);
    SprPosSet(mgResultBoard_PlaceGroup, 0, 0, 0);
    for (i = 0, member = 0; i < 4; i++) {
        data = DataRead(PLACE_ANIM(i));
        mgResultBoard_PlaceAnim[i] = SprAnimRead(data);
        DataClose(data);
        for (j = 0; j < 4; j++) {
            SprAnimSet(mgResultBoard_PlaceGroup, member + 1, mgResultBoard_PlaceAnim[i], 0);
            HuSprAnmModeSet(mgResultBoard_PlaceGroup, member + 1, HUSPR_ANM_FRAMES);
            SprPrioSet(mgResultBoard_PlaceGroup, member + 1, 0x10);
            SprAttrSet(mgResultBoard_PlaceGroup, member + 1, HUSPR_ATTR_XLU);
            if (mgResultBoard_Rank[j].rank == i) {
                if (_CheckFlag(FLAG_STADIUM)) {
                    SprPosSet(mgResultBoard_PlaceGroup, member + 1, mgResultBoard_PlacePosB[mgResultBoard_Rank[j].player].x, mgResultBoard_PlacePosB[mgResultBoard_Rank[j].player].y);
                } else {
                    SprPosSet(mgResultBoard_PlaceGroup, member + 1, mgResultBoard_PlacePosA[mgResultBoard_Rank[j].player].x, mgResultBoard_PlacePosA[mgResultBoard_Rank[j].player].y);
                }
            } else {
                if (_CheckFlag(FLAG_STADIUM)) {
                    SprPosSet(mgResultBoard_PlaceGroup, member + 1, -1000, mgResultBoard_PlacePosB[mgResultBoard_Rank[j].player].y);
                } else {
                    SprPosSet(mgResultBoard_PlaceGroup, member + 1, -1000, mgResultBoard_PlacePosA[mgResultBoard_Rank[j].player].y);
                }
            }
            member++;
        }
    }

    mgResultBoard_FaceGroup = SprCreate(5, 5);
    SprPosSet(mgResultBoard_FaceGroup, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(mgResultBoard_FaceFile[gPlayers[i].character]);
        mgResultBoard_FaceAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mgResultBoard_FaceGroup, i + 1, mgResultBoard_FaceAnim[i], 0);
        HuSprAnmModeSet(mgResultBoard_FaceGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(mgResultBoard_FaceGroup, i + 1, 0x10);
        SprAttrSet(mgResultBoard_FaceGroup, i + 1, HUSPR_ATTR_XLU);
        HuSprAnmSet(mgResultBoard_FaceGroup, i + 1, 0, 0);
        HuSprAnmSpeedSet(mgResultBoard_FaceGroup, i + 1, 0.0f);
        if (_CheckFlag(FLAG_STADIUM)) {
            SprPosSet(mgResultBoard_FaceGroup, i + 1, mgResultBoard_FacePosB[mgResultBoard_Rank[i].player].x, mgResultBoard_FacePosB[mgResultBoard_Rank[i].player].y);
        } else {
            SprPosSet(mgResultBoard_FaceGroup, i + 1, mgResultBoard_FacePosA[mgResultBoard_Rank[i].player].x, mgResultBoard_FacePosA[mgResultBoard_Rank[i].player].y);
        }
    }

    mgResultBoard_FaceFrameGroup = SprCreate(5, 5);
    SprPosSet(mgResultBoard_FaceFrameGroup, 0, 0, 0);
    data = DataRead(0xA010E);
    mgResultBoard_FaceFrameAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        SprAnimSet(mgResultBoard_FaceFrameGroup, i + 1, mgResultBoard_FaceFrameAnim, 0);
        HuSprAnmModeSet(mgResultBoard_FaceFrameGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(mgResultBoard_FaceFrameGroup, i + 1, 0x11);
        SprAttrSet(mgResultBoard_FaceFrameGroup, i + 1, HUSPR_ATTR_XLU);
        SprScaleSet(mgResultBoard_FaceFrameGroup, i + 1, 0.5f, 0.5f);
        if (_CheckFlag(FLAG_STADIUM)) {
            SprPosSet(mgResultBoard_FaceFrameGroup, i + 1, mgResultBoard_FacePosB[mgResultBoard_Rank[i].player].x * 2, mgResultBoard_FacePosB[mgResultBoard_Rank[i].player].y * 2);
        } else {
            SprPosSet(mgResultBoard_FaceFrameGroup, i + 1, mgResultBoard_FacePosA[mgResultBoard_Rank[i].player].x * 2, mgResultBoard_FacePosA[mgResultBoard_Rank[i].player].y * 2);
        }
        HuSprAnmSpeedSet(mgResultBoard_FaceFrameGroup, i + 1, 0.0f);
    }

    mgResultBoard_StarGroup = SprCreate(5, 5);
    SprPosSet(mgResultBoard_StarGroup, 0, 0, 0);
    data = DataRead(0xA0011);
    mgResultBoard_StarAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        SprAnimSet(mgResultBoard_StarGroup, i + 1, mgResultBoard_StarAnim, 0);
        HuSprAnmModeSet(mgResultBoard_StarGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(mgResultBoard_StarGroup, i + 1, 0x10);
        SprAttrSet(mgResultBoard_StarGroup, i + 1, HUSPR_ATTR_XLU);
        if (_CheckFlag(FLAG_STADIUM)) {
            SprAttrSet(mgResultBoard_StarGroup, i + 1, HUSPR_ATTR_DISPOFF);
        }
        SprPosSet(mgResultBoard_StarGroup, i + 1, mgResultBoard_StarPos[mgResultBoard_Rank[i].player].x, mgResultBoard_StarPos[mgResultBoard_Rank[i].player].y);
        HuSprAnmSpeedSet(mgResultBoard_StarGroup, i + 1, 0.0f);
    }

    mgResultBoard_CoinGroup = SprCreate(5, 5);
    SprPosSet(mgResultBoard_CoinGroup, 0, 0, 0);
    data = DataRead(0xA0010);
    mgResultBoard_CoinAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        SprAnimSet(mgResultBoard_CoinGroup, i + 1, mgResultBoard_CoinAnim, 0);
        HuSprAnmModeSet(mgResultBoard_CoinGroup, i + 1, HUSPR_ANM_FRAMES);
        SprPrioSet(mgResultBoard_CoinGroup, i + 1, 0x10);
        SprAttrSet(mgResultBoard_CoinGroup, i + 1, HUSPR_ATTR_XLU);
        if (_CheckFlag(FLAG_STADIUM)) {
            SprPosSet(mgResultBoard_CoinGroup, i + 1, mgResultBoard_CoinPosB[mgResultBoard_Rank[i].player].x, mgResultBoard_CoinPosB[mgResultBoard_Rank[i].player].y);
        } else {
            SprPosSet(mgResultBoard_CoinGroup, i + 1, mgResultBoard_CoinPosA[mgResultBoard_Rank[i].player].x, mgResultBoard_CoinPosA[mgResultBoard_Rank[i].player].y);
        }
        HuSprAnmSpeedSet(mgResultBoard_CoinGroup, i + 1, 0.0f);
    }

    for (i = (_CheckFlag(FLAG_STADIUM) != 0) * 4; i < 8; i++) {
        if (i < 4) {
            if (gPlayers[i].stars < 10) {
                sprintf(text, "X%d", gPlayers[i].stars);
            } else {
                sprintf(text, "%d", gPlayers[i].stars);
            }
        } else {
            sprintf(text, "X");
        }
        line = GMesStrCreateFirst(&mgResultBoard_NumMes[i], text, 0, 0, -1);
        mgResultBoard_NumGroup[i] = mgResultBoard_NumMes[i].strGId[line];
        if (i < 4) {
            SprPosSet(mgResultBoard_NumGroup[i], 0, mgResultBoard_NumPosA[mgResultBoard_Rank[i].player].x, mgResultBoard_NumPosA[mgResultBoard_Rank[i].player].y);
        } else if (_CheckFlag(FLAG_STADIUM)) {
            SprPosSet(mgResultBoard_NumGroup[i], 0, mgResultBoard_NumPosB[mgResultBoard_Rank[i - 4].player].x, mgResultBoard_NumPosB[mgResultBoard_Rank[i - 4].player].y);
        } else {
            SprPosSet(mgResultBoard_NumGroup[i], 0, mgResultBoard_NumPosA[mgResultBoard_Rank[i - 4].player].x, mgResultBoard_NumPosA[mgResultBoard_Rank[i - 4].player].y);
        }
    }

    for (i = 0; i < 4; i++) {
        coins[i] = gPlayers[i].coins;
        SPLIT_DIGITS(coins[i], digits[i]);
        COUNT_COLUMNS(coins[i], columns[i]);
    }
    mgResultBoard_PlusGroup = SprCreate(13, 5);
    SprPosSet(mgResultBoard_PlusGroup, 0, 0, 0);
    data = DataRead(0x38);
    mgResultBoard_PlusAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0, member = 0; i < 4; i++) {
        for (j = 0; j < 3; j++, member++) {
            SprAnimSet(mgResultBoard_PlusGroup, member + 1, mgResultBoard_PlusAnim, 0);
            HuSprAnmModeSet(mgResultBoard_PlusGroup, member + 1, HUSPR_ANM_FRAMES);
            SprPrioSet(mgResultBoard_PlusGroup, member + 1, 0x10);
            SprAttrSet(mgResultBoard_PlusGroup, member + 1, HUSPR_ATTR_XLU);
            if (_CheckFlag(FLAG_STADIUM)) {
                SprPosSet(mgResultBoard_PlusGroup, member + 1, mgResultBoard_CoinPosB[mgResultBoard_Rank[i].player].x + (s16) (j * 16 + 24) + mgResultBoard_PlusDigitPos[0][columns[i]][j],
                    mgResultBoard_CoinPosB[mgResultBoard_Rank[i].player].y + 4);
            } else {
                SprPosSet(mgResultBoard_PlusGroup, member + 1, mgResultBoard_CoinPosA[mgResultBoard_Rank[i].player].x + (s16) (j * 16 + 24) + mgResultBoard_PlusDigitPos[0][columns[i]][j],
                    mgResultBoard_CoinPosA[mgResultBoard_Rank[i].player].y + 4);
            }
            HuSprAnmSet(mgResultBoard_PlusGroup, member + 1, digits[i][j], 0);
            HuSprAnmSpeedSet(mgResultBoard_PlusGroup, member + 1, 0.0f);
        }
        if (_CheckFlag(FLAG_STADIUM)) {
            mgResultBoard_SprPosXSet(mgResultBoard_NumGroup[i + 4], 0, mgResultBoard_PlusDigitPos[1][columns[i]][3]);
        } else {
            mgResultBoard_SprPosXSet(mgResultBoard_NumGroup[i + 4], 0, mgResultBoard_PlusDigitPos[0][columns[i]][3]);
        }
    }
}

// Writes the coins of all players.
void mgResultBoard_CoinNumUpdate(void) {
    s16 coins[4];
    s8 digits[4][3];
    s8 columns[4];
    s16 i;
    s16 j;
    s32 member;

    for (i = 0; i < 4; i++) {
        coins[i] = gPlayers[i].coins;
        SPLIT_DIGITS(coins[i], digits[i]);
        COUNT_COLUMNS(coins[i], columns[i]);
    }
    for (i = 0, member = 0; i < 4; i++) {
        for (j = 0; j < 3; j++, member++) {
            if (_CheckFlag(FLAG_STADIUM)) {
                SprPosSet(mgResultBoard_PlusGroup, member + 1, mgResultBoard_CoinPosB[mgResultBoard_Rank[i].player].x + (s16) (j * 16 + 24) + mgResultBoard_PlusDigitPos[0][columns[i]][j],
                    mgResultBoard_CoinPosB[mgResultBoard_Rank[i].player].y + 4);
            } else {
                SprPosSet(mgResultBoard_PlusGroup, member + 1, mgResultBoard_CoinPosA[mgResultBoard_Rank[i].player].x + (s16) (j * 16 + 24) + mgResultBoard_PlusDigitPos[0][columns[i]][j],
                    mgResultBoard_CoinPosA[mgResultBoard_Rank[i].player].y + 4);
            }
            HuSprAnmSet(mgResultBoard_PlusGroup, member + 1, digits[i][j], 0);
        }
        if (_CheckFlag(FLAG_STADIUM)) {
            mgResultBoard_SprPosXSet(mgResultBoard_NumGroup[i + 4], 0, mgResultBoard_PlusDigitPos[1][columns[i]][3]);
        } else {
            mgResultBoard_SprPosXSet(mgResultBoard_NumGroup[i + 4], 0, mgResultBoard_PlusDigitPos[0][columns[i]][3]);
        }
    }
}

// Frees the sprites of the page.
void mgResultBoard_SprKill(void) {
    s32 i;
    s32 j;

    GMesKillAllSpr(&mgResultBoard_TitleMes);

    for (i = 0; i < 4; i++) {
        SprAnimKill(mgResultBoard_FaceAnim[i]);
    }

    for (i = 0; i < 4; i++) {
        SprAnimKill(mgResultBoard_PlaceAnim[i]);
    }

    SprKill(mgResultBoard_PlaceGroup);
    SprKill(mgResultBoard_FaceGroup);
    SprAnimKill(mgResultBoard_FaceFrameAnim);
    SprKill(mgResultBoard_FaceFrameGroup);
    SprAnimKill(mgResultBoard_StarAnim);
    SprAnimKill(mgResultBoard_CoinAnim);
    SprKill(mgResultBoard_StarGroup);
    SprKill(mgResultBoard_CoinGroup);
    SprKill(mgResultBoard_PlusGroup);
    j = (_CheckFlag(FLAG_STADIUM) != 0) * 4;

    for (; j < 8; j++) {
        GMesKillAllSpr(&mgResultBoard_NumMes[j]);
    }

    HuWinAllKill();
}

// Runs the results.
void mgResultBoard_Main(void) {
    s16 i;
    s8 noBonus = FALSE;
    s8 allCpu;
    s8 cpuCount;

    mgResultBoard_SprCreate();
    InitFadeIn(0, 16);
    if (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        if (mgResultBoard_BonusLimit[i] != 0 || mgResultBoard_MgCoinLimit[i] != 0) {
            break;
        }
    }
    if (i >= 4) {
        noBonus = TRUE;
    }
    mgResultBoard_SkipOkF = 0;
    if (!noBonus) {
        HuPrcSleep(10);
    }
    WAIT_OR_SKIP(i, 24);
    mgResultBoard_BonusOpen();
    HuPrcSleep(10);
    WAIT_OR_SKIP(i, 24);
    mgResultBoard_CoinAddInit(30, 0);
    while (!mgResultBoard_CoinAddUpdate(0)) {
        mgResultBoard_CoinNumUpdate();
        mgResultBoard_BonusNumUpdate();
        if (mgResultBoard_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    mgResultBoard_CoinNumUpdate();
    mgResultBoard_BonusNumUpdate();
    HuPrcSleep(10);
    WAIT_OR_SKIP(i, 8);
    mgResultBoard_CoinAddInit(30, 1);
    while (!mgResultBoard_CoinAddUpdate(1)) {
        mgResultBoard_CoinNumUpdate();
        mgResultBoard_MgCoinNumUpdate();
        if (mgResultBoard_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    mgResultBoard_CoinNumUpdate();
    mgResultBoard_MgCoinNumUpdate();
    if (mgResultBoard_SkipF != 0 && noBonus != TRUE) {
        HuPrcSleep(8);
    }
    mgResultBoard_BonusClose();
    mgResultBoard_RankMoveExec();
    allCpu = FALSE;
    cpuCount = 0;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].flags & PLAYER_IS_CPU) {
            cpuCount++;
        }
    }
    if (cpuCount >= 4) {
        allCpu = TRUE;
    }
    while (mgResultBoard_ReadyF == 0) {
        for (i = 0; i < 4; i++) {
            if (!(gPlayers[i].flags & PLAYER_IS_CPU) && (HuPadBtn[gPlayers[i].port] & (A_BUTTON | START_BUTTON))) {
                mgResultBoard_ReadyF = 1;
            }
        }
        if (allCpu == TRUE) {
            HuPrcSleep(8);
            mgResultBoard_ReadyF = 1;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(8);
    mgResultBoard_SkipOkF = 1;
    InitFadeOut(0, 16);
    HuAudSeqFadeOut(40);
    mgResultBoard_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Frees everything and returns.
void mgResultBoard_ExitWait(omObjData *obj) {
    s32 i;

    if (mgResultBoard_ExitF != 0 && WipeStatGet() == 0) {
        for (i = 0; i < 4; i++) {
            gPlayers[i].coins_mg = 0;
            gPlayers[i].coins_mg_bonus = 0;
        }
        mgResultBoard_BonusSprKill();
        mgResultBoard_SprKill();
        mgResultBoard_MapKill();
        mgResultBoard_ObjKill();
        MBTexAnimSlotKillAll();
        MBMotionEndShiftClose();
        MBSprSlotKillAll();
        omOvlReturnEx(1);
    }
}

// Clears the lists of figures and sprites.
void mgResultBoard_ObjInit(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBTexAnimSlotInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
}

// Removes them.
void mgResultBoard_ObjKill(void) {
    MBModelClose();
    MBGuideStub();
}

// Sets the camera and loads the ground of the board.
void mgResultBoard_CameraInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBBackLoad(mgResultBoard_BoardModelTbl[GwSystem.current_board_index]);
}

// Frees the ground.
void mgResultBoard_MapKill(void) {
    MBBackKill();
    MBBackClose();
}

// Moves a sprite.
void mgResultBoard_SprPosAdd(s16 group, s16 member, s16 x, s16 y) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->posX += x;
    sprite->posY += y;
}

// Sets x of a sprite.
void mgResultBoard_SprPosXSet(s16 group, s16 member, s16 x) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->posX = x;
}

// Sets y of a sprite.
void mgResultBoard_SprPosYSet(s16 group, s16 member, s16 y) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->posY = y;
}

// Keeps only some attributes of a sprite.
void mgResultBoard_SprAttrMask(s16 group, s16 member, s32 mask) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->attr &= mask;
    sprite->drawAttr = sprite->attr;
}

// Hides the windows with the won coins.
void mgResultBoard_BonusClose(void) {
    s32 i;
    s32 j;
    f32 scale;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            SprScaleSet(mgResultBoard_BonusGroup[i], j + 1, 1.0f, 1.0f);
            SprScaleSet(mgResultBoard_MgCoinGroup[i], j + 1, 1.0f, 1.0f);
        }
    }
    for (scale = 1.0f; scale > 0.0f; scale -= 0.3f) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                SprScaleSet(mgResultBoard_BonusGroup[i], j + 1, scale, scale);
                SprScaleSet(mgResultBoard_MgCoinGroup[i], j + 1, scale, scale);
            }
        }
        if (mgResultBoard_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            SprAttrSet(mgResultBoard_BonusGroup[i], j + 1, HUSPR_ATTR_DISPOFF);
            SprAttrSet(mgResultBoard_MgCoinGroup[i], j + 1, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Shows them.
void mgResultBoard_BonusOpen(void) {
    s32 i;
    s32 j;
    f32 scale;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            if (mgResultBoard_BonusLimit[i] != 0) {
                mgResultBoard_SprAttrMask(mgResultBoard_BonusGroup[i], j + 1, 0x7FFF);
            }
            if (mgResultBoard_MgCoinLimit[i] != 0) {
                mgResultBoard_SprAttrMask(mgResultBoard_MgCoinGroup[i], j + 1, 0x7FFF);
            }
        }
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                SprScaleSet(mgResultBoard_BonusGroup[i], j + 1, scale, scale);
                SprScaleSet(mgResultBoard_MgCoinGroup[i], j + 1, scale, scale);
            }
        }
        if (mgResultBoard_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            SprScaleSet(mgResultBoard_BonusGroup[i], j + 1, 1.0f, 1.0f);
            SprScaleSet(mgResultBoard_MgCoinGroup[i], j + 1, 1.0f, 1.0f);
        }
    }
}

// Places the four players.
void mgResultBoard_RankSet(void) {
    s32 score[4];
    s32 order[4];
    s32 player[4];
    s32 rank[4];
    s32 temp;
    s16 i;
    s16 j;
    s32 count;

    for (j = 0; j < 4; j++) {
        score[j] = gPlayers[j].coins;
        score[j] += gPlayers[j].stars * 10000;
        order[j] = j;
    }
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (score[i] < score[j]) {
                temp = score[i];
                score[i] = score[j];
                score[j] = temp;
                temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }
    mgResultBoard_Rank[0].rank = 0;
    mgResultBoard_Rank[0].player = order[0];
    for (j = 1, i = 0, count = 0; j < 4; j++) {
        count++;
        if (score[j - 1] != score[j]) {
            i = count;
        }
        mgResultBoard_Rank[j].rank = i;
        mgResultBoard_Rank[j].player = order[j];
    }
    for (j = 0; j < 4; j++) {
        player[j] = mgResultBoard_Rank[j].player;
        rank[j] = mgResultBoard_Rank[j].rank;
    }
    for (j = 0; j < 4; j++) {
        mgResultBoard_Rank[player[j]].player = j;
        mgResultBoard_Rank[player[j]].rank = rank[j];
    }
}

// Keeps the coins that were won, at most up to 999.
void mgResultBoard_BonusSet(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        mgResultBoard_CoinsOld[i] = gPlayers[i].coins;
        mgResultBoard_BonusLimit[i] =  gPlayers[i].coins_mg_bonus;
        mgResultBoard_MgCoinLimit[i] = gPlayers[i].coins_mg;
        if ((gPlayers[i].coins + mgResultBoard_BonusLimit[i] + mgResultBoard_MgCoinLimit[i]) > 999) {
            mgResultBoard_BonusLimit[i] = 999 - gPlayers[i].coins;
            mgResultBoard_MgCoinLimit[i] = 0;
        }
        if ((gPlayers[i].coins + mgResultBoard_BonusLimit[i] + mgResultBoard_MgCoinLimit[i] < 0)) {
            mgResultBoard_BonusLimit[i] = -gPlayers[i].coins;
            mgResultBoard_MgCoinLimit[i] = 0;
        }
        gPlayers[i].coins_total += gPlayers[i].coins_mg;
        gPlayers[i].coins_total += gPlayers[i].coins_mg_bonus;
        mgResultBoard_BonusCoins[i] = gPlayers[i].coins_mg_bonus;
        mgResultBoard_MgCoins[i] = gPlayers[i].coins_mg;
    }
}

// Creates the windows with the won coins.
void mgResultBoard_BonusSprCreate(void) {
    s16 columns[4];
    s16 columns2[4];
    s16 digits[4][3];
    s16 digits2[4][3];
    void *data;
    s32 i;
    s32 j;
    s32 member;

    for (i = 0; i < 4; i++) {
        SPLIT_DIGITS(ABS(mgResultBoard_BonusCoins[i]), digits[i]);
        COUNT_COLUMNS(ABS(mgResultBoard_BonusCoins[i]), columns[i]);
        SPLIT_DIGITS(ABS(mgResultBoard_MgCoins[i]), digits2[i]);
        COUNT_COLUMNS(ABS(mgResultBoard_MgCoins[i]), columns2[i]);
    }
    for (i = 0; i < 4; i++) {
        member = 0;
        mgResultBoard_BonusGroupLast = SprCreate(6, 5);
        mgResultBoard_BonusGroup[i] = mgResultBoard_BonusGroupLast;
        mgResultBoard_MgCoinGroupLast = SprCreate(6, 5);
        mgResultBoard_MgCoinGroup[i] = mgResultBoard_MgCoinGroupLast;
        data = DataRead(0xC0000);
        mgResultBoard_BonusIconAnim[i] = SprAnimRead(data);
        DataClose(data);
        data = DataRead(0xC0001);
        mgResultBoard_MgCoinIconAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mgResultBoard_BonusGroupLast, member, mgResultBoard_BonusIconAnim[i], 0);
        SprAnimSet(mgResultBoard_MgCoinGroupLast, member, mgResultBoard_MgCoinIconAnim[i], 0);
        HuSprParentSet(mgResultBoard_BonusGroupLast, member, -1);
        HuSprParentSet(mgResultBoard_MgCoinGroupLast, member, -1);
        SprAttrSet(mgResultBoard_BonusGroupLast, member, HUSPR_ATTR_DISPOFF);
        SprAttrSet(mgResultBoard_MgCoinGroupLast, member, HUSPR_ATTR_DISPOFF);
        if (_CheckFlag(FLAG_STADIUM)) {
            SprPosSet(mgResultBoard_BonusGroupLast, member, mgResultBoard_FacePosB[mgResultBoard_Rank[i].player].x - 32, mgResultBoard_FacePosB[mgResultBoard_Rank[i].player].y - 16);
            SprPosSet(mgResultBoard_MgCoinGroupLast, member, mgResultBoard_FacePosB[mgResultBoard_Rank[i].player].x + 32, mgResultBoard_FacePosB[mgResultBoard_Rank[i].player].y + 16);
        } else {
            SprPosSet(mgResultBoard_BonusGroupLast, member, mgResultBoard_FacePosA[mgResultBoard_Rank[i].player].x - 32, mgResultBoard_FacePosA[mgResultBoard_Rank[i].player].y - 16);
            SprPosSet(mgResultBoard_MgCoinGroupLast, member, mgResultBoard_FacePosA[mgResultBoard_Rank[i].player].x + 32, mgResultBoard_FacePosA[mgResultBoard_Rank[i].player].y + 16);
        }
        member++;

        SprAnimSet(mgResultBoard_BonusGroupLast, member, mgResultBoard_BonusIconAnim[i], 0);
        SprAnimSet(mgResultBoard_MgCoinGroupLast, member, mgResultBoard_MgCoinIconAnim[i], 0);
        HuSprAnmModeSet(mgResultBoard_BonusGroupLast, member, HUSPR_ANM_FRAMES);
        HuSprAnmModeSet(mgResultBoard_MgCoinGroupLast, member, HUSPR_ANM_FRAMES);
        SprPrioSet(mgResultBoard_BonusGroupLast, member, 5);
        SprPrioSet(mgResultBoard_MgCoinGroupLast, member, 5);
        SprAttrSet(mgResultBoard_BonusGroupLast, member, HUSPR_ATTR_XLU);
        SprAttrSet(mgResultBoard_MgCoinGroupLast, member, HUSPR_ATTR_XLU);
        SprPosSet(mgResultBoard_BonusGroupLast, member, 0, 0);
        SprPosSet(mgResultBoard_MgCoinGroupLast, member, 0, 0);
        HuSprParentSet(mgResultBoard_BonusGroupLast, member, 0);
        HuSprParentSet(mgResultBoard_MgCoinGroupLast, member, 0);
        member++;

        for (j = 0; j < 3; j++, member++) {
            data = DataRead(0xC000D);
            mgResultBoard_BonusDigitAnim[i][j] = SprAnimRead(data);
            DataClose(data);
            data = DataRead(0xC000D);
            mgResultBoard_MgCoinDigitAnim[i][j] = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(mgResultBoard_BonusGroupLast, member, mgResultBoard_BonusDigitAnim[i][j], 0);
            SprAnimSet(mgResultBoard_MgCoinGroupLast, member, mgResultBoard_MgCoinDigitAnim[i][j], 0);
            HuSprAnmModeSet(mgResultBoard_BonusGroupLast, member, HUSPR_ANM_FRAMES);
            HuSprAnmModeSet(mgResultBoard_MgCoinGroupLast, member, HUSPR_ANM_FRAMES);
            SprPrioSet(mgResultBoard_BonusGroupLast, member, 4);
            SprPrioSet(mgResultBoard_MgCoinGroupLast, member, 4);
            SprAttrSet(mgResultBoard_BonusGroupLast, member, HUSPR_ATTR_XLU);
            SprAttrSet(mgResultBoard_MgCoinGroupLast, member, HUSPR_ATTR_XLU);
            HuSprAnmSet(mgResultBoard_BonusGroupLast, member, digits[i][j], 0);
            HuSprAnmSet(mgResultBoard_MgCoinGroupLast, member, digits2[i][j], 0);
            HuSprParentSet(mgResultBoard_BonusGroupLast, member, 0);
            HuSprParentSet(mgResultBoard_MgCoinGroupLast, member, 0);
            HuSprAnmSpeedSet(mgResultBoard_BonusGroupLast, member, 0.0f);
            HuSprAnmSpeedSet(mgResultBoard_MgCoinGroupLast, member, 0.0f);
            SprPosSet(mgResultBoard_BonusGroupLast, member, mgResultBoard_BonusDigitPos[columns[i]][j] + 4, -2);
            SprPosSet(mgResultBoard_MgCoinGroupLast, member, mgResultBoard_BonusDigitPos[columns2[i]][j] + 4, 2);
        }

        data = DataRead(0xC000D);
        mgResultBoard_BonusSignAnim[i] = SprAnimRead(data);
        DataClose(data);
        data = DataRead(0xC000D);
        mgResultBoard_MgCoinSignAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mgResultBoard_BonusGroupLast, member, mgResultBoard_BonusSignAnim[i], 0);
        SprAnimSet(mgResultBoard_MgCoinGroupLast, member, mgResultBoard_MgCoinSignAnim[i], 0);
        HuSprAnmModeSet(mgResultBoard_BonusGroupLast, member, HUSPR_ANM_FRAMES);
        HuSprAnmModeSet(mgResultBoard_MgCoinGroupLast, member, HUSPR_ANM_FRAMES);
        SprPrioSet(mgResultBoard_BonusGroupLast, member, 4);
        SprPrioSet(mgResultBoard_MgCoinGroupLast, member, 4);
        SprAttrSet(mgResultBoard_BonusGroupLast, member, HUSPR_ATTR_XLU);
        SprAttrSet(mgResultBoard_MgCoinGroupLast, member, HUSPR_ATTR_XLU);
        HuSprParentSet(mgResultBoard_BonusGroupLast, member, 0);
        HuSprParentSet(mgResultBoard_MgCoinGroupLast, member, 0);
        if (mgResultBoard_BonusCoins[i] >= 0) {
            HuSprAnmSet(mgResultBoard_BonusGroupLast, member, 11, 0);
            SprPosSet(mgResultBoard_BonusGroupLast, member, mgResultBoard_BonusDigitPos[columns[i]][2 - columns[i]] - 4, -2);
            HuSprAnmSet(mgResultBoard_MgCoinGroupLast, member, 11, 0);
            SprPosSet(mgResultBoard_MgCoinGroupLast, member, mgResultBoard_BonusDigitPos[columns2[i]][2 - columns2[i]] - 4, 2);
        } else {
            HuSprAnmSet(mgResultBoard_BonusGroupLast, member, 12, 0);
            SprPosSet(mgResultBoard_BonusGroupLast, member, mgResultBoard_BonusDigitPos[columns[i]][2 - columns[i]] - 4, -2);
            HuSprAnmSet(mgResultBoard_MgCoinGroupLast, member, 12, 0);
            SprPosSet(mgResultBoard_MgCoinGroupLast, member, mgResultBoard_BonusDigitPos[columns2[i]][2 - columns2[i]] - 4, 2);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            SprAttrSet(mgResultBoard_BonusGroup[i], j + 1, HUSPR_ATTR_DISPOFF);
            SprAttrSet(mgResultBoard_MgCoinGroup[i], j + 1, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Writes the bonus coins that are left to add.
void mgResultBoard_BonusNumUpdate(void) {
    s16 amount[4];
    s16 columns[4];
    s16 digits[4][3];
    s32 i;
    s32 j;
    s32 member;

    for (i = 0; i < 4; i++) {
        amount[i] = mgResultBoard_BonusCoins[i] - (gPlayers[i].coins - mgResultBoard_CoinsOld[i]);
        SPLIT_DIGITS(ABS(amount[i]), digits[i]);
        COUNT_COLUMNS(ABS(amount[i]), columns[i]);
    }
    for (i = 0; i < 4; i++) {
        member = 2;
        for (j = 0; j < 3; j++, member++) {
            HuSprAnmSet(mgResultBoard_BonusGroup[i], member, digits[i][j], 0);
            if (amount[i] == 0) {
                SprPosSet(mgResultBoard_BonusGroup[i], member, mgResultBoard_BonusDigitPos2[columns[i]][j], -2);
            } else {
                SprPosSet(mgResultBoard_BonusGroup[i], member, mgResultBoard_BonusDigitPos2[columns[i]][j] + 4, -2);
            }
        }
        if (amount[i] == 0) {
            SprPosSet(mgResultBoard_BonusGroup[i], member, -1000, -2);
            HuSprAnmSet(mgResultBoard_BonusGroup[i], member, 10, 0);
        } else {
            if (amount[i] > 0) {
                HuSprAnmSet(mgResultBoard_BonusGroup[i], member, 11, 0);
            } else {
                HuSprAnmSet(mgResultBoard_BonusGroup[i], member, 12, 0);
            }
            SprPosSet(mgResultBoard_BonusGroup[i], member, mgResultBoard_BonusDigitPos2[columns[i]][2 - columns[i]] - 4, -2);
        }
    }
}

// Writes the minigame coins that are left to add.
void mgResultBoard_MgCoinNumUpdate(void) {
    s16 amount[4];
    s16 columns[4];
    s16 digits[4][3];
    s32 i;
    s32 j;
    s32 member;

    for (i = 0; i < 4; i++) {
        amount[i] = mgResultBoard_MgCoins[i] - (gPlayers[i].coins - mgResultBoard_CoinsOld[i]);
        SPLIT_DIGITS(ABS(amount[i]), digits[i]);
        COUNT_COLUMNS(ABS(amount[i]), columns[i]);
    }
    for (i = 0; i < 4; i++) {
        member = 2;
        for (j = 0; j < 3; j++, member++) {
            HuSprAnmSet(mgResultBoard_MgCoinGroup[i], member, digits[i][j], 0);
            if (amount[i] == 0) {
                SprPosSet(mgResultBoard_MgCoinGroup[i], member, mgResultBoard_MgCoinDigitPos[columns[i]][j], 2);
            } else {
                SprPosSet(mgResultBoard_MgCoinGroup[i], member, mgResultBoard_MgCoinDigitPos[columns[i]][j] + 4, 2);
            }
        }
        if (amount[i] == 0) {
            SprPosSet(mgResultBoard_MgCoinGroup[i], member, -1000, -2);
            HuSprAnmSet(mgResultBoard_MgCoinGroup[i], member, 10, 0);
        } else {
            if (amount[i] > 0) {
                HuSprAnmSet(mgResultBoard_MgCoinGroup[i], member, 11, 0);
            } else {
                HuSprAnmSet(mgResultBoard_MgCoinGroup[i], member, 12, 0);
            }
            SprPosSet(mgResultBoard_MgCoinGroup[i], member, mgResultBoard_MgCoinDigitPos[columns[i]][2 - columns[i]] - 4, 2);
        }
    }
}

// Rows whose place changed leave and come back at the new place.
void mgResultBoard_RankMoveExec(void) {
    s16 row[4];
    s16 move[4];
    f32 phase[4];
    s8 used[4];
    s8 newRanks[4];
    s8 oldRanks[4];
    s16 speed;
    s32 place = 0;
    s32 i;
    s32 j;
    s32 member;
    s32 angle;
    s32 dx;
    s32 frame;

    for (i = 0; i < 4; i++) {
        mgResultBoard_RankOld[i] = mgResultBoard_Rank[i];
    }
    mgResultBoard_RankSet();
    speed = (mgResultBoard_SkipF != 0) ? 3 : 1;
    for (i = 0; i < 4; i++) {
        oldRanks[mgResultBoard_RankOld[i].player] = mgResultBoard_RankOld[i].rank;
        newRanks[mgResultBoard_Rank[i].player] = mgResultBoard_Rank[i].rank;
    }
    for (i = 0, member = 0; i < 4; i++) {
        for (j = 0; j < 4; j++, member++) {
            if (mgResultBoard_RankOld[j].rank == i) {
                if (newRanks[mgResultBoard_RankOld[j].player] != oldRanks[mgResultBoard_RankOld[j].player] || i != mgResultBoard_Rank[j].rank) {
                    SprAttrSet(mgResultBoard_PlaceGroup, member + 1, HUSPR_ATTR_DISPOFF);
                }
            }
        }
    }

    for (angle = 0, move[0] = 0; angle < 90; angle += speed * 5) {
        dx = sindf(angle) * -30.0f * speed;
        move[0] += dx;
        for (i = 0, member = 0; i < 4; i++) {
            if (PLACE_CHANGED(i)) {
                mgResultBoard_SprPosAdd(mgResultBoard_FaceGroup, i + 1, dx, 0);
                mgResultBoard_SprPosAdd(mgResultBoard_FaceFrameGroup, i + 1, dx * 2, 0);
                mgResultBoard_SprPosAdd(mgResultBoard_StarGroup, i + 1, dx, 0);
                mgResultBoard_SprPosAdd(mgResultBoard_CoinGroup, i + 1, dx, 0);
                mgResultBoard_SprPosAdd(mgResultBoard_NumGroup[i], 0, dx, 0);
                mgResultBoard_SprPosAdd(mgResultBoard_NumGroup[i + 4], 0, dx, 0);
            }
            for (j = 0; j < 3; j++, member++) {
                if (PLACE_CHANGED(i)) {
                    mgResultBoard_SprPosAdd(mgResultBoard_PlusGroup, member + 1, dx, 0);
                }
            }
        }
        HuPrcVSleep();
    }

    for (i = 0; i < 4; i++) {
        if (PLACE_CHANGED(i)) {
            used[mgResultBoard_RankOld[i].player] = FALSE;
        } else {
            used[mgResultBoard_RankOld[i].player] = TRUE;
        }
    }
    for (i = 0, member = 0; i < 4; i++) {
        if (PLACE_CHANGED(i)) {
            for (place = mgResultBoard_Rank[i].rank; place < 4; place++) {
                if (!used[place]) {
                    used[place] = TRUE;
                    break;
                }
            }
            if (place >= 4) {
                place = 0;
            }
            mgResultBoard_SprPosYSet(mgResultBoard_FaceGroup, i + 1, mgResultBoard_FacePosA[place].y);
            mgResultBoard_SprPosYSet(mgResultBoard_FaceFrameGroup, i + 1, mgResultBoard_FacePosA[place].y * 2);
            mgResultBoard_SprPosYSet(mgResultBoard_StarGroup, i + 1, mgResultBoard_StarPos[place].y);
            if (_CheckFlag(FLAG_STADIUM)) {
                mgResultBoard_SprPosYSet(mgResultBoard_CoinGroup, i + 1, mgResultBoard_CoinPosB[place].y);
            } else {
                mgResultBoard_SprPosYSet(mgResultBoard_CoinGroup, i + 1, mgResultBoard_CoinPosA[place].y);
            }
            mgResultBoard_SprPosYSet(mgResultBoard_NumGroup[i], 0, mgResultBoard_NumPosA[place].y);
            if (_CheckFlag(FLAG_STADIUM)) {
                mgResultBoard_SprPosYSet(mgResultBoard_NumGroup[i + 4], 0, mgResultBoard_NumPosB[place].y);
            } else {
                mgResultBoard_SprPosYSet(mgResultBoard_NumGroup[i + 4], 0, mgResultBoard_NumPosA[place].y);
            }
        }
        for (j = 0; j < 3; j++, member++) {
            if (PLACE_CHANGED(i)) {
                if (_CheckFlag(FLAG_STADIUM)) {
                    mgResultBoard_SprPosYSet(mgResultBoard_PlusGroup, member + 1, mgResultBoard_CoinPosB[place].y + 4);
                } else {
                    mgResultBoard_SprPosYSet(mgResultBoard_PlusGroup, member + 1, mgResultBoard_CoinPosA[place].y + 4);
                }
            }
        }
        if (mgResultBoard_RankOld[i].rank == mgResultBoard_Rank[i].rank) {
            HuSprAnmSet(mgResultBoard_FaceGroup, i + 1, 0, 0);
        } else if (mgResultBoard_RankOld[i].rank > mgResultBoard_Rank[i].rank) {
            HuSprAnmSet(mgResultBoard_FaceGroup, i + 1, 1, 0);
        } else {
            HuSprAnmSet(mgResultBoard_FaceGroup, i + 1, 2, 0);
        }
    }

    for (angle = 0, dx = 0; angle < 90; angle += speed * 5) {
        dx += sindf(angle) * 25.0f * speed;
    }
    if (move[0] >= 0) {
        dx += move[0];
    } else {
        dx -= move[0];
    }
    for (i = 0; i < 4; i++) {
        if (PLACE_CHANGED(i)) {
            row[i] = mgResultBoard_Rank[i].rank * 8;
            mgResultBoard_SprPosAdd(mgResultBoard_FaceGroup, i + 1, dx, 0);
            mgResultBoard_SprPosAdd(mgResultBoard_FaceFrameGroup, i + 1, dx * 2, 0);
            mgResultBoard_SprPosAdd(mgResultBoard_StarGroup, i + 1, dx, 0);
            mgResultBoard_SprPosAdd(mgResultBoard_CoinGroup, i + 1, dx, 0);
            mgResultBoard_SprPosAdd(mgResultBoard_NumGroup[i], 0, dx, 0);
            mgResultBoard_SprPosAdd(mgResultBoard_NumGroup[i + 4], 0, dx, 0);
            for (j = 0; j < 3; j++) {
                mgResultBoard_SprPosAdd(mgResultBoard_PlusGroup, i * 3 + j + 1, dx, 0);
            }
        } else {
            row[i] = -1;
        }
        phase[i] = 0.0f;
    }

    frame = 0;
    do {
        for (i = 0; i < 4; i++) {
            if (row[i] >= 0) {
                if (mgResultBoard_SkipF != 0) {
                    row[i] = 0;
                }
                if (row[i] < frame) {
                    move[i] = -sindf(phase[i]) * (speed * 25);
                    mgResultBoard_SprPosAdd(mgResultBoard_FaceGroup, i + 1, move[i], 0);
                    mgResultBoard_SprPosAdd(mgResultBoard_FaceFrameGroup, i + 1, move[i] * 2, 0);
                    mgResultBoard_SprPosAdd(mgResultBoard_StarGroup, i + 1, move[i], 0);
                    mgResultBoard_SprPosAdd(mgResultBoard_CoinGroup, i + 1, move[i], 0);
                    mgResultBoard_SprPosAdd(mgResultBoard_NumGroup[i], 0, move[i], 0);
                    mgResultBoard_SprPosAdd(mgResultBoard_NumGroup[i + 4], 0, move[i], 0);
                    for (j = 0; j < 3; j++) {
                        mgResultBoard_SprPosAdd(mgResultBoard_PlusGroup, i * 3 + j + 1, move[i], 0);
                    }
                    phase[i] += speed * 5;
                    if (phase[i] >= 90.0f) {
                        row[i] = -1;
                        if (mgResultBoard_SkipF == 0) {
                            omVibrate(i, 5, 0, 5);
                        }
                    }
                }
            }
        }
        HuPrcVSleep();
        frame++;
    } while (row[0] >= 0 || row[1] >= 0 || row[2] >= 0 || row[3] >= 0);

    for (i = 0, member = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (mgResultBoard_Rank[j].rank == i) {
                SprAttrReset(mgResultBoard_PlaceGroup, member + 1, HUSPR_ATTR_DISPOFF);
                if (_CheckFlag(FLAG_STADIUM)) {
                    SprPosSet(mgResultBoard_PlaceGroup, member + 1, mgResultBoard_PlacePosB[mgResultBoard_Rank[j].player].x, mgResultBoard_PlacePosB[mgResultBoard_Rank[j].player].y);
                } else {
                    SprPosSet(mgResultBoard_PlaceGroup, member + 1, mgResultBoard_PlacePosA[mgResultBoard_Rank[j].player].x, mgResultBoard_PlacePosA[mgResultBoard_Rank[j].player].y);
                }
            } else {
                if (_CheckFlag(FLAG_STADIUM)) {
                    SprPosSet(mgResultBoard_PlaceGroup, member + 1, -1000, mgResultBoard_PlacePosB[j].y);
                } else {
                    SprPosSet(mgResultBoard_PlaceGroup, member + 1, -1000, mgResultBoard_PlacePosA[j].y);
                }
            }
            member++;
        }
    }
}

// How many coins are added in a frame.
void mgResultBoard_CoinAddInit(s16 time, s32 which) {
    s16 i;
    s16 amount;
    f32 step;

    for (i = 0; i < 4; i++) {
        mgResultBoard_CoinsOld[i] = gPlayers[i].coins;
        if (which == 0) {
            amount = mgResultBoard_BonusLimit[i];
        } else {
            amount = mgResultBoard_MgCoinLimit[i];
        }
        if (ABS(amount) <= time) {
            if (amount >= 0) {
                mgResultBoard_CoinAddStep[i] = 1;
            } else {
                mgResultBoard_CoinAddStep[i] = -1;
            }
        } else {
            step = (f32) amount / time;
            if (amount >= 0) {
                step += 0.5f;
            } else {
                step -= 0.5f;
            }
            mgResultBoard_CoinAddStep[i] = step;
        }
        mgResultBoard_CoinAddCount[i] = 0;
    }
}

// NO-EFFECT-REVIEW: the table values are doubled and halved again. The code is the same without it, but the stack frame in the ROM
// is 16 bytes larger, which this accounts for.
s8 mgResultBoard_CoinAddUpdate(s32 which) {
    s8 upCounted = 0;
    s8 downCounted = 0;
    s8 playUp = 0;
    s8 playDown = 0;
    s8 i;
    s8 finished;
    s32 total;
    s32 next;
    s32 count = 4;

    for (i = 0, finished = 0; i < count; i++) {
        if (which == 0) {
            total = (mgResultBoard_BonusLimit[i] << 1) / 2;
        } else {
            total = (mgResultBoard_MgCoinLimit[i] << 1) / 2;
        }
        if (mgResultBoard_CoinAddCount[i] != total) {
            next = ABS(mgResultBoard_CoinAddCount[i] + mgResultBoard_CoinAddStep[i]);
            if (ABS(total) < next) {
                MBPlayerCoinAdd(i, total - mgResultBoard_CoinAddCount[i]);
                mgResultBoard_CoinAddCount[i] = total;
            } else {
                mgResultBoard_CoinAddCount[i] += mgResultBoard_CoinAddStep[i];
                MBPlayerCoinAdd(i, mgResultBoard_CoinAddStep[i]);
            }
            if (!upCounted && mgResultBoard_CoinAddStep[i] > 0) {
                if (mgResultBoard_BonusSeTimer < 2) {
                    playUp = 1;
                }
                mgResultBoard_BonusSeTimer++;
                if (mgResultBoard_BonusSeTimer >= 3) {
                    mgResultBoard_BonusSeTimer = 0;
                }
                upCounted = 1;
            }
            if (!downCounted && mgResultBoard_CoinAddStep[i] < 0) {
                if (mgResultBoard_CoinSeTimer < 2) {
                    playDown = 1;
                }
                mgResultBoard_CoinSeTimer++;
                if (mgResultBoard_CoinSeTimer >= 3) {
                    mgResultBoard_CoinSeTimer = 0;
                }
                downCounted = 1;
            }
        } else {
            finished++;
        }
    }
    if (playUp == 1) {
        HuAudFXPlay(9);
    } else if (playDown == 1) {
        HuAudFXPlay(0x33C);
    }
    return finished > 3;
}

// Frees the windows with the won coins.
void mgResultBoard_BonusSprKill(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        SprAnimKill(mgResultBoard_BonusIconAnim[i]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            SprAnimKill(mgResultBoard_BonusDigitAnim[i][j]);
        }
    }
    for (i = 0; i < 4; i++) {
        SprAnimKill(mgResultBoard_BonusSignAnim[i]);
    }
    for (i = 0; i < 4; i++) {
        SprKill(mgResultBoard_BonusGroup[i]);
    }
}
