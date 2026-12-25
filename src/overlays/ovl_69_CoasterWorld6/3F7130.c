/*
 * World 6 of the Mini-Game Coaster, with the stages 24 to 29. Every stage is a space of the map that starts a minigame.
 * The Normal Course ends here: coasterWorld6_BranchSpace sends it to the last world.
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

extern FlagSpace coasterWorld6_SpaceFlagTbl[]; // spaces that open with a flag
extern s32 coasterWorld6_SaveFaceFile[]; // faces of the characters
extern s32 coasterWorld6_SaveMesTbl[]; // texts of the save window
extern s32 coasterWorld6_SaveLevelMesTbl[]; // names of the difficulties
extern s32 coasterWorld6_SaveStarMesTbl[]; // message before saving, by difficulty
extern s16 coasterWorld6_SaveWinPos[7][2]; /* positions of the windows */
extern event_table_entry coasterWorld6_MasuEventTbl[]; // events of the spaces
extern s32 coasterWorld6_ResultTitleFile[][2]; // pictures for won and lost
extern s32 coasterWorld6_ResultFrameFile[]; // pictures of the frame
extern s8 coasterWorld6_ResultNumF; // are the numbers shown
extern s8 coasterWorld6_ResultGameOverF; // the game over is finished
extern s8 coasterWorld6_ResultChoice; // what was chosen after it, or -1
extern s8 coasterWorld6_ResultEndF; // the result ends
extern s8 coasterWorld6_ResultLoseF; // is the figure sad
extern s16 coasterWorld6_ResultCoins; // coins that were added so far
extern s16 coasterWorld6_ResultNumPos[][2]; // places of the numbers
extern s16 coasterWorld6_ResultDigitPos[][4]; // x of the digits, by their count
extern s8 coasterWorld6_ResultObjNo[]; // figure of each character
extern s32 coasterWorld6_ResultMotionDir[]; // folder of the motions of each character
extern s16 coasterWorld6_ResultDigitPos2[][4]; // x of the digits, by their count
extern u8 coasterWorld6_CoinGoalTblA[]; // coins that are needed in a minigame
extern u8 coasterWorld6_CoinGoalTblB[]; // coins that are needed in another minigame
extern u8 coasterWorld6_CoinGoalTblC[]; // coins that are needed in a third minigame
extern CoasterWork coasterWorld6_SaveWork; // the saved game that is shown
extern s32 coasterWorld6_SaveWin[7]; /* windows */
extern MBSprSet *coasterWorld6_SaveFaceSpr; // face on the window
extern char coasterWorld6_SaveGameText[]; // number of the minigame as text
extern char coasterWorld6_SaveLivesText[]; // lives as text
extern char coasterWorld6_SaveCoinsText[]; // coins as text
extern s32 coasterWorld6_ResultWin; // window behind the result
extern s16 coasterWorld6_ResultWinF; // was the minigame won
extern s16 coasterWorld6_ResultCoinsOld; // coins before the minigame
extern s16 coasterWorld6_ResultLivesOld; // lives before the minigame
extern s32 coasterWorld6_ResultNumAnim; // picture of the digits
extern s32 coasterWorld6_ResultTitleGroup; // the title
extern s32 coasterWorld6_ResultTitleAnim; // its picture
extern s32 coasterWorld6_ResultFrameGroup; // the frame
extern s32 coasterWorld6_ResultFrameAnim; // its picture
extern s32 coasterWorld6_ResultIconAnim[]; // pictures of coin and heart
extern s32 coasterWorld6_ResultCrossAnim[]; // pictures of the x signs
extern s32 coasterWorld6_ResultDigitAnim[][4]; // pictures of the digits
extern s32 coasterWorld6_ResultNumGroup[]; // the numbers
extern Vec coasterWorld6_ResultCameraPos; // position of the camera
extern Vec coasterWorld6_ResultCameraAt; // what the camera looks at
extern Vec coasterWorld6_ResultCameraUp; // where up is
extern Vec coasterWorld6_ResultViewScale; // size of the picture
extern Vec coasterWorld6_ResultViewTrans; // middle of the picture
extern Process *coasterWorld6_ResultCameraTask; // task of the camera
extern Process *coasterWorld6_ResultObjTask; // task of the figures
extern Object *coasterWorld6_ResultPlayerObj; // the player
extern Object *coasterWorld6_ResultPartnerObj; // the partner
extern Object *coasterWorld6_ResultStageObj; // object 170 of the result

void coasterWorld6_SaveWinCreate(void);
void coasterWorld6_SaveExec(void);
void coasterWorld6_StageNameExec(s32);
void coasterWorld6_Setup(void);
void coasterWorld6_ResultInit(void);
void coasterWorld6_ResultNumUpdate(void);
void coasterWorld6_ResultProc(void);

// Shows the spaces whose flag is set.
void coasterWorld6_SpaceFlagUpdate(void) {
    FlagSpace *entry;

    for (entry = coasterWorld6_SpaceFlagTbl; entry->space >= 0; entry++) {
        if (coaster_FlagCheck(entry->flag)) {
            MBMasuTypeSet(entry->space, 1);
        }
    }
}

// Flag of the save data that is shown.
s32 coasterWorld6_SaveFlagGet(s32 flag) {
    return coasterWorld6_SaveWork.flags[flag / 8] & (1 << (flag % 8));
}

// Shows what is in the save file.
void coasterWorld6_SaveWinCreate(void) {
    s16 size[2];
    void *data;
    s32 i;

    coasterWorld6_SaveFaceSpr = MBSprSetCreate(1, 0);
    data = DataRead(coasterWorld6_SaveFaceFile[coasterWorld6_SaveWork.character[0]]);
    coasterWorld6_SaveFaceSpr->model[0] = SprAnimRead(data);
    SprAnimSet(coasterWorld6_SaveFaceSpr->spriteGroup, 0, coasterWorld6_SaveFaceSpr->model[0], 0);
    SprPrioSet(coasterWorld6_SaveFaceSpr->spriteGroup, 0, 16);
    SprAttrSet(coasterWorld6_SaveFaceSpr->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(coasterWorld6_SaveFaceSpr->spriteGroup, 0, 62, 95);
    DataClose(data);
    coasterWorld6_SaveWin[6] = MBWinBlankCharCreate(coasterWorld6_SaveWinPos[6][0], coasterWorld6_SaveWinPos[6][1], 24, 5);
    for (i = 0; i < 4; i++) {
        HuWinMesMaxSizeGet(1, size, coasterWorld6_SaveMesTbl[i]);
        coasterWorld6_SaveWin[i] = HuWinCreate(coasterWorld6_SaveWinPos[i][0], coasterWorld6_SaveWinPos[i][1], size[0], size[1], 0, 0);
        HuWinBGTPLvlSet(coasterWorld6_SaveWin[i], 0);
        HuWinMesSpeedSet(coasterWorld6_SaveWin[i], 0);
        HuWinMesSet(coasterWorld6_SaveWin[i], coasterWorld6_SaveMesTbl[i], -1, -1);
    }
    i = 4;
    HuWinMesMaxSizeGet(1, size, coasterWorld6_SaveLevelMesTbl[coasterWorld6_SaveWork.difficulty]);
    coasterWorld6_SaveWin[i] = HuWinCreate(coasterWorld6_SaveWinPos[i][0], coasterWorld6_SaveWinPos[i][1], size[0], size[1], 0, 0);
    HuWinBGTPLvlSet(coasterWorld6_SaveWin[i], 0);
    HuWinMesSpeedSet(coasterWorld6_SaveWin[i], 0);
    HuWinMesSet(coasterWorld6_SaveWin[i], coasterWorld6_SaveLevelMesTbl[coasterWorld6_SaveWork.difficulty], -1, -1);
    sprintf(coasterWorld6_SaveGameText, "%2d", coasterWorld6_SaveWork.minigame);
    HuWinInsertMesSizeSet((u32)coasterWorld6_SaveGameText, 0);
    sprintf(coasterWorld6_SaveLivesText, "%2d", coasterWorld6_SaveWork.lives);
    HuWinInsertMesSizeSet((u32)coasterWorld6_SaveLivesText, 1);
    sprintf(coasterWorld6_SaveCoinsText, "%2d", coasterWorld6_SaveWork.coins);
    HuWinInsertMesSizeSet((u32)coasterWorld6_SaveCoinsText, 2);
    i = 5;
    HuWinMesMaxSizeGet(1, size, coasterWorld6_SaveMesTbl[i]);
    coasterWorld6_SaveWin[i] = HuWinCreate(coasterWorld6_SaveWinPos[i][0], coasterWorld6_SaveWinPos[i][1], size[0], size[1] * 2, 0, 0);
    HuWinData[coasterWorld6_SaveWin[i]].charH = 18;
    HuWinBGTPLvlSet(coasterWorld6_SaveWin[i], 0);
    HuWinMesSpeedSet(coasterWorld6_SaveWin[i], 0);
    HuWinInsertMesSet(coasterWorld6_SaveWin[i], (u32)coasterWorld6_SaveGameText, 0);
    HuWinInsertMesSet(coasterWorld6_SaveWin[i], (u32)coasterWorld6_SaveLivesText, 1);
    HuWinInsertMesSet(coasterWorld6_SaveWin[i], (u32)coasterWorld6_SaveCoinsText, 2);
    HuWinMesSet(coasterWorld6_SaveWin[i], coasterWorld6_SaveMesTbl[i], -1, -1);
}

// Removes that.
void coasterWorld6_SaveWinKill(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        HuWinKill(coasterWorld6_SaveWin[i]);
    }
    MBSprSetKill(coasterWorld6_SaveFaceSpr);
}

// GOTO-REVIEW: asks for the save file again. Tried: while (TRUE), for (;;) and do...while, with continue or break at the retries, and with
// the messages at the end inside or after the loop. In every real loop the compiler keeps the message position and the address of the save
// data in saved registers. The ROM loads them again each time.
void coasterWorld6_SaveExec(void) {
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
        SLReadCoaster(&coasterWorld6_SaveWork);
        if (coasterWorld6_SaveFlagGet(0)) {
            coasterWorld6_SaveWinCreate();
            sprintf(str, "%d", coasterWorld6_SaveWork.world + 1);
            sMBDlgWinInsertCreate(41, 0x5CF, (s32)str, 0, 0, 0, 0, 170);
            choice = HuWinChoiceWait(mbDlgWinId, 0, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            HuPrcVSleep();
            coasterWorld6_SaveWinKill();
            if (choice != 0) {
                goto retry;
            }
        }
        coaster_FlagSet(0);
        _ClearFlag(FLAG_BOARD_SAVED);
        SLSaveCoaster();
        SLReadCoaster(&coasterWorld6_SaveWork);
        coasterWorld6_SaveWinCreate();
        sMBDlgWinInsertCreate(41, 0x5D0, 0, 0, 0, 0, 0, 170);
        choice = HuWinChoiceWait(mbDlgWinId, 0, 1);
        MBDlgWinClose();
        MBDlgWinKill();
        coasterWorld6_SaveWinKill();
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
        MBDlgWinExecY(41, coasterWorld6_SaveStarMesTbl[coasterWork.difficulty], 170);
    }
}

// Shows the name of the minigame of a stage and waits for A.
void coasterWorld6_StageNameExec(s32 stage) {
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
void coasterWorld6_OvlEntryNew(void) {
    coasterWork.world = 5;
    omInitObjMan(10, 0);
    omOvlGotoEx(OVL_COASTER_WORLD6, 1, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Puts the player on the first space and clears the flags of the world.
void coasterWorld6_WorldInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    coaster_FlagClear(33);
    coaster_FlagClear(34);
    coaster_FlagClear(35);
    coaster_FlagClear(36);
    coaster_FlagClear(37);
    coaster_FlagClear(38);
    coaster_FlagSet(32);
    coaster_MgSet(-1);
    omOvlReturnEx(1);
}

// Prepares map, light and models.
void coasterWorld6_Setup(void) {
    omInitObjMan(80, 40);
    Hu3DCamInit(2);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    coaster_ObjectSetup(52, 76);
    MBMasuEventTblAdd(coasterWorld6_MasuEventTbl);
    coasterWorld6_SpaceFlagUpdate();
}

// Entry of the map.
void coasterWorld6_OvlEntryMap(void) {
    coasterWorld6_Setup();
    coaster_MapStart(0);
    PlayMusic(77);
}

// Event of the space with stage 24.
void coasterWorld6_StageSpace24(void) {
    coaster_MgSet(24);
    coasterWorld6_StageNameExec(24);
}

// Event of the space with stage 25.
void coasterWorld6_StageSpace25(void) {
    coaster_MgSet(25);
    coasterWorld6_StageNameExec(25);
}

// Event of the space with stage 26.
void coasterWorld6_StageSpace26(void) {
    coaster_MgSet(26);
    coasterWorld6_StageNameExec(26);
}

// Event of the space with stage 27.
void coasterWorld6_StageSpace27(void) {
    coaster_MgSet(27);
    coasterWorld6_StageNameExec(27);
}

// Event of the space with stage 28.
void coasterWorld6_StageSpace28(void) {
    coaster_MgSet(28);
    coasterWorld6_StageNameExec(28);
}

// Event of the space with stage 29.
void coasterWorld6_StageSpace29(void) {
    coaster_MgSet(29);
    coasterWorld6_StageNameExec(29);
}

// Event of the save space.
void coasterWorld6_SaveSpace(void) {
    coaster_MgSet(-2);
    coasterWorld6_SaveExec();
}

// Event of the fork that only one difficulty may use.
void coasterWorld6_BranchSpace(void) {
    if (coasterWork.difficulty == 1) {
        HuAudFXPlay(286);
        MBDlgWinExec(41, 0x5CC);
        MBMoveNextMasuSet(CUR_PLAYER, 2, 0);
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 1, 0);
    }
}

// Event that leaves for another world.
void coasterWorld6_WorldChange8(void) {
    coaster_ExitWorldSet(8, 0, 1, 0);
}

// Event that leaves for another world.
void coasterWorld6_WorldChange6(void) {
    coaster_ExitWorldSet(6, 0, 1, 1);
}

// Loads the page that shows lives and coins after a minigame.
void coasterWorld6_ResultInit(void) {
    s16 digitCount[2];
    s16 digits[2][4];
    s16 value[2];
    void *data;
    s16 i;
    s16 j;
    s16 member;
    s32 group;

    coasterWorld6_ResultWin = HuWinCreate(0, 0, 320, 240, 0, WIN_CREATE_FREE);
    HuWinBGTPLvlSet(coasterWorld6_ResultWin, 200);
    HuWinBGColSet(coasterWorld6_ResultWin, 0, 0, 0);
    coasterWorld6_ResultTitleGroup = SprCreate(3, 5);
    SprPosSet(coasterWorld6_ResultTitleGroup, 0, 0, 0);
    data = DataRead(coasterWorld6_ResultTitleFile[coasterWorld6_ResultWinF][0]);
    coasterWorld6_ResultTitleAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(coasterWorld6_ResultTitleGroup, 1, coasterWorld6_ResultTitleAnim, 0);
    HuSprAnmModeSet(coasterWorld6_ResultTitleGroup, 1, HUSPR_ANM_FRAMES);
    SprPrioSet(coasterWorld6_ResultTitleGroup, 1, 16);
    SprAttrSet(coasterWorld6_ResultTitleGroup, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPosSet(coasterWorld6_ResultTitleGroup, 1, 160, 170);
    HuSprAnmSpeedSet(coasterWorld6_ResultTitleGroup, 1, 0.0f);
    coasterWorld6_ResultFrameGroup = SprCreate(3, 5);
    SprPosSet(coasterWorld6_ResultFrameGroup, 0, 0, 0);
    data = DataRead(coasterWorld6_ResultFrameFile[0]);
    coasterWorld6_ResultFrameAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(coasterWorld6_ResultFrameGroup, 1, coasterWorld6_ResultFrameAnim, 0);
    HuSprAnmModeSet(coasterWorld6_ResultFrameGroup, 1, HUSPR_ANM_FRAMES);
    SprPrioSet(coasterWorld6_ResultFrameGroup, 1, 16);
    SprAttrSet(coasterWorld6_ResultFrameGroup, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPosSet(coasterWorld6_ResultFrameGroup, 1, 160, 160);
    HuSprAnmSpeedSet(coasterWorld6_ResultTitleGroup, 1, 0.0f);
    value[0] = coasterWork.lives - coasterWorld6_ResultLivesOld;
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
        coasterWorld6_ResultNumGroup[i] = group;
        if (i != 0) {
            if (value[i] >= 0) {
                data = DataRead(0xD0005);
            } else {
                data = DataRead(0xD0004);
            }
        } else {
            data = DataRead(0xD0004);
        }
        coasterWorld6_ResultIconAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, coasterWorld6_ResultIconAnim[i], 0);
        HuSprParentSet(group, member, -1);
        SprAttrSet(group, member, HUSPR_ATTR_DISPOFF);
        SprPosSet(group, member, coasterWorld6_ResultNumPos[i][0], coasterWorld6_ResultNumPos[i][1]);
        member++;
        SprAnimSet(group, member, coasterWorld6_ResultIconAnim[i], 0);
        HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
        SprPrioSet(group, member, 15);
        SprAttrSet(group, member, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(group, member, 0, 0);
        HuSprParentSet(group, member, 0);
        member++;
        for (j = 0; j < 4; j++) {
            data = DataRead(0xC000D);
            coasterWorld6_ResultDigitAnim[i][j] = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(group, member, coasterWorld6_ResultDigitAnim[i][j], 0);
            HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
            SprPrioSet(group, member, 14);
            SprAttrSet(group, member, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
            HuSprAnmSet(group, member, digits[i][j], 0);
            HuSprParentSet(group, member, 0);
            HuSprAnmSpeedSet(group, member, 0.0f);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(group, member, coasterWorld6_ResultDigitPos[digitCount[0]][j], 2);
                } else {
                    SprPosSet(group, member, coasterWorld6_ResultDigitPos[digitCount[i]][j] + 4, 2);
                }
            } else if (coasterWorld6_ResultWinF == 0) {
                if (value[i] == 0) {
                    SprPosSet(group, member, coasterWorld6_ResultDigitPos[digitCount[i]][j], 2);
                } else {
                    SprPosSet(group, member, coasterWorld6_ResultDigitPos[digitCount[i]][j] + 4, 2);
                }
            } else {
                HuSprColorSet(group, member, 255, 0, 0);
                SprPosSet(group, member, coasterWorld6_ResultDigitPos[digitCount[i]][j], 2);
            }
            member++;
        }
        data = DataRead(0xC000D);
        coasterWorld6_ResultCrossAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, coasterWorld6_ResultCrossAnim[i], 0);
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
                SprPosSet(group, member, coasterWorld6_ResultDigitPos[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (coasterWorld6_ResultWinF == 0) {
            if (value[i] == 0) {
                SprPosSet(group, member, -1000, 2);
                HuSprAnmSet(group, member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(group, member, 11, 0);
                } else {
                    HuSprAnmSet(group, member, 12, 0);
                }
                SprPosSet(group, member, coasterWorld6_ResultDigitPos[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(group, member, -1000, 2);
            HuSprAnmSet(group, member, 10, 0);
        }
    }
    group = SprCreate(7, 5);
    coasterWorld6_ResultNumGroup[2] = group;
    data = DataRead(0xD0005);
    coasterWorld6_ResultIconAnim[2] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, coasterWorld6_ResultIconAnim[2], 0);
    HuSprParentSet(group, 0, -1);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, coasterWorld6_ResultNumPos[0][0], coasterWorld6_ResultNumPos[0][1]);
    SprAnimSet(group, 1, coasterWorld6_ResultIconAnim[2], 0);
    HuSprAnmModeSet(group, 1, HUSPR_ANM_FRAMES);
    SprPrioSet(group, 1, 15);
    SprAttrSet(group, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 1, 0, 0);
    HuSprParentSet(group, 1, 0);
    data = DataRead(0xD0006);
    coasterWorld6_ResultNumAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 2, coasterWorld6_ResultNumAnim, 0);
    HuSprAnmModeSet(group, 2, HUSPR_ANM_FRAMES);
    SprPrioSet(group, 2, 14);
    SprAttrSet(group, 2, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 2, 0);
    SprPosSet(group, 2, 0, 2);
}

// Removes its window.
void coasterWorld6_ResultKill(void) {
    HuWinKill(coasterWorld6_ResultWin);
}

// Sets the camera of the two figures.
void coasterWorld6_ResultCameraSet(void) {
    Hu3DCamSetPerspective(1, 40.0f, 200.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(1, &coasterWorld6_ResultCameraPos, &coasterWorld6_ResultCameraAt, &coasterWorld6_ResultCameraUp);
    Hu3DCamUpdateMtx(1);
    CameraViewportSet(1, &coasterWorld6_ResultViewScale, &coasterWorld6_ResultViewTrans);
}

// Sets it each frame.
void coasterWorld6_ResultCameraProc(void) {
    while (TRUE) {
        coasterWorld6_ResultCameraSet();
        HuPrcVSleep();
    }
}

// Keeps the figures in their places.
void coasterWorld6_ResultObjProc(void) {
    Vec pos;
    Process *proc;

    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&pos, 0.0f, 0.0f, 0.0f);
    proc = MBPlayerPosMoveCreate(&coasterWorld6_ResultStageObj->coords, &pos, &coasterWorld6_ResultStageObj->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    Hu3DMotionAttrChange(coasterWorld6_ResultStageObj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    HuVecCopyXYZ(&coasterWorld6_ResultPlayerObj->coords, -6.27895f, 19.16755f, 0.0f);
    HuVecCopyXYZ(&coasterWorld6_ResultPartnerObj->coords, 5.623f, 19.16755f, 0.0f);
    HuPrcVSleep();
    MBModelHookReset(coasterWorld6_ResultPlayerObj->omObj1->model[0]);
    MBModelHookReset(coasterWorld6_ResultPartnerObj->omObj1->model[0]);
    HuPrcVSleep();
    MBVecForwardSet(&pos);
    proc = MBVecTurnCreate(&coasterWorld6_ResultPlayerObj->rot, &pos, &coasterWorld6_ResultPlayerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = MBVecTurnCreate(&coasterWorld6_ResultPartnerObj->rot, &pos, &coasterWorld6_ResultPartnerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    if (coasterWorld6_ResultWinF == 0) {
        MBMotionSet(coasterWorld6_ResultPlayerObj, 6, 0);
        MBMotionSet(coasterWorld6_ResultPartnerObj, 6, 0);
        CharVoicePlay(coasterWorld6_ResultMotionDir[coasterWork.character[0]] | 0x54);
    } else {
        MBMotionSet(coasterWorld6_ResultPlayerObj, 3, 0);
        MBMotionSet(coasterWorld6_ResultPartnerObj, 3, 0);
    }
    while (TRUE) {
        if (coasterWorld6_ResultLoseF != 0) {
            MBMotionSet(coasterWorld6_ResultPlayerObj, 5, 0);
            MBMotionSet(coasterWorld6_ResultPartnerObj, 5, 0);
            HuPrcSleep(30);
            break;
        }
        if (coasterWorld6_ResultEndF != 0) {
            break;
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(coasterWorld6_ResultPlayerObj, -1, 0, 10, 2);
    MBMotionShiftSet(coasterWorld6_ResultPartnerObj, -1, 0, 10, 2);
    HuVecCopyXYZ(&pos, -1.0f, 0.0f, 0.0f);
    proc = MBVecTurnCreate(&coasterWorld6_ResultPlayerObj->rot, &pos, &coasterWorld6_ResultPlayerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = MBVecTurnCreate(&coasterWorld6_ResultPartnerObj->rot, &pos, &coasterWorld6_ResultPartnerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    MBModelHookSet(coasterWorld6_ResultStageObj, "point1", coasterWorld6_ResultPlayerObj->omObj1->model[0]);
    MBModelHookSet(coasterWorld6_ResultStageObj, "point2", coasterWorld6_ResultPartnerObj->omObj1->model[0]);
    Hu3DMotionAttrChange(coasterWorld6_ResultStageObj->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
    HuVecCopyXYZ(&pos, -100.0f, 0.0f, 0.0f);
    proc = MBPlayerPosMoveCreate(&coasterWorld6_ResultStageObj->coords, &pos, &coasterWorld6_ResultStageObj->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Creates the figures.
void coasterWorld6_ResultObjCreate(void) {
    coasterWorld6_ResultCameraTask = omAddPrcObj(coasterWorld6_ResultCameraProc, 0x4000, 0, 0);
    coasterWorld6_ResultCameraPos.x = 0.0f;
    coasterWorld6_ResultCameraPos.y = 250.0f;
    coasterWorld6_ResultCameraPos.z = 200.0f;
    coasterWorld6_ResultCameraAt.x = 0.0f;
    coasterWorld6_ResultCameraAt.y = 0.0f;
    coasterWorld6_ResultCameraAt.z = 0.0f;
    coasterWorld6_ResultCameraUp.x = 0.0f;
    coasterWorld6_ResultCameraUp.y = 1.0f;
    coasterWorld6_ResultCameraUp.z = 0.0f;
    coasterWorld6_ResultViewScale.x = 1280.0f;
    coasterWorld6_ResultViewScale.y = 960.0f;
    coasterWorld6_ResultViewScale.z = 511.0f;
    coasterWorld6_ResultViewTrans.x = 640.0f;
    coasterWorld6_ResultViewTrans.y = 480.0f;
    coasterWorld6_ResultViewTrans.z = 511.5f;
    coasterWorld6_ResultCameraSet();
    coasterWorld6_ResultStageObj = MBModelCreate(170, NULL);
    HuVecCopyXYZ(&coasterWorld6_ResultStageObj->rot, -1.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&coasterWorld6_ResultStageObj->coords, 100.0f, 0.0f, 0.0f);
    coasterWorld6_ResultStageObj->flags |= 1;
    Hu3DModelCameraSet(coasterWorld6_ResultStageObj->omObj1->model[0], 2);
    coasterWorld6_ResultPlayerObj = MBModelCreate(coasterWorld6_ResultObjNo[coasterWork.character[0]], mbPlayerMotionTbl[coasterWork.character[0]]);
    HuVecCopyXYZ(&coasterWorld6_ResultPlayerObj->rot, -1.0f, 0.0f, 0.0f);
    coasterWorld6_ResultPlayerObj->flags |= 1;
    Hu3DModelCameraSet(coasterWorld6_ResultPlayerObj->omObj1->model[0], 2);
    coasterWorld6_ResultPartnerObj = MBModelCreate(coasterWorld6_ResultObjNo[coasterWork.character[1]], mbPlayerMotionTbl[coasterWork.character[1]]);
    HuVecCopyXYZ(&coasterWorld6_ResultPartnerObj->rot, -1.0f, 0.0f, 0.0f);
    coasterWorld6_ResultPartnerObj->flags |= 1;
    Hu3DModelCameraSet(coasterWorld6_ResultPartnerObj->omObj1->model[0], 2);
    MBModelHookSet(coasterWorld6_ResultStageObj, "point1", coasterWorld6_ResultPlayerObj->omObj1->model[0]);
    MBModelHookSet(coasterWorld6_ResultStageObj, "point2", coasterWorld6_ResultPartnerObj->omObj1->model[0]);
    coasterWorld6_ResultObjTask = omAddPrcObj(coasterWorld6_ResultObjProc, 0x4000, 0, 0);
}

// Removes the figures.
void coasterWorld6_ResultObjKill(void) {
    omDelPrcObj(coasterWorld6_ResultCameraTask);
    omDelPrcObj(coasterWorld6_ResultObjTask);
    MBModelKill(coasterWorld6_ResultPlayerObj);
    MBModelKill(coasterWorld6_ResultPartnerObj);
    MBModelKill(coasterWorld6_ResultStageObj);
}

// Plays the motions and voices for a win or a loss.
void coasterWorld6_ResultMotionProc(void) {
    switch (coasterWorld6_ResultWinF) {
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
void coasterWorld6_ResultNumOpen(s8 no) {
    s32 index = no;
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(coasterWorld6_ResultNumGroup[index], i + 1, HUSPR_ATTR_DISPOFF);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(coasterWorld6_ResultNumGroup[index], i + 1, scale, scale);
        }
        if (coasterWorld6_ResultNumF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(coasterWorld6_ResultNumGroup[index], i + 1, 1.0f, 1.0f);
    }
}

// Shows all numbers.
void coasterWorld6_ResultNumOpenAll(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(coasterWorld6_ResultNumGroup[0], i + 1, HUSPR_ATTR_DISPOFF);
        SprAttrReset(coasterWorld6_ResultNumGroup[1], i + 1, HUSPR_ATTR_DISPOFF);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(coasterWorld6_ResultNumGroup[0], i + 1, scale, scale);
            SprScaleSet(coasterWorld6_ResultNumGroup[1], i + 1, scale, scale);
        }
        if (coasterWorld6_ResultNumF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(coasterWorld6_ResultNumGroup[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(coasterWorld6_ResultNumGroup[1], i + 1, 1.0f, 1.0f);
    }
}

// Hides the numbers.
void coasterWorld6_ResultNumClose(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprScaleSet(coasterWorld6_ResultNumGroup[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(coasterWorld6_ResultNumGroup[1], i + 1, 1.0f, 1.0f);
    }
    for (scale = 1.0f; scale > 0.0f; scale -= 0.3f) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(coasterWorld6_ResultNumGroup[0], i + 1, scale, scale);
            SprScaleSet(coasterWorld6_ResultNumGroup[1], i + 1, scale, scale);
        }
        if (coasterWorld6_ResultNumF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprAttrSet(coasterWorld6_ResultNumGroup[0], i + 1, HUSPR_ATTR_DISPOFF);
        SprAttrSet(coasterWorld6_ResultNumGroup[1], i + 1, HUSPR_ATTR_DISPOFF);
    }
}

// Writes the numbers.
void coasterWorld6_ResultNumUpdate(void) {
    s16 value[4];
    s16 digitCount[4];
    s16 digits[4][4];
    s32 i;
    s32 j;
    s16 member;

    value[0] = coasterWork.lives - coasterWorld6_ResultLivesOld;
    if (coasterWork.winStreak > 0) {
        value[1] = (gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus) * coasterWork.winStreak - coasterWorld6_ResultCoins;
    } else {
        value[1] = gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus - coasterWorld6_ResultCoins;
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
            HuSprAnmSet(coasterWorld6_ResultNumGroup[i], member, digits[i][j], 0);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(coasterWorld6_ResultNumGroup[0], member, coasterWorld6_ResultDigitPos2[digitCount[0]][j], 2);
                } else {
                    SprPosSet(coasterWorld6_ResultNumGroup[i], member, coasterWorld6_ResultDigitPos2[digitCount[i]][j] + 4, 2);
                }
            } else if (coasterWorld6_ResultWinF == 0) {
                if (value[i] == 0) {
                    SprPosSet(coasterWorld6_ResultNumGroup[i], member, coasterWorld6_ResultDigitPos2[digitCount[i]][j], 2);
                } else {
                    SprPosSet(coasterWorld6_ResultNumGroup[i], member, coasterWorld6_ResultDigitPos2[digitCount[i]][j] + 4, 2);
                }
            } else {
                SprPosSet(coasterWorld6_ResultNumGroup[i], member, coasterWorld6_ResultDigitPos2[digitCount[i]][j], 2);
            }
            member++;
        }
        if (i == 0) {
            if (value[0] == 0) {
                SprPosSet(coasterWorld6_ResultNumGroup[0], member, -1000, -2);
                HuSprAnmSet(coasterWorld6_ResultNumGroup[0], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(coasterWorld6_ResultNumGroup[i], member, 11, 0);
                } else {
                    HuSprAnmSet(coasterWorld6_ResultNumGroup[i], member, 12, 0);
                }
                SprPosSet(coasterWorld6_ResultNumGroup[i], member, coasterWorld6_ResultDigitPos2[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (coasterWorld6_ResultWinF == 0) {
            if (value[i] == 0) {
                SprPosSet(coasterWorld6_ResultNumGroup[i], member, -1000, -2);
                HuSprAnmSet(coasterWorld6_ResultNumGroup[i], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(coasterWorld6_ResultNumGroup[i], member, 11, 0);
                } else {
                    HuSprAnmSet(coasterWorld6_ResultNumGroup[i], member, 12, 0);
                }
                SprPosSet(coasterWorld6_ResultNumGroup[i], member, coasterWorld6_ResultDigitPos2[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(coasterWorld6_ResultNumGroup[i], member, -1000, -2);
            HuSprAnmSet(coasterWorld6_ResultNumGroup[i], member, 10, 0);
        }
    }
}

// Counts the coins that were won.
void coasterWorld6_ResultCoinAdd(void) {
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
    while (coins > coasterWorld6_ResultCoins) {
        coasterWorld6_ResultCoins += step;
        if (coins <= coasterWorld6_ResultCoins) {
            coasterWork.coins += step - (coasterWorld6_ResultCoins - coins);
            coasterWorld6_ResultCoins = coins;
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
                coasterWorld6_ResultNumOpen(2);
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
        coasterWorld6_ResultNumUpdate();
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
            coasterWorld6_ResultNumOpen(2);
        }
    }
    coasterWorld6_ResultNumUpdate();
}

// Shows the end when no life is left.
void coasterWorld6_ResultGameOver(void) {
    s16 size[2];
    s32 win;
    s8 choice;

    SprAttrSet(coasterWorld6_ResultTitleGroup, 1, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    PlayMusic(20);
    SprAttrReset(coasterWorld6_ResultFrameGroup, 1, HUSPR_ATTR_DISPOFF);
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
        coasterWorld6_ResultLoseF = 1;
        HuPrcSleep(30);
    }
    coasterWorld6_ResultChoice = choice;
    coasterWorld6_ResultGameOverF = 1;
}

// Shows how many wins there were in a row.
void coasterWorld6_ResultStreakExec(void) {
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
        coasterWorld6_ResultNumUpdate();
        HuAudFXPlay(0x33D);
        HuPrcSleep(25);
    }
}

// Runs the page.
void coasterWorld6_ResultExec(void) {
    s16 i;
    s8 gameOver;

    switch (coasterWorld6_ResultWinF) {
    case 0:
        HuPrcSleep(36);
        HuAudSubSeqPlay(68);
        break;
    case 1:
        HuPrcSleep(36);
        HuAudSubSeqPlay(69);
        break;
    }
    SprAttrReset(coasterWorld6_ResultTitleGroup, 1, HUSPR_ATTR_DISPOFF);
    omAddPrcObj(coasterWorld6_ResultMotionProc, 0x300, 0x2500, 0);
    HuPrcSleep(60);
    if (coasterWorld6_ResultWinF == 0) {
        HuPrcSleep(30);
    } else {
        HuPrcSleep(20);
    }
    gameOver = FALSE;
    switch (coasterWorld6_ResultWinF) {
    case 0:
        coasterWorld6_ResultNumOpen(1);
        for (i = 0; i < 30 && coasterWorld6_ResultNumF != 1; i++) {
            HuPrcVSleep();
        }
        coasterWorld6_ResultStreakExec();
        coasterWorld6_ResultCoinAdd();
        coasterWorld6_ResultNumClose();
        break;
    case 1:
        if (coasterWork.lives <= 0) {
            gameOver = TRUE;
        }
        coasterWork.lives--;
        coasterWorld6_ResultNumUpdate();
        if (coasterWork.lives < 0) {
            coasterWork.lives = 0;
        }
        coasterWorld6_ResultNumOpenAll();
        for (i = 0; i < 30 && coasterWorld6_ResultNumF != 1; i++) {
            HuPrcVSleep();
        }
        coasterWorld6_ResultNumClose();
        break;
    }
    if (gameOver) {
        coasterWorld6_ResultGameOver();
    } else {
        coasterWorld6_ResultEndF = 1;
    }
}

// Was the minigame won.
s32 coasterWorld6_MgIsWon(s16 minigame) {
    s32 coins = gPlayers[0].coins_mg_bonus + gPlayers[0].coins_mg;

    switch (minigame) {
    case MG_MAGNET_CARTA + 1:
        if (coins < coasterWorld6_CoinGoalTblA[coasterWork.difficulty]) {
            return FALSE;
        }
        break;
    case MG_QUICKSAND_CACHE + 1:
        if (coins < coasterWorld6_CoinGoalTblB[coasterWork.difficulty]) {
            return FALSE;
        }
        break;
    case MG_DEEP_SEA_SALVAGE + 1:
        if (coins < coasterWorld6_CoinGoalTblC[coasterWork.difficulty]) {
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
void coasterWorld6_ResultSprKill(void) {
    s32 i;
    s32 j;

    SprKill(coasterWorld6_ResultTitleGroup);
    SprKill(coasterWorld6_ResultFrameGroup);
    for (i = 0; i < 3; i++) {
        SprKill(coasterWorld6_ResultNumGroup[i]);
        SprAnimKill(coasterWorld6_ResultIconAnim[i]);
    }
    SprAnimKill(coasterWorld6_ResultNumAnim);
    for (i = 0; i < 2; i++) {
        SprAnimKill(coasterWorld6_ResultCrossAnim[i]);
        for (j = 0; j < 4; j++) {
            SprAnimKill(coasterWorld6_ResultDigitAnim[i][j]);
        }
    }
    SprAnimKill(coasterWorld6_ResultTitleAnim);
    SprAnimKill(coasterWorld6_ResultFrameAnim);
}

// Shows the page, then goes back to the map.
void coasterWorld6_ResultProc(void) {
    Hu3DModelLayerSet(HuSprReplayHookModelId, 2);
    Hu3DModelCameraSet(HuSprReplayHookModelId, 1);
    if (coasterWorld6_MgIsWon(GwSystem.chosenMinigameIndex)) {
        coasterWorld6_ResultWinF = 0;
        _SetFlag(FLAG_COASTER_WON);
        coasterWork.winStreak++;
        PlayMusic(66);
    } else {
        coasterWorld6_ResultWinF = 1;
        _ClearFlag(FLAG_COASTER_WON);
        coasterWork.winStreak = 0;
        PlayMusic(67);
    }
    coasterWorld6_ResultCoinsOld = coasterWork.coins;
    coasterWorld6_ResultLivesOld = coasterWork.lives;
    coasterWorld6_ResultInit();
    coasterWorld6_ResultObjCreate();
    Hu3DMotionAttrChange(coasterCarObj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(gPlayers[0].player_obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(gPlayers[1].player_obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    coasterWorld6_ResultExec();
    HuPrcSleep(30);
    HuAudSeqFadeOut(90);
    InitFadeOut(0, 16);
    HuPrcSleep(17);
    coasterWorld6_ResultKill();
    coasterWorld6_ResultObjKill();
    coasterWorld6_ResultSprKill();
    switch (coasterWorld6_ResultChoice) {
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
void coasterWorld6_OvlEntryResult(void) {
    coasterWorld6_Setup();
    coaster_MapStart(1);
    omAddPrcObj(coasterWorld6_ResultProc, 4101, 4096, 0);
}

// Puts the player back at the last stage that was passed.
void coasterWorld6_RetryPosSet(void) {
    if (coaster_FlagCheck(38)) {
        MBMoveMasuSet(0, 0, 19);
    } else if (coaster_FlagCheck(37)) {
        MBMoveMasuSet(0, 0, 15);
    } else if (coaster_FlagCheck(36)) {
        MBMoveMasuSet(0, 0, 13);
    } else if (coaster_FlagCheck(35)) {
        MBMoveMasuSet(0, 0, 10);
    } else if (coaster_FlagCheck(34)) {
        MBMoveMasuSet(0, 0, 6);
    } else if (coaster_FlagCheck(33)) {
        MBMoveMasuSet(0, 0, 4);
    } else {
        MBMoveMasuSet(0, 0, 0);
    }
    omOvlReturnEx(1);
}
