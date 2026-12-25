/*
 * Board: the pause menu with its pages, and the players: coins, motions, models and computer level.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/101840.c and 105D50.c.
 */
#include "common.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "game/window.h"
#include "game/board.h"
#include "game/object.h"
#include "math.h"
#include "game/malloc.h"
#include "game/gamework_data.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#include "game/wipe_defs.h"

// Pages of the pause menu.
enum {
    PAUSE_PAGE_NONE,
    PAUSE_PAGE_MAIN,
    PAUSE_PAGE_PAD,
    PAUSE_PAGE_OPTION = 4,
    PAUSE_PAGE_EXPLAIN,
    PAUSE_PAGE_SAVE_TYPE,
    PAUSE_PAGE_MES_SPEED,
    PAUSE_PAGE_QUIT
};

typedef struct DlgKeyWork {
    /* 0x00 */ s32 *mesTbl;
    /* 0x04 */ s16 winId;
} DlgKeyWork;

extern s32 mbPauseCharFileTbl[6]; // picture of each character in the controller settings
extern s32 mbPauseCharNameFileTbl[6]; // name of each character in the controller settings
extern s32 mbPausePadFileTbl[8]; // pictures of the controller settings
extern s8 mbPausePortSprTbl[8];
extern s8 mbPauseComLevelSprTbl[8];
extern s16 mbPauseCursorXTbl[8];
extern s16 mbPauseCursorYTbl[8];
extern u16 mbPausePadCursorMoveTbl[4][4]; // next cursor position, by position and direction
extern MBGuide *mbGuideData;
extern MBSprSet *mbPauseTitleSpr;
extern s16 mbPausePadFlashF;
extern s16 mbPauseQuitF;
extern s32 mbPauseMesSpeedMesTbl[];
extern s32 mbPauseQuitMesTbl[];
extern s32 mbPauseQuitMesTbl2[]; // used in the Mini-Game Stadium
extern s16 mbGuideFlag;
extern s32 mbPauseMesMode; // selects the other set of messages, see MBPauseMesNumGet

extern u8 mbPlayerComLevelTbl[];
extern u8 mbPlayerComLevelTbl2[];
extern u8 mbPlayerModelTbl3[][6]; // model of each character, by board

extern s32 mbPauseBoardFileTbl[]; // board name picture in the pause menu
extern s32 mbPauseTurnFileTbl[]; // picture for the number of turns in the pause menu
extern s16 mbPauseBoardYTbl[];
extern s16 mbPauseTurnYTbl[];
extern s32 mbPauseOptionMesTbl[];
extern s32 mbPauseOptionMesTbl2[]; // used in the Mini-Game Stadium
extern s32 mbPauseExplainMesTbl[];
extern s32 mbPauseExplainMesTbl2[]; // used in the Mini-Game Stadium
extern s32 mbPauseSaveTypeMesTbl2[]; // used while there is no save of a board game
extern s32 mbPauseSaveTypeMesTbl[];
extern u8 mbPlayerModelTbl[][6]; // model of each character, by board
extern u8 mbPlayerModelTbl2[][6]; // model of each character, by board

void MBPauseDlgMesSet(s16, s32);
void sMBPausePadSwap(GW_PLAYER *target, s16 padNo);
s32 sMBPausePadNextGet(GW_PLAYER *, s16);
void sMBPausePadFlashSet(s16);
void sMBPausePadCursorPosSet(MBSprSet *, s16);
void sMBPausePadFlashMain(void);
void MBPlayerComLevelSet(s32, u8);
s32 MBPauseMesNumGet(s32 messageId);
MBSprSet *MBPauseTurnNumCreate(s16);
void MBPauseMesMain(void);
s16 MBPauseModeExec(s16 type, s32 padNo);
void sMBPauseNumSprSet(MBSprSet *, s16, s16, s16, s16);
void sMBPlayerScaleProc(void);
void sMBPauseTitleCreate(void);
void sMBPauseTitleKill(void);

s16 sMBPauseWinStatGet(s16);
s16 MBPauseQuitMesCreate(s32, s16);
Process *MBPauseMesCreate(s16, s32 *);
// Turns a message number into the one for the current pause menu, which can use another set of messages.
s32 MBPauseMesNumGet(s32 messageId) {
    if (mbPauseMesMode != 0) {
        return messageId - 0x28B;
    }
    return messageId;
}

// Draw a number of up to two digits into two sprites starting at memberNo. Used for the turn count.
void sMBPauseNumSprSet(MBSprSet *board, s16 index, s16 value, s16 x, s16 y) {
    void *data = DataRead(0xA00CB);
    s32 i;
    u8 c;

    sprintf(omDbgStrBuf, "%2d", value);
    for (i = 0; i < 2; i++) {
        c = omDbgStrBuf[i];
        if (c != ' ') {
            board->model[index] = SprAnimRead(data);
            SprAnimSet(board->spriteGroup, index, board->model[index], c - '0');
            SprPrioSet(board->spriteGroup, index, 7);
            SprAttrSet(board->spriteGroup, index, HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
            SprPosSet(board->spriteGroup, index, x, y);
            HuSprColorAlphaSet(board->spriteGroup, index, 0xFF, 0xFF, 0xFF, 0xFF);
            index++;
        }
        x += 16;
    }
    DataClose(data);
}

// Create the sprites at the top of the pause menu: the game length picture, the current and total turns and the board picture.
MBSprSet *MBPauseTurnNumCreate(s16 type) {
    MBSprSet *board = MBSprSetCreate(7, 0);
    void *data;

    data = DataRead(mbPauseTurnFileTbl[GwSystem.current_game_length]);
    board->model[0] = SprAnimRead(data);
    SprAnimSet(board->spriteGroup, 0, board->model[0], 0);
    SprPrioSet(board->spriteGroup, 0, 7);
    SprAttrSet(board->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(board->spriteGroup, 0, 160, mbPauseBoardYTbl[type]);
    HuSprColorAlphaSet(board->spriteGroup, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    DataClose(data);
    data = DataRead(0xA00C9);
    board->model[1] = SprAnimRead(data);
    SprAnimSet(board->spriteGroup, 1, board->model[1], 0);
    SprPrioSet(board->spriteGroup, 1, 7);
    SprAttrSet(board->spriteGroup, 1, HUSPR_ATTR_XLU);
    SprPosSet(board->spriteGroup, 1, 140, mbPauseTurnYTbl[type]);
    HuSprColorAlphaSet(board->spriteGroup, 1, 0xFF, 0xFF, 0xFF, 0xFF);
    DataClose(data);
    switch (GwSystem.current_game_length) {
        case 0:
            sMBPauseNumSprSet(board, 2, GwSystem.total_turns, 173, mbPauseBoardYTbl[type]);
            break;
        case 1:
            sMBPauseNumSprSet(board, 2, GwSystem.total_turns, 202, mbPauseBoardYTbl[type]);
            break;
        case 2:
            sMBPauseNumSprSet(board, 2, GwSystem.total_turns, 173, mbPauseBoardYTbl[type]);
            break;
    }
    sMBPauseNumSprSet(board, 4, GwSystem.current_turn, 182, mbPauseTurnYTbl[type]);
    data = DataRead(mbPauseBoardFileTbl[GwSystem.current_board_index]);
    board->model[6] = SprAnimRead(data);
    SprAnimSet(board->spriteGroup, 6, board->model[6], 0);
    SprPrioSet(board->spriteGroup, 6, 7);
    SprAttrSet(board->spriteGroup, 6, HUSPR_ATTR_XLU);
    SprPosSet(board->spriteGroup, 6, 160, 60);
    DataClose(data);
    return board;
}

// Removes the sprites at the top of the pause menu.
void sMBPauseTurnNumKill(MBSprSet* sprite) {
    MBSprSetKill(sprite);
}

// First page of the pause menu.
s16 MBPauseMainScrExec(s32 padNo) {
    MBHelpWin* help1;
    MBHelpWin* help0;
    s16 ret;
    MBSprSet* turnNum;

    help0 = MBHelpWinCreate(9, 0xAE, 0);
    help1 = MBHelpWinCreate(5, 0xBC, 0);
    turnNum = MBPauseTurnNumCreate(0);
    HuPrcVSleep();

    while (1) {
        HuPrcVSleep();
        if (HuPadBtnDown[padNo] & A_BUTTON) {
            ret = PAUSE_PAGE_OPTION;
            break;
        } else if (HuPadBtnDown[padNo] & START_BUTTON) {
            ret = PAUSE_PAGE_NONE;
            break;
        }       
    }

    sMBPauseTurnNumKill(turnNum);
    MBHelpWinKill(help0);
    MBHelpWinKill(help1);
    return ret;
}

// Turns the head of the guide on boards 1 and 2, which face away from the window otherwise.
void sMBPauseGuideHeadSet(MBGuide *guide) {
    f32 *attr;

    if (GwSystem.current_board_index == 1 || GwSystem.current_board_index == 2) {
        Hu3DMotionTrackOff(guide->obj->omObj1->model[0], Hu3DModelMotionGet(guide->obj->omObj1->model[0]), "c100_1-atama", 'L', 'E');
        Hu3DMotionTrackOff(guide->obj->omObj1->model[0], Hu3DModelMotionGet(guide->obj->omObj1->model[0]), "c100_1-atama", 'L', 'F');
        attr = Hu3DModelObjGroupGet(guide->obj->omObj1->model[0], "c100_1-atama");
        attr[4] = 0.0f;
        attr[5] = -30.0f;
    }
}

// Hop the guide sideways to x over 14 frames. The options page uses it to bring it in and out.
void sMBPauseGuideMove(MBGuide *guide, s16 x) {
    s32 i;
    Object *obj;
    s16 step;
    s16 pos = guide->y;

    obj = guide->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.5f;
    step = (x - pos) / 14;

    for (i = 0; i < 14; i++) {
        pos = guide->y;
        MBGuidePosSet(guide, pos + step, 8);
        HuPrcVSleep();
    }
    MBGuidePosSet(guide, x, 8);
    MBMotionSet(guide->obj, 0, 2);
    sMBPauseGuideHeadSet(guide);
}

// Show another message in the guide's window.
void MBPauseDlgMesSet(s16 winId, s32 mesNo) {
    HuWinMesClear(winId);
    HuWinMesSet(winId, MBPauseMesNumGet(mesNo), -1, -1);
}

// Process: whenever the cursor moves, update the guide's message (and current setting) and the help window.
void MBPauseMesMain(void) {
    GW_SYSTEM *system;
    DlgKeyWork *work = HuPrcCurrentGet()->user_data;
    s32 *mesTbl = work->mesTbl;
    s16 win = work->winId;
    s16 cur = -1;
    s16 sel;
    s32 i;

    system = &GwSystem;
    while (TRUE) {
        sel = HuWinChoiceNoGet(win);
        if (sel != cur && sel != -1) {
            cur = sel;
            switch (mesTbl[sel]) {
                case 0x509:
                    for (i = 0; i < MB_MAX_PLAYERS; i++) {
                        if (gPlayers[i].flags & PLAYER_IS_CPU) {
                            HuWinInsertMesSet(mbGuideData->winId, MBPauseMesNumGet(0x50B), i);
                        } else {
                            HuWinInsertMesSet(mbGuideData->winId, MBPauseMesNumGet(0x50A), i);
                        }
                    }
                    break;
                case 0x50C:
                    HuWinInsertMesSet(mbGuideData->winId, MBPauseMesNumGet((system->show_minigame_explanations == 0) ? 0x50D : 0x50E), 0);
                    break;
                case 0x50F:
                    switch (system->message_speed) {
                        case 0:
                            HuWinInsertMesSet(mbGuideData->winId, MBPauseMesNumGet(0x510), 0);
                            break;
                        case 2:
                            HuWinInsertMesSet(mbGuideData->winId, MBPauseMesNumGet(0x512), 0);
                            break;
                        case 1:
                            HuWinInsertMesSet(mbGuideData->winId, MBPauseMesNumGet(0x511), 0);
                            break;
                    }
                    break;
                case 0x513:
                    switch (system->save_mode[0]) {
                        case 0:
                            HuWinInsertMesSet(mbGuideData->winId, MBPauseMesNumGet(0x514), 0);
                            break;
                        case 2:
                            HuWinInsertMesSet(mbGuideData->winId, MBPauseMesNumGet(0x516), 0);
                            break;
                        case 1:
                            HuWinInsertMesSet(mbGuideData->winId, MBPauseMesNumGet(0x515), 0);
                            break;
                    }
                    break;
            }
            MBPauseDlgMesSet(mbGuideData->winId, mesTbl[cur]);
        }
        HuPrcVSleep();
    }
}

// Start the process that shows the message for the entry selected in a window.
Process *MBPauseMesCreate(s16 winId, s32 *mesTbl) {
    Process *process;
    DlgKeyWork *work;

    process = omAddPrcObj(MBPauseMesMain, 0x1005, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(DlgKeyWork));
    process->user_data = work;
    work->mesTbl = mesTbl;
    work->winId = winId;
    return process;
}

// Create a window sized to a message, centered at height y, and show the message in it.
s16 MBPauseQuitMesCreate(s32 mesNo, s16 y) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinCreate(0xA0 - size[0] / 2, y, size[0], size[1], 0, 0);
    HuWinMesSet(winId, mesNo, -1, -1);
    return winId;
}

// Combine the states of all other windows with attribute 0x40. While one of them is busy the options page
// does not open the controller page.
s16 sMBPauseWinStatGet(s16 winId) {
    s16 stat;
    s16 id;

    stat = 0;
    id = HuWinData->next;
    while (HuWinData[id].next != -1) {
        if (id != winId && (HuWinData[id].attr & 0x40)) {
            stat |= (u8)HuWinData[id].stat;
        }
        id = HuWinData[id].next;
    }
    return stat;
}

// Runs the options page of the pause menu.
s32 MBPauseOptionExec(s32 padNo) {
    u8 name[8];
    u8 name2[8];
    MBSprSet *board;
    Process *process;
    void *data;
    s16 ret;
    s16 win;
    s16 choice;
    u8 wait;

    ret = PAUSE_PAGE_NONE;
    win = -1;
    process = NULL;
    board = NULL;
    wait = 0;
    if (mbPauseQuitF == 0) {
        board = MBSprSetCreate(2, 0);
        data = DataRead(0xA01C4);
        board->model[0] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(board->spriteGroup, 0, board->model[0], 0);
        SprPrioSet(board->spriteGroup, 0, 8);
        SprAttrSet(board->spriteGroup, 0, HUSPR_ATTR_XLU);
        SprPosSet(board->spriteGroup, 0, 158, 95);
        HuSprColorSet(board->spriteGroup, 0, 0, 0, 0xFF);
        data = DataRead(0xA01C5);
        board->model[1] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(board->spriteGroup, 1, board->model[1], 0);
        SprPrioSet(board->spriteGroup, 1, 7);
        SprAttrSet(board->spriteGroup, 1, HUSPR_ATTR_XLU);
        SprPosSet(board->spriteGroup, 1, 158, 95);
        win = MBPauseQuitMesCreate(MBPauseMesNumGet(0x508), 50);
        HuWinPriSet(win, 5);
        HuWinBGTPLvlSet(win, 0);
        if (_CheckFlag(FLAG_STADIUM) != 0) {
            name[0] = 1;
        } else {
            name[0] = 8;
        }
        name[1] = 0;
        HuWinInsertMesSet(win, (u32)name, 0);
        if (sMBPauseWinStatGet(win) != 0) {
            name2[0] = 1;
        } else {
            name2[0] = 8;
        }
        name2[1] = 0;
        HuWinInsertMesSet(win, (u32)name2, 1);
        HuWinMesSet(win, MBPauseMesNumGet(0x508), -1, -1);
        HuWinMesSpeedSet(win, 0);
        while (HuWinStatGet(win) != 0) {
            HuPrcVSleep();
        }
        if (mbGuideData == NULL) {
            HuPrcVSleep();
            mbGuideData = MBGuideCreate(mbGuideMotionTblTbl[GwSystem.current_board_index], 8);
            mbGuideData->obj->rot.x = sindf(mbGuideRotXTbl[GwSystem.current_board_index]);
            mbGuideData->obj->rot.z = cosdf(mbGuideRotXTbl[GwSystem.current_board_index]);
            HuVecCopyXYZ(&mbGuideData->obj->scale, 1.0f, 1.0f, 1.0f);
            sMBPauseGuideHeadSet(mbGuideData);
            MBModelTempAllocFree(mbGuideData->obj);
            Hu3DModelAttrChange(mbGuideData->obj->omObj1->model[0], HU3D_ATTR_NOPAUSE, HU3D_ATTR_NOPAUSE);
            mbGuideData->obj->flags |= 0x10;
            MBGuidePosSet(mbGuideData, 260, 8);
            sMBPauseGuideMove(mbGuideData, 105);
            HuWinStyledPriSet(mbGuideData->winId, 5);
            HuWinStyledOpen(mbGuideData->winId, 1);
        }
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            process = MBPauseMesCreate(win, mbPauseOptionMesTbl);
        } else {
            process = MBPauseMesCreate(win, mbPauseOptionMesTbl2);
        }
        HuWinPadMaskSet(win, 1 << padNo);
        if (_CheckFlag(FLAG_STADIUM) != 0) {
            HuWinChoiceDisable(win, 3);
        }
        if (name2[0] == 1) {
            HuWinChoiceDisable(win, 0);
        }
        choice = HuWinChoiceWait(win, mbGuideFlag, 0);
        if (choice >= 0) {
            mbGuideFlag = choice;
        }
        switch (choice) {
            case 0:
                ret = PAUSE_PAGE_PAD;
                break;
            case 1:
                ret = PAUSE_PAGE_EXPLAIN;
                break;
            case 2:
                ret = PAUSE_PAGE_MES_SPEED;
                break;
            case 3:
                ret = PAUSE_PAGE_SAVE_TYPE;
                break;
            case 4:
                ret = PAUSE_PAGE_QUIT;
                break;
            default:
                ret = PAUSE_PAGE_MAIN;
                break;
        }
        if (ret != PAUSE_PAGE_MAIN) {
            MBSprSetKill(board);
            board = NULL;
        }
    }
    switch (ret) {
        case PAUSE_PAGE_NONE:
        case PAUSE_PAGE_MAIN:
            if (mbGuideData != NULL) {
                HuWinStyledClose(mbGuideData->winId, 1);
                sMBPauseGuideMove(mbGuideData, 260);
                MBGuideKill(mbGuideData);
                mbGuideData = NULL;
                if (board != NULL) {
                    MBSprSetKill(board);
                }
                wait = 1;
            }
            break;
    }
    if (process != NULL) {
        omDelPrcObj(process);
    }
    if (win != -1) {
        HuWinKill(win);
    }
    if (wait) {
        HuPrcSleep(5);
    }
    return ret;
}

// Shows the title of a page of the pause menu.
void sMBPauseTitleCreate(void) {
    void *data;

    mbPauseTitleSpr = MBSprSetCreate(2, 0);
    data = DataRead(0xA01C6);
    mbPauseTitleSpr->model[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(mbPauseTitleSpr->spriteGroup, 0, mbPauseTitleSpr->model[0], 0);
    SprPrioSet(mbPauseTitleSpr->spriteGroup, 0, 8);
    SprAttrSet(mbPauseTitleSpr->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(mbPauseTitleSpr->spriteGroup, 0, 158, 100);
    HuSprColorSet(mbPauseTitleSpr->spriteGroup, 0, 0, 0, 0xFF);
    data = DataRead(0xA01C7);
    mbPauseTitleSpr->model[1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(mbPauseTitleSpr->spriteGroup, 1, mbPauseTitleSpr->model[1], 0);
    SprPrioSet(mbPauseTitleSpr->spriteGroup, 1, 7);
    SprAttrSet(mbPauseTitleSpr->spriteGroup, 1, HUSPR_ATTR_XLU);
    SprPosSet(mbPauseTitleSpr->spriteGroup, 1, 158, 100);
}

// Removes the title of the page.
void sMBPauseTitleKill(void) {
    MBSprSetKill(mbPauseTitleSpr);
}

// NO-EFFECT-REVIEW: mess is set and never used. The ROM keeps a sign-extended copy of choice for a test like this one. The
// numbers 0x50D and 0x50E are a guess, taken from the same test elsewhere in this file.
// Page of the pause menu that turns the explanations of the minigames on or off.
s32 sMBPauseExplainExec(s32 padNo) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    s16 win;
    s16 choice;
    s32 mess;

    sMBPauseTitleCreate();
    win = MBPauseQuitMesCreate(MBPauseMesNumGet(0x51E), 0x46);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0);
    HuWinMesSet(win, MBPauseMesNumGet(0x51E), -1, -1);
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        process = MBPauseMesCreate(win, mbPauseExplainMesTbl);
    } else {
        process = MBPauseMesCreate(win, mbPauseExplainMesTbl2);
    }
    HuWinPadMaskSet(win, 1 << padNo);
    choice = HuWinChoiceWait(win, system->show_minigame_explanations, 0);
    if (choice >= 0) {
        system->show_minigame_explanations = mbExplainSetting = choice;
        // never shown; the ROM still keeps a sign-extended copy of choice for this test
        mess = (choice == 0) ? 0x50D : 0x50E;
    }
    omDelPrcObj(process);
    HuWinKill(win);
    sMBPauseTitleKill();
    return PAUSE_PAGE_OPTION;
}

// Options page: when the game is saved.
s32 sMBPauseSaveTypeExec(s32 padNo) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    s16 win;
    s16 choice;

    sMBPauseTitleCreate();
    win = MBPauseQuitMesCreate(MBPauseMesNumGet(0x523), 0x46);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0);
    HuWinMesSet(win, MBPauseMesNumGet(0x523), -1, -1);
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    if (_CheckFlag(FLAG_BOARD_SAVE_EXISTS) != 0) {
        process = MBPauseMesCreate(win, mbPauseSaveTypeMesTbl);
    } else {
        process = MBPauseMesCreate(win, mbPauseSaveTypeMesTbl2);
    }
    HuWinPadMaskSet(win, 1 << padNo);
    choice = HuWinChoiceWait(win, system->save_mode[0], 0);
    if (choice >= 0) {
        system->save_mode[0] = choice;
    }
    omDelPrcObj(process);
    HuWinKill(win);
    sMBPauseTitleKill();
    return PAUSE_PAGE_OPTION;
}

// Options page: the speed of the messages.
s32 sMBPauseMesSpeedExec(s32 padNo) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    s16 win;
    s16 choice;

    sMBPauseTitleCreate();
    win = MBPauseQuitMesCreate(MBPauseMesNumGet(0x521), 0x46);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0);
    HuWinMesSet(win, MBPauseMesNumGet(0x521), -1, -1);
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    process = MBPauseMesCreate(win, mbPauseMesSpeedMesTbl);
    HuWinPadMaskSet(win, 1 << padNo);
    choice = HuWinChoiceWait(win, system->message_speed, 0);
    if (choice >= 0) {
        system->message_speed = mbMesSpeedSetting = choice;
        MBWinComWaitSpeedSet(system->message_speed);
    }
    omDelPrcObj(process);
    HuWinKill(win);
    sMBPauseTitleKill();
    return PAUSE_PAGE_OPTION;
}

// Ask whether to quit the game and remember a yes. Returns to the options page.
s32 MBPauseQuitWinExec(s32 padNo) {
    Process *process;
    s16 win;
    s16 choice;

    sMBPauseTitleCreate();
    win = MBPauseQuitMesCreate(MBPauseMesNumGet(0x527), 0x46);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0);
    HuWinMesSet(win, MBPauseMesNumGet(0x527), -1, -1);
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        process = MBPauseMesCreate(win, mbPauseQuitMesTbl);
    } else {
        process = MBPauseMesCreate(win, mbPauseQuitMesTbl2);
    }
    HuWinPadMaskSet(win, 1 << padNo);
    choice = HuWinChoiceWait(win, 0, 0);
    if (choice == 1) {
        mbPauseQuitF = 1;
    }
    omDelPrcObj(process);
    HuWinKill(win);
    sMBPauseTitleKill();
    return PAUSE_PAGE_OPTION;
}

// 1 if a human player is on this controller port.
s32 sMBPausePadHumanCheck(s16 padNo) {
    GW_PLAYER* player;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = BoardPlayerGet(i);
        if (!(player->flags & PLAYER_IS_CPU)) {
            if (player->port == padNo) {
                return 1;
            }
        }
    }
    return 0;
}

// Give a player another controller, swapping with whoever had it; 4 or more makes it a computer.
void sMBPausePadSwap(GW_PLAYER* target, s16 padNo) {
    GW_PLAYER* player;
    s32 i;
    u8 pad;

    pad = target->port;
    if (padNo < 4) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            player = BoardPlayerGet(i);
            if (player->port != padNo) {
                continue;
            }
            player->port = pad;
            target->port = padNo;
            target->flags &= ~PLAYER_IS_CPU;
            return;
        }        
    } else {
        target->flags |= PLAYER_IS_CPU;
    }
}

// Return the next connected controller in direction dir that no human player uses, or 4 (computer).
s32 sMBPausePadNextGet(GW_PLAYER *target, s16 dir) {
    s32 count;
    u32 port;

    if (MBPlayerComCheck(target->turn) != 0) {
        count = 4;
        if (dir > 0) {
            port = 0;
        } else {
            port = 3;
        }
        for (; count != 0; count--) {
            if (sMBPausePadHumanCheck(port) == 0 && HuGetPadInserted(port) != 0) {
                return port;
            }
            port += dir;
        }
        return 4;
    }

    if (dir > 0) {
        port = target->port + 1;
    } else {
        port = target->port - 1;
    }
    // Going down from controller 0 also ends the loop: port is unsigned.
    for (; port < 4; port += dir) {
        if (sMBPausePadHumanCheck(port) == 0 && HuGetPadInserted(port) != 0) {
            return port;
        }
    }
    return 4;
}

// Turn the flashing of the controller page's cursor arrows on or off.
void sMBPausePadFlashSet(s16 onF) {
    mbPausePadFlashF = onF;
}

// Place the cursor arrows on the controller page.
void sMBPausePadCursorPosSet(MBSprSet *set, s16 i) {
    SprPosSet(set->spriteGroup, 0, mbPauseCursorXTbl[i] - 44, mbPauseCursorYTbl[i] - 4);
    SprPosSet(set->spriteGroup, 1, mbPauseCursorXTbl[i] + 35, mbPauseCursorYTbl[i] + 16);
    SprPosSet(set->spriteGroup, 2, mbPauseCursorXTbl[i] - 35, mbPauseCursorYTbl[i] + 16);
}

// Process: pulse the color of the two cursor arrows while flashing is on, else hide them. The alpha 0x255
// is cut to 0x55.
void sMBPausePadFlashMain(void) {
    f32 angle;
    s32 green;
    MBSprSet* cursor;

    cursor = HuPrcCurrentGet()->user_data;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        if (mbPausePadFlashF != 0) {
            green = (s16) (sindf(angle) * 255.0f);
            if (green < 0) {
                green = -green;
            }
            angle += 6.0f;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            HuSprColorAlphaSet(cursor->spriteGroup, 1, 0xFFU, green, 0, 0x255);
            HuSprColorAlphaSet(cursor->spriteGroup, 2, 0xFFU, green, 0, 0x255);
            SprAttrReset(cursor->spriteGroup, 1, HUSPR_ATTR_DISPOFF);
            SprAttrReset(cursor->spriteGroup, 2, HUSPR_ATTR_DISPOFF);
        } else {
            angle = 0.0f;
            SprAttrSet(cursor->spriteGroup, 1, HUSPR_ATTR_DISPOFF);
            SprAttrSet(cursor->spriteGroup, 2, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Change which controller each player uses and whether it is a computer.
s32 MBPausePadCfgExec(s32 padNo) {
    u16 cursorPos;
    MBSprSet *backSpr;
    MBSprSet *charSpr;
    MBSprSet* levelSpr;
    MBSprSet* cursorSpr;
    GW_PLAYER* player;
    Process* process;
    s32 messNo;
    s16 dir;
    s32 i;
    s32 difficulty;
    void *data;

    messNo = 0;
    cursorPos = 0;
    for (i = 0; i < 4; i++) {
        if (MBPlayerComCheck(i) == 0 && gPlayers[i].port == padNo) {
            cursorPos = i;
            break;
        }
    }
    backSpr = MBSprSetCreate(8, 0);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            data = DataRead(0xA01C8);
            backSpr->model[0] = SprAnimRead(data);
            DataClose(data);
            data = DataRead(0xA01C9);
            backSpr->model[4] = SprAnimRead(data);
            DataClose(data);
        }
        SprAnimSet(backSpr->spriteGroup, i, backSpr->model[0], 0);
        SprPrioSet(backSpr->spriteGroup, i, 8);
        SprAttrSet(backSpr->spriteGroup, i, HUSPR_ATTR_XLU);
        SprPosSet(backSpr->spriteGroup, i, mbPauseCursorXTbl[i], mbPauseCursorYTbl[i]);
        HuSprColorSet(backSpr->spriteGroup, i, 0, 0, 0xFF);
        SprAnimSet(backSpr->spriteGroup, i + 4, backSpr->model[4], 0);
        SprPrioSet(backSpr->spriteGroup, i + 4, 8);
        SprAttrSet(backSpr->spriteGroup, i + 4, HUSPR_ATTR_XLU);
        SprPosSet(backSpr->spriteGroup, i + 4, mbPauseCursorXTbl[i], mbPauseCursorYTbl[i]);
    }
    charSpr = MBSprSetCreate(8, 0);
    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        data = DataRead(mbPauseCharFileTbl[player->character]);
        charSpr->model[i] = SprAnimRead(data);
        SprAnimSet(charSpr->spriteGroup, i, charSpr->model[i], 0);
        SprPrioSet(charSpr->spriteGroup, i, 7);
        SprAttrSet(charSpr->spriteGroup, i, HUSPR_ATTR_XLU);
        SprPosSet(charSpr->spriteGroup, i, mbPauseCursorXTbl[i], mbPauseCursorYTbl[i] - 0x17);
        DataClose(data);
        data = DataRead(mbPauseCharNameFileTbl[player->character]);
        charSpr->model[i + 4] = SprAnimRead(data);
        SprAnimSet(charSpr->spriteGroup, i + 4, charSpr->model[i + 4], 0);
        SprPrioSet(charSpr->spriteGroup, i + 4, 7);
        SprAttrSet(charSpr->spriteGroup, i + 4, HUSPR_ATTR_XLU);
        SprPosSet(charSpr->spriteGroup, i + 4, mbPauseCursorXTbl[i], mbPauseCursorYTbl[i] - 7);
        DataClose(data);
    }
    levelSpr = MBSprSetCreate(8, 0);
    for (i = 0; i < 8; i++) {
        data = DataRead(mbPausePadFileTbl[i]);
        levelSpr->model[i] = SprAnimRead(data);
        DataClose(data);
    }
    for (i = 0; i < 4; i++) {
        if (MBPlayerComCheck(i) != 0) {
            SprAnimSet(levelSpr->spriteGroup, i, levelSpr->model[mbPauseComLevelSprTbl[gPlayers[i].cpu_difficulty2 * 2]], 0);
            SprAnimSet(levelSpr->spriteGroup, (i + 4), levelSpr->model[mbPauseComLevelSprTbl[(gPlayers[i].cpu_difficulty2 * 2) + 1]], 0);
            SprPosSet(levelSpr->spriteGroup, i, mbPauseCursorXTbl[i], mbPauseCursorYTbl[i] + 8);
        } else {
            SprAnimSet(levelSpr->spriteGroup, i, levelSpr->model[mbPausePortSprTbl[gPlayers[i].port * 2]], 0);
            SprAnimSet(levelSpr->spriteGroup, i + 4, levelSpr->model[mbPausePortSprTbl[gPlayers[i].port * 2]], 0);
            SprPosSet(levelSpr->spriteGroup, i, mbPauseCursorXTbl[i], mbPauseCursorYTbl[i] + 0x10);
            SprAttrSet(levelSpr->spriteGroup, i + 4, HUSPR_ATTR_DISPOFF);
        }
        SprPrioSet(levelSpr->spriteGroup, i, 7);
        SprAttrSet(levelSpr->spriteGroup, i, HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
        SprPrioSet(levelSpr->spriteGroup, i + 4, 7);
        SprAttrSet(levelSpr->spriteGroup, i + 4, HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
        SprPosSet(levelSpr->spriteGroup, i + 4, mbPauseCursorXTbl[i], mbPauseCursorYTbl[i] + 0x18);
    }
    cursorSpr = MBSprSetCreate(3, 0);
    data = DataRead(0xA001B);
    cursorSpr->model[0] = SprAnimRead(data);
    SprAnimSet(cursorSpr->spriteGroup, 0, cursorSpr->model[0], 0);
    SprAttrSet(cursorSpr->spriteGroup, 0, HUSPR_ATTR_BILERP | HUSPR_ATTR_AA | HUSPR_ATTR_XLU);
    SprPrioSet(cursorSpr->spriteGroup, 0, 8);
    SprScaleSet(cursorSpr->spriteGroup, 0, 0.5f, 0.5f);
    DataClose(data);
    data = DataRead(0xA01DF);
    cursorSpr->model[1] = SprAnimRead(data);
    SprAnimSet(cursorSpr->spriteGroup, 1, cursorSpr->model[1], 0);
    SprAttrSet(cursorSpr->spriteGroup, 1, HUSPR_ATTR_BILERP | HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPrioSet(cursorSpr->spriteGroup, 1, 8);
    HuSprColorAlphaSet(cursorSpr->spriteGroup, 1, 0xFF, 0, 0, 0x80);
    DataClose(data);
    data = DataRead(0xA01DE);
    cursorSpr->model[2] = SprAnimRead(data);
    SprAnimSet(cursorSpr->spriteGroup, 2, cursorSpr->model[2], 0);
    SprAttrSet(cursorSpr->spriteGroup, 2, HUSPR_ATTR_BILERP | HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprPrioSet(cursorSpr->spriteGroup, 2, 8);
    HuSprColorAlphaSet(cursorSpr->spriteGroup, 2, 0xFF, 0, 0, 0x80);
    DataClose(data);
    sMBPausePadCursorPosSet(cursorSpr, cursorPos);
    sMBPausePadFlashSet(0);
    process = omAddPrcObj(sMBPausePadFlashMain, 0x1005U, 0, 0);
    process->user_data = cursorSpr;
    do {
        _CheckFlag(FLAG_STADIUM);
        if (messNo != 0x51B) {
            messNo = 0x51B;
            MBPauseDlgMesSet(mbGuideData->winId, messNo);
        }
        HuPrcVSleep();
        dir = -1;
        if (ContBtnDown[padNo] & U_JPAD) {
            dir = 0;
        }
        if (ContBtnDown[padNo] & D_JPAD) {
            dir = 1;
        }
        // Left and right go through the free controllers and then the levels of the computer.
        if (ContBtnDown[padNo] & L_JPAD) {
            dir = 2;
        }
        if (ContBtnDown[padNo] & R_JPAD) {
            dir = 3;
        }
        // The four players stand in a square.
        if (dir != -1) {
            cursorPos += mbPausePadCursorMoveTbl[(s16)cursorPos][dir];
            sMBPausePadCursorPosSet(cursorSpr, cursorPos);
            HuAudFXPlay(1);
            continue;
        }

        if (HuPadBtnDown[padNo] & A_BUTTON) {
            HuAudFXPlay(2);
            player = BoardPlayerGet((s16)cursorPos);
            sMBPausePadFlashSet(1);
            difficulty = player->cpu_difficulty2;
            i = -1;
            if (MBPlayerComCheck(cursorPos)) {
                i = 4;
            }
            while (1) {
                HuPrcVSleep();
                _CheckFlag(FLAG_STADIUM);
                if (messNo != 0x51C) {
                    messNo = 0x51C;
                    MBPauseDlgMesSet(mbGuideData->winId, messNo);
                }
                if (ContBtnDown[padNo] & L_JPAD) {
                    if (i != 4 || difficulty == 0) {
                        i = sMBPausePadNextGet(player, -1);
                        if (i == 4) {
                            difficulty = 2;
                        }
                    } else {
                        difficulty -= 1;
                    }
                    MBPlayerComLevelSet((s16)cursorPos, difficulty);
                    HuAudFXPlay(1);
                } else if (ContBtnDown[padNo] & R_JPAD) {
                    if (i != 4 || difficulty == 2) {
                        i = sMBPausePadNextGet(player, 1);
                        if (i == 4) {
                            difficulty = 0;
                        }
                    } else {
                        difficulty += 1;
                    }
                    MBPlayerComLevelSet((s16)cursorPos, difficulty);
                    HuAudFXPlay(1);
                }
                if (i >= 0) {
                    sMBPausePadSwap(player, i);
                    if (MBPlayerComCheck(cursorPos) != 0) {
                        SprAnimSet(levelSpr->spriteGroup, cursorPos, levelSpr->model[mbPauseComLevelSprTbl[gPlayers[(s16)cursorPos].cpu_difficulty2 * 2]], 0);
                        SprAnimSet(levelSpr->spriteGroup, cursorPos + 4, levelSpr->model[mbPauseComLevelSprTbl[(gPlayers[(s16)cursorPos].cpu_difficulty2) * 2 + 1]], 0);
                        SprPosSet(levelSpr->spriteGroup, cursorPos, mbPauseCursorXTbl[(s16)cursorPos], mbPauseCursorYTbl[(s16)cursorPos] + 8);
                        SprAttrReset(levelSpr->spriteGroup, cursorPos + 4, HUSPR_ATTR_DISPOFF);
                    } else {
                        SprAnimSet(levelSpr->spriteGroup, cursorPos, levelSpr->model[mbPausePortSprTbl[gPlayers[(s16)cursorPos].port * 2]], 0);
                        SprPosSet(levelSpr->spriteGroup, cursorPos, mbPauseCursorXTbl[(s16)cursorPos], mbPauseCursorYTbl[(s16)cursorPos] + 0x10);
                        SprAttrSet(levelSpr->spriteGroup, cursorPos + 4, HUSPR_ATTR_DISPOFF);
                    }
                }
                if (ContBtnDown[padNo] & A_BUTTON) {
                    HuAudFXPlay(2);
                    MBPlayerComLevelSet((s16)cursorPos, difficulty);
                    break;
                }
                if (ContBtnDown[padNo] & B_BUTTON) {
                    HuAudFXPlay(4);
                    break;
                }
            }
            sMBPausePadFlashSet(0);
            HuPrcVSleep();
        }
    } while (!(HuPadBtnDown[padNo] & B_BUTTON));
    HuAudFXPlay(4);
    omDelPrcObj(process);
    MBSprSetKill(cursorSpr);
    MBSprSetKill(levelSpr);
    MBSprSetKill(charSpr);
    MBSprSetKill(backSpr);
    return PAUSE_PAGE_OPTION;
}

// Run one page of the pause menu and return the next one.
s16 MBPauseModeExec(s16 type, s32 padNo) {
    switch (type) {
        case PAUSE_PAGE_MAIN:
            return MBPauseMainScrExec(padNo);
        case PAUSE_PAGE_PAD:
            return MBPausePadCfgExec(padNo);
        case PAUSE_PAGE_OPTION:
            return MBPauseOptionExec(padNo);
        case PAUSE_PAGE_EXPLAIN:
            return sMBPauseExplainExec(padNo);
        case PAUSE_PAGE_SAVE_TYPE:
            return sMBPauseSaveTypeExec(padNo);
        case PAUSE_PAGE_MES_SPEED:
            return sMBPauseMesSpeedExec(padNo);
        case PAUSE_PAGE_QUIT:
            return MBPauseQuitWinExec(padNo);
        default:
            return PAUSE_PAGE_NONE;
    }
}

// Process: dims the screen and runs the pages of the pause menu until it is closed.
void sMBPauseMain(void) {
    MBSprSet* back;
    s16 pageNo;
    s16 statusF;
    s32 padNo;
    void* data;

    padNo = (s32)HuPrcCurrentGet()->user_data;
    pageNo = PAUSE_PAGE_MAIN;
    statusF = MBStatusHideCheck();
    
    if (statusF != 0) {
        MBStatusHideAll();
    }
    
    HuPrcVSleep();
    HmfPauseF = 1;
    back = MBSprSetCreate(1, 0);
    data = DataRead(0xA00D6);
    back->model[0] = SprAnimRead(data);
    SprAnimSet(back->spriteGroup, 0, back->model[0], 0U);
    SprPrioSet(back->spriteGroup, 0, 9U);
    SprAttrSet(back->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(back->spriteGroup, 0, 0xA0, 0x78);
    SprScaleSet(back->spriteGroup, 0, 40.0f, 30.0f);
    HuSprColorAlphaSet(back->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    
    do {
        HuPrcVSleep();
        pageNo = MBPauseModeExec(pageNo, padNo);
    } while (pageNo != PAUSE_PAGE_NONE);
    
    if (mbPauseQuitF == 0) {
        HmfPauseF = 0;
    }
    
    MBSprSetKill(back);
    
    if (statusF != 0) {
        MBStatusShowAll();
    }
    
    omDelPrcObj(NULL);
}

// Open the pause menu.
void MBPauseCreate(s32 padNo) {
    Process *current;
    Process *process;
    s32 i;

    HuWinPauseF = 1;
    omAllPause();
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            ResetVibrator(i);
        }
    }
    HuAudSeqVolSet(96);
    if (mbSubMusId != -1) {
        HuSndMusVolSet(mbSubMusId, 96);
    }
    Hu3DModelLayerSet(HuSprReplayHookModelId, 2);
    Hu3DModelCameraSet(HuSprReplayHookModelId, 1);
    mbGuideData = NULL;
    mbGuideFlag = 0;
    mbPauseQuitF = 0;
    if (GwSystem.current_board_index == 5) {
        mbPauseMesMode = 1;
    } else {
        mbPauseMesMode = 0;
    }
    current = HuPrcCurrentGet();
    process = omAddPrcObj(sMBPauseMain, 0xEFFF, 0, 0);
    process->user_data = (void *)padNo;
    omPrcSetStatBit(process, OM_STAT_NO_ALL_PAUSE);
    HuPrcChildLink(current, process);
    HuPrcChildWatch();
    Hu3DModelLayerSet(HuSprReplayHookModelId, 6);
    HuAudSeqVolSet(127);
    if (mbSubMusId != -1) {
        HuSndMusVolSet(mbSubMusId, 127);
    }
    if (mbPauseQuitF != 0) {
        omKeepSoundF = 0;
        HuAudSeqFadeOut(0x5A);
        if (mbSubMusId != -1) {
            HuSndMusFadeOut(mbSubMusId, 0x5A);
            mbSubMusId = -1;
            HuAudSeqStop();
        }
        InitFadeOut(WIPE_FADE, 0x10);
        HuPrcSleep(0x11);
        MBExit();
        MBOvlBoardEnd();
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
    omAllResume();
    HuWinPauseF = 0;
}

// Index of the player whose turn it is. Mario Party 3: MBPlayerTurnGet
s16 GetCurrentPlayerIndex(void) {
    return GwSystem.current_player_index;
}

// Player data by index; a negative index means the current player. Mario Party 3: MBPlayerGet
GW_PLAYER *BoardPlayerGet(s32 player) {
    if (player < 0) {
        player = GetCurrentPlayerIndex();
    }
    return &gPlayers[player];
}

// Return TRUE if it is this player's turn.
s32 MBPlayerCurrentCheck(s16 player) {
    return player == GwSystem.current_player_index;
}

// Nonzero if the player is computer controlled.
s32 MBPlayerComCheck(s16 player) {
    return BoardPlayerGet(player)->flags & PLAYER_IS_CPU;
}

// Change coins, kept within 0..999, and record the most ever held.
void MBPlayerCoinAdd(s32 playerNo, s32 amount) {
    GW_PLAYER *player;

    player = BoardPlayerGet(playerNo);
    player->coins = player->coins + amount;
    if (player->coins > 999) {
        player->coins = 999;
    }
    if (player->coins < 0) {
        player->coins = 0;
    }
    if (player->coins_max <= player->coins) {
        player->coins_max = player->coins;
    }
}

// TRUE if the player has at least this many coins. The name is wrong: it has nothing to do with spaces. Mario Party 3: MBPlayerCoinCheck
s32 BoardSpaceGet(s32 playerNo, s32 coins) {
    return (BoardPlayerGet(playerNo)->coins < coins) ^ 1;
}

// Set the motion of the current player's model; the Koopa suit follows for motions 0 to 6.
void MBPlayerMotionSet(s32 playerNo, s16 motionNo, u16 attr) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    if (player == BoardPlayerGet(CUR_PLAYER)) {
        MBMotionSet(player->player_obj, motionNo, attr);
        if (player->turn_status != 0 && motionNo < 7) {
            MBKSuitMotionSet(motionNo, attr);
        }
    }
}

// Blends a player's model into another motion.
void MBPlayerMotionShiftSet(s32 playerNo, s16 motionNo, s16 start, s16 blendTime, u16 attr) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    if (player == BoardPlayerGet(CUR_PLAYER)) {
        MBMotionShiftSet(player->player_obj, motionNo, start, blendTime, attr);
        if (player->turn_status != 0 && motionNo < 7) {
            MBKSuitMotionShiftSet(motionNo, start, blendTime, attr);
        }
    }
}

// Set a computer player's difficulty. The pause menu's controller page calls it.
void MBPlayerComLevelSet(s32 playerNo, u8 difficulty) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    player->cpu_difficulty2 = difficulty;
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        player->cpu_difficulty = mbPlayerComLevelTbl[difficulty];
    } else {
        player->cpu_difficulty = mbPlayerComLevelTbl2[difficulty];
    }
}

// Works out the strength of a computer player again from the chosen level.
void MBPlayerComLevelReset(s32 playerNo) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    if (_CheckFlag(FLAG_STADIUM) == 0) {
        player->cpu_difficulty = mbPlayerComLevelTbl[player->cpu_difficulty2];
    } else {
        player->cpu_difficulty = mbPlayerComLevelTbl2[player->cpu_difficulty2];
    }
}

// Hold the player model at normal size, except while an event changes the size itself (PLAYER_UNK_04).
void sMBPlayerScaleProc(void) {
    GW_PLAYER *player = HuPrcCurrentGet()->user_data;

    while (1) {
        HuPrcVSleep();
        if (player->flags & PLAYER_UNK_04) {
            continue;
        }
        HuVecCopyXYZ(&player->player_obj->scale, 1.0f, 1.0f, 1.0f);
    }
}

// Make a player's board model and its helper process.
void MBPlayerModelCreate(s16 playerNo, s32 *motions, s32 type) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);
    u8 chr;

    player->turn = playerNo;
    chr = player->character;
    if (chr < 6) {
        switch (type) {
            case 0:
                player->player_obj = MBModelCreate(mbPlayerModelTbl[GwSystem.current_board_index][chr], motions);
                break;
            case 1:
                player->player_obj = MBModelCreate(mbPlayerModelTbl2[GwSystem.current_board_index][chr], motions);
                break;
            case 2:
                player->player_obj = MBModelCreate(mbPlayerModelTbl3[GwSystem.current_board_index][chr], motions);
                break;
        }
    } else {
        player->player_obj = MBModelCreate(chr, motions);
    }
    player->scale_proc = omAddPrcObj(sMBPlayerScaleProc, 0x5000, 0, 0);
    ((Process *)player->scale_proc)->user_data = player;
}

// Create a player's model with motions.
void MBPlayerModelMotCreate(s16 playerNo, s32 *motionList) {
    MBPlayerModelCreate((s32)playerNo, motionList, 0);
}

// Make the model with the character's usual motion list.
void MBPlayerModelDefaultCreate(s16 playerNo) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    MBPlayerModelCreate(playerNo, mbPlayerMotionTbl[player->character], 0);
}

// Create a player's model without motions.
void MBPlayerModelNoMotCreate(s16 playerNo) {
    BoardPlayerGet((s32)playerNo);
    MBPlayerModelCreate(playerNo, NULL, 0);
}

// Number of the model of a player's character on this board.
s32 MBPlayerModelIdGet(s16 player) {
    return mbPlayerModelTbl3[GwSystem.current_board_index][BoardPlayerGet(player)->character];
}

// Change a player's model.
void MBPlayerModelChange(s16 player, u8 type) {
    MBModelChange(BoardPlayerGet(player)->player_obj, type);
}

// Remove a player's board model and its helper process.
void MBPlayerModelKill(s16 playerIndex) {
    GW_PLAYER* player;

    player = BoardPlayerGet(playerIndex);
    if (player->player_obj != NULL) {
        if (player->scale_proc != NULL) {
            omDelPrcObj(player->scale_proc);
        }
        MBModelKill(player->player_obj);
        player->player_obj = NULL;
    }
}

// Clears the model pointer of every player.
void MBPlayerModelInit(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        BoardPlayerGet(i)->player_obj = NULL;
    }
}

// Empty.
void MBPlayerModelClose(void) {
}

// Empty.
void MBGuideStub(void) {
}
