/*
 * Coins won in a minigame and the information about the minigame on the pause screen.
 *
 * Mario Party 3: src/pause.c.
 */
#include "common.h"
#include "game/window.h"
#include "game/audio.h"
#include "game/pause.h"
#include "game/mgno.h"

// Messages of a minigame: how to play it, and the text for the other team (-1: none).
typedef struct MinigameRuleMess {
    /* 0x00 */ s16 mess;
    /* 0x02 */ s16 teamMess;
} MinigameRuleMess; // Size 0x4

extern Process *pauseInfoProc;
extern s16 pauseInfoPicSprGrp;
extern s16 pauseInfoPicSprRes;

extern MinigameRuleMess pauseInfoRuleTbl[]; // messages with the rules of each minigame
extern s16 pauseInfoIconSpr1; // in Battle Mode the wins of each player are here
extern s16 pauseInfoIconSpr2;

void PauseInfoProc(void);
s32 PauseInfoWindowCreate(s16 x, s16 y);

// Clears the minigame coins of every player.
void MGCoinsReset(void) {
    GW_PLAYER *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = &gPlayers[i];
        player->coins_mg = 0;
        player->coins_mg_bonus = 0;
    }
}

// Starts the process that shows the minigame's information on the pause screen.
void PauseInfoCreate(void) {
    pauseInfoProc = omAddPrcObj(PauseInfoProc, 0x3FFF, 0x800, 0);
    omPrcSetStatBit(pauseInfoProc, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Draws the header image, the text windows of the sides and a button hint for the minigame pause.
void PauseInfoProc(void) {
    void *data;
    s16 minigame;
    s16 win1;
    s16 win2;
    s16 count1;
    s16 count2;
    s16 y;
    s16 i;

    HuPrcSleep(2);
    HuWinPauseF = 1;
    minigame = GwSystem.chosenMinigameIndex - 1;
    y = pauseInfoRuleTbl[minigame].teamMess == -1 ? 110 : 70;
    win1 = PauseInfoWindowCreate(60, y);
    pauseInfoIconSpr1 = HuWinSprIdGet(win1, HuWinData[win1].imageSlot);
    if (pauseInfoRuleTbl[minigame].teamMess != -1) {
        win2 = PauseInfoWindowCreate(60, y + 70);
        pauseInfoIconSpr2 = HuWinSprIdGet(win2, HuWinData[win2].imageSlot);
        if (minigame == MG_SKY_PILOTS || minigame == MG_TORPEDO_TARGETS) {
            count1 = 0;
            count2 = 0;
            for (i = 0; i < 4; i++) {
                switch (gPlayers[i].group) {
                    case 0:
                    case 2:
                        HuWinInsertMesSet(win1, gPlayers[i].character + 0x1BA, count1++);
                        break;
                    default:
                        HuWinInsertMesSet(win2, gPlayers[i].character + 0x1BA, count2++);
                        break;
                }
            }
        } else {
            count1 = 0;
            count2 = 0;
            for (i = 0; i < 4; i++) {
                if (gPlayers[i].group == 0) {
                    HuWinInsertMesSet(win1, gPlayers[i].character + 0x1BA, count1++);
                } else {
                    HuWinInsertMesSet(win2, gPlayers[i].character + 0x1BA, count2++);
                }
            }
        }
        HuWinMesSet(win2, pauseInfoRuleTbl[minigame].teamMess, -1, -1);
    } else {
        pauseInfoIconSpr2 = -1;
        win2 = -1;
    }
    HuWinMesSet(win1, pauseInfoRuleTbl[minigame].mess, -1, -1);
    data = DataRead(0xB00D8);
    pauseInfoPicSprRes = SprAnimRead(data);
    pauseInfoPicSprGrp = SprCreate(1, 5);
    DataClose(data);
    SprAnimSet(pauseInfoPicSprGrp, 0, pauseInfoPicSprRes, 0);
    SprAttrSet(pauseInfoPicSprGrp, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
    SprPosSet(pauseInfoPicSprGrp, 0, 0xA0, y - 20);
    SprPrioSet(pauseInfoPicSprGrp, 0, 1);
    HuWinDispOff(win1);
    SprAttrSet(HuWinData[win1].sprGrp, HuWinData[win1].imageSlot, HUSPR_ATTR_DISPOFF);
    SprAttrSet(pauseInfoPicSprGrp, 0, HUSPR_ATTR_DISPOFF);
    if (win2 != -1) {
        HuWinDispOff(win2);
        SprAttrSet(HuWinData[win2].sprGrp, HuWinData[win2].imageSlot, HUSPR_ATTR_DISPOFF);
    }
    HuPrcVSleep();
    HuAudFXPlay(6);
    HuWinDispOn(win1);
    SprAttrReset(HuWinData[win1].sprGrp, HuWinData[win1].imageSlot, HUSPR_ATTR_DISPOFF);
    SprAttrReset(pauseInfoPicSprGrp, 0, HUSPR_ATTR_DISPOFF);
    if (win2 != -1) {
        HuWinDispOn(win2);
        SprAttrReset(HuWinData[win2].sprGrp, HuWinData[win2].imageSlot, HUSPR_ATTR_DISPOFF);
    }
    pauseInfoDispF = 1;
    while (omPauseChk() != 0) {
        HuPrcVSleep();
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Removes the windows, sprite and process made by PauseInfoProc.
void PauseInfoKill(void) {
    SprKill(pauseInfoPicSprGrp);
    SprAnimKill(pauseInfoPicSprRes);
    omDelPrcObj(pauseInfoProc);
}

// Creates one of the pause screen's text windows and returns its id.
s32 PauseInfoWindowCreate(s16 x, s16 y) {
    s16 win = HuWinCreate(x, y, 200, 60, 0, WIN_CREATE_NO_BG);
    TextWindow *window;
    s16 sprite;

    HuWinPriSet(win, 0);
    window = &HuWinData[win];
    window->spaceX = 0;
    window->spaceY = 1;
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0);
    sprite = HuWinSprAdd(win, 0xB00D7, 0, 0, 0);
    window->imageSlot = sprite;
    SprPrioSet(window->sprGrp, sprite, 1);
    SprScaleSet(window->sprGrp, sprite, 3.325f, 3.75f);
    SprAttrSet(window->sprGrp, sprite, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
    HuSprAlphaSet(window->sprGrp, sprite, 0xC0);
    HuSprColorSet(window->sprGrp, sprite, 0x10, 0x10, 0x40);
    return win;
}
