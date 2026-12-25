/*
 * World 8 of the Mini-Game Coaster, with the stages 36 to 41. Every stage is a space of the map that starts a minigame.
 * Entries: ...OvlEntryNew for a new start in this world, ...OvlEntryMap for the map, ...OvlEntryResult after a minigame.
 * The functions with Result show the page after a minigame with lives, coins and wins in a row; the ones with Save
 * belong to the save space. The nine worlds (overlays 64 to 6C) share this code, moving the car is done in
 * src/74AA0.c.
 * Mario Party 3 has no coaster.
 */
#include "common.h"
#include "game/board.h"
#include "game/coaster.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/mgno.h"

/* a board space that is replaced once a Mini-Game Coaster flag is set */
typedef struct FlagSpace {
    /* 0x00 */ s16 space;
    /* 0x02 */ u16 flag;
} FlagSpace;

extern FlagSpace coasterWorld8_SpaceFlagTbl[]; // spaces that open with a flag
extern s32 coasterWorld8_SaveFaceFile[]; // faces of the characters
extern s32 coasterWorld8_SaveMesTbl[]; // texts of the save window
extern s32 coasterWorld8_SaveLevelMesTbl[]; // names of the difficulties
extern s32 coasterWorld8_SaveStarMesTbl[]; // message before saving, by difficulty
extern s16 coasterWorld8_SaveWinPos[7][2]; /* positions of the windows */
extern event_table_entry coasterWorld8_MasuEventTbl[]; // events of the spaces
extern s32 coasterWorld8_ResultTitleFile[][2]; // pictures for won and lost
extern s32 coasterWorld8_ResultFrameFile[]; // pictures of the frame
extern s8 coasterWorld8_ResultNumF; // are the numbers shown
extern s8 coasterWorld8_ResultGameOverF; // the game over is finished
extern s8 coasterWorld8_ResultChoice; // what was chosen after it, or -1
extern s8 coasterWorld8_ResultEndF; // the result ends
extern s8 coasterWorld8_ResultLoseF; // is the figure sad
extern s16 coasterWorld8_ResultCoins; // coins that were added so far
extern s16 coasterWorld8_ResultNumPos[][2]; // places of the numbers
extern s16 coasterWorld8_ResultDigitPos[][4]; // x of the digits, by their count
extern s8 coasterWorld8_ResultObjNo[]; // figure of each character
extern s32 coasterWorld8_ResultMotionDir[]; // folder of the motions of each character
extern s16 coasterWorld8_ResultDigitPos2[][4]; // x of the digits, by their count
extern u8 coasterWorld8_CoinGoalTblA[]; // coins that are needed in a minigame
extern u8 coasterWorld8_CoinGoalTblB[]; // coins that are needed in another minigame
extern u8 coasterWorld8_CoinGoalTblC[]; // coins that are needed in a third minigame
extern CoasterWork coasterWorld8_SaveWork; // the saved game that is shown
extern s32 coasterWorld8_SaveWin[7]; /* windows */
extern MBSprSet *coasterWorld8_SaveFaceSpr; // face on the window
extern char coasterWorld8_SaveGameText[]; // number of the minigame as text
extern char coasterWorld8_SaveLivesText[]; // lives as text
extern char coasterWorld8_SaveCoinsText[]; // coins as text
extern s32 coasterWorld8_ResultWin; // window behind the result
extern s16 coasterWorld8_ResultWinF; // was the minigame won
extern s16 coasterWorld8_ResultCoinsOld; // coins before the minigame
extern s16 coasterWorld8_ResultLivesOld; // lives before the minigame
extern s32 coasterWorld8_ResultNumAnim; // picture of the digits
extern s32 coasterWorld8_ResultTitleGroup; // the title
extern s32 coasterWorld8_ResultTitleAnim; // its picture
extern s32 coasterWorld8_ResultFrameGroup; // the frame
extern s32 coasterWorld8_ResultFrameAnim; // its picture
extern s32 coasterWorld8_ResultIconAnim[]; // pictures of coin and heart
extern s32 coasterWorld8_ResultCrossAnim[]; // pictures of the x signs
extern s32 coasterWorld8_ResultDigitAnim[][4]; // pictures of the digits
extern s32 coasterWorld8_ResultNumGroup[]; // the numbers
extern Vec coasterWorld8_ResultCameraPos; // position of the camera
extern Vec coasterWorld8_ResultCameraAt; // what the camera looks at
extern Vec coasterWorld8_ResultCameraUp; // where up is
extern Vec coasterWorld8_ResultViewScale; // size of the picture
extern Vec coasterWorld8_ResultViewTrans; // middle of the picture
extern Process *coasterWorld8_ResultCameraTask; // task of the camera
extern Process *coasterWorld8_ResultObjTask; // task of the figures
extern Object *coasterWorld8_ResultPlayerObj; // the player
extern Object *coasterWorld8_ResultPartnerObj; // the partner
extern Object *coasterWorld8_ResultStageObj; // object 170 of the result

void coasterWorld8_SaveWinCreate(void);
void coasterWorld8_SaveExec(void);
void coasterWorld8_StageNameExec(s32);
void coasterWorld8_Setup(void);
void coasterWorld8_ResultInit(void);
void coasterWorld8_ResultNumUpdate(void);
void coasterWorld8_ResultProc(void);

// Shows the spaces whose flag is set.
void coasterWorld8_SpaceFlagUpdate(void) {
    FlagSpace *entry;

    for (entry = coasterWorld8_SpaceFlagTbl; entry->space >= 0; entry++) {
        if (coaster_FlagCheck(entry->flag)) {
            MBMasuTypeSet(entry->space, 1);
        }
    }
}

// Flag of the save data that is shown.
s32 coasterWorld8_SaveFlagGet(s32 flag) {
    return coasterWorld8_SaveWork.flags[flag / 8] & (1 << (flag % 8));
}

// Shows what is in the save file.
void coasterWorld8_SaveWinCreate(void) {
    s16 size[2];
    void *data;
    s32 i;

    coasterWorld8_SaveFaceSpr = MBSprSetCreate(1, 0);
    data = DataRead(coasterWorld8_SaveFaceFile[coasterWorld8_SaveWork.character[0]]);
    coasterWorld8_SaveFaceSpr->model[0] = SprAnimRead(data);
    SprAnimSet(coasterWorld8_SaveFaceSpr->spriteGroup, 0, coasterWorld8_SaveFaceSpr->model[0], 0);
    SprPrioSet(coasterWorld8_SaveFaceSpr->spriteGroup, 0, 16);
    SprAttrSet(coasterWorld8_SaveFaceSpr->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(coasterWorld8_SaveFaceSpr->spriteGroup, 0, 62, 95);
    DataClose(data);
    coasterWorld8_SaveWin[6] = MBWinBlankCharCreate(coasterWorld8_SaveWinPos[6][0], coasterWorld8_SaveWinPos[6][1], 24, 5);
    for (i = 0; i < 4; i++) {
        HuWinMesMaxSizeGet(1, size, coasterWorld8_SaveMesTbl[i]);
        coasterWorld8_SaveWin[i] = HuWinCreate(coasterWorld8_SaveWinPos[i][0], coasterWorld8_SaveWinPos[i][1], size[0], size[1], 0, 0);
        HuWinBGTPLvlSet(coasterWorld8_SaveWin[i], 0);
        HuWinMesSpeedSet(coasterWorld8_SaveWin[i], 0);
        HuWinMesSet(coasterWorld8_SaveWin[i], coasterWorld8_SaveMesTbl[i], -1, -1);
    }
    i = 4;
    HuWinMesMaxSizeGet(1, size, coasterWorld8_SaveLevelMesTbl[coasterWorld8_SaveWork.difficulty]);
    coasterWorld8_SaveWin[i] = HuWinCreate(coasterWorld8_SaveWinPos[i][0], coasterWorld8_SaveWinPos[i][1], size[0], size[1], 0, 0);
    HuWinBGTPLvlSet(coasterWorld8_SaveWin[i], 0);
    HuWinMesSpeedSet(coasterWorld8_SaveWin[i], 0);
    HuWinMesSet(coasterWorld8_SaveWin[i], coasterWorld8_SaveLevelMesTbl[coasterWorld8_SaveWork.difficulty], -1, -1);
    sprintf(coasterWorld8_SaveGameText, "%2d", coasterWorld8_SaveWork.minigame);
    HuWinInsertMesSizeSet((u32)coasterWorld8_SaveGameText, 0);
    sprintf(coasterWorld8_SaveLivesText, "%2d", coasterWorld8_SaveWork.lives);
    HuWinInsertMesSizeSet((u32)coasterWorld8_SaveLivesText, 1);
    sprintf(coasterWorld8_SaveCoinsText, "%2d", coasterWorld8_SaveWork.coins);
    HuWinInsertMesSizeSet((u32)coasterWorld8_SaveCoinsText, 2);
    i = 5;
    HuWinMesMaxSizeGet(1, size, coasterWorld8_SaveMesTbl[i]);
    coasterWorld8_SaveWin[i] = HuWinCreate(coasterWorld8_SaveWinPos[i][0], coasterWorld8_SaveWinPos[i][1], size[0], size[1] * 2, 0, 0);
    HuWinData[coasterWorld8_SaveWin[i]].charH = 18;
    HuWinBGTPLvlSet(coasterWorld8_SaveWin[i], 0);
    HuWinMesSpeedSet(coasterWorld8_SaveWin[i], 0);
    HuWinInsertMesSet(coasterWorld8_SaveWin[i], (u32)coasterWorld8_SaveGameText, 0);
    HuWinInsertMesSet(coasterWorld8_SaveWin[i], (u32)coasterWorld8_SaveLivesText, 1);
    HuWinInsertMesSet(coasterWorld8_SaveWin[i], (u32)coasterWorld8_SaveCoinsText, 2);
    HuWinMesSet(coasterWorld8_SaveWin[i], coasterWorld8_SaveMesTbl[i], -1, -1);
}

// Removes that.
void coasterWorld8_SaveWinKill(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        HuWinKill(coasterWorld8_SaveWin[i]);
    }
    MBSprSetKill(coasterWorld8_SaveFaceSpr);
}

// GOTO-REVIEW: asks for the save file again. Tried: while (TRUE), for (;;) and do...while, with continue or break at the retries, and with
// the messages at the end inside or after the loop. In every real loop the compiler keeps the message position and the address of the save
// data in saved registers. The ROM loads them again each time.
void coasterWorld8_SaveExec(void) {
    char str[8];
    s32 choice;

retry:
    sprintf(str, "%d", coasterWork.world + 1);
    sMBDlgWinInsertCreate(41, 0x5CD, (s32)str, 0, 0, 0, 0, 170);
    choice = HuWinChoiceWait(mbDlgWinId, 0, 1);
    MBDlgWinClose();
    MBDlgWinKill();
    HuPrcVSleep();
    if (choice == 0) {
        SLReadCoaster(&coasterWorld8_SaveWork);
        if (coasterWorld8_SaveFlagGet(0)) {
            coasterWorld8_SaveWinCreate();
            sprintf(str, "%d", coasterWorld8_SaveWork.world + 1);
            sMBDlgWinInsertCreate(41, 0x5CF, (s32)str, 0, 0, 0, 0, 170);
            choice = HuWinChoiceWait(mbDlgWinId, 0, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            HuPrcVSleep();
            coasterWorld8_SaveWinKill();
            if (choice != 0) {
                goto retry;
            }
        }
        coaster_FlagSet(0);
        _ClearFlag(FLAG_BOARD_SAVED);
        SLSaveCoaster();
        SLReadCoaster(&coasterWorld8_SaveWork);
        coasterWorld8_SaveWinCreate();
        sMBDlgWinInsertCreate(41, 0x5D0, 0, 0, 0, 0, 0, 170);
        choice = HuWinChoiceWait(mbDlgWinId, 0, 1);
        MBDlgWinClose();
        MBDlgWinKill();
        coasterWorld8_SaveWinKill();
        if (choice == 1) {
            MBDlgWinExecY(41, 0x5D1, 170);
            HuAudSeqFadeOut(90);
            InitFadeOut(0, 16);
            HuPrcSleep(17);
            coaster_Exit();
            coaster_OvlEnd();
            omOvlReturnEx(1);
            omOvlKill();
            HuPrcVSleep();
        }
    } else {
        sMBDlgWinInsertCreate(41, 0x5CE, 0, 0, 0, 0, 0, 170);
        choice = HuWinChoiceWait(mbDlgWinId, 0, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        if (choice != 0) {
            goto retry;
        }
    }
    if (coasterWork.difficulty == 0 && coasterWork.world == 2) {
        MBDlgWinExecY(41, 0x5D3, 170);
    } else if (coasterWork.difficulty == 1 && coasterWork.world == 5) {
        MBDlgWinExecY(41, 0x5D5, 170);
    } else if (coasterWork.difficulty == 2 && coasterWork.world == 7) {
        MBDlgWinExecY(41, 0x5D7, 170);
    } else if (coasterWork.difficulty == 2 && coasterWork.world == 8 && !coaster_FlagCheck(8)) {
        MBDlgWinExecY(41, 0x5D8, 170);
    } else if (coasterWork.difficulty == 2 && coasterWork.world == 8 && coaster_FlagCheck(8)) {
        str[0] = 24;
        str[1] = gPlayers[0].character;
        str[2] = 0;
        sMBDlgWinInsertCreate(41, 0x5D9, (s32)str, 0, 0, 0, 0, 170);
        MBDlgWinClose();
        MBDlgWinKill();
    } else {
        MBDlgWinExecY(41, coasterWorld8_SaveStarMesTbl[coasterWork.difficulty], 170);
    }
}

// Shows the name of the minigame of a stage and waits for A.
void coasterWorld8_StageNameExec(s32 stage) {
    s16 size[2];
    s32 name;
    s16 win;

    if (!coaster_FlagCheck(stage + 9)) {
        name = coaster_MgGet(stage) + 0x3D8;
        HuWinInsertMesSizeSetStrip((u8 *)name, 0);
        HuWinMesMaxSizeGet(1, size, 0x5C5);
        win = MBWinCreate(-1, size, 170);
        mbDlgWinId = win;
        HuWinInsertMesSetStrip(win, name, 0);
        HuWinMesSet(win, 0x5C5, -1, -1);
        HuWinPortraitOpen(win);
        sMBDlgWinTextWait(win, GwSystem.current_player_index);
        while (TRUE) {
            if (HuPadBtnDown[gPlayers[0].port] & A_BUTTON) {
                break;
            }
            HuPrcVSleep();
        }
        MBDlgWinClose();
        MBDlgWinKill();
        coaster_ExitMapSet();
    }
}

// Entry for a new game in this world.
void coasterWorld8_OvlEntryNew(void) {
    coasterWork.world = 7;
    omInitObjMan(10, 0);
    omOvlGotoEx(OVL_COASTER_WORLD8, 1, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Puts the player on the first space and clears the flags of the world.
void coasterWorld8_WorldInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    coaster_FlagClear(45);
    coaster_FlagClear(46);
    coaster_FlagClear(47);
    coaster_FlagClear(48);
    coaster_FlagClear(49);
    coaster_FlagClear(50);
    coaster_FlagSet(44);
    coaster_MgSet(-1);
    omOvlReturnEx(1);
}

// Prepares map, light and models.
void coasterWorld8_Setup(void) {
    omInitObjMan(80, 40);
    Hu3DCamInit(2);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    coaster_ObjectSetup(54, 78);
    MBMasuEventTblAdd(coasterWorld8_MasuEventTbl);
    coasterWorld8_SpaceFlagUpdate();
}

// Entry of the map.
void coasterWorld8_OvlEntryMap(void) {
    coasterWorld8_Setup();
    coaster_MapStart(0);
    PlayMusic(79);
}

// Event of the space with stage 36.
void coasterWorld8_StageSpace36(void) {
    coaster_MgSet(36);
    coasterWorld8_StageNameExec(36);
}

// Event of the space with stage 37.
void coasterWorld8_StageSpace37(void) {
    coaster_MgSet(37);
    coasterWorld8_StageNameExec(37);
}

// Event of the space with stage 38.
void coasterWorld8_StageSpace38(void) {
    coaster_MgSet(38);
    coasterWorld8_StageNameExec(38);
}

// Event of the space with stage 39.
void coasterWorld8_StageSpace39(void) {
    coaster_MgSet(39);
    coasterWorld8_StageNameExec(39);
}

// Event of the space with stage 40.
void coasterWorld8_StageSpace40(void) {
    coaster_MgSet(40);
    coasterWorld8_StageNameExec(40);
}

// Event of the space with stage 41.
void coasterWorld8_StageSpace41(void) {
    coaster_MgSet(41);
    coasterWorld8_StageNameExec(41);
}

// Event of the save space.
void coasterWorld8_SaveSpace(void) {
    coaster_MgSet(-2);
    coasterWorld8_SaveExec();
}

// Event that leaves for another world.
void coasterWorld8_WorldChange8(void) {
    coaster_ExitWorldSet(8, 0, 1, 0);
}

// Loads the page that shows lives and coins after a minigame.
void coasterWorld8_ResultInit(void) {
    s16 digitCount[2];
    s16 digits[2][4];
    s16 value[2];
    void *data;
    s16 i;
    s16 j;
    s16 member;
    s32 group;

    coasterWorld8_ResultWin = HuWinCreate(0, 0, 320, 240, 0, WIN_CREATE_FREE);
    HuWinBGTPLvlSet(coasterWorld8_ResultWin, 200);
    HuWinBGColSet(coasterWorld8_ResultWin, 0, 0, 0);
    coasterWorld8_ResultTitleGroup = SprCreate(3, 5);
    SprPosSet(coasterWorld8_ResultTitleGroup, 0, 0, 0);
    data = DataRead(coasterWorld8_ResultTitleFile[coasterWorld8_ResultWinF][0]);
    coasterWorld8_ResultTitleAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(coasterWorld8_ResultTitleGroup, 1, coasterWorld8_ResultTitleAnim, 0);
    HuSprAnmModeSet(coasterWorld8_ResultTitleGroup, 1, HUSPR_ANM_FRAMES);
    SprPrioSet(coasterWorld8_ResultTitleGroup, 1, 16);
    SprAttrSet(coasterWorld8_ResultTitleGroup, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPosSet(coasterWorld8_ResultTitleGroup, 1, 160, 170);
    HuSprAnmSpeedSet(coasterWorld8_ResultTitleGroup, 1, 0.0f);
    coasterWorld8_ResultFrameGroup = SprCreate(3, 5);
    SprPosSet(coasterWorld8_ResultFrameGroup, 0, 0, 0);
    data = DataRead(coasterWorld8_ResultFrameFile[0]);
    coasterWorld8_ResultFrameAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(coasterWorld8_ResultFrameGroup, 1, coasterWorld8_ResultFrameAnim, 0);
    HuSprAnmModeSet(coasterWorld8_ResultFrameGroup, 1, HUSPR_ANM_FRAMES);
    SprPrioSet(coasterWorld8_ResultFrameGroup, 1, 16);
    SprAttrSet(coasterWorld8_ResultFrameGroup, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPosSet(coasterWorld8_ResultFrameGroup, 1, 160, 160);
    HuSprAnmSpeedSet(coasterWorld8_ResultTitleGroup, 1, 0.0f);
    value[0] = coasterWork.lives - coasterWorld8_ResultLivesOld;
    value[1] = gPlayers[0].coins_mg_bonus + gPlayers[0].coins_mg;
    for (i = 0; i < 2; i++) {
        digits[i][0] = ABS(value[i]) / 1000;
        digits[i][1] = (ABS(value[i]) - digits[i][0] * 1000) / 100;
        digits[i][2] = (ABS(value[i]) - digits[i][0] * 1000 - digits[i][1] * 100) / 10;
        digits[i][3] = ABS(value[i]) - digits[i][0] * 1000 - digits[i][1] * 100 - digits[i][2] * 10;
        digitCount[i] = 0;
        if (ABS(value[i]) >= 10) {
            digitCount[i] = 1;
        }
        if (ABS(value[i]) >= 100) {
            digitCount[i] = 2;
        }
        if (ABS(value[i]) >= 1000) {
            digitCount[i] = 3;
        }
    }
    for (i = 0; i < 2; i++) {
        member = 0;
        group = SprCreate(7, 5);
        coasterWorld8_ResultNumGroup[i] = group;
        if (i != 0) {
            if (value[i] >= 0) {
                data = DataRead(0xD0005);
            } else {
                data = DataRead(0xD0004);
            }
        } else {
            data = DataRead(0xD0004);
        }
        coasterWorld8_ResultIconAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, coasterWorld8_ResultIconAnim[i], 0);
        HuSprParentSet(group, member, -1);
        SprAttrSet(group, member, HUSPR_ATTR_DISPOFF);
        SprPosSet(group, member, coasterWorld8_ResultNumPos[i][0], coasterWorld8_ResultNumPos[i][1]);
        member++;
        SprAnimSet(group, member, coasterWorld8_ResultIconAnim[i], 0);
        HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
        SprPrioSet(group, member, 15);
        SprAttrSet(group, member, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(group, member, 0, 0);
        HuSprParentSet(group, member, 0);
        member++;
        for (j = 0; j < 4; j++) {
            data = DataRead(0xC000D);
            coasterWorld8_ResultDigitAnim[i][j] = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(group, member, coasterWorld8_ResultDigitAnim[i][j], 0);
            HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
            SprPrioSet(group, member, 14);
            SprAttrSet(group, member, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
            HuSprAnmSet(group, member, digits[i][j], 0);
            HuSprParentSet(group, member, 0);
            HuSprAnmSpeedSet(group, member, 0.0f);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(group, member, coasterWorld8_ResultDigitPos[digitCount[0]][j], 2);
                } else {
                    SprPosSet(group, member, coasterWorld8_ResultDigitPos[digitCount[i]][j] + 4, 2);
                }
            } else if (coasterWorld8_ResultWinF == 0) {
                if (value[i] == 0) {
                    SprPosSet(group, member, coasterWorld8_ResultDigitPos[digitCount[i]][j], 2);
                } else {
                    SprPosSet(group, member, coasterWorld8_ResultDigitPos[digitCount[i]][j] + 4, 2);
                }
            } else {
                HuSprColorSet(group, member, 255, 0, 0);
                SprPosSet(group, member, coasterWorld8_ResultDigitPos[digitCount[i]][j], 2);
            }
            member++;
        }
        data = DataRead(0xC000D);
        coasterWorld8_ResultCrossAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, coasterWorld8_ResultCrossAnim[i], 0);
        HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
        SprPrioSet(group, member, 14);
        SprAttrSet(group, member, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        HuSprParentSet(group, member, 0);
        HuSprAnmSpeedSet(group, member, 0.0f);
        if (i == 0) {
            if (value[0] == 0) {
                SprPosSet(group, member, -1000, 2);
                HuSprAnmSet(group, member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(group, member, 11, 0);
                } else {
                    HuSprAnmSet(group, member, 12, 0);
                }
                SprPosSet(group, member, coasterWorld8_ResultDigitPos[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (coasterWorld8_ResultWinF == 0) {
            if (value[i] == 0) {
                SprPosSet(group, member, -1000, 2);
                HuSprAnmSet(group, member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(group, member, 11, 0);
                } else {
                    HuSprAnmSet(group, member, 12, 0);
                }
                SprPosSet(group, member, coasterWorld8_ResultDigitPos[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(group, member, -1000, 2);
            HuSprAnmSet(group, member, 10, 0);
        }
    }
    group = SprCreate(7, 5);
    coasterWorld8_ResultNumGroup[2] = group;
    data = DataRead(0xD0005);
    coasterWorld8_ResultIconAnim[2] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, coasterWorld8_ResultIconAnim[2], 0);
    HuSprParentSet(group, 0, -1);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, coasterWorld8_ResultNumPos[0][0], coasterWorld8_ResultNumPos[0][1]);
    SprAnimSet(group, 1, coasterWorld8_ResultIconAnim[2], 0);
    HuSprAnmModeSet(group, 1, HUSPR_ANM_FRAMES);
    SprPrioSet(group, 1, 15);
    SprAttrSet(group, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 1, 0, 0);
    HuSprParentSet(group, 1, 0);
    data = DataRead(0xD0006);
    coasterWorld8_ResultNumAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 2, coasterWorld8_ResultNumAnim, 0);
    HuSprAnmModeSet(group, 2, HUSPR_ANM_FRAMES);
    SprPrioSet(group, 2, 14);
    SprAttrSet(group, 2, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 2, 0);
    SprPosSet(group, 2, 0, 2);
}

// Removes its window.
void coasterWorld8_ResultKill(void) {
    HuWinKill(coasterWorld8_ResultWin);
}

// Sets the camera of the two figures.
void coasterWorld8_ResultCameraSet(void) {
    Hu3DCamSetPerspective(1, 40.0f, 200.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(1, &coasterWorld8_ResultCameraPos, &coasterWorld8_ResultCameraAt, &coasterWorld8_ResultCameraUp);
    Hu3DCamUpdateMtx(1);
    CameraViewportSet(1, &coasterWorld8_ResultViewScale, &coasterWorld8_ResultViewTrans);
}

// Sets it each frame.
void coasterWorld8_ResultCameraProc(void) {
    while (TRUE) {
        coasterWorld8_ResultCameraSet();
        HuPrcVSleep();
    }
}

// Keeps the figures in their places.
void coasterWorld8_ResultObjProc(void) {
    Vec pos;
    Process *proc;

    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&pos, 0.0f, 0.0f, 0.0f);
    proc = MBPlayerPosMoveCreate(&coasterWorld8_ResultStageObj->coords, &pos, &coasterWorld8_ResultStageObj->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    Hu3DMotionAttrChange(coasterWorld8_ResultStageObj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    HuVecCopyXYZ(&coasterWorld8_ResultPlayerObj->coords, -6.27895f, 19.16755f, 0.0f);
    HuVecCopyXYZ(&coasterWorld8_ResultPartnerObj->coords, 5.623f, 19.16755f, 0.0f);
    HuPrcVSleep();
    MBModelHookReset(coasterWorld8_ResultPlayerObj->omObj1->model[0]);
    MBModelHookReset(coasterWorld8_ResultPartnerObj->omObj1->model[0]);
    HuPrcVSleep();
    MBVecForwardSet(&pos);
    proc = MBVecTurnCreate(&coasterWorld8_ResultPlayerObj->rot, &pos, &coasterWorld8_ResultPlayerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = MBVecTurnCreate(&coasterWorld8_ResultPartnerObj->rot, &pos, &coasterWorld8_ResultPartnerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    if (coasterWorld8_ResultWinF == 0) {
        MBMotionSet(coasterWorld8_ResultPlayerObj, 6, 0);
        MBMotionSet(coasterWorld8_ResultPartnerObj, 6, 0);
        CharVoicePlay(coasterWorld8_ResultMotionDir[coasterWork.character[0]] | 0x54);
    } else {
        MBMotionSet(coasterWorld8_ResultPlayerObj, 3, 0);
        MBMotionSet(coasterWorld8_ResultPartnerObj, 3, 0);
    }
    while (TRUE) {
        if (coasterWorld8_ResultLoseF != 0) {
            MBMotionSet(coasterWorld8_ResultPlayerObj, 5, 0);
            MBMotionSet(coasterWorld8_ResultPartnerObj, 5, 0);
            HuPrcSleep(30);
            break;
        }
        if (coasterWorld8_ResultEndF != 0) {
            break;
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(coasterWorld8_ResultPlayerObj, -1, 0, 10, 2);
    MBMotionShiftSet(coasterWorld8_ResultPartnerObj, -1, 0, 10, 2);
    HuVecCopyXYZ(&pos, -1.0f, 0.0f, 0.0f);
    proc = MBVecTurnCreate(&coasterWorld8_ResultPlayerObj->rot, &pos, &coasterWorld8_ResultPlayerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = MBVecTurnCreate(&coasterWorld8_ResultPartnerObj->rot, &pos, &coasterWorld8_ResultPartnerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    MBModelHookSet(coasterWorld8_ResultStageObj, "point1", coasterWorld8_ResultPlayerObj->omObj1->model[0]);
    MBModelHookSet(coasterWorld8_ResultStageObj, "point2", coasterWorld8_ResultPartnerObj->omObj1->model[0]);
    Hu3DMotionAttrChange(coasterWorld8_ResultStageObj->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
    HuVecCopyXYZ(&pos, -100.0f, 0.0f, 0.0f);
    proc = MBPlayerPosMoveCreate(&coasterWorld8_ResultStageObj->coords, &pos, &coasterWorld8_ResultStageObj->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Creates the figures.
void coasterWorld8_ResultObjCreate(void) {
    coasterWorld8_ResultCameraTask = omAddPrcObj(coasterWorld8_ResultCameraProc, 0x4000, 0, 0);
    coasterWorld8_ResultCameraPos.x = 0.0f;
    coasterWorld8_ResultCameraPos.y = 250.0f;
    coasterWorld8_ResultCameraPos.z = 200.0f;
    coasterWorld8_ResultCameraAt.x = 0.0f;
    coasterWorld8_ResultCameraAt.y = 0.0f;
    coasterWorld8_ResultCameraAt.z = 0.0f;
    coasterWorld8_ResultCameraUp.x = 0.0f;
    coasterWorld8_ResultCameraUp.y = 1.0f;
    coasterWorld8_ResultCameraUp.z = 0.0f;
    coasterWorld8_ResultViewScale.x = 1280.0f;
    coasterWorld8_ResultViewScale.y = 960.0f;
    coasterWorld8_ResultViewScale.z = 511.0f;
    coasterWorld8_ResultViewTrans.x = 640.0f;
    coasterWorld8_ResultViewTrans.y = 480.0f;
    coasterWorld8_ResultViewTrans.z = 511.5f;
    coasterWorld8_ResultCameraSet();
    coasterWorld8_ResultStageObj = MBModelCreate(170, NULL);
    HuVecCopyXYZ(&coasterWorld8_ResultStageObj->rot, -1.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&coasterWorld8_ResultStageObj->coords, 100.0f, 0.0f, 0.0f);
    coasterWorld8_ResultStageObj->flags |= 1;
    Hu3DModelCameraSet(coasterWorld8_ResultStageObj->omObj1->model[0], 2);
    coasterWorld8_ResultPlayerObj = MBModelCreate(coasterWorld8_ResultObjNo[coasterWork.character[0]], mbPlayerMotionTbl[coasterWork.character[0]]);
    HuVecCopyXYZ(&coasterWorld8_ResultPlayerObj->rot, -1.0f, 0.0f, 0.0f);
    coasterWorld8_ResultPlayerObj->flags |= 1;
    Hu3DModelCameraSet(coasterWorld8_ResultPlayerObj->omObj1->model[0], 2);
    coasterWorld8_ResultPartnerObj = MBModelCreate(coasterWorld8_ResultObjNo[coasterWork.character[1]], mbPlayerMotionTbl[coasterWork.character[1]]);
    HuVecCopyXYZ(&coasterWorld8_ResultPartnerObj->rot, -1.0f, 0.0f, 0.0f);
    coasterWorld8_ResultPartnerObj->flags |= 1;
    Hu3DModelCameraSet(coasterWorld8_ResultPartnerObj->omObj1->model[0], 2);
    MBModelHookSet(coasterWorld8_ResultStageObj, "point1", coasterWorld8_ResultPlayerObj->omObj1->model[0]);
    MBModelHookSet(coasterWorld8_ResultStageObj, "point2", coasterWorld8_ResultPartnerObj->omObj1->model[0]);
    coasterWorld8_ResultObjTask = omAddPrcObj(coasterWorld8_ResultObjProc, 0x4000, 0, 0);
}

// Removes the figures.
void coasterWorld8_ResultObjKill(void) {
    omDelPrcObj(coasterWorld8_ResultCameraTask);
    omDelPrcObj(coasterWorld8_ResultObjTask);
    MBModelKill(coasterWorld8_ResultPlayerObj);
    MBModelKill(coasterWorld8_ResultPartnerObj);
    MBModelKill(coasterWorld8_ResultStageObj);
}

// Plays the motions and voices for a win or a loss.
void coasterWorld8_ResultMotionProc(void) {
    switch (coasterWorld8_ResultWinF) {
    case 0:
        HuPrcSleep(12);
        break;
    case 1:
        HuPrcSleep(12);
        CharFXPlay(252, coasterWork.character[0]);
        break;
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows one of the numbers.
void coasterWorld8_ResultNumOpen(s8 no) {
    s32 index = no;
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(coasterWorld8_ResultNumGroup[index], i + 1, HUSPR_ATTR_DISPOFF);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(coasterWorld8_ResultNumGroup[index], i + 1, scale, scale);
        }
        if (coasterWorld8_ResultNumF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(coasterWorld8_ResultNumGroup[index], i + 1, 1.0f, 1.0f);
    }
}

// Shows all numbers.
void coasterWorld8_ResultNumOpenAll(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(coasterWorld8_ResultNumGroup[0], i + 1, HUSPR_ATTR_DISPOFF);
        SprAttrReset(coasterWorld8_ResultNumGroup[1], i + 1, HUSPR_ATTR_DISPOFF);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(coasterWorld8_ResultNumGroup[0], i + 1, scale, scale);
            SprScaleSet(coasterWorld8_ResultNumGroup[1], i + 1, scale, scale);
        }
        if (coasterWorld8_ResultNumF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(coasterWorld8_ResultNumGroup[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(coasterWorld8_ResultNumGroup[1], i + 1, 1.0f, 1.0f);
    }
}

// Hides the numbers.
void coasterWorld8_ResultNumClose(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprScaleSet(coasterWorld8_ResultNumGroup[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(coasterWorld8_ResultNumGroup[1], i + 1, 1.0f, 1.0f);
    }
    for (scale = 1.0f; scale > 0.0f; scale -= 0.3f) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(coasterWorld8_ResultNumGroup[0], i + 1, scale, scale);
            SprScaleSet(coasterWorld8_ResultNumGroup[1], i + 1, scale, scale);
        }
        if (coasterWorld8_ResultNumF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprAttrSet(coasterWorld8_ResultNumGroup[0], i + 1, HUSPR_ATTR_DISPOFF);
        SprAttrSet(coasterWorld8_ResultNumGroup[1], i + 1, HUSPR_ATTR_DISPOFF);
    }
}

// Writes the numbers.
void coasterWorld8_ResultNumUpdate(void) {
    s16 value[4];
    s16 digitCount[4];
    s16 digits[4][4];
    s32 i;
    s32 j;
    s16 member;

    value[0] = coasterWork.lives - coasterWorld8_ResultLivesOld;
    if (coasterWork.winStreak > 0) {
        value[1] = (gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus) * coasterWork.winStreak - coasterWorld8_ResultCoins;
    } else {
        value[1] = gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus - coasterWorld8_ResultCoins;
    }
    for (i = 0; i < 2; i++) {
        digits[i][0] = ABS(value[i]) / 1000;
        digits[i][1] = (ABS(value[i]) - digits[i][0] * 1000) / 100;
        digits[i][2] = (ABS(value[i]) - digits[i][0] * 1000 - digits[i][1] * 100) / 10;
        digits[i][3] = ABS(value[i]) - digits[i][0] * 1000 - digits[i][1] * 100 - digits[i][2] * 10;
        digitCount[i] = 0;
        if (ABS(value[i]) >= 10) {
            digitCount[i] = 1;
        }
        if (ABS(value[i]) >= 100) {
            digitCount[i] = 2;
        }
        if (ABS(value[i]) >= 1000) {
            digitCount[i] = 3;
        }
    }
    for (i = 0; i < 2; i++) {
        member = 2;
        for (j = 0; j < 4; j++) {
            HuSprAnmSet(coasterWorld8_ResultNumGroup[i], member, digits[i][j], 0);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(coasterWorld8_ResultNumGroup[0], member, coasterWorld8_ResultDigitPos2[digitCount[0]][j], 2);
                } else {
                    SprPosSet(coasterWorld8_ResultNumGroup[i], member, coasterWorld8_ResultDigitPos2[digitCount[i]][j] + 4, 2);
                }
            } else if (coasterWorld8_ResultWinF == 0) {
                if (value[i] == 0) {
                    SprPosSet(coasterWorld8_ResultNumGroup[i], member, coasterWorld8_ResultDigitPos2[digitCount[i]][j], 2);
                } else {
                    SprPosSet(coasterWorld8_ResultNumGroup[i], member, coasterWorld8_ResultDigitPos2[digitCount[i]][j] + 4, 2);
                }
            } else {
                SprPosSet(coasterWorld8_ResultNumGroup[i], member, coasterWorld8_ResultDigitPos2[digitCount[i]][j], 2);
            }
            member++;
        }
        if (i == 0) {
            if (value[0] == 0) {
                SprPosSet(coasterWorld8_ResultNumGroup[0], member, -1000, -2);
                HuSprAnmSet(coasterWorld8_ResultNumGroup[0], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(coasterWorld8_ResultNumGroup[i], member, 11, 0);
                } else {
                    HuSprAnmSet(coasterWorld8_ResultNumGroup[i], member, 12, 0);
                }
                SprPosSet(coasterWorld8_ResultNumGroup[i], member, coasterWorld8_ResultDigitPos2[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (coasterWorld8_ResultWinF == 0) {
            if (value[i] == 0) {
                SprPosSet(coasterWorld8_ResultNumGroup[i], member, -1000, -2);
                HuSprAnmSet(coasterWorld8_ResultNumGroup[i], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(coasterWorld8_ResultNumGroup[i], member, 11, 0);
                } else {
                    HuSprAnmSet(coasterWorld8_ResultNumGroup[i], member, 12, 0);
                }
                SprPosSet(coasterWorld8_ResultNumGroup[i], member, coasterWorld8_ResultDigitPos2[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(coasterWorld8_ResultNumGroup[i], member, -1000, -2);
            HuSprAnmSet(coasterWorld8_ResultNumGroup[i], member, 10, 0);
        }
    }
}

// Counts the coins that were won.
void coasterWorld8_ResultCoinAdd(void) {
    s16 coins;
    s32 step;
    s8 count;

    coins = (gPlayers[0].coins_mg_bonus + gPlayers[0].coins_mg) * coasterWork.winStreak;
    if (coins < 31) {
        step = (coins < 0) ? -1 : 1;
    } else if (coins >= 0) {
        step = 2;
        if (coins >= 100) {
            step = 4;
        }
    } else {
        step = coins / 30.0f - 0.5f;
    }
    count = 0;
    while (coins > coasterWorld8_ResultCoins) {
        coasterWorld8_ResultCoins += step;
        if (coins <= coasterWorld8_ResultCoins) {
            coasterWork.coins += step - (coasterWorld8_ResultCoins - coins);
            coasterWorld8_ResultCoins = coins;
            break;
        }
        coasterWork.coins = step + coasterWork.coins;
        if (coasterWork.coins >= 100) {
            if (coasterWork.lives >= 99) {
                coasterWork.coins = 99;
                coasterWork.lives = 99;
            } else {
                coasterWork.coins -= 100;
                if (++coasterWork.lives >= 100) {
                    coasterWork.lives = 99;
                }
                coasterWorld8_ResultNumOpen(2);
                HuAudFXPlay(24);
            }
        }
        if (coins > 0) {
            if (count < 2) {
                HuAudFXPlay(9);
            }
            if (++count >= 3) {
                count = 0;
            }
        }
        coasterWorld8_ResultNumUpdate();
        HuPrcVSleep();
    }
    if (coasterWork.coins >= 100) {
        if (coasterWork.lives >= 99) {
            coasterWork.coins = 99;
            coasterWork.lives = 99;
        } else {
            coasterWork.coins -= 100;
            if (++coasterWork.lives >= 100) {
                coasterWork.lives = 99;
            }
            HuAudFXPlay(24);
            coasterWorld8_ResultNumOpen(2);
        }
    }
    coasterWorld8_ResultNumUpdate();
}

// Shows the end when no life is left.
void coasterWorld8_ResultGameOver(void) {
    s16 size[2];
    s32 win;
    s8 choice;

    SprAttrSet(coasterWorld8_ResultTitleGroup, 1, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    PlayMusic(20);
    SprAttrReset(coasterWorld8_ResultFrameGroup, 1, HUSPR_ATTR_DISPOFF);
    HuWinMesMaxSizeGet(1, size, 0x5E2);
    win = HuWinCreate(160 - size[0] / 2, 170, size[0], size[1], 0, 0);
    HuWinMesSet(win, 0x5E2, -1, -1);
    HuWinBGTPLvlSet(win, 0);
    HuWinMesSet(win, 0x5E2, -1, -1);
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win)) {
        HuPrcVSleep();
    }
    HuWinPadMaskSet(win, 1);
    HuWinComKeyGet(-1, 0, 0, 0);
    choice = HuWinChoiceWait(win, 0, 1);
    if (choice == 0) {
        coasterWorld8_ResultLoseF = 1;
        HuPrcSleep(30);
    }
    coasterWorld8_ResultChoice = choice;
    coasterWorld8_ResultGameOverF = 1;
}

// Shows how many wins there were in a row.
void coasterWorld8_ResultStreakExec(void) {
    s16 size[2];
    char str[8];
    GAMEMES mesX;
    GAMEMES mesCount;
    s16 win;

    if (coasterWork.winStreak >= 2) {
        sprintf(str, "%d", coasterWork.winStreak);
        HuWinInsertMesSizeSet((u32)str, 0);
        HuWinMesMaxSizeGet(1, size, 0x5E3);
        win = HuWinCreate(260 - size[0] / 2, 80, size[0], size[1], 0, 0);
        HuWinInsertMesSet(win, (u32)str, 0);
        HuWinMesSet(win, 0x5E3, -1, -1);
        HuWinBGTPLvlSet(win, 0);
        HuWinMesSpeedSet(win, 0);
        HuAudFXPlay(0x355);
        HuPrcSleep(25);
        HuWinKill(win);
        GMesStrCreateFirst(&mesX, "X", 0, -1, -1);
        SprPosSet(mesX.strGId[0], 0, 250, 70);
        GMesStrCreateFirst(&mesCount, str, 0, -1, -1);
        if (coasterWork.winStreak < 10) {
            SprPosSet(mesCount.strGId[0], 0, 266, 70);
        } else {
            SprPosSet(mesCount.strGId[0], 0, 274, 70);
        }
        HuPrcSleep(25);
        GMesSprKill(&mesX);
        GMesSprKill(&mesCount);
        coasterWorld8_ResultNumUpdate();
        HuAudFXPlay(0x33D);
        HuPrcSleep(25);
    }
}

// Runs the page.
void coasterWorld8_ResultExec(void) {
    s16 i;
    s8 gameOver;

    switch (coasterWorld8_ResultWinF) {
    case 0:
        HuPrcSleep(36);
        HuAudSubSeqPlay(68);
        break;
    case 1:
        HuPrcSleep(36);
        HuAudSubSeqPlay(69);
        break;
    }
    SprAttrReset(coasterWorld8_ResultTitleGroup, 1, HUSPR_ATTR_DISPOFF);
    omAddPrcObj(coasterWorld8_ResultMotionProc, 0x300, 0x2500, 0);
    HuPrcSleep(60);
    if (coasterWorld8_ResultWinF == 0) {
        HuPrcSleep(30);
    } else {
        HuPrcSleep(20);
    }
    gameOver = FALSE;
    switch (coasterWorld8_ResultWinF) {
    case 0:
        coasterWorld8_ResultNumOpen(1);
        for (i = 0; i < 30 && coasterWorld8_ResultNumF != 1; i++) {
            HuPrcVSleep();
        }
        coasterWorld8_ResultStreakExec();
        coasterWorld8_ResultCoinAdd();
        coasterWorld8_ResultNumClose();
        break;
    case 1:
        if (coasterWork.lives <= 0) {
            gameOver = TRUE;
        }
        coasterWork.lives--;
        coasterWorld8_ResultNumUpdate();
        if (coasterWork.lives < 0) {
            coasterWork.lives = 0;
        }
        coasterWorld8_ResultNumOpenAll();
        for (i = 0; i < 30 && coasterWorld8_ResultNumF != 1; i++) {
            HuPrcVSleep();
        }
        coasterWorld8_ResultNumClose();
        break;
    }
    if (gameOver) {
        coasterWorld8_ResultGameOver();
    } else {
        coasterWorld8_ResultEndF = 1;
    }
}

// Was the minigame won.
s32 coasterWorld8_MgIsWon(s16 minigame) {
    s32 coins = gPlayers[0].coins_mg_bonus + gPlayers[0].coins_mg;

    switch (minigame) {
    case MG_MAGNET_CARTA + 1:
        if (coins < coasterWorld8_CoinGoalTblA[coasterWork.difficulty]) {
            return FALSE;
        }
        break;
    case MG_QUICKSAND_CACHE + 1:
        if (coins < coasterWorld8_CoinGoalTblB[coasterWork.difficulty]) {
            return FALSE;
        }
        break;
    case MG_DEEP_SEA_SALVAGE + 1:
        if (coins < coasterWorld8_CoinGoalTblC[coasterWork.difficulty]) {
            return FALSE;
        }
        break;
    default:
        if (gPlayers[0].coins_mg_bonus < 10) {
            return FALSE;
        }
        break;
    }
    return TRUE;
}

// Frees the sprites of the page.
void coasterWorld8_ResultSprKill(void) {
    s32 i;
    s32 j;

    SprKill(coasterWorld8_ResultTitleGroup);
    SprKill(coasterWorld8_ResultFrameGroup);
    for (i = 0; i < 3; i++) {
        SprKill(coasterWorld8_ResultNumGroup[i]);
        SprAnimKill(coasterWorld8_ResultIconAnim[i]);
    }
    SprAnimKill(coasterWorld8_ResultNumAnim);
    for (i = 0; i < 2; i++) {
        SprAnimKill(coasterWorld8_ResultCrossAnim[i]);
        for (j = 0; j < 4; j++) {
            SprAnimKill(coasterWorld8_ResultDigitAnim[i][j]);
        }
    }
    SprAnimKill(coasterWorld8_ResultTitleAnim);
    SprAnimKill(coasterWorld8_ResultFrameAnim);
}

// Shows the page, then goes back to the map.
void coasterWorld8_ResultProc(void) {
    Hu3DModelLayerSet(HuSprReplayHookModelId, 2);
    Hu3DModelCameraSet(HuSprReplayHookModelId, 1);
    if (coasterWorld8_MgIsWon(GwSystem.chosenMinigameIndex)) {
        coasterWorld8_ResultWinF = 0;
        _SetFlag(FLAG_COASTER_WON);
        coasterWork.winStreak++;
        PlayMusic(66);
    } else {
        coasterWorld8_ResultWinF = 1;
        _ClearFlag(FLAG_COASTER_WON);
        coasterWork.winStreak = 0;
        PlayMusic(67);
    }
    coasterWorld8_ResultCoinsOld = coasterWork.coins;
    coasterWorld8_ResultLivesOld = coasterWork.lives;
    coasterWorld8_ResultInit();
    coasterWorld8_ResultObjCreate();
    Hu3DMotionAttrChange(coasterCarObj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(gPlayers[0].player_obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(gPlayers[1].player_obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    coasterWorld8_ResultExec();
    HuPrcSleep(30);
    HuAudSeqFadeOut(90);
    InitFadeOut(0, 16);
    HuPrcSleep(17);
    coasterWorld8_ResultKill();
    coasterWorld8_ResultObjKill();
    coasterWorld8_ResultSprKill();
    switch (coasterWorld8_ResultChoice) {
    case 0:
        coaster_WorldStart();
        break;
    case 1:
        coaster_OvlEnd();
        break;
    }
    Hu3DModelLayerSet(HuSprReplayHookModelId, 6);
    coaster_Exit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Entry after a minigame.
void coasterWorld8_OvlEntryResult(void) {
    coasterWorld8_Setup();
    coaster_MapStart(1);
    omAddPrcObj(coasterWorld8_ResultProc, 4101, 4096, 0);
}

// Puts the player back at the last stage that was passed.
void coasterWorld8_RetryPosSet(void) {
    if (coaster_FlagCheck(50)) {
        MBMoveMasuSet(0, 0, 22);
    } else if (coaster_FlagCheck(49)) {
        MBMoveMasuSet(0, 0, 19);
    } else if (coaster_FlagCheck(48)) {
        MBMoveMasuSet(0, 0, 14);
    } else if (coaster_FlagCheck(47)) {
        MBMoveMasuSet(0, 0, 12);
    } else if (coaster_FlagCheck(46)) {
        MBMoveMasuSet(0, 0, 10);
    } else if (coaster_FlagCheck(45)) {
        MBMoveMasuSet(0, 0, 5);
    } else {
        MBMoveMasuSet(0, 0, 0);
    }
    omOvlReturnEx(1);
}
