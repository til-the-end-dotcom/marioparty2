/*
 * Messages shown in minigames: START, FINISH, the winner's name, the timer and others (GMes). Each
 * type has a function that animates it once per frame.
 *
 * Mario Party 3: src/gamemes.c.
 */
#include "common.h"
#include "gcc/string.h"
#include "stdarg.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/board.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/mgno.h"

extern s8 gMesTimerId;
extern u8 gMesCloseF;
extern u8 gMesSprKeepF;
extern s16 gMesWaitTimer;
extern s8 gMesStartSeNoTbl[]; // index into gMesStartSeTbl for each minigame, -1 for the normal sound
extern s16 gMesStartSeTbl[];
extern char *gMesCharNameTbl[];

extern s8 D_800FC988_FD588;
extern s16 gMesCharAnmTbl[]; // the large letters, digits and signs
extern s16 gMesCharSprTbl[]; // the small ones: capitals, small letters, digits, signs, accented letters
extern u8 gMesCharTbl[]; // characters that have a sprite, in the order of the sprites

u32 GMesCharSprGet(u8 *, u8);
s32 GMesMgIndexGet(void);
s32 GMesPictureExec(GAMEMES *gMes, s32, s32);
s32 GMesStartAExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesStartBExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesStartCExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesFinishAExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesFinishBExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesFinish13Exec(GAMEMES *gMes, Gfx **gfx);
s32 GMesLoserExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesTextZoomExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesTextExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesTimerExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesMgGreatExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesMgBravoExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesMgStrikeExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesRecordExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesTimeUpExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesGoalExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesGameOverExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesReadyGoExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesDrawExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesWinnerExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesWinners2Exec(GAMEMES *gMes, Gfx **gfx);
s32 GMesWinners3Exec(GAMEMES *gMes, Gfx **gfx);
s32 GMesWinners4Exec(GAMEMES *gMes, Gfx **gfx);
s32 GMesGotItemExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesGotItemBExec(GAMEMES *gMes, Gfx **gfx);
void GMesPictureCreate(GAMEMES *gMes, s32 dataNum);
s16 GMesSprLoad(s16);
s32 sGMesWordExec(GAMEMES *gMes, char *str, s16 seId);

// Return the current minigame number.
s32 GMesMgIndexGet(void) {
    s32 index = 0;

    switch (omovl) {
        case OVL_BOWSER_DUEL:
            index++;
        case OVL_MYSTERY_DUEL:
            index++;
        case OVL_SPACE_DUEL:
            index++;
        case OVL_HORROR_DUEL:
            index++;
        case OVL_PIRATE_DUEL:
            index++;
        case OVL_DESERT_DUEL:
            return index + MG_DESERT_DUEL + 1;
        default:
            return GwSystem.chosenMinigameIndex;
    }
}

// Clear the message slots and mark every cached letter sprite as not loaded.
void GMesInit(void) {
    s16 i;

    D_800FC988_FD588 = 0;
    for (i = 0; i < GMES_MAX; i++) {
        gMesData[i].mesNo = 0;
    }
    for (i = 0; i < 5; i++) {
        gMesCharSprTbl[i] = gMesCharAnmTbl[i] = HUSPR_NONE;
    }
    gMesCloseF = 0;
    gMesTimerId = -1;
    gMesSprKeepF = 0;
}

// Run every active message for one frame. When the last one ends, the letter sprites are freed.
void GMesExec(Gfx **gfx) {
    s16 result = FALSE;
    s16 i;
    s16 j;

    if (HmfPauseF != 0 && !gMesCloseF) {
        return;
    }
    for (i = 0; i < GMES_MAX; i++) {
        if (gMesData[i].stat != GMES_STAT_NONE) {
            GAMEMES *gMes = &gMesData[i];

            switch (gMes->mesNo) {
                case GMES_MES_START_A:
                    result = GMesStartAExec(gMes, gfx);
                    break;
                case GMES_MES_START_B:
                    result = GMesStartBExec(gMes, gfx);
                    break;
                case GMES_MES_START_C:
                    result = GMesStartCExec(gMes, gfx);
                    break;
                case GMES_MES_FINISH_A:
                    result = GMesFinishAExec(gMes, gfx);
                    break;
                case GMES_MES_FINISH_B:
                    result = GMesFinishBExec(gMes, gfx);
                    break;
                case GMES_MES_FINISH_C:
                    result = GMesFinish13Exec(gMes, gfx);
                    break;
                case GMES_MES_LOSER:
                    result = GMesLoserExec(gMes, gfx);
                    break;
                case GMES_MES_TEXT_ZOOM:
                    result = GMesTextZoomExec(gMes, gfx);
                    break;
                case GMES_MES_TEXT:
                    result = GMesTextExec(gMes, gfx);
                    break;
                case GMES_MES_TIMER:
                    result = GMesTimerExec(gMes, gfx);
                    break;
                case GMES_MES_GREAT:
                    result = GMesMgGreatExec(gMes, gfx);
                    break;
                case GMES_MES_BRAVO:
                    result = GMesMgBravoExec(gMes, gfx);
                    break;
                case GMES_MES_STRIKE:
                    result = GMesMgStrikeExec(gMes, gfx);
                    break;
                case GMES_MES_RECORD:
                    result = GMesRecordExec(gMes, gfx);
                    break;
                case GMES_MES_TIME_UP:
                    result = GMesTimeUpExec(gMes, gfx);
                    break;
                case GMES_MES_GOAL:
                    result = GMesGoalExec(gMes, gfx);
                    break;
                case GMES_MES_GAME_OVER:
                    result = GMesGameOverExec(gMes, gfx);
                    break;
                case GMES_MES_READY_GO:
                    result = GMesReadyGoExec(gMes, gfx);
                    break;
                case GMES_MES_DRAW:
                    result = GMesDrawExec(gMes, gfx);
                    break;
                case GMES_MES_WINNER:
                    result = GMesWinnerExec(gMes, gfx);
                    break;
                case GMES_MES_WINNERS_2:
                    result = GMesWinners2Exec(gMes, gfx);
                    break;
                case GMES_MES_WINNERS_3:
                    result = GMesWinners3Exec(gMes, gfx);
                    break;
                case GMES_MES_WINNERS_4:
                    result = GMesWinners4Exec(gMes, gfx);
                    break;
                case GMES_MES_GOT_ITEM_A:
                    result = GMesGotItemExec(gMes, gfx);
                    break;
                case GMES_MES_GOT_ITEM_B:
                    result = GMesGotItemBExec(gMes, gfx);
                    break;
            }
            gMes->time++;
            // Never runs over: the time stays between 0x2000 and 0x4000.
            if (gMes->time >= 0x4000) {
                gMes->time = 0x2000;
            }
            if (result == FALSE) {
                gMes->stat = GMES_STAT_NONE;
                // The last message is gone: free the letters.
                if (gMesSprKeepF == 0) {
                    for (j = 0; j < GMES_MAX; j++) {
                        if (gMesData[j].stat != GMES_STAT_NONE && gMesData[j].mesNo != GMES_MES_TIMER) {
                            break;
                        }
                    }
                    if (j == GMES_MAX) {
                        GMesGlyphKill();
                    }
                }
            }
        }
    }
}

// Start a message of type mesNo; the extra arguments depend on the type. Returns the slot, or GMES_ID_NONE.
s16 GMesCreate(s16 mesNo, ...) {
    GAMEMES *gMes;
    va_list args;
    s32 chr;
    s16 mesId;
    s16 i;

    va_start(args, mesNo);
    for (mesId = 0; mesId < GMES_MAX; mesId++) {
        if (gMesData[mesId].stat == GMES_STAT_NONE) {
            break;
        }
    }
    if (mesId == GMES_MAX) {
        return GMES_ID_NONE;
    }
    gMes = &gMesData[mesId];
    gMes->stat = GMES_STAT_EXIST;
    gMes->mesNo = mesNo;
    gMes->time = 0;
    gMes->x = 160.0f;
    gMes->y = 120.0f;
    gMes->scaleY = 1.0f;
    gMes->scaleX = 1.0f;
    gMes->rot = 0;
    gMes->alpha = 0xFF;
    gMes->maxTime = 0x3C;
    gMes->angleSpeed = 0;
    gMes->alphaAngle = 0;
    gMes->angle = 0;
    gMes->step = 0;
    gMes->scaleBase = gMes->velY = 0.0f;
    for (i = 0; i < GMES_STRMAX; i++) {
        gMes->strSprId[i] = gMes->strGId[i] = HUSPR_NONE;
    }
    switch (mesNo) {
        case GMES_MES_START_A:
        case GMES_MES_START_B:
        case GMES_MES_START_C:
        case GMES_MES_FINISH_A:
        case GMES_MES_FINISH_B:
        case GMES_MES_FINISH_C:
        case GMES_MES_GAME_OVER:
        case GMES_MES_TIME_UP:
        case GMES_MES_GOAL:
        case GMES_MES_GOT_ITEM_A:
        case GMES_MES_GOT_ITEM_B:
            gMes->maxTime = 0x2D;
            break;
        case GMES_MES_RECORD:
            gMes->x = 160.0f;
            gMes->y = 200.0f;
            break;
        case GMES_MES_WINNER:
        case GMES_MES_LOSER:
            gMes->angleSpeed = chr = va_arg(args, s32);
            break;
        case GMES_MES_TEXT_ZOOM:
        case GMES_MES_TEXT:
            gMes->str = va_arg(args, void *);
            gMes->x = va_arg(args, s32);
            gMes->y = va_arg(args, s32);
            gMes->scaleX = va_arg(args, f64);
            gMes->scaleY = va_arg(args, f64);
            gMes->color = va_arg(args, s32);
            break;
        case GMES_MES_TIMER:
            gMesTimerId = mesId;
            gMes->step = va_arg(args, s32);
            gMes->x = va_arg(args, s32);
            gMes->y = va_arg(args, s32);
            gMes->x = 160.0f;
            gMes->y = 28.0f;
            break;
        case GMES_MES_WINNERS_2:
            gMes->alphaAngle = chr = va_arg(args, s32);
            gMes->angleSpeed = chr = va_arg(args, s32);
            break;
        case GMES_MES_WINNERS_3:
            gMes->angle = chr = va_arg(args, s32);
            gMes->alphaAngle = chr = va_arg(args, s32);
            gMes->angleSpeed = chr = va_arg(args, s32);
            break;
        case GMES_MES_WINNERS_4:
            gMes->step = chr = va_arg(args, s32);
            gMes->angle = chr = va_arg(args, s32);
            gMes->alphaAngle = chr = va_arg(args, s32);
            gMes->angleSpeed = chr = va_arg(args, s32);
            break;
    }
    gMesWaitTimer = 0x5A;
    va_end(args);
    return mesId;
}

// OR of the states of all messages except the timer.
s32 GMesStatGet(void) {
    s16 stat;
    s16 i;

    for (i = 0, stat = GMES_STAT_NONE; i < GMES_MAX; i++) {
        if (gMesData[i].mesNo != GMES_MES_TIMER) {
            stat |= gMesData[i].stat;
        }
    }
    return stat;
}

// State of one message.
u8 GMesStatGetId(s16 mesId) {
    return gMesData[mesId].stat;
}

// Set how long a message stays; -1 means as long as possible.
void GMesDurationSet(s16 mesId, s16 frames) {
    if (frames == -1) {
        frames = 0x7FFF;
    }
    gMesData[mesId].maxTime = frames;
}

// Set a message's position.
void GMesPosSet(s16 mesId, f32 x, f32 y) {
    gMesData[mesId].x = x;
    gMesData[mesId].y = y;
}

// Ask a message to end.
void GMesKill(s16 mesId) {
    if (gMesData[mesId].stat != GMES_STAT_NONE) {
        gMesData[mesId].stat = GMES_STAT_KILL;
    }
}

// End every message now.
void GMesClose(void) {
    gMesTimerId = -1;
    gMesCloseF = TRUE;
    GMesExec(&gMainGfxPos);
    gMesCloseF = FALSE;
    GMesGlyphKill();
    gMesSprKeepF = 0;
}

// Returns 1 while the game should still wait: it is paused, practice mode is being quit, a message is running, or the short delay after it has not passed.
s32 GMesBusyCheck(void) {
    s32 stat;

    if (HmfPauseF != 0) {
        return 1;
    }
    if (omSysExitReq != 0) {
        return 1;
    }
    stat = GMesStatGet();
    if (stat == GMES_STAT_NONE || (stat & GMES_STAT_DONE)) {
        if (_CheckFlag(FLAG_COASTER) != 0) {
            return 0;
        }
        if (--gMesWaitTimer < 0) {
            return 0;
        }
    }
    return 1;
}

// Set the delay, in frames, used by GMesBusyCheck.
void GMesDelaySet(s16 frames) {
    gMesWaitTimer = frames;
}

// Free the cached letter sprites, keeping the digits while a timer is shown.
void GMesGlyphKill(void) {
    s16 i;

    for (i = 0; i < 5; i++) {
        if (i != 2 || gMesTimerId == -1) {
            if (gMesCharSprTbl[i] != HUSPR_NONE) {
                SprAnimKill(gMesCharSprTbl[i]);
            }
            if (gMesCharAnmTbl[i] != HUSPR_NONE) {
                SprAnimKill(gMesCharAnmTbl[i]);
            }
            gMesCharSprTbl[i] = gMesCharAnmTbl[i] = HUSPR_NONE;
        }
    }
}

// Free the sprite groups of one message.
void GMesSprKill(GAMEMES *gMes) {
    s16 i;

    for (i = 0; i < GMES_STRMAX; i++) {
        if (gMes->strGId[i] != HUSPR_NONE) {
            SprKill(gMes->strGId[i]);
        }
        if (gMes->strSprId[i] != HUSPR_NONE) {
            SprAnimKill(gMes->strSprId[i]);
        }
    }
}

// "START": the letters open vertically, hold, then close.
s32 GMesStartAExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n = 5;

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 4;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, "START", 1, -1, -1);
            SprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, 1.0f, 0.0f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0);
            }
            gMes->step = 1;
            break;
        case 1:
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, 1.0f, gMes->time * 0.05f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->time * 12);
            }
            if (gMes->time >= 20) {
                gMes->step = 2;
                for (i = 0; i < n; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            }
            break;
        case 2:
            if (gMes->time >= 30) {
                gMes->step = 3;
                gMes->angle = 0;
            }
            break;
        case 3:
            gMes->stat = GMES_STAT_DONE;
            gMes->angle += 6;
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, 1.0f, cosdf(gMes->angle));
            }
            if (gMes->time >= gMes->maxTime) {
                for (i = 0; i < n; i++) {
                    SprAttrSet(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
                }
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            ret = 0;
            break;
    }
    if (gMes->time == 10) {
        HuAudFXPlay(0xCE);
    }
    if (gMes->time == 38 && gMesStartSeNoTbl[GMesMgIndexGet()] != -1) {
        HuAudFXPlay(gMesStartSeTbl[gMesStartSeNoTbl[GMesMgIndexGet()]]);
    }
    return ret;
}

// Another "START" animation.
s32 GMesStartBExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    char *str = "START";

    n = strlen(str);
    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 3;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, str, 1, -1, -1);
            gMes->scaleY = gMes->scaleX = 0.3f;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->alpha = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->step = 1;
            gMes->angle = 0;
            gMes->alphaAngle = 0;
            gMes->angleSpeed = 9;
            gMes->scaleBase = 0.0f;
            break;
        case 1:
            gMes->scaleX = gMes->scaleBase + 0.3f;
            gMes->scaleY = gMes->scaleBase + 0.3f;
            gMes->y = 120.0f - sindf(gMes->angle) * 20.0f;
            gMes->alpha += 12;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->angle += gMes->angleSpeed;
            gMes->alphaAngle += 4;
            gMes->scaleBase += 0.035f;
            if (gMes->time >= 20) {
                gMes->step = 2;
                SprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
                for (i = 0; i < n; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            }
            break;
        case 2:
            gMes->stat = GMES_STAT_DONE;
            if (gMes->time >= gMes->maxTime) {
                gMes->step = 3;
            }
            break;
        case 3:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            ret = 0;
            break;
    }
    if (gMes->time == 10) {
        HuAudFXPlay(0xCE);
    }
    if (gMes->time == 38 && gMesStartSeNoTbl[GMesMgIndexGet()] != -1) {
        HuAudFXPlay(gMesStartSeTbl[gMesStartSeNoTbl[GMesMgIndexGet()]]);
    }
    return ret;
}

// Another "START" animation.
s32 GMesStartCExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    char *str = "START";

    n = strlen(str);
    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, str, 1, -1, -1);
            gMes->scaleY = gMes->scaleX = 0.3f;
            gMes->x = 160.0f;
            gMes->y = 40.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, 40);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0);
            }
            gMes->step = 1;
            gMes->angle = 0;
            gMes->alphaAngle = 0;
            gMes->scaleBase = 0.0f;
            gMes->velY = 0.0f;
            break;
        case 1:
            gMes->scaleX = gMes->scaleBase + 0.3f;
            gMes->scaleY = gMes->scaleBase + 0.3f;
            gMes->x = 160.0f;
            gMes->y += gMes->velY;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, sindf(gMes->alphaAngle) * 255.0f);
            }
            gMes->alphaAngle += 6;
            gMes->scaleBase += 0.046666667f;
            gMes->velY += 0.8f;
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                gMes->velY = -5.0f;
                SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
                for (i = 0; i < n; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                gMes->step = 2;
            }
            break;
        case 2:
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            gMes->y += gMes->velY;
            gMes->velY += 1.5f;
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                gMes->velY = -3.0f;
                SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
                gMes->step = 3;
            }
            break;
        case 3:
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            gMes->y += gMes->velY;
            gMes->velY += 1.5f;
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                SprPosSet(gMes->strGId[0], 0, gMes->x, 120);
                gMes->step = 4;
            }
            break;
        case 4:
            gMes->stat = GMES_STAT_DONE;
            if (gMes->time >= gMes->maxTime) {
                gMes->step = 5;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            ret = 0;
            break;
    }
    if (gMes->time == 10) {
        HuAudFXPlay(0xCE);
    }
    if (gMes->time == 38 && gMesStartSeNoTbl[GMesMgIndexGet()] != -1) {
        HuAudFXPlay(gMesStartSeTbl[gMesStartSeNoTbl[GMesMgIndexGet()]]);
    }
    return ret;
}

// Mark all 16 strings of a message empty, then add the first one.
s16 GMesStrCreateFirst(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y) {
    s16 i;

    for (i = 0; i < GMES_STRMAX; i++) {
        gMes->strGId[i] = HUSPR_NONE;
        gMes->strSprId[i] = HUSPR_NONE;
    }
    return GMesStrCreateScale(gMes, str, flags, x, y);
}

// Add a string as a sprite group, one sprite per letter, spaced by letter kind. Returns the string's number. Flag 1 selects the large font.
s16 GMesStrCreateScale(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y) {
    s16 i;
    s16 j;
    s16 code;
    s16 group;
    s16 n;
    s16 width;
    s16 yofs;
    s16 w;
    u8 *p;
    u32 ret;

    n = HuWinStrLen((u8 *)str);
    for (i = 0; i < GMES_STRMAX; i++) {
        if (gMes->strSprId[i] == HUSPR_NONE && gMes->strGId[i] == HUSPR_NONE) {
            break;
        }
    }
    group = gMes->strGId[i] = SprCreate(n + 1, 5);
    if (flags & 1) {
        w = 22;
    } else {
        w = 15;
    }
    p = (u8 *)str;
    width = 0;
    for (; *p != 0; p++) {
        if ((*p >= 'a' && *p <= 'z') || (*p >= 0x90 && *p <= 0xAF) || (*p >= 0xD0 && *p <= 0xEF)) {
            width += 10;
        } else if (*p == '\\') {
            width += (w == 15) ? 4 : 8;
        } else if (*p == 0x10 || *p == 0x20) {
            width += (w == 15) ? 8 : 11;
        } else {
            width += w;
        }
    }
    if (x == -1) {
        x = -(width / 2) + w / 2;
    } else {
        x = -x;
    }
    if (y == -1) {
        y = 0;
    } else {
        y = -y;
    }
    for (j = 1; *(u8 *)str != 0; j++) {
        ret = GMesCharSprGet((u8 *)str, flags);
        code = ret >> 16;
        SprAnimSet(group, j, code, ret & 0xFF);
        if ((*(u8 *)str >= 'a' && *(u8 *)str <= 'z') || (*(u8 *)str >= 0x90 && *(u8 *)str <= 0xAF) || (*(u8 *)str >= 0xD0 && *p <= 0xEF)) {
            yofs = 1;
        } else {
            yofs = 0;
        }
        SprPosSet(group, j, x, yofs);
        HuSprAlphaSet(group, j, 0xFF);
        SprPrioSet(group, j, 5);
        SprAttrReset(group, j, 0xFFFF);
        SprAttrSet(group, j, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU);
        if ((*(u8 *)str >= 'a' && *(u8 *)str <= 'z') || (*(u8 *)str >= 0x90 && *(u8 *)str <= 0xAF) || (*(u8 *)str >= 0xD0 && *(u8 *)str <= 0xEF)) {
            x += 10;
        } else if (*(u8 *)str == '\\') {
            x += (w == 15) ? 8 : 12;
        } else if (*(u8 *)str == 0x10 || *(u8 *)str == 0x20) {
            x += (w == 15) ? 8 : 11;
        } else {
            x += w;
        }
        HuSprParentSet(group, j, 0);
        if ((u8)str[1] >= 0x80 && (u8)str[1] <= 0x81) {
            str++;
        }
        str++;
    }
    SprAnimSet(group, 0, code, 0);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 0, -1);
    return i;
}

// Sprite (upper 16 bits) and animation frame (lower 16 bits) for the character at str.
u32 GMesCharSprGet(u8 *str, u8 flags) {
    u8 c = *str;
    s16 anim;
    u16 index;
    u16 i;

    if (c >= 'A' && c <= 'Z') {
        if (flags & 1) {
            if (gMesCharAnmTbl[0] == HUSPR_NONE) {
                anim = gMesCharAnmTbl[0] = GMesSprLoad(0x39);
            } else {
                anim = gMesCharAnmTbl[0];
            }
        } else {
            if (gMesCharSprTbl[0] == HUSPR_NONE) {
                anim = gMesCharSprTbl[0] = GMesSprLoad(0x37);
            } else {
                anim = gMesCharSprTbl[0];
            }
        }
        index = c - 'A';
    } else if (c >= 'a' && c <= 'z') {
        if (!(flags & 1)) {
            if (gMesCharSprTbl[1] == HUSPR_NONE) {
                anim = gMesCharSprTbl[1] = GMesSprLoad(0x44);
            } else {
                anim = gMesCharSprTbl[1];
            }
        }
        index = c - 'a';
    } else if (c >= '0' && c <= '9') {
        if (flags & 1) {
            if (gMesCharAnmTbl[2] == HUSPR_NONE) {
                anim = gMesCharAnmTbl[2] = GMesSprLoad(0x3A);
            } else {
                anim = gMesCharAnmTbl[2];
            }
        } else {
            if (gMesCharSprTbl[2] == HUSPR_NONE) {
                anim = gMesCharSprTbl[2] = GMesSprLoad(0x38);
            } else {
                anim = gMesCharSprTbl[2];
            }
        }
        index = c - '0';
    } else if ((c >= 0x90 && c <= 0xAF) || (c >= 0xD0 && c <= 0xEF)) {
        if (flags & 1) {
            return 0;
        }
        if (gMesCharSprTbl[4] == HUSPR_NONE) {
            anim = gMesCharSprTbl[4] = GMesSprLoad(0x41);
        } else {
            anim = gMesCharSprTbl[4];
        }
        for (i = 0; i < 19; i++) {
            if (c == gMesCharTbl[i]) {
                break;
            }
        }
        index = i;
    } else {
        if (flags & 1) {
            if (gMesCharAnmTbl[3] == HUSPR_NONE) {
                anim = gMesCharAnmTbl[3] = GMesSprLoad(0x3C);
            } else {
                anim = gMesCharAnmTbl[3];
            }
        } else {
            if (gMesCharSprTbl[3] == HUSPR_NONE) {
                anim = gMesCharSprTbl[3] = GMesSprLoad(0x3B);
            } else {
                anim = gMesCharSprTbl[3];
            }
        }
        switch (c) {
            case 0x85:
                index = 7;
                break;
            case 0x84:
                index = 2;
                break;
            case 0xC2:
                index = 1;
                break;
            case 0xC4:
                index = 1;
                break;
            case 0xC5:
                index = 3;
                break;
            case 0xC3:
                index = 3;
                break;
            case 0x3D:
                index = 4;
                break;
            case 0x5C:
                index = 5;
                break;
            case 0x7D:
                index = 6;
                break;
            case '-':
            default:
                index = 0;
                break;
        }
    }
    return (anim << 16) | index;
}

// Load a letter sprite from the message data.
s16 GMesSprLoad(s16 fileNum) {
    void *data = DataReadTemp(fileNum);
    s16 ret = SprAnimRead(data);

    DataCloseTemp(data);
    return ret;
}

// Free one message's sprites and the cached letters.
void GMesKillAllSpr(GAMEMES *gMes) {
    GMesSprKill(gMes);
    GMesGlyphKill();
}

// A "FINISH" picture.
s32 GMesFinishAExec(GAMEMES *gMes, Gfx **gfx) {
    return GMesPictureExec(gMes, 0xB00D9, 0xD8);
}

// Show a given string with a sound. Over the last 10 frames it shrinks and fades while it hops up and falls.
s32 GMesStrExec(GAMEMES *gMes, char *str, s32 seNo) {
    f32 len;
    f32 i;
    f32 t;

    len = strlen(str);
    if (gMes->time == 0) {
        GMesStrCreateScale(gMes, str, 1, -1, -1);
        SprPosSet(gMes->strGId[0], 0, 160, gMes->y);
        gMes->step = -1000;
        gMes->angle = 300;
        HuAudFXPlay(seNo);
        omPauseDisableF = 1;
    }
    if (gMes->time > gMes->maxTime || gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }
    if (gMes->time > gMes->maxTime - 10) {
        gMes->stat = GMES_STAT_DONE;
        t = gMes->time - (gMes->maxTime - 10);
        for (i = 0.0f; i < len; i++) {
            SprScaleSet(gMes->strGId[0], i + 1.0f, 1.8f - t / 6.0f, 1.8f - t / 6.0f);
            HuSprAlphaSet(gMes->strGId[0], i + 1.0f, 255.0f - t * 25.5f);
        }
        gMes->step += gMes->angle;
        gMes->y += gMes->step / 100.0f;
        SprPosSet(gMes->strGId[0], 0, 160, gMes->y);
    } else {
        for (i = 0.0f; i < len; i++) {
            SprScaleSet(gMes->strGId[0], i + 1.0f, 1.8f, 1.8f);
        }
    }
    return 1;
}

// Animate a two layer word picture from dataNum, with the given sound.
s32 GMesPictureExec(GAMEMES *gMes, s32 dataNum, s32 seNo) {
    s32 i;
    s32 ret;

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 4;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, dataNum);
            HuAudFXPlay(seNo);
            omPauseDisableF = 1;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->scaleY = gMes->scaleX = 1.0f;
            gMes->rot = 0.0f;
            gMes->alpha = 0xFF;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            SprRotSet(gMes->strGId[0], 0, gMes->rot);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
            }
            gMes->step = 1;
            break;
        case 1:
            if (gMes->time >= 25) {
                gMes->step = 2;
            }
            break;
        case 2:
            gMes->x += 8.0f;
            gMes->y -= 6.0f;
            gMes->scaleY = gMes->scaleX -= 0.06f;
            gMes->alpha -= 17;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
            }
            if (gMes->time > gMes->maxTime - 10) {
                gMes->stat = GMES_STAT_DONE;
            }
            if (gMes->time >= 40) {
                gMes->step = 3;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
            }
            break;
        case 3:
            if (gMes->time >= gMes->maxTime) {
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    return ret;
}

// Another "FINISH" picture animation.
s32 GMesFinishBExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 4;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xB00D9);
            HuAudFXPlay(0xD8);
            omPauseDisableF = 1;
            gMes->scaleY = gMes->scaleX = 1.0f;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, 120);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, 0xFF);
            }
            gMes->step = 1;
            gMes->angle = 0;
            gMes->alphaAngle = 0;
            gMes->angleSpeed = 9;
            gMes->scaleBase = 0.0f;
            break;
        case 1:
            if (gMes->time >= 25) {
                gMes->step = 2;
            }
            break;
        case 2:
            gMes->scaleX = 1.0f - gMes->scaleBase;
            gMes->scaleY = 1.0f - gMes->scaleBase;
            gMes->x = 160.0f;
            gMes->y = 120.0f - sindf(gMes->angle) * 50.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, cosdf(gMes->alphaAngle) * 255.0f);
            }
            gMes->angle += gMes->angleSpeed;
            gMes->alphaAngle += 4;
            gMes->scaleBase += 0.035f;
            if (gMes->time > gMes->maxTime - 10) {
                gMes->stat = GMES_STAT_DONE;
            }
            if (gMes->time >= gMes->maxTime) {
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    return ret;
}

// The "FINISH" picture, which bounces twice and then shrinks away.
s32 GMesFinish13Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xB00D9);
            HuAudFXPlay(0xD8);
            omPauseDisableF = 1;
            gMes->scaleY = gMes->scaleX = 1.0f;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, 120);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, 0xFF);
            }
            gMes->step = 1;
            break;
        case 1:
            if (gMes->time >= 10) {
                gMes->step = 2;
                gMes->velY = -4.0f;
            }
            break;
        case 2:
            gMes->y += gMes->velY;
            gMes->velY += 1.5f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                gMes->velY = -6.0f;
                gMes->step = 3;
            }
            break;
        case 3:
            gMes->y += gMes->velY;
            gMes->velY += 1.5f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                gMes->velY = -10.0f;
                gMes->scaleBase = 0.0f;
                gMes->step = 4;
                gMes->angle = 0;
                gMes->alphaAngle = 0;
            }
            break;
        case 4:
            gMes->y += gMes->velY;
            gMes->scaleBase += 0.058333334f;
            gMes->scaleX = 1.0f - gMes->scaleBase;
            gMes->scaleY = 1.0f - gMes->scaleBase;
            gMes->alphaAngle += 7;
            gMes->velY += 1.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, cosdf(gMes->alphaAngle) * 255.0f);
            }
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            if (gMes->time > gMes->maxTime - 10) {
                gMes->stat = GMES_STAT_DONE;
            }
            if (++gMes->angle >= 12) {
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
                gMes->step = 5;
            }
            break;
        case 5:
            gMes->stat = GMES_STAT_DONE;
            if (gMes->time >= gMes->maxTime) {
                gMes->step = 6;
            }
            break;
        case 6:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            ret = 0;
            break;
    }
    return ret;
}

// Make a sprite group from two pictures (dataNum and the one after it), the second drawn as a shine.
void GMesPictureCreate(GAMEMES *gMes, s32 dataNum) {
    void *data;
    s16 spr0;
    s16 spr1;
    s16 group;

    data = DataReadTemp(dataNum);
    gMes->strSprId[0] = spr0 = SprAnimRead(data);
    DataCloseTemp(data);
    data = DataReadTemp(dataNum + 1);
    gMes->strSprId[1] = spr1 = SprAnimRead(data);
    DataCloseTemp(data);
    gMes->strGId[0] = group = SprCreate(2, 5);
    SprAnimSet(group, 0, spr0, 0);
    HuSprAlphaSet(group, 0, 0xFF);
    SprPrioSet(group, 0, 5);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU);
    SprPosSet(group, 0, 0xA0, gMes->y);
    HuSprParentSet(group, 0, -1);
    SprAnimSet(group, 1, spr1, 0);
    HuSprAlphaSet(group, 1, 0xFF);
    SprPrioSet(group, 1, 6);
    SprAttrReset(group, 1, 0xFFFF);
    SprAttrSet(group, 1, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU);
    HuSprColorSet(group, 1, 0x45, 2, 0x85);
    HuSprParentSet(group, 1, 0);
}

const char gMesCharNameStrAll[] = "  ALL  ";
const char gMesCharNameStrDK[] = "  DK   ";
const char gMesCharNameStrWario[] = " WARIO ";
const char gMesCharNameStrYoshi[] = " YOSHI ";
const char gMesCharNameStrPeach[] = " PEACH ";
const char gMesCharNameStrLuigi[] = " LUIGI ";
const char gMesCharNameStrMario[] = " MARIO ";
// One winner: the character's name and "WON!".
s32 GMesWinnerExec(GAMEMES *gMes, Gfx **gfx) {
    char won[] = "WON\xC4 ";
    f32 len1;
    f32 len2;
    f32 total;
    f32 i;
    s32 ret;

    len1 = strlen(gMesCharNameTbl[gMes->angleSpeed]);
    len2 = strlen(won);
    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->angleSpeed], 1, -1, -1);
            GMesStrCreateScale(gMes, won, 1, -1, -1);
            total = len1 + len2 + 1.0f;
            gMes->angle = 160.0f - total * 22.0f / 2.0f + len1 * 22.0f / 2.0f;
            gMes->x = gMes->angle;
            gMes->y = 180.0f;
            gMes->scaleX = gMes->scaleY = 1.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
            }
            gMes->alphaAngle = 160.0f - total * 22.0f / 2.0f + len1 * 22.0f / 2.0f + len1 * 22.0f;
            gMes->x = gMes->alphaAngle;
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
            }
            gMes->step = 1;
            gMes->scaleBase = 0.0f;
            gMes->velY = 0.0f;
            break;
        case 1:
            gMes->y = sindf(gMes->velY) + 180.0f;
            gMes->x = gMes->alphaAngle + sindf(gMes->scaleBase);
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            gMes->scaleBase += 90.0f;
            gMes->velY += 45.0f;
            if (gMes->scaleBase >= 360.0f) {
                gMes->scaleBase = 0.0f;
            }
            if (gMes->velY >= 360.0f) {
                gMes->velY = 0.0f;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->time > 50) {
        gMes->stat = GMES_STAT_DONE;
    }
    return ret;
}

// The character's name and "LOSES". GMesCreate stores the character in another field, so this always shows the first name. No minigame uses it.
s32 GMesLoserExec(GAMEMES *gMes, Gfx **gfx) {
    char buf[] = "LOSES";
    f32 len1;
    f32 len2;
    f32 x;
    f32 t;
    s16 i;

    len1 = strlen(gMesCharNameTbl[gMes->step]);
    len2 = strlen(buf);
    if (gMes->time == 0) {
        GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->step], 1, -1, -1);
        GMesStrCreateScale(gMes, buf, 1, -1, -1);
        x = (320.0f - (len1 + len2 + 1.0f) * 24.0f) / 2.0f;
        SprPosSet(gMes->strGId[0], 0, x + len1 * 24.0f / 2.0f, gMes->y + 40.0f);
        SprPosSet(gMes->strGId[1], 0, 320.0f - x - len2 * 24.0f / 2.0f, gMes->y + 40.0f);
        for (i = 0; i < len1; i++) {
            SprAttrSet(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
        }
        for (i = 0; i < len2; i++) {
            SprAttrSet(gMes->strGId[1], i + 1, HUSPR_ATTR_DISPOFF);
        }
        gMes->angle = 0;
    }
    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }
    if (gMes->time >= 81) {
        gMes->stat = GMES_STAT_DONE;
    }
    if (gMes->time >= 51) {
        if (!(++gMes->angle & 0x40)) {
            return 1;
        }
        {
            t = gMes->angle & 0x1F;
            t = cosdf(t * (360.0f / 31.0f)) * 55.0f + 200.0f;
            for (i = 0; i < len1; i++) {
                HuSprAlphaSet(gMes->strGId[0], i + 1, t);
            }
            for (i = 0; i < len2; i++) {
                HuSprAlphaSet(gMes->strGId[1], i + 1, t);
            }
        }
    } else {
        t = gMes->time;
        if (t <= 30.0f) {
            for (i = 0; i < len1; i++) {
                SprAttrReset(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
                HuSprAlphaSet(gMes->strGId[0], i + 1, t * 8.5f);
            }
        }
        t = gMes->time - 20;
        if (t <= 30.0f && t > 0.0f) {
            for (i = 0; i < len2; i++) {
                SprAttrReset(gMes->strGId[1], i + 1, HUSPR_ATTR_DISPOFF);
                HuSprAlphaSet(gMes->strGId[1], i + 1, t * 8.5f);
            }
        }
    }
    return 1;
}

// Custom text that stretches in and shrinks out.
s32 GMesTextZoomExec(GAMEMES *gMes, Gfx **gfx) {
    char *buf;
    f32 i;
    f32 s;

    if (gMes->time == 0) {
        buf = HuMemMemoryAllocPerm(0x100);
        HuWinStrConvert(buf, gMes->str);
        GMesStrCreateScale(gMes, buf, gMes->color, -1, -1);
        gMes->step = strlen(buf);
        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        HuMemMemoryFreePerm(buf);
    }
    if (gMes->time > gMes->maxTime || gMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }
    if (gMes->time < 14) {
        s = sindf(gMes->time * 10.0f) + (1.0f - sindf(130.0f));
        for (i = 0.0f; i < gMes->step;) {
            i += 1.0f;
            SprScaleSet(gMes->strGId[0], i, gMes->scaleX, s * gMes->scaleY);
        }
    }
    if (gMes->time > gMes->maxTime - 10) {
        gMes->stat = GMES_STAT_DONE;
        s = cosdf((gMes->time - (gMes->maxTime - 10)) * 9.0f);
        for (i = 0.0f; i < gMes->step;) {
            i += 1.0f;
            SprScaleSet(gMes->strGId[0], i, gMes->scaleX, s * gMes->scaleY);
        }
    }
    return 1;
}

// Custom text, shown still.
s32 GMesTextExec(GAMEMES *gMes, Gfx **gfx) {
    char *buf;
    f32 i;

    if (gMes->time == 0) {
        buf = HuMemMemoryAllocPerm(0x100);
        HuWinStrConvert(buf, gMes->str);
        GMesStrCreateScale(gMes, buf, gMes->color, -1, -1);
        gMes->step = strlen(buf);
        HuMemMemoryFreePerm(buf);
    }
    if (gMes->time > gMes->maxTime || gMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }
    SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
    SprRotSet(gMes->strGId[0], 0, gMes->rot);
    for (i = 0.0f; i < gMes->step;) {
        i += 1.0f;
        SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
        HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
    }
    return 1;
}

// Per-frame update of the two-digit timer message: draw the number, animate it and play a sound. Returns FALSE once it has been deleted.
s32 GMesTimerExec(GAMEMES *gMes, Gfx **gfx) {
    f32 scale;
    u8 value;
    u8 digit;

    if (gMes->time == 0) {
        GMesStrCreateScale(gMes, "99", 0, -1, -1);
        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        HuSprAlphaSet(gMes->strGId[0], 1, 0x100);
        HuSprAlphaSet(gMes->strGId[0], 2, 0x100);
        gMes->angle = 0;
    }
    value = gMes->step % 100;
    digit = value / 10;
    if (digit == 0) {
        SprAttrSet(gMes->strGId[0], 1, HUSPR_ATTR_DISPOFF);
    } else {
        SprAttrReset(gMes->strGId[0], 1, HUSPR_ATTR_DISPOFF);
    }
    HuSprAnmSet(gMes->strGId[0], 1, digit, 0);
    HuSprAnmModeSet(gMes->strGId[0], 1, HUSPR_ANM_FRAMES);
    digit = value % 10;
    HuSprAnmSet(gMes->strGId[0], 2, digit, 0);
    HuSprAnmModeSet(gMes->strGId[0], 2, HUSPR_ANM_FRAMES);
    switch (gMes->angle) {
        case 0:
            if (gMes->time < 14) {
                scale = sindf(gMes->time * 10.0f) * 5.0f + (1.0f - sindf(130.0f) * 5.0f);
                SprScaleSet(gMes->strGId[0], 1, scale, scale);
                SprScaleSet(gMes->strGId[0], 2, scale, scale);
            } else {
                gMes->angle = 1;
            }
            break;
        case 1:
            if (gMes->angleSpeed != gMes->step && gMes->step < 6) {
                gMes->alphaAngle = 0;
                if (gMes->step != 0) {
                    gMes->angle = 3;
                    HuAudFXPlay(8);
                }
            } else {
                HuSprAlphaSet(gMes->strGId[0], 1, 0x100);
                HuSprAlphaSet(gMes->strGId[0], 2, 0x100);
            }
            break;
        case 2:
            if (gMes->alphaAngle < 10) {
                HuSprAlphaSet(gMes->strGId[0], 1, 230 - gMes->alphaAngle * 23);
                HuSprAlphaSet(gMes->strGId[0], 2, 230 - gMes->alphaAngle * 23);
            } else {
                gMes->angle = 1;
                gMes->stat = GMES_STAT_KILL;
            }
            gMes->alphaAngle++;
            break;
        case 3:
            if (gMes->alphaAngle < 11) {
                scale = 1.0f + sindf(gMes->alphaAngle * 18.0f);
                SprScaleSet(gMes->strGId[0], 1, scale, scale);
                SprScaleSet(gMes->strGId[0], 2, scale, scale);
                scale = 230.0f - sindf(gMes->alphaAngle * 18.0f) * 60.0f;
                HuSprAlphaSet(gMes->strGId[0], 1, scale);
                HuSprAlphaSet(gMes->strGId[0], 2, scale);
            } else {
                gMes->angle = 1;
            }
            gMes->alphaAngle++;
            break;
    }
    gMes->angleSpeed = gMes->step;
    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        gMesTimerId = -1;
        return FALSE;
    }
    return TRUE;
}

// Set the value of the timer message.
void GMesTimerValueSet(s16 value) {
    if (gMesTimerId < 0 || value < 0) {
        return;
    }
    gMesData[gMesTimerId].step = value;
}

// Put the timer into its closing step.
void GMesTimerEnd(void) {
    if (gMesTimerId < 0) {
        return;
    }
    gMesData[gMesTimerId].angle = 2;
    gMesData[gMesTimerId].alphaAngle = 0;
}

// Message "GREAT!".
s32 GMesMgGreatExec(GAMEMES *gMes, Gfx **gfx) {
    return sGMesWordExec(gMes, "GREAT\xC4", -1);
}

// Shows a word whose letters come in one after the other. seId is the sound, or -1.
s32 sGMesWordExec(GAMEMES *gMes, char *str, s16 seId) {
    f32 scaleX;
    f32 scaleY;
    f32 x;
    f32 x2;
    f32 x3;
    f32 y2;
    f32 ofs2;
    s32 ang;
    f32 neg;
    f32 y;
    f32 ofs;
    s16 time;
    s16 i;

    if (gMes->time == 0) {
        GMesStrCreateScale(gMes, str, 1, -1, -1);
        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        gMes->step = strlen(str);
        for (i = 0; i < gMes->step; i++) {
            SprAttrSet(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
        }
        omPauseDisableF = 1;
    }
    if (gMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }
    if (gMes->time == 20 && seId != -1) {
        HuAudFXPlay(seId);
    }
    if (gMes->time >= 69) {
        gMes->stat = GMES_STAT_DONE;
    }
    // All letters jump out once.
    if (gMes->time > 20 && gMes->time < 39) {
        time = gMes->time - 20;
        for (i = 0; i < gMes->step; i++) {
            scaleX = sindf(time * 10) * 0.5f + 1.0;
            scaleY = sindf(time * 10) * 0.5f + 1.0;
            SprScaleSet(gMes->strGId[0], i + 1, scaleX, scaleY);
        }
    } else if (gMes->time < 16) {
        // The letters fly in, the odd ones from one side and the even ones from the other.
        for (i = 0; i < gMes->step; i++) {
            time = gMes->time;
            if (time < 0 || time >= 15) {
                SprPosSet(gMes->strGId[0], i + 1, -(gMes->step * 22) / 2 + i * 22 + 12, 0);
            } else {
                ofs = sindf(i * 10 + 430) * 100.0f;
                x2 = gMes->step * -11 + 12;
                if (!(i & 1)) {
                    ofs = -ofs;
                }
                x = x2 - ofs;
                y = -(cosdf(i * 20 + 430) * 50.0f);
                SprAttrReset(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
                ofs2 = (15 - time) * 10 + sindf(time * 20 + (ang = i * 10 + 130)) * 100.0f;
                x3 = x + i * 22;
                if (!(i & 1)) {
                    neg = -ofs2;
                    x = x3 + neg;
                } else {
                    x = x3 + ofs2;
                }
                y2 = y + cosdf(time * 20 - -(i * 20 + 130)) * 50.0f;
                SprPosSet(gMes->strGId[0], i + 1, x, y2);
            }
        }
    }
    return 1;
}

// Message "BRAVO!".
s32 GMesMgBravoExec(GAMEMES *gMes, Gfx **gfx) {
    return sGMesWordExec(gMes, "BRAVO\xC4", -1);
}

// Message "STRIKE!".
s32 GMesMgStrikeExec(GAMEMES *gMes, Gfx **gfx) {
    return sGMesWordExec(gMes, "STRIKE\xC4", 0xD2);
}

// "NEW RECORD".
s32 GMesRecordExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    f32 x;
    char *str1 = "NEW";
    char *str2 = "RECORD";

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 4;
    }
    ret = 1;
    n1 = strlen(str1);
    n2 = strlen(str2);
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, str1, 1, -1, -1);
            GMesStrCreateScale(gMes, str2, 1, -1, -1);
            gMes->scaleX = gMes->scaleY = 0.5f;
            x = 160.0f - ((n1 + n2 + 1) * 11 * gMes->scaleX - n1 * 11 * gMes->scaleY);
            SprPosSet(gMes->strGId[0], 0, gMes->x - 160.0f + x, gMes->y);
            gMes->alpha = 0;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            x = (n1 + n2 + 1) * 11 * gMes->scaleX - n2 * 11 * gMes->scaleY + 160.0f;
            gMes->rot = 0.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->x - 160.0f + x, gMes->y);
            SprRotSet(gMes->strGId[1], 0, gMes->rot);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            omPauseDisableF = 1;
            gMes->step = 1;
            gMes->scaleBase = 90.0f;
            break;
        case 1:
            gMes->scaleBase += 21.0f;
            gMes->scaleX += 0.016666668f;
            gMes->scaleY = 1.0f - sindf(gMes->scaleBase) * 0.5f;
            x = 160.0f - ((n1 + n2 + 1) * 11 * gMes->scaleX - n1 * 11 * gMes->scaleX);
            gMes->rot += 12.0f;
            gMes->alpha += 8;
            SprPosSet(gMes->strGId[0], 0, gMes->x - 160.0f + x, gMes->y);
            SprRotSet(gMes->strGId[0], 0, gMes->rot);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            x = (n1 + n2 + 1) * 11 * gMes->scaleX - n2 * 11 * gMes->scaleX + 160.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->x - 160.0f + x, gMes->y);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            if (gMes->time >= 30) {
                gMes->stat = GMES_STAT_DONE;
                SprRotSet(gMes->strGId[0], 0, 0.0f);
                for (i = 0; i < n1; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0; i < n2; i++) {
                    HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
                }
                gMes->angle = 30;
                gMes->step = 2;
            }
            break;
        case 2:
            if (--gMes->angle == -1) {
                gMes->angle = 0xFF;
                gMes->step = 3;
            }
            break;
        case 3:
            if ((gMes->angle -= 16) <= 0) {
                gMes->angle = 0;
                gMes->step = 4;
            }
            for (i = 0; i < n1; i++) {
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->angle);
            }
            for (i = 0; i < n2; i++) {
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->angle);
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->time == 10) {
        HuAudFXPlay(0xD3);
    }
    if (gMes->time >= 31) {
        gMes->stat = GMES_STAT_DONE;
    }
    return ret;
}

// The "TIME UP" picture.
s32 GMesTimeUpExec(GAMEMES *gMes, Gfx **gfx) {
    s32 ret;
    s32 i;
    f32 s;

    if (gMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 3;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xB00DB);
            HuAudFXPlay(0xD7);
            omPauseDisableF = 1;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->scaleX = 1.0f;
            gMes->scaleY = 1.0f;
            gMes->alpha = 0xFF;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
            }
            gMes->step = 1;
            gMes->scaleBase = 0.0f;
            break;
        case 1:
            s = sindf(gMes->scaleBase) * 0.2f + 1.0f;
            gMes->scaleY = gMes->scaleX = s;
            gMes->scaleBase += 15.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            if (gMes->time > gMes->maxTime - 10) {
                gMes->stat = GMES_STAT_DONE;
                gMes->alpha -= 25;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
                }
            }
            if (gMes->time > gMes->maxTime) {
                gMes->step = 3;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
            }
            break;
        case 3:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    return ret;
}

// "GOAL".
s32 GMesGoalExec(GAMEMES *gMes, Gfx **gfx) {
    s32 ret;
    s32 i;
    f32 s;

    if (gMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 3;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xB00DD);
            HuAudFXPlay(0xD6);
            omPauseDisableF = 1;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->scaleX = 1.0f;
            gMes->scaleY = 1.0f;
            gMes->alpha = 0xFF;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
            }
            gMes->step = 1;
            gMes->scaleBase = 0.0f;
            break;
        case 1:
            if (gMes->time >= 10) {
                gMes->step = 2;
            }
            break;
        case 2:
            s = sindf(gMes->scaleBase) * 0.3f + 1.0f;
            gMes->scaleY = gMes->scaleX = s;
            gMes->scaleBase += 20.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            if (gMes->time >= 40) {
                gMes->alpha -= 51;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
                }
            }
            if (gMes->time >= gMes->maxTime) {
                gMes->stat = GMES_STAT_DONE;
                gMes->step = 3;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
            }
            break;
        case 3:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    return ret;
}

// "GAME OVER".
s32 GMesGameOverExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 4;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xB00E1);
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, 120);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, 0.0f, 2.0f);
            }
            omPauseDisableF = 1;
            gMes->step = 1;
            gMes->scaleBase = 0.0f;
            break;
        case 1:
            gMes->scaleX = sindf(gMes->scaleBase);
            gMes->scaleY = 2.0f - (1.0f - cosdf(gMes->scaleBase));
            gMes->scaleBase += 9.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            if (gMes->time < 10) {
                break;
            }
            gMes->step = 2;
            gMes->scaleBase = 90.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, 1.0f, 1.0f);
            }
        case 2:
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            gMes->scaleX = 1.5f - ABS(sindf(gMes->scaleBase)) * 0.5f;
            gMes->scaleY = ABS(sindf(gMes->scaleBase)) * 0.7f + 0.3f;
            gMes->scaleBase += 12.0f;
            if (gMes->time >= 25) {
                for (i = 0; i < 2; i++) {
                }
                gMes->step = 3;
                gMes->scaleBase = 0.0f;
            }
            break;
        case 3:
            gMes->alpha = cosdf(gMes->scaleBase) * 55.0f + 200.0f;
            gMes->scaleBase += 20.0f;
            for (i = 0; i < 2; i++) {
                HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
            }
            if (gMes->time >= gMes->maxTime) {
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->time == 10) {
        HuAudFXPlay(0xD9);
    }
    if (gMes->time > 50) {
        gMes->stat = GMES_STAT_DONE;
    }
    return ret;
}

// "READY", then "GO!".
s32 GMesReadyGoExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    char *str1 = "READY";
    char *str2 = "GO\xC4";

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 6;
    }
    ret = 1;
    n1 = strlen(str1);
    n2 = strlen(str2);
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, str1, 1, -1, -1);
            GMesStrCreateScale(gMes, str2, 1, -1, -1);
            gMes->scaleX = 0.5f;
            gMes->alpha = 0;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            for (i = 0; i < n2; i++) {
                SprAttrSet(gMes->strGId[1], i + 1, HUSPR_ATTR_DISPOFF);
            }
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            gMes->step = 1;
            gMes->alphaAngle = 0;
            gMes->angle = 0;
            break;
        case 1:
            gMes->scaleX += 0.1f;
            gMes->alpha += 25;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            if (gMes->time >= 10) {
                for (i = 0; i < n1; i++) {
                    SprScaleSet(gMes->strGId[0], i + 1, 1.5f, 1.5f);
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                gMes->step = 2;
            }
            break;
        case 2:
            if (gMes->time >= 35) {
                gMes->step = 3;
            }
            break;
        case 3:
            gMes->scaleX += 0.05f;
            gMes->alpha -= 51;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            if (gMes->time >= 40) {
                for (i = 0; i < n1; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0);
                }
                gMes->step = 4;
            }
            break;
        case 4:
            gMes->scaleX = gMes->scaleY = sindf(gMes->angle * 15) * 3.0f;
            for (i = 0; i < n2; i++) {
                SprAttrReset(gMes->strGId[1], i + 1, HUSPR_ATTR_DISPOFF);
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
            }
            gMes->angle++;
            if (gMes->time >= 50) {
                if (gMesStartSeNoTbl[GMesMgIndexGet()] != -1) {
                    HuAudFXPlay(gMesStartSeTbl[gMesStartSeNoTbl[GMesMgIndexGet()]]);
                }
                gMes->step = 5;
                gMes->alpha = 0xFF;
            }
            break;
        case 5:
            gMes->stat = GMES_STAT_DONE;
            gMes->alpha -= 51;
            for (i = 0; i < n2; i++) {
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            gMes->alphaAngle++;
            if (gMes->time >= 55) {
                for (i = 0; i < n2; i++) {
                    SprAttrSet(gMes->strGId[1], i + 1, HUSPR_ATTR_DISPOFF);
                }
                gMes->step = 6;
            }
            break;
        case 6:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            ret = 0;
            break;
    }
    if (gMes->time == 10) {
        HuAudFXPlay(0xCF);
    }
    if (gMes->time == 35) {
        HuAudFXPlay(0xD0);
    }
    return ret;
}

// Two winners' names and "WON!".
s32 GMesWinners2Exec(GAMEMES *gMes, Gfx **gfx) {
    char won[] = "WON\xC4 ";
    f32 len1;
    f32 len2;
    f32 len3;
    f32 i;
    s32 ret;

    len1 = strlen(gMesCharNameTbl[gMes->alphaAngle]);
    len2 = strlen(gMesCharNameTbl[gMes->angleSpeed]);
    len3 = strlen(won);
    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->alphaAngle], 1, -1, -1);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->angleSpeed], 1, -1, -1);
            GMesStrCreateScale(gMes, won, 1, -1, -1);
            gMes->x = 85.0f;
            gMes->y = 0.0f;
            gMes->scaleX = gMes->scaleY = 1.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
            }
            gMes->x = 220.0f;
            if (gMes->alphaAngle == 5) {
                gMes->x = 236.0f;
            }
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
            }
            for (i = 0.0f; i < len3; i++) {
                SprAttrSet(gMes->strGId[2], i + 1, HUSPR_ATTR_DISPOFF);
            }
            gMes->step = 1;
            gMes->scaleBase = 0.0f;
            gMes->velY = 1.5f;
            break;
        case 1:
            gMes->scaleBase += gMes->velY;
            gMes->y += gMes->scaleBase;
            gMes->x = 85.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            gMes->x = 220.0f;
            if (gMes->alphaAngle == 5) {
                gMes->x = 236.0f;
            }
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            if (gMes->time >= 15) {
                gMes->step = 2;
                gMes->scaleBase = -12.0f;
                gMes->velY = 1.0f;
            }
            break;
        case 2:
            gMes->scaleBase += gMes->velY;
            gMes->y += gMes->scaleBase;
            gMes->x = 85.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            gMes->x = 220.0f;
            if (gMes->alphaAngle == 5) {
                gMes->x = 236.0f;
            }
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            if (gMes->time >= 25) {
                gMes->step = 3;
                gMes->angle = gMes->y;
            }
            break;
        case 3:
            gMes->x = 170.0f;
            gMes->y = 145.0f;
            gMes->scaleX = gMes->scaleY = 1.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
                SprAttrReset(gMes->strGId[2], i + 1, HUSPR_ATTR_DISPOFF);
            }
            gMes->step = 4;
            gMes->scaleBase = 0.0f;
            gMes->velY = 0.0f;
            break;
        case 4:
            gMes->x = sindf(gMes->scaleBase) + 170.0f;
            gMes->y = sindf(gMes->velY) + 145.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            gMes->scaleBase += 90.0f;
            gMes->velY += 45.0f;
            if (gMes->scaleBase >= 360.0f) {
                gMes->scaleBase = 0.0f;
            }
            if (gMes->velY >= 360.0f) {
                gMes->velY = 0.0f;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->time > 50) {
        gMes->stat = GMES_STAT_DONE;
    }
    return ret;
}

// The draw message.
s32 GMesDrawExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 3;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xB00DF);
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            omPauseDisableF = 1;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->rot = 0.0f;
            gMes->alpha = 0xFF;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            SprRotSet(gMes->strGId[0], 0, gMes->rot);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
            }
            gMes->step = 1;
            break;
        case 1:
            gMes->scaleY = gMes->scaleX = gMes->scaleX + 0.05f;
            gMes->rot += 36.0f;
            SprRotSet(gMes->strGId[0], 0, gMes->rot);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            if (gMes->time >= 10) {
                SprRotSet(gMes->strGId[0], 0, 0.0f);
                for (i = 0; i < 2; i++) {
                    SprScaleSet(gMes->strGId[0], i, 1.0f, 1.0f);
                }
                gMes->step = 2;
                gMes->scaleBase = 0.0f;
            }
            break;
        case 2:
            gMes->alpha = cosdf(gMes->scaleBase) * 55.0f + 200.0f;
            gMes->scaleBase += 20.0f;
            for (i = 0; i < 2; i++) {
                HuSprAlphaSet(gMes->strGId[0], i, gMes->alpha);
            }
            if (gMes->time >= gMes->maxTime) {
                gMes->step = 3;
            }
            break;
        case 3:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->time == 30) {
        HuAudFXPlay(0xDA);
    }
    if (gMes->time == 50) {
        gMes->stat = GMES_STAT_DONE;
    }
    return ret;
}

// Three winners' names and "WON!".
s32 GMesWinners3Exec(GAMEMES *gMes, Gfx **gfx) {
    char won[] = "WON\xC4 ";
    f32 len1;
    f32 len2;
    f32 len3;
    f32 len4;
    f32 i;
    s32 ret;

    len1 = strlen(gMesCharNameTbl[gMes->angle]);
    len2 = strlen(gMesCharNameTbl[gMes->alphaAngle]);
    len3 = strlen(gMesCharNameTbl[gMes->angleSpeed]);
    len4 = strlen(won);
    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->angle], 1, -1, -1);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->alphaAngle], 1, -1, -1);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->angleSpeed], 1, -1, -1);
            GMesStrCreateScale(gMes, won, 1, -1, -1);
            gMes->x = 95.0f;
            gMes->y = 80.0f;
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->alpha = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->x = 210.0f;
            gMes->y = 80.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            gMes->x = 155.0f;
            gMes->y = 140.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, gMes->alpha);
            }
            for (i = 0.0f; i < len4; i++) {
                SprAttrSet(gMes->strGId[3], i + 1, HUSPR_ATTR_DISPOFF);
            }
            gMes->step = 1;
            gMes->scaleBase = 0.0f;
            break;
        case 1:
            gMes->x = 95.0f + gMes->scaleBase / 30.0f * 137.0f;
            gMes->y = 80.0f + gMes->scaleBase / 30.0f * 37.0f;
            gMes->scaleX = gMes->scaleY = gMes->scaleBase / 30.0f * 0.5f + 0.5f;
            gMes->alpha += 8;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->x = 210.0f - gMes->scaleBase / 30.0f * 127.0f;
            gMes->y = 80.0f + gMes->scaleBase / 30.0f * 37.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            gMes->x = 155.0f;
            gMes->y = 140.0f - gMes->scaleBase / 30.0f * 60.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, gMes->alpha);
            }
            gMes->scaleBase += 1.0f;
            if (gMes->time >= 30) {
                for (i = 0.0f; i < len1; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len2; i++) {
                    HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len3; i++) {
                    HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
                }
                gMes->step = 2;
            }
            break;
        case 2:
            gMes->x = 170.0f;
            gMes->y = 145.0f;
            gMes->scaleX = gMes->scaleY = 1.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len4; i++) {
                SprScaleSet(gMes->strGId[3], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[3], i + 1, 0xFF);
                SprAttrReset(gMes->strGId[3], i + 1, HUSPR_ATTR_DISPOFF);
            }
            gMes->step = 3;
            gMes->scaleBase = 0.0f;
            gMes->velY = 0.0f;
            break;
        case 3:
            gMes->x = sindf(gMes->scaleBase) + 170.0f;
            gMes->y = sindf(gMes->velY) + 145.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            gMes->scaleBase += 90.0f;
            gMes->velY += 45.0f;
            if (gMes->scaleBase >= 360.0f) {
                gMes->scaleBase = 0.0f;
            }
            if (gMes->velY >= 360.0f) {
                gMes->velY = 0.0f;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->time >= 51) {
        gMes->stat = GMES_STAT_DONE;
    }
    return ret;
}

// Four winners' names and "WON!".
s32 GMesWinners4Exec(GAMEMES *gMes, Gfx **gfx) {
    char won[] = "WON\xC4 ";
    f32 len1;
    f32 len2;
    f32 len3;
    f32 len4;
    f32 len5;
    f32 i;
    s32 ret;

    len1 = strlen(gMesCharNameTbl[gMes->step]);
    len2 = strlen(gMesCharNameTbl[gMes->angle]);
    len3 = strlen(gMesCharNameTbl[gMes->alphaAngle]);
    len4 = strlen(gMesCharNameTbl[gMes->angleSpeed]);
    len5 = strlen(won);
    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->scaleBase = 5.0f;
    }
    ret = 1;
    switch ((s32)gMes->scaleBase) {
        case 0:
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->step], 1, -1, -1);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->angle], 1, -1, -1);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->alphaAngle], 1, -1, -1);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->angleSpeed], 1, -1, -1);
            GMesStrCreateScale(gMes, won, 1, -1, -1);
            gMes->x = 50.0f;
            gMes->y = 45.0f;
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->alpha = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->x = 260.0f;
            gMes->y = 45.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            gMes->x = 50.0f;
            gMes->y = 200.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, gMes->alpha);
            }
            gMes->x = 260.0f;
            gMes->y = 200.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len4; i++) {
                SprScaleSet(gMes->strGId[3], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[3], i + 1, gMes->alpha);
            }
            for (i = 0.0f; i < len5; i++) {
                SprAttrSet(gMes->strGId[4], i + 1, HUSPR_ATTR_DISPOFF);
            }
            gMes->scaleBase = 1.0f;
            gMes->velY = 0.0f;
            break;
        case 1:
            gMes->x = 50.0f + gMes->velY / 30.0f * 45.0f;
            gMes->y = 45.0f + gMes->velY / 30.0f * 50.0f;
            gMes->scaleX = gMes->scaleY = gMes->velY / 30.0f * 0.5f + 0.5f;
            gMes->alpha += 8;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->x = 260.0f - gMes->velY / 30.0f * 45.0f;
            gMes->y = 45.0f + gMes->velY / 30.0f * 50.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            gMes->x = 50.0f + gMes->velY / 30.0f * 45.0f;
            gMes->y = 200.0f - gMes->velY / 30.0f * 50.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, gMes->alpha);
            }
            gMes->x = 260.0f - gMes->velY / 30.0f * 45.0f;
            gMes->y = 200.0f - gMes->velY / 30.0f * 50.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len4; i++) {
                SprScaleSet(gMes->strGId[3], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[3], i + 1, gMes->alpha);
            }
            gMes->velY += 1.0f;
            if (gMes->time >= 30) {
                for (i = 0.0f; i < len1; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len2; i++) {
                    HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len3; i++) {
                    HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len4; i++) {
                    HuSprAlphaSet(gMes->strGId[3], i + 1, 0xFF);
                }
                gMes->scaleBase = 2.0f;
            }
            break;
        case 2:
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->scaleX = gMes->scaleY = 1.0f;
            SprPosSet(gMes->strGId[4], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len5; i++) {
                SprScaleSet(gMes->strGId[4], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[4], i + 1, 0xFF);
                SprAttrReset(gMes->strGId[4], i + 1, HUSPR_ATTR_DISPOFF);
            }
            gMes->scaleBase = 3.0f;
            gMes->velY = 0.0f;
            break;
        case 3:
            gMes->x = 95.0f - gMes->velY / 10.0f * 15.0f;
            gMes->y = 95.0f - gMes->velY / 10.0f * 10.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            gMes->x = 215.0f + gMes->velY / 10.0f * 15.0f;
            gMes->y = 95.0f - gMes->velY / 10.0f * 10.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            gMes->x = 95.0f - gMes->velY / 10.0f * 15.0f;
            gMes->y = 150.0f + gMes->velY / 10.0f * 10.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            gMes->x = 215.0f + gMes->velY / 10.0f * 15.0f;
            gMes->y = 150.0f + gMes->velY / 10.0f * 10.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            gMes->velY += 1.0f;
            if (gMes->time >= 40) {
                gMes->scaleBase = 4.0f;
                gMes->velY = 0.0f;
                gMes->bobAngle = 0.0f;
            }
            break;
        case 4:
            gMes->x = sindf(gMes->velY) + 160.0f;
            gMes->y = sindf(gMes->bobAngle) + 120.0f;
            SprPosSet(gMes->strGId[4], 0, gMes->x, gMes->y);
            gMes->velY += 90.0f;
            gMes->bobAngle += 45.0f;
            if (gMes->velY >= 360.0f) {
                gMes->velY = 0.0f;
            }
            if (gMes->bobAngle >= 360.0f) {
                gMes->bobAngle = 0.0f;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->time >= 51) {
        gMes->stat = GMES_STAT_DONE;
    }
    return ret;
}

// "GOT ITEM!".
s32 GMesGotItemExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    char *str1 = "GOT";
    char *str2 = "ITEM\xC4";

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 4;
    }
    ret = 1;
    n1 = strlen(str1);
    n2 = strlen(str2);
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, str1, 1, -1, -1);
            GMesStrCreateScale(gMes, str2, 1, -1, -1);
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->x = cosdf(0.0f) * 55.0f + 149.0f;
            gMes->y = sindf(0.0f) * 55.0f + 120.0f;
            gMes->alpha = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->x = cosdf(180.0f) * 55.0f + 149.0f;
            gMes->y = sindf(180.0f) * 55.0f + 120.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, 0);
            }
            omPauseDisableF = 1;
            gMes->step = 1;
            gMes->scaleBase = 0.0f;
            gMes->velY = 180.0f;
            break;
        case 1:
            gMes->scaleBase += 12.0f;
            gMes->velY += 12.0f;
            gMes->scaleY = gMes->scaleX = gMes->scaleX + 0.033333335f;
            gMes->x = cosdf(gMes->scaleBase) * 55.0f + 149.0f;
            gMes->y = sindf(gMes->scaleBase) * 55.0f + 120.0f;
            gMes->alpha += 17;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->x = cosdf(gMes->velY) * 55.0f + 149.0f;
            gMes->y = sindf(gMes->velY) * 55.0f + 120.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            if (gMes->time >= 15) {
                gMes->step = 2;
                gMes->scaleBase = 630.0f;
            }
            break;
        case 2:
            gMes->scaleY = gMes->scaleX = sindf(gMes->scaleBase) * 0.1f + 1.1f;
            gMes->scaleBase += 36.0f;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
            }
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleX);
            }
            if (gMes->time >= 35) {
                for (i = 0; i < n1; i++) {
                    SprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
                for (i = 0; i < n2; i++) {
                    SprScaleSet(gMes->strGId[1], i + 1, 1.0f, 1.0f);
                }
                gMes->step = 3;
            }
            break;
        case 3:
            if (gMes->time >= gMes->maxTime) {
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->time == 1) {
        HuAudFXPlay(0xF0);
    }
    if (gMes->time >= 31) {
        gMes->stat = GMES_STAT_DONE;
    }
    return ret;
}

// A second "GOT ITEM" message with a different mark.
s32 GMesGotItemBExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    s32 n3;
    char *str1 = "GOT";
    char *str2 = "ITEM";
    char *str3 = "\xC3";

    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        gMes->step = 5;
    }
    ret = 1;
    n1 = strlen(str1);
    n2 = strlen(str2);
    n3 = strlen(str3);
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, str1, 1, -1, -1);
            GMesStrCreateScale(gMes, str2, 1, -1, -1);
            GMesStrCreateScale(gMes, str3, 1, -1, -1);
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->x = 99.0f;
            gMes->y = 45.0f;
            gMes->alpha = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->angle = 189;
            gMes->alphaAngle = 195;
            SprPosSet(gMes->strGId[1], 0, gMes->angle, 195);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            SprPosSet(gMes->strGId[2], 0, gMes->angle, gMes->alphaAngle);
            for (i = 0; i < n3; i++) {
                SprAttrSet(gMes->strGId[2], 1, HUSPR_ATTR_DISPOFF);
                SprScaleSet(gMes->strGId[2], i + 1, 1.0f, 1.0f);
                HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
            }
            omPauseDisableF = 1;
            gMes->step = 1;
            gMes->scaleBase = 0.0f;
            break;
        case 1:
            gMes->scaleBase += 12.0f;
            gMes->scaleY = gMes->scaleX = gMes->scaleX + 0.033333335f;
            gMes->x = sindf(gMes->scaleBase) * 20.0f + 94.0f;
            gMes->y += 5.0f;
            gMes->alpha += 17;
            SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->alpha);
            }
            gMes->angle = sindf(gMes->scaleBase) * 20.0f + 194.0f;
            gMes->alphaAngle -= 5;
            SprPosSet(gMes->strGId[1], 0, gMes->angle, gMes->alphaAngle);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->alpha);
            }
            if (gMes->time >= 15) {
                gMes->angle = 330;
                SprPosSet(gMes->strGId[2], 0, 330, gMes->alphaAngle);
                for (i = 0; i < n1; i++) {
                    SprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0; i < n2; i++) {
                    SprScaleSet(gMes->strGId[1], i + 1, 1.0f, 1.0f);
                    HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
                }
                for (i = 0; i < n3; i++) {
                    SprAttrReset(gMes->strGId[2], i + 1, HUSPR_ATTR_DISPOFF);
                    SprScaleSet(gMes->strGId[2], i + 1, 1.0f, 1.0f);
                    HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
                }
                gMes->step = 2;
            }
            break;
        case 2:
            gMes->angle -= 16;
            SprPosSet(gMes->strGId[2], 0, gMes->angle, gMes->alphaAngle);
            if (gMes->time >= 20) {
                gMes->step = 3;
                gMes->scaleBase = 630.0f;
            }
            break;
        case 3:
            gMes->scaleX = sindf(gMes->scaleBase) * 0.5f + 1.5f;
            gMes->scaleBase += 36.0f;
            for (i = 0; i < n3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX, gMes->scaleX);
            }
            if (gMes->time >= 40) {
                for (i = 0; i < n3; i++) {
                    SprScaleSet(gMes->strGId[2], i + 1, 1.0f, 1.0f);
                }
                gMes->step = 4;
            }
            break;
        case 4:
            if (gMes->time >= gMes->maxTime) {
                gMes->step = 5;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->time == 1) {
        HuAudFXPlay(0xF1);
    }
    if (gMes->time >= 31) {
        gMes->stat = GMES_STAT_DONE;
    }
    return ret;
}

// Load the letter sprites a string needs before it is shown, and keep them loaded.
void GMesPreload(const void *str, s32 flags) {
    u8 *buf = HuMemMemoryAllocPerm(0x200);
    u8 *p = buf;

    HuWinStrConvert(buf, str);
    while (*p != 0) {
        GMesCharSprGet(p, flags);
        if (p[1] >= 0x80 && p[1] <= 0x81) {
            p++;
        }
        p++;
    }
    gMesSprKeepF = 1;
    HuMemMemoryFreePerm(buf);
}
