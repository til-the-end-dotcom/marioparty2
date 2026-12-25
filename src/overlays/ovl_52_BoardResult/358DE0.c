/*
 * The end of the last turn: the stars are counted, the three bonus stars are given out and the winner is called. A
 * Koopa Troopa runs in and calls for help, then the ending of the board follows (overlay 4F or 50); the Mini-Game
 * Stadium goes to the results at once.
 * Mario Party 3 has the same scene (overlay boardresult).
 */
#include "common.h"
#include "rom.h"
#include "types.h"
#include "game/board.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"

#define DEG2RAD(deg) ((deg) * (M_PI / 180.0))
// open a message window and wait until it has been read
#define SHOW_MESSAGE(mes, x, y)                                                          \
    HuWinMesMaxSizeGet(1, boardResult_MesSize, mes);                              \
    win = MBWinBlankCreate(x, y, boardResult_MesSize[0], boardResult_MesSize[1]); \
    HuWinMesSet(win, mes, -1, -1);                                               \
    WAIT_MESSAGE()
#define WAIT_MESSAGE()             \
    MBWinSpinOpen(win);      \
    MBWinAnyInputWait(win);      \
    MBWinSpinClose(win)
// give the bonus star for the highest value of one player field
#define BONUS_STAR(field, mesTable)                                                      \
    for (i = 0, j = -100000; i < 4; i++) {                                               \
        if (j < gPlayers[i].field) {                                                     \
            j = gPlayers[i].field;                                                       \
        }                                                                                \
    }                                                                                    \
    for (i = 0, y = 0; i < 4; i++) {                                                     \
        if (gPlayers[i].field == j) {                                                    \
            flags[i] = 1;                                                                \
            y++;                                                                         \
        } else {                                                                         \
            flags[i] = 0;                                                                \
        }                                                                                \
    }                                                                                    \
    {                                                                                    \
        s32 mesIds[4] = mesTable;                                                        \
                                                                                         \
        for (i = 0, j = 0; i < 4; i++) {                                                 \
            if (flags[i] != 0) {                                                         \
                HuWinInsertMesSizeSet(mbCharNameMesTbl[gPlayers[i].character], j++);       \
            }                                                                            \
        }                                                                                \
        HuWinMesMaxSizeGet(1, boardResult_MesSize, mesIds[y - 1]);                \
        win = MBWinBlankCreate(30, 42, boardResult_MesSize[0], boardResult_MesSize[1]); \
        for (i = 0, j = 0; i < 4; i++) {                                                 \
            if (flags[i] != 0) {                                                         \
                timer[j] = i;                                                            \
                HuWinInsertMesSet(win, mbCharNameMesTbl[gPlayers[i].character], j++);  \
            }                                                                            \
        }                                                                                \
        HuWinMesSet(win, mesIds[y - 1], -1, -1);                                 \
        WAIT_MESSAGE();                                                                  \
        if (y == 1) {                                                                    \
            MBTweenTurnCreate(timer[0], &boardResult_FrontPos, 1, NULL);          \
            MBTweenMoveCreate(timer[0], &boardResult_FrontPos, 30, NULL);         \
            MBMotionShiftSetQuick(gPlayers[timer[0]].player_obj, 6, 2);                    \
            HuPrcSleep(30);                                                              \
            MBTweenTurnCreate(timer[0], &Hu3DCameraCur->pos, 1, NULL);              \
        }                                                                                \
        if (y != 4) {                                                                    \
            boardResult_StarsGive(y, flags);                                      \
        }                                                                                \
        if (y == 1) {                                                                    \
            MBTweenTurnCreate(timer[0], &boardResult_PlayerPos[timer[0]], 10, NULL); \
            MBTweenMoveCreate(timer[0], &boardResult_PlayerPos[timer[0]], 30, NULL); \
            MBMotionShiftSetQuick(gPlayers[timer[0]].player_obj, 6, 2);                    \
            HuPrcSleep(30);                                                              \
            MBTweenTurnCreate(timer[0], &Hu3DCameraCur->pos, 10, NULL);             \
            MBMotionShiftSetQuick(gPlayers[timer[0]].player_obj, 3, 2);                    \
        }                                                                                \
    }
#define MINIGAME_STAR_MESSAGES {0x5F9, 0x5FA, 0x5FB, 0x5FC}
#define COIN_STAR_MESSAGES {0x5FE, 0x5FF, 0x600, 0x601}
#define HAPPENING_STAR_MESSAGES {0x603, 0x604, 0x605, 0x606}

typedef struct BoardResultMotions {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 file;
} BoardResultMotions;

typedef struct ObjBobArgs {
    /* 0x00 */ Object *obj;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 amplitude;
    /* 0x0C */ f32 base;
} ObjBobArgs;

extern GAMEMES boardResult_WinnerMes; // text for the winner as sprites
extern omObjData *boardResult_NumberObjs[]; // objects of the numbers
extern s32 boardResult_NumberGroup[4]; // numbers above the players
extern s32 boardResult_NumberAnim; // picture of the digits
extern MBTrail *boardResult_StarEffects[]; // effects around the stars
extern u16 boardResult_ExitF; // the screen ends
extern s32 boardResult_UnusedModel; // never created, only removed
extern omObjData *boardResult_UnusedObj; // never created, only removed
extern s32 boardResult_BackTbl[]; // background of each board
extern Vec boardResult_PlayerPos[]; // places of the players
extern Vec boardResult_FrontPos; // place in front of the players for a winner
extern Vec boardResult_GuidePos; // place of the guide
extern s32 *boardResult_PlayerMotionTbl[]; // motions of each character
extern s8 boardResult_StarSePan[]; // from which side the sound comes
extern char *boardResult_WinnerText[]; // text for the winner
extern s16 boardResult_WinnerTextPos[]; // place of this text
extern s32 boardResult_GuideFile[]; // toad in the costume of each board
extern BoardResultMotions boardResult_GuideMotions[]; // motions of the guides
extern s32 boardResult_KoopaMotions[]; // motions of the Koopa Troopa
extern s32 boardResult_KoopaFace[]; // face of the Koopa Troopa
extern u16 boardResult_PlayerRunCount[]; // how many points each player runs to
extern Vec *boardResult_PlayerRunPos[]; // these points
extern Vec boardResult_KoopaStartPos; // where the Koopa Troopa starts
extern Vec boardResult_KoopaGoalPos; // where the Koopa Troopa runs
extern s32 boardResult_KoopaMesTbl[]; // message of each board
extern u8 boardResult_BoardNo; // the board
extern Object *boardResult_GuideObj; // the guide
extern Object *boardResult_KoopaObj; // the Koopa Troopa
extern Object *boardResult_StarModels[]; // the stars
extern s32 boardResult_CoinModels[4]; // the coins, one for each player
extern s16 boardResult_MesSize[]; // size of the message window

void boardResult_CoinNumberKill(void);
void boardResult_StarNumberKill(void);
void boardResult_CameraKill(void);
void boardResult_StarsGive(s32 count, u8 *flags);
void boardResult_Main(void);
void boardResult_QuitCheck(omObjData *obj);
void boardResult_ModelInit(void);
void boardResult_ModelKill(void);
void boardResult_KoopaScene(void);
void boardResult_WinnerScene(void);
void boardResult_CameraInit(void);
void boardResult_CupMain(void);

// Overlay entry: the bonus stars and the winner.
void boardResult_OvlEntry(void) {
    boardResult_BoardNo = GwSystem.current_board_index;
    omInitObjMan(80, 80);
    omSysObjInit();
    HmfSprInit(10);
    boardResult_CameraInit();
    boardResult_ModelInit();
    MBBackLoad(boardResult_BackTbl[boardResult_BoardNo]);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HuWinInit();
    omAddPrcObj(boardResult_Main, 0x300, 0x4000, 0);
    omAddObj(0x1000, 0, 0, -1, boardResult_QuitCheck);
}

// Creates the big text for the winner.
void boardResult_WinnerTextCreate(void) {
    s32 mes = GMesStrCreateFirst(&boardResult_WinnerMes, boardResult_WinnerText[0], 0, -1, -1);
    s32 i;

    SprPosSet(boardResult_WinnerMes.strGId[mes], 0, boardResult_WinnerTextPos[0], boardResult_WinnerTextPos[1]);
    for (i = 1; i < 19; i++) {
        SprScaleSet(boardResult_WinnerMes.strGId[mes], i, 1.0f, 2.0f);
    }
}

// Removes it.
void boardResult_WinnerTextKill(void) {
    GMesKillAllSpr(&boardResult_WinnerMes);
}

// Text that the tables of this overlay point to
const char boardResult_Str_YOU_ARE_THE_WINNER[] = "YOU ARE THE WINNER";

// Lets a number grow and shrink.
void boardResult_NumberMain(omObjData *obj) {
    f32 s;
    s32 i;
    s32 *slot;

    s = sinf(obj->rot.x * (M_PI / 180.0)) * 0.3f + 1.0;
    for (i = 0; i < obj->work[1]; i++) {
        slot = boardResult_NumberGroup;
        SprScaleSet(slot[obj->work[0]], i, s, s);
    }
    obj->rot.x += 30.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Shows the number of coins over each player.
void boardResult_CoinNumberCreate(void) {
    s32 d[3];
    Vec pos;
    Vec2f scr;
    void *data;
    s32 i;
    s32 j;
    s32 n;
    s32 c;

    data = DataRead(0xA00D5);
    boardResult_NumberAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        boardResult_NumberGroup[i] = SprCreate(3, 5);
        c = gPlayers[i].coins;
        if (c >= 100) {
            n = 3;
            d[0] = c / 100;
            c -= d[0] * 100;
            d[1] = c / 10;
            c -= d[1] * 10;
            d[2] = c;
        } else if (c >= 10) {
            n = 2;
            c %= 100;
            d[0] = c / 10;
            c -= d[0] * 10;
            d[1] = c;
        } else {
            n = 1;
            d[0] = c;
        }
        for (j = 0; j < n; j++) {
            SprAnimSet(boardResult_NumberGroup[i], j, boardResult_NumberAnim, 0);
            HuSprAnmModeSet(boardResult_NumberGroup[i], j, HUSPR_ANM_FRAMES);
            HuSprAnmSet(boardResult_NumberGroup[i], j, d[j], 0);
            SprPrioSet(boardResult_NumberGroup[i], j, 0x4790);
            SprAttrSet(boardResult_NumberGroup[i], j, HUSPR_ATTR_XLU);
            HuSprColorSet(boardResult_NumberGroup[i], j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = gPlayers[i].player_obj->coords.x;
                pos.y = gPlayers[i].player_obj->coords.y + 300.0f;
                pos.z = gPlayers[i].player_obj->coords.z;
                MBCamera3Dto2D(&pos, &scr);
                SprPosSet(boardResult_NumberGroup[i], 0, scr.x - (n - 1) * 7, scr.y);
            } else {
                SprPosSet(boardResult_NumberGroup[i], j, j * 14, 0);
            }
        }
        c = gPlayers[i].coins;
        for (j = 0; j < 4; j++) {
            if (j != i && c < gPlayers[j].coins) {
                c = gPlayers[j].coins;
            }
        }
        if (c == gPlayers[i].coins) {
            boardResult_NumberObjs[i] = omAddObj(0x1000, 0, 0, -1, boardResult_NumberMain);
            boardResult_NumberObjs[i]->work[0] = i;
            boardResult_NumberObjs[i]->work[1] = n;
            boardResult_NumberObjs[i]->rot.x = 0.0f;
        }
    }
}

// Removes the numbers of coins.
void boardResult_CoinNumberKill(void) {
    s32 i = 0;
    omObjData **objs = boardResult_NumberObjs;
    s32 *slots = boardResult_NumberGroup;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i]);
    }
    SprAnimKill(boardResult_NumberAnim);
    HuPrcVSleep();
}

// Shows the number of stars over each player.
void boardResult_StarNumberCreate(void) {
    s32 d[2];
    Vec pos;
    Vec2f scr;
    void *data;
    s32 i;
    s32 j;
    s32 n;
    s32 c;

    data = DataRead(0xA00D5);
    boardResult_NumberAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        boardResult_NumberGroup[i] = SprCreate(2, 5);
        c = gPlayers[i].stars;
        if (c >= 10) {
            n = 2;
            c %= 100;
            d[0] = c / 10;
            c -= d[0] * 10;
            d[1] = c;
        } else {
            n = 1;
            d[0] = c;
        }
        for (j = 0; j < n; j++) {
            SprAnimSet(boardResult_NumberGroup[i], j, boardResult_NumberAnim, 0);
            HuSprAnmModeSet(boardResult_NumberGroup[i], j, HUSPR_ANM_FRAMES);
            HuSprAnmSet(boardResult_NumberGroup[i], j, d[j], 0);
            SprPrioSet(boardResult_NumberGroup[i], j, 0x4790);
            SprAttrSet(boardResult_NumberGroup[i], j, HUSPR_ATTR_XLU);
            HuSprColorSet(boardResult_NumberGroup[i], j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = gPlayers[i].player_obj->coords.x;
                pos.y = gPlayers[i].player_obj->coords.y + 300.0f;
                pos.z = gPlayers[i].player_obj->coords.z;
                MBCamera3Dto2D(&pos, &scr);
                SprPosSet(boardResult_NumberGroup[i], 0, scr.x - (n - 1) * 7, scr.y);
            } else {
                SprPosSet(boardResult_NumberGroup[i], j, j * 14, 0);
            }
        }
        c = gPlayers[i].stars;
        for (j = 0; j < 4; j++) {
            if (j != i && c < gPlayers[j].stars) {
                c = gPlayers[j].stars;
            }
        }
        if (c == gPlayers[i].stars) {
            boardResult_NumberObjs[i] = omAddObj(0x1000, 0, 0, -1, boardResult_NumberMain);
            boardResult_NumberObjs[i]->work[0] = i;
            boardResult_NumberObjs[i]->work[1] = n;
            boardResult_NumberObjs[i]->rot.x = 0.0f;
        }
    }
}

// Removes the numbers of stars.
void boardResult_StarNumberKill(void) {
    s32 i = 0;
    omObjData **objs = boardResult_NumberObjs;
    s32 *slots = boardResult_NumberGroup;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i]);
    }
    SprAnimKill(boardResult_NumberAnim);
    HuPrcVSleep();
}

// The stars fall to the players that won them.
void boardResult_StarsGive(s32 count, u8 *flags) {
    s16 seIds[4] = {0x34A, 0x34A, 0x34A, 0x34A};
    s32 seCount = 0;
    s32 y;
    s32 i;
    s32 frame;
    s16 se;

    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            mbBoardData.data[10 + i]++;
            MBMotionShiftSetQuick(gPlayers[i].player_obj, 5, 0);
            se = HuAudFXPlay(seIds[seCount++]);
            if (count != 1) {
                HuSndSePanSet(se, boardResult_StarSePan[i]);
            }
            boardResult_StarEffects[i] = MBTrailCreate(boardResult_StarModels[i], 1);
            for (frame = 0, y = 800; y >= 250; y -= 15, frame++) {
                MBModelDispOn(boardResult_StarModels[i]);
                HuVecCopyXYZ(&boardResult_StarModels[i]->coords, gPlayers[i].player_obj->coords.x, y + gPlayers[i].player_obj->coords.y, gPlayers[i].player_obj->coords.z - 50.0f);
                boardResult_StarModels[i]->rot.x = sinf(DEG2RAD(y * 2 - 160));
                boardResult_StarModels[i]->rot.z = cosf(DEG2RAD(y * 2 - 160));
                if (frame == 9) {
                    se = CharFXPlayPlayer(0x103, i);
                    if (count != 1) {
                        HuSndSePanSet(se, boardResult_StarSePan[i]);
                    }
                }
                HuPrcVSleep();
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            MBTrailStop(boardResult_StarEffects[i]);
            boardResult_StarEffects[i] = NULL;
        }
    }
    for (y = 0; y < 4; y++) {
        if (flags[y] != 0) {
            MBModelMotionWait(gPlayers[y].player_obj);
        }
    }
    HuPrcSleep(10);
    do {
        for (i = 0; i < 4; i++) {
            boardResult_StarModels[i]->scale.x -= 0.1f;
            boardResult_StarModels[i]->scale.y -= 0.1f;
            boardResult_StarModels[i]->scale.z -= 0.1f;
            boardResult_StarModels[i]->coords.y -= 20.0f;
        }
        HuPrcVSleep();
    } while (!(boardResult_StarModels[0]->scale.x <= 0.05f));
    for (i = 0; i < 4; i++) {
        MBModelDispOff(boardResult_StarModels[i]);
        HuVecCopyXYZ(&boardResult_StarModels[i]->scale, 0.75f, 0.75f, 0.75f);
    }
    for (y = 0; y < 4; y++) {
        if (flags[y] != 0) {
            MBMotionShiftSetQuick(gPlayers[y].player_obj, 3, 2);
        }
    }
}

// Gives the three bonus stars and shows the winner.
void boardResult_Main(void) {
    s32 timer[4];
    s32 order[4];
    s32 score[4];
    s32 rank[4];
    u8 state[4];
    u8 count[4];
    u8 flags[4];
    s32 mes;
    s32 y;
    s32 i;
    s32 j;
    s32 n;
    s16 win;
    s32 shown = FALSE;
    s16 alpha;

    for (i = 0; i < 4; i++) {
        mbBoardData.data[10 + i] = 0;
    }
    InitFadeIn(2, 16);
    HuPrcSleep(16);
    PlayMusic(15);
    HuPrcSleep(10);
    mes = 0x5F5;
    if (boardResult_BoardNo == 6) {
        mes = 0x6C4;
    }
    SHOW_MESSAGE(mes, 30, 42);
    if (boardResult_BoardNo != 6) {
        for (j = 0; j < 4; j++) {
            order[j] = gPlayers[j].stars;
            flags[j] = 0;
            for (i = 0; i < 4; i++) {
                if (i != j && gPlayers[j].stars < gPlayers[i].stars) {
                    flags[j] = 1;
                }
            }
        }
        for (j = 0; j < 4; j++) {
            if (flags[j] != 0) {
                MBMotionShiftSetQuick(gPlayers[j].player_obj, 4, 0);
            }
        }
        for (j = 0; j < 4; j++) {
        }
        HuAudFXPlay(0x348);
        HuAudFXPlay(0x34A);
        for (j = 0; j < 4; j++) {
            if (order[j] > 0) {
                boardResult_StarEffects[j] = MBTrailCreate(boardResult_StarModels[j], 1);
            }
        }
        for (y = 200; y < 800; y += 15) {
            for (j = 0; j < 4; j++) {
                if (order[j] > 0) {
                    MBModelDispOn(boardResult_StarModels[j]);
                    HuVecCopyXYZ(&boardResult_StarModels[j]->coords, gPlayers[j].player_obj->coords.x, y + gPlayers[j].player_obj->coords.y, gPlayers[j].player_obj->coords.z);
                    boardResult_StarModels[j]->rot.x = sinf(DEG2RAD(y * 2));
                    boardResult_StarModels[j]->rot.z = cosf(DEG2RAD(y * 2));
                }
            }
            HuPrcVSleep();
            if (y == 350) {
                boardResult_StarNumberCreate();
            }
        }
        for (j = 0; j < 4; j++) {
            if (order[j] > 0) {
                MBTrailStop(boardResult_StarEffects[j]);
                boardResult_StarEffects[j] = NULL;
            }
        }
        MBPlayerButtonWait();
        boardResult_StarNumberKill();
        for (i = 0; i < 4; i++) {
            if (flags[i] != 0) {
                MBMotionShiftSetQuick(gPlayers[i].player_obj, 3, 2);
            }
        }
        SHOW_MESSAGE(0x5F6, 30, 42);
    }
    HuAudFXPlay(0x349);
    alpha = 255;
    y = 200;
    i = 0;
    do {
        for (j = 0; j < 4; j++) {
            Hu3DModelAttrChange(boardResult_CoinModels[j], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(boardResult_CoinModels[j], gPlayers[j].player_obj->coords.x, y + gPlayers[j].player_obj->coords.y, gPlayers[j].player_obj->coords.z);
            Hu3DModelRotSet(boardResult_CoinModels[j], 0.0f, i, 0.0f);
            if (j == 0) {
                Hu3DModelTPLvlSet(boardResult_CoinModels[0], alpha);
            }
        }
        if (y >= 310 && shown != TRUE) {
            boardResult_CoinNumberCreate();
            shown = TRUE;
        }
        if (y >= 310) {
            alpha -= 42;
            if (alpha < 0) {
                alpha = 0;
            }
        }
        HuPrcVSleep();
        y += 12;
        i += 44;
    } while (y < 382);
    for (j = 0; j < 4; j++) {
        Hu3DModelAttrChange(boardResult_CoinModels[j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    MBPlayerButtonWait();
    boardResult_CoinNumberKill();
    if (_CheckFlag(FLAG_BONUS_STARS) && boardResult_BoardNo != 6) {
        SHOW_MESSAGE(0x5F7, 30, 42);
        SHOW_MESSAGE(0x5F8, 30, 42);
        BONUS_STAR(coins_total, MINIGAME_STAR_MESSAGES);
        SHOW_MESSAGE(0x5FD, 30, 42);
        BONUS_STAR(coins_max, COIN_STAR_MESSAGES);
        SHOW_MESSAGE(0x602, 30, 42);
        BONUS_STAR(happening_spaces_landed_on, HAPPENING_STAR_MESSAGES);
    }
    for (j = 0; j < 4; j++) {
        if (boardResult_BoardNo != 6) {
            score[j] = (gPlayers[j].stars + mbBoardData.data[10 + j]) * 1000 + gPlayers[j].coins;
        } else {
            score[j] = gPlayers[j].coins;
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0, y = 0; j < 4; j++) {
            if (i != j) {
                y += score[i] < score[j];
            }
        }
        rank[i] = y;
    }
    for (i = 0; i < 4; i++) {
        score[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        score[rank[i]]++;
    }
    for (i = 0; i < 4; i++) {
        if (score[i] == 0) {
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (score[i] < 2) {
            continue;
        }
        for (j = 0, y = 0; j < 4; j++) {
            if (rank[j] == i) {
                HuWinInsertMesSizeSet(mbCharNameMesTbl[gPlayers[j].character], y++);
            }
        }
        if (y == 4) {
            mes = 0x60A;
            if (boardResult_BoardNo == 6) {
                mes = 0x6C7;
            }
        } else if (y == 3) {
            mes = 0x609;
            if (boardResult_BoardNo == 6) {
                mes = 0x6C6;
            }
        } else {
            mes = 0x608;
            if (boardResult_BoardNo == 6) {
                mes = 0x6C5;
            }
        }
        HuWinMesMaxSizeGet(1, boardResult_MesSize, mes);
        win = MBWinBlankCreate(30, 42, boardResult_MesSize[0], boardResult_MesSize[1]);
        for (j = 0, y = 0; j < 4; j++) {
            if (rank[j] == i) {
                HuWinInsertMesSet(win, mbCharNameMesTbl[gPlayers[j].character], y++);
            }
        }
        HuWinMesSet(win, mes, -1, -1);
        WAIT_MESSAGE();
        MBDiceInit();
        MBDiceValInit();
        for (j = 0; j < 4; j++) {
            if (rank[j] == i) {
                MBDiceBlockCreate(j);
                MBDiceNumberSprCreate(j);
                state[j] = 1;
            } else {
                state[j] = 0;
            }
            count[j] = 0;
            timer[j] = rand8() % 30 + 5;
        }
        MBDiceTurnOrderSet();
        HuPrcSleep(20);
        while (TRUE) {
            for (j = 0; j < 4; j++) {
                timer[j]--;
                switch (state[j]) {
                    case 1:
                        if ((gPlayers[j].flags & PLAYER_IS_CPU) ? timer[j] <= 0 : HuPadBtnDown[gPlayers[j].port] & A_BUTTON) {
                            state[j] = 2;
                            MBMotionSet(gPlayers[j].player_obj, 2, 0);
                            MBMotionEndShiftSet(gPlayers[j].player_obj, 3, 2);
                        }
                        break;
                    case 2:
                        count[j]++;
                        if (count[j] == 5) {
                            MBDiceBlockHit(j);
                            state[j] = 0;
                        }
                        break;
                }
            }
            for (j = 0; j < 4; j++) {
                if (state[j] != 0) {
                    break;
                }
            }
            if (j == 4) {
                break;
            }
            HuPrcVSleep();
        }
        HuPrcSleep(20);
        for (j = 0; j < 4; j++) {
            state[j] = MBDiceValGet(j);
            order[j] = j;
        }
        for (y = 0; y < 4; y++) {
            for (j = y; j < 4; j++) {
                if (state[y] < state[j]) {
                    timer[0] = state[y];
                    state[y] = state[j];
                    state[j] = timer[0];
                    timer[0] = order[y];
                    order[y] = order[j];
                    order[j] = timer[0];
                }
            }
        }
        if (score[i] == 2 || score[i] == 4) {
            rank[order[1]] = i + 1;
            if (score[i] == 4) {
                rank[order[2]] = i + 2;
                rank[order[3]] = i + 3;
            }
            HuWinInsertMesSizeSet(mbCharNameMesTbl[gPlayers[order[0]].character], 0);
            mes = 0x60B;
            if (boardResult_BoardNo == 6) {
                mes = 0x6C8;
            }
            HuWinMesMaxSizeGet(1, boardResult_MesSize, mes);
            win = MBWinBlankCreate(30, 60, boardResult_MesSize[0], boardResult_MesSize[1]);
            HuWinInsertMesSet(win, mbCharNameMesTbl[gPlayers[order[0]].character], 0);
            HuWinMesSet(win, mes, -1, -1);
            WAIT_MESSAGE();
        } else {
            for (j = 0; j < 3; j++) {
                rank[order[j]] = i + j;
            }
        }
        MBDiceKillAll();
    }
    if (boardResult_BoardNo == 6) {
        HuPrcSleep(25);
        mes = 0x6C9;
    } else {
        HuPrcSleep(55);
        mes = 0x607;
    }
    SHOW_MESSAGE(mes, 40, 70);
    for (j = 0; j < 4; j++) {
        if (rank[j] == 0) {
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        mbBoardData.data[rank[i]] = i;
    }
    if (boardResult_BoardNo != 6) {
        j = 0;
        while (TRUE) {
            n = 0;
            for (i = 0; i < 4; i++) {
                n += MBModelTurnStep(gPlayers[i].player_obj, &boardResult_GuideObj->coords, 8.0f) != 0;
            }
            if (j == 8) {
                n += MBModelTurnStep(boardResult_GuideObj, &gPlayers[2].player_obj->coords, 6.0f) != 0;
            } else {
                j++;
            }
            if (n == 5) {
                break;
            }
            HuPrcVSleep();
        }
    }
    HuPrcSleep(15);
    mes = 0x60C;
    if (boardResult_BoardNo == 6) {
        mes = 0x6CA;
    }
    SHOW_MESSAGE(mes, 40, 70);
    if (boardResult_BoardNo != 6) {
        boardResult_KoopaScene();
    } else {
        boardResult_WinnerScene();
    }
    boardResult_ExitF = 1;
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Leaves to the ending or the results.
void boardResult_Exit(omObjData *obj) {
    if (WipeStatGet() == 0) {
        boardResult_CameraKill();
        boardResult_ModelKill();
        HuWinAllKill();
        if (boardResult_BoardNo == 6) {
            boardResult_WinnerTextKill();
        }
        if (omSysExitReq != 0) {
            omOvlReturnEx(1);
        } else {
            switch (GwSystem.current_board_index) {
                case 0:
                case 1:
                case 3:
                    omOvlGotoEx(OVL_BOARD_ENDING1, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3);
                    break;
                case 2:
                case 4:
                case 5:
                    omOvlGotoEx(OVL_BOARD_ENDING2, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3);
                    break;
                case 6:
                    omOvlGotoEx(OVL_BOARD_RESULT2, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3);
                    break;
            }
            omPauseEnableF = 1;
        }
    }
}

// Leaves when the scene ends.
void boardResult_QuitCheck(omObjData *obj) {
    if (omSysExitReq != 0 || boardResult_ExitF != 0) {
        obj->func = boardResult_Exit;
    }
}

// Loads the figures.
void boardResult_ModelInit(void) {
    Vec target;
    s32 i;

    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, boardResult_PlayerMotionTbl[gPlayers[i].character], 2);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        gPlayers[i].player_obj->coords.x = boardResult_PlayerPos[i].x;
        gPlayers[i].player_obj->coords.y = boardResult_PlayerPos[i].y;
        gPlayers[i].player_obj->coords.z = boardResult_PlayerPos[i].z;
        target.x = boardResult_PlayerPos[i].x;
        target.y = boardResult_PlayerPos[i].y;
        target.z = boardResult_PlayerPos[i].z + 500.0f;
        gPlayers[i].flags |= 2;
        MBVecDirGet(&gPlayers[i].player_obj->coords, &target, &gPlayers[i].player_obj->rot);
    }
    boardResult_GuideObj = MBModelFileCreate(boardResult_GuideFile[boardResult_BoardNo], 13, 0.8f, 0.8f, &boardResult_GuideMotions[boardResult_BoardNo].count);
    MBMotionSet(boardResult_GuideObj, 0, 2);
    boardResult_GuideObj->coords.x = boardResult_GuidePos.x;
    boardResult_GuideObj->coords.y = boardResult_GuidePos.y;
    boardResult_GuideObj->coords.z = boardResult_GuidePos.z;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 2900.0f;
    MBVecDirGet(&boardResult_GuideObj->coords, &target, &boardResult_GuideObj->rot);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            boardResult_StarModels[0] = MBModelCreate(0x19, NULL);
            MBModelDispOff(boardResult_StarModels[0]);
            boardResult_CoinModels[0] = MBCoinModelCreate();
            Hu3DModelColorChangeInit(boardResult_CoinModels[0]);
            Hu3DModelAttrChange(boardResult_CoinModels[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        } else {
            boardResult_StarModels[i] = MBModelLinkCreate(boardResult_StarModels[0]);
            MBModelDispOff(boardResult_StarModels[i]);
            boardResult_CoinModels[i] = Hu3DModelLink(boardResult_CoinModels[0]);
        }
        HuVecCopyXYZ(&boardResult_StarModels[i]->coords, gPlayers[i].player_obj->coords.x, gPlayers[i].player_obj->coords.y + 200.0f, gPlayers[i].player_obj->coords.z);
        HuVecCopyXYZ(&boardResult_StarModels[i]->scale, 0.75f, 0.75f, 0.75f);
        boardResult_StarModels[i]->rot.x = 0.0f;
        boardResult_StarModels[i]->rot.z = 1.0f;
        Hu3DModelPosSet(boardResult_CoinModels[i], gPlayers[i].player_obj->coords.x, gPlayers[i].player_obj->coords.y + 200.0f, gPlayers[i].player_obj->coords.z);
        Hu3DModelScaleSet(boardResult_CoinModels[i], 0.2f, 0.2f, 0.2f);
        Hu3DModelRotSet(boardResult_CoinModels[i], 0.0f, 0.0f, 0.0f);
    }
}

// Removes the figures.
void boardResult_ModelKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    MBCameraProcKill();
    MBModelKill(boardResult_GuideObj);
    for (i = 0; i < 4; i++) {
        MBModelKill(boardResult_StarModels[i]);
        Hu3DModelKill(boardResult_CoinModels[i]);
        if (boardResult_NumberObjs[i] != NULL) {
            omDelObj(boardResult_NumberObjs[i]);
        }
        if (boardResult_StarEffects[i] != NULL) {
            MBTrailStop(boardResult_StarEffects[i]);
        }
    }
    if (boardResult_UnusedModel != -1) {
        Hu3DModelKill(boardResult_UnusedModel);
        boardResult_UnusedModel = -1;
    }
    if (boardResult_UnusedObj != NULL) {
        omDelObj(boardResult_UnusedObj);
        boardResult_UnusedObj = NULL;
    }
    MBMotionEndShiftClose();
}

// Sets up the camera and the background.
void boardResult_CameraInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
}

// Removes the background.
void boardResult_CameraKill(void) {
    MBBackKill();
    MBBackClose();
}

// A Koopa Troopa runs in and calls for help, and all players run out.
void boardResult_KoopaScene(void) {
    Vec target;
    MBModelPath *moves[4];
    s32 frame;
    s32 i;
    u16 arrived;
    s32 win;

    boardResult_KoopaObj = MBModelFileCreate(0x800A3, 13, 1.0f, 1.3f, boardResult_KoopaMotions);
    MBGuideFaceCreate(boardResult_KoopaObj, 2, 6, boardResult_KoopaFace[0]);
    MBModelTempAllocFree(boardResult_KoopaObj);
    frame = 0;
    boardResult_KoopaObj->coords.x = boardResult_KoopaStartPos.x;
    boardResult_KoopaObj->coords.y = boardResult_KoopaStartPos.y;
    boardResult_KoopaObj->coords.z = boardResult_KoopaStartPos.z;
    HuPrcSleep(10);
    MBMotionSet(boardResult_KoopaObj, 7, 2);
    while (!MBModelMoveStepKeep(boardResult_KoopaObj, &boardResult_KoopaGoalPos, 20.0f)) {
        for (i = 0; i < 4; i++) {
            MBModelTurnStep(gPlayers[i].player_obj, &boardResult_KoopaObj->coords, 5.0f);
        }
        MBModelTurnStep(boardResult_GuideObj, &boardResult_KoopaObj->coords, 8.0f);
        HuPrcVSleep();
        frame++;
        if (frame == 16) {
            HuWinMesMaxSizeGet(1, boardResult_MesSize, boardResult_KoopaMesTbl[boardResult_BoardNo]);
            win = MBWinBlankCreate(72, 50, boardResult_MesSize[0], boardResult_MesSize[1]);
            HuWinMesSet(win, boardResult_KoopaMesTbl[boardResult_BoardNo], -1, -1);
            HuAudFXPlay(0xE6);
        }
    }
    MBMotionShiftSet(boardResult_KoopaObj, 8, 0, 10, 2);
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 2050.0f;
    while (!MBModelTurnStep(boardResult_KoopaObj, &target, 8.0f)) {
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    MBWinSpinClose(win);
    HuAudSeqFadeOut(120);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSet(gPlayers[i].player_obj, 7, 0, 5, 2);
        moves[i] = MBModelPathCreate(gPlayers[i].player_obj, 15.0f, boardResult_PlayerRunCount[i], boardResult_PlayerRunPos[i]);
    }
    for (frame = 0;; frame++) {
        for (arrived = 0, i = 0; i < 4; i++) {
            if (MBModelPathStep(moves[i])) {
                arrived++;
            }
        }
        if (arrived == 4) {
            break;
        }
        MBModelTurnStep(boardResult_KoopaObj, &gPlayers[0].player_obj->coords, 6.0f);
        MBModelTurnStep(boardResult_GuideObj, &gPlayers[0].player_obj->coords, 6.0f);
        HuPrcVSleep();
        if (frame == 40) {
            InitFadeOut(2, 20);
        }
        if (frame == 60) {
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        HuMemMemoryFreePerm(moves[i]);
    }
    HuPrcSleep(20);
}

// Mini-Game Stadium: the winner steps forward and the cup comes down.
void boardResult_WinnerScene(void) {
    omObjData *cupObj;
    omObjData *beamObj;
    Object *player;
    void *data;
    s16 anim;
    s32 win;
    s32 i;
    s32 j;

    data = DataRead(0xA01ED);
    anim = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    player = gPlayers[mbBoardData.data[0]].player_obj;
    cupObj = omAddObj(500, 1, 0, -1, NULL);
    cupObj->model[0] = ModelRead3(0xA0251, 0x6A9);
    omSetTra(cupObj, player->coords.x, 600.0f, player->coords.z);
    cupObj->rot.x = cupObj->rot.z = 0.0f;
    omSetSca(cupObj, 1.0f, 1.0f, 1.0f);
    beamObj = omAddObj(500, 2, 0, -1, NULL);
    beamObj->model[1] = HmfSprModelCreate((void *) -1, 0x68D, 8);
    HmfSprData[beamObj->model[1]].texture = anim;
    HmfSprAttrChange(beamObj->model[1], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
    beamObj->model[0] = HmfSprData[beamObj->model[1]].model;
    HmfModelObjAttrSet(beamObj->model[0], 0x20000000, 0x20000000);
    HmfSprColorSet(beamObj->model[1], 250, 255, 255);
    HmfSprAlphaSet(beamObj->model[1], 0x90);
    omSetSca(beamObj, 0.0f, 0.0f, 1.0f);
    beamObj->rot.y = beamObj->rot.x = beamObj->rot.z = 0.0f;
    HuWinInsertMesSizeSet(mbCharNameMesTbl[gPlayers[mbBoardData.data[0]].character], 0);
    HuWinMesMaxSizeGet(1, boardResult_MesSize, 0x6CB);
    win = MBWinBlankCreate(40, 45, boardResult_MesSize[0], boardResult_MesSize[1]);
    HuWinInsertMesSet(win, mbCharNameMesTbl[gPlayers[mbBoardData.data[0]].character], 0);
    HuWinMesSet(win, 0x6CB, -1, -1);
    WAIT_MESSAGE();
    MBPlayerEyeMotionSet(&gPlayers[mbBoardData.data[0]], 12);
    MBMotionShiftSet(player, 8, 0, 4, 0);
    HuPrcSleep(34);
    MBMotionShiftSet(player, -1, 0, 4, 0);
    HuAudSeqFadeOut(60);
    while (!MBModelTurnStep(player, &boardResult_FrontPos, 10.0f)) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(player, 6, 0, 4, 2);
    while (!MBModelMoveStepKeep(player, &boardResult_FrontPos, 15.0f)) {
        HuPrcVSleep();
    }
    cupObj->trans.x = player->coords.x;
    cupObj->trans.z = player->coords.z;
    while (!MBModelTurnStep(player, &Hu3DCameraCur->pos, 10.0f)) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(player, -1, 0, 4, 0);
    for (j = 0, i = 0; i < 60; i++) {
        if (++j == 10) {
            PlayMusic(16);
        }
        cupObj->trans.y += -6.1666665f;
        HuPrcVSleep();
    }
    omSetTra(beamObj, cupObj->trans.x - 20.0f, cupObj->trans.y + 80.0f, cupObj->trans.z + 30.0f);
    Hu3DModelAttrChange(beamObj->model[0], HU3D_ATTR_DISPOFF, 0);
    for (i = 0; i < 10; i++) {
        if (i < 5) {
            beamObj->scale.y = beamObj->scale.x = beamObj->scale.x + 0.2f;
        } else {
            beamObj->scale.y = beamObj->scale.x = beamObj->scale.x - 0.2f;
        }
        HuPrcVSleep();
    }
    HmfSprKill(beamObj->model[1]);
    omDelObj(beamObj);
    omAddPrcObj(boardResult_CupMain, 0x5010, 0x2000, 0)->user_data = cupObj;
    MBPlayerEyeMotionSet(&gPlayers[mbBoardData.data[0]], 12);
    MBMotionShiftSet(player, 5, 0, 4, 0);
    CharVoicePlay(boardResult_PlayerMotionTbl[gPlayers[mbBoardData.data[0]].character][6]);
    HuPrcSleep(94);
    boardResult_WinnerTextCreate();
    HuPrcSleep(60);
    for (i = 0; i < 4; i++) {
        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
            break;
        }
    }
    if (i != 4) {
        for (j = 0; j < 90; j++) {
            for (i = 0; i < 4; i++) {
                if (!(gPlayers[i].flags & PLAYER_IS_CPU) && (HuPadBtnDown[gPlayers[i].port] & (A_BUTTON | B_BUTTON))) {
                    break;
                }
            }
            if (i != 4) {
                break;
            }
            HuPrcVSleep();
        }
    }
    InitFadeOut(0, 20);
    HuPrcSleep(20);
}

// The cup turns and floats up and down.
void boardResult_CupMain(void) {
    omObjData *obj = HuPrcCurrentGet()->user_data;
    f32 angle = 180.0f;

    while (TRUE) {
        obj->rot.y += 4.0f;
        if (obj->rot.y >= 360.0f) {
            obj->rot.y -= 360.0f;
        }
        obj->trans.y = sindf(angle) * 10.0f + 230.0f;
        angle += 10.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();
    }
}
