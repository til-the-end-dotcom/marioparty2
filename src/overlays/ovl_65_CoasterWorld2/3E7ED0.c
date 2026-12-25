/*
 * World 2 of the Mini-Game Coaster, with the stages 4 to 8. Every stage is a space of the map that starts a minigame.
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

extern FlagSpace coasterWorld2_SpaceFlagTbl[]; // spaces that open with a flag
extern s32 coasterWorld2_SaveFaceFile[]; // faces of the characters
extern s32 coasterWorld2_SaveMesTbl[]; // texts of the save window
extern s32 coasterWorld2_SaveLevelMesTbl[]; // names of the difficulties
extern s32 coasterWorld2_SaveStarMesTbl[]; // message before saving, by difficulty
extern s16 coasterWorld2_SaveWinPos[7][2]; /* positions of the windows */
extern event_table_entry coasterWorld2_MasuEventTbl[]; // events of the spaces
extern s32 coasterWorld2_ResultTitleFile[][2]; // pictures for won and lost
extern s32 coasterWorld2_ResultFrameFile[]; // pictures of the frame
extern s8 coasterWorld2_ResultNumF; // are the numbers shown
extern s8 coasterWorld2_ResultGameOverF; // the game over is finished
extern s8 coasterWorld2_ResultChoice; // what was chosen after it, or -1
extern s8 coasterWorld2_ResultEndF; // the result ends
extern s8 coasterWorld2_ResultLoseF; // is the figure sad
extern s16 coasterWorld2_ResultCoins; // coins that were added so far
extern s16 coasterWorld2_ResultNumPos[][2]; // places of the numbers
extern s16 coasterWorld2_ResultDigitPos[][4]; // x of the digits, by their count
extern s8 coasterWorld2_ResultObjNo[]; // figure of each character
extern s32 coasterWorld2_ResultMotionDir[]; // folder of the motions of each character
extern s16 coasterWorld2_ResultDigitPos2[][4]; // x of the digits, by their count
extern u8 coasterWorld2_CoinGoalTblA[]; // coins that are needed in a minigame
extern u8 coasterWorld2_CoinGoalTblB[]; // coins that are needed in another minigame
extern u8 coasterWorld2_CoinGoalTblC[]; // coins that are needed in a third minigame
extern CoasterWork coasterWorld2_SaveWork; // the saved game that is shown
extern s32 coasterWorld2_SaveWin[7]; /* windows */
extern MBSprSet *coasterWorld2_SaveFaceSpr; // face on the window
extern char coasterWorld2_SaveGameText[]; // number of the minigame as text
extern char coasterWorld2_SaveLivesText[]; // lives as text
extern char coasterWorld2_SaveCoinsText[]; // coins as text
extern Object *coasterWorld2_Masks[]; // the masks
extern s32 coasterWorld2_ResultWin; // window behind the result
extern s16 coasterWorld2_ResultWinF; // was the minigame won
extern s16 coasterWorld2_ResultCoinsOld; // coins before the minigame
extern s16 coasterWorld2_ResultLivesOld; // lives before the minigame
extern s32 coasterWorld2_ResultNumAnim; // picture of the digits
extern s32 coasterWorld2_ResultTitleGroup; // the title
extern s32 coasterWorld2_ResultTitleAnim; // its picture
extern s32 coasterWorld2_ResultFrameGroup; // the frame
extern s32 coasterWorld2_ResultFrameAnim; // its picture
extern s32 coasterWorld2_ResultIconAnim[]; // pictures of coin and heart
extern s32 coasterWorld2_ResultCrossAnim[]; // pictures of the x signs
extern s32 coasterWorld2_ResultDigitAnim[][4]; // pictures of the digits
extern s32 coasterWorld2_ResultNumGroup[]; // the numbers
extern Vec coasterWorld2_ResultCameraPos; // position of the camera
extern Vec coasterWorld2_ResultCameraAt; // what the camera looks at
extern Vec coasterWorld2_ResultCameraUp; // where up is
extern Vec coasterWorld2_ResultViewScale; // size of the picture
extern Vec coasterWorld2_ResultViewTrans; // middle of the picture
extern Process *coasterWorld2_ResultCameraTask; // task of the camera
extern Process *coasterWorld2_ResultObjTask; // task of the figures
extern Object *coasterWorld2_ResultPlayerObj; // the player
extern Object *coasterWorld2_ResultPartnerObj; // the partner
extern Object *coasterWorld2_ResultStageObj; // object 170 of the result

void coasterWorld2_SaveWinCreate(void);
void coasterWorld2_SaveExec(void);
void coasterWorld2_StageNameExec(s32);
void coasterWorld2_Setup(void);
void coasterWorld2_MaskCreate(s16 index);
void coasterWorld2_MasksCreate(void);
void coasterWorld2_ResultInit(void);
void coasterWorld2_ResultNumUpdate(void);
void coasterWorld2_ResultProc(void);

// Shows the spaces whose flag is set.
void coasterWorld2_SpaceFlagUpdate(void) {
    FlagSpace *entry;

    for (entry = coasterWorld2_SpaceFlagTbl; entry->space >= 0; entry++) {
        if (coaster_FlagCheck(entry->flag)) {
            MBMasuTypeSet(entry->space, 1);
        }
    }
}

// Flag of the save data that is shown.
s32 coasterWorld2_SaveFlagGet(s32 flag) {
    return coasterWorld2_SaveWork.flags[flag / 8] & (1 << (flag % 8));
}

// Shows what is in the save file.
void coasterWorld2_SaveWinCreate(void) {
    s16 size[2];
    void *data;
    s32 i;

    coasterWorld2_SaveFaceSpr = MBSprSetCreate(1, 0);
    data = DataRead(coasterWorld2_SaveFaceFile[coasterWorld2_SaveWork.character[0]]);
    coasterWorld2_SaveFaceSpr->model[0] = SprAnimRead(data);
    SprAnimSet(coasterWorld2_SaveFaceSpr->spriteGroup, 0, coasterWorld2_SaveFaceSpr->model[0], 0);
    SprPrioSet(coasterWorld2_SaveFaceSpr->spriteGroup, 0, 16);
    SprAttrSet(coasterWorld2_SaveFaceSpr->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(coasterWorld2_SaveFaceSpr->spriteGroup, 0, 62, 95);
    DataClose(data);
    coasterWorld2_SaveWin[6] = MBWinBlankCharCreate(coasterWorld2_SaveWinPos[6][0], coasterWorld2_SaveWinPos[6][1], 24, 5);
    for (i = 0; i < 4; i++) {
        HuWinMesMaxSizeGet(1, size, coasterWorld2_SaveMesTbl[i]);
        coasterWorld2_SaveWin[i] = HuWinCreate(coasterWorld2_SaveWinPos[i][0], coasterWorld2_SaveWinPos[i][1], size[0], size[1], 0, 0);
        HuWinBGTPLvlSet(coasterWorld2_SaveWin[i], 0);
        HuWinMesSpeedSet(coasterWorld2_SaveWin[i], 0);
        HuWinMesSet(coasterWorld2_SaveWin[i], coasterWorld2_SaveMesTbl[i], -1, -1);
    }
    i = 4;
    HuWinMesMaxSizeGet(1, size, coasterWorld2_SaveLevelMesTbl[coasterWorld2_SaveWork.difficulty]);
    coasterWorld2_SaveWin[i] = HuWinCreate(coasterWorld2_SaveWinPos[i][0], coasterWorld2_SaveWinPos[i][1], size[0], size[1], 0, 0);
    HuWinBGTPLvlSet(coasterWorld2_SaveWin[i], 0);
    HuWinMesSpeedSet(coasterWorld2_SaveWin[i], 0);
    HuWinMesSet(coasterWorld2_SaveWin[i], coasterWorld2_SaveLevelMesTbl[coasterWorld2_SaveWork.difficulty], -1, -1);
    sprintf(coasterWorld2_SaveGameText, "%2d", coasterWorld2_SaveWork.minigame);
    HuWinInsertMesSizeSet((u32)coasterWorld2_SaveGameText, 0);
    sprintf(coasterWorld2_SaveLivesText, "%2d", coasterWorld2_SaveWork.lives);
    HuWinInsertMesSizeSet((u32)coasterWorld2_SaveLivesText, 1);
    sprintf(coasterWorld2_SaveCoinsText, "%2d", coasterWorld2_SaveWork.coins);
    HuWinInsertMesSizeSet((u32)coasterWorld2_SaveCoinsText, 2);
    i = 5;
    HuWinMesMaxSizeGet(1, size, coasterWorld2_SaveMesTbl[i]);
    coasterWorld2_SaveWin[i] = HuWinCreate(coasterWorld2_SaveWinPos[i][0], coasterWorld2_SaveWinPos[i][1], size[0], size[1] * 2, 0, 0);
    HuWinData[coasterWorld2_SaveWin[i]].charH = 18;
    HuWinBGTPLvlSet(coasterWorld2_SaveWin[i], 0);
    HuWinMesSpeedSet(coasterWorld2_SaveWin[i], 0);
    HuWinInsertMesSet(coasterWorld2_SaveWin[i], (u32)coasterWorld2_SaveGameText, 0);
    HuWinInsertMesSet(coasterWorld2_SaveWin[i], (u32)coasterWorld2_SaveLivesText, 1);
    HuWinInsertMesSet(coasterWorld2_SaveWin[i], (u32)coasterWorld2_SaveCoinsText, 2);
    HuWinMesSet(coasterWorld2_SaveWin[i], coasterWorld2_SaveMesTbl[i], -1, -1);
}

// Removes that.
void coasterWorld2_SaveWinKill(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        HuWinKill(coasterWorld2_SaveWin[i]);
    }
    MBSprSetKill(coasterWorld2_SaveFaceSpr);
}

// GOTO-REVIEW: asks for the save file again. Tried: while (TRUE), for (;;) and do...while, with continue or break at the retries, and with
// the messages at the end inside or after the loop. In every real loop the compiler keeps the message position and the address of the save
// data in saved registers. The ROM loads them again each time.
void coasterWorld2_SaveExec(void) {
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
        SLReadCoaster(&coasterWorld2_SaveWork);
        if (coasterWorld2_SaveFlagGet(0)) {
            coasterWorld2_SaveWinCreate();
            sprintf(str, "%d", coasterWorld2_SaveWork.world + 1);
            sMBDlgWinInsertCreate(41, 0x5CF, (s32)str, 0, 0, 0, 0, 170);
            choice = HuWinChoiceWait(mbDlgWinId, 0, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            HuPrcVSleep();
            coasterWorld2_SaveWinKill();
            if (choice != 0) {
                goto retry;
            }
        }
        coaster_FlagSet(0);
        _ClearFlag(FLAG_BOARD_SAVED);
        SLSaveCoaster();
        SLReadCoaster(&coasterWorld2_SaveWork);
        coasterWorld2_SaveWinCreate();
        sMBDlgWinInsertCreate(41, 0x5D0, 0, 0, 0, 0, 0, 170);
        choice = HuWinChoiceWait(mbDlgWinId, 0, 1);
        MBDlgWinClose();
        MBDlgWinKill();
        coasterWorld2_SaveWinKill();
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
        MBDlgWinExecY(41, coasterWorld2_SaveStarMesTbl[coasterWork.difficulty], 170);
    }
}

// Shows the name of the minigame of a stage and waits for A.
void coasterWorld2_StageNameExec(s32 stage) {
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
void coasterWorld2_OvlEntryNew(void) {
    coasterWork.world = 1;
    omInitObjMan(10, 0);
    omOvlGotoEx(OVL_COASTER_WORLD2, 1, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Puts the player on the first space and clears the flags of the world.
void coasterWorld2_WorldInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    coaster_FlagClear(13);
    coaster_FlagClear(14);
    coaster_FlagClear(15);
    coaster_FlagClear(16);
    coaster_FlagClear(17);
    coaster_FlagSet(12);
    coaster_MgSet(-1);
    omOvlReturnEx(1);
}

// Prepares map, light and models.
void coasterWorld2_Setup(void) {
    omInitObjMan(80, 40);
    Hu3DCamInit(2);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    coaster_ObjectSetup(48, 72);
    MBMasuEventTblAdd(coasterWorld2_MasuEventTbl);
    coasterWorld2_SpaceFlagUpdate();
    coasterWorld2_MasksCreate();
}

// Entry of the map.
void coasterWorld2_OvlEntryMap(void) {
    coasterWorld2_Setup();
    coaster_MapStart(0);
    PlayMusic(73);
}

// Creates a mask of the map. The model is called "mask" in its data; what it hides is not clear from the code.
void coasterWorld2_MaskCreate(s16 index) {
    Object *obj;

    if (coasterWorld2_Masks[index] == NULL) {
        obj = MBModelCreate(172, NULL);
        Hu3DModelAttrChange(obj->omObj1->model[0], HU3D_ATTR_BLANK, HU3D_ATTR_BLANK);
        Hu3DModelRemakeStatic(obj->omObj1->model[0]);
        MBModelTempAllocFree(obj);
        coasterWorld2_Masks[index] = obj;
        obj->flags |= 2;
    }
}

// Creates the masks of the map.
void coasterWorld2_MasksCreate(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        coasterWorld2_Masks[i] = NULL;
        coasterWorld2_MaskCreate(i);
    }
}

// Event of the space with stage 4.
void coasterWorld2_StageSpace4(void) {
    coaster_MgSet(4);
    coasterWorld2_StageNameExec(4);
}

// Event of the space with stage 5.
void coasterWorld2_StageSpace5(void) {
    coaster_MgSet(5);
    coasterWorld2_StageNameExec(5);
}

// Event of the space with stage 6.
void coasterWorld2_StageSpace6(void) {
    coaster_MgSet(6);
    coasterWorld2_StageNameExec(6);
}

// Event of the space with stage 7.
void coasterWorld2_StageSpace7(void) {
    coaster_MgSet(7);
    coasterWorld2_StageNameExec(7);
}

// Event of the space with stage 8.
void coasterWorld2_StageSpace8(void) {
    coaster_MgSet(8);
    coasterWorld2_StageNameExec(8);
}

// Event of the save space.
void coasterWorld2_SaveSpace(void) {
    coaster_MgSet(-2);
    coasterWorld2_SaveExec();
}

// Event that leaves for another world.
void coasterWorld2_WorldChange2(void) {
    coaster_ExitWorldSet(2, 0, 1, 1);
}

// Loads the page that shows lives and coins after a minigame.
void coasterWorld2_ResultInit(void) {
    s16 digitCount[2];
    s16 digits[2][4];
    s16 value[2];
    void *data;
    s16 i;
    s16 j;
    s16 member;
    s32 group;

    coasterWorld2_ResultWin = HuWinCreate(0, 0, 320, 240, 0, WIN_CREATE_FREE);
    HuWinBGTPLvlSet(coasterWorld2_ResultWin, 200);
    HuWinBGColSet(coasterWorld2_ResultWin, 0, 0, 0);
    coasterWorld2_ResultTitleGroup = SprCreate(3, 5);
    SprPosSet(coasterWorld2_ResultTitleGroup, 0, 0, 0);
    data = DataRead(coasterWorld2_ResultTitleFile[coasterWorld2_ResultWinF][0]);
    coasterWorld2_ResultTitleAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(coasterWorld2_ResultTitleGroup, 1, coasterWorld2_ResultTitleAnim, 0);
    HuSprAnmModeSet(coasterWorld2_ResultTitleGroup, 1, HUSPR_ANM_FRAMES);
    SprPrioSet(coasterWorld2_ResultTitleGroup, 1, 16);
    SprAttrSet(coasterWorld2_ResultTitleGroup, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPosSet(coasterWorld2_ResultTitleGroup, 1, 160, 170);
    HuSprAnmSpeedSet(coasterWorld2_ResultTitleGroup, 1, 0.0f);
    coasterWorld2_ResultFrameGroup = SprCreate(3, 5);
    SprPosSet(coasterWorld2_ResultFrameGroup, 0, 0, 0);
    data = DataRead(coasterWorld2_ResultFrameFile[0]);
    coasterWorld2_ResultFrameAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(coasterWorld2_ResultFrameGroup, 1, coasterWorld2_ResultFrameAnim, 0);
    HuSprAnmModeSet(coasterWorld2_ResultFrameGroup, 1, HUSPR_ANM_FRAMES);
    SprPrioSet(coasterWorld2_ResultFrameGroup, 1, 16);
    SprAttrSet(coasterWorld2_ResultFrameGroup, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPosSet(coasterWorld2_ResultFrameGroup, 1, 160, 160);
    HuSprAnmSpeedSet(coasterWorld2_ResultTitleGroup, 1, 0.0f);
    value[0] = coasterWork.lives - coasterWorld2_ResultLivesOld;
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
        coasterWorld2_ResultNumGroup[i] = group;
        if (i != 0) {
            if (value[i] >= 0) {
                data = DataRead(0xD0005);
            } else {
                data = DataRead(0xD0004);
            }
        } else {
            data = DataRead(0xD0004);
        }
        coasterWorld2_ResultIconAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, coasterWorld2_ResultIconAnim[i], 0);
        HuSprParentSet(group, member, -1);
        SprAttrSet(group, member, HUSPR_ATTR_DISPOFF);
        SprPosSet(group, member, coasterWorld2_ResultNumPos[i][0], coasterWorld2_ResultNumPos[i][1]);
        member++;
        SprAnimSet(group, member, coasterWorld2_ResultIconAnim[i], 0);
        HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
        SprPrioSet(group, member, 15);
        SprAttrSet(group, member, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(group, member, 0, 0);
        HuSprParentSet(group, member, 0);
        member++;
        for (j = 0; j < 4; j++) {
            data = DataRead(0xC000D);
            coasterWorld2_ResultDigitAnim[i][j] = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(group, member, coasterWorld2_ResultDigitAnim[i][j], 0);
            HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
            SprPrioSet(group, member, 14);
            SprAttrSet(group, member, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
            HuSprAnmSet(group, member, digits[i][j], 0);
            HuSprParentSet(group, member, 0);
            HuSprAnmSpeedSet(group, member, 0.0f);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(group, member, coasterWorld2_ResultDigitPos[digitCount[0]][j], 2);
                } else {
                    SprPosSet(group, member, coasterWorld2_ResultDigitPos[digitCount[i]][j] + 4, 2);
                }
            } else if (coasterWorld2_ResultWinF == 0) {
                if (value[i] == 0) {
                    SprPosSet(group, member, coasterWorld2_ResultDigitPos[digitCount[i]][j], 2);
                } else {
                    SprPosSet(group, member, coasterWorld2_ResultDigitPos[digitCount[i]][j] + 4, 2);
                }
            } else {
                HuSprColorSet(group, member, 255, 0, 0);
                SprPosSet(group, member, coasterWorld2_ResultDigitPos[digitCount[i]][j], 2);
            }
            member++;
        }
        data = DataRead(0xC000D);
        coasterWorld2_ResultCrossAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, coasterWorld2_ResultCrossAnim[i], 0);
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
                SprPosSet(group, member, coasterWorld2_ResultDigitPos[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (coasterWorld2_ResultWinF == 0) {
            if (value[i] == 0) {
                SprPosSet(group, member, -1000, 2);
                HuSprAnmSet(group, member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(group, member, 11, 0);
                } else {
                    HuSprAnmSet(group, member, 12, 0);
                }
                SprPosSet(group, member, coasterWorld2_ResultDigitPos[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(group, member, -1000, 2);
            HuSprAnmSet(group, member, 10, 0);
        }
    }
    group = SprCreate(7, 5);
    coasterWorld2_ResultNumGroup[2] = group;
    data = DataRead(0xD0005);
    coasterWorld2_ResultIconAnim[2] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, coasterWorld2_ResultIconAnim[2], 0);
    HuSprParentSet(group, 0, -1);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, coasterWorld2_ResultNumPos[0][0], coasterWorld2_ResultNumPos[0][1]);
    SprAnimSet(group, 1, coasterWorld2_ResultIconAnim[2], 0);
    HuSprAnmModeSet(group, 1, HUSPR_ANM_FRAMES);
    SprPrioSet(group, 1, 15);
    SprAttrSet(group, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 1, 0, 0);
    HuSprParentSet(group, 1, 0);
    data = DataRead(0xD0006);
    coasterWorld2_ResultNumAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 2, coasterWorld2_ResultNumAnim, 0);
    HuSprAnmModeSet(group, 2, HUSPR_ANM_FRAMES);
    SprPrioSet(group, 2, 14);
    SprAttrSet(group, 2, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 2, 0);
    SprPosSet(group, 2, 0, 2);
}

// Removes its window.
void coasterWorld2_ResultKill(void) {
    HuWinKill(coasterWorld2_ResultWin);
}

// Sets the camera of the two figures.
void coasterWorld2_ResultCameraSet(void) {
    Hu3DCamSetPerspective(1, 40.0f, 200.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(1, &coasterWorld2_ResultCameraPos, &coasterWorld2_ResultCameraAt, &coasterWorld2_ResultCameraUp);
    Hu3DCamUpdateMtx(1);
    CameraViewportSet(1, &coasterWorld2_ResultViewScale, &coasterWorld2_ResultViewTrans);
}

// Sets it each frame.
void coasterWorld2_ResultCameraProc(void) {
    while (TRUE) {
        coasterWorld2_ResultCameraSet();
        HuPrcVSleep();
    }
}

// Keeps the figures in their places.
void coasterWorld2_ResultObjProc(void) {
    Vec pos;
    Process *proc;

    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&pos, 0.0f, 0.0f, 0.0f);
    proc = MBPlayerPosMoveCreate(&coasterWorld2_ResultStageObj->coords, &pos, &coasterWorld2_ResultStageObj->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    Hu3DMotionAttrChange(coasterWorld2_ResultStageObj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    HuVecCopyXYZ(&coasterWorld2_ResultPlayerObj->coords, -6.27895f, 19.16755f, 0.0f);
    HuVecCopyXYZ(&coasterWorld2_ResultPartnerObj->coords, 5.623f, 19.16755f, 0.0f);
    HuPrcVSleep();
    MBModelHookReset(coasterWorld2_ResultPlayerObj->omObj1->model[0]);
    MBModelHookReset(coasterWorld2_ResultPartnerObj->omObj1->model[0]);
    HuPrcVSleep();
    MBVecForwardSet(&pos);
    proc = MBVecTurnCreate(&coasterWorld2_ResultPlayerObj->rot, &pos, &coasterWorld2_ResultPlayerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = MBVecTurnCreate(&coasterWorld2_ResultPartnerObj->rot, &pos, &coasterWorld2_ResultPartnerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    if (coasterWorld2_ResultWinF == 0) {
        MBMotionSet(coasterWorld2_ResultPlayerObj, 6, 0);
        MBMotionSet(coasterWorld2_ResultPartnerObj, 6, 0);
        CharVoicePlay(coasterWorld2_ResultMotionDir[coasterWork.character[0]] | 0x54);
    } else {
        MBMotionSet(coasterWorld2_ResultPlayerObj, 3, 0);
        MBMotionSet(coasterWorld2_ResultPartnerObj, 3, 0);
    }
    while (TRUE) {
        if (coasterWorld2_ResultLoseF != 0) {
            MBMotionSet(coasterWorld2_ResultPlayerObj, 5, 0);
            MBMotionSet(coasterWorld2_ResultPartnerObj, 5, 0);
            HuPrcSleep(30);
            break;
        }
        if (coasterWorld2_ResultEndF != 0) {
            break;
        }
        HuPrcVSleep();
    }
    MBMotionShiftSet(coasterWorld2_ResultPlayerObj, -1, 0, 10, 2);
    MBMotionShiftSet(coasterWorld2_ResultPartnerObj, -1, 0, 10, 2);
    HuVecCopyXYZ(&pos, -1.0f, 0.0f, 0.0f);
    proc = MBVecTurnCreate(&coasterWorld2_ResultPlayerObj->rot, &pos, &coasterWorld2_ResultPlayerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = MBVecTurnCreate(&coasterWorld2_ResultPartnerObj->rot, &pos, &coasterWorld2_ResultPartnerObj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    MBModelHookSet(coasterWorld2_ResultStageObj, "point1", coasterWorld2_ResultPlayerObj->omObj1->model[0]);
    MBModelHookSet(coasterWorld2_ResultStageObj, "point2", coasterWorld2_ResultPartnerObj->omObj1->model[0]);
    Hu3DMotionAttrChange(coasterWorld2_ResultStageObj->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
    HuVecCopyXYZ(&pos, -100.0f, 0.0f, 0.0f);
    proc = MBPlayerPosMoveCreate(&coasterWorld2_ResultStageObj->coords, &pos, &coasterWorld2_ResultStageObj->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Creates the figures.
void coasterWorld2_ResultObjCreate(void) {
    coasterWorld2_ResultCameraTask = omAddPrcObj(coasterWorld2_ResultCameraProc, 0x4000, 0, 0);
    coasterWorld2_ResultCameraPos.x = 0.0f;
    coasterWorld2_ResultCameraPos.y = 250.0f;
    coasterWorld2_ResultCameraPos.z = 200.0f;
    coasterWorld2_ResultCameraAt.x = 0.0f;
    coasterWorld2_ResultCameraAt.y = 0.0f;
    coasterWorld2_ResultCameraAt.z = 0.0f;
    coasterWorld2_ResultCameraUp.x = 0.0f;
    coasterWorld2_ResultCameraUp.y = 1.0f;
    coasterWorld2_ResultCameraUp.z = 0.0f;
    coasterWorld2_ResultViewScale.x = 1280.0f;
    coasterWorld2_ResultViewScale.y = 960.0f;
    coasterWorld2_ResultViewScale.z = 511.0f;
    coasterWorld2_ResultViewTrans.x = 640.0f;
    coasterWorld2_ResultViewTrans.y = 480.0f;
    coasterWorld2_ResultViewTrans.z = 511.5f;
    coasterWorld2_ResultCameraSet();
    coasterWorld2_ResultStageObj = MBModelCreate(170, NULL);
    HuVecCopyXYZ(&coasterWorld2_ResultStageObj->rot, -1.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&coasterWorld2_ResultStageObj->coords, 100.0f, 0.0f, 0.0f);
    coasterWorld2_ResultStageObj->flags |= 1;
    Hu3DModelCameraSet(coasterWorld2_ResultStageObj->omObj1->model[0], 2);
    coasterWorld2_ResultPlayerObj = MBModelCreate(coasterWorld2_ResultObjNo[coasterWork.character[0]], mbPlayerMotionTbl[coasterWork.character[0]]);
    HuVecCopyXYZ(&coasterWorld2_ResultPlayerObj->rot, -1.0f, 0.0f, 0.0f);
    coasterWorld2_ResultPlayerObj->flags |= 1;
    Hu3DModelCameraSet(coasterWorld2_ResultPlayerObj->omObj1->model[0], 2);
    coasterWorld2_ResultPartnerObj = MBModelCreate(coasterWorld2_ResultObjNo[coasterWork.character[1]], mbPlayerMotionTbl[coasterWork.character[1]]);
    HuVecCopyXYZ(&coasterWorld2_ResultPartnerObj->rot, -1.0f, 0.0f, 0.0f);
    coasterWorld2_ResultPartnerObj->flags |= 1;
    Hu3DModelCameraSet(coasterWorld2_ResultPartnerObj->omObj1->model[0], 2);
    MBModelHookSet(coasterWorld2_ResultStageObj, "point1", coasterWorld2_ResultPlayerObj->omObj1->model[0]);
    MBModelHookSet(coasterWorld2_ResultStageObj, "point2", coasterWorld2_ResultPartnerObj->omObj1->model[0]);
    coasterWorld2_ResultObjTask = omAddPrcObj(coasterWorld2_ResultObjProc, 0x4000, 0, 0);
}

// Removes the figures.
void coasterWorld2_ResultObjKill(void) {
    omDelPrcObj(coasterWorld2_ResultCameraTask);
    omDelPrcObj(coasterWorld2_ResultObjTask);
    MBModelKill(coasterWorld2_ResultPlayerObj);
    MBModelKill(coasterWorld2_ResultPartnerObj);
    MBModelKill(coasterWorld2_ResultStageObj);
}

// Plays the motions and voices for a win or a loss.
void coasterWorld2_ResultMotionProc(void) {
    switch (coasterWorld2_ResultWinF) {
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
void coasterWorld2_ResultNumOpen(s8 no) {
    s32 index = no;
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(coasterWorld2_ResultNumGroup[index], i + 1, HUSPR_ATTR_DISPOFF);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(coasterWorld2_ResultNumGroup[index], i + 1, scale, scale);
        }
        if (coasterWorld2_ResultNumF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(coasterWorld2_ResultNumGroup[index], i + 1, 1.0f, 1.0f);
    }
}

// Shows all numbers.
void coasterWorld2_ResultNumOpenAll(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(coasterWorld2_ResultNumGroup[0], i + 1, HUSPR_ATTR_DISPOFF);
        SprAttrReset(coasterWorld2_ResultNumGroup[1], i + 1, HUSPR_ATTR_DISPOFF);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(coasterWorld2_ResultNumGroup[0], i + 1, scale, scale);
            SprScaleSet(coasterWorld2_ResultNumGroup[1], i + 1, scale, scale);
        }
        if (coasterWorld2_ResultNumF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(coasterWorld2_ResultNumGroup[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(coasterWorld2_ResultNumGroup[1], i + 1, 1.0f, 1.0f);
    }
}

// Hides the numbers.
void coasterWorld2_ResultNumClose(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprScaleSet(coasterWorld2_ResultNumGroup[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(coasterWorld2_ResultNumGroup[1], i + 1, 1.0f, 1.0f);
    }
    for (scale = 1.0f; scale > 0.0f; scale -= 0.3f) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(coasterWorld2_ResultNumGroup[0], i + 1, scale, scale);
            SprScaleSet(coasterWorld2_ResultNumGroup[1], i + 1, scale, scale);
        }
        if (coasterWorld2_ResultNumF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprAttrSet(coasterWorld2_ResultNumGroup[0], i + 1, HUSPR_ATTR_DISPOFF);
        SprAttrSet(coasterWorld2_ResultNumGroup[1], i + 1, HUSPR_ATTR_DISPOFF);
    }
}

// Writes the numbers.
void coasterWorld2_ResultNumUpdate(void) {
    s16 value[4];
    s16 digitCount[4];
    s16 digits[4][4];
    s32 i;
    s32 j;
    s16 member;

    value[0] = coasterWork.lives - coasterWorld2_ResultLivesOld;
    if (coasterWork.winStreak > 0) {
        value[1] = (gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus) * coasterWork.winStreak - coasterWorld2_ResultCoins;
    } else {
        value[1] = gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus - coasterWorld2_ResultCoins;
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
            HuSprAnmSet(coasterWorld2_ResultNumGroup[i], member, digits[i][j], 0);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(coasterWorld2_ResultNumGroup[0], member, coasterWorld2_ResultDigitPos2[digitCount[0]][j], 2);
                } else {
                    SprPosSet(coasterWorld2_ResultNumGroup[i], member, coasterWorld2_ResultDigitPos2[digitCount[i]][j] + 4, 2);
                }
            } else if (coasterWorld2_ResultWinF == 0) {
                if (value[i] == 0) {
                    SprPosSet(coasterWorld2_ResultNumGroup[i], member, coasterWorld2_ResultDigitPos2[digitCount[i]][j], 2);
                } else {
                    SprPosSet(coasterWorld2_ResultNumGroup[i], member, coasterWorld2_ResultDigitPos2[digitCount[i]][j] + 4, 2);
                }
            } else {
                SprPosSet(coasterWorld2_ResultNumGroup[i], member, coasterWorld2_ResultDigitPos2[digitCount[i]][j], 2);
            }
            member++;
        }
        if (i == 0) {
            if (value[0] == 0) {
                SprPosSet(coasterWorld2_ResultNumGroup[0], member, -1000, -2);
                HuSprAnmSet(coasterWorld2_ResultNumGroup[0], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(coasterWorld2_ResultNumGroup[i], member, 11, 0);
                } else {
                    HuSprAnmSet(coasterWorld2_ResultNumGroup[i], member, 12, 0);
                }
                SprPosSet(coasterWorld2_ResultNumGroup[i], member, coasterWorld2_ResultDigitPos2[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (coasterWorld2_ResultWinF == 0) {
            if (value[i] == 0) {
                SprPosSet(coasterWorld2_ResultNumGroup[i], member, -1000, -2);
                HuSprAnmSet(coasterWorld2_ResultNumGroup[i], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    HuSprAnmSet(coasterWorld2_ResultNumGroup[i], member, 11, 0);
                } else {
                    HuSprAnmSet(coasterWorld2_ResultNumGroup[i], member, 12, 0);
                }
                SprPosSet(coasterWorld2_ResultNumGroup[i], member, coasterWorld2_ResultDigitPos2[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(coasterWorld2_ResultNumGroup[i], member, -1000, -2);
            HuSprAnmSet(coasterWorld2_ResultNumGroup[i], member, 10, 0);
        }
    }
}

// Counts the coins that were won.
void coasterWorld2_ResultCoinAdd(void) {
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
    while (coins > coasterWorld2_ResultCoins) {
        coasterWorld2_ResultCoins += step;
        if (coins <= coasterWorld2_ResultCoins) {
            coasterWork.coins += step - (coasterWorld2_ResultCoins - coins);
            coasterWorld2_ResultCoins = coins;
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
                coasterWorld2_ResultNumOpen(2);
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
        coasterWorld2_ResultNumUpdate();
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
            coasterWorld2_ResultNumOpen(2);
        }
    }
    coasterWorld2_ResultNumUpdate();
}

// Shows the end when no life is left.
void coasterWorld2_ResultGameOver(void) {
    s16 size[2];
    s32 win;
    s8 choice;

    SprAttrSet(coasterWorld2_ResultTitleGroup, 1, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    PlayMusic(20);
    SprAttrReset(coasterWorld2_ResultFrameGroup, 1, HUSPR_ATTR_DISPOFF);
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
        coasterWorld2_ResultLoseF = 1;
        HuPrcSleep(30);
    }
    coasterWorld2_ResultChoice = choice;
    coasterWorld2_ResultGameOverF = 1;
}

// Shows how many wins there were in a row.
void coasterWorld2_ResultStreakExec(void) {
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
        coasterWorld2_ResultNumUpdate();
        HuAudFXPlay(0x33D);
        HuPrcSleep(25);
    }
}

// Runs the page.
void coasterWorld2_ResultExec(void) {
    s16 i;
    s8 gameOver;

    switch (coasterWorld2_ResultWinF) {
    case 0:
        HuPrcSleep(36);
        HuAudSubSeqPlay(68);
        break;
    case 1:
        HuPrcSleep(36);
        HuAudSubSeqPlay(69);
        break;
    }
    SprAttrReset(coasterWorld2_ResultTitleGroup, 1, HUSPR_ATTR_DISPOFF);
    omAddPrcObj(coasterWorld2_ResultMotionProc, 0x300, 0x2500, 0);
    HuPrcSleep(60);
    if (coasterWorld2_ResultWinF == 0) {
        HuPrcSleep(30);
    } else {
        HuPrcSleep(20);
    }
    gameOver = FALSE;
    switch (coasterWorld2_ResultWinF) {
    case 0:
        coasterWorld2_ResultNumOpen(1);
        for (i = 0; i < 30 && coasterWorld2_ResultNumF != 1; i++) {
            HuPrcVSleep();
        }
        coasterWorld2_ResultStreakExec();
        coasterWorld2_ResultCoinAdd();
        coasterWorld2_ResultNumClose();
        break;
    case 1:
        if (coasterWork.lives <= 0) {
            gameOver = TRUE;
        }
        coasterWork.lives--;
        coasterWorld2_ResultNumUpdate();
        if (coasterWork.lives < 0) {
            coasterWork.lives = 0;
        }
        coasterWorld2_ResultNumOpenAll();
        for (i = 0; i < 30 && coasterWorld2_ResultNumF != 1; i++) {
            HuPrcVSleep();
        }
        coasterWorld2_ResultNumClose();
        break;
    }
    if (gameOver) {
        coasterWorld2_ResultGameOver();
    } else {
        coasterWorld2_ResultEndF = 1;
    }
}

// Was the minigame won.
s32 coasterWorld2_MgIsWon(s16 minigame) {
    s32 coins = gPlayers[0].coins_mg_bonus + gPlayers[0].coins_mg;

    switch (minigame) {
    case MG_MAGNET_CARTA + 1:
        if (coins < coasterWorld2_CoinGoalTblA[coasterWork.difficulty]) {
            return FALSE;
        }
        break;
    case MG_QUICKSAND_CACHE + 1:
        if (coins < coasterWorld2_CoinGoalTblB[coasterWork.difficulty]) {
            return FALSE;
        }
        break;
    case MG_DEEP_SEA_SALVAGE + 1:
        if (coins < coasterWorld2_CoinGoalTblC[coasterWork.difficulty]) {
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
void coasterWorld2_ResultSprKill(void) {
    s32 i;
    s32 j;

    SprKill(coasterWorld2_ResultTitleGroup);
    SprKill(coasterWorld2_ResultFrameGroup);
    for (i = 0; i < 3; i++) {
        SprKill(coasterWorld2_ResultNumGroup[i]);
        SprAnimKill(coasterWorld2_ResultIconAnim[i]);
    }
    SprAnimKill(coasterWorld2_ResultNumAnim);
    for (i = 0; i < 2; i++) {
        SprAnimKill(coasterWorld2_ResultCrossAnim[i]);
        for (j = 0; j < 4; j++) {
            SprAnimKill(coasterWorld2_ResultDigitAnim[i][j]);
        }
    }
    SprAnimKill(coasterWorld2_ResultTitleAnim);
    SprAnimKill(coasterWorld2_ResultFrameAnim);
}

// Shows the page, then goes back to the map.
void coasterWorld2_ResultProc(void) {
    Hu3DModelLayerSet(HuSprReplayHookModelId, 2);
    Hu3DModelCameraSet(HuSprReplayHookModelId, 1);
    if (coasterWorld2_MgIsWon(GwSystem.chosenMinigameIndex)) {
        coasterWorld2_ResultWinF = 0;
        _SetFlag(FLAG_COASTER_WON);
        coasterWork.winStreak++;
        PlayMusic(66);
    } else {
        coasterWorld2_ResultWinF = 1;
        _ClearFlag(FLAG_COASTER_WON);
        coasterWork.winStreak = 0;
        PlayMusic(67);
    }
    coasterWorld2_ResultCoinsOld = coasterWork.coins;
    coasterWorld2_ResultLivesOld = coasterWork.lives;
    coasterWorld2_ResultInit();
    coasterWorld2_ResultObjCreate();
    Hu3DMotionAttrChange(coasterCarObj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(gPlayers[0].player_obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(gPlayers[1].player_obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    coasterWorld2_ResultExec();
    HuPrcSleep(30);
    HuAudSeqFadeOut(90);
    InitFadeOut(0, 16);
    HuPrcSleep(17);
    coasterWorld2_ResultKill();
    coasterWorld2_ResultObjKill();
    coasterWorld2_ResultSprKill();
    switch (coasterWorld2_ResultChoice) {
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
void coasterWorld2_OvlEntryResult(void) {
    coasterWorld2_Setup();
    coaster_MapStart(1);
    omAddPrcObj(coasterWorld2_ResultProc, 4101, 4096, 0);
}

// Puts the player back at the last stage that was passed.
void coasterWorld2_RetryPosSet(void) {
    if (coaster_FlagCheck(17)) {
        MBMoveMasuSet(0, 0, 20);
    } else if (coaster_FlagCheck(16)) {
        MBMoveMasuSet(0, 0, 16);
    } else if (coaster_FlagCheck(15)) {
        MBMoveMasuSet(0, 0, 11);
    } else if (coaster_FlagCheck(14)) {
        MBMoveMasuSet(0, 0, 7);
    } else if (coaster_FlagCheck(13)) {
        MBMoveMasuSet(0, 0, 3);
    } else {
        MBMoveMasuSet(0, 0, 0);
    }
    omOvlReturnEx(1);
}
