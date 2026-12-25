/*
 * Time Bomb, the duel of Space Land.
 *
 * The players have to stop a clock that they cannot see after a given number of seconds. The one who
 * is closer wins.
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
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

/* state of the duel */
enum {
    MATCH_RUNS = 0,
    MATCH_DRAW = 1,
    MATCH_CHALLENGER_WINS = 2,
    MATCH_OPPONENT_WINS = 3
};

/* kinds of messages */
enum {
    MESSAGE_RULES = 1, /* stays until START is pressed */
    MESSAGE_BET = 2, /* with the number of coins */
    MESSAGE_WINNER = 3, /* with the winner and the coins */
    MESSAGE_SECONDS = 4 /* with the seconds after which the clock has to be stopped */
};

/* bomb that floats up and down */
typedef struct FloatWork {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 accel;
    /* 0x08 */ s32 index;
} FloatWork;

/* bomb that swells and explodes */
typedef struct ExplosionWork {
    /* 0x00 */ f32 modelScale;
    /* 0x04 */ f32 effectScale;
    /* 0x08 */ s32 time;
    /* 0x0C */ s32 index;
    /* 0x10 */ f32 objScale;
} ExplosionWork;

typedef struct TimerWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 time;
} TimerWork;

extern s32 spaceDuel_comKey; // button that the computer player presses in the menu
extern s32 spaceDuel_stopTimes[2]; // frame in which each player stopped the clock, -1 not yet, 1000 not in time
extern s32 spaceDuel_opponent; // player who was challenged
extern s32 spaceDuel_challenger; // player who started the duel
extern s32 spaceDuel_isTakingPart[]; // the player can be part of the duel
extern s32 spaceDuel_playerNum; // number of players in isTakingPart
extern s32 spaceDuel_signal; // set by a process when it has finished
extern s32 spaceDuel_bet; // coins that both players bet
extern Object *spaceDuel_hostParachute; // parachute on which the host comes down
extern s32 spaceDuel_isPractice; // the duel is played without the board and without a bet
extern s32 spaceDuel_panelPlayers[]; // player of each place on the screen
extern PanelMove spaceDuel_panelMoves[]; // places of the player panels before and after each movement
extern s32 spaceDuel_lastPanelMove; // number of the movement of the panels, 6 also moves the coins
extern s32 spaceDuel_maxBet; // highest bet
extern s32 spaceDuel_minBet; // lowest bet
extern s32 spaceDuel_turn; // current turn of the game
extern s32 spaceDuel_messageFlags; // bit 0: the message ends only when the button is pressed
extern s32 spaceDuel_unusedFlags[]; // set to 0 for each player and never read
extern s16 spaceDuel_digitGroups[]; // digits of the time of each player
extern s32 spaceDuel_messageType; // kind of text in the message and how it is closed
extern s32 spaceDuel_messagePlayer; // player whose name is in the message
extern s32 spaceDuel_targetSeconds; // seconds after which the clock has to be stopped
extern s32 spaceDuel_message; // number of the message
extern s32 spaceDuel_messageX; // x of the message window
extern s32 spaceDuel_messageY; // y of the message window
extern s16 spaceDuel_digitAnim; // pictures of the digits
extern s16 spaceDuel_digitGroupList[]; // sprite group of each time that was created
extern s16 spaceDuel_digitGroupNum; // number of entries in digitGroupList
extern s16 spaceDuel_dotAnim; // picture of the dot in the time
extern s16 spaceDuel_smallDigitAnim; // pictures of the digits after the dot
extern Object *spaceDuel_bombs[]; // the two bombs
extern s32 spaceDuel_matchState; // state of the duel (MATCH_...)
extern s32 spaceDuel_explosionModel; // model of the explosion
extern s16 spaceDuel_endSound; // sound after the explosion, -1 none
extern s32 spaceDuel_comStopTimes[2]; // frame in which each computer player stops the clock
extern Object *spaceDuel_switches[]; // the switches that stop the clocks
extern s16 spaceDuel_tickSound; // sound of the ticking clock

extern s32 *spaceDuel_playerMotions[]; // motions of each character
extern Vec spaceDuel_hostStartPos; // place where the host lands
extern Vec spaceDuel_hostWaitPos; // place where the host waits during the duel
extern Vec spaceDuel_hostRulePos[]; // place from which the host explains the rules
extern Vec spaceDuel_challengerPos; // place of the player who started the duel
extern Vec spaceDuel_opponentPos[]; // place of the opponent
extern Vec spaceDuel_bombPos[]; // places of the two bombs
extern Vec spaceDuel_standPos[]; // places of the stands below the players
extern Vec spaceDuel_switchPos[]; // places of the switches
extern Object *spaceDuel_stands[]; // the stands below the players
extern Object *spaceDuel_host; // the host of the duel

int abs(int);
void spaceDuel_TimerMain(omObjData *obj);
void spaceDuel_FadeOut(omObjData *obj);
void spaceDuel_ParachuteShrinkMain(omObjData *obj);
void spaceDuel_FadeOutWait(omObjData *obj);
void spaceDuel_ComKeyStart(s32 cursor, s32 target, s32 mode);
s32 spaceDuel_ComKeyGet(void);
void spaceDuel_PanelMoveMain(omObjData *obj);
void spaceDuel_Init(void);
void spaceDuel_ComKeyMain(omObjData *obj);
s16 spaceDuel_DigitCreate(s16, s16);
void spaceDuel_DigitLoad(void);
void spaceDuel_Main(void);
void spaceDuel_ExitWait(omObjData *obj);
s16 spaceDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed);
s32 spaceDuel_PadGet(void);
void spaceDuel_DigitHide(s16 group);
void spaceDuel_BombFloatMain(omObjData *obj);
void spaceDuel_ExplosionMain(omObjData *obj);
void spaceDuel_MessageShow(void);
void spaceDuel_PanelMoveStart(s32 index);
void spaceDuel_ExitStart(void);
void spaceDuel_ParachuteShrinkStart(void);
void spaceDuel_OpponentChoose(void);
void spaceDuel_BetChoose(void);
void spaceDuel_TimerCreate(void);
void spaceDuel_PulseMain(void);
void spaceDuel_TimeSet(s16 group, f32 time);
void spaceDuel_WinnerTimePulse(void);
void spaceDuel_ExplosionStart(void);
void spaceDuel_BombFloatCreate(s32 index);

// Starts the duel.
void spaceDuel_OvlEntry(void) {
    s32 i;
    s16 group;

    omInitObjMan(40, 15);
    omSysObjInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    spaceDuel_Init();
    HuWinInit();
    spaceDuel_DigitLoad();
    MBStatusInit();
    MBStatusColorSet(0, gPlayers[0].player_space_color);
    MBStatusColorSet(1, gPlayers[1].player_space_color);
    MBStatusColorSet(2, gPlayers[2].player_space_color);
    MBStatusColorSet(3, gPlayers[3].player_space_color);
    MBStatusDispSideSet(0, 1);
    MBStatusDispSideSet(1, 1);
    MBStatusDispSideSet(2, 1);
    MBStatusDispSideSet(3, 1);
    omAddPrcObj(spaceDuel_Main, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, spaceDuel_ExitWait);
    for (i = 0; i < 2; i++) {
        group = spaceDuel_DigitCreate(i * 116 + 110, 80);
        spaceDuel_digitGroups[i] = group;
        spaceDuel_DigitHide(group);
    }
}

// Sets the start values of the duel.
void spaceDuel_Init(void) {
    s32 mask;
    s32 i;

    spaceDuel_opponent = -1;
    spaceDuel_messageFlags = 0;
    spaceDuel_isPractice = 0;
    if (_CheckFlag(FLAG_BOARD_GAME) == 0) {
        spaceDuel_isPractice = 1;
    }
    mask = mbBoardData.duelPlayerMask;
    if (_CheckFlag(FLAG_DEBUG_MENU)) {
        if (HuPadBtn[0] & A_BUTTON) {
            mask = 1;
            spaceDuel_isPractice = 0;
        }
        if (HuPadBtn[0] & B_BUTTON) {
            mask = 1;
            spaceDuel_isPractice = 1;
        }
    }
    spaceDuel_challenger = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        spaceDuel_challenger++;
    }
    spaceDuel_playerNum = 1;
    spaceDuel_isTakingPart[i] = 1;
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
            spaceDuel_playerNum++;
            spaceDuel_isTakingPart[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        spaceDuel_unusedFlags[i] = 0;
    }
    if (spaceDuel_playerNum == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (spaceDuel_isTakingPart[i] == 1 && i != spaceDuel_challenger) {
                spaceDuel_opponent = i;
                break;
            }
        }
    }
    mbKettouWinner = 0;
    mbKettouLoser = 0;
    spaceDuel_turn = GwSystem.current_turn;
}

// Leaves the duel when the end is reached.
void spaceDuel_ExitWait(omObjData *obj) {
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
void spaceDuel_CameraInit(void) {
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

// The duel: opponent, bet, rules, count and winner.
void spaceDuel_Main(void) {
    MBModelPath *moves[4];
    Vec pos[2];
    char text[8];
    char digits[] = "\x82\x51\x82\x52\x82\x53\x82\x54";
    s32 players[2];
    s32 files[3] = { 2, 0x800A7, 0x800AA };
    s32 character;
    s32 kind;
    s32 offset;
    s32 longest;
    s32 winner;
    s16 message;
    s16 voice;
    u32 theme;
    u16 done;
    s32 i;
    f32 start;
    f32 goal;
    f32 speed;
    f32 step;
    f32 shown0;
    f32 shown1;
    f32 time0;
    f32 time1;

    MBBackLoad(25);
    MBCameraNearFarSet(80.0f, 8000.0f);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (spaceDuel_isTakingPart[i] != 0) {
            character = gPlayers[i].character;
            MBPlayerModelCreate(i, spaceDuel_playerMotions[character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 1, 0);
            gPlayers[i].player_obj->coords.x = -1000.0f;
            gPlayers[i].player_obj->coords.y = 34.0f;
            gPlayers[i].player_obj->coords.z = 700.0f;
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 2, 2);
            MBModelTempAllocFree(gPlayers[i].player_obj);
        }
    }
    for (i = 0; i < 2; i++) {
        spaceDuel_bombs[i] = MBModelFileCreate(0xA01E9, 13, 1.0f, 1.0f, NULL);
        spaceDuel_bombs[i]->coords.x = spaceDuel_bombPos[i].x;
        spaceDuel_bombs[i]->coords.y = spaceDuel_bombPos[i].y;
        spaceDuel_bombs[i]->coords.z = spaceDuel_bombPos[i].z;
        spaceDuel_bombs[i]->flags |= 1;
        spaceDuel_stands[i] = MBModelFileCreate(0xA01EA, 13, 1.0f, 2.0f, NULL);
        spaceDuel_stands[i]->coords.x = spaceDuel_standPos[0].x;
        spaceDuel_stands[i]->coords.y = 0.0f;
        spaceDuel_stands[i]->coords.z = spaceDuel_standPos[0].z;
        spaceDuel_stands[i]->velocity.x = spaceDuel_standPos[0].y;
        spaceDuel_switches[i] = MBModelFileCreate(0x2B0003, 13, 1.0f, 1.0f, NULL);
        spaceDuel_switches[i]->coords.x = spaceDuel_switchPos[0].x;
        spaceDuel_switches[i]->coords.y = spaceDuel_switchPos[0].y;
        spaceDuel_switches[i]->coords.z = spaceDuel_switchPos[0].z;
        Hu3DMotionAttrChange(spaceDuel_switches[i]->omObj1->model[0], 0, HU3D_MOTATTR_PAUSE);
        spaceDuel_BombFloatCreate(i);
    }
    spaceDuel_host = MBModelFileCreate(0x800A6, 13, 1.0f, 1.0f, files);
    MBGuideFaceCreate(spaceDuel_host, 1, 11, 0x800AD);
    MBVecDirGet(&spaceDuel_host->coords, &spaceDuel_hostStartPos, &spaceDuel_host->rot);
    spaceDuel_host->coords.x = spaceDuel_hostStartPos.x;
    spaceDuel_host->coords.y = 0.0f;
    spaceDuel_host->coords.z = spaceDuel_hostStartPos.z;
    if (spaceDuel_isPractice == 0) {
        spaceDuel_host->velocity.x = spaceDuel_hostStartPos.y;
        spaceDuel_host->velocity.y = 7.5f;
        spaceDuel_host->velocity.z = 0.0f;
        spaceDuel_hostParachute = MBModelFileCreate(0xA019D, 13, 1.0f, 1.0f, NULL);
        spaceDuel_hostParachute->coords.x = spaceDuel_hostStartPos.x;
        spaceDuel_hostParachute->coords.y = 0.0f;
        spaceDuel_hostParachute->coords.z = spaceDuel_hostStartPos.z;
        spaceDuel_hostParachute->velocity.x = spaceDuel_hostStartPos.y;
        spaceDuel_hostParachute->velocity.y = 7.5f;
        spaceDuel_hostParachute->velocity.z = 0.0f;
    }
    spaceDuel_explosionModel = ModelRead3(0x10013, 0x69D);
    Hu3DMotionAttrChange(spaceDuel_explosionModel, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    PlayMusic(37);
    InitFadeIn(0, 16);
    if (spaceDuel_isPractice == 0) {
        for (;; HuPrcVSleep()) {
            spaceDuel_hostParachute->velocity.x = spaceDuel_host->velocity.x;
            spaceDuel_host->velocity.x -= spaceDuel_host->velocity.y;
            if (spaceDuel_host->velocity.x <= spaceDuel_host->coords.y) {
                spaceDuel_host->velocity.x = spaceDuel_host->coords.y;
                break;
            }
        }
        spaceDuel_ParachuteShrinkStart();
        kind = (spaceDuel_playerNum == 4) ? 0 : -1;
        if (spaceDuel_playerNum == 3) {
            kind = 6;
        }
        if (kind != -1) {
            spaceDuel_PanelMoveStart(kind);
            WAIT_UNTIL(spaceDuel_signal != 0);
            HuAudFXPlay(232);
            omAddPrcObj(spaceDuel_OpponentChoose, 0x12, 0, 0);
            spaceDuel_signal = 0;
            WAIT_UNTIL(spaceDuel_signal != 0);
            spaceDuel_PanelMoveStart(1);
            WAIT_UNTIL(spaceDuel_signal != 0);
            spaceDuel_PanelMoveStart(2);
            WAIT_UNTIL(spaceDuel_signal != 0);
        } else {
            spaceDuel_PanelMoveStart(7);
            WAIT_UNTIL(spaceDuel_signal != 0);
        }
        MBVsSprCreateY(160.0f, 90.0f);
        HuPrcSleep(10);
        spaceDuel_lastPanelMove = 1;
        spaceDuel_PanelMoveStart(3);
        WAIT_UNTIL(spaceDuel_signal != 0);
        omAddPrcObj(spaceDuel_BetChoose, 0x12, 0, 0);
        spaceDuel_signal = 0;
        WAIT_UNTIL(spaceDuel_signal != 0);
        spaceDuel_PanelMoveStart(4);
        MBVsSprKill();
        WAIT_UNTIL(spaceDuel_signal != 0);
    }
    start = -450.0f;
    goal = -130.0f;
    gPlayers[spaceDuel_challenger].player_obj->coords.x = start;
    gPlayers[spaceDuel_opponent].player_obj->coords.x = -start;
    spaceDuel_stands[0]->coords.x = start - 20.0f;
    spaceDuel_switches[0]->coords.x = start;
    spaceDuel_stands[1]->coords.x = -start + 20.0f;
    spaceDuel_switches[1]->coords.x = -start;
    speed = (goal - start) / 15.0f;
    for (;; HuPrcVSleep()) {
        spaceDuel_stands[0]->coords.x += speed;
        spaceDuel_switches[0]->coords.x += speed;
        spaceDuel_stands[1]->coords.x -= speed;
        spaceDuel_switches[1]->coords.x -= speed;
        gPlayers[spaceDuel_challenger].player_obj->coords.x += speed;
        gPlayers[spaceDuel_opponent].player_obj->coords.x -= speed;
        if (spaceDuel_switches[0]->coords.x >= goal) {
            spaceDuel_stands[0]->coords.x = goal - 20.0f;
            spaceDuel_switches[0]->coords.x = goal;
            spaceDuel_stands[1]->coords.x = -goal + 20.0f;
            spaceDuel_switches[1]->coords.x = -goal;
            gPlayers[spaceDuel_challenger].player_obj->coords.x = goal;
            gPlayers[spaceDuel_opponent].player_obj->coords.x = -goal;
            break;
        }
    }
    moves[0] = MBModelPathCreate(spaceDuel_host, 30.0f, 1, spaceDuel_hostRulePos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    spaceDuel_host->rot.x = sinf(0.34906584f);
    spaceDuel_host->rot.y = 0.0f;
    spaceDuel_host->rot.z = cosf(0.34906584f);
    spaceDuel_host->omObj1->rot.z = 20.0f;
    HuAudFXPlay(232);
    spaceDuel_message = 0x21B;
    spaceDuel_messageX = 90;
    spaceDuel_messageY = 40;
    spaceDuel_messageType = MESSAGE_RULES;
    omAddPrcObj(spaceDuel_MessageShow, 0x12, 0, 0);
    spaceDuel_signal = 0;
    WAIT_UNTIL(spaceDuel_signal != 0);
    spaceDuel_host->rot.x = sindf(0.0f);
    spaceDuel_host->rot.y = 0.0f;
    spaceDuel_host->rot.z = cosdf(spaceDuel_host->rot.y);
    spaceDuel_host->omObj1->rot.z = 0.0f;
    moves[0] = MBModelPathCreate(spaceDuel_host, 30.0f, 1, &spaceDuel_hostWaitPos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    offset = 0;
    spaceDuel_host->rot.x = sindf(0.0f);
    spaceDuel_host->rot.y = 0.0f;
    spaceDuel_host->rot.z = cosdf(spaceDuel_host->rot.y);
    HuPrcSleep(15);
    spaceDuel_targetSeconds = (rand8() & 3) + 2;
    text[0] = digits[(spaceDuel_targetSeconds - 2) * 2];
    text[1] = digits[(spaceDuel_targetSeconds - 2) * 2 + 1];
    text[2] = 0;
    message = GMesCreate(GMES_MES_TEXT, text, 160, 56, 1.0, 1.0, 1);
    GMesDurationSet(message, -1);
    players[0] = spaceDuel_challenger;
    players[1] = spaceDuel_opponent;
    for (i = 0; i < 2; i++) {
        if (gPlayers[players[i]].flags & PLAYER_IS_CPU) {
            switch (gPlayers[players[i]].cpu_difficulty) {
                case 0:
                    offset = rand8() % 26 + 30;
                    break;
                case 1:
                    offset = rand8() % 11 + 20;
                    break;
                case 2:
                    offset = (rand8() & 0xF) + 2;
                    if (rand8() == 0) {
                        offset = -offset;
                    }
                    break;
                case 3:
                    offset = rand8() % 11 + 2;
                    if (rand8() == 0) {
                        offset = -offset;
                    }
                    break;
            }
            spaceDuel_comStopTimes[i] = spaceDuel_targetSeconds * 30 + offset;
        }
    }
    spaceDuel_message = 0x21C;
    spaceDuel_messageX = 70;
    spaceDuel_messageY = 70;
    spaceDuel_messageType = MESSAGE_SECONDS;
    omAddPrcObj(spaceDuel_MessageShow, 0x12, 0, 0);
    spaceDuel_signal = 0;
    WAIT_UNTIL(spaceDuel_signal != 0);
    MBMotionShiftSet(gPlayers[spaceDuel_challenger].player_obj, 1, 0, 15, 1);
    MBMotionShiftSet(gPlayers[spaceDuel_opponent].player_obj, 1, 0, 15, 1);
    HuWinAllKill();
    GMesCreate(GMES_MES_START_B);
    HuPrcSleep(45);
    spaceDuel_tickSound = HuAudFXPlay(0x3CC);
    GMesKill(message);
    omAddPrcObj(spaceDuel_PulseMain, 0x12, 0, 0);
    spaceDuel_signal = 0;
    spaceDuel_matchState = MATCH_RUNS;
    spaceDuel_TimerCreate();
    WAIT_UNTIL(spaceDuel_signal != 0);
    HuPrcVSleep();
    switch (spaceDuel_matchState) {
        case MATCH_CHALLENGER_WINS:
            mbKettouWinner = spaceDuel_challenger;
            mbKettouLoser = spaceDuel_opponent;
            break;
        case MATCH_OPPONENT_WINS:
            mbKettouWinner = spaceDuel_opponent;
            mbKettouLoser = spaceDuel_challenger;
            break;
        case MATCH_DRAW:
            mbKettouWinner = -1;
            mbKettouLoser = -1;
            break;
    }
    if (spaceDuel_stopTimes[0] <= 900 || spaceDuel_stopTimes[1] <= 900) {
        longest = spaceDuel_stopTimes[0];
        if (spaceDuel_stopTimes[0] < spaceDuel_stopTimes[1]) {
            longest = spaceDuel_stopTimes[1];
        }
        step = longest / 900.0f;
        shown0 = shown1 = 0.0f;
        time0 = spaceDuel_stopTimes[0] / 30.0f + 0.005f;
        time1 = spaceDuel_stopTimes[1] / 30.0f + 0.005f;
        for (i = 0; i < 30; i++) {
            shown0 += step;
            if (shown0 > time0) {
                shown0 = time0;
            }
            shown1 += step;
            if (shown1 > time1) {
                shown1 = time1;
            }
            if (spaceDuel_stopTimes[0] <= 900) {
                spaceDuel_TimeSet(spaceDuel_digitGroups[0], shown0);
            }
            if (spaceDuel_stopTimes[1] <= 900) {
                spaceDuel_TimeSet(spaceDuel_digitGroups[1], shown1);
            }
            HuPrcVSleep();
        }
        if (spaceDuel_stopTimes[0] <= 900) {
            spaceDuel_TimeSet(spaceDuel_digitGroups[0], time0);
        }
        if (spaceDuel_stopTimes[1] <= 900) {
            spaceDuel_TimeSet(spaceDuel_digitGroups[1], time1);
        }
        omAddPrcObj(spaceDuel_WinnerTimePulse, 0x12, 0, 0);
        if (mbKettouWinner != -1) {
            for (;; HuPrcVSleep()) {
                spaceDuel_stands[0]->coords.x -= speed;
                spaceDuel_switches[0]->coords.x -= speed;
                spaceDuel_stands[1]->coords.x += speed;
                spaceDuel_switches[1]->coords.x += speed;
                gPlayers[spaceDuel_challenger].player_obj->coords.x -= speed;
                gPlayers[spaceDuel_opponent].player_obj->coords.x += speed;
                if (spaceDuel_stands[0]->coords.x <= start) {
                    break;
                }
            }
        } else {
            MBMotionSet(gPlayers[spaceDuel_challenger].player_obj, 1, 4);
            Hu3DMotionAttrChange(spaceDuel_switches[0]->omObj1->model[0], HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
            MBMotionSet(gPlayers[spaceDuel_opponent].player_obj, 1, 4);
            Hu3DMotionAttrChange(spaceDuel_switches[1]->omObj1->model[0], HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
            if (spaceDuel_isPractice != 0) {
                HuAudSeqFadeOut(60);
            }
        }
        HuPrcSleep(45);
    } else if (spaceDuel_isPractice != 0) {
        HuAudSeqFadeOut(30);
        HuPrcSleep(45);
    }
    if (mbKettouWinner == -1) {
        if (spaceDuel_isPractice == 0) {
            spaceDuel_signal = 0;
            spaceDuel_PanelMoveStart(2);
            WAIT_UNTIL(spaceDuel_signal != 0);
            HuPrcSleep(20);
        }
        MBMotionShiftSet(gPlayers[spaceDuel_challenger].player_obj, 2, 0, 5, 2);
        MBMotionShiftSet(gPlayers[spaceDuel_opponent].player_obj, 2, 0, 5, 2);
        HuPrcSleep(40);
        if (spaceDuel_isPractice == 0) {
            MBMotionShiftSet(spaceDuel_host, 1, 0, 5, 0);
            HuPrcSleep(23);
            MBMotionShiftSet(spaceDuel_host, 0, 0, 20, 2);
            HuWinInit();
            omPauseDisableF = 1;
            HuAudFXPlay(232);
            spaceDuel_message = 0x216;
            spaceDuel_messageX = 85;
            spaceDuel_messageY = 70;
            spaceDuel_messageType = MESSAGE_BET;
            omAddPrcObj(spaceDuel_MessageShow, 0x12, 0, 0);
            spaceDuel_signal = 0;
            WAIT_UNTIL(spaceDuel_signal != 0);
            MBCoinTakeCreate(spaceDuel_challenger, spaceDuel_bet);
            MBCoinTakeCreateSound(spaceDuel_opponent, spaceDuel_bet, 0);
            HuAudSeqFadeOut(30);
            HuPrcSleep(30);
        }
        PlayMusic(87);
        GMesCreate(GMES_MES_DRAW);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    } else {
        spaceDuel_ExplosionStart();
        WAIT_UNTIL(spaceDuel_signal != 0);
        for (i = 0; i < 2; i++) {
            spaceDuel_DigitHide(spaceDuel_digitGroups[i]);
        }
        HuPrcSleep(60);
        if (spaceDuel_isPractice == 0) {
            spaceDuel_signal = 0;
            spaceDuel_PanelMoveStart(2);
        }
        gPlayers[spaceDuel_challenger].player_obj->coords.y = 0.0f;
        gPlayers[spaceDuel_opponent].player_obj->coords.y = -0.0f;
        MBMotionShiftSet(gPlayers[spaceDuel_challenger].player_obj, 3, 0, 5, 2);
        moves[0] = MBModelPathCreate(gPlayers[spaceDuel_challenger].player_obj, 15.0f, 1, &spaceDuel_challengerPos);
        MBMotionShiftSet(gPlayers[spaceDuel_opponent].player_obj, 3, 0, 5, 2);
        moves[1] = MBModelPathCreate(gPlayers[spaceDuel_opponent].player_obj, 15.0f, 1, spaceDuel_opponentPos);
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
        MBMotionShiftSet(gPlayers[spaceDuel_challenger].player_obj, 2, 0, 5, 2);
        MBMotionShiftSet(gPlayers[spaceDuel_opponent].player_obj, 2, 0, 5, 2);
        HuVecCopyXYZ(&pos[0], gCameraList->pos.x, gPlayers[mbKettouWinner].player_obj->coords.y, gCameraList->pos.z);
        HuVecCopyXYZ(&pos[1], gCameraList->pos.x, gPlayers[mbKettouLoser].player_obj->coords.y, gCameraList->pos.z);
        MBModelTurnCreate(gPlayers[mbKettouWinner].player_obj, &pos[0], 10);
        MBModelTurnCreate(gPlayers[mbKettouLoser].player_obj, &pos[1], 10);
        HuPrcSleep(20);
        if (spaceDuel_isPractice == 0) {
            MBMotionShiftSet(spaceDuel_host, 1, 0, 5, 0);
            HuPrcSleep(23);
            MBMotionShiftSet(spaceDuel_host, 0, 0, 20, 2);
            HuWinInit();
            omPauseDisableF = 1;
            HuAudFXPlay(232);
            spaceDuel_messagePlayer = mbKettouWinner;
            spaceDuel_message = 0x215;
            spaceDuel_messageX = 90;
            spaceDuel_messageY = 70;
            spaceDuel_messageType = MESSAGE_WINNER;
            omAddPrcObj(spaceDuel_MessageShow, 0x12, 0, 0);
            spaceDuel_signal = 0;
            WAIT_UNTIL(spaceDuel_signal != 0);
            MBCoinTakeCreate(mbKettouWinner, spaceDuel_bet * 2);
            if (spaceDuel_endSound != -1) {
                HuAudFXFadeOut(spaceDuel_endSound, 40);
            }
            HuPrcSleep(30);
        }
        PlayMusic(81);
        winner = mbKettouWinner;
        theme = spaceDuel_playerMotions[gPlayers[winner].character][5];
        if (winner == spaceDuel_challenger) {
            CharVoicePlayPanPlayer(theme, 44, mbKettouWinner);
        } else {
            CharVoicePlayPanPlayer(theme, 84, mbKettouWinner);
        }
        MBMotionSet(gPlayers[mbKettouWinner].player_obj, 4, 0);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouWinner], 1);
        voice = CharFXPlayPlayer(252, mbKettouLoser);
        if (mbKettouLoser == spaceDuel_challenger) {
            HuAudFXPanSet(voice, 44);
        } else {
            HuAudFXPanSet(voice, 84);
        }
        MBMotionSet(gPlayers[mbKettouLoser].player_obj, 5, 0);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouLoser], 2);
        GMesCreate(GMES_MES_WINNER, gPlayers[mbKettouWinner].character);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    }
    HuPrcSleep(8);
    spaceDuel_ExitStart();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows a message with a number or a name.
void spaceDuel_MessageShow(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (spaceDuel_messageType == MESSAGE_BET) {
        sprintf(coins, "%d", spaceDuel_bet);
        HuWinInsertMesSizeSet((u32)coins, 0);
    }
    if (spaceDuel_messageType == MESSAGE_WINNER) {
        sprintf(coins, "%d", spaceDuel_bet);
        sprintf(player, "%c%c", 24, gPlayers[spaceDuel_messagePlayer].character);
        HuWinInsertMesSizeSet((u32)player, 0);
        HuWinInsertMesSizeSet((u32)coins, 1);
        HuWinInsertMesSizeSet((u32)player, 2);
    }
    if (spaceDuel_messageType == MESSAGE_SECONDS) {
        sprintf(coins, "%d", spaceDuel_targetSeconds);
        HuWinInsertMesSizeSet((u32)coins, 0);
    }
    HuWinMesMaxSizeGet(1, size, spaceDuel_message);
    win = spaceDuel_WinCreate(spaceDuel_messageX, spaceDuel_messageY, size[0], size[1], 0, 0, 200);
    if (spaceDuel_messageFlags & 1) {
        MBWinSpinOpen(win);
    }
    if (spaceDuel_messageType == MESSAGE_BET || spaceDuel_messageType == MESSAGE_SECONDS) {
        HuWinInsertMesSet(win, (u32)coins, 0);
    }
    if (spaceDuel_messageType == MESSAGE_WINNER) {
        HuWinInsertMesSet(win, (u32)player, 0);
        HuWinInsertMesSet(win, (u32)coins, 1);
        HuWinInsertMesSet(win, (u32)player, 2);
    }
    HuWinMesClear(win);
    HuWinMesSet(win, spaceDuel_message, -1, -1);
    MBWinPairInputWait(win, spaceDuel_challenger, spaceDuel_opponent);
    if (spaceDuel_messageType == MESSAGE_RULES && (gPlayers[spaceDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[spaceDuel_opponent].flags & PLAYER_IS_CPU)) {
        spaceDuel_ComKeyStart(0, 0, CPU_KEY_START);
    }
    while (1) {
        switch (spaceDuel_messageType) {
            case MESSAGE_RULES:
                if ((gPlayers[spaceDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[spaceDuel_opponent].flags & PLAYER_IS_CPU)) {
                    pressed = spaceDuel_ComKeyGet() & START_BUTTON;
                } else {
                    pressed = spaceDuel_PadGet() & START_BUTTON;
                }
                if (pressed != 0) {
                    HuAudFXPlay(2);
                    spaceDuel_signal = 1;
                    HuWinKill(win);
                    omDelPrcObj(NULL);
                }
                break;
            case MESSAGE_BET:
            case MESSAGE_WINNER:
            case MESSAGE_SECONDS:
                if (spaceDuel_messageFlags & 1) {
                    MBWinSpinClose(win);
                } else {
                    HuWinKill(win);
                }
                spaceDuel_signal = 1;
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Opens a message window.
s16 spaceDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed) {
    s16 win;

    win = HuWinCreate(x, y, w, h, arg4, flags);
    HuWinAttrChange(win, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    HuWinMesSpeedSet(win, 0);
    HuWinStub(win);
    HuWinBGTPLvlSet(win, speed);
    if (spaceDuel_opponent != -1) {
        HuWinPadMaskSet(win, (1 << gPlayers[spaceDuel_challenger].port) | (1 << gPlayers[spaceDuel_opponent].port));
    } else {
        HuWinPadMaskSet(win, 1 << gPlayers[spaceDuel_challenger].port);
    }
    return win;
}

// Buttons of the players of the duel.
s32 spaceDuel_PadGet(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[spaceDuel_challenger].flags & PLAYER_IS_CPU)) {
        keys = ContBtnDown[gPlayers[spaceDuel_challenger].port];
    }
    if (spaceDuel_opponent != -1 && keys == 0) {
        if (!(gPlayers[spaceDuel_opponent].flags & PLAYER_IS_CPU)) {
            keys = ContBtnDown[gPlayers[spaceDuel_opponent].port];
        }
    }
    return keys;
}

// Moves the panels of the players to their places.
void spaceDuel_PanelMoveStart(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    spaceDuel_signal = 0;
    obj = omAddObj(0x12, 0, 0, -1, spaceDuel_PanelMoveMain);
    work = obj->data = HuMemAllocTag(sizeof(PanelWork), OM_OBJ_TAG);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (spaceDuel_isTakingPart[i] != 0) {
            status = &mbStatusData[i];
            if (i == spaceDuel_challenger) {
                slot = 3;
            } else if (i == spaceDuel_opponent) {
                slot = 2;
            } else {
                slot = others;
                spaceDuel_panelPlayers[slot] = i;
                others = slot + 1;
            }
            if (spaceDuel_panelMoves[index].pos[slot][0] != -1) {
                status->xPos = spaceDuel_panelMoves[index].pos[slot][0];
            }
            if (spaceDuel_panelMoves[index].pos[slot][1] != -1) {
                status->yPos = spaceDuel_panelMoves[index].pos[slot][1];
            }
            MBStatusPosSet(i, status->xPos, status->yPos);
            status->moveFrames = spaceDuel_panelMoves[index].time - 1;
            if (spaceDuel_panelMoves[index].pos[slot][2] != -1) {
                status->targetX = spaceDuel_panelMoves[index].pos[slot][2];
            }
            if (spaceDuel_panelMoves[index].pos[slot][3] != -1) {
                status->targetY = spaceDuel_panelMoves[index].pos[slot][3];
            }
            status->speedX = status->accelX = 2.0f * (status->targetX - status->xPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
            status->speedY = status->accelY = 2.0f * (status->targetY - status->yPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
        }
    }
    if (spaceDuel_lastPanelMove == 1) {
        status = &mbStatusData[spaceDuel_challenger];
        mbVsSprVel.x = mbStatusMoveAccel.x = status->accelX;
        mbVsSprVel.y = mbStatusMoveAccel.y = status->accelY;
        mbStatusMoveTime = spaceDuel_panelMoves[index].time - 1;
    }
}

// Waits until all panels are in place.
void spaceDuel_PanelMoveMain(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (spaceDuel_isTakingPart[i] != 0) {
            BoardStatus *status = &mbStatusData[i];

            if (status->moveFrames == 0) {
                status->xPos = status->targetX;
                status->yPos = status->targetY;
                count++;
            }
        }
    }
    if (count == spaceDuel_playerNum) {
        spaceDuel_signal = 1;
        omDelObj(obj);
    }
}

// Starts the end of the duel.
void spaceDuel_ExitStart(void) {
    omAddObj(0x10, 0, 0, -1, spaceDuel_FadeOut);
    GMesDelaySet(60);
}

// Fades out after the message.
void spaceDuel_FadeOut(omObjData *obj) {
    if (GMesBusyCheck() == 0) {
        InitFadeOut(0, 20);
        if (spaceDuel_isPractice != 0) {
            HuAudFXFadeOutAll(20);
        }
        obj->func = spaceDuel_FadeOutWait;
    }
}

// Leaves the duel when the fade is over.
void spaceDuel_FadeOutWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        MBBackKill();
        MBBackClose();
        MBMotionEndShiftClose();
        GMesGlyphKill();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts to shrink the parachute after the host has landed.
void spaceDuel_ParachuteShrinkStart(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, spaceDuel_ParachuteShrinkMain);
    work = obj->data = HuMemAllocTag(sizeof(ShrinkWork), OM_OBJ_TAG);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

// Turns the parachute over and makes it smaller until it is gone.
void spaceDuel_ParachuteShrinkMain(omObjData *obj) {
    ShrinkWork *work = obj->data;

    spaceDuel_hostParachute->scale.x += work->scaleSpeed;
    spaceDuel_hostParachute->scale.y += work->scaleSpeed;
    spaceDuel_hostParachute->scale.z += work->scaleSpeed;
    spaceDuel_hostParachute->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        MBModelDispOff(spaceDuel_hostParachute);
        omDelObj(obj);
    }
}

// The player chooses the opponent.
void spaceDuel_OpponentChoose(void) {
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
    win = spaceDuel_WinCreate(70, 178, size[0], size[1], 0, 0, 200);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x212, -1, -1);
    cursor = 0;
    count = spaceDuel_playerNum - 1;
    if (spaceDuel_playerNum == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < spaceDuel_playerNum; i++) {
        rows[i] = *src++;
    }
    sprite = InitEspriteSlot(espFileLoad(66), 1, 1);
    espDispOn(sprite);
    if (gPlayers[spaceDuel_challenger].flags & PLAYER_IS_CPU) {
        spaceDuel_ComKeyStart(cursor, 0, CPU_KEY_OPPONENT);
    }
    while (1) {
        keys = spaceDuel_PadGet();
        if (gPlayers[spaceDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = spaceDuel_ComKeyGet();
        }
        if ((keys & A_BUTTON) && BoardSpaceGet(spaceDuel_panelPlayers[cursor], 1)) {
            HuAudFXPlay(2);
            spaceDuel_signal = 1;
            spaceDuel_opponent = spaceDuel_panelPlayers[cursor];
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

// The player chooses the bet.
void spaceDuel_BetChoose(void) {
    s32 minBets[6] = { 1, 5, 10, 20, 30, 50 };
    s32 turnLimits[4] = { 11, 21, 36, 46 };
    char text[512];
    char header[32];
    s16 size[2];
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

    turn = spaceDuel_turn;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(spaceDuel_challenger)->coins;
    otherCoins = BoardPlayerGet(spaceDuel_opponent)->coins;
    spaceDuel_maxBet = ownCoins;
    if (ownCoins > otherCoins) {
        spaceDuel_maxBet = otherCoins;
    }
    kind++;
    while (spaceDuel_maxBet < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    spaceDuel_bet = spaceDuel_minBet = minBets[kind];
    x = 47;
    y = 46;
    bet = spaceDuel_bet;
    sprintf(header, "", bet);
    HuWinInsertMesSizeSet((u32)header, 0);
    HuWinMesMaxSizeGet(1, size, 0x213);
    win = spaceDuel_WinCreate(24, 72, size[0], size[1], 0, 0, 200);
    HuWinInsertMesSet(win, (u32)header, 0);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x213, -1, -1);
    HuPrcVSleep();
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS);
    BET_DRAW(win, bet);
    MBWinInputWait(win, spaceDuel_challenger);
    MBPlayerCoinAdd(spaceDuel_challenger, -spaceDuel_bet);
    MBPlayerCoinAdd(spaceDuel_opponent, -spaceDuel_bet);
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE, WIN_ATTR_OVERWRITE);
    if (gPlayers[spaceDuel_challenger].flags & PLAYER_IS_CPU) {
        spaceDuel_ComKeyStart(spaceDuel_bet, spaceDuel_maxBet, CPU_KEY_BET);
    }
    while (1) {
        spaceDuel_bet = bet;
        keys = ContBtnDown[gPlayers[spaceDuel_challenger].port];
        if (gPlayers[spaceDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = spaceDuel_ComKeyGet();
        }
        if (keys & A_BUTTON) {
            HuAudFXPlay(2);
            HuWinPauseF = 0;
            HuWinKill(win);
            spaceDuel_signal = 1;
            omDelPrcObj(NULL);
        } else if (keys & U_JPAD) {
            if (gPlayers[spaceDuel_challenger].coins > 0 && gPlayers[spaceDuel_opponent].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(spaceDuel_challenger, -1);
                MBPlayerCoinAdd(spaceDuel_opponent, -1);
            }
        } else if (keys & D_JPAD) {
            if (bet > spaceDuel_minBet) {
                bet--;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(spaceDuel_challenger, 1);
                MBPlayerCoinAdd(spaceDuel_opponent, 1);
            }
        } else if (keys & L_JPAD) {
            if (bet - 10 >= spaceDuel_minBet) {
                bet -= 10;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(spaceDuel_challenger, 10);
                MBPlayerCoinAdd(spaceDuel_opponent, 10);
            }
        } else if (keys & R_JPAD) {
            if (gPlayers[spaceDuel_challenger].coins >= 10 && gPlayers[spaceDuel_opponent].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(spaceDuel_challenger, -10);
                MBPlayerCoinAdd(spaceDuel_opponent, -10);
            }
        }
        HuPrcVSleep();
    }
}

// Starts the clock of the duel.
void spaceDuel_TimerCreate(void) {
    omObjData *obj = omAddObj(0x10, 0, 0, -1, spaceDuel_TimerMain);
    TimerWork *work = HuMemAllocTag(sizeof(TimerWork), OM_OBJ_TAG);

    obj->data = work;
    work->time = 0;
    spaceDuel_stopTimes[0] = -1;
    spaceDuel_stopTimes[1] = -1;
}

// Counts the time and checks who stopped nearest to it.
void spaceDuel_TimerMain(omObjData *obj) {
    TimerWork *work = obj->data;
    s32 diff1;
    s32 diff2;

    if (gPlayers[spaceDuel_challenger].flags & PLAYER_IS_CPU) {
        if (work->time == spaceDuel_comStopTimes[0]) {
            Hu3DMotionAttrChange(*gPlayers[spaceDuel_challenger].player_obj->omObj1->model, HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionAttrChange(*spaceDuel_switches[0]->omObj1->model, HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionAttrChange(*spaceDuel_switches[0]->omObj1->model, HU3D_MOTATTR_LOOP, 0);
            spaceDuel_stopTimes[0] = work->time;
            HuAudFXPlayPlayer(0x3C8, spaceDuel_challenger);
        }
    } else if ((HuPadBtnDown[gPlayers[spaceDuel_challenger].port] & A_BUTTON) && spaceDuel_stopTimes[0] == -1) {
        Hu3DMotionAttrChange(*gPlayers[spaceDuel_challenger].player_obj->omObj1->model, HU3D_MOTATTR_PAUSE, 0);
        Hu3DMotionAttrChange(*spaceDuel_switches[0]->omObj1->model, HU3D_MOTATTR_PAUSE, 0);
        Hu3DMotionAttrChange(*spaceDuel_switches[0]->omObj1->model, HU3D_MOTATTR_LOOP, 0);
        spaceDuel_stopTimes[0] = work->time;
        HuAudFXPlayPlayer(0x3C8, spaceDuel_challenger);
    }
    if (gPlayers[spaceDuel_opponent].flags & PLAYER_IS_CPU) {
        if (work->time == spaceDuel_comStopTimes[1]) {
            Hu3DMotionAttrChange(*gPlayers[spaceDuel_opponent].player_obj->omObj1->model, HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionAttrChange(*spaceDuel_switches[1]->omObj1->model, HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionAttrChange(*spaceDuel_switches[1]->omObj1->model, HU3D_MOTATTR_LOOP, 0);
            spaceDuel_stopTimes[1] = work->time;
            HuAudFXPlayPlayer(0x3C8, spaceDuel_opponent);
        }
    } else if ((HuPadBtnDown[gPlayers[spaceDuel_opponent].port] & A_BUTTON) && spaceDuel_stopTimes[1] == -1) {
        Hu3DMotionAttrChange(*gPlayers[spaceDuel_opponent].player_obj->omObj1->model, HU3D_MOTATTR_PAUSE, 0);
        Hu3DMotionAttrChange(*spaceDuel_switches[1]->omObj1->model, HU3D_MOTATTR_PAUSE, 0);
        Hu3DMotionAttrChange(*spaceDuel_switches[1]->omObj1->model, HU3D_MOTATTR_LOOP, 0);
        spaceDuel_stopTimes[1] = work->time;
        HuAudFXPlayPlayer(0x3C8, spaceDuel_opponent);
    }
    work->time++;
    if (work->time == 900) {
        if (spaceDuel_stopTimes[0] == -1) {
            spaceDuel_stopTimes[0] = 1000;
        }
        if (spaceDuel_stopTimes[1] == -1) {
            spaceDuel_stopTimes[1] = 1000;
        }
    }
    if (spaceDuel_stopTimes[0] != -1 && spaceDuel_stopTimes[1] != -1) {
        diff1 = abs(spaceDuel_targetSeconds * 30 - spaceDuel_stopTimes[0]);
        diff2 = abs(spaceDuel_targetSeconds * 30 - spaceDuel_stopTimes[1]);
        if (diff1 < diff2) {
            spaceDuel_matchState = MATCH_CHALLENGER_WINS;
        }
        if (diff2 < diff1) {
            spaceDuel_matchState = MATCH_OPPONENT_WINS;
        }
        if (diff1 == diff2) {
            spaceDuel_matchState = MATCH_DRAW;
        }
        spaceDuel_signal = 1;
        HuAudFXStop(spaceDuel_tickSound);
        omDelObj(obj);
    }
}

// Computer: chooses the richest opponent.
s32 spaceDuel_RichestChoose(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < spaceDuel_playerNum - 1; i++) {
        if (MBPlayerRankGet(spaceDuel_panelPlayers[i]) == 0 && gPlayers[spaceDuel_panelPlayers[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < spaceDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(spaceDuel_panelPlayers[i]) == 1 && gPlayers[spaceDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < spaceDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(spaceDuel_panelPlayers[i]) == 2 && gPlayers[spaceDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < spaceDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(spaceDuel_panelPlayers[i]) == 3 && gPlayers[spaceDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

// Starts the button presses of the computer.
void spaceDuel_ComKeyStart(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, spaceDuel_ComKeyMain);
    work = obj->data = HuMemAllocTag(sizeof(CpuKeyWork), OM_OBJ_TAG);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    spaceDuel_comKey = 0;
    if (mode == CPU_KEY_OPPONENT) {
        if (gPlayers[spaceDuel_challenger].coins >= 20) {
            count = 0;
            for (i = 0; i < spaceDuel_playerNum - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < spaceDuel_playerNum - 1; i++) {
                if (MBPlayerRankGet(spaceDuel_panelPlayers[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < spaceDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(spaceDuel_panelPlayers[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < spaceDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(spaceDuel_panelPlayers[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < spaceDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(spaceDuel_panelPlayers[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < spaceDuel_playerNum - 1; i++) {
                if (leaders[i] != 0 && gPlayers[spaceDuel_panelPlayers[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < spaceDuel_playerNum - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[spaceDuel_panelPlayers[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = spaceDuel_RichestChoose();
            }
        } else {
            work->target = spaceDuel_RichestChoose();
        }
    }
    if (mode == CPU_KEY_BET) {
        i = MBPlayerRankGet(spaceDuel_challenger) * 8;
        i += MBPlayerRankGet(spaceDuel_opponent) * 2;
        ownStars = gPlayers[spaceDuel_challenger].stars;
        count = ownStars;
        otherStars = gPlayers[spaceDuel_opponent].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * spaceDuel_maxBet / 100;
        if (work->target < spaceDuel_minBet) {
            work->target = spaceDuel_minBet;
        }
    }
}

// Presses the buttons for the computer. While it sets the bet it presses up for every difference below
// 10, also if the bet is too high, so that the last test (down) is never reached.
void spaceDuel_ComKeyMain(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    spaceDuel_comKey = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
        case CPU_KEY_START:
            if (work->timer >= 30) {
                spaceDuel_comKey = START_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_A:
            if (work->timer >= 30) {
                spaceDuel_comKey = A_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_OPPONENT:
            if (work->cursor == work->target) {
                spaceDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor < work->target) {
                spaceDuel_comKey = D_JPAD;
                work->cursor++;
                work->timer = 0;
            } else if (work->cursor > work->target) {
                spaceDuel_comKey = U_JPAD;
                work->cursor--;
                work->timer = 0;
            }
            break;
        case CPU_KEY_BET:
            work->cursor = spaceDuel_bet;
            if (work->cursor == work->target) {
                spaceDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor - work->target >= 10) {
                spaceDuel_comKey = L_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target <= -10) {
                spaceDuel_comKey = R_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target < 10) {
                spaceDuel_comKey = U_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target > -10) {
                spaceDuel_comKey = D_JPAD;
                work->timer = 0;
            }
            break;
    }
}

// Button that the computer presses now.
s32 spaceDuel_ComKeyGet(void) {
    return spaceDuel_comKey;
}

// Makes the bombs of the players bigger and smaller until both have stopped the clock. It tests for the
// stop time 0, but the time is -1 until the button is pressed, so the bombs never change their size.
void spaceDuel_PulseMain(void) {
    f32 scale = spaceDuel_bombs[0]->scale.x;
    s32 i;

    while (TRUE) {
        while (scale >= 0.95f) {
            for (i = 0; i < 2; i++) {
                if (spaceDuel_stopTimes[i] == 0) {
                    spaceDuel_bombs[i]->scale.x = scale;
                    spaceDuel_bombs[i]->scale.y = scale;
                    spaceDuel_bombs[i]->scale.z = scale;
                }
            }
            scale -= 0.0071f;
            HuPrcVSleep();
        }
        while (scale <= 1.05f) {
            for (i = 0; i < 2; i++) {
                if (spaceDuel_stopTimes[i] == 0) {
                    spaceDuel_bombs[i]->scale.x = scale;
                    spaceDuel_bombs[i]->scale.y = scale;
                    spaceDuel_bombs[i]->scale.z = scale;
                }
            }
            scale += 0.0071f;
            HuPrcVSleep();
        }
        if (scale >= 1.05f && spaceDuel_stopTimes[0] != 0 && spaceDuel_stopTimes[1] != 0) {
            omDelPrcObj(NULL);
        }
    }
}

// Loads the pictures of the digits.
void spaceDuel_DigitLoad(void) {
    void *data;

    data = DataRead(0x3A);
    spaceDuel_digitAnim = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x38);
    spaceDuel_smallDigitAnim = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x3C);
    spaceDuel_dotAnim = SprAnimRead(data);
    DataClose(data);
    spaceDuel_digitGroupNum = 0;
}

// Creates the digits of the clock.
s16 spaceDuel_DigitCreate(s16 x, s16 y) {
    s32 offsetX[5] = { -36, -16, 4, 8, 22 };
    s32 offsetY[5] = { 0, 0, 0, 4, 4 };
    s32 anims[5] = { spaceDuel_digitAnim, spaceDuel_digitAnim, spaceDuel_dotAnim, spaceDuel_smallDigitAnim, spaceDuel_smallDigitAnim };
    s16 group;
    s16 i;

    group = spaceDuel_digitGroupList[spaceDuel_digitGroupNum] = SprCreate(6, 5);
    HuSprParentSet(group, 1, 0);
    HuSprParentSet(group, 2, 0);
    HuSprParentSet(group, 3, 0);
    HuSprParentSet(group, 4, 0);
    HuSprParentSet(group, 5, 0);
    SprAnimSet(group, 0, spaceDuel_digitAnim, 0);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, x, y);
    for (i = 1; i < 6; i++) {
        SprAnimSet(group, i, anims[i - 1], 0);
        SprAttrReset(group, i, 0xFFFF);
        SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
        SprPosSet(group, i, offsetX[i - 1], offsetY[i - 1]);
    }
    spaceDuel_digitGroupNum++;
    return group;
}

// Hides the digits of the clock.
void spaceDuel_DigitHide(s16 group) {
    s16 i;

    for (i = 0; i < 6; i++) {
        SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
    }
}

// Shows a time on the digits.
void spaceDuel_TimeSet(s16 group, f32 time) {
    s32 value;

    value = time * 100.0f;
    SprAttrReset(group, 5, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(group, 5, value % 10, 0);
    HuSprAnmModeSet(group, 5, HUSPR_ANM_FRAMES);
    value /= 10;
    SprAttrReset(group, 4, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(group, 4, value % 10, 0);
    HuSprAnmModeSet(group, 4, HUSPR_ANM_FRAMES);
    SprAttrReset(group, 3, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(group, 3, 7, 0);
    HuSprAnmModeSet(group, 3, HUSPR_ANM_FRAMES);
    value /= 10;
    SprAttrReset(group, 2, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(group, 2, value % 10, 0);
    HuSprAnmModeSet(group, 2, HUSPR_ANM_FRAMES);
    value /= 10;
    if (value != 0) {
        SprAttrReset(group, 1, HUSPR_ATTR_DISPOFF);
        HuSprAnmSet(group, 1, value, 0);
        HuSprAnmModeSet(group, 1, HUSPR_ANM_FRAMES);
    } else {
        SprAttrSet(group, 1, HUSPR_ATTR_DISPOFF);
    }
}

// Sets the size of the digits.
void spaceDuel_DigitScaleSet(s16 group, f32 scale) {
    s16 i;

    for (i = 0; i < 6; i++) {
        SprScaleSet(group, i, scale, scale);
    }
}

// Makes the time of the winner bigger and smaller.
void spaceDuel_WinnerTimePulse(void) {
    f32 speed;
    f32 scale;
    s32 time;
    s32 index;

    scale = 1.0f;
    index = 0;
    if (spaceDuel_matchState == MATCH_CHALLENGER_WINS) {
        index = 0;
    }
    if (spaceDuel_matchState == MATCH_OPPONENT_WINS) {
        index = 1;
    }
    if (spaceDuel_matchState == MATCH_DRAW) {
        omDelPrcObj(NULL);
    }
    speed = -0.05f;
    time = 0;
    do {
        scale += speed;
        if ((speed < 0.0f && scale < 0.8f) || (speed > 0.0f && scale > 1.2f)) {
            speed = -speed;
        }
        time++;
        spaceDuel_DigitScaleSet(spaceDuel_digitGroups[index], scale);
        HuPrcVSleep();
    } while (((time >= 30) & (scale == 1.0f)) == 0);
    omDelPrcObj(NULL);
}

// Lets the bomb of the loser explode.
void spaceDuel_ExplosionStart(void) {
    omObjData *obj;
    ExplosionWork *work;
    s32 index;

    index = 0;
    if (spaceDuel_matchState == MATCH_CHALLENGER_WINS) {
        index = 1;
    }
    if (spaceDuel_matchState == MATCH_OPPONENT_WINS) {
        index = 0;
    }
    if (spaceDuel_matchState != MATCH_DRAW) {
        obj = omAddObj(16, 0, 0, -1, spaceDuel_ExplosionMain);
        work = obj->data = HuMemAllocTag(sizeof(ExplosionWork), OM_OBJ_TAG);
        work->modelScale = 0.0f;
        work->effectScale = 0.0f;
        work->time = 0;
        work->index = index;
        work->objScale = 1.0f;
        HmfModelObjAttrSet(*spaceDuel_bombs[work->index]->omObj1->model, 0x20000, 0x20000);
        Hu3DModelRemakeStatic(*spaceDuel_bombs[work->index]->omObj1->model);
        Hu3DModelVtxBufferCopy(*spaceDuel_bombs[work->index]->omObj1->model);
        Hu3DExplodeSpinAngle = 0.0f;
    }
}

// The bomb swells and bursts, with an explosion above it.
void spaceDuel_ExplosionMain(omObjData *obj) {
    ExplosionWork *work = obj->data;

    work->objScale += 0.01f;
    if (work->objScale < 1.3f) {
        spaceDuel_bombs[work->index]->scale.x = work->objScale;
        spaceDuel_bombs[work->index]->scale.y = work->objScale;
        spaceDuel_bombs[work->index]->scale.z = work->objScale;
        return;
    }
    if (work->modelScale == 0.0f) {
        Hu3DModelAttrChange(spaceDuel_explosionModel, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(spaceDuel_explosionModel, spaceDuel_bombs[work->index]->coords.x, spaceDuel_bombs[work->index]->coords.y + 250.0f, spaceDuel_bombs[work->index]->coords.z);
        Hu3DModelScaleSet(spaceDuel_explosionModel, 5.0f, 5.0f, 5.0f);
        Hu3DMotionAttrChange(spaceDuel_explosionModel, HU3D_MOTATTR_PAUSE, 0);
        Hu3DMotionSpeedSet(spaceDuel_explosionModel, 2.5f);
        omVibrate(mbKettouLoser, 20, 0, 20);
        HuAudSeqFadeOut(45);
        HuAudFXPlay(0x3C7);
        spaceDuel_endSound = HuAudFXPlay(0x4B5);
    }
    Hu3DModelExplodeSet(*spaceDuel_bombs[work->index]->omObj1->model, work->modelScale, work->effectScale, 2);
    Hu3DExplodeSpinAngle += 20.0f;
    if (work->modelScale < 1.0f) {
        work->modelScale += 0.02f;
    }
    Hu3DModelScaleSet(*spaceDuel_bombs[work->index]->omObj1->model, work->effectScale, work->effectScale, work->effectScale);
    work->effectScale += 0.4f;
    work->time++;
    if (work->time == 2) {
        spaceDuel_signal = 1;
    }
    if (work->effectScale >= 16.0f) {
        MBModelDispOff(spaceDuel_bombs[work->index]);
        omDelObj(obj);
    }
}

// Lets a bomb float up and down.
void spaceDuel_BombFloatCreate(s32 index) {
    f32 speeds[2] = { 2.5f, -2.5f };
    f32 accels[2] = { 1.0f, -1.0f };
    omObjData *obj;
    FloatWork *work;

    obj = omAddObj(16, 0, 0, -1, spaceDuel_BombFloatMain);
    work = obj->data = HuMemAllocTag(sizeof(FloatWork), OM_OBJ_TAG);
    work->speed = speeds[index];
    work->accel = accels[index];
    work->index = index;
}

// Moves the floating bomb.
void spaceDuel_BombFloatMain(omObjData *obj) {
    FloatWork *work = obj->data;

    spaceDuel_bombs[work->index]->coords.y += work->speed;
    work->speed += work->accel * 0.1f;
    if (work->speed >= 1.0) {
        work->speed = 1.0f;
        work->accel = -work->accel;
    }
    if (work->speed <= -1.0) {
        work->speed = -1.0f;
        work->accel = -work->accel;
    }
}
