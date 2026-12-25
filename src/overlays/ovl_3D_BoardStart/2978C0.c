/*
 * The overlay between a board and the scenes it calls. It is started when a board begins; after that every
 * overlay of the board (the board itself, minigames, duels, the last five turns) returns to it, and it
 * calls the next one.
 *
 * The third start function is a test screen with the numbers of the game so far. No call of it was found.
 */
#include "common.h"
#include "game/board.h"
#include "game/ovlno.h"
#include "game/save.h"
#include "game/sysflag.h"

// Prepares a board, or a saved one, and goes on to calling its first overlay.
void boardStart_BoardInit(void) {
    if (_CheckFlag(FLAG_BOARD_SAVED) != 0) {
        _SetFlag(FLAG_BOARD_LOADED);
    } else {
        _ClearFlag(FLAG_BOARD_LOADED);
    }
    omInitObjMan(0xA, 0);
    MBOvlCallInit();
    omOvlGotoEx(OVL_BOARD_START, 1, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
    omOvlHisChg(0, OVL_BOARD_START, 1, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Calls the next overlay of the board.
void boardStart_NextOvlCall(void) {
    omInitObjMan(0xA, 0);
    MBOvlCallExec();
}

// The test screen: shows a character with a help text and the turn, players, stars and minigames until
// START is pressed.
void boardStart_TestMain(void) {
    MBHelpWin *guide;

    HuWinInit();
    InitFadeIn(0xFF, 8);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    guide = MBHelpWinCreate(5, 0xBC, 0);

    do {
        HuPrcVSleep();
        MBDebugTurnPrint(3, 3);
        MBDebugPlayerStatPrint(3, 5);
        MBDebugTotalStarPrint(3, 0xB);
        MBDebugMgCountPrint(3, 0xD);
        MBDebugYobidasiPrint(0xD, 0xB);
        MBDebugStarPrint(0xD, 0xE);
    } while (!(HuPadBtnDown[0] & START_BUTTON));

    MBHelpWinKill(guide);
    InitFadeOut(0xFF, 8);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    HuWinAllKill();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Sets the test screen up.
void boardStart_TestInit(void) {
    omInitObjMan(0xA, 0xA);
    omSysObjInit();
    omAddPrcObj(boardStart_TestMain, 0x1005, 0, 0);
}
