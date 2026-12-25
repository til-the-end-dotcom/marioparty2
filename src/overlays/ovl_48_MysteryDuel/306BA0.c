/*
 * Psychic Safari, the duel of Mystery Land.
 *
 * The players press A and B in turn as fast as they can for five seconds and charge an old stone
 * figure each. The figure with more presses wins the fight; if both have the same number, chance
 * decides.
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
    MESSAGE_PLAIN = 0,
    MESSAGE_PLAYER = 1, /* with the name of a player */
    MESSAGE_RULES = 2, /* stays until START is pressed */
    MESSAGE_WINNER = 3 /* with the winner and the coins */
};

/* the pressing of the buttons and the rings of light around the stones */
typedef struct RingWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 alpha[6];
    /* 0x20 */ s32 unk_20[2];
    /* 0x28 */ s32 alphaSpeed;
} RingWork;

extern s32 mysteryDuel_comKey; // button that the computer player presses in the menu
extern s32 mysteryDuel_opponent; // player who was challenged
extern s32 mysteryDuel_challenger; // player who started the duel
extern s32 mysteryDuel_isTakingPart[]; // the player can be part of the duel
extern s32 mysteryDuel_playerNum; // number of players in isTakingPart
extern s32 mysteryDuel_signal; // set by a process when it has finished
extern s32 mysteryDuel_bet; // coins that both players bet
extern Object *mysteryDuel_hostParachute; // parachute on which the host comes down
extern s32 mysteryDuel_isPractice; // the duel is played without the board and without a bet
extern s32 mysteryDuel_panelPlayers[]; // player of each place on the screen
extern s32 mysteryDuel_turn; // current turn of the game
extern s32 mysteryDuel_maxBet; // highest bet
extern s32 mysteryDuel_minBet; // lowest bet
extern PanelMove mysteryDuel_panelMoves[]; // places of the player panels before and after each movement
extern s32 mysteryDuel_lastPanelMove; // number of the movement of the panels, 6 also moves the coins
extern s32 mysteryDuel_messageFlags; // bit 0: the message ends only when the button is pressed
extern s32 mysteryDuel_unusedFlags[]; // set to 0 for each player and never read
extern s32 mysteryDuel_messageType; // kind of text in the message and how it is closed
extern s32 mysteryDuel_messagePlayer; // player whose name is in the message
extern s32 mysteryDuel_message; // number of the message
extern s32 mysteryDuel_messageX; // x of the message window
extern s32 mysteryDuel_messageY; // y of the message window
extern s32 mysteryDuel_winnerSide; // stone of the winner
extern f32 mysteryDuel_stoneTurnSteps[]; // degrees per frame that each stone turns
extern s16 mysteryDuel_stoneModels[]; // the two stones
extern f32 mysteryDuel_stoneAngles[]; // angle of the two stones
extern f32 mysteryDuel_stoneY; // height of the stones
extern Vec mysteryDuel_stonePos[]; // places of the two stones
extern s32 mysteryDuel_pressCounts[]; // presses of each player
extern s16 mysteryDuel_comPresses[][150]; // frames in which each computer player presses
extern s16 mysteryDuel_ringModels[]; // rings of light around the stones, three each
extern u16 mysteryDuel_buttonASprites[]; // A button of each player
extern u16 mysteryDuel_buttonBSprites[]; // B button of each player
extern f32 mysteryDuel_ringScales[]; // size of the rings
extern s16 mysteryDuel_mashSounds[]; // sound of the power of each stone
extern s16 mysteryDuel_mashPitches[]; // pitch of these sounds, rises with the presses
extern s32 mysteryDuel_matchState; // state of the duel (MATCH_...)

extern s32 *mysteryDuel_playerMotions[]; // motions of each character
extern Vec mysteryDuel_hostStartPos; // place where the host lands
extern Vec mysteryDuel_hostWaitPos; // place where the host waits during the duel
extern Vec mysteryDuel_hostRulePos; // place from which the host explains the rules
extern Vec mysteryDuel_challengerPos; // place of the player who started the duel
extern Vec mysteryDuel_opponentPos; // place of the opponent
extern Vec mysteryDuel_challengerStonePos; // place of the challenger beside the stone
extern Vec mysteryDuel_opponentStonePos; // place of the opponent beside the stone
extern Vec mysteryDuel_challengerBackPos; // place of the challenger while the stones fight
extern Vec mysteryDuel_opponentBackPos; // place of the opponent while the stones fight
extern s16 mysteryDuel_buttonPos[][2]; // places of the pictures of the buttons
extern s16 mysteryDuel_endSound; // sound after the loser's stone was hit
extern Object *mysteryDuel_host; // the host of the duel
extern s16 mysteryDuel_stoneShadowModels[]; // shadows of the two stones
extern s16 mysteryDuel_buttonAAnim; // picture of the A button
extern s16 mysteryDuel_buttonBAnim; // picture of the B button
extern f32 mysteryDuel_stoneX[]; // x of the two stones

void mysteryDuel_FadeOut(omObjData *obj);
void mysteryDuel_EmptyObjMain(omObjData *obj);
void mysteryDuel_ParachuteShrinkMain(omObjData *obj);
void mysteryDuel_FadeOutWait(omObjData *obj);
void mysteryDuel_ComKeyStart(s32 cursor, s32 target, s32 mode);
s32 mysteryDuel_ComKeyGet(void);
void mysteryDuel_PanelMoveMain(omObjData *obj);
void mysteryDuel_ComKeyMain(omObjData *obj);
void mysteryDuel_Main(void);
void mysteryDuel_Init(void);
void mysteryDuel_ExitWait(omObjData *obj);
s16 mysteryDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed);
s32 mysteryDuel_PadGet(void);
void mysteryDuel_MashMain(omObjData *obj);
void mysteryDuel_MessageShow(void);
void mysteryDuel_PanelMoveStart(s32 index);
void mysteryDuel_ExitStart(void);
void mysteryDuel_ParachuteShrinkStart(void);
void mysteryDuel_OpponentChoose(void);
void mysteryDuel_BetChoose(void);
void mysteryDuel_MashCreate(void);
void mysteryDuel_CountdownMain(void);
void mysteryDuel_ScreenShake(void);
void mysteryDuel_StoneTurn(void);
void mysteryDuel_EmptyObjCreate(void);

// Starts the duel.
void mysteryDuel_OvlEntry(void) {
    RectF scissor = { 8.0f, 8.0f, 312.0f, 232.0f };

    omInitObjMan(40, 15);
    omSysObjInit();
    omCameraInit(1);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    CameraScissorSet(0, &scissor);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    mysteryDuel_Init();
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
    omAddPrcObj(mysteryDuel_Main, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, mysteryDuel_ExitWait);
}

// Sets the start values of the duel.
void mysteryDuel_Init(void) {
    s32 mask;
    s32 i;

    mysteryDuel_opponent = -1;
    mysteryDuel_messageFlags = 0;
    mysteryDuel_isPractice = 0;
    if (_CheckFlag(FLAG_BOARD_GAME) == 0) {
        mysteryDuel_isPractice = 1;
    }
    mask = mbBoardData.duelPlayerMask;
    if (_CheckFlag(FLAG_DEBUG_MENU)) {
        if (HuPadBtn[0] & A_BUTTON) {
            mask = 1;
            mysteryDuel_isPractice = 0;
        }
        if (HuPadBtn[0] & B_BUTTON) {
            mask = 1;
            mysteryDuel_isPractice = 1;
        }
    }
    mysteryDuel_challenger = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        mysteryDuel_challenger++;
    }
    mysteryDuel_playerNum = 1;
    mysteryDuel_isTakingPart[i] = 1;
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
            mysteryDuel_playerNum++;
            mysteryDuel_isTakingPart[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        mysteryDuel_unusedFlags[i] = 0;
    }
    if (mysteryDuel_playerNum == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (mysteryDuel_isTakingPart[i] == 1 && i != mysteryDuel_challenger) {
                mysteryDuel_opponent = i;
                break;
            }
        }
    }
    mbKettouWinner = 0;
    mbKettouLoser = 0;
    mysteryDuel_turn = GwSystem.current_turn;
}

// Leaves the duel when the end is reached.
void mysteryDuel_ExitWait(omObjData *obj) {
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
void mysteryDuel_CameraInit(void) {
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

// The duel: opponent, bet, rules, fight and winner.
void mysteryDuel_Main(void) {
    MBModelPath *moves[4];
    Vec pos[2];
    s32 loser = 0;
    f32 steps[4] = { -30.0f, 30.0f, 50.0f, -50.0f };
    s32 files[3] = { 2, 0x800A7, 0x800AA };
    s32 character;
    s32 index;
    s32 winner;
    s32 j;
    s16 voice;
    u32 theme;
    u16 done;
    s32 i;
    f32 speed;
    f32 scale;
    f32 z;

    MBBackLoad(31);
    MBCameraNearFarSet(80.0f, 8000.0f);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (mysteryDuel_isTakingPart[i] != 0) {
            character = gPlayers[i].character;
            MBPlayerModelCreate(i, mysteryDuel_playerMotions[character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 1, 0);
            gPlayers[i].player_obj->coords.x = -1000.0f;
            gPlayers[i].player_obj->coords.y = 0.0f;
            gPlayers[i].player_obj->coords.z = 700.0f;
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 1, 1);
            MBModelTempAllocFree(gPlayers[i].player_obj);
        }
    }
    mysteryDuel_host = MBModelFileCreate(0x800A6, 13, 1.0f, 1.0f, files);
    MBGuideFaceCreate(mysteryDuel_host, 1, 11, 0x800AD);
    MBVecDirGet(&mysteryDuel_host->coords, &mysteryDuel_hostStartPos, &mysteryDuel_host->rot);
    mysteryDuel_host->coords.x = mysteryDuel_hostStartPos.x;
    mysteryDuel_host->coords.y = 0.0f;
    mysteryDuel_host->coords.z = mysteryDuel_hostStartPos.z;
    if (mysteryDuel_isPractice == 0) {
        mysteryDuel_host->velocity.x = mysteryDuel_hostStartPos.y;
        mysteryDuel_host->velocity.y = 7.5f;
        mysteryDuel_host->velocity.z = 0.0f;
        mysteryDuel_hostParachute = MBModelFileCreate(0xA019D, 13, 1.0f, 1.0f, NULL);
        mysteryDuel_hostParachute->coords.x = mysteryDuel_hostStartPos.x;
        mysteryDuel_hostParachute->coords.y = 0.0f;
        mysteryDuel_hostParachute->coords.z = mysteryDuel_hostStartPos.z;
        mysteryDuel_hostParachute->velocity.x = mysteryDuel_hostStartPos.y;
        mysteryDuel_hostParachute->velocity.y = 7.5f;
        mysteryDuel_hostParachute->velocity.z = 0.0f;
    }
    scale = 0.0f;
    for (i = 0; i < 2; i++) {
        mysteryDuel_stoneModels[i] = ModelRead3(0xA0202, 0x699);
        mysteryDuel_stoneShadowModels[i] = ModelRead3(0xD, 0x699);
        Hu3DModelPosSet(mysteryDuel_stoneModels[i], mysteryDuel_stonePos[i].x, mysteryDuel_stonePos[i].y + 237.0207f, mysteryDuel_stonePos[i].z);
        Hu3DModelPosSet(mysteryDuel_stoneShadowModels[i], mysteryDuel_stonePos[i].x, 0.0f, mysteryDuel_stonePos[i].z);
        Hu3DModelScaleSet(mysteryDuel_stoneShadowModels[i], scale, 1.0f, scale);
    }
    for (i = 0; i < 6; i++) {
        mysteryDuel_ringModels[i] = ModelRead3(0xA0208, 0x68D);
        Hu3DModelColorChangeInit(mysteryDuel_ringModels[i]);
    }
    mysteryDuel_buttonAAnim = espFileLoad(0xA01F8);
    mysteryDuel_buttonBAnim = espFileLoad(0xA01F9);
    for (i = 0; i < 2; i++) {
        mysteryDuel_buttonASprites[i] = InitEspriteSlot(mysteryDuel_buttonAAnim, 1, 1);
        mysteryDuel_buttonBSprites[i] = InitEspriteSlot(mysteryDuel_buttonBAnim, 1, 1);
        espPosSet(mysteryDuel_buttonASprites[i], mysteryDuel_buttonPos[i * 2][0], mysteryDuel_buttonPos[i * 2][1]);
        espPosSet(mysteryDuel_buttonBSprites[i], mysteryDuel_buttonPos[i * 2 + 1][0], mysteryDuel_buttonPos[i * 2 + 1][1]);
        espDispOff(mysteryDuel_buttonASprites[i]);
        espDispOff(mysteryDuel_buttonBSprites[i]);
    }
    PlayMusic(37);
    InitFadeIn(0, 16);
    if (mysteryDuel_isPractice == 0) {
        for (;; HuPrcVSleep()) {
            mysteryDuel_hostParachute->velocity.x = mysteryDuel_host->velocity.x;
            mysteryDuel_host->velocity.x -= mysteryDuel_host->velocity.y;
            if (mysteryDuel_host->velocity.x <= mysteryDuel_host->coords.y) {
                mysteryDuel_host->velocity.x = mysteryDuel_host->coords.y;
                break;
            }
        }
        mysteryDuel_ParachuteShrinkStart();
        index = (mysteryDuel_playerNum == 4) ? 0 : -1;
        if (mysteryDuel_playerNum == 3) {
            index = 6;
        }
        if (index != -1) {
            mysteryDuel_PanelMoveStart(index);
            WAIT_UNTIL(mysteryDuel_signal != 0);
            HuAudFXPlay(232);
            omAddPrcObj(mysteryDuel_OpponentChoose, 0x12, 0, 0);
            mysteryDuel_signal = 0;
            WAIT_UNTIL(mysteryDuel_signal != 0);
            mysteryDuel_PanelMoveStart(1);
            WAIT_UNTIL(mysteryDuel_signal != 0);
            mysteryDuel_PanelMoveStart(2);
            WAIT_UNTIL(mysteryDuel_signal != 0);
        } else {
            mysteryDuel_PanelMoveStart(7);
            WAIT_UNTIL(mysteryDuel_signal != 0);
        }
        MBVsSprCreateY(160.0f, 90.0f);
        HuPrcSleep(10);
        mysteryDuel_lastPanelMove = 1;
        mysteryDuel_PanelMoveStart(3);
        WAIT_UNTIL(mysteryDuel_signal != 0);
        omAddPrcObj(mysteryDuel_BetChoose, 0x12, 0, 0);
        mysteryDuel_signal = 0;
        WAIT_UNTIL(mysteryDuel_signal != 0);
        mysteryDuel_PanelMoveStart(4);
        MBVsSprKill();
        WAIT_UNTIL(mysteryDuel_signal != 0);
    }
    gPlayers[mysteryDuel_challenger].player_obj->coords.x = -500.0f;
    gPlayers[mysteryDuel_opponent].player_obj->coords.x = 500.0f;
    MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 0, 0, 5, 2);
    moves[0] = MBModelPathCreate(gPlayers[mysteryDuel_challenger].player_obj, 15.0f, 1, &mysteryDuel_challengerPos);
    MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 0, 0, 5, 2);
    moves[1] = MBModelPathCreate(gPlayers[mysteryDuel_opponent].player_obj, 15.0f, 1, &mysteryDuel_opponentPos);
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
    MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 2, 0, 5, 2);
    MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 2, 0, 5, 2);
    moves[0] = MBModelPathCreate(mysteryDuel_host, 30.0f, 1, &mysteryDuel_hostRulePos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    mysteryDuel_host->rot.x = sinf(0.34906584f);
    mysteryDuel_host->rot.y = 0.0f;
    mysteryDuel_host->rot.z = cosf(0.34906584f);
    mysteryDuel_host->omObj1->rot.z = 20.0f;
    HuAudFXPlay(232);
    mysteryDuel_message = 0x21D;
    mysteryDuel_messageX = 90;
    mysteryDuel_messageY = 47;
    mysteryDuel_messageType = MESSAGE_RULES;
    omAddPrcObj(mysteryDuel_MessageShow, 0x12, 0, 0);
    mysteryDuel_signal = 0;
    WAIT_UNTIL(mysteryDuel_signal != 0);
    mysteryDuel_host->rot.x = sindf(0.0f);
    mysteryDuel_host->rot.y = 0.0f;
    mysteryDuel_host->rot.z = cosdf(mysteryDuel_host->rot.y);
    mysteryDuel_host->omObj1->rot.z = 0.0f;
    moves[0] = MBModelPathCreate(mysteryDuel_host, 30.0f, 1, &mysteryDuel_hostWaitPos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    mysteryDuel_host->rot.x = sindf(0.0f);
    mysteryDuel_host->rot.y = 0.0f;
    mysteryDuel_host->rot.z = cosdf(mysteryDuel_host->rot.y);
    HuPrcSleep(15);
    speed = 0.0f;
    mysteryDuel_stoneY = mysteryDuel_stonePos[0].y;
    while (mysteryDuel_stoneY > 0.0f) {
        for (i = 0; i < 2; i++) {
            HmfModelData[mysteryDuel_stoneModels[i]].pos.y = mysteryDuel_stoneY + 237.0207f;
            Hu3DModelScaleSet(mysteryDuel_stoneShadowModels[i], scale, 1.0f, scale);
        }
        mysteryDuel_stoneY -= speed;
        if (mysteryDuel_stoneY < 0.0f) {
            mysteryDuel_stoneY = 0.0f;
        }
        scale += 4.0 / 28.0;
        speed += 2.0;
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HmfModelData[mysteryDuel_stoneModels[i]].pos.y = 237.0207f;
    }
    omVibrate(mysteryDuel_challenger, 20, 0, 20);
    omVibrate(mysteryDuel_opponent, 20, 0, 20);
    HuAudFXPlay(0x3CD);
    for (i = 0; i < 8; i++) {
        MBCameraScrPosSet(0, 8 - i);
        HuPrcVSleep();
        MBCameraScrPosSet(0, i - 8);
        HuPrcVSleep();
    }
    MBCameraScrPosSet(0, 0);
    MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 0, 0, 5, 2);
    moves[0] = MBModelPathCreate(gPlayers[mysteryDuel_challenger].player_obj, 15.0f, 1, &mysteryDuel_challengerStonePos);
    MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 0, 0, 5, 2);
    moves[1] = MBModelPathCreate(gPlayers[mysteryDuel_opponent].player_obj, 15.0f, 1, &mysteryDuel_opponentStonePos);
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
    MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 2, 0, 5, 2);
    MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 2, 0, 5, 2);
    HuVecCopyXYZ(&pos[0], mysteryDuel_stonePos[0].x, 0.0f, mysteryDuel_stonePos[0].z);
    HuVecCopyXYZ(&pos[1], mysteryDuel_stonePos[1].x, 0.0f, mysteryDuel_stonePos[1].z);
    MBModelTurnCreate(gPlayers[mysteryDuel_challenger].player_obj, &pos[0], 10);
    MBModelTurnCreate(gPlayers[mysteryDuel_opponent].player_obj, &pos[1], 10);
    HuPrcSleep(10);
    MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 1, 0, 5, 0);
    MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 1, 0, 5, 0);
    HuPrcSleep(10);
    mysteryDuel_message = 0x21E;
    mysteryDuel_messageX = 85;
    mysteryDuel_messageY = 70;
    mysteryDuel_messageType = MESSAGE_PLAIN;
    omAddPrcObj(mysteryDuel_MessageShow, 0x12, 0, 0);
    mysteryDuel_signal = 0;
    WAIT_UNTIL(mysteryDuel_signal != 0);
    HuWinAllKill();
    GMesCreate(GMES_MES_START_A);
    WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    HuPrcSleep(18);
    mysteryDuel_mashSounds[0] = HuAudFXPlayPlayer(0x3CE, mysteryDuel_challenger);
    mysteryDuel_mashSounds[1] = HuAudFXPlayPlayer(0x3CE, mysteryDuel_opponent);
    HuAudFXPitchSet(mysteryDuel_mashSounds[0], 0);
    HuAudFXPitchSet(mysteryDuel_mashSounds[1], 0);
    omAddPrcObj(mysteryDuel_CountdownMain, 0x12, 0, 0);
    mysteryDuel_MashCreate();
    MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 6, 0, 5, 2);
    MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 6, 0, 5, 2);
    mysteryDuel_signal = 0;
    mysteryDuel_matchState = MATCH_RUNS;
    mysteryDuel_EmptyObjCreate();
    WAIT_UNTIL(mysteryDuel_signal != 0);
    HuPrcVSleep();
    MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 2, 0, 5, 2);
    MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 2, 0, 5, 2);
    switch (mysteryDuel_matchState) {
        case MATCH_CHALLENGER_WINS:
            mbKettouWinner = mysteryDuel_challenger;
            mbKettouLoser = mysteryDuel_opponent;
            mysteryDuel_winnerSide = 0;
            loser = 1;
            break;
        case MATCH_OPPONENT_WINS:
            mbKettouWinner = mysteryDuel_opponent;
            mbKettouLoser = mysteryDuel_challenger;
            mysteryDuel_winnerSide = 1;
            loser = 0;
            break;
        case MATCH_DRAW:
            mbKettouWinner = -1;
            break;
    }
    HuAudFXFadeOutAll(45);
    if (mbKettouWinner == -1) {
        if (mysteryDuel_isPractice != 0) {
            HuAudSeqFadeOut(60);
        }
        speed = 80.0f;
        mysteryDuel_stoneY = 0.0f;
        while (speed > 0.0f) {
            for (i = 0; i < 2; i++) {
                HmfModelData[mysteryDuel_stoneModels[i]].pos.y = mysteryDuel_stoneY + 237.0207f;
                Hu3DModelScaleSet(mysteryDuel_stoneShadowModels[i], scale, 1.0f, scale);
            }
            scale -= 0.1;
            mysteryDuel_stoneY += speed;
            speed -= 2.0f;
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrChange(mysteryDuel_stoneShadowModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (mysteryDuel_isPractice == 0) {
            mysteryDuel_PanelMoveStart(2);
        }
        gPlayers[mysteryDuel_challenger].player_obj->coords.y = 0.0f;
        gPlayers[mysteryDuel_opponent].player_obj->coords.y = -0.0f;
        MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 3, 0, 5, 2);
        moves[0] = MBModelPathCreate(gPlayers[mysteryDuel_challenger].player_obj, 15.0f, 1, &mysteryDuel_challengerPos);
        MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 3, 0, 5, 2);
        moves[1] = MBModelPathCreate(gPlayers[mysteryDuel_opponent].player_obj, 15.0f, 1, &mysteryDuel_opponentPos);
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
        MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 2, 0, 5, 2);
        MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 2, 0, 5, 2);
        HuPrcSleep(40);
        if (mysteryDuel_isPractice == 0) {
            MBMotionShiftSet(mysteryDuel_host, 1, 0, 5, 0);
            HuPrcSleep(23);
            MBMotionShiftSet(mysteryDuel_host, 0, 0, 20, 2);
            HuAudFXPlay(232);
            HuWinInit();
            omPauseDisableF = 1;
            mysteryDuel_message = 0x216;
            mysteryDuel_messageX = 90;
            mysteryDuel_messageY = 70;
            mysteryDuel_messageType = MESSAGE_PLAIN;
            omAddPrcObj(mysteryDuel_MessageShow, 0x12, 0, 0);
            mysteryDuel_signal = 0;
            WAIT_UNTIL(mysteryDuel_signal != 0);
            MBCoinTakeCreate(mysteryDuel_challenger, mysteryDuel_bet);
            MBCoinTakeCreateSound(mysteryDuel_opponent, mysteryDuel_bet, 0);
            HuAudSeqFadeOut(30);
            HuPrcSleep(30);
        }
        PlayMusic(87);
        GMesCreate(GMES_MES_DRAW);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    } else {
        MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 0, 0, 5, 2);
        moves[0] = MBModelPathCreate(gPlayers[mysteryDuel_challenger].player_obj, 15.0f, 1, &mysteryDuel_challengerBackPos);
        MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 0, 0, 5, 2);
        moves[1] = MBModelPathCreate(gPlayers[mysteryDuel_opponent].player_obj, 15.0f, 1, &mysteryDuel_opponentBackPos);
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
        MBMotionShiftSet(mysteryDuel_host, 1, 0, 5, 0);
        HuPrcSleep(23);
        MBMotionShiftSet(mysteryDuel_host, 0, 0, 20, 2);
        HuWinInit();
        omPauseDisableF = 1;
        HuAudFXPlay(232);
        mysteryDuel_message = 0x21F;
        mysteryDuel_messageX = 85;
        mysteryDuel_messageY = 70;
        mysteryDuel_messageType = MESSAGE_PLAIN;
        omAddPrcObj(mysteryDuel_MessageShow, 0x12, 0, 0);
        mysteryDuel_signal = 0;
        WAIT_UNTIL(mysteryDuel_signal != 0);
        mysteryDuel_stoneY = 0.0f;
        for (i = 0; i < 8; i++) {
            mysteryDuel_stoneY += 4.0f;
            for (j = 0; j < 2; j++) {
                HmfModelData[mysteryDuel_stoneModels[j]].pos.y = mysteryDuel_stoneY + 237.0207f;
            }
            HuPrcVSleep();
        }
        HuPrcSleep(15);
        for (i = 0; i < 2; i++) {
            mysteryDuel_stoneX[i] = mysteryDuel_stonePos[i].x;
            mysteryDuel_stoneAngles[i] = HmfModelData[mysteryDuel_stoneModels[i]].rot.y;
        }
        while (mysteryDuel_stoneX[0] > -1000.0f) {
            for (i = 0; i < 2; i++) {
                mysteryDuel_stoneX[i] += steps[i];
                if (mysteryDuel_stoneAngles[0] >= -45.0f) {
                    mysteryDuel_stoneAngles[i] += mysteryDuel_stoneTurnSteps[i];
                }
                HmfModelData[mysteryDuel_stoneModels[i]].pos.x = mysteryDuel_stoneX[i];
                HmfModelData[mysteryDuel_stoneShadowModels[i]].pos.x = mysteryDuel_stoneX[i];
                HmfModelData[mysteryDuel_stoneModels[i]].rot.y = mysteryDuel_stoneAngles[i];
            }
            HuPrcVSleep();
        }
        HuPrcSleep(15);
        HmfModelData[mysteryDuel_stoneModels[0]].rot.y = 90.0f;
        HmfModelData[mysteryDuel_stoneModels[1]].rot.y = 270.0f;
        while (mysteryDuel_stoneX[0] < -245.0f) {
            for (i = 0; i < 2; i++) {
                mysteryDuel_stoneX[i] += steps[i + 2];
                HmfModelData[mysteryDuel_stoneModels[i]].pos.x = mysteryDuel_stoneX[i];
                HmfModelData[mysteryDuel_stoneShadowModels[i]].pos.x = mysteryDuel_stoneX[i];
            }
            HuPrcVSleep();
        }
        omVibrate(mysteryDuel_challenger, 20, 0, 20);
        omVibrate(mysteryDuel_opponent, 20, 0, 20);
        omAddPrcObj(mysteryDuel_ScreenShake, 0x12, 0, 0);
        HuAudFXPlay(0x3CD);
        mysteryDuel_endSound = HuAudFXPlay(0x4B5);
        /* the stone of the loser is thrown out of the picture */
        speed = 160.0f;
        z = mysteryDuel_stonePos[loser].z;
        mysteryDuel_stoneY = 0.0f;
        mysteryDuel_stoneX[0] = mysteryDuel_stonePos[loser].x;
        while (fabs(mysteryDuel_stoneX[0]) <= 2000.0) {
            Hu3DModelPosSet(mysteryDuel_stoneModels[loser], mysteryDuel_stoneX[0], mysteryDuel_stoneY + 237.0207f, z);
            Hu3DModelPosSet(mysteryDuel_stoneShadowModels[loser], mysteryDuel_stoneX[0], 0.0f, z);
            Hu3DModelScaleSet(mysteryDuel_stoneShadowModels[loser], scale, 1.0f, scale);
            scale = 4.0f - mysteryDuel_stoneY / 100.0f;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            mysteryDuel_stoneY += speed;
            if (loser == 0) {
                mysteryDuel_stoneX[0] -= 400.0f;
            } else {
                mysteryDuel_stoneX[0] += 400.0f;
            }
            HuPrcVSleep();
        }
        HmfModelData[mysteryDuel_stoneModels[loser]].pos.y = 0.0f;
        Hu3DModelAttrChange(mysteryDuel_stoneModels[loser], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        HuPrcSleep(15);
        omAddPrcObj(mysteryDuel_StoneTurn, 0x12, 0, 0);
        HuPrcSleep(15);
        HuAudSeqFadeOut(45);
        if (mysteryDuel_isPractice == 0) {
            mysteryDuel_signal = 0;
            mysteryDuel_PanelMoveStart(2);
        }
        gPlayers[mysteryDuel_challenger].player_obj->coords.y = 0.0f;
        gPlayers[mysteryDuel_opponent].player_obj->coords.y = -0.0f;
        MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 3, 0, 5, 2);
        moves[0] = MBModelPathCreate(gPlayers[mysteryDuel_challenger].player_obj, 15.0f, 1, &mysteryDuel_challengerPos);
        MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 3, 0, 5, 2);
        moves[1] = MBModelPathCreate(gPlayers[mysteryDuel_opponent].player_obj, 15.0f, 1, &mysteryDuel_opponentPos);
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
        MBMotionShiftSet(gPlayers[mysteryDuel_challenger].player_obj, 2, 0, 5, 2);
        MBMotionShiftSet(gPlayers[mysteryDuel_opponent].player_obj, 2, 0, 5, 2);
        HuVecCopyXYZ(&pos[0], gCameraList->pos.x, gPlayers[mbKettouWinner].player_obj->coords.y, gCameraList->pos.z);
        HuVecCopyXYZ(&pos[1], gCameraList->pos.x, gPlayers[mbKettouLoser].player_obj->coords.y, gCameraList->pos.z);
        MBModelTurnCreate(gPlayers[mbKettouWinner].player_obj, &pos[0], 10);
        MBModelTurnCreate(gPlayers[mbKettouLoser].player_obj, &pos[1], 10);
        HuPrcSleep(20);
        if (mysteryDuel_isPractice == 0) {
            HuAudFXPlay(232);
            HuWinInit();
            omPauseDisableF = 1;
            mysteryDuel_messagePlayer = mbKettouWinner;
            mysteryDuel_message = 0x215;
            mysteryDuel_messageX = 90;
            mysteryDuel_messageY = 70;
            mysteryDuel_messageType = MESSAGE_WINNER;
            omAddPrcObj(mysteryDuel_MessageShow, 0x12, 0, 0);
            mysteryDuel_signal = 0;
            WAIT_UNTIL(mysteryDuel_signal != 0);
            MBCoinTakeCreate(mbKettouWinner, mysteryDuel_bet * 2);
            if (mysteryDuel_endSound != -1) {
                HuAudFXFadeOut(mysteryDuel_endSound, 40);
            }
            HuPrcSleep(30);
        }
        PlayMusic(81);
        winner = mbKettouWinner;
        theme = mysteryDuel_playerMotions[gPlayers[winner].character][5];
        if (winner == mysteryDuel_challenger) {
            CharVoicePlayPanPlayer(theme, 44, mbKettouWinner);
        } else {
            CharVoicePlayPanPlayer(theme, 84, mbKettouWinner);
        }
        MBMotionSet(gPlayers[mbKettouWinner].player_obj, 4, 0);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouWinner], 1);
        voice = CharFXPlayPlayer(252, mbKettouLoser);
        if (mbKettouLoser == mysteryDuel_challenger) {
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
    mysteryDuel_ExitStart();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows a message with a number or a name.
void mysteryDuel_MessageShow(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (mysteryDuel_messageType == MESSAGE_PLAYER) {
        sprintf(coins, "%c%c", 24, gPlayers[mysteryDuel_messagePlayer].character);
        HuWinInsertMesSizeSet((u32)coins, 0);
    }
    if (mysteryDuel_messageType == MESSAGE_WINNER) {
        sprintf(coins, "%d", mysteryDuel_bet);
        sprintf(player, "%c%c", 24, gPlayers[mysteryDuel_messagePlayer].character);
        HuWinInsertMesSizeSet((u32)player, 0);
        HuWinInsertMesSizeSet((u32)coins, 1);
        HuWinInsertMesSizeSet((u32)player, 2);
    }
    HuWinMesMaxSizeGet(1, size, mysteryDuel_message);
    win = mysteryDuel_WinCreate(mysteryDuel_messageX, mysteryDuel_messageY, size[0], size[1], 0, 0, 200);
    if (mysteryDuel_messageFlags & 1) {
        MBWinSpinOpen(win);
    }
    if (mysteryDuel_messageType == MESSAGE_WINNER) {
        HuWinInsertMesSet(win, (u32)player, 0);
        HuWinInsertMesSet(win, (u32)coins, 1);
        HuWinInsertMesSet(win, (u32)player, 2);
    }
    HuWinMesClear(win);
    HuWinMesSet(win, mysteryDuel_message, -1, -1);
    MBWinPairInputWait(win, mysteryDuel_challenger, mysteryDuel_opponent);
    if (mysteryDuel_messageType == MESSAGE_RULES && (gPlayers[mysteryDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[mysteryDuel_opponent].flags & PLAYER_IS_CPU)) {
        mysteryDuel_ComKeyStart(0, 0, CPU_KEY_START);
    }
    while (1) {
        switch (mysteryDuel_messageType) {
            case MESSAGE_PLAIN:
            case MESSAGE_PLAYER:
            case MESSAGE_WINNER:
                if (mysteryDuel_messageFlags & 1) {
                    MBWinSpinClose(win);
                } else {
                    HuWinKill(win);
                }
                mysteryDuel_signal = 1;
                omDelPrcObj(NULL);
                break;
            case MESSAGE_RULES:
                if ((gPlayers[mysteryDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[mysteryDuel_opponent].flags & PLAYER_IS_CPU)) {
                    pressed = mysteryDuel_ComKeyGet() & START_BUTTON;
                } else {
                    pressed = mysteryDuel_PadGet() & START_BUTTON;
                }
                if (pressed != 0) {
                    HuAudFXPlay(2);
                    mysteryDuel_signal = 1;
                    HuWinKill(win);
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Opens a message window.
s16 mysteryDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed) {
    s16 win;

    win = HuWinCreate(x, y, w, h, arg4, flags);
    HuWinAttrChange(win, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    HuWinMesSpeedSet(win, 0);
    HuWinStub(win);
    HuWinBGTPLvlSet(win, speed);
    if (mysteryDuel_opponent != -1) {
        HuWinPadMaskSet(win, (1 << gPlayers[mysteryDuel_challenger].port) | (1 << gPlayers[mysteryDuel_opponent].port));
    } else {
        HuWinPadMaskSet(win, 1 << gPlayers[mysteryDuel_challenger].port);
    }
    return win;
}

// Buttons of the players of the duel.
s32 mysteryDuel_PadGet(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[mysteryDuel_challenger].flags & PLAYER_IS_CPU)) {
        keys = ContBtnDown[gPlayers[mysteryDuel_challenger].port];
    }
    if (mysteryDuel_opponent != -1 && keys == 0) {
        if (!(gPlayers[mysteryDuel_opponent].flags & PLAYER_IS_CPU)) {
            keys = ContBtnDown[gPlayers[mysteryDuel_opponent].port];
        }
    }
    return keys;
}

// Moves the panels of the players to their places.
void mysteryDuel_PanelMoveStart(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    mysteryDuel_signal = 0;
    obj = omAddObj(0x12, 0, 0, -1, mysteryDuel_PanelMoveMain);
    work = obj->data = HuMemAllocTag(44, OM_OBJ_TAG);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (mysteryDuel_isTakingPart[i] != 0) {
            status = &mbStatusData[i];
            if (i == mysteryDuel_challenger) {
                slot = 3;
            } else if (i == mysteryDuel_opponent) {
                slot = 2;
            } else {
                slot = others;
                mysteryDuel_panelPlayers[slot] = i;
                others = slot + 1;
            }
            if (mysteryDuel_panelMoves[index].pos[slot][0] != -1) {
                status->xPos = mysteryDuel_panelMoves[index].pos[slot][0];
            }
            if (mysteryDuel_panelMoves[index].pos[slot][1] != -1) {
                status->yPos = mysteryDuel_panelMoves[index].pos[slot][1];
            }
            MBStatusPosSet(i, status->xPos, status->yPos);
            status->moveFrames = mysteryDuel_panelMoves[index].time - 1;
            if (mysteryDuel_panelMoves[index].pos[slot][2] != -1) {
                status->targetX = mysteryDuel_panelMoves[index].pos[slot][2];
            }
            if (mysteryDuel_panelMoves[index].pos[slot][3] != -1) {
                status->targetY = mysteryDuel_panelMoves[index].pos[slot][3];
            }
            status->speedX = status->accelX = 2.0f * (status->targetX - status->xPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
            status->speedY = status->accelY = 2.0f * (status->targetY - status->yPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
        }
    }
    if (mysteryDuel_lastPanelMove == 1) {
        status = &mbStatusData[mysteryDuel_challenger];
        mbVsSprVel.x = mbStatusMoveAccel.x = status->accelX;
        mbVsSprVel.y = mbStatusMoveAccel.y = status->accelY;
        mbStatusMoveTime = mysteryDuel_panelMoves[index].time - 1;
    }
}

// Waits until all panels are in place.
void mysteryDuel_PanelMoveMain(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (mysteryDuel_isTakingPart[i] != 0) {
            BoardStatus *status = &mbStatusData[i];

            if (status->moveFrames == 0) {
                status->xPos = status->targetX;
                status->yPos = status->targetY;
                count++;
            }
        }
    }
    if (count == mysteryDuel_playerNum) {
        mysteryDuel_signal = 1;
        omDelObj(obj);
    }
}

// Starts the end of the duel.
void mysteryDuel_ExitStart(void) {
    omAddObj(0x10, 0, 0, -1, mysteryDuel_FadeOut);
    GMesDelaySet(60);
}

// Fades out after the message.
void mysteryDuel_FadeOut(omObjData *obj) {
    if (GMesBusyCheck() == 0) {
        InitFadeOut(0, 20);
        if (mysteryDuel_isPractice != 0) {
            HuAudFXFadeOutAll(20);
        }
        obj->func = mysteryDuel_FadeOutWait;
    }
}

// Leaves the duel when the fade is over.
void mysteryDuel_FadeOutWait(omObjData *obj) {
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
void mysteryDuel_ParachuteShrinkStart(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, mysteryDuel_ParachuteShrinkMain);
    work = obj->data = HuMemAllocTag(sizeof(ShrinkWork), OM_OBJ_TAG);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

// Turns the parachute over and makes it smaller until it is gone.
void mysteryDuel_ParachuteShrinkMain(omObjData *obj) {
    ShrinkWork *work = obj->data;

    mysteryDuel_hostParachute->scale.x += work->scaleSpeed;
    mysteryDuel_hostParachute->scale.y += work->scaleSpeed;
    mysteryDuel_hostParachute->scale.z += work->scaleSpeed;
    mysteryDuel_hostParachute->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        MBModelDispOff(mysteryDuel_hostParachute);
        omDelObj(obj);
    }
}

// The player chooses the opponent.
void mysteryDuel_OpponentChoose(void) {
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
    win = mysteryDuel_WinCreate(70, 178, size[0], size[1], 0, 0, 200);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x212, -1, -1);
    cursor = 0;
    count = mysteryDuel_playerNum - 1;
    if (mysteryDuel_playerNum == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < mysteryDuel_playerNum; i++) {
        rows[i] = *src++;
    }
    sprite = InitEspriteSlot(espFileLoad(66), 1, 1);
    espDispOn(sprite);
    if (gPlayers[mysteryDuel_challenger].flags & PLAYER_IS_CPU) {
        mysteryDuel_ComKeyStart(cursor, 0, CPU_KEY_OPPONENT);
    }
    while (1) {
        keys = mysteryDuel_PadGet();
        if (gPlayers[mysteryDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = mysteryDuel_ComKeyGet();
        }
        if ((keys & A_BUTTON) && BoardSpaceGet(mysteryDuel_panelPlayers[cursor], 1)) {
            HuAudFXPlay(2);
            mysteryDuel_signal = 1;
            mysteryDuel_opponent = mysteryDuel_panelPlayers[cursor];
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
void mysteryDuel_BetChoose(void) {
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

    turn = mysteryDuel_turn;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(mysteryDuel_challenger)->coins;
    otherCoins = BoardPlayerGet(mysteryDuel_opponent)->coins;
    mysteryDuel_maxBet = ownCoins;
    if (ownCoins > otherCoins) {
        mysteryDuel_maxBet = otherCoins;
    }
    kind++;
    while (mysteryDuel_maxBet < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    mysteryDuel_bet = mysteryDuel_minBet = minBets[kind];
    x = 47;
    y = 46;
    bet = mysteryDuel_bet;
    sprintf(header, "", bet);
    HuWinInsertMesSizeSet((u32)header, 0);
    HuWinMesMaxSizeGet(1, size, 0x213);
    win = mysteryDuel_WinCreate(24, 72, size[0], size[1], 0, 0, 200);
    HuWinInsertMesSet(win, (u32)header, 0);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x213, -1, -1);
    HuPrcVSleep();
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS);
    BET_DRAW(win, bet);
    MBWinInputWait(win, mysteryDuel_challenger);
    MBPlayerCoinAdd(mysteryDuel_challenger, -mysteryDuel_bet);
    MBPlayerCoinAdd(mysteryDuel_opponent, -mysteryDuel_bet);
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE, WIN_ATTR_OVERWRITE);
    if (gPlayers[mysteryDuel_challenger].flags & PLAYER_IS_CPU) {
        mysteryDuel_ComKeyStart(mysteryDuel_bet, mysteryDuel_maxBet, CPU_KEY_BET);
    }
    while (1) {
        mysteryDuel_bet = bet;
        keys = ContBtnDown[gPlayers[mysteryDuel_challenger].port];
        if (gPlayers[mysteryDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = mysteryDuel_ComKeyGet();
        }
        if (keys & A_BUTTON) {
            HuAudFXPlay(2);
            HuWinPauseF = 0;
            HuWinKill(win);
            mysteryDuel_signal = 1;
            omDelPrcObj(NULL);
        } else if (keys & U_JPAD) {
            if (gPlayers[mysteryDuel_challenger].coins > 0 && gPlayers[mysteryDuel_opponent].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(mysteryDuel_challenger, -1);
                MBPlayerCoinAdd(mysteryDuel_opponent, -1);
            }
        } else if (keys & D_JPAD) {
            if (bet > mysteryDuel_minBet) {
                bet--;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(mysteryDuel_challenger, 1);
                MBPlayerCoinAdd(mysteryDuel_opponent, 1);
            }
        } else if (keys & L_JPAD) {
            if (bet - 10 >= mysteryDuel_minBet) {
                bet -= 10;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(mysteryDuel_challenger, 10);
                MBPlayerCoinAdd(mysteryDuel_opponent, 10);
            }
        } else if (keys & R_JPAD) {
            if (gPlayers[mysteryDuel_challenger].coins >= 10 && gPlayers[mysteryDuel_opponent].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(mysteryDuel_challenger, -10);
                MBPlayerCoinAdd(mysteryDuel_opponent, -10);
            }
        }
        HuPrcVSleep();
    }
}

// Starts the pressing. The frames in which the computer players press are chosen here.
void mysteryDuel_MashCreate(void) {
    f32 scales[3] = { 1.4f, 1.0f, 1.0f };
    omObjData *obj;
    RingWork *work;
    s32 playerNo;
    s32 count;
    s32 side;
    s32 slot;
    s32 i;

    obj = omAddObj(16, 0, 0, -1, mysteryDuel_MashMain);
    work = obj->data = HuMemAllocTag(sizeof(RingWork), OM_OBJ_TAG);
    mysteryDuel_pressCounts[mysteryDuel_challenger] = 0;
    mysteryDuel_pressCounts[mysteryDuel_opponent] = 0;
    count = 0;
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            playerNo = mysteryDuel_challenger;
        } else {
            playerNo = mysteryDuel_opponent;
        }
        switch (gPlayers[playerNo].cpu_difficulty) {
            case 3:
                count = (rand8() & 0xF) + 60;
                break;
            case 2:
                count = (rand8() & 7) + 58;
                break;
            case 1:
                count = (rand8() & 0xF) + 42;
                break;
            case 0:
                count = rand8() % 11 + 30;
                break;
        }
        for (i = 0; i < 150; i++) {
            mysteryDuel_comPresses[side][i] = 0;
        }
        for (i = 0; i < count; i++) {
            while (TRUE) {
                slot = rand8() % 150;
                if (mysteryDuel_comPresses[side][slot] == 0) {
                    mysteryDuel_comPresses[side][slot] = 1;
                    break;
                }
            }
        }
        espDispOn(mysteryDuel_buttonASprites[side]);
        Hu3DModelAttrChange(mysteryDuel_ringModels[side], HU3D_ATTR_DISPOFF, 0);
        for (i = 0; i < 150; i++) {
        }
    }
    for (i = 0; i < 6; i++) {
        mysteryDuel_ringScales[i] = scales[i >> 1];
        Hu3DModelPosSet(mysteryDuel_ringModels[i], mysteryDuel_stonePos[i & 1].x, 237.0207f, mysteryDuel_stonePos[i & 1].z);
        Hu3DModelScaleSet(mysteryDuel_ringModels[i], mysteryDuel_ringScales[i], mysteryDuel_ringScales[i], mysteryDuel_ringScales[i]);
        work->alpha[i] = 0;
    }
    work->time = 0;
    work->alphaSpeed = 5;
}

// Counts the presses and moves the rings around the stones, faster with every press.
void mysteryDuel_MashMain(omObjData *obj) {
    s32 buttons[2] = { A_BUTTON, B_BUTTON };
    RingWork *work = obj->data;
    f32 speed;
    s32 i;
    s32 j;

    speed = 0.005f;
    if ((!(gPlayers[mysteryDuel_challenger].flags & PLAYER_IS_CPU) && (HuPadBtnDown[gPlayers[mysteryDuel_challenger].port] & buttons[mysteryDuel_pressCounts[mysteryDuel_challenger] & 1])) ||
        ((gPlayers[mysteryDuel_challenger].flags & PLAYER_IS_CPU) && mysteryDuel_comPresses[0][work->time] != 0)) {
        mysteryDuel_pressCounts[mysteryDuel_challenger]++;
        if ((mysteryDuel_mashPitches[0] = mysteryDuel_pressCounts[mysteryDuel_challenger] / 80.0f * 500.0f) > 500.0f) {
            mysteryDuel_mashPitches[0] = 500;
        }
        HuAudFXPitchSet(mysteryDuel_mashSounds[0], mysteryDuel_mashPitches[0]);
        if (mysteryDuel_pressCounts[mysteryDuel_challenger] & 1) {
            espDispOff(mysteryDuel_buttonASprites[0]);
            espDispOn(mysteryDuel_buttonBSprites[0]);
        } else {
            espDispOn(mysteryDuel_buttonASprites[0]);
            espDispOff(mysteryDuel_buttonBSprites[0]);
        }
        speed += 0.01f;
    }
    if ((!(gPlayers[mysteryDuel_opponent].flags & PLAYER_IS_CPU) && (HuPadBtnDown[gPlayers[mysteryDuel_opponent].port] & buttons[mysteryDuel_pressCounts[mysteryDuel_opponent] & 1])) ||
        ((gPlayers[mysteryDuel_opponent].flags & PLAYER_IS_CPU) && mysteryDuel_comPresses[1][work->time] != 0)) {
        mysteryDuel_pressCounts[mysteryDuel_opponent]++;
        if ((mysteryDuel_mashPitches[1] = mysteryDuel_pressCounts[mysteryDuel_opponent] / 80.0f * 500.0f) > 500.0f) {
            mysteryDuel_mashPitches[1] = 500;
        }
        HuAudFXPitchSet(mysteryDuel_mashSounds[1], mysteryDuel_mashPitches[1]);
        if (mysteryDuel_pressCounts[mysteryDuel_opponent] & 1) {
            espDispOff(mysteryDuel_buttonASprites[1]);
            espDispOn(mysteryDuel_buttonBSprites[1]);
        } else {
            espDispOn(mysteryDuel_buttonASprites[1]);
            espDispOff(mysteryDuel_buttonBSprites[1]);
        }
        speed += 0.01f;
    }
    for (i = 0; i < 6; i++) {
        if (mysteryDuel_ringScales[i] > 1.1f) {
            mysteryDuel_ringScales[i] -= speed;
            if (mysteryDuel_ringScales[i] < 1.1f) {
                Hu3DModelAttrChange(mysteryDuel_ringModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
        }
        if (mysteryDuel_ringScales[i] <= 1.25f) {
            j = i - 2;
            if (j < 0) {
                j = i + 4;
            }
            if (mysteryDuel_ringScales[j] <= 1.1f) {
                mysteryDuel_ringScales[j] = 1.4f;
                work->alpha[j] = 0;
                Hu3DModelAttrChange(mysteryDuel_ringModels[j], HU3D_ATTR_DISPOFF, 0);
            }
        }
        Hu3DModelScaleSet(mysteryDuel_ringModels[i], mysteryDuel_ringScales[i], mysteryDuel_ringScales[i], mysteryDuel_ringScales[i]);
        Hu3DModelTPLvlSet(mysteryDuel_ringModels[i], work->alpha[i]);
        work->alpha[i] += work->alphaSpeed;
        if (work->alpha[i] > 255) {
            work->alpha[i] = 255;
        }
    }
    work->time++;
    if (work->time == 150) {
        if (mysteryDuel_pressCounts[mysteryDuel_challenger] > mysteryDuel_pressCounts[mysteryDuel_opponent]) {
            mysteryDuel_matchState = MATCH_CHALLENGER_WINS;
        }
        if (mysteryDuel_pressCounts[mysteryDuel_challenger] < mysteryDuel_pressCounts[mysteryDuel_opponent]) {
            mysteryDuel_matchState = MATCH_OPPONENT_WINS;
        }
        if (mysteryDuel_pressCounts[mysteryDuel_challenger] == mysteryDuel_pressCounts[mysteryDuel_opponent]) {
            if (mysteryDuel_pressCounts[mysteryDuel_challenger] == 0) {
                mysteryDuel_matchState = MATCH_DRAW;
            } else if (rand8() & 1) {
                mysteryDuel_matchState = MATCH_OPPONENT_WINS;
            } else {
                mysteryDuel_matchState = MATCH_CHALLENGER_WINS;
            }
        }
        for (i = 0; i < 2; i++) {
            espDispOff(mysteryDuel_buttonASprites[i]);
            espDispOff(mysteryDuel_buttonBSprites[i]);
        }
        for (i = 0; i < 6; i++) {
            Hu3DModelAttrChange(mysteryDuel_ringModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        omDelObj(obj);
    }
}

// Computer: chooses the richest opponent.
s32 mysteryDuel_RichestChoose(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
        if (MBPlayerRankGet(mysteryDuel_panelPlayers[i]) == 0 && gPlayers[mysteryDuel_panelPlayers[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(mysteryDuel_panelPlayers[i]) == 1 && gPlayers[mysteryDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(mysteryDuel_panelPlayers[i]) == 2 && gPlayers[mysteryDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(mysteryDuel_panelPlayers[i]) == 3 && gPlayers[mysteryDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

// Starts the button presses of the computer.
void mysteryDuel_ComKeyStart(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, mysteryDuel_ComKeyMain);
    work = obj->data = HuMemAllocTag(sizeof(CpuKeyWork), OM_OBJ_TAG);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    mysteryDuel_comKey = 0;
    if (mode == CPU_KEY_OPPONENT) {
        if (gPlayers[mysteryDuel_challenger].coins >= 20) {
            count = 0;
            for (i = 0; i < mysteryDuel_playerNum; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
                if (MBPlayerRankGet(mysteryDuel_panelPlayers[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(mysteryDuel_panelPlayers[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(mysteryDuel_panelPlayers[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(mysteryDuel_panelPlayers[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
                if (leaders[i] != 0 && gPlayers[mysteryDuel_panelPlayers[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < mysteryDuel_playerNum - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[mysteryDuel_panelPlayers[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = mysteryDuel_RichestChoose();
            }
        } else {
            work->target = mysteryDuel_RichestChoose();
        }
    }
    if (mode == CPU_KEY_BET) {
        i = MBPlayerRankGet(mysteryDuel_challenger) * 8;
        i += MBPlayerRankGet(mysteryDuel_opponent) * 2;
        ownStars = gPlayers[mysteryDuel_challenger].stars;
        count = ownStars;
        otherStars = gPlayers[mysteryDuel_opponent].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * mysteryDuel_maxBet / 100;
        if (work->target < mysteryDuel_minBet) {
            work->target = mysteryDuel_minBet;
        }
    }
}

// Presses the buttons for the computer. While it sets the bet it presses up for every difference below
// 10, also if the bet is too high, so that the last test (down) is never reached.
void mysteryDuel_ComKeyMain(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    mysteryDuel_comKey = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
        case CPU_KEY_START:
            if (work->timer >= 30) {
                mysteryDuel_comKey = START_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_A:
            if (work->timer >= 30) {
                mysteryDuel_comKey = A_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_OPPONENT:
            if (work->cursor == work->target) {
                mysteryDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor < work->target) {
                mysteryDuel_comKey = D_JPAD;
                work->cursor++;
                work->timer = 0;
            } else if (work->cursor > work->target) {
                mysteryDuel_comKey = U_JPAD;
                work->cursor--;
                work->timer = 0;
            }
            break;
        case CPU_KEY_BET:
            work->cursor = mysteryDuel_bet;
            if (work->cursor == work->target) {
                mysteryDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor - work->target >= 10) {
                mysteryDuel_comKey = L_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target <= -10) {
                mysteryDuel_comKey = R_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target < 10) {
                mysteryDuel_comKey = U_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target > -10) {
                mysteryDuel_comKey = D_JPAD;
                work->timer = 0;
            }
            break;
    }
}

// Button that the computer presses now.
s32 mysteryDuel_ComKeyGet(void) {
    return mysteryDuel_comKey;
}

// Counts the time down.
void mysteryDuel_CountdownMain(void) {
    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x54", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x53", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x52", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x51", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x50", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    GMesDurationSet(GMesCreate(GMES_MES_TEXT, "\x82\x4F", 160, 56, 1.0, 1.0, 1), 30);
    mysteryDuel_signal = 1;
    omDelPrcObj(NULL);
}

// Shakes the screen.
void mysteryDuel_ScreenShake(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBCameraScrPosSet(0, 8 - i * 2);
        HuPrcVSleep();
        MBCameraScrPosSet(0, i * 2 - 8);
        HuPrcVSleep();
        MBCameraScrPosSet(8 - i, 0);
        HuPrcVSleep();
        MBCameraScrPosSet(i - 8, 0);
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Turns the stone of the winner to the front and sets it down.
void mysteryDuel_StoneTurn(void) {
    s32 i;

    if (mysteryDuel_winnerSide == 0) {
        mysteryDuel_stoneAngles[mysteryDuel_winnerSide] = 90.0f;
        while (TRUE) {
            mysteryDuel_stoneAngles[mysteryDuel_winnerSide] += mysteryDuel_stoneTurnSteps[mysteryDuel_winnerSide];
            HmfModelData[mysteryDuel_stoneModels[mysteryDuel_winnerSide]].rot.y = mysteryDuel_stoneAngles[mysteryDuel_winnerSide];
            HuPrcVSleep();
            if (!(mysteryDuel_stoneAngles[mysteryDuel_winnerSide] > 0.0f)) {
                break;
            }
        }
    } else {
        mysteryDuel_stoneAngles[mysteryDuel_winnerSide] = 270.0f;
        do {
            mysteryDuel_stoneAngles[mysteryDuel_winnerSide] += mysteryDuel_stoneTurnSteps[mysteryDuel_winnerSide];
            HmfModelData[mysteryDuel_stoneModels[mysteryDuel_winnerSide]].rot.y = mysteryDuel_stoneAngles[mysteryDuel_winnerSide];
            HuPrcVSleep();
        } while (mysteryDuel_stoneAngles[mysteryDuel_winnerSide] < 360.0f);
    }
    HmfModelData[mysteryDuel_stoneModels[mysteryDuel_winnerSide]].rot.y = 0.0f;
    HuPrcSleep(15);
    mysteryDuel_stoneY = 32.0f;
    for (i = 0; i < 8; i++) {
        mysteryDuel_stoneY -= 4.0f;
        HmfModelData[mysteryDuel_stoneModels[mysteryDuel_winnerSide]].pos.y = mysteryDuel_stoneY + 237.0207f;
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Adds an object that does nothing.
void mysteryDuel_EmptyObjCreate(void) {
    omAddObj(0x10, 0, 0, -1, mysteryDuel_EmptyObjMain);
}

// Does nothing.
void mysteryDuel_EmptyObjMain(omObjData *obj) {
}
