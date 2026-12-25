/*
 * Quick Draw Corks, the duel of Western Land.
 *
 * The two players walk apart. After the signal the first one to press the button shoots and wins; a
 * player who presses too early loses (DRAW_...).
 *
 * Every duel begins the same way: the player who started it chooses the opponent and the bet, and the
 * host explains the rules. Main runs this as one long process, starts other processes, and waits until
 * they set the signal. Without a board (isPractice) there is no choice and no bet.
 */
#include "common.h"
#include "rom.h"
#include "game/board.h"
#include "game/duel.h"
#include "game/gamemes.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

/* state of the draw */
enum {
    DRAW_WAITS = 0,
    DRAW_TIME_UP = 1, /* nobody fired */
    DRAW_CHALLENGER_EARLY = 2, /* the challenger fired too early */
    DRAW_CHALLENGER_FIRED = 3,
    DRAW_OPPONENT_EARLY = 4, /* the opponent fired too early */
    DRAW_OPPONENT_FIRED = 5
};

/* kinds of messages */
enum {
    MESSAGE_SIGNAL = 0, /* stays until the signal is set */
    MESSAGE_START_BUTTON = 1, /* stays until START is pressed */
    MESSAGE_A_BUTTON = 2, /* stays until A is pressed, then sets the signal */
    MESSAGE_A_BUTTON_ONLY = 3, /* stays until A is pressed, without the signal */
    MESSAGE_PLAIN = 4,
    MESSAGE_BET = 5, /* with the number of coins */
    MESSAGE_CLOSE = 6, /* the function returns instead of ending the process */
    MESSAGE_WINNER = 7 /* with the winner and the coins */
};

/* tumbleweed that rolls through the scene */
typedef struct TumbleWork {
    /* 0x00 */ s32 active;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 startX;
    /* 0x0C */ f32 endX;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s32 count;
} TumbleWork;

/* player who has fired, in time or too early */
typedef struct ShooterWork {
    /* 0x00 */ s32 player;
    /* 0x04 */ s32 time;
} ShooterWork;

/* waits for the A button of the two duelists */
typedef struct DrawWork {
    /* 0x00 */ s32 time;
    /* 0x04 */ s32 delay[2];
} DrawWork;

/* cork that flies from the popgun of the shooter to the other player and bounces off */
typedef struct CorkWork {
    /* 0x00 */ s32 falling;
    /* 0x04 */ f32 speedX;
    /* 0x08 */ f32 speedY;
    /* 0x0C */ s32 player;
    /* 0x10 */ s16 bounces;
} CorkWork;

extern s32 desertDuel_comKey; // button that the computer player presses in the menu
extern s32 desertDuel_timer; // frames until the next tumbleweed; frames of the jump at the start
extern omObjData *desertDuel_tumbleweedTimerObj; // object that sends the tumbleweeds
extern s32 desertDuel_isPractice; // the duel is played without the board and without a bet
extern Object *desertDuel_hostParachute; // parachute on which the host comes down
extern s32 desertDuel_isTakingPart[]; // the player can be part of the duel
extern s32 desertDuel_playerNum; // number of players in isTakingPart
extern s32 desertDuel_signal; // set by a process when it has finished
extern s32 desertDuel_challenger; // player who started the duel
extern s32 desertDuel_opponent; // player who was challenged
extern s32 desertDuel_panelPlayers[]; // player of each place on the screen
extern s32 desertDuel_bet; // coins that both players bet
extern s32 desertDuel_drawState; // state of the draw (DRAW_...)
extern s32 desertDuel_isMissShown; // the host stops the duel after an early shot
extern omObjData *desertDuel_tumbleweedObj; // object of the tumbleweed
extern u8 desertDuel_startPlayer; // player whose turn it was, never read
extern s32 desertDuel_stepNo; // next entry in stepPos
extern s32 desertDuel_winner; // number of the winner, -1 a draw
extern s32 desertDuel_missCounts[2]; // how often each player fired too early
extern s32 desertDuel_isDrawTime; // the sign for firing has been given
extern s32 desertDuel_message; // number of the message
extern s32 desertDuel_messageX; // x of the message window
extern s32 desertDuel_messageY; // y of the message window
extern s32 desertDuel_messageType; // kind of text in the message and how it is closed
extern s32 desertDuel_missNum; // number of players who fired too early once
extern s32 desertDuel_missPlayers[]; // players who fired too early
extern s16 desertDuel_missTexts[]; // texts "MISS" on the screen
extern s32 desertDuel_minBet; // lowest bet
extern s32 desertDuel_turn; // current turn of the game
extern s32 desertDuel_maxBet; // highest bet
extern s16 desertDuel_bounceSound; // sound of the cork that hits the ground
extern s16 desertDuel_hitSound; // sound after the cork has hit the loser, -1 none
extern Object *desertDuel_host; // the host of the duel
extern s32 desertDuel_lastPanelMove; // number of the movement of the panels, 6 also moves the coins
extern PanelMove desertDuel_panelMoves[]; // places of the player panels before and after each movement
extern s32 desertDuel_hostIdleFile; // file of the standing motion of the host
extern s32 desertDuel_hostScoldFile; // file of the motion with which the host scolds a player
extern Vec desertDuel_hostWaitPos; // place where the host waits during the duel
extern Vec desertDuel_stepPos[]; // places of the players while they walk away from each other
extern s16 desertDuel_unusedFlag; // set to 0 and never read

extern s32 *desertDuel_playerMotions[]; // motions of each character
extern Vec desertDuel_hostStartPos; // place where the host lands
extern Vec desertDuel_hostRulePos[]; // place from which the host explains the rules
extern Vec desertDuel_opponentStartPos; // place of the opponent at the start
extern Vec desertDuel_readyPos[]; // places of the two players back to back

void desertDuel_Main(void);
void desertDuel_TumbleweedTimerMain(omObjData *obj);
void desertDuel_FadeOut(omObjData *obj);
void desertDuel_ParachuteShrinkMain(omObjData *obj);
void desertDuel_ShooterMain(omObjData *obj);
void desertDuel_TumbleweedMain(omObjData *obj);
void desertDuel_TumbleweedStart(omObjData *obj);
void desertDuel_CorkShotStart(s32, s32);
void desertDuel_FadeOutWait(omObjData *obj);
void desertDuel_ComKeyStart(s32 cursor, s32 target, s32 mode);
void desertDuel_DrawMain(omObjData *obj);
void desertDuel_CorkShotMain(omObjData *obj);
void desertDuel_StepMain(void);
void desertDuel_MissShow(void);
void desertDuel_MessageShow(void);
void desertDuel_ShooterTurn(void);
void desertDuel_ShooterCreate(void);
s32 desertDuel_PadGet(void);
s32 desertDuel_ComKeyGet(void);
void desertDuel_Init(void);
void desertDuel_GameObjProc(void);
void desertDuel_TumbleweedCreate(void);

void desertDuel_PanelMoveMain(omObjData *obj);
void desertDuel_ComKeyMain(omObjData *obj);
void desertDuel_ExitWait(omObjData *obj);
void desertDuel_ParachuteShrinkStart(void);
void desertDuel_PanelMoveStart(s32 index);
void desertDuel_OpponentChoose(void);
void desertDuel_TumbleweedTimerCreate(void);
void desertDuel_BetChoose(void);
void desertDuel_RuleShow(void);
void desertDuel_DrawStart(void);
void desertDuel_CountdownMain(void);
void desertDuel_ExitStart(void);
void desertDuel_MissTextPulse(void);

// Starts the duel.
void desertDuel_OvlEntry(void) {
    omInitObjMan(30, 10);
    omSysObjInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    desertDuel_Init();
    HuWinInit();
    MBStatusInit();
    MBStatusColorSet(0, gPlayers[0].player_space_color);
    MBStatusColorSet(1, gPlayers[1].player_space_color);
    MBStatusColorSet(2, gPlayers[2].player_space_color);
    MBStatusColorSet(3, gPlayers[3].player_space_color);
    MBStatusDispSideSet(0, 1);
    MBStatusDispSideSet(1, 1);
    MBStatusDispSideSet(2, 1);
    MBStatusDispSideSet(3, 1);
    omAddPrcObj(desertDuel_GameObjProc, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, desertDuel_ExitWait);
    desertDuel_unusedFlag = 0;
    desertDuel_TumbleweedCreate();
    desertDuel_lastPanelMove = 0;
    GMesPreload((const s16 *)"\x82\x60\x82\x61\x82\x62\x81\x49", 1);
    GMesPreload((const s16 *)"\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58", 1);
}

// Sets the start values of the duel.
void desertDuel_Init(void) {
    s32 mask;
    s32 i;

    MgFloorObjNum = 0;
    MgPlayerNum = 0;
    MgObjNum = 0;
    desertDuel_startPlayer = GwSystem.current_player_index;
    desertDuel_opponent = -1;
    desertDuel_winner = 0;
    for (i = 0; i < 2; i++) {
        desertDuel_missCounts[i] = 0;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        desertDuel_isTakingPart[i] = 0;
    }
    desertDuel_missNum = 0;
    desertDuel_isPractice = 0;
    if (_CheckFlag(FLAG_BOARD_GAME) == 0) {
        desertDuel_isPractice = 1;
    }
    mask = mbBoardData.duelPlayerMask;
    if (_CheckFlag(FLAG_DEBUG_MENU)) {
        if (HuPadBtn[0] & A_BUTTON) {
            mask = 1;
            desertDuel_isPractice = 0;
        }
        if (HuPadBtn[0] & B_BUTTON) {
            mask = 1;
            desertDuel_isPractice = 1;
        }
    }
    desertDuel_challenger = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        desertDuel_challenger++;
    }
    desertDuel_playerNum = 1;
    desertDuel_isTakingPart[i] = 1;
    mask = mbBoardData.duelRivalMask;
    if (_CheckFlag(FLAG_DEBUG_MENU)) {
        if (HuPadBtn[0] & A_BUTTON) {
            mask = 14;
        }
        if (HuPadBtn[0] & B_BUTTON) {
            mask = 2;
        }
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        if ((mask >> i) & 1) {
            desertDuel_playerNum++;
            desertDuel_isTakingPart[i] = 1;
        }
    }
    if (desertDuel_playerNum == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (desertDuel_isTakingPart[i] == 1 && i != desertDuel_challenger) {
                desertDuel_opponent = i;
                break;
            }
        }
    }
    desertDuel_turn = GwSystem.current_turn;
}

// Leaves the duel when the end is reached.
void desertDuel_ExitWait(omObjData *obj) {
    if (omSysExitReq != 0) {
        MBBackKill();
        MBBackClose();
        MBMotionEndShiftClose();
        GMesGlyphKill();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Sets the start position and the lens of the camera.
void desertDuel_CameraInit(void) {
    Vec eye;
    Vec at;
    Vec up;

    eye.x = 0.0f;
    eye.y = 150.0f;
    eye.z = 1300.0f;
    at.x = at.z = 0.0f;
    at.y = 100.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DCamSetPositionOrientation(0, &eye, &at, &up);
    Hu3DCamUpdateMtx(0);
}

// Process of the duel.
void desertDuel_GameObjProc(void) {
    desertDuel_Main();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The duel: opponent, bet, rules, fight and winner.
void desertDuel_Main(void) {
    MBModelPath *moves[4];
    s16 hooks[MAX_PLAYERS];
    Vec pos[2];
    s32 files[4] = { 3, 0x800A7, 0x800AC, 0x800AA };
    s32 isOver;
    s32 kind;
    s16 voice;
    s32 character;
    u32 theme;
    u16 done;
    s32 i;

    MBBackLoad(3);
    MBCameraNearFarSet(80.0f, 8000.0f);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (desertDuel_isTakingPart[i] != 0) {
            character = gPlayers[i].character;
            MBPlayerModelCreate(i, desertDuel_playerMotions[character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 1, 0);
            gPlayers[i].player_obj->coords.x = -1000.0f;
            gPlayers[i].player_obj->coords.y = 0.0f;
            gPlayers[i].player_obj->coords.z = 700.0f;
            gPlayers[i].flags |= 2;
            MBModelTempAllocFree(gPlayers[i].player_obj);
            hooks[i] = ModelRead3(0xA0191, 0x689);
            MBModelHookSet(gPlayers[i].player_obj, "item_hook", hooks[i]);
        }
    }
    desertDuel_host = MBModelFileCreate(0x800A6, 13, 1.0f, 1.0f, files);
    MBGuideFaceCreate(desertDuel_host, 1, 11, desertDuel_hostIdleFile);
    desertDuel_host->coords.x = desertDuel_hostStartPos.x;
    desertDuel_host->coords.y = 0.0f;
    desertDuel_host->coords.z = desertDuel_hostStartPos.z;
    MBVecDirGet(&desertDuel_host->coords, &desertDuel_hostStartPos, &desertDuel_host->rot);
    if (desertDuel_isPractice == 0) {
        desertDuel_host->velocity.x = desertDuel_hostStartPos.y;
        desertDuel_host->velocity.y = 7.5f;
        desertDuel_host->velocity.z = 0.0f;
        desertDuel_hostParachute = MBModelFileCreate(0xA019D, 13, 1.0f, 1.0f, NULL);
        desertDuel_hostParachute->coords.x = desertDuel_hostStartPos.x;
        desertDuel_hostParachute->coords.y = 0.0f;
        desertDuel_hostParachute->coords.z = desertDuel_hostStartPos.z;
        desertDuel_hostParachute->velocity.x = desertDuel_hostStartPos.y;
        desertDuel_hostParachute->velocity.y = 7.5f;
        desertDuel_hostParachute->velocity.z = 0.0f;
    }
    PlayMusic(37);
    InitFadeIn(0, 16);
    if (desertDuel_isPractice == 0) {
        for (desertDuel_timer = 0;; desertDuel_timer++) {
            desertDuel_hostParachute->velocity.x = desertDuel_host->velocity.x;
            desertDuel_host->velocity.x -= desertDuel_host->velocity.y;
            if (desertDuel_host->velocity.x <= desertDuel_host->coords.y) {
                desertDuel_host->velocity.x = desertDuel_host->coords.y;
                break;
            }
            if (desertDuel_timer == 1) {
                desertDuel_TumbleweedStart(desertDuel_tumbleweedObj);
            }
            HuPrcVSleep();
        }
        desertDuel_ParachuteShrinkStart();
        kind = (desertDuel_playerNum == 4) ? 0 : -1;
        if (desertDuel_playerNum == 3) {
            kind = 6;
        }
        if (kind != -1) {
            desertDuel_PanelMoveStart(kind);
            WAIT_UNTIL(desertDuel_signal != 0);
            HuAudFXPlay(232);
            omAddPrcObj(desertDuel_OpponentChoose, 0x12, 0, 0);
            desertDuel_signal = 0;
            WAIT_UNTIL(desertDuel_signal != 0);
            desertDuel_PanelMoveStart(1);
            WAIT_UNTIL(desertDuel_signal != 0);
            desertDuel_PanelMoveStart(2);
            WAIT_UNTIL(desertDuel_signal != 0);
        } else {
            desertDuel_PanelMoveStart(7);
            WAIT_UNTIL(desertDuel_signal != 0);
        }
        MBVsSprCreateY(160.0f, 90.0f);
        HuPrcSleep(10);
        desertDuel_lastPanelMove = 6;
        desertDuel_PanelMoveStart(3);
        WAIT_UNTIL(desertDuel_signal != 0);
        omAddPrcObj(desertDuel_BetChoose, 0x12, 0, 0);
        desertDuel_TumbleweedTimerCreate();
        desertDuel_signal = 0;
        WAIT_UNTIL(desertDuel_signal != 0);
        desertDuel_PanelMoveStart(4);
        MBVsSprKill();
        if (desertDuel_isPractice == 0) {
            omDelObj(desertDuel_tumbleweedTimerObj);
        }
        WAIT_UNTIL(desertDuel_signal != 0);
    }
    gPlayers[desertDuel_challenger].player_obj->coords.x = -400.0f;
    gPlayers[desertDuel_opponent].player_obj->coords.x = 400.0f;
    MBMotionShiftSet(gPlayers[desertDuel_challenger].player_obj, 0, 0, 5, 2);
    moves[0] = MBModelPathCreate(gPlayers[desertDuel_challenger].player_obj, 15.0f, 1, desertDuel_stepPos);
    MBMotionShiftSet(gPlayers[desertDuel_opponent].player_obj, 0, 0, 5, 2);
    moves[1] = MBModelPathCreate(gPlayers[desertDuel_opponent].player_obj, 15.0f, 1, &desertDuel_opponentStartPos);
    while (TRUE) {
        done = 0;
        for (i = 0; i < 2; i++) {
            if (MBModelPathStep(moves[i]) != 0) {
                done++;
            }
        }
        if (done == 2) {
            break;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HuMemMemoryFreePerm(moves[i]);
    }
    MBMotionShiftSet(gPlayers[desertDuel_challenger].player_obj, 2, 0, 5, 2);
    MBMotionShiftSet(gPlayers[desertDuel_opponent].player_obj, 2, 0, 5, 2);
    moves[0] = MBModelPathCreate(desertDuel_host, 30.0f, 1, desertDuel_hostRulePos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    desertDuel_host->rot.x = sinf(0.34906584f);
    desertDuel_host->rot.y = 0.0f;
    desertDuel_host->rot.z = cosf(0.34906584f);
    desertDuel_host->omObj1->rot.z = 20.0f;
    HuAudFXPlay(232);
    omAddPrcObj(desertDuel_RuleShow, 0x12, 0, 0);
    desertDuel_signal = 0;
    WAIT_UNTIL(desertDuel_signal != 0);
    desertDuel_host->rot.x = sindf(0.0f);
    desertDuel_host->rot.y = 0.0f;
    desertDuel_host->rot.z = cosdf(desertDuel_host->rot.y);
    desertDuel_host->omObj1->rot.z = 0.0f;
    moves[0] = MBModelPathCreate(desertDuel_host, 30.0f, 1, &desertDuel_hostWaitPos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    isOver = 0;
    desertDuel_host->rot.x = sindf(0.0f);
    desertDuel_host->rot.y = 0.0f;
    desertDuel_host->rot.z = cosdf(desertDuel_host->rot.y);
    HuWinAllKill();
    do {
        desertDuel_isMissShown = 0;
        HuPrcSleep(15);
        HuWinInit();
        desertDuel_message = 0x214;
        desertDuel_messageX = 90;
        desertDuel_messageY = 70;
        desertDuel_messageType = MESSAGE_PLAIN;
        omAddPrcObj(desertDuel_MessageShow, 0x12, 0, 0);
        desertDuel_signal = 0;
        WAIT_UNTIL(desertDuel_signal != 0);
        MBMotionShiftSet(gPlayers[desertDuel_challenger].player_obj, 0, 0, 5, 2);
        MBPlayerEyeMotionSet(&gPlayers[desertDuel_challenger], 11);
        moves[0] = MBModelPathCreate(gPlayers[desertDuel_challenger].player_obj, 5.0f, 1, &desertDuel_readyPos[0]);
        MBMotionShiftSet(gPlayers[desertDuel_opponent].player_obj, 0, 0, 5, 2);
        MBPlayerEyeMotionSet(&gPlayers[desertDuel_opponent], 11);
        moves[1] = MBModelPathCreate(gPlayers[desertDuel_opponent].player_obj, 5.0f, 1, &desertDuel_readyPos[1]);
        while (TRUE) {
            done = 0;
            for (i = 0; i < 2; i++) {
                if (MBModelPathStep(moves[i]) != 0) {
                    done++;
                }
            }
            if (done == 2) {
                break;
            }
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            HuMemMemoryFreePerm(moves[i]);
        }
        MBMotionShiftSet(gPlayers[desertDuel_challenger].player_obj, 2, 0, 5, 2);
        MBMotionShiftSet(gPlayers[desertDuel_opponent].player_obj, 2, 0, 5, 2);
        HuVecCopyXYZ(&pos[0], 0.0f, gPlayers[desertDuel_challenger].player_obj->coords.y, gPlayers[desertDuel_challenger].player_obj->coords.z);
        HuVecCopyXYZ(&pos[1], 0.0f, gPlayers[desertDuel_opponent].player_obj->coords.y, gPlayers[desertDuel_opponent].player_obj->coords.z);
        MBModelTurnCreate(gPlayers[desertDuel_challenger].player_obj, &pos[0], 10);
        MBModelTurnCreate(gPlayers[desertDuel_opponent].player_obj, &pos[1], 10);
        HuPrcSleep(20);
        HuWinAllKill();
        GMesCreate(GMES_MES_START_B);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
        HuPrcSleep(18);
        desertDuel_signal = 0;
        desertDuel_drawState = DRAW_WAITS;
        desertDuel_DrawStart();
        omAddPrcObj(desertDuel_CountdownMain, 0x12, 0, 0);
        WAIT_UNTIL(desertDuel_signal != 0);
        switch (desertDuel_drawState) {
            case DRAW_CHALLENGER_EARLY:
                if (desertDuel_missCounts[0] == 2) {
                    isOver++;
                }
                break;
            case DRAW_OPPONENT_EARLY:
                if (desertDuel_missCounts[1] == 2) {
                    isOver++;
                }
                break;
            case DRAW_CHALLENGER_FIRED:
                desertDuel_winner = desertDuel_challenger;
                isOver++;
                break;
            case DRAW_OPPONENT_FIRED:
                desertDuel_winner = desertDuel_opponent;
                isOver++;
                break;
            case DRAW_TIME_UP:
                desertDuel_winner = -1;
                if (desertDuel_isPractice != 0) {
                    HuAudSeqFadeOut(30);
                    HuPrcSleep(45);
                }
                isOver++;
                break;
        }
    } while (isOver == 0);
    if (desertDuel_isPractice == 0) {
        desertDuel_signal = 0;
        desertDuel_PanelMoveStart(2);
        WAIT_UNTIL(desertDuel_signal != 0);
    }
    if (desertDuel_winner == -1) {
        mbKettouWinner = desertDuel_winner;
        mbKettouLoser = desertDuel_winner;
        if (desertDuel_isPractice == 0) {
            MBMotionShiftSet(desertDuel_host, 2, 0, 5, 0);
            HuPrcSleep(23);
            MBMotionShiftSet(desertDuel_host, 0, 0, 20, 2);
            HuWinInit();
            omPauseDisableF = 1;
            HuAudFXPlay(232);
            desertDuel_message = 0x216;
            desertDuel_messageX = 85;
            desertDuel_messageY = 70;
            desertDuel_messageType = MESSAGE_BET;
            omAddPrcObj(desertDuel_MessageShow, 0x12, 0, 0);
            desertDuel_signal = 0;
            WAIT_UNTIL(desertDuel_signal != 0);
            MBCoinTakeCreate(desertDuel_challenger, desertDuel_bet);
            MBCoinTakeCreateSound(desertDuel_opponent, desertDuel_bet, 0);
            HuAudSeqFadeOut(30);
            HuPrcSleep(30);
        }
        PlayMusic(87);
        GMesCreate(GMES_MES_DRAW);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    } else {
        mbKettouWinner = desertDuel_winner;
        if (desertDuel_winner == desertDuel_challenger) {
            mbKettouLoser = desertDuel_opponent;
        } else {
            mbKettouLoser = desertDuel_challenger;
        }
        MBPlayerEyeMotionSet(&gPlayers[mbKettouLoser], 0);
        MBMotionShiftSet(gPlayers[desertDuel_winner].player_obj, 4, 0, 5, 0);
        MBMotionShiftSet(gPlayers[mbKettouLoser].player_obj, 4, 0, 5, 0);
        HuPrcSleep(55);
        Hu3DModelAttrChange(hooks[desertDuel_winner], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(hooks[mbKettouLoser], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        HuVecCopyXYZ(&pos[0], gCameraList->pos.x, gPlayers[desertDuel_challenger].player_obj->coords.y, gCameraList->pos.z);
        HuVecCopyXYZ(&pos[1], gCameraList->pos.x, gPlayers[desertDuel_challenger].player_obj->coords.y, gCameraList->pos.z);
        MBModelTurnCreate(gPlayers[desertDuel_winner].player_obj, &pos[0], 10);
        MBModelTurnCreate(gPlayers[mbKettouLoser].player_obj, &pos[1], 10);
        HuPrcSleep(20);
        if (desertDuel_isPractice == 0) {
            MBMotionShiftSet(desertDuel_host, 2, 0, 5, 0);
            HuPrcSleep(23);
            MBMotionShiftSet(desertDuel_host, 0, 0, 20, 2);
            HuWinInit();
            omPauseDisableF = 1;
            HuAudFXPlay(232);
            desertDuel_message = 0x215;
            desertDuel_messageX = 90;
            desertDuel_messageY = 70;
            desertDuel_messageType = MESSAGE_WINNER;
            omAddPrcObj(desertDuel_MessageShow, 0x12, 0, 0);
            desertDuel_signal = 0;
            WAIT_UNTIL(desertDuel_signal != 0);
            MBCoinTakeCreate(desertDuel_winner, desertDuel_bet * 2);
            HuAudSeqFadeOut(30);
            if (desertDuel_hitSound != -1) {
                HuAudFXFadeOut(desertDuel_hitSound, 40);
            }
            HuPrcSleep(30);
        }
        PlayMusic(81);
        theme = desertDuel_playerMotions[gPlayers[desertDuel_winner].character][7];
        CharVoicePlayPanPlayer(theme, (desertDuel_winner == desertDuel_challenger) ? 44 : 84, mbKettouWinner);
        MBMotionShiftSet(gPlayers[desertDuel_winner].player_obj, 6, 0, 5, 0);
        MBPlayerEyeMotionSet(&gPlayers[desertDuel_winner], 1);
        voice = CharFXPlayPlayer(252, mbKettouLoser);
        if (mbKettouLoser == desertDuel_challenger) {
            HuAudFXPanSet(voice, 44);
        } else {
            HuAudFXPanSet(voice, 84);
        }
        MBMotionShiftSet(gPlayers[mbKettouLoser].player_obj, 7, 0, 5, 0);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouLoser], 2);
        if (desertDuel_drawState == DRAW_CHALLENGER_EARLY || desertDuel_drawState == DRAW_OPPONENT_EARLY) {
            omAddPrcObj(desertDuel_MissTextPulse, 0x12, 0, 0);
        }
        GMesCreate(GMES_MES_WINNER, gPlayers[desertDuel_winner].character);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    }
    HuPrcSleep(8);
    for (i = 0; i < desertDuel_missNum; i++) {
        gMesData[desertDuel_missTexts[i]].stat |= 2;
    }
    desertDuel_ExitStart();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Starts to shrink the parachute after the host has landed.
void desertDuel_ParachuteShrinkStart(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, desertDuel_ParachuteShrinkMain);
    work = obj->data = HuMemAllocTag(sizeof(ShrinkWork), OM_OBJ_TAG);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

// Turns the parachute over and makes it smaller until it is gone.
void desertDuel_ParachuteShrinkMain(omObjData *obj) {
    ShrinkWork *work = obj->data;

    desertDuel_hostParachute->scale.x += work->scaleSpeed;
    desertDuel_hostParachute->scale.y += work->scaleSpeed;
    desertDuel_hostParachute->scale.z += work->scaleSpeed;
    desertDuel_hostParachute->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        MBModelDispOff(desertDuel_hostParachute);
        omDelObj(obj);
    }
}

// Moves the panels of the players to their places.
void desertDuel_PanelMoveStart(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    desertDuel_signal = 0;
    obj = omAddObj(0x12, 0, 0, -1, desertDuel_PanelMoveMain);
    work = obj->data = HuMemAllocTag(sizeof(PanelWork), OM_OBJ_TAG);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (desertDuel_isTakingPart[i] != 0) {
            status = &mbStatusData[i];
            if (i == desertDuel_challenger) {
                slot = 3;
            } else if (i == desertDuel_opponent) {
                slot = 2;
            } else {
                slot = others;
                desertDuel_panelPlayers[slot] = i;
                others = slot + 1;
            }
            if (desertDuel_panelMoves[index].pos[slot][0] != -1) {
                status->xPos = desertDuel_panelMoves[index].pos[slot][0];
            }
            if (desertDuel_panelMoves[index].pos[slot][1] != -1) {
                status->yPos = desertDuel_panelMoves[index].pos[slot][1];
            }
            MBStatusPosSet(i, status->xPos, status->yPos);
            status->moveFrames = desertDuel_panelMoves[index].time - 1;
            if (desertDuel_panelMoves[index].pos[slot][2] != -1) {
                status->targetX = desertDuel_panelMoves[index].pos[slot][2];
            }
            if (desertDuel_panelMoves[index].pos[slot][3] != -1) {
                status->targetY = desertDuel_panelMoves[index].pos[slot][3];
            }
            status->speedX = status->accelX = 2.0f * (status->targetX - status->xPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
            status->speedY = status->accelY = 2.0f * (status->targetY - status->yPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
        }
    }
    if (desertDuel_lastPanelMove == 6) {
        status = &mbStatusData[desertDuel_challenger];
        mbVsSprVel.x = mbStatusMoveAccel.x = status->accelX;
        mbVsSprVel.y = mbStatusMoveAccel.y = status->accelY;
        mbStatusMoveTime = desertDuel_panelMoves[index].time - 1;
    }
}

// Waits until all panels are in place.
void desertDuel_PanelMoveMain(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (desertDuel_isTakingPart[i] != 0) {
            BoardStatus *status = &mbStatusData[i];

            if (status->moveFrames == 0) {
                status->xPos = status->targetX;
                status->yPos = status->targetY;
                count++;
            }
        }
    }
    if (count == desertDuel_playerNum) {
        desertDuel_signal = 1;
        omDelObj(obj);
    }
}

// Opens a message window.
s16 desertDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed) {
    s16 win;

    win = HuWinCreate(x, y, w, h, arg4, flags);
    HuWinAttrChange(win, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    HuWinMesSpeedSet(win, 0);
    HuWinStub(win);
    HuWinBGTPLvlSet(win, speed);
    if (desertDuel_opponent != -1) {
        HuWinPadMaskSet(win, (1 << gPlayers[desertDuel_challenger].port) | (1 << gPlayers[desertDuel_opponent].port));
    } else {
        HuWinPadMaskSet(win, 1 << gPlayers[desertDuel_challenger].port);
    }
    return win;
}

// The player chooses the opponent.
void desertDuel_OpponentChoose(void) {
    s32 threeRows[3] = { 32, 90, 148 };
    s32 twoRows[2];
    s32 rows[4];
    s16 size[2];
    s16 win;
    s16 sprite;
    s32 *src;
    s32 count;
    s32 cursor;
    s32 keys;
    s32 i;

    twoRows[0] = 59;
    twoRows[1] = 121;
    HuWinMesMaxSizeGet(1, size, 0x212);
    win = desertDuel_WinCreate(70, 178, size[0], size[1], 0, 0, 200);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x212, -1, -1);
    cursor = 0;
    count = desertDuel_playerNum - 1;
    if (desertDuel_playerNum == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < desertDuel_playerNum; i++) {
        rows[i] = *src++;
    }
    sprite = InitEspriteSlot(espFileLoad(66), 1, 1);
    espPosSet(sprite, 184, rows[cursor]);
    espDispOn(sprite);
    if (gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU) {
        desertDuel_ComKeyStart(cursor, 0, CPU_KEY_OPPONENT);
    }
    while (1) {
        keys = desertDuel_PadGet();
        if (gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = desertDuel_ComKeyGet();
        }
        if ((keys & A_BUTTON) && BoardSpaceGet(desertDuel_panelPlayers[cursor], 1)) {
            HuAudFXPlay(2);
            HuWinPauseF = 0;
            desertDuel_signal = 1;
            desertDuel_opponent = desertDuel_panelPlayers[cursor];
            espDispOff(sprite);
            HuWinKill(win);
            omDelPrcObj(NULL);
        }
        if (keys & D_JPAD) {
            HuAudFXPlay(1);
            if (++cursor >= count) {
                cursor = 0;
            }
        }
        if (keys & U_JPAD) {
            HuAudFXPlay(1);
            if (--cursor < 0) {
                cursor = count - 1;
            }
        }
        espPosSet(sprite, 184, rows[cursor]);
        HuWinPauseF = 1;
        HuPrcVSleep();
    }
}

// Starts the timer of the tumbleweed.
void desertDuel_TumbleweedTimerCreate(void) {
    desertDuel_timer = 210;
    desertDuel_tumbleweedTimerObj = omAddObj(0x10, 0, 0, -1, desertDuel_TumbleweedTimerMain);
}

// Lets the tumbleweed roll again after a time.
void desertDuel_TumbleweedTimerMain(omObjData *obj) {
    if (--desertDuel_timer == 0) {
        desertDuel_TumbleweedStart(desertDuel_tumbleweedObj);
        desertDuel_timer = 210;
    }
}

// Loads the tumbleweed.
void desertDuel_TumbleweedCreate(void) {
    omObjData *obj;
    TumbleWork *work;

    obj = omAddObj(0x10, 3, 3, -1, desertDuel_TumbleweedMain);
    obj->model[0] = ModelRead3(0xA019E, 0x699);
    obj->model[1] = ModelRead3(0xD, 0x299);
    work = obj->data = HuMemAllocTag(sizeof(TumbleWork), OM_OBJ_TAG);
    obj->trans.x = 600.0f;
    obj->trans.y = 45.0f;
    obj->trans.z = 1500.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    work->active = 0;
    work->count = 0;
    desertDuel_tumbleweedObj = obj;
}

// Lets the tumbleweed roll.
void desertDuel_TumbleweedStart(omObjData *obj) {
    TumbleWork *work = obj->data;

    work->active = 1;
    work->angle = 0.0f;
    work->count &= 0xFF;
    if (work->count == 0 || (rand8() & 1)) {
        work->startX = 140.0f;
        work->endX = -300.0f;
        work->speed = -13.0f;
    } else {
        work->startX = -140.0f;
        work->endX = 300.0f;
        work->speed = 13.0f;
    }
    obj->trans.x = work->startX * 5.0f;
    obj->trans.y = 45.0f;
    obj->trans.z = 1350.0f;
    work->count++;
}

// Moves the tumbleweed.
void desertDuel_TumbleweedMain(omObjData *obj) {
    TumbleWork *work = obj->data;

    if (work->active != 0) {
        obj->trans.x += work->speed;
        obj->trans.y = 36.0f;
        obj->trans.z = 850.0f;
        work->angle -= work->speed;
        if (work->angle < 0.0f) {
            work->angle += 360.0f;
        }
        omSetRot(obj, 0.0f, 0.0f, work->angle);
        omSetSca(obj, 0.8f, 0.8f, 0.8f);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
        if ((work->speed < 0.0f && obj->trans.x < work->endX) || (work->speed > 0.0f && obj->trans.x > work->endX)) {
            work->active = 0;
        }
    }
}

// The player chooses the bet.
void desertDuel_BetChoose(void) {
    char text[512];
    char header[32];
    s16 size[2];
    s32 minBets[6] = { 1, 5, 10, 20, 30, 50 };
    s32 turnLimits[4] = { 11, 21, 36, 46 };
    char number[8];
    char pad[16]; // spaces in front of the bet, see BET_DRAW
    s16 win;
    s32 ownCoins;
    s32 otherCoins;
    s32 turn;
    s32 kind;
    s32 bet;
    s32 keys;
    s32 len;
    s32 i;
    s32 x;
    s32 y;

    turn = desertDuel_turn;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(desertDuel_challenger)->coins;
    otherCoins = BoardPlayerGet(desertDuel_opponent)->coins;
    desertDuel_maxBet = ownCoins;
    if (ownCoins > otherCoins) {
        desertDuel_maxBet = otherCoins;
    }
    kind++;
    while (desertDuel_maxBet < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    desertDuel_bet = desertDuel_minBet = minBets[kind];
    x = 47;
    y = 46;
    bet = desertDuel_bet;
    sprintf(header, "", bet);
    HuWinInsertMesSizeSet((u32)header, 0);
    HuWinMesMaxSizeGet(1, size, 0x213);
    win = desertDuel_WinCreate(24, 72, size[0], size[1], 0, 0, 200);
    HuWinInsertMesSet(win, (u32)header, 0);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x213, -1, -1);
    HuPrcVSleep();
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS);
    BET_DRAW(win, bet);
    MBWinInputWait(win, desertDuel_challenger);
    MBPlayerCoinAdd(desertDuel_challenger, -desertDuel_bet);
    MBPlayerCoinAdd(desertDuel_opponent, -desertDuel_bet);
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS);
    if (gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU) {
        desertDuel_ComKeyStart(desertDuel_bet, desertDuel_maxBet, CPU_KEY_BET);
    }
    while (1) {
        desertDuel_bet = bet;
        keys = ContBtnDown[gPlayers[desertDuel_challenger].port];
        if (gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = desertDuel_ComKeyGet();
        }
        if (keys & A_BUTTON) {
            HuAudFXPlay(2);
            HuWinPauseF = 0;
            HuWinKill(win);
            desertDuel_signal = 1;
            omDelPrcObj(NULL);
        } else if (keys & U_JPAD) {
            if (gPlayers[desertDuel_challenger].coins > 0 && gPlayers[desertDuel_opponent].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(desertDuel_challenger, -1);
                MBPlayerCoinAdd(desertDuel_opponent, -1);
            }
        } else if (keys & D_JPAD) {
            if (bet > desertDuel_minBet) {
                bet--;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(desertDuel_challenger, 1);
                MBPlayerCoinAdd(desertDuel_opponent, 1);
            }
        } else if (keys & L_JPAD) {
            if (bet - 10 >= desertDuel_minBet) {
                bet -= 10;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(desertDuel_challenger, 10);
                MBPlayerCoinAdd(desertDuel_opponent, 10);
            }
        } else if (keys & R_JPAD) {
            if (gPlayers[desertDuel_challenger].coins >= 10 && gPlayers[desertDuel_opponent].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(desertDuel_challenger, -10);
                MBPlayerCoinAdd(desertDuel_opponent, -10);
            }
        }
        HuPrcVSleep();
    }
}

// Shows the rules.
void desertDuel_RuleShow(void) {
    s16 size[2];
    s16 win;
    s32 pressed;

    HuWinMesMaxSizeGet(1, size, 0x219);
    win = desertDuel_WinCreate(100, 40, size[0], size[1], 0, 0, 200);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x219, -1, -1);
    MBWinPairInputWait(win, desertDuel_challenger, desertDuel_opponent);
    HuWinPauseF = 1;
    if ((gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[desertDuel_opponent].flags & PLAYER_IS_CPU)) {
        desertDuel_ComKeyStart(0, 0, CPU_KEY_START);
    }
    while (1) {
        if ((gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[desertDuel_opponent].flags & PLAYER_IS_CPU)) {
            pressed = desertDuel_ComKeyGet() & START_BUTTON;
        } else {
            pressed = desertDuel_PadGet() & START_BUTTON;
        }
        if (pressed != 0) {
            HuAudFXPlay(2);
            desertDuel_signal = 1;
            HuWinKill(win);
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
}

// Shows a message with a number or a name.
void desertDuel_MessageShow(void) {
    s16 size[2];
    char coins[256];
    char name[256];
    s16 win;

    if (desertDuel_messageType == MESSAGE_BET) {
        sprintf(coins, "%d", desertDuel_bet);
        HuWinInsertMesSizeSet((u32)coins, 0);
    }
    if (desertDuel_messageType == MESSAGE_WINNER) {
        sprintf(coins, "%d", desertDuel_bet);
        sprintf(name, "%c%c", 24, gPlayers[desertDuel_winner].character);
        HuWinInsertMesSizeSet((u32)name, 0);
        HuWinInsertMesSizeSet((u32)coins, 1);
        HuWinInsertMesSizeSet((u32)name, 2);
    }
    HuWinMesMaxSizeGet(1, size, desertDuel_message);
    win = desertDuel_WinCreate(desertDuel_messageX, desertDuel_messageY, size[0], size[1], 0, 0, 200);
    if (desertDuel_messageType == MESSAGE_BET) {
        HuWinInsertMesSet(win, (u32)coins, 0);
    }
    if (desertDuel_messageType == MESSAGE_WINNER) {
        HuWinInsertMesSet(win, (u32)name, 0);
        HuWinInsertMesSet(win, (u32)coins, 1);
        HuWinInsertMesSet(win, (u32)name, 2);
    }
    HuWinMesClear(win);
    HuWinMesSet(win, desertDuel_message, -1, -1);
    MBWinPairInputWait(win, desertDuel_challenger, desertDuel_opponent);
    while (1) {
        switch (desertDuel_messageType) {
            case MESSAGE_SIGNAL:
                if (desertDuel_signal == 1) {
                    HuWinKill(win);
                    omDelPrcObj(NULL);
                }
                break;
            case MESSAGE_START_BUTTON:
                if (desertDuel_PadGet() & START_BUTTON) {
                    desertDuel_signal = 1;
                    HuWinKill(win);
                    omDelPrcObj(NULL);
                }
                break;
            case MESSAGE_A_BUTTON:
                if (desertDuel_PadGet() & A_BUTTON) {
                    desertDuel_signal = 1;
                    HuWinKill(win);
                    omDelPrcObj(NULL);
                }
                break;
            case MESSAGE_A_BUTTON_ONLY:
                if (desertDuel_PadGet() & A_BUTTON) {
                    HuWinKill(win);
                    omDelPrcObj(NULL);
                }
                break;
            case MESSAGE_PLAIN:
            case MESSAGE_BET:
            case MESSAGE_WINNER:
                HuWinKill(win);
                desertDuel_signal = 1;
                omDelPrcObj(NULL);
                break;
            case MESSAGE_CLOSE:
                HuWinKill(win);
                return;
        }
        HuPrcVSleep();
    }
}

// The two players walk apart, step by step.
void desertDuel_StepMain(void) {
    MBModelPath *moves[2];
    s32 done;
    s32 i;

    MBMotionShiftSet(gPlayers[desertDuel_challenger].player_obj, 0, 0, 5, 2);
    moves[0] = MBModelPathCreate(gPlayers[desertDuel_challenger].player_obj, 5.0f, 1, &desertDuel_stepPos[desertDuel_stepNo]);
    desertDuel_stepNo++;
    MBMotionShiftSet(gPlayers[desertDuel_opponent].player_obj, 0, 0, 5, 2);
    moves[1] = MBModelPathCreate(gPlayers[desertDuel_opponent].player_obj, 5.0f, 1, &desertDuel_stepPos[desertDuel_stepNo]);
    desertDuel_stepNo++;
    while (1) {
        done = 0;
        for (i = 0; i < 2; i++) {
            if (MBModelPathStep(moves[i])) {
                done++;
            }
        }
        if (done == 2 || desertDuel_drawState != DRAW_WAITS) {
            break;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HuMemMemoryFreePerm(moves[i]);
    }
    MBMotionShiftSet(gPlayers[desertDuel_challenger].player_obj, 2, 0, 5, 2);
    MBMotionShiftSet(gPlayers[desertDuel_opponent].player_obj, 2, 0, 5, 2);
    omDelPrcObj(NULL);
}

// The wait for the shot begins.
void desertDuel_DrawStart(void) {
    omObjData *obj;
    DrawWork *work;

    obj = omAddObj(0x10, 0, 0, -1, desertDuel_DrawMain);
    work = obj->data = HuMemAllocTag(sizeof(DrawWork), OM_OBJ_TAG);
    work->time = 0;
    desertDuel_signal = 0;
    desertDuel_isDrawTime = 0;
    if (gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU) {
        switch (gPlayers[desertDuel_challenger].cpu_difficulty) {
            case 0:
                work->delay[0] = rand8() % 15 + 16;
                break;
            case 1:
                work->delay[0] = rand8() % 5 + 11;
                break;
            case 2:
                work->delay[0] = rand8() % 8 + 3;
                break;
            case 3:
                work->delay[0] = rand8() % 6 + 2;
                break;
        }
    }
    if (gPlayers[desertDuel_opponent].flags & PLAYER_IS_CPU) {
        switch (gPlayers[desertDuel_opponent].cpu_difficulty) {
            case 0:
                work->delay[1] = rand8() % 15 + 16;
                break;
            case 1:
                work->delay[1] = rand8() % 5 + 11;
                break;
            case 2:
                work->delay[1] = rand8() % 8 + 3;
                break;
            case 3:
                work->delay[1] = rand8() % 6 + 2;
                break;
        }
    }
}

// Checks who fires first. If both fire in the same frame, chance decides.
void desertDuel_DrawMain(omObjData *obj) {
    DrawWork *work = obj->data;
    s32 shots;

    shots = 0;
    if (!(gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU) && (HuPadBtn[gPlayers[desertDuel_challenger].port] & A_BUTTON)) {
        shots++;
        if (desertDuel_isDrawTime == 0) {
            desertDuel_drawState = DRAW_CHALLENGER_EARLY;
        } else {
            desertDuel_drawState = DRAW_CHALLENGER_FIRED;
        }
    }
    if (!(gPlayers[desertDuel_opponent].flags & PLAYER_IS_CPU) && (HuPadBtn[gPlayers[desertDuel_opponent].port] & A_BUTTON)) {
        shots++;
        if (desertDuel_isDrawTime == 0) {
            desertDuel_drawState = DRAW_OPPONENT_EARLY;
        } else {
            desertDuel_drawState = DRAW_OPPONENT_FIRED;
        }
    }
    if (desertDuel_isDrawTime != 0) {
        if (gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU) {
            if (--work->delay[0] == 0) {
                shots++;
                desertDuel_drawState = DRAW_CHALLENGER_FIRED;
            }
        }
        if (gPlayers[desertDuel_opponent].flags & PLAYER_IS_CPU) {
            if (--work->delay[1] == 0) {
                shots++;
                desertDuel_drawState = DRAW_OPPONENT_FIRED;
            }
        }
    }
    if (shots == 2) {
        if (!(rand8() & 1)) {
            if (desertDuel_isDrawTime == 0) {
                desertDuel_drawState = DRAW_CHALLENGER_EARLY;
            } else {
                desertDuel_drawState = DRAW_CHALLENGER_FIRED;
            }
        } else {
            if (desertDuel_isDrawTime == 0) {
                desertDuel_drawState = DRAW_OPPONENT_EARLY;
            } else {
                desertDuel_drawState = DRAW_OPPONENT_FIRED;
            }
        }
    }
    if (shots > 0) {
        if (desertDuel_isDrawTime == 0) {
            omAddPrcObj(desertDuel_MissShow, 0x12, 0, 0);
        }
        omAddPrcObj(desertDuel_ShooterTurn, 0x12, 0, 0);
        desertDuel_ShooterCreate();
        omDelObj(obj);
    }
    if (desertDuel_isDrawTime != 0) {
        if (++work->time >= 900) {
            desertDuel_drawState = DRAW_TIME_UP;
            desertDuel_signal = 1;
            omDelObj(obj);
        }
    }
}

// The count before the shot.
void desertDuel_CountdownMain(void) {
    Vec pos[2];
    omObjData *moveA;
    omObjData *moveB;
    s32 i;
    s32 wait;

    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x52", 160, 56, 1.0, 1.0, 1), 25);
    desertDuel_stepNo = 4;
    HuVecCopyXYZ(&pos[0], -1000.0f, gPlayers[desertDuel_challenger].player_obj->coords.y, gPlayers[desertDuel_challenger].player_obj->coords.z);
    HuVecCopyXYZ(&pos[1], 1000.0f, gPlayers[desertDuel_opponent].player_obj->coords.y, gPlayers[desertDuel_opponent].player_obj->coords.z);
    moveA = MBModelTurnCreate(gPlayers[desertDuel_challenger].player_obj, &pos[0], 10);
    moveB = MBModelTurnCreate(gPlayers[desertDuel_opponent].player_obj, &pos[1], 10);
    for (i = 0; i < 30; i++) {
        if (desertDuel_drawState != DRAW_WAITS) {
            if (i < 10) {
                if (desertDuel_drawState == DRAW_CHALLENGER_EARLY) {
                    omDelObj(moveA);
                }
                if (desertDuel_drawState == DRAW_OPPONENT_EARLY) {
                    omDelObj(moveB);
                }
            }
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x51", 160, 56, 1.0, 1.0, 1), 25);
    omAddPrcObj(desertDuel_StepMain, 0x12, 0, 0);
    for (i = 0; i < 30; i++) {
        if (desertDuel_drawState != DRAW_WAITS) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x50", 160, 56, 1.0, 1.0, 1), 25);
    omAddPrcObj(desertDuel_StepMain, 0x12, 0, 0);
    wait = rand8() % 45 + 30;
    for (i = 0; i < wait; i++) {
        if (desertDuel_drawState != DRAW_WAITS) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(232);
    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x66\x82\x6E\x81\x49", 160, 56, 1.0, 1.0, 1), 45);
    desertDuel_isDrawTime = 1;
    omDelPrcObj(NULL);
}

// Shoots the cork from the popgun of the shooter at the loser.
void desertDuel_CorkShotStart(s32 shooter, s32 loser) {
    f32 distX[6] = { -47.5f, -10.0f, -15.0f, -19.0f, -35.0f, -0.5f };
    f32 height[6] = { 77.5f, 85.0f, 102.0f, 65.0f, 90.0f, 124.0f };
    f32 distZ[6] = { 87.5f, 60.0f, 62.5f, 80.0f, 80.0f, 87.5f };
    omObjData *obj;
    CorkWork *work;
    f32 dir;

    obj = omAddObj(0x10, 3, 3, -1, desertDuel_CorkShotMain);
    obj->model[0] = ModelRead3(0xA0192, 0x699);
    obj->model[1] = ModelRead3(0xD, 0x299);
    work = obj->data = HuMemAllocTag(sizeof(CorkWork), OM_OBJ_TAG);
    obj->trans.x = gPlayers[shooter].player_obj->coords.x - sindf(MBVecAngleGet(&gPlayers[shooter].player_obj->rot)) * distX[gPlayers[shooter].character];
    obj->trans.y = height[gPlayers[shooter].character];
    obj->trans.z = gPlayers[shooter].player_obj->coords.z + cosdf(MBVecAngleGet(&gPlayers[shooter].player_obj->rot)) * distZ[gPlayers[shooter].character];
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    work->player = loser;
    work->bounces = 0;
    dir = gPlayers[loser].player_obj->coords.x - gPlayers[shooter].player_obj->coords.x;
    if (dir > 0.0f) {
        dir = 1.0f;
    } else if (dir < 0.0f) {
        dir = -1.0f;
    } else {
        dir = 0.0f;
    }
    work->speedX = dir * 30.0f;
    work->speedY = 30.0f;
    work->falling = 0;
    Hu3DModelScaleSet(obj->model[1], 0.3f, 0.3f, 0.3f);
    HuAudFXPlay(928);
}

// Moves the cork: it flies to the loser, bounces off and rolls out.
void desertDuel_CorkShotMain(omObjData *obj) {
    s16 sounds[5] = { 929, 930, 930, 931, 932 };
    CorkWork *work = obj->data;
    f32 playerX;
    f32 dist;
    f32 shadowX;

    playerX = gPlayers[work->player].player_obj->coords.x;
    if (work->falling == 0) {
        obj->trans.x += work->speedX;
        dist = obj->trans.x - playerX;
        if (kmc_sqrtf(dist * dist) < 30.0f) {
            HuAudFXPlay(933);
            work->falling = 1;
            work->speedX *= 0.2f;
            MBMotionShiftSet(gPlayers[work->player].player_obj, 5, 0, 5, 0);
            MBPlayerEyeMotionSet(&gPlayers[work->player], 9);
            omVibrate(work->player, 20, 0, 20);
            HuAudSeqFadeOut(45);
            desertDuel_hitSound = HuAudFXPlay(1205);
        }
    }
    if (work->falling == 1) {
        obj->trans.x -= work->speedX;
        obj->trans.y += work->speedY;
        work->speedY -= 2.0;
    }
    shadowX = obj->trans.x + obj->trans.x * -10.0f / 215.0f;
    Hu3DModelPosSet(obj->model[1], shadowX, 0.0f, obj->trans.z + 50.0f);
    if (obj->trans.y <= 0.0f) {
        obj->trans.y = 0.0f;
        work->speedY = -work->speedY * 0.5f;
        work->speedX *= 0.6f;
        if (ABS(work->speedX) >= 0.4f) {
            desertDuel_bounceSound = HuAudFXPlay(sounds[work->bounces]);
            work->bounces++;
        }
        if (ABS(work->speedX) <= 0.2f) {
            omDelObj(obj);
            desertDuel_signal = 1;
        }
    }
}

// The player who fired turns to the other one, also after an early shot.
void desertDuel_ShooterTurn(void) {
    s32 target = 0;
    s32 shooter = 0;
    s32 done;

    if (desertDuel_drawState == DRAW_CHALLENGER_EARLY || desertDuel_drawState == DRAW_CHALLENGER_FIRED) {
        shooter = desertDuel_challenger;
        target = desertDuel_opponent;
    }
    if (desertDuel_drawState == DRAW_OPPONENT_EARLY || desertDuel_drawState == DRAW_OPPONENT_FIRED) {
        shooter = desertDuel_opponent;
        target = desertDuel_challenger;
    }
    MBMotionSet(gPlayers[shooter].player_obj, 3, 0);
    do {
        done = MBModelTurnStep(gPlayers[shooter].player_obj, &gPlayers[target].player_obj->coords, 20.0f);
        HuPrcVSleep();
    } while (done == 0);
    omDelPrcObj(NULL);
}

// Starts the object that lets the player shoot after turning.
void desertDuel_ShooterCreate(void) {
    omObjData *obj;
    ShooterWork *work;

    obj = omAddObj(0x10, 0, 0, -1, desertDuel_ShooterMain);
    work = obj->data = HuMemAllocTag(sizeof(ShooterWork), OM_OBJ_TAG);
    if (desertDuel_drawState == DRAW_CHALLENGER_EARLY || desertDuel_drawState == DRAW_CHALLENGER_FIRED) {
        work->player = desertDuel_challenger;
    }
    if (desertDuel_drawState == DRAW_OPPONENT_EARLY || desertDuel_drawState == DRAW_OPPONENT_FIRED) {
        work->player = desertDuel_opponent;
    }
    work->time = 0;
}

// Shoots the cork at the right moment of the motion; after an early shot the player stands again.
void desertDuel_ShooterMain(omObjData *obj) {
    ShooterWork *work = obj->data;
    s32 opponent;

    work->time += 2;
    Hu3DMotionTimeGet(gPlayers[work->player].player_obj->omObj1->motion[3]);
    if (gPlayers[work->player].player_obj->motionNo == 3 && work->time == 50) {
        if (work->player == desertDuel_challenger) {
            opponent = desertDuel_opponent;
        } else {
            opponent = desertDuel_challenger;
        }
        if (desertDuel_drawState == DRAW_CHALLENGER_FIRED || desertDuel_drawState == DRAW_OPPONENT_FIRED) {
            desertDuel_CorkShotStart(work->player, opponent);
        }
    }
    if (desertDuel_isMissShown == 1) {
        MBMotionShiftSet(gPlayers[work->player].player_obj, 2, 0, 5, 0);
        omDelObj(obj);
    }
}

// Starts the end of the duel.
void desertDuel_ExitStart(void) {
    omAddObj(0x10, 0, 0, -1, desertDuel_FadeOut);
    GMesDelaySet(60);
}

// Fades out after the message.
void desertDuel_FadeOut(omObjData *obj) {
    if (GMesBusyCheck() == 0) {
        InitFadeOut(0, 20);
        if (desertDuel_isPractice != 0) {
            HuAudFXFadeOutAll(20);
        }
        obj->func = desertDuel_FadeOutWait;
    }
}

// Leaves the duel when the fade is over.
void desertDuel_FadeOutWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        MBBackKill();
        MBBackClose();
        MBMotionEndShiftClose();
        GMesGlyphKill();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Shows that a player shot too early.
void desertDuel_MissShow(void) {
    Vec target;
    MBModelPath *move;
    s32 x;

    x = -1;
    MBModelJumpSet(desertDuel_host, 32.0f, -4.0f);
    MBModelJumpWait(desertDuel_host);
    if (desertDuel_drawState == DRAW_CHALLENGER_EARLY) {
        target.x = gPlayers[desertDuel_challenger].player_obj->coords.x;
        target.y = gPlayers[desertDuel_challenger].player_obj->coords.y;
        target.z = gPlayers[desertDuel_challenger].player_obj->coords.z;
    } else {
        target.x = gPlayers[desertDuel_opponent].player_obj->coords.x;
        target.y = gPlayers[desertDuel_opponent].player_obj->coords.y;
        target.z = gPlayers[desertDuel_opponent].player_obj->coords.z;
    }
    move = MBModelPathCreate(desertDuel_host, 30.0f, 1, &target);
    while (1) {
        if (MBModelPathStep(move)) {
            break;
        }
        if (kmc_sqrtf((target.x * target.x - desertDuel_host->coords.x * desertDuel_host->coords.x) + (target.z * target.z - desertDuel_host->coords.z * desertDuel_host->coords.z)) < 350.0f) {
            break;
        }
        HuPrcVSleep();
    }
    HuMemMemoryFreePerm(move);
    MBGuideFaceSet(desertDuel_host, desertDuel_hostScoldFile);
    MBMotionShiftSet(desertDuel_host, 1, 0, 5, 2);
    MBPlayerEyeMotionSet(&gPlayers[desertDuel_challenger], 0);
    MBPlayerEyeMotionSet(&gPlayers[desertDuel_opponent], 0);
    MBModelJumpSet(desertDuel_host, 32.0f, -4.0f);
    HuPrcSleep(3);
    HuAudFXPlay(934);
    MBModelJumpWait(desertDuel_host);
    desertDuel_isMissShown = 1;
    HuAudFXPlay(935);
    HuWinInit();
    omPauseDisableF = 1;
    switch (desertDuel_drawState) {
        case DRAW_CHALLENGER_EARLY:
            if (desertDuel_missCounts[0] == 0) {
                desertDuel_message = 0x217;
                desertDuel_messageX = 90;
                desertDuel_messageY = 70;
                desertDuel_messageType = MESSAGE_CLOSE;
                desertDuel_MessageShow();
                x = 64;
                desertDuel_missPlayers[desertDuel_missNum] = desertDuel_challenger;
            } else {
                desertDuel_message = 0x218;
                desertDuel_messageX = 90;
                desertDuel_messageY = 70;
                desertDuel_messageType = MESSAGE_CLOSE;
                desertDuel_MessageShow();
                desertDuel_winner = desertDuel_opponent;
            }
            desertDuel_missCounts[0]++;
            break;
        case DRAW_OPPONENT_EARLY:
            if (desertDuel_missCounts[1] == 0) {
                desertDuel_message = 0x217;
                desertDuel_messageX = 90;
                desertDuel_messageY = 70;
                desertDuel_messageType = MESSAGE_CLOSE;
                desertDuel_MessageShow();
                x = 256;
                desertDuel_missPlayers[desertDuel_missNum] = desertDuel_opponent;
            } else {
                desertDuel_message = 0x218;
                desertDuel_messageX = 90;
                desertDuel_messageY = 70;
                desertDuel_messageType = MESSAGE_CLOSE;
                desertDuel_MessageShow();
                desertDuel_winner = desertDuel_challenger;
            }
            desertDuel_missCounts[1]++;
            break;
    }
    if (x != -1) {
        desertDuel_missTexts[desertDuel_missNum] = GMesCreate(GMES_MES_TEXT, "\x82\x6C\x82\x68\x82\x72\x82\x72", x, 64, 1.0, 1.0, 0);
        GMesDurationSet(desertDuel_missTexts[desertDuel_missNum], -1);
        desertDuel_missNum++;
    }
    MBGuideFaceSet(desertDuel_host, desertDuel_hostIdleFile);
    MBMotionShiftSet(desertDuel_host, 0, 0, 5, 2);
    move = MBModelPathCreate(desertDuel_host, 30.0f, 1, &desertDuel_hostWaitPos);
    while (MBModelPathStep(move) == 0) {
        HuPrcVSleep();
    }
    HuMemMemoryFreePerm(move);
    desertDuel_host->rot.x = sindf(0.0f);
    desertDuel_host->rot.y = 0.0f;
    desertDuel_host->rot.z = cosdf(0.0f);
    desertDuel_signal = 1;
    HuWinAllKill();
    if (x == -1 && desertDuel_isPractice != 0) {
        HuAudSeqFadeOut(60);
    }
    omDelPrcObj(NULL);
}

// Buttons of the players of the duel.
s32 desertDuel_PadGet(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[desertDuel_challenger].flags & PLAYER_IS_CPU)) {
        keys = ContBtnDown[gPlayers[desertDuel_challenger].port];
    }
    if (desertDuel_opponent != -1 && keys == 0) {
        if (!(gPlayers[desertDuel_opponent].flags & PLAYER_IS_CPU)) {
            keys = ContBtnDown[gPlayers[desertDuel_opponent].port];
        }
    }
    return keys;
}

// Makes the text of a miss bigger and smaller.
void desertDuel_MissTextPulse(void) {
    GAMEMES *mes;
    f32 scaleX;
    f32 scaleY;
    s32 i;

    if (desertDuel_missNum == 0) {
        omDelPrcObj(NULL);
    }
    for (i = 0; i < desertDuel_missNum; i++) {
        if (desertDuel_missPlayers[i] != desertDuel_winner) {
            break;
        }
    }
    mes = &gMesData[desertDuel_missTexts[i]];
    scaleX = mes->scaleX;
    scaleY = mes->scaleY;
    while (1) {
        while (scaleX >= 0.8f) {
            for (i = 0; i < mes->step; i++) {
                SprScaleSet(mes->strGId[0], i + 1, scaleX, scaleY);
            }
            scaleX -= 0.05f;
            scaleY -= 0.05f;
            HuPrcVSleep();
        }
        while (scaleX <= 1.2f) {
            for (i = 0; i < mes->step; i++) {
                SprScaleSet(mes->strGId[0], i + 1, scaleX, scaleY);
            }
            scaleX += 0.05f;
            scaleY += 0.05f;
            HuPrcVSleep();
        }
    }
}

// Computer: chooses the richest opponent.
s32 desertDuel_RichestChoose(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < desertDuel_playerNum - 1; i++) {
        if (MBPlayerRankGet(desertDuel_panelPlayers[i]) == 0 && gPlayers[desertDuel_panelPlayers[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < desertDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(desertDuel_panelPlayers[i]) == 1 && gPlayers[desertDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < desertDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(desertDuel_panelPlayers[i]) == 2 && gPlayers[desertDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < desertDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(desertDuel_panelPlayers[i]) == 3 && gPlayers[desertDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

// Starts the button presses of the computer.
void desertDuel_ComKeyStart(s32 cursor, s32 target, s32 mode) {
    s32 slots[4];
    s32 leaders[4];
    s32 betTable[32] = {
        -1, 1, 3, 2, 3, 3, 3, 3,
        0, 1, -1, 1, 1, 2, 1, 2,
        0, 1, 0, 1, -1, 1, 1, 2,
        0, 0, 0, 1, 0, 1, -1, -1
    };
    s32 betRange[4] = { 10, 20, 20, 9 };
    s32 betBase[4] = { 90, 60, 20, 1 };
    omObjData *obj;
    CpuKeyWork *work;
    s32 count;
    s32 i;
    s16 ownStars;
    s16 otherStars;

    obj = omAddObj(0x10, 0, 0, -1, desertDuel_ComKeyMain);
    work = obj->data = HuMemAllocTag(sizeof(CpuKeyWork), OM_OBJ_TAG);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    desertDuel_comKey = 0;
    if (mode == CPU_KEY_OPPONENT) {
        if (gPlayers[desertDuel_challenger].coins >= 20) {
            count = 0;
            for (i = 0; i < desertDuel_playerNum - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < desertDuel_playerNum - 1; i++) {
                if (MBPlayerRankGet(desertDuel_panelPlayers[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < desertDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(desertDuel_panelPlayers[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < desertDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(desertDuel_panelPlayers[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < desertDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(desertDuel_panelPlayers[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < desertDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(desertDuel_panelPlayers[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < desertDuel_playerNum - 1; i++) {
                if (leaders[i] != 0 && gPlayers[desertDuel_panelPlayers[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < desertDuel_playerNum - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[desertDuel_panelPlayers[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = desertDuel_RichestChoose();
            }
        } else {
            work->target = desertDuel_RichestChoose();
        }
    }
    if (mode == CPU_KEY_BET) {
        i = MBPlayerRankGet(desertDuel_challenger) * 8;
        i += MBPlayerRankGet(desertDuel_opponent) * 2;
        ownStars = gPlayers[desertDuel_challenger].stars;
        count = ownStars;
        otherStars = gPlayers[desertDuel_opponent].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * desertDuel_maxBet / 100;
        if (work->target < desertDuel_minBet) {
            work->target = desertDuel_minBet;
        }
    }
}

// Presses the buttons for the computer. While it sets the bet it presses up for every difference below
// 10, also if the bet is too high, so that the last test (down) is never reached.
void desertDuel_ComKeyMain(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    desertDuel_comKey = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
        case CPU_KEY_START:
            if (work->timer >= 30) {
                desertDuel_comKey = START_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_A:
            if (work->timer >= 30) {
                desertDuel_comKey = A_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_OPPONENT:
            if (work->cursor == work->target) {
                desertDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor < work->target) {
                desertDuel_comKey = D_JPAD;
                work->cursor++;
                work->timer = 0;
            } else if (work->cursor > work->target) {
                desertDuel_comKey = U_JPAD;
                work->cursor--;
                work->timer = 0;
            }
            break;
        case CPU_KEY_BET:
            work->cursor = desertDuel_bet;
            if (work->cursor == work->target) {
                desertDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor - work->target >= 10) {
                desertDuel_comKey = L_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target <= -10) {
                desertDuel_comKey = R_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target < 10) {
                desertDuel_comKey = U_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target > -10) {
                desertDuel_comKey = D_JPAD;
                work->timer = 0;
            }
            break;
    }
}

// Button that the computer presses now.
s32 desertDuel_ComKeyGet(void) {
    return desertDuel_comKey;
}
