/*
 * Rock, Paper, Mario, the duel of Bowser Land.
 *
 * Both players choose one of three figures with A, B or Z. As in rock, paper, scissors each figure
 * beats one other (CHOICE_...). A player who does not choose in time loses.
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

// shows "READY" for the player who has chosen
#define CONFIRM_CHOICE(no, x)                                                                                                      \
    work->isChosen[no]++;                                                                                                          \
    bowserDuel_readyTexts[no] = GMesCreate(GMES_MES_TEXT, "\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78", x, 96, 1.0, 1.0, 0); \
    GMesDurationSet(bowserDuel_readyTexts[no], -1)

/* state of the duel */
enum {
    MATCH_RUNS = 0,
    MATCH_SAME_CHOICE = 1,
    MATCH_CHALLENGER_WINS = 2,
    MATCH_OPPONENT_WINS = 3,
    MATCH_NO_CHOICE = 4, /* nobody chose in time */
    MATCH_ONLY_CHALLENGER = 5, /* only the challenger chose */
    MATCH_ONLY_OPPONENT = 6 /* only the opponent chose */
};

/* the choices, and the button of each */
enum {
    CHOICE_MARIO = 0, /* A, beats Bowser */
    CHOICE_PEACH = 1, /* B, beats Mario */
    CHOICE_BOWSER = 2 /* Z, beats Peach */
};

/* kinds of messages */
enum {
    MESSAGE_PLAIN = 0,
    MESSAGE_PLAYER = 1, /* with the name of a player */
    MESSAGE_RULES = 2, /* stays until START is pressed */
    MESSAGE_WINNER = 3 /* with the winner and the coins */
};

typedef struct ChoiceWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 unk_08[8];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 isChosen[2];
} ChoiceWork;

extern s32 bowserDuel_comKey; // button that the computer player presses in the menu
extern s32 bowserDuel_opponent; // player who was challenged
extern s32 bowserDuel_challenger; // player who started the duel
extern s32 bowserDuel_isTakingPart[]; // the player can be part of the duel
extern s32 bowserDuel_playerNum; // number of players in isTakingPart
extern s32 bowserDuel_signal; // set by a process when it has finished
extern s32 bowserDuel_bet; // coins that both players bet
extern Object *bowserDuel_hostParachute; // parachute on which the host comes down
extern s32 bowserDuel_isPractice; // the duel is played without the board and without a bet
extern s32 bowserDuel_panelPlayers[]; // player of each place on the screen
extern s32 bowserDuel_turn; // current turn of the game
extern s32 bowserDuel_maxBet; // highest bet
extern s32 bowserDuel_minBet; // lowest bet
extern PanelMove bowserDuel_panelMoves[]; // places of the player panels before and after each movement
extern s32 bowserDuel_lastPanelMove; // number of the movement of the panels, 6 also moves the coins
extern s32 bowserDuel_messageFlags; // bit 0: the message ends only when the button is pressed
extern s32 bowserDuel_unusedFlags[]; // set to 0 for each player and never read
extern s32 bowserDuel_messageType; // kind of text in the message and how it is closed
extern s32 bowserDuel_messagePlayer; // player whose name is in the message
extern s32 bowserDuel_message; // number of the message
extern s32 bowserDuel_messageX; // x of the message window
extern s32 bowserDuel_messageY; // y of the message window
extern s32 bowserDuel_readyTexts[]; // text "READY" of each player, -1 none
extern Object *bowserDuel_pillars[]; // the two pillars
extern s16 bowserDuel_titleSprite; // upper sprite during the choice
extern s32 bowserDuel_titleX; // x of the upper sprite
extern s32 bowserDuel_titleY; // y of the upper sprite
extern s32 bowserDuel_choiceSprites[]; // the two lower sprites
extern s32 bowserDuel_choiceX[]; // x of the two lower sprites
extern s32 bowserDuel_choiceY[]; // y of the two lower sprites
extern s16 bowserDuel_titlePos[]; // place of the upper sprite during the choice
extern s32 bowserDuel_choices[]; // choice of each player (CHOICE_...)
extern s16 bowserDuel_choiceFrames[][150]; // some random frames of each second for a computer player, never read
extern s32 bowserDuel_matchState; // state of the round (MATCH_...)
extern s16 bowserDuel_endSound; // sound after the loser has gone
extern Object *bowserDuel_figures[]; // figures of the three choices for each player
extern s32 bowserDuel_winnerFigure; // figure of the winner
extern s32 bowserDuel_loserFigure; // figure of the loser

extern s32 *bowserDuel_playerMotions[]; // motions of each character
extern Vec bowserDuel_hostStartPos; // place where the host lands
extern Vec bowserDuel_hostWaitPos; // place where the host waits during the duel
extern Vec bowserDuel_hostRulePos; // place from which the host explains the rules
extern Vec bowserDuel_challengerPos; // place of the player who started the duel
extern Vec bowserDuel_opponentPos; // place of the opponent
extern Vec bowserDuel_pillarPlayerPos[]; // places of the players behind the pillars
extern Vec bowserDuel_pillarPos[]; // places of the two pillars
extern s16 bowserDuel_choiceSpritePos[][2]; // places of the two lower sprites during the choice
extern Object *bowserDuel_host; // the host of the duel
extern s16 bowserDuel_gridModels[]; // see-through square in front of each pillar
extern s16 bowserDuel_frameModels[]; // frame behind each pillar
extern s16 bowserDuel_titleAnim; // picture of the upper sprite
extern s32 bowserDuel_choiceAnim; // picture of the two lower sprites

void bowserDuel_FadeOut(omObjData *obj);
void bowserDuel_ParachuteShrinkMain(omObjData *obj);
void bowserDuel_FadeOutWait(omObjData *obj);
void bowserDuel_ComKeyStart(s32 cursor, s32 target, s32 mode);
s32 bowserDuel_ComKeyGet(void);
void bowserDuel_PanelMoveMain(omObjData *obj);
void bowserDuel_ComKeyMain(omObjData *obj);
s16 bowserDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed);
s32 bowserDuel_PadGet(void);
void bowserDuel_Init(void);
void bowserDuel_Main(void);
void bowserDuel_ExitWait(omObjData *obj);
void bowserDuel_ChoiceMain(omObjData *obj);
void bowserDuel_ChoiceEnd(omObjData *obj);
void bowserDuel_TimeLimitMain(void);
void bowserDuel_MessageShow(void);
void bowserDuel_PanelMoveStart(s32 index);
void bowserDuel_ExitStart(void);
void bowserDuel_ParachuteShrinkStart(void);
void bowserDuel_OpponentChoose(void);
void bowserDuel_BetChoose(void);
void bowserDuel_ChoiceStart(void);
void bowserDuel_ChoiceSpriteIn(void);
void bowserDuel_ChoiceSpriteOut(void);
void bowserDuel_PillarRise(void);
void bowserDuel_PillarSink(void);
void bowserDuel_LoserFly(void);

// Starts the duel.
void bowserDuel_OvlEntry(void) {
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
    bowserDuel_Init();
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
    omAddPrcObj(bowserDuel_Main, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, bowserDuel_ExitWait);
}

// Sets the start values of the duel.
void bowserDuel_Init(void) {
    s32 mask;
    s32 i;

    bowserDuel_opponent = -1;
    bowserDuel_messageFlags = 0;
    bowserDuel_isPractice = 0;
    if (_CheckFlag(FLAG_BOARD_GAME) == 0) {
        bowserDuel_isPractice = 1;
    }
    mask = mbBoardData.duelPlayerMask;
    if (_CheckFlag(FLAG_DEBUG_MENU)) {
        if (HuPadBtn[0] & A_BUTTON) {
            mask = 1;
            bowserDuel_isPractice = 0;
        }
        if (HuPadBtn[0] & B_BUTTON) {
            mask = 1;
            bowserDuel_isPractice = 1;
        }
    }
    bowserDuel_challenger = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        bowserDuel_challenger++;
    }
    bowserDuel_playerNum = 1;
    bowserDuel_isTakingPart[i] = 1;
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
            bowserDuel_playerNum++;
            bowserDuel_isTakingPart[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        bowserDuel_unusedFlags[i] = 0;
    }
    if (bowserDuel_playerNum == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (bowserDuel_isTakingPart[i] == 1 && i != bowserDuel_challenger) {
                bowserDuel_opponent = i;
                break;
            }
        }
    }
    mbKettouWinner = 0;
    mbKettouLoser = 0;
    bowserDuel_turn = GwSystem.current_turn;
}

// Leaves the duel when the end is reached.
void bowserDuel_ExitWait(omObjData *obj) {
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
void bowserDuel_CameraInit(void) {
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

// The duel: opponent, bet, rules, rounds and winner.
void bowserDuel_Main(void) {
    s16 types[3] = { 0, 2, 6 };
    s32 motions0[5] = { 4, 0x20000, 0x20003, 0x20005, 0x20008 };
    s32 motions1[5] = { 4, 0x70000, 0x7004E, 0, 0x70055 };
    s32 motions2[5] = { 4, 0x8003D, 0x80048, 0, 0x80044 };
    s32 *motions[3] = { motions0, motions1, motions2 };
    s16 models[3];
    MBModelPath *moves[4];
    Vec pos[2];
    s32 winnerSide = 0;
    s32 loserSide = 0;
    s32 effects[3] = { 0xA021F, 0xA021E, 0xA021D };
    f32 angles[2] = { 30.0f, -30.0f };
    s32 files[3] = { 2, 0x800A7, 0x800AA };
    s16 sounds[3] = { 0x411, 0x410, 0x412 };
    s32 character;
    s32 index;
    s32 winner;
    s32 finished;
    s32 rounds;
    s32 alpha;
    s32 time;
    s16 voice;
    u32 theme;
    u16 done;
    s32 i;
    f32 height;
    f32 scale;

    MBBackLoad(38);
    MBCameraNearFarSet(80.0f, 8000.0f);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (bowserDuel_isTakingPart[i] != 0) {
            character = gPlayers[i].character;
            MBPlayerModelCreate(i, bowserDuel_playerMotions[character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 1, 0);
            gPlayers[i].player_obj->coords.x = -1000.0f;
            gPlayers[i].player_obj->coords.y = 0.0f;
            gPlayers[i].player_obj->coords.z = 700.0f;
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 1, 1);
            MBModelTempAllocFree(gPlayers[i].player_obj);
        }
    }
    bowserDuel_host = MBModelFileCreate(0x800A6, 13, 1.0f, 1.0f, files);
    MBGuideFaceCreate(bowserDuel_host, 1, 11, 0x800AD);
    MBVecDirGet(&bowserDuel_host->coords, &bowserDuel_hostStartPos, &bowserDuel_host->rot);
    bowserDuel_host->coords.x = bowserDuel_hostStartPos.x;
    bowserDuel_host->coords.y = 0.0f;
    bowserDuel_host->coords.z = bowserDuel_hostStartPos.z;
    if (bowserDuel_isPractice == 0) {
        bowserDuel_host->velocity.x = bowserDuel_hostStartPos.y;
        bowserDuel_host->velocity.y = 7.5f;
        bowserDuel_host->velocity.z = 0.0f;
        bowserDuel_hostParachute = MBModelFileCreate(0xA019D, 13, 1.0f, 1.0f, NULL);
        bowserDuel_hostParachute->coords.x = bowserDuel_hostStartPos.x;
        bowserDuel_hostParachute->coords.y = 0.0f;
        bowserDuel_hostParachute->coords.z = bowserDuel_hostStartPos.z;
        bowserDuel_hostParachute->velocity.x = bowserDuel_hostStartPos.y;
        bowserDuel_hostParachute->velocity.y = 7.5f;
        bowserDuel_hostParachute->velocity.z = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        bowserDuel_pillars[i] = MBModelCreate(14, NULL);
        bowserDuel_pillars[i]->coords.x = bowserDuel_pillarPos[i].x;
        bowserDuel_pillars[i]->coords.y = 0.0f;
        bowserDuel_pillars[i]->coords.z = bowserDuel_pillarPos[i].z;
        bowserDuel_pillars[i]->scale.y = 0.0f;
        MBModelDispOff(bowserDuel_pillars[i]);
    }
    bowserDuel_choiceAnim = espFileLoad(0xA0222);
    for (i = 0; i < 2; i++) {
        bowserDuel_choiceSprites[i] = InitEspriteSlot(bowserDuel_choiceAnim, 1, 1);
        bowserDuel_choiceX[i] = bowserDuel_choiceSpritePos[i][0];
        bowserDuel_choiceY[i] = bowserDuel_choiceSpritePos[i][1];
        espPosSet(bowserDuel_choiceSprites[i], bowserDuel_choiceX[i], bowserDuel_choiceY[i]);
        espPriSet(bowserDuel_choiceSprites[i], 0xF000);
    }
    bowserDuel_titleAnim = espFileLoad(0xA0221);
    bowserDuel_titleSprite = InitEspriteSlot(bowserDuel_titleAnim, 1, 1);
    bowserDuel_titleX = bowserDuel_titlePos[0];
    bowserDuel_titleY = bowserDuel_titlePos[1];
    espPosSet(bowserDuel_titleSprite, bowserDuel_titleX, bowserDuel_titleY);
    espPriSet(bowserDuel_titleSprite, 0xF000);
    for (i = 0; i < 3; i++) {
        bowserDuel_figures[i * 2] = MBModelCreate(types[i], motions[i]);
        Hu3DModelTaskModeSet(*bowserDuel_figures[i * 2]->omObj1->model, 0);
        bowserDuel_figures[i * 2]->coords.x = 0.0f;
        bowserDuel_figures[i * 2]->coords.y = 0.0f;
        bowserDuel_figures[i * 2]->coords.z = 600.0f;
        MBModelDispOff(bowserDuel_figures[i * 2]);
        bowserDuel_figures[i * 2]->scale.x = 1.2f;
        bowserDuel_figures[i * 2]->scale.y = 1.2f;
        bowserDuel_figures[i * 2]->scale.z = 1.2f;
        bowserDuel_figures[i * 2 + 1] = MBModelLinkCreate(bowserDuel_figures[i * 2]);
        Hu3DModelTaskModeSet(*bowserDuel_figures[i * 2 + 1]->omObj1->model, 0);
        bowserDuel_figures[i * 2 + 1]->coords.x = 0.0f;
        bowserDuel_figures[i * 2 + 1]->coords.y = 0.0f;
        bowserDuel_figures[i * 2 + 1]->coords.z = 600.0f;
        MBModelDispOff(bowserDuel_figures[i * 2 + 1]);
        models[i] = ModelRead3(effects[i], 0x689);
        Hu3DModelColorChangeInit(models[i]);
        bowserDuel_figures[i * 2 + 1]->scale.x = 1.2f;
        bowserDuel_figures[i * 2 + 1]->scale.y = 1.2f;
        bowserDuel_figures[i * 2 + 1]->scale.z = 1.2f;
    }
    for (i = 0; i < 2; i++) {
        bowserDuel_gridModels[i] = ModelRead3(0xA020D, 0x289);
        Hu3DModelPosSet(bowserDuel_gridModels[i], bowserDuel_pillarPos[i].x, 120.0f, bowserDuel_pillarPos[i].z + 250.0f);
        Hu3DModelColorChangeInit(bowserDuel_gridModels[i]);
        Hu3DModelTPLvlSet(bowserDuel_gridModels[i], 128);
        bowserDuel_frameModels[i] = ModelRead3(0xA020E, 0x699);
        Hu3DModelPosSet(bowserDuel_frameModels[i], bowserDuel_pillarPos[i].x, 0.0f, bowserDuel_pillarPos[i].z - 250.0f);
    }
    HmfModelData[bowserDuel_frameModels[0]].pos.x = bowserDuel_pillarPos[0].x - 50.0f;
    HmfModelData[bowserDuel_frameModels[1]].pos.x = bowserDuel_pillarPos[1].x + 50.0f;
    HmfModelData[bowserDuel_gridModels[0]].pos.x = bowserDuel_pillarPos[0].x + 35.0f;
    HmfModelData[bowserDuel_gridModels[1]].pos.x = bowserDuel_pillarPos[1].x - 35.0f;
    PlayMusic(37);
    InitFadeIn(0, 16);
    if (bowserDuel_isPractice == 0) {
        for (;; HuPrcVSleep()) {
            bowserDuel_hostParachute->velocity.x = bowserDuel_host->velocity.x;
            bowserDuel_host->velocity.x -= bowserDuel_host->velocity.y;
            if (bowserDuel_host->velocity.x <= bowserDuel_host->coords.y) {
                bowserDuel_host->velocity.x = bowserDuel_host->coords.y;
                break;
            }
        }
        bowserDuel_ParachuteShrinkStart();
        index = (bowserDuel_playerNum == 4) ? 0 : -1;
        if (bowserDuel_playerNum == 3) {
            index = 6;
        }
        if (index != -1) {
            bowserDuel_PanelMoveStart(index);
            WAIT_UNTIL(bowserDuel_signal != 0);
            HuAudFXPlay(232);
            omAddPrcObj(bowserDuel_OpponentChoose, 0x12, 0, 0);
            bowserDuel_signal = 0;
            WAIT_UNTIL(bowserDuel_signal != 0);
            bowserDuel_PanelMoveStart(1);
            WAIT_UNTIL(bowserDuel_signal != 0);
            bowserDuel_PanelMoveStart(2);
            WAIT_UNTIL(bowserDuel_signal != 0);
        } else {
            bowserDuel_PanelMoveStart(7);
            WAIT_UNTIL(bowserDuel_signal != 0);
        }
        MBVsSprCreateY(160.0f, 90.0f);
        HuPrcSleep(10);
        bowserDuel_lastPanelMove = 1;
        bowserDuel_PanelMoveStart(3);
        WAIT_UNTIL(bowserDuel_signal != 0);
        omAddPrcObj(bowserDuel_BetChoose, 0x12, 0, 0);
        bowserDuel_signal = 0;
        WAIT_UNTIL(bowserDuel_signal != 0);
        bowserDuel_PanelMoveStart(4);
        MBVsSprKill();
        WAIT_UNTIL(bowserDuel_signal != 0);
    }
    gPlayers[bowserDuel_challenger].player_obj->coords.x = -400.0f;
    gPlayers[bowserDuel_opponent].player_obj->coords.x = 400.0f;
    MBMotionShiftSet(gPlayers[bowserDuel_challenger].player_obj, 0, 0, 5, 2);
    moves[0] = MBModelPathCreate(gPlayers[bowserDuel_challenger].player_obj, 15.0f, 1, &bowserDuel_challengerPos);
    MBMotionShiftSet(gPlayers[bowserDuel_opponent].player_obj, 0, 0, 5, 2);
    moves[1] = MBModelPathCreate(gPlayers[bowserDuel_opponent].player_obj, 15.0f, 1, &bowserDuel_opponentPos);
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
    MBMotionShiftSet(gPlayers[bowserDuel_challenger].player_obj, 2, 0, 5, 2);
    MBMotionShiftSet(gPlayers[bowserDuel_opponent].player_obj, 2, 0, 5, 2);
    moves[0] = MBModelPathCreate(bowserDuel_host, 30.0f, 1, &bowserDuel_hostRulePos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    bowserDuel_host->rot.x = sinf(0.34906584f);
    bowserDuel_host->rot.y = 0.0f;
    bowserDuel_host->rot.z = cosf(0.34906584f);
    bowserDuel_host->omObj1->rot.z = 20.0f;
    HuAudFXPlay(232);
    bowserDuel_message = 0x220;
    bowserDuel_messageX = 90;
    bowserDuel_messageY = 47;
    bowserDuel_messageType = MESSAGE_RULES;
    omAddPrcObj(bowserDuel_MessageShow, 0x12, 0, 0);
    bowserDuel_signal = 0;
    WAIT_UNTIL(bowserDuel_signal != 0);
    bowserDuel_host->rot.x = sindf(0.0f);
    bowserDuel_host->rot.y = 0.0f;
    bowserDuel_host->rot.z = cosdf(bowserDuel_host->rot.y);
    bowserDuel_host->omObj1->rot.z = 0.0f;
    moves[0] = MBModelPathCreate(bowserDuel_host, 30.0f, 1, &bowserDuel_hostWaitPos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    bowserDuel_host->rot.x = sindf(0.0f);
    bowserDuel_host->rot.y = 0.0f;
    bowserDuel_host->rot.z = cosdf(bowserDuel_host->rot.y);
    HuPrcSleep(15);
    finished = FALSE;
    rounds = 0;
    while (!finished) {
        omAddPrcObj(bowserDuel_ChoiceSpriteIn, 0x12, 0, 0);
        bowserDuel_message = 0x221;
        bowserDuel_messageX = 85;
        bowserDuel_messageY = 70;
        bowserDuel_messageType = MESSAGE_PLAIN;
        omAddPrcObj(bowserDuel_MessageShow, 0x12, 0, 0);
        bowserDuel_signal = 0;
        WAIT_UNTIL(bowserDuel_signal != 0);
        if (rounds == 0) {
            omAddPrcObj(bowserDuel_PillarRise, 0x12, 0, 0);
        }
        MBMotionShiftSet(gPlayers[bowserDuel_challenger].player_obj, 0, 0, 5, 2);
        moves[0] = MBModelPathCreate(gPlayers[bowserDuel_challenger].player_obj, 15.0f, 1, &bowserDuel_pillarPlayerPos[0]);
        MBMotionShiftSet(gPlayers[bowserDuel_opponent].player_obj, 0, 0, 5, 2);
        moves[1] = MBModelPathCreate(gPlayers[bowserDuel_opponent].player_obj, 15.0f, 1, &bowserDuel_pillarPlayerPos[1]);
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
        MBMotionShiftSet(gPlayers[bowserDuel_challenger].player_obj, 2, 0, 5, 2);
        MBMotionShiftSet(gPlayers[bowserDuel_opponent].player_obj, 2, 0, 5, 2);
        HuVecCopyXYZ(&pos[0], bowserDuel_pillarPos[0].x, 0.0f, bowserDuel_pillarPos[0].z);
        HuVecCopyXYZ(&pos[1], bowserDuel_pillarPos[1].x, 0.0f, bowserDuel_pillarPos[1].z);
        MBModelTurnCreate(gPlayers[bowserDuel_challenger].player_obj, &pos[0], 10);
        MBModelTurnCreate(gPlayers[bowserDuel_opponent].player_obj, &pos[1], 10);
        HuPrcSleep(10);
        HuWinAllKill();
        GMesCreate(GMES_MES_START_A);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
        HuPrcSleep(18);
        bowserDuel_signal = 0;
        bowserDuel_matchState = MATCH_RUNS;
        bowserDuel_ChoiceStart();
        while (bowserDuel_matchState == MATCH_RUNS) {
            HuPrcVSleep();
        }
        if (bowserDuel_isPractice != 0 && (bowserDuel_matchState == MATCH_NO_CHOICE || bowserDuel_matchState == MATCH_ONLY_CHALLENGER || bowserDuel_matchState == MATCH_ONLY_OPPONENT)) {
            HuAudSeqFadeOut(60);
        }
        omAddPrcObj(bowserDuel_ChoiceSpriteOut, 0x12, 0, 0);
        HuPrcSleep(60);
        switch (bowserDuel_matchState) {
            case MATCH_CHALLENGER_WINS:
            case MATCH_OPPONENT_WINS:
                GMesCreate(GMES_MES_READY_GO);
                WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
                break;
        }
        switch (bowserDuel_matchState) {
            case MATCH_NO_CHOICE:
            case MATCH_ONLY_CHALLENGER:
            case MATCH_ONLY_OPPONENT:
                switch (bowserDuel_matchState) {
                    case MATCH_NO_CHOICE:
                        mbKettouWinner = -1;
                        mbKettouLoser = -1;
                        break;
                    case MATCH_ONLY_CHALLENGER:
                        mbKettouWinner = bowserDuel_challenger;
                        mbKettouLoser = bowserDuel_opponent;
                        break;
                    case MATCH_ONLY_OPPONENT:
                        mbKettouWinner = bowserDuel_opponent;
                        mbKettouLoser = bowserDuel_challenger;
                        break;
                }
                omAddPrcObj(bowserDuel_PillarSink, 0x12, 0, 0);
                HuPrcSleep(30);
                if (bowserDuel_isPractice == 0) {
                    bowserDuel_PanelMoveStart(2);
                }
                gPlayers[bowserDuel_challenger].player_obj->coords.y = 0.0f;
                gPlayers[bowserDuel_opponent].player_obj->coords.y = -0.0f;
                MBMotionShiftSet(gPlayers[bowserDuel_challenger].player_obj, 3, 0, 5, 2);
                moves[0] = MBModelPathCreate(gPlayers[bowserDuel_challenger].player_obj, 15.0f, 1, &bowserDuel_challengerPos);
                MBMotionShiftSet(gPlayers[bowserDuel_opponent].player_obj, 3, 0, 5, 2);
                moves[1] = MBModelPathCreate(gPlayers[bowserDuel_opponent].player_obj, 15.0f, 1, &bowserDuel_opponentPos);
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
                MBMotionShiftSet(gPlayers[bowserDuel_challenger].player_obj, 2, 0, 5, 2);
                MBMotionShiftSet(gPlayers[bowserDuel_opponent].player_obj, 2, 0, 5, 2);
                HuVecCopyXYZ(&pos[0], gCameraList->pos.x, gPlayers[bowserDuel_challenger].player_obj->coords.y, gCameraList->pos.z);
                HuVecCopyXYZ(&pos[1], gCameraList->pos.x, gPlayers[bowserDuel_challenger].player_obj->coords.y, gCameraList->pos.z);
                MBModelTurnCreate(gPlayers[bowserDuel_challenger].player_obj, &pos[0], 10);
                MBModelTurnCreate(gPlayers[bowserDuel_opponent].player_obj, &pos[1], 10);
                HuPrcSleep(20);
                if (bowserDuel_matchState == MATCH_NO_CHOICE) {
                    if (bowserDuel_isPractice == 0) {
                        MBMotionShiftSet(bowserDuel_host, 1, 0, 5, 0);
                        HuPrcSleep(23);
                        MBMotionShiftSet(bowserDuel_host, 0, 0, 20, 2);
                        HuWinInit();
                        omPauseDisableF = 1;
                        HuAudFXPlay(232);
                        bowserDuel_message = 0x216;
                        bowserDuel_messageX = 90;
                        bowserDuel_messageY = 70;
                        bowserDuel_messageType = MESSAGE_PLAIN;
                        omAddPrcObj(bowserDuel_MessageShow, 0x12, 0, 0);
                        bowserDuel_signal = 0;
                        WAIT_UNTIL(bowserDuel_signal != 0);
                        MBCoinTakeCreate(bowserDuel_challenger, bowserDuel_bet);
                        MBCoinTakeCreateSound(bowserDuel_opponent, bowserDuel_bet, 0);
                        HuAudSeqFadeOut(30);
                        HuPrcSleep(30);
                    }
                    PlayMusic(87);
                    GMesCreate(GMES_MES_DRAW);
                    WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
                    finished = TRUE;
                }
                break;
            case MATCH_SAME_CHOICE:
            case MATCH_CHALLENGER_WINS:
                mbKettouWinner = bowserDuel_challenger;
                mbKettouLoser = bowserDuel_opponent;
                bowserDuel_winnerFigure = bowserDuel_choices[0] * 2;
                bowserDuel_loserFigure = bowserDuel_choices[1] * 2 + 1;
                winnerSide = 0;
                loserSide = 1;
                break;
            case MATCH_OPPONENT_WINS:
                mbKettouWinner = bowserDuel_opponent;
                mbKettouLoser = bowserDuel_challenger;
                bowserDuel_winnerFigure = bowserDuel_choices[1] * 2 + 1;
                bowserDuel_loserFigure = bowserDuel_choices[0] * 2;
                winnerSide = 1;
                loserSide = 0;
                break;
        }
        switch (bowserDuel_matchState) {
            case MATCH_SAME_CHOICE:
            case MATCH_CHALLENGER_WINS:
            case MATCH_OPPONENT_WINS:
                bowserDuel_figures[bowserDuel_winnerFigure]->coords.x = bowserDuel_pillarPos[winnerSide].x;
                bowserDuel_figures[bowserDuel_winnerFigure]->coords.y = 0.0f;
                bowserDuel_figures[bowserDuel_winnerFigure]->coords.z = bowserDuel_pillarPos[winnerSide].z - 25.0f;
                bowserDuel_figures[bowserDuel_loserFigure]->coords.x = bowserDuel_pillarPos[loserSide].x;
                bowserDuel_figures[bowserDuel_loserFigure]->coords.y = 0.0f;
                bowserDuel_figures[bowserDuel_loserFigure]->coords.z = bowserDuel_pillarPos[loserSide].z - 25.0f;
                if (bowserDuel_choices[winnerSide] == CHOICE_BOWSER) {
                    bowserDuel_figures[bowserDuel_winnerFigure]->scale.x = 0.7f;
                    bowserDuel_figures[bowserDuel_winnerFigure]->scale.y = 0.7f;
                    bowserDuel_figures[bowserDuel_winnerFigure]->scale.z = 0.7f;
                    bowserDuel_figures[bowserDuel_winnerFigure]->coords.z -= 25.0f;
                }
                MBModelDispOn(bowserDuel_figures[bowserDuel_winnerFigure]);
                bowserDuel_figures[bowserDuel_winnerFigure]->rot.x = sindf(angles[winnerSide]);
                bowserDuel_figures[bowserDuel_winnerFigure]->rot.y = 0.0f;
                bowserDuel_figures[bowserDuel_winnerFigure]->rot.z = cosdf(angles[winnerSide]);
                if (bowserDuel_choices[loserSide] == CHOICE_BOWSER) {
                    bowserDuel_figures[bowserDuel_loserFigure]->scale.x = 0.7f;
                    bowserDuel_figures[bowserDuel_loserFigure]->scale.y = 0.7f;
                    bowserDuel_figures[bowserDuel_loserFigure]->scale.z = 0.7f;
                    bowserDuel_figures[bowserDuel_loserFigure]->coords.z -= 25.0f;
                }
                MBModelDispOn(bowserDuel_figures[bowserDuel_loserFigure]);
                bowserDuel_figures[bowserDuel_loserFigure]->rot.x = sindf(angles[loserSide]);
                bowserDuel_figures[bowserDuel_loserFigure]->rot.y = 0.0f;
                bowserDuel_figures[bowserDuel_loserFigure]->rot.z = cosdf(angles[loserSide]);
                height = 0.0f;
                for (i = 0; i < 15; i++) {
                    height += 10.0f;
                    bowserDuel_figures[bowserDuel_winnerFigure]->coords.y = height;
                    bowserDuel_figures[bowserDuel_loserFigure]->coords.y = height;
                    HuPrcVSleep();
                }
                if (bowserDuel_matchState != MATCH_SAME_CHOICE) {
                    MBMotionShiftSet(bowserDuel_figures[bowserDuel_winnerFigure], 1, 0, 5, 0);
                    Hu3DMotionMaxTimeGet(1);
                    HuPrcSleep(10);
                    switch (bowserDuel_choices[winnerSide]) {
                        case CHOICE_MARIO:
                            HuAudFXPlayPlayer(0x103, mbKettouWinner);
                            break;
                        case CHOICE_PEACH:
                            HuAudFXPlayPlayer(0x105, mbKettouWinner);
                            break;
                        case CHOICE_BOWSER:
                            HuAudFXPlayPlayer(0x123, mbKettouWinner);
                            break;
                    }
                    if (bowserDuel_choices[winnerSide] == CHOICE_MARIO) {
                        MBMotionShiftSet(bowserDuel_figures[bowserDuel_winnerFigure], 2, 0, 5, 0);
                        Hu3DMotionMaxTimeGet(2);
                        HuPrcSleep(15);
                    } else {
                        HuPrcSleep(10);
                    }
                    HuAudFXPlay(sounds[bowserDuel_choices[winnerSide]]);
                    Hu3DModelAttrChange(models[bowserDuel_choices[winnerSide]], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelPosSet(models[bowserDuel_choices[winnerSide]], bowserDuel_figures[bowserDuel_loserFigure]->coords.x, bowserDuel_figures[bowserDuel_loserFigure]->coords.y + 75.0f, bowserDuel_figures[bowserDuel_loserFigure]->coords.z + 100.0f);
                    alpha = 255;
                    scale = 2.6f;
                    while (scale > 1.0f) {
                        scale -= 0.2f;
                        Hu3DModelScaleSet(models[bowserDuel_choices[winnerSide]], scale, scale, scale);
                        HuPrcVSleep();
                    }
                    i = 0;
                    omVibrate(mbKettouLoser, 20, 0, 20);
                    omAddPrcObj(bowserDuel_LoserFly, 0x12, 0, 0);
                    time = 0;
                    while (alpha > 0) {
                        scale = sindf(i % 360) * 0.3f + 1.0f;
                        Hu3DModelScaleSet(models[bowserDuel_choices[winnerSide]], scale, scale, scale);
                        if (i >= 540) {
                            alpha -= 8;
                            if (alpha < 0) {
                                alpha = 0;
                            }
                        }
                        Hu3DModelTPLvlSet(models[bowserDuel_choices[winnerSide]], alpha);
                        time++;
                        i += 20;
                        if (time == 30) {
                            switch (bowserDuel_choices[loserSide]) {
                                case CHOICE_MARIO:
                                    HuAudFXPlayPlayer(0x111, mbKettouLoser);
                                    break;
                                case CHOICE_PEACH:
                                    HuAudFXPlayPlayer(0x113, mbKettouLoser);
                                    break;
                                case CHOICE_BOWSER:
                                    HuAudFXPlayPlayer(0x124, mbKettouLoser);
                                    break;
                            }
                        }
                        HuPrcVSleep();
                    }
                    Hu3DModelAttrChange(models[bowserDuel_choices[winnerSide]], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                } else {
                    HuPrcSleep(30);
                    for (i = 0; i < 30; i++) {
                        height -= 5.0f;
                        bowserDuel_figures[bowserDuel_winnerFigure]->coords.y = height;
                        bowserDuel_figures[bowserDuel_loserFigure]->coords.y = height;
                        HuPrcVSleep();
                    }
                    MBModelDispOff(bowserDuel_figures[bowserDuel_winnerFigure]);
                    MBModelDispOff(bowserDuel_figures[bowserDuel_loserFigure]);
                }
                if (bowserDuel_isPractice == 0 && bowserDuel_matchState != MATCH_SAME_CHOICE) {
                    bowserDuel_PanelMoveStart(2);
                }
                gPlayers[bowserDuel_challenger].player_obj->coords.y = 0.0f;
                gPlayers[bowserDuel_opponent].player_obj->coords.y = -0.0f;
                MBMotionShiftSet(gPlayers[bowserDuel_challenger].player_obj, 3, 0, 5, 2);
                moves[0] = MBModelPathCreate(gPlayers[bowserDuel_challenger].player_obj, 15.0f, 1, &bowserDuel_challengerPos);
                MBMotionShiftSet(gPlayers[bowserDuel_opponent].player_obj, 3, 0, 5, 2);
                moves[1] = MBModelPathCreate(gPlayers[bowserDuel_opponent].player_obj, 15.0f, 1, &bowserDuel_opponentPos);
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
                MBMotionShiftSet(gPlayers[bowserDuel_challenger].player_obj, 2, 0, 5, 2);
                MBMotionShiftSet(gPlayers[bowserDuel_opponent].player_obj, 2, 0, 5, 2);
                HuVecCopyXYZ(&pos[0], gCameraList->pos.x, gPlayers[mbKettouWinner].player_obj->coords.y, gCameraList->pos.z);
                HuVecCopyXYZ(&pos[1], gCameraList->pos.x, gPlayers[mbKettouLoser].player_obj->coords.y, gCameraList->pos.z);
                MBModelTurnCreate(gPlayers[mbKettouWinner].player_obj, &pos[0], 10);
                MBModelTurnCreate(gPlayers[mbKettouLoser].player_obj, &pos[1], 10);
                HuPrcSleep(20);
                if (bowserDuel_matchState != MATCH_SAME_CHOICE) {
                    HuAudSeqFadeOut(45);
                    if (bowserDuel_isPractice == 0) {
                        MBMotionShiftSet(bowserDuel_host, 1, 0, 5, 0);
                        HuPrcSleep(23);
                        MBMotionShiftSet(bowserDuel_host, 0, 0, 20, 2);
                        HuAudFXPlay(232);
                        HuWinInit();
                        omPauseDisableF = 1;
                        bowserDuel_messagePlayer = mbKettouWinner;
                        bowserDuel_message = 0x215;
                        bowserDuel_messageX = 90;
                        bowserDuel_messageY = 70;
                        bowserDuel_messageType = MESSAGE_WINNER;
                        omAddPrcObj(bowserDuel_MessageShow, 0x12, 0, 0);
                        bowserDuel_signal = 0;
                        WAIT_UNTIL(bowserDuel_signal != 0);
                        MBCoinTakeCreate(mbKettouWinner, bowserDuel_bet * 2);
                        if (bowserDuel_endSound != -1) {
                            HuAudFXFadeOut(bowserDuel_endSound, 40);
                        }
                        HuPrcSleep(30);
                    }
                    PlayMusic(81);
                    winner = mbKettouWinner;
                    theme = bowserDuel_playerMotions[gPlayers[winner].character][5];
                    if (winner == bowserDuel_challenger) {
                        CharVoicePlayPanPlayer(theme, 44, mbKettouWinner);
                    } else {
                        CharVoicePlayPanPlayer(theme, 84, mbKettouWinner);
                    }
                    MBMotionSet(gPlayers[mbKettouWinner].player_obj, 4, 0);
                    MBPlayerEyeMotionSet(&gPlayers[mbKettouWinner], 1);
                    voice = CharFXPlayPlayer(252, mbKettouLoser);
                    if (mbKettouLoser == bowserDuel_challenger) {
                        HuAudFXPanSet(voice, 44);
                    } else {
                        HuAudFXPanSet(voice, 84);
                    }
                    MBMotionSet(gPlayers[mbKettouLoser].player_obj, 5, 0);
                    MBPlayerEyeMotionSet(&gPlayers[mbKettouLoser], 2);
                    GMesCreate(GMES_MES_WINNER, gPlayers[mbKettouWinner].character);
                    WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
                    finished = TRUE;
                } else {
                    MBMotionShiftSet(bowserDuel_host, 1, 0, 5, 0);
                    HuPrcSleep(23);
                    MBMotionShiftSet(bowserDuel_host, 0, 0, 20, 2);
                    HuAudFXPlay(232);
                    HuWinInit();
                    omPauseDisableF = 1;
                    bowserDuel_messagePlayer = mbKettouWinner;
                    bowserDuel_message = 0x222;
                    bowserDuel_messageX = 90;
                    bowserDuel_messageY = 70;
                    bowserDuel_messageType = MESSAGE_WINNER;
                    omAddPrcObj(bowserDuel_MessageShow, 0x12, 0, 0);
                    bowserDuel_signal = 0;
                    WAIT_UNTIL(bowserDuel_signal != 0);
                    rounds++;
                }
                break;
            case MATCH_ONLY_CHALLENGER:
            case MATCH_ONLY_OPPONENT:
                bowserDuel_endSound = HuAudFXPlay(0x4B5);
                HuAudSeqFadeOut(45);
                if (bowserDuel_isPractice == 0) {
                    MBMotionShiftSet(bowserDuel_host, 1, 0, 5, 0);
                    HuPrcSleep(23);
                    MBMotionShiftSet(bowserDuel_host, 0, 0, 20, 2);
                    HuAudFXPlay(232);
                    HuWinInit();
                    omPauseDisableF = 1;
                    bowserDuel_messagePlayer = mbKettouWinner;
                    bowserDuel_message = 0x223;
                    bowserDuel_messageX = 90;
                    bowserDuel_messageY = 70;
                    bowserDuel_messageType = MESSAGE_WINNER;
                    omAddPrcObj(bowserDuel_MessageShow, 0x12, 0, 0);
                    bowserDuel_signal = 0;
                    WAIT_UNTIL(bowserDuel_signal != 0);
                    MBCoinTakeCreate(mbKettouWinner, bowserDuel_bet * 2);
                    if (bowserDuel_endSound != -1) {
                        HuAudFXFadeOut(bowserDuel_endSound, 40);
                    }
                    HuPrcSleep(30);
                }
                PlayMusic(81);
                winner = mbKettouWinner;
                theme = bowserDuel_playerMotions[gPlayers[winner].character][5];
                if (winner == bowserDuel_challenger) {
                    CharVoicePlayPanPlayer(theme, 44, mbKettouWinner);
                } else {
                    CharVoicePlayPanPlayer(theme, 84, mbKettouWinner);
                }
                MBMotionSet(gPlayers[mbKettouWinner].player_obj, 4, 0);
                MBPlayerEyeMotionSet(&gPlayers[mbKettouWinner], 1);
                voice = CharFXPlayPlayer(252, mbKettouLoser);
                if (mbKettouLoser == bowserDuel_challenger) {
                    HuAudFXPanSet(voice, 44);
                } else {
                    HuAudFXPanSet(voice, 84);
                }
                MBMotionSet(gPlayers[mbKettouLoser].player_obj, 5, 0);
                MBPlayerEyeMotionSet(&gPlayers[mbKettouLoser], 2);
                GMesCreate(GMES_MES_WINNER, gPlayers[mbKettouWinner].character);
                WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
                finished = TRUE;
                break;
        }
    }
    HuPrcSleep(8);
    bowserDuel_ExitStart();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows a message with a number or a name.
void bowserDuel_MessageShow(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (bowserDuel_messageType == MESSAGE_PLAYER) {
        sprintf(coins, "%c%c", 24, gPlayers[bowserDuel_messagePlayer].character);
        HuWinInsertMesSizeSet((u32)coins, 0);
    }
    if (bowserDuel_messageType == MESSAGE_WINNER) {
        sprintf(coins, "%d", bowserDuel_bet);
        sprintf(player, "%c%c", 24, gPlayers[bowserDuel_messagePlayer].character);
        HuWinInsertMesSizeSet((u32)player, 0);
        HuWinInsertMesSizeSet((u32)coins, 1);
        HuWinInsertMesSizeSet((u32)player, 2);
    }
    HuWinMesMaxSizeGet(1, size, bowserDuel_message);
    win = bowserDuel_WinCreate(bowserDuel_messageX, bowserDuel_messageY, size[0], size[1], 0, 0, 200);
    if (bowserDuel_messageFlags & 1) {
        MBWinSpinOpen(win);
    }
    if (bowserDuel_messageType == MESSAGE_WINNER) {
        HuWinInsertMesSet(win, (u32)player, 0);
        HuWinInsertMesSet(win, (u32)coins, 1);
        HuWinInsertMesSet(win, (u32)player, 2);
    }
    HuWinMesClear(win);
    HuWinMesSet(win, bowserDuel_message, -1, -1);
    MBWinPairInputWait(win, bowserDuel_challenger, bowserDuel_opponent);
    if (bowserDuel_messageType == MESSAGE_RULES && (gPlayers[bowserDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[bowserDuel_opponent].flags & PLAYER_IS_CPU)) {
        bowserDuel_ComKeyStart(0, 0, CPU_KEY_START);
    }
    while (1) {
        switch (bowserDuel_messageType) {
            case MESSAGE_PLAIN:
            case MESSAGE_PLAYER:
            case MESSAGE_WINNER:
                if (bowserDuel_messageFlags & 1) {
                    MBWinSpinClose(win);
                } else {
                    HuWinKill(win);
                }
                bowserDuel_signal = 1;
                omDelPrcObj(NULL);
                break;
            case MESSAGE_RULES:
                if ((gPlayers[bowserDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[bowserDuel_opponent].flags & PLAYER_IS_CPU)) {
                    pressed = bowserDuel_ComKeyGet() & START_BUTTON;
                } else {
                    pressed = bowserDuel_PadGet() & START_BUTTON;
                }
                if (pressed != 0) {
                    HuAudFXPlay(2);
                    bowserDuel_signal = 1;
                    HuWinKill(win);
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Opens a message window.
s16 bowserDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed) {
    s16 win;

    win = HuWinCreate(x, y, w, h, arg4, flags);
    HuWinAttrChange(win, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    HuWinMesSpeedSet(win, 0);
    HuWinStub(win);
    HuWinBGTPLvlSet(win, speed);
    if (bowserDuel_opponent != -1) {
        HuWinPadMaskSet(win, (1 << gPlayers[bowserDuel_challenger].port) | (1 << gPlayers[bowserDuel_opponent].port));
    } else {
        HuWinPadMaskSet(win, 1 << gPlayers[bowserDuel_challenger].port);
    }
    return win;
}

// Buttons of the players of the duel.
s32 bowserDuel_PadGet(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[bowserDuel_challenger].flags & PLAYER_IS_CPU)) {
        keys = ContBtnDown[gPlayers[bowserDuel_challenger].port];
    }
    if (bowserDuel_opponent != -1 && keys == 0) {
        if (!(gPlayers[bowserDuel_opponent].flags & PLAYER_IS_CPU)) {
            keys = ContBtnDown[gPlayers[bowserDuel_opponent].port];
        }
    }
    return keys;
}

// Moves the panels of the players to their places.
void bowserDuel_PanelMoveStart(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    bowserDuel_signal = 0;
    obj = omAddObj(0x12, 0, 0, -1, bowserDuel_PanelMoveMain);
    work = obj->data = HuMemAllocTag(52, OM_OBJ_TAG);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (bowserDuel_isTakingPart[i] != 0) {
            status = &mbStatusData[i];
            if (i == bowserDuel_challenger) {
                slot = 3;
            } else if (i == bowserDuel_opponent) {
                slot = 2;
            } else {
                slot = others;
                bowserDuel_panelPlayers[slot] = i;
                others = slot + 1;
            }
            if (bowserDuel_panelMoves[index].pos[slot][0] != -1) {
                status->xPos = bowserDuel_panelMoves[index].pos[slot][0];
            }
            if (bowserDuel_panelMoves[index].pos[slot][1] != -1) {
                status->yPos = bowserDuel_panelMoves[index].pos[slot][1];
            }
            MBStatusPosSet(i, status->xPos, status->yPos);
            status->moveFrames = bowserDuel_panelMoves[index].time - 1;
            if (bowserDuel_panelMoves[index].pos[slot][2] != -1) {
                status->targetX = bowserDuel_panelMoves[index].pos[slot][2];
            }
            if (bowserDuel_panelMoves[index].pos[slot][3] != -1) {
                status->targetY = bowserDuel_panelMoves[index].pos[slot][3];
            }
            status->speedX = status->accelX = 2.0f * (status->targetX - status->xPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
            status->speedY = status->accelY = 2.0f * (status->targetY - status->yPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
        }
    }
    if (bowserDuel_lastPanelMove == 1) {
        status = &mbStatusData[bowserDuel_challenger];
        mbVsSprVel.x = mbStatusMoveAccel.x = status->accelX;
        mbVsSprVel.y = mbStatusMoveAccel.y = status->accelY;
        mbStatusMoveTime = bowserDuel_panelMoves[index].time - 1;
    }
}

// Waits until all panels are in place.
void bowserDuel_PanelMoveMain(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (bowserDuel_isTakingPart[i] != 0) {
            BoardStatus *status = &mbStatusData[i];

            if (status->moveFrames == 0) {
                status->xPos = status->targetX;
                status->yPos = status->targetY;
                count++;
            }
        }
    }
    if (count == bowserDuel_playerNum) {
        bowserDuel_signal = 1;
        omDelObj(obj);
    }
}

// Starts the end of the duel.
void bowserDuel_ExitStart(void) {
    omAddObj(0x10, 0, 0, -1, bowserDuel_FadeOut);
    GMesDelaySet(60);
}

// Fades out after the message.
void bowserDuel_FadeOut(omObjData *obj) {
    if (GMesBusyCheck() == 0) {
        InitFadeOut(0, 20);
        if (bowserDuel_isPractice != 0) {
            HuAudFXFadeOutAll(20);
        }
        obj->func = bowserDuel_FadeOutWait;
    }
}

// Leaves the duel when the fade is over.
void bowserDuel_FadeOutWait(omObjData *obj) {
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
void bowserDuel_ParachuteShrinkStart(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, bowserDuel_ParachuteShrinkMain);
    work = obj->data = HuMemAllocTag(sizeof(ShrinkWork), OM_OBJ_TAG);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

// Turns the parachute over and makes it smaller until it is gone.
void bowserDuel_ParachuteShrinkMain(omObjData *obj) {
    ShrinkWork *work = obj->data;

    bowserDuel_hostParachute->scale.x += work->scaleSpeed;
    bowserDuel_hostParachute->scale.y += work->scaleSpeed;
    bowserDuel_hostParachute->scale.z += work->scaleSpeed;
    bowserDuel_hostParachute->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        MBModelDispOff(bowserDuel_hostParachute);
        omDelObj(obj);
    }
}

// The player chooses the opponent.
void bowserDuel_OpponentChoose(void) {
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
    win = bowserDuel_WinCreate(70, 178, size[0], size[1], 0, 0, 200);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x212, -1, -1);
    cursor = 0;
    count = bowserDuel_playerNum - 1;
    if (bowserDuel_playerNum == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < bowserDuel_playerNum; i++) {
        rows[i] = *src++;
    }
    sprite = InitEspriteSlot(espFileLoad(66), 1, 1);
    espDispOn(sprite);
    if (gPlayers[bowserDuel_challenger].flags & PLAYER_IS_CPU) {
        bowserDuel_ComKeyStart(cursor, 0, CPU_KEY_OPPONENT);
    }
    while (1) {
        keys = bowserDuel_PadGet();
        if (gPlayers[bowserDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = bowserDuel_ComKeyGet();
        }
        if ((keys & A_BUTTON) && BoardSpaceGet(bowserDuel_panelPlayers[cursor], 1)) {
            HuAudFXPlay(2);
            bowserDuel_signal = 1;
            bowserDuel_opponent = bowserDuel_panelPlayers[cursor];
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
void bowserDuel_BetChoose(void) {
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

    turn = bowserDuel_turn;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(bowserDuel_challenger)->coins;
    otherCoins = BoardPlayerGet(bowserDuel_opponent)->coins;
    bowserDuel_maxBet = ownCoins;
    if (ownCoins > otherCoins) {
        bowserDuel_maxBet = otherCoins;
    }
    kind++;
    while (bowserDuel_maxBet < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    bowserDuel_bet = bowserDuel_minBet = minBets[kind];
    x = 47;
    y = 46;
    bet = bowserDuel_bet;
    sprintf(header, "", bet);
    HuWinInsertMesSizeSet((u32)header, 0);
    HuWinMesMaxSizeGet(1, size, 0x213);
    win = bowserDuel_WinCreate(24, 72, size[0], size[1], 0, 0, 200);
    HuWinInsertMesSet(win, (u32)header, 0);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x213, -1, -1);
    HuPrcVSleep();
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS);
    BET_DRAW(win, bet);
    MBWinInputWait(win, bowserDuel_challenger);
    MBPlayerCoinAdd(bowserDuel_challenger, -bowserDuel_bet);
    MBPlayerCoinAdd(bowserDuel_opponent, -bowserDuel_bet);
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE, WIN_ATTR_OVERWRITE);
    if (gPlayers[bowserDuel_challenger].flags & PLAYER_IS_CPU) {
        bowserDuel_ComKeyStart(bowserDuel_bet, bowserDuel_maxBet, CPU_KEY_BET);
    }
    while (1) {
        bowserDuel_bet = bet;
        keys = ContBtnDown[gPlayers[bowserDuel_challenger].port];
        if (gPlayers[bowserDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = bowserDuel_ComKeyGet();
        }
        if (keys & A_BUTTON) {
            HuAudFXPlay(2);
            HuWinPauseF = 0;
            HuWinKill(win);
            bowserDuel_signal = 1;
            omDelPrcObj(NULL);
        } else if (keys & U_JPAD) {
            if (gPlayers[bowserDuel_challenger].coins > 0 && gPlayers[bowserDuel_opponent].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(bowserDuel_challenger, -1);
                MBPlayerCoinAdd(bowserDuel_opponent, -1);
            }
        } else if (keys & D_JPAD) {
            if (bet > bowserDuel_minBet) {
                bet--;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(bowserDuel_challenger, 1);
                MBPlayerCoinAdd(bowserDuel_opponent, 1);
            }
        } else if (keys & L_JPAD) {
            if (bet - 10 >= bowserDuel_minBet) {
                bet -= 10;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(bowserDuel_challenger, 10);
                MBPlayerCoinAdd(bowserDuel_opponent, 10);
            }
        } else if (keys & R_JPAD) {
            if (gPlayers[bowserDuel_challenger].coins >= 10 && gPlayers[bowserDuel_opponent].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(bowserDuel_challenger, -10);
                MBPlayerCoinAdd(bowserDuel_opponent, -10);
            }
        }
        HuPrcVSleep();
    }
}

// The players choose one of the three figures. The computer players choose here at random.
void bowserDuel_ChoiceStart(void) {
    omObjData *obj;
    ChoiceWork *work;
    s32 playerNo;
    s32 count;
    s32 side;
    s32 row;
    s32 slot;
    s32 i;

    obj = omAddObj(16, 0, 0, -1, bowserDuel_ChoiceMain);
    work = obj->data = HuMemAllocTag(sizeof(ChoiceWork), OM_OBJ_TAG);
    bowserDuel_choices[0] = 0;
    bowserDuel_choices[1] = 0;
    count = 0;
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            playerNo = bowserDuel_challenger;
        } else {
            playerNo = bowserDuel_opponent;
        }
        switch (gPlayers[playerNo].cpu_difficulty) {
            case 0:
                count = (rand8() & 3) + 3;
                break;
            case 1:
                count = (rand8() & 3) + 7;
                break;
            case 2:
                count = (rand8() & 3) + 9;
                break;
        }
        for (row = 0; row < 5; row++) {
            for (i = 0; i < 30; i++) {
                bowserDuel_choiceFrames[side][row * 30 + i] = 0;
            }
            for (i = 0; i < count; i++) {
                while (TRUE) {
                    slot = rand8() % 30;
                    if (bowserDuel_choiceFrames[side][row * 30 + slot] == 0) {
                        bowserDuel_choiceFrames[side][row * 30 + slot] = 1;
                        break;
                    }
                }
            }
        }
        espDispOn(bowserDuel_titleSprite);
    }
    work->time = 0;
    work->unk_28 = 5;
    work->unk_00 = 0;
    work->isChosen[0] = 0;
    work->isChosen[1] = 0;
    if (gPlayers[bowserDuel_challenger].flags & PLAYER_IS_CPU) {
        bowserDuel_choices[0] = rand8() % 3;
    }
    if (gPlayers[bowserDuel_opponent].flags & PLAYER_IS_CPU) {
        bowserDuel_choices[1] = rand8() % 3;
    }
    bowserDuel_readyTexts[0] = -1;
    bowserDuel_readyTexts[1] = -1;
}

// Reads the buttons of the players.
void bowserDuel_ChoiceMain(omObjData *obj) {
    ChoiceWork *work = obj->data;

    if (!(gPlayers[bowserDuel_challenger].flags & PLAYER_IS_CPU)) {
        if (work->isChosen[0] == 0) {
            switch (HuPadBtnDown[gPlayers[bowserDuel_challenger].port]) {
                case A_BUTTON:
                    bowserDuel_choices[0] = CHOICE_MARIO;
                    CONFIRM_CHOICE(0, 100);
                    break;
                case B_BUTTON:
                    bowserDuel_choices[0] = CHOICE_PEACH;
                    CONFIRM_CHOICE(0, 100);
                    break;
                case Z_TRIG:
                    bowserDuel_choices[0] = CHOICE_BOWSER;
                    CONFIRM_CHOICE(0, 100);
                    break;
            }
        }
    } else if (work->time == 30) {
        CONFIRM_CHOICE(0, 100);
    }
    if (!(gPlayers[bowserDuel_opponent].flags & PLAYER_IS_CPU)) {
        if (work->isChosen[1] == 0) {
            switch (HuPadBtnDown[gPlayers[bowserDuel_opponent].port]) {
                case A_BUTTON:
                    bowserDuel_choices[1] = CHOICE_MARIO;
                    CONFIRM_CHOICE(1, 220);
                    break;
                case B_BUTTON:
                    bowserDuel_choices[1] = CHOICE_PEACH;
                    CONFIRM_CHOICE(1, 220);
                    break;
                case Z_TRIG:
                    bowserDuel_choices[1] = CHOICE_BOWSER;
                    CONFIRM_CHOICE(1, 220);
                    break;
            }
        }
    } else if (work->time == 30) {
        CONFIRM_CHOICE(1, 220);
    }
    if (work->isChosen[0] != 0 && work->isChosen[1] != 0) {
        if (bowserDuel_choices[0] == CHOICE_MARIO && bowserDuel_choices[1] == CHOICE_BOWSER) {
            bowserDuel_matchState = MATCH_CHALLENGER_WINS;
        } else if (bowserDuel_choices[0] == CHOICE_BOWSER && bowserDuel_choices[1] == CHOICE_MARIO) {
            bowserDuel_matchState = MATCH_OPPONENT_WINS;
        } else if (bowserDuel_choices[0] > bowserDuel_choices[1]) {
            bowserDuel_matchState = MATCH_CHALLENGER_WINS;
        } else if (bowserDuel_choices[0] == bowserDuel_choices[1]) {
            bowserDuel_matchState = MATCH_SAME_CHOICE;
        } else {
            bowserDuel_matchState = MATCH_OPPONENT_WINS;
        }
        work->time = 30;
        obj->func = bowserDuel_ChoiceEnd;
    }
    work->time++;
    if (work->time == 750) {
        omAddPrcObj(bowserDuel_TimeLimitMain, 18, 0, 0);
    }
    if (work->time == 900) {
        if (work->isChosen[0] != 0) {
            bowserDuel_matchState = MATCH_ONLY_CHALLENGER;
        } else if (work->isChosen[1] != 0) {
            bowserDuel_matchState = MATCH_ONLY_OPPONENT;
        } else {
            bowserDuel_matchState = MATCH_NO_CHOICE;
        }
        work->time = 30;
        obj->func = bowserDuel_ChoiceEnd;
    }
}

// Removes the texts "READY" after one second.
void bowserDuel_ChoiceEnd(omObjData *obj) {
    ChoiceWork *work = obj->data;

    work->time--;
    if (work->time == 0) {
        if (bowserDuel_readyTexts[0] != -1) {
            GMesKill(bowserDuel_readyTexts[0]);
        }
        if (bowserDuel_readyTexts[1] != -1) {
            GMesKill(bowserDuel_readyTexts[1]);
        }
        omDelObj(obj);
    }
}

// Computer: chooses the richest opponent.
s32 bowserDuel_RichestChoose(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < bowserDuel_playerNum - 1; i++) {
        if (MBPlayerRankGet(bowserDuel_panelPlayers[i]) == 0 && gPlayers[bowserDuel_panelPlayers[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < bowserDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(bowserDuel_panelPlayers[i]) == 1 && gPlayers[bowserDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < bowserDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(bowserDuel_panelPlayers[i]) == 2 && gPlayers[bowserDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < bowserDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(bowserDuel_panelPlayers[i]) == 3 && gPlayers[bowserDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

// Starts the button presses of the computer.
void bowserDuel_ComKeyStart(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, bowserDuel_ComKeyMain);
    work = obj->data = HuMemAllocTag(sizeof(CpuKeyWork), OM_OBJ_TAG);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    bowserDuel_comKey = 0;
    if (mode == CPU_KEY_OPPONENT) {
        if (gPlayers[bowserDuel_challenger].coins >= 20) {
            count = 0;
            for (i = 0; i < bowserDuel_playerNum - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < MAX_PLAYERS - 1; i++) {
                if (MBPlayerRankGet(bowserDuel_panelPlayers[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < bowserDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(bowserDuel_panelPlayers[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < bowserDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(bowserDuel_panelPlayers[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < bowserDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(bowserDuel_panelPlayers[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < bowserDuel_playerNum - 1; i++) {
                if (leaders[i] != 0 && gPlayers[bowserDuel_panelPlayers[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < bowserDuel_playerNum - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[bowserDuel_panelPlayers[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = bowserDuel_RichestChoose();
            }
        } else {
            work->target = bowserDuel_RichestChoose();
        }
    }
    if (mode == CPU_KEY_BET) {
        i = (MBPlayerRankGet(bowserDuel_challenger) & 3) << 3;
        i |= (MBPlayerRankGet(bowserDuel_opponent) & 3) << 1;
        ownStars = gPlayers[bowserDuel_challenger].stars;
        count = ownStars;
        otherStars = gPlayers[bowserDuel_opponent].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        if (count < 2) {
            i |= 1;
        }
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * bowserDuel_maxBet / 100;
        if (work->target < bowserDuel_minBet) {
            work->target = bowserDuel_minBet;
        }
    }
}

// Presses the buttons for the computer. While it sets the bet it presses up for every difference below
// 10, also if the bet is too high, so that the last test (down) is never reached.
void bowserDuel_ComKeyMain(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    bowserDuel_comKey = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
        case CPU_KEY_START:
            if (work->timer >= 30) {
                bowserDuel_comKey = START_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_A:
            if (work->timer >= 30) {
                bowserDuel_comKey = A_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_OPPONENT:
            if (work->cursor == work->target) {
                bowserDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor < work->target) {
                bowserDuel_comKey = D_JPAD;
                work->cursor++;
                work->timer = 0;
            } else if (work->cursor > work->target) {
                bowserDuel_comKey = U_JPAD;
                work->cursor--;
                work->timer = 0;
            }
            break;
        case CPU_KEY_BET:
            work->cursor = bowserDuel_bet;
            if (work->cursor == work->target) {
                bowserDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor - work->target >= 10) {
                bowserDuel_comKey = L_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target <= -10) {
                bowserDuel_comKey = R_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target < 10) {
                bowserDuel_comKey = U_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target > -10) {
                bowserDuel_comKey = D_JPAD;
                work->timer = 0;
            }
            break;
    }
}

// Button that the computer presses now.
s32 bowserDuel_ComKeyGet(void) {
    return bowserDuel_comKey;
}

// The pictures of the choice come in.
void bowserDuel_ChoiceSpriteIn(void) {
    s32 i;
    s32 time;

    bowserDuel_titleY = bowserDuel_titlePos[1];
    for (time = 0; time < 30; time++) {
        espPosSet(bowserDuel_titleSprite, bowserDuel_titleX, bowserDuel_titleY);
        bowserDuel_titleY += 4;
        for (i = 0; i < 2; i++) {
            espPosSet(bowserDuel_choiceSprites[i], bowserDuel_choiceX[i], bowserDuel_choiceY[i]);
            bowserDuel_choiceY[i] += 4;
        }
        HuPrcVSleep();
    }
    espPosSet(bowserDuel_titleSprite, bowserDuel_titleX, bowserDuel_titleY);
    bowserDuel_titleY += 4;
    HuPrcVSleep();
    espPosSet(bowserDuel_titleSprite, bowserDuel_titleX, bowserDuel_titleY);
    bowserDuel_titleY -= 4;
    HuPrcVSleep();
    espPosSet(bowserDuel_titleSprite, bowserDuel_titleX, bowserDuel_titleY);
    bowserDuel_titleY += 4;
    HuPrcVSleep();
    espPosSet(bowserDuel_titleSprite, bowserDuel_titleX, bowserDuel_titleY);
    omDelPrcObj(NULL);
}

// The pictures of the choice go out.
void bowserDuel_ChoiceSpriteOut(void) {
    s32 i;
    s32 time;

    for (time = 0; time < 20; time++) {
        espPosSet(bowserDuel_titleSprite, bowserDuel_titleX, bowserDuel_titleY);
        bowserDuel_titleY -= 6;
        for (i = 0; i < 2; i++) {
            espPosSet(bowserDuel_choiceSprites[i], bowserDuel_choiceX[i], bowserDuel_choiceY[i]);
            bowserDuel_choiceY[i] -= 6;
        }
        HuPrcVSleep();
    }
    espPosSet(bowserDuel_titleSprite, bowserDuel_titlePos[0], bowserDuel_titlePos[1]);
    omDelPrcObj(NULL);
}

// The pillars come up.
void bowserDuel_PillarRise(void) {
    s32 i;
    s32 time;
    f32 scale;

    for (i = 0; i < 2; i++) {
        MBModelDispOn(bowserDuel_pillars[i]);
    }
    for (time = 0; time < 30; time++) {
        scale = sindf(time * 3) * 0.8f;
        for (i = 0; i < 2; i++) {
            bowserDuel_pillars[i]->scale.y = scale;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// The pillars go down.
void bowserDuel_PillarSink(void) {
    s32 i;
    s32 time;
    f32 scale;

    for (time = 0; time < 30; time++) {
        scale = sindf(time * 3 + 90) * 0.8f;
        for (i = 0; i < 2; i++) {
            bowserDuel_pillars[i]->scale.y = scale;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        MBModelDispOff(bowserDuel_pillars[i]);
    }
    omDelPrcObj(NULL);
}

// The figure of the loser spins and shrinks away; then the one of the winner goes down. The motion is
// chosen with the number of the figure (0 to 5) instead of the player (0 or 1), probably a mistake.
void bowserDuel_LoserFly(void) {
    f32 scaleSpeed;
    f32 angle;
    f32 y;
    s32 i;

    if (bowserDuel_choices[bowserDuel_loserFigure] == CHOICE_MARIO) {
        MBMotionShiftSet(bowserDuel_figures[bowserDuel_loserFigure], 3, 0, 5, 2);
    } else {
        MBMotionShiftSet(bowserDuel_figures[bowserDuel_loserFigure], 3, 0, 5, 0);
    }
    HuPrcSleep(30);
    scaleSpeed = bowserDuel_figures[bowserDuel_loserFigure]->scale.x / 60.0f;
    angle = 0.0f;
    y = 150.0f;
    for (i = 0; i < 60.0f; i++) {
        angle += 30.0f;
        bowserDuel_figures[bowserDuel_loserFigure]->rot.x = sindf(angle);
        bowserDuel_figures[bowserDuel_loserFigure]->rot.y = 0.0f;
        bowserDuel_figures[bowserDuel_loserFigure]->rot.z = cosdf(angle);
        bowserDuel_figures[bowserDuel_loserFigure]->scale.x -= scaleSpeed;
        bowserDuel_figures[bowserDuel_loserFigure]->scale.y -= scaleSpeed;
        bowserDuel_figures[bowserDuel_loserFigure]->scale.z -= scaleSpeed;
        if (i >= 45 && i < 60) {
            if (i == 45) {
                MBMotionShiftSet(bowserDuel_figures[bowserDuel_winnerFigure], 0, 0, 5, 2);
                bowserDuel_endSound = HuAudFXPlay(0x4B5);
            }
            y -= 10.0f;
            bowserDuel_figures[bowserDuel_winnerFigure]->coords.y = y;
            if (i == 59) {
                MBModelDispOff(bowserDuel_figures[bowserDuel_winnerFigure]);
            }
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    omDelPrcObj(NULL);
}

// Counts the time down.
void bowserDuel_TimeLimitMain(void) {
    s32 count;
    s32 timer;

    count = 5;
    timer = 30;
    GMesPosSet(GMesCreate(GMES_MES_TIMER, count, 160, 28), 154.0f, 28.0f);
    HuAudFXPlay(8);
    do {
        timer--;
        if (timer == 0) {
            timer = 30;
            count--;
        }
        GMesTimerValueSet(count);
        if (bowserDuel_signal != 0) {
            GMesTimerEnd();
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    } while (count > 0);
    GMesTimerEnd();
    omDelPrcObj(NULL);
}
