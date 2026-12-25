/*
 * Saber Swipes, the duel of Pirate Land.
 *
 * Each player sees a row of buttons and has to press them in the right order. A wrong button costs
 * time. The first one at the end of the row wins.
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
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

/* state of the duel */
enum {
    MATCH_RUNS = 0,
    MATCH_DRAW = 1, /* the time is up */
    MATCH_CHALLENGER_WINS = 2,
    MATCH_OPPONENT_WINS = 3
};

/* kinds of messages */
enum {
    MESSAGE_RULES = 1, /* stays until START is pressed */
    MESSAGE_PLAIN = 2,
    MESSAGE_BET = 3, /* with the number of coins */
    MESSAGE_WINNER = 4, /* with the winner and the coins */
    MESSAGE_PLAYER = 5 /* with the name of a player */
};

/* motions of a player during which the shadow moves along */
enum {
    SHADOW_MOVE_DRAW = 0, /* goes into the fighting stance */
    SHADOW_MOVE_STRIKE = 1,
    SHADOW_MOVE_STRIKE_BACK = 2, /* from the strike back to the stance */
    SHADOW_MOVE_LOWER = 3, /* from the stance back to standing */
    SHADOW_MOVE_HIT = 4,
    SHADOW_MOVE_GET_UP = 5
};

/* a button that was pressed and disappears */
typedef struct ButtonShrinkWork {
    /* 0x00 */ s32 side;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 slot;
    /* 0x0C */ f32 angle;
} ButtonShrinkWork;

/* the wait after a wrong button */
typedef struct MissWork {
    /* 0x00 */ s32 side;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 playerNo;
    /* 0x0C */ s32 unk_0C;
} MissWork;

/* where and when two attacks meet, and whether they are meeting now */
typedef struct HitState {
    /* 0x00 */ Vec offset;
    /* 0x0C */ f32 time;
    /* 0x10 */ s32 isActive;
} HitState;

/* shadow that follows the body of a player during a motion */
typedef struct ShadowMoveWork {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 playerNo;
    /* 0x08 */ f32 x;
    /* 0x0C */ s32 index;
    /* 0x10 */ f32 points[100];
} ShadowMoveWork;

typedef struct FenceWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 frame;
} FenceWork;

typedef struct SparkWork {
    /* 0x00 */ u8 color[3][4];
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 length;
    /* 0x1C */ Vec dir;
    /* 0x28 */ f32 speed;
} SparkWork;

extern s32 pirateDuel_isMissing[]; // the player pressed a wrong button and has to wait
extern s32 pirateDuel_isStriking[]; // the player strikes with the sword
extern s32 pirateDuel_comKey; // button that the computer player presses in the menu
extern s32 pirateDuel_opponent; // player who was challenged
extern s32 pirateDuel_challenger; // player who started the duel
extern s32 pirateDuel_isTakingPart[]; // the player can be part of the duel
extern s32 pirateDuel_playerNum; // number of players in isTakingPart
extern s32 pirateDuel_signal; // set by a process when it has finished
extern s32 pirateDuel_bet; // coins that both players bet
extern Object *pirateDuel_hostParachute; // parachute on which the host comes down
extern s32 pirateDuel_isPractice; // the duel is played without the board and without a bet
extern s32 pirateDuel_panelPlayers[]; // player of each place on the screen
extern PanelMove pirateDuel_panelMoves[]; // places of the player panels before and after each movement
extern s32 pirateDuel_lastPanelMove; // number of the movement of the panels, 6 also moves the coins
extern s32 pirateDuel_maxBet; // highest bet
extern s32 pirateDuel_minBet; // lowest bet
extern s32 pirateDuel_messageFlags; // bit 0: the message ends only when the button is pressed
extern s32 pirateDuel_turn; // current turn of the game
extern s32 pirateDuel_messageType; // kind of text in the message and how it is closed
extern s32 pirateDuel_messagePlayer; // player whose name is in the message
extern s32 pirateDuel_message; // number of the message
extern s32 pirateDuel_messageX; // x of the message window
extern s32 pirateDuel_messageY; // y of the message window
extern u16 pirateDuel_buttonSprites1[]; // row of buttons of the challenger; [5] to [9] are the ones of the opponent (buttonSprites2)
extern u16 pirateDuel_buttonSprites2[]; // row of buttons of the opponent
extern u16 pirateDuel_markSprites[]; // mark at the next button of each player
extern u16 pirateDuel_markBackSprites[]; // second sprite of each mark
extern s32 pirateDuel_buttonNos[]; // number of the next button of each player
extern s16 pirateDuel_shadowModels[]; // shadow of each player
extern s16 pirateDuel_swordModels[]; // sword of each player
extern s32 pirateDuel_swordPlayer; // player who loses the sword
extern s32 pirateDuel_swordState; // 1 the sword turns while it falls, 2 it flies off to the left
extern s32 pirateDuel_matchState; // state of the duel (MATCH_...)
extern s32 pirateDuel_isFenceDone[]; // per player, set to 0 and not read otherwise
extern s16 pirateDuel_strikeFrames[][150]; // frames in which each player strikes
extern Vtx *pirateDuel_sparkVtx[]; // vertices of the sparks for each buffer
extern Gfx *pirateDuel_sparkDl[]; // display lists of the sparks for each buffer
extern omObjData *pirateDuel_sparkObj; // object of the sparks
extern s32 pirateDuel_swordHitWait; // frames until the next hit of the swords
extern HitState pirateDuel_swordHit; // the swords hit each other
extern f32 pirateDuel_swordHitTime; // time in the motion at which the swords can hit
extern u8 pirateDuel_sparkColors[][4]; // colors of the sparks
extern s32 pirateDuel_buttonRow[]; // the five buttons that have to be pressed

extern s32 *pirateDuel_playerMotions[]; // motions of each character
extern Vec pirateDuel_hostStartPos; // place where the host lands
extern Vec pirateDuel_hostWaitPos; // place where the host waits during the duel
extern Vec pirateDuel_hostRulePos; // place from which the host explains the rules
extern Vec pirateDuel_challengerPos; // place of the player who started the duel
extern Vec pirateDuel_opponentPos; // place of the opponent
extern f32 pirateDuel_shadowScales[]; // size of the shadow of each character
extern s16 pirateDuel_buttonAnims[]; // pictures of the three buttons
extern s16 pirateDuel_markAnim; // picture of the mark at the next button
extern s16 pirateDuel_markBackAnim; // second picture of the mark
extern Object *pirateDuel_host; // the host of the duel

void pirateDuel_FenceMain(omObjData *obj);
void pirateDuel_FadeOut(omObjData *obj);
void pirateDuel_ParachuteShrinkMain(omObjData *obj);
void pirateDuel_FadeOutWait(omObjData *obj);
void pirateDuel_PanelMoveMain(omObjData *obj);
void pirateDuel_ComKeyStart(s32 cursor, s32 target, s32 mode);
s32 pirateDuel_PadGet(void);
s32 pirateDuel_ComKeyGet(void);
void pirateDuel_ComKeyMain(omObjData *obj);
void pirateDuel_Init(void);
void pirateDuel_Main(void);
void pirateDuel_ExitWait(omObjData *obj);
s16 pirateDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed);
void pirateDuel_SparkGfxBuild(void);
void pirateDuel_SparkMain(omObjData *obj);
void pirateDuel_ButtonShrinkMain(omObjData *obj);
void pirateDuel_MissMain(omObjData *obj);
void pirateDuel_SwordHitCheck(void);
void pirateDuel_SparkStart(f32 x, f32 y, f32 z, u8 time);
void pirateDuel_ShadowMoveMain(omObjData *obj);
void pirateDuel_ButtonHit(s32 side);
void pirateDuel_MissStart(s32 side);
void pirateDuel_MessageShow(void);
void pirateDuel_PanelMoveStart(s32 index);
void pirateDuel_ExitStart(void);
void pirateDuel_ParachuteShrinkStart(void);
void pirateDuel_OpponentChoose(void);
void pirateDuel_BetChoose(void);
void pirateDuel_FenceCreate(void);
void pirateDuel_ButtonMatchMain(void);
void pirateDuel_SparkInit(void);
void pirateDuel_SwordFly(void);
void pirateDuel_ShadowMoveStart(s32 playerNo, s32 kind);
void pirateDuel_MarkShow(void);
void pirateDuel_ButtonRowShow(void);
void pirateDuel_ButtonPulse(void);
void pirateDuel_TimeLimitMain(void);

// Starts the duel.
void pirateDuel_OvlEntry(void) {
    omInitObjMan(30, 15);
    omSysObjInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    pirateDuel_Init();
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
    omAddPrcObj(pirateDuel_Main, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, pirateDuel_ExitWait);
}

// Sets the start values of the duel.
void pirateDuel_Init(void) {
    s32 mask;
    s32 i;

    pirateDuel_opponent = -1;
    pirateDuel_messageFlags = 0;
    pirateDuel_isPractice = 0;
    if (_CheckFlag(FLAG_BOARD_GAME) == 0) {
        pirateDuel_isPractice = 1;
    }
    mask = mbBoardData.duelPlayerMask;
    if (_CheckFlag(FLAG_DEBUG_MENU)) {
        if (HuPadBtn[0] & A_BUTTON) {
            mask = 1;
            pirateDuel_isPractice = 0;
        }
        if (HuPadBtn[0] & B_BUTTON) {
            mask = 1;
            pirateDuel_isPractice = 1;
        }
    }
    pirateDuel_challenger = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        pirateDuel_challenger++;
    }
    pirateDuel_playerNum = 1;
    pirateDuel_isTakingPart[i] = 1;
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
            pirateDuel_playerNum++;
            pirateDuel_isTakingPart[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        pirateDuel_isStriking[i] = 0;
        pirateDuel_isMissing[i] = 0;
    }
    if (pirateDuel_playerNum == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (pirateDuel_isTakingPart[i] == 1 && i != pirateDuel_challenger) {
                pirateDuel_opponent = i;
                break;
            }
        }
    }
    pirateDuel_turn = GwSystem.current_turn;
}

// Leaves the duel when the end is reached.
void pirateDuel_ExitWait(omObjData *obj) {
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
void pirateDuel_CameraInit(void) {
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
void pirateDuel_Main(void) {
    MBModelPath *moves[4];
    Vec pos[2];
    s32 counts[3];
    s32 files[3] = { 2, 0x800A7, 0x800AA };
    s32 sprites[3] = { 0xA01A8, 0xA01A9, 0xA01AA };
    s32 delays[6] = { 35, 30, 50, 35, 30, 35 };
    s32 character;
    s32 kind;
    s32 slot;
    s32 index;
    s16 seNo;
    s16 voice;
    u16 done;
    s32 i;

    MBBackLoad(11);
    MBCameraNearFarSet(80.0f, 8000.0f);
    pirateDuel_SparkInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (pirateDuel_isTakingPart[i] != 0) {
            character = gPlayers[i].character;
            MBPlayerModelCreate(i, pirateDuel_playerMotions[character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 1, 0);
            gPlayers[i].player_obj->coords.x = -1000.0f;
            gPlayers[i].player_obj->coords.y = 0.0f;
            gPlayers[i].player_obj->coords.z = 700.0f;
            gPlayers[i].flags |= 2;
            MBModelTempAllocFree(gPlayers[i].player_obj);
            pirateDuel_swordModels[i] = ModelRead3(0xA01A2, 0x489);
            pirateDuel_shadowModels[i] = ModelRead3(0xD, 0x48D);
            Hu3DModelScaleSet(pirateDuel_shadowModels[i], pirateDuel_shadowScales[character], 1.0f, pirateDuel_shadowScales[character]);
            MBModelHookSet(gPlayers[i].player_obj, "item_hook", pirateDuel_swordModels[i]);
        }
    }
    pirateDuel_host = MBModelFileCreate(0x800A6, 13, 1.0f, 1.0f, files);
    MBGuideFaceCreate(pirateDuel_host, 1, 11, 0x800AD);
    pirateDuel_host->coords.x = pirateDuel_hostStartPos.x;
    pirateDuel_host->coords.y = 0.0f;
    pirateDuel_host->coords.z = pirateDuel_hostStartPos.z;
    MBVecDirGet(&pirateDuel_host->coords, &pirateDuel_hostStartPos, &pirateDuel_host->rot);
    if (pirateDuel_isPractice == 0) {
        pirateDuel_host->velocity.x = pirateDuel_hostStartPos.y;
        pirateDuel_host->velocity.y = 7.5f;
        pirateDuel_host->velocity.z = 0.0f;
        pirateDuel_hostParachute = MBModelFileCreate(0xA019D, 13, 1.0f, 1.0f, NULL);
        pirateDuel_hostParachute->coords.x = pirateDuel_hostStartPos.x;
        pirateDuel_hostParachute->coords.y = 0.0f;
        pirateDuel_hostParachute->coords.z = pirateDuel_hostStartPos.z;
        pirateDuel_hostParachute->velocity.x = pirateDuel_hostStartPos.y;
        pirateDuel_hostParachute->velocity.y = 7.5f;
        pirateDuel_hostParachute->velocity.z = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        pirateDuel_buttonAnims[i] = espFileLoad(sprites[i]);
    }
    for (i = 0; i < 3; i++) {
        counts[i] = 0;
    }
    /* draw the row again until all three buttons are in it */
    while (counts[0] == 0 || counts[1] == 0 || counts[2] == 0) {
        for (i = 0; i < 3; i++) {
            counts[i] = 0;
        }
        for (i = 0; i < 5; i++) {
            pirateDuel_buttonRow[i] = -1;
        }
        kind = rand8() % 3;
        for (i = 0; i < 5;) {
            slot = rand8() % 5;
            /* no button three times in a row */
            if (pirateDuel_buttonRow[slot] == -1 && !(slot < 3 && pirateDuel_buttonRow[slot + 1] == kind && pirateDuel_buttonRow[slot + 2] == kind)
                && !(slot > 0 && slot < 4 && pirateDuel_buttonRow[slot - 1] == kind && pirateDuel_buttonRow[slot + 1] == kind)
                && !(slot >= 2 && pirateDuel_buttonRow[slot - 1] == kind && pirateDuel_buttonRow[slot - 2] == kind)) {
                pirateDuel_buttonRow[slot] = kind;
                counts[kind]++;
                i++;
            }
            kind = (kind + 1) % 3;
        }
    }
    for (i = 0; i < 5; i++) {
        pirateDuel_buttonSprites1[i] = InitEspriteSlot(pirateDuel_buttonAnims[pirateDuel_buttonRow[i]], 0, 1);
        pirateDuel_buttonSprites2[i] = InitEspriteSlot(pirateDuel_buttonAnims[pirateDuel_buttonRow[i]], 0, 1);
        espDispOff(pirateDuel_buttonSprites1[i]);
        espDispOff(pirateDuel_buttonSprites2[i]);
    }
    pirateDuel_markAnim = espFileLoad(0xA01AB);
    pirateDuel_markBackAnim = espFileLoad(0xA01AC);
    for (i = 0; i < 2; i++) {
        pirateDuel_markSprites[i] = InitEspriteSlot(pirateDuel_markAnim, 0, 1);
        pirateDuel_markBackSprites[i] = InitEspriteSlot(pirateDuel_markBackAnim, 0, 1);
        espColorSet(pirateDuel_markBackSprites[i], 255, 255, 255);
        espColorSet(pirateDuel_markSprites[i], 226, 0, 127);
        espDispOff(pirateDuel_markSprites[i]);
        espDispOff(pirateDuel_markBackSprites[i]);
    }
    PlayMusic(37);
    InitFadeIn(0, 16);
    if (pirateDuel_isPractice == 0) {
        for (;; HuPrcVSleep()) {
            pirateDuel_hostParachute->velocity.x = pirateDuel_host->velocity.x;
            pirateDuel_host->velocity.x -= pirateDuel_host->velocity.y;
            if (pirateDuel_host->velocity.x <= pirateDuel_host->coords.y) {
                pirateDuel_host->velocity.x = pirateDuel_host->coords.y;
                break;
            }
        }
        pirateDuel_ParachuteShrinkStart();
        index = (pirateDuel_playerNum == 4) ? 0 : -1;
        if (pirateDuel_playerNum == 3) {
            index = 6;
        }
        if (index != -1) {
            pirateDuel_PanelMoveStart(index);
            WAIT_UNTIL(pirateDuel_signal != 0);
            HuAudFXPlay(232);
            omAddPrcObj(pirateDuel_OpponentChoose, 0x12, 0, 0);
            pirateDuel_signal = 0;
            WAIT_UNTIL(pirateDuel_signal != 0);
            pirateDuel_PanelMoveStart(1);
            WAIT_UNTIL(pirateDuel_signal != 0);
            pirateDuel_PanelMoveStart(2);
            WAIT_UNTIL(pirateDuel_signal != 0);
        } else {
            pirateDuel_PanelMoveStart(7);
            WAIT_UNTIL(pirateDuel_signal != 0);
        }
        MBVsSprCreateY(160.0f, 90.0f);
        HuPrcSleep(10);
        pirateDuel_lastPanelMove = 1;
        pirateDuel_PanelMoveStart(3);
        WAIT_UNTIL(pirateDuel_signal != 0);
        omAddPrcObj(pirateDuel_BetChoose, 0x12, 0, 0);
        pirateDuel_signal = 0;
        WAIT_UNTIL(pirateDuel_signal != 0);
        pirateDuel_PanelMoveStart(4);
        MBVsSprKill();
        WAIT_UNTIL(pirateDuel_signal != 0);
    }
    gPlayers[pirateDuel_challenger].player_obj->coords.x = -400.0f;
    gPlayers[pirateDuel_opponent].player_obj->coords.x = 400.0f;
    MBMotionShiftSet(gPlayers[pirateDuel_challenger].player_obj, 0, 0, 5, 2);
    moves[0] = MBModelPathCreate(gPlayers[pirateDuel_challenger].player_obj, 15.0f, 1, &pirateDuel_challengerPos);
    MBMotionShiftSet(gPlayers[pirateDuel_opponent].player_obj, 0, 0, 5, 2);
    moves[1] = MBModelPathCreate(gPlayers[pirateDuel_opponent].player_obj, 15.0f, 1, &pirateDuel_opponentPos);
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
    MBMotionShiftSet(gPlayers[pirateDuel_challenger].player_obj, 2, 0, 5, 2);
    MBMotionShiftSet(gPlayers[pirateDuel_opponent].player_obj, 2, 0, 5, 2);
    moves[0] = MBModelPathCreate(pirateDuel_host, 30.0f, 1, &pirateDuel_hostRulePos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    pirateDuel_host->rot.x = sinf(0.34906584f);
    pirateDuel_host->rot.y = 0.0f;
    pirateDuel_host->rot.z = cosf(0.34906584f);
    pirateDuel_host->omObj1->rot.z = 20.0f;
    HuAudFXPlay(232);
    pirateDuel_message = 0x21A;
    pirateDuel_messageX = 95;
    pirateDuel_messageY = 33;
    pirateDuel_messageType = MESSAGE_RULES;
    omAddPrcObj(pirateDuel_MessageShow, 0x12, 0, 0);
    pirateDuel_signal = 0;
    WAIT_UNTIL(pirateDuel_signal != 0);
    pirateDuel_host->rot.x = sindf(0.0f);
    pirateDuel_host->rot.y = 0.0f;
    pirateDuel_host->rot.z = cosdf(pirateDuel_host->rot.y);
    pirateDuel_host->omObj1->rot.z = 0.0f;
    moves[0] = MBModelPathCreate(pirateDuel_host, 30.0f, 1, &pirateDuel_hostWaitPos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    pirateDuel_host->rot.x = sindf(0.0f);
    pirateDuel_host->rot.y = 0.0f;
    pirateDuel_host->rot.z = cosdf(pirateDuel_host->rot.y);
    HuPrcSleep(15);
    pirateDuel_message = 0x214;
    pirateDuel_messageX = 90;
    pirateDuel_messageY = 70;
    pirateDuel_messageType = MESSAGE_PLAIN;
    omAddPrcObj(pirateDuel_MessageShow, 0x12, 0, 0);
    pirateDuel_signal = 0;
    WAIT_UNTIL(pirateDuel_signal != 0);
    gPlayers[pirateDuel_challenger].player_obj->flags |= 1;
    Hu3DModelAttrChange(pirateDuel_shadowModels[pirateDuel_challenger], HU3D_ATTR_DISPOFF, 0);
    MBMotionSet(gPlayers[pirateDuel_challenger].player_obj, 8, 0);
    MBPlayerEyeMotionSet(&gPlayers[pirateDuel_challenger], 11);
    pirateDuel_ShadowMoveStart(pirateDuel_challenger, SHADOW_MOVE_DRAW);
    gPlayers[pirateDuel_opponent].player_obj->flags |= 1;
    Hu3DModelAttrChange(pirateDuel_shadowModels[pirateDuel_opponent], HU3D_ATTR_DISPOFF, 0);
    MBMotionSet(gPlayers[pirateDuel_opponent].player_obj, 8, 0);
    MBPlayerEyeMotionSet(&gPlayers[pirateDuel_opponent], 11);
    pirateDuel_ShadowMoveStart(pirateDuel_opponent, SHADOW_MOVE_DRAW);
    HuPrcSleep(30);
    MBMotionSet(gPlayers[pirateDuel_challenger].player_obj, 3, 1);
    MBMotionSet(gPlayers[pirateDuel_opponent].player_obj, 3, 1);
    HuWinAllKill();
    GMesCreate(GMES_MES_START_B);
    WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    HuPrcSleep(18);
    pirateDuel_MarkShow();
    pirateDuel_ButtonRowShow();
    pirateDuel_buttonNos[0] = 0;
    pirateDuel_buttonNos[1] = 0;
    omAddPrcObj(pirateDuel_ButtonPulse, 0x12, 0, 0);
    pirateDuel_signal = 0;
    pirateDuel_matchState = MATCH_RUNS;
    pirateDuel_FenceCreate();
    omAddPrcObj(pirateDuel_TimeLimitMain, 0x12, 0, 0);
    omAddPrcObj(pirateDuel_ButtonMatchMain, 0x12, 0, 0);
    WAIT_UNTIL(pirateDuel_signal != 0);
    HuPrcVSleep();
    switch (pirateDuel_matchState) {
        case MATCH_CHALLENGER_WINS:
            mbKettouWinner = pirateDuel_challenger;
            mbKettouLoser = pirateDuel_opponent;
            break;
        case MATCH_OPPONENT_WINS:
            mbKettouWinner = pirateDuel_opponent;
            mbKettouLoser = pirateDuel_challenger;
            break;
        case MATCH_DRAW:
            mbKettouWinner = -1;
            mbKettouLoser = -1;
            break;
    }
    if (mbKettouWinner == -1) {
        if (pirateDuel_isPractice == 0) {
            pirateDuel_signal = 0;
            pirateDuel_PanelMoveStart(2);
            WAIT_UNTIL(pirateDuel_signal != 0);
        }
        MBMotionSet(gPlayers[pirateDuel_challenger].player_obj, 8, 4);
        Hu3DMotionTimeSet(*gPlayers[pirateDuel_challenger].player_obj->omObj1->model, Hu3DModelMotionMaxTimeGet(*gPlayers[pirateDuel_challenger].player_obj->omObj1->model));
        MBMotionSet(gPlayers[pirateDuel_opponent].player_obj, 8, 4);
        Hu3DMotionTimeSet(*gPlayers[pirateDuel_opponent].player_obj->omObj1->model, Hu3DModelMotionMaxTimeGet(*gPlayers[pirateDuel_opponent].player_obj->omObj1->model));
        pirateDuel_ShadowMoveStart(pirateDuel_challenger, SHADOW_MOVE_LOWER);
        pirateDuel_ShadowMoveStart(pirateDuel_opponent, SHADOW_MOVE_LOWER);
        MBMotionShiftSet(gPlayers[pirateDuel_challenger].player_obj, 2, 0, 5, 2);
        MBMotionShiftSet(gPlayers[pirateDuel_opponent].player_obj, 2, 0, 5, 2);
        HuPrcSleep(40);
        gPlayers[pirateDuel_challenger].player_obj->flags &= ~1;
        Hu3DModelAttrChange(pirateDuel_shadowModels[pirateDuel_challenger], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        gPlayers[pirateDuel_opponent].player_obj->flags &= ~1;
        Hu3DModelAttrChange(pirateDuel_shadowModels[pirateDuel_opponent], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        if (pirateDuel_isPractice == 0) {
            MBMotionShiftSet(pirateDuel_host, 1, 0, 5, 0);
            HuPrcSleep(23);
            MBMotionShiftSet(pirateDuel_host, 0, 0, 20, 2);
            HuWinInit();
            omPauseDisableF = 1;
            HuAudFXPlay(232);
            pirateDuel_message = 0x216;
            pirateDuel_messageX = 85;
            pirateDuel_messageY = 70;
            pirateDuel_messageType = MESSAGE_BET;
            omAddPrcObj(pirateDuel_MessageShow, 0x12, 0, 0);
            pirateDuel_signal = 0;
            WAIT_UNTIL(pirateDuel_signal != 0);
            MBCoinTakeCreate(pirateDuel_challenger, pirateDuel_bet);
            MBCoinTakeCreateSound(pirateDuel_opponent, pirateDuel_bet, 0);
            HuAudSeqFadeOut(30);
            HuPrcSleep(30);
        }
        PlayMusic(87);
        GMesCreate(GMES_MES_DRAW);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    } else {
        MBMotionSet(gPlayers[mbKettouWinner].player_obj, 4, 0);
        pirateDuel_ShadowMoveStart(mbKettouWinner, SHADOW_MOVE_STRIKE);
        omVibrate(mbKettouLoser, 20, 0, 20);
        HuPrcSleep(2);
        MBMotionSet(gPlayers[mbKettouLoser].player_obj, 9, 0);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouLoser], 8);
        pirateDuel_ShadowMoveStart(mbKettouLoser, SHADOW_MOVE_HIT);
        CharFXPlayPlayer(273, mbKettouLoser);
        HuAudFXPlay(0x3B1);
        HuAudSeqFadeOut(10);
        seNo = HuAudFXPlay(0x4B5);
        HuAudSeqFadeOut(35);
        pirateDuel_swordPlayer = mbKettouLoser;
        pirateDuel_swordState = 1;
        omAddPrcObj(pirateDuel_SwordFly, 0x12, 0, 0);
        HuPrcSleep(15);
        HuPrcSleep(11);
        MBMotionSet(gPlayers[mbKettouWinner].player_obj, 4, 4);
        Hu3DMotionSpeedSet(*gPlayers[mbKettouWinner].player_obj->omObj1->model, 0.1f);
        pirateDuel_ShadowMoveStart(mbKettouWinner, SHADOW_MOVE_STRIKE_BACK);
        Hu3DMotionTimeSet(*gPlayers[mbKettouWinner].player_obj->omObj1->model, Hu3DModelMotionMaxTimeGet(*gPlayers[mbKettouWinner].player_obj->omObj1->model));
        HuPrcSleep(10);
        MBMotionSet(gPlayers[mbKettouLoser].player_obj, 10, 0);
        pirateDuel_ShadowMoveStart(mbKettouLoser, SHADOW_MOVE_GET_UP);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouLoser], 0);
        if (pirateDuel_isPractice == 0) {
            pirateDuel_signal = 0;
            pirateDuel_PanelMoveStart(2);
            WAIT_UNTIL(pirateDuel_signal != 0);
        }
        HuPrcSleep(20);
        MBMotionSet(gPlayers[mbKettouWinner].player_obj, 8, 4);
        pirateDuel_ShadowMoveStart(mbKettouWinner, SHADOW_MOVE_LOWER);
        Hu3DMotionTimeSet(*gPlayers[mbKettouWinner].player_obj->omObj1->model, Hu3DModelMotionMaxTimeGet(*gPlayers[mbKettouWinner].player_obj->omObj1->model));
        MBPlayerEyeMotionSet(&gPlayers[mbKettouWinner], 0);
        HuPrcSleep(30);
        MBMotionSet(gPlayers[mbKettouWinner].player_obj, 2, 2);
        MBMotionSet(gPlayers[mbKettouLoser].player_obj, 2, 2);
        gPlayers[mbKettouWinner].player_obj->flags &= ~1;
        Hu3DModelAttrChange(pirateDuel_shadowModels[mbKettouWinner], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        gPlayers[mbKettouLoser].player_obj->flags &= ~1;
        Hu3DModelAttrChange(pirateDuel_shadowModels[mbKettouLoser], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(pirateDuel_swordModels[mbKettouLoser], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        HuVecCopyXYZ(&pos[0], gCameraList->pos.x, gPlayers[mbKettouWinner].player_obj->coords.y, gCameraList->pos.z);
        HuVecCopyXYZ(&pos[1], gCameraList->pos.x, gPlayers[mbKettouLoser].player_obj->coords.y, gCameraList->pos.z);
        MBModelTurnCreate(gPlayers[mbKettouWinner].player_obj, &pos[0], 10);
        MBModelTurnCreate(gPlayers[mbKettouLoser].player_obj, &pos[1], 10);
        HuPrcSleep(20);
        if (pirateDuel_isPractice == 0) {
            MBMotionShiftSet(pirateDuel_host, 1, 0, 5, 0);
            HuPrcSleep(23);
            MBMotionShiftSet(pirateDuel_host, 0, 0, 20, 2);
            HuWinInit();
            omPauseDisableF = 1;
            HuAudFXPlay(232);
            pirateDuel_messagePlayer = mbKettouWinner;
            pirateDuel_message = 0x215;
            pirateDuel_messageX = 90;
            pirateDuel_messageY = 70;
            pirateDuel_messageType = MESSAGE_WINNER;
            omAddPrcObj(pirateDuel_MessageShow, 0x12, 0, 0);
            pirateDuel_signal = 0;
            WAIT_UNTIL(pirateDuel_signal != 0);
            MBCoinTakeCreate(mbKettouWinner, pirateDuel_bet * 2);
            if (seNo != -1) {
                HuAudFXFadeOut(seNo, 40);
            }
            HuPrcSleep(30);
        }
        MBMotionSet(gPlayers[mbKettouWinner].player_obj, 5, 0);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouWinner], 1);
        HuPrcSleep(delays[gPlayers[mbKettouWinner].character]);
        MBMotionSet(gPlayers[mbKettouLoser].player_obj, 6, 0);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouLoser], 2);
        PlayMusic(81);
        voice = CharFXPlayPlayer(245, mbKettouWinner);
        if (mbKettouWinner == pirateDuel_challenger) {
            HuAudFXPanSet(voice, 44);
        } else {
            HuAudFXPanSet(voice, 84);
        }
        voice = CharFXPlayPlayer(252, mbKettouLoser);
        if (mbKettouLoser == pirateDuel_challenger) {
            HuAudFXPanSet(voice, 44);
        } else {
            HuAudFXPanSet(voice, 84);
        }
        character = gPlayers[mbKettouWinner].character;
        GMesCreate(GMES_MES_WINNER, character);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    }
    HuPrcSleep(8);
    pirateDuel_ExitStart();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows a message with a number or a name.
void pirateDuel_MessageShow(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (pirateDuel_messageType == MESSAGE_BET) {
        sprintf(coins, "%d", pirateDuel_bet);
        HuWinInsertMesSizeSet((u32)coins, 0);
    }
    if (pirateDuel_messageType == MESSAGE_WINNER) {
        sprintf(coins, "%d", pirateDuel_bet);
        sprintf(player, "%c%c", 24, gPlayers[pirateDuel_messagePlayer].character);
        HuWinInsertMesSizeSet((u32)player, 0);
        HuWinInsertMesSizeSet((u32)coins, 1);
        HuWinInsertMesSizeSet((u32)player, 2);
    }
    if (pirateDuel_messageType == MESSAGE_PLAYER) {
        sprintf(coins, "%c%c", 24, gPlayers[pirateDuel_messagePlayer].character);
        HuWinInsertMesSizeSet((u32)coins, 0);
    }
    HuWinMesMaxSizeGet(1, size, pirateDuel_message);
    win = pirateDuel_WinCreate(pirateDuel_messageX, pirateDuel_messageY, size[0], size[1], 0, 0, 200);
    if (pirateDuel_messageFlags & 1) {
        MBWinSpinOpen(win);
    }
    if (pirateDuel_messageType == MESSAGE_BET || pirateDuel_messageType == MESSAGE_PLAYER) {
        HuWinInsertMesSet(win, (u32)coins, 0);
    }
    if (pirateDuel_messageType == MESSAGE_WINNER) {
        HuWinInsertMesSet(win, (u32)player, 0);
        HuWinInsertMesSet(win, (u32)coins, 1);
        HuWinInsertMesSet(win, (u32)player, 2);
    }
    HuWinMesClear(win);
    HuWinMesSet(win, pirateDuel_message, -1, -1);
    MBWinPairInputWait(win, pirateDuel_challenger, pirateDuel_opponent);
    if (pirateDuel_messageType == MESSAGE_RULES && (gPlayers[pirateDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[pirateDuel_opponent].flags & PLAYER_IS_CPU)) {
        pirateDuel_ComKeyStart(0, 0, CPU_KEY_START);
    }
    while (1) {
        switch (pirateDuel_messageType) {
            case MESSAGE_RULES:
                if ((gPlayers[pirateDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[pirateDuel_opponent].flags & PLAYER_IS_CPU)) {
                    pressed = pirateDuel_ComKeyGet() & START_BUTTON;
                } else {
                    pressed = pirateDuel_PadGet() & START_BUTTON;
                }
                if (pressed != 0) {
                    HuAudFXPlay(2);
                    pirateDuel_signal = 1;
                    HuWinKill(win);
                    omDelPrcObj(NULL);
                }
                break;
            case MESSAGE_PLAIN:
            case MESSAGE_BET:
            case MESSAGE_WINNER:
            case MESSAGE_PLAYER:
                if (pirateDuel_messageFlags & 1) {
                    MBWinSpinClose(win);
                } else {
                    HuWinKill(win);
                }
                pirateDuel_signal = 1;
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Opens a message window.
s16 pirateDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed) {
    s16 win;

    win = HuWinCreate(x, y, w, h, arg4, flags);
    HuWinAttrChange(win, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    HuWinMesSpeedSet(win, 0);
    HuWinStub(win);
    HuWinBGTPLvlSet(win, speed);
    if (pirateDuel_opponent != -1) {
        HuWinPadMaskSet(win, (1 << gPlayers[pirateDuel_challenger].port) | (1 << gPlayers[pirateDuel_opponent].port));
    } else {
        HuWinPadMaskSet(win, 1 << gPlayers[pirateDuel_challenger].port);
    }
    return win;
}

// Buttons of the players of the duel.
s32 pirateDuel_PadGet(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[pirateDuel_challenger].flags & PLAYER_IS_CPU)) {
        keys = ContBtnDown[gPlayers[pirateDuel_challenger].port];
    }
    if (pirateDuel_opponent != -1 && keys == 0) {
        if (!(gPlayers[pirateDuel_opponent].flags & PLAYER_IS_CPU)) {
            keys = ContBtnDown[gPlayers[pirateDuel_opponent].port];
        }
    }
    return keys;
}

// Moves the panels of the players to their places.
void pirateDuel_PanelMoveStart(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    pirateDuel_signal = 0;
    obj = omAddObj(0x12, 0, 0, -1, pirateDuel_PanelMoveMain);
    work = obj->data = HuMemAllocTag(sizeof(PanelWork), OM_OBJ_TAG);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (pirateDuel_isTakingPart[i] != 0) {
            status = &mbStatusData[i];
            if (i == pirateDuel_challenger) {
                slot = 3;
            } else if (i == pirateDuel_opponent) {
                slot = 2;
            } else {
                slot = others;
                pirateDuel_panelPlayers[slot] = i;
                others = slot + 1;
            }
            if (pirateDuel_panelMoves[index].pos[slot][0] != -1) {
                status->xPos = pirateDuel_panelMoves[index].pos[slot][0];
            }
            if (pirateDuel_panelMoves[index].pos[slot][1] != -1) {
                status->yPos = pirateDuel_panelMoves[index].pos[slot][1];
            }
            MBStatusPosSet(i, status->xPos, status->yPos);
            status->moveFrames = pirateDuel_panelMoves[index].time - 1;
            if (pirateDuel_panelMoves[index].pos[slot][2] != -1) {
                status->targetX = pirateDuel_panelMoves[index].pos[slot][2];
            }
            if (pirateDuel_panelMoves[index].pos[slot][3] != -1) {
                status->targetY = pirateDuel_panelMoves[index].pos[slot][3];
            }
            status->speedX = status->accelX = 2.0f * (status->targetX - status->xPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
            status->speedY = status->accelY = 2.0f * (status->targetY - status->yPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
        }
    }
    if (pirateDuel_lastPanelMove == 1) {
        status = &mbStatusData[pirateDuel_challenger];
        mbVsSprVel.x = mbStatusMoveAccel.x = status->accelX;
        mbVsSprVel.y = mbStatusMoveAccel.y = status->accelY;
        mbStatusMoveTime = pirateDuel_panelMoves[index].time - 1;
    }
}

// Waits until all panels are in place.
void pirateDuel_PanelMoveMain(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (pirateDuel_isTakingPart[i] != 0) {
            BoardStatus *status = &mbStatusData[i];

            if (status->moveFrames == 0) {
                status->xPos = status->targetX;
                status->yPos = status->targetY;
                count++;
            }
        }
    }
    if (count == pirateDuel_playerNum) {
        pirateDuel_signal = 1;
        omDelObj(obj);
    }
}

// Starts the end of the duel.
void pirateDuel_ExitStart(void) {
    GMesDelaySet(60);
    omAddObj(0x10, 0, 0, -1, pirateDuel_FadeOut);
}

// Fades out after the message.
void pirateDuel_FadeOut(omObjData *obj) {
    if (GMesBusyCheck() == 0) {
        InitFadeOut(0, 20);
        if (pirateDuel_isPractice != 0) {
            HuAudFXFadeOutAll(20);
        }
        obj->func = pirateDuel_FadeOutWait;
    }
}

// Leaves the duel when the fade is over.
void pirateDuel_FadeOutWait(omObjData *obj) {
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
void pirateDuel_ParachuteShrinkStart(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, pirateDuel_ParachuteShrinkMain);
    work = obj->data = HuMemAllocTag(sizeof(ShrinkWork), OM_OBJ_TAG);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

// Turns the parachute over and makes it smaller until it is gone.
void pirateDuel_ParachuteShrinkMain(omObjData *obj) {
    ShrinkWork *work = obj->data;

    pirateDuel_hostParachute->scale.x += work->scaleSpeed;
    pirateDuel_hostParachute->scale.y += work->scaleSpeed;
    pirateDuel_hostParachute->scale.z += work->scaleSpeed;
    pirateDuel_hostParachute->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        MBModelDispOff(pirateDuel_hostParachute);
        omDelObj(obj);
    }
}

// The player chooses the opponent.
void pirateDuel_OpponentChoose(void) {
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
    win = pirateDuel_WinCreate(70, 178, size[0], size[1], 0, 0, 200);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x212, -1, -1);
    cursor = 0;
    count = pirateDuel_playerNum - 1;
    if (pirateDuel_playerNum == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < pirateDuel_playerNum; i++) {
        rows[i] = *src++;
    }
    sprite = InitEspriteSlot(espFileLoad(66), 1, 1);
    espDispOn(sprite);
    if (gPlayers[pirateDuel_challenger].flags & PLAYER_IS_CPU) {
        pirateDuel_ComKeyStart(cursor, 0, CPU_KEY_OPPONENT);
    }
    while (1) {
        keys = pirateDuel_PadGet();
        if (gPlayers[pirateDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = pirateDuel_ComKeyGet();
        }
        if ((keys & A_BUTTON) && BoardSpaceGet(pirateDuel_panelPlayers[cursor], 1)) {
            HuAudFXPlay(2);
            pirateDuel_signal = 1;
            pirateDuel_opponent = pirateDuel_panelPlayers[cursor];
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
void pirateDuel_BetChoose(void) {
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

    turn = pirateDuel_turn;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(pirateDuel_challenger)->coins;
    otherCoins = BoardPlayerGet(pirateDuel_opponent)->coins;
    pirateDuel_maxBet = ownCoins;
    if (ownCoins > otherCoins) {
        pirateDuel_maxBet = otherCoins;
    }
    kind++;
    while (pirateDuel_maxBet < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    pirateDuel_bet = pirateDuel_minBet = minBets[kind];
    x = 47;
    y = 46;
    bet = pirateDuel_bet;
    sprintf(header, "", bet);
    HuWinInsertMesSizeSet((u32)header, 0);
    HuWinMesMaxSizeGet(1, size, 0x213);
    win = pirateDuel_WinCreate(24, 72, size[0], size[1], 0, 0, 200);
    HuWinInsertMesSet(win, (u32)header, 0);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x213, -1, -1);
    HuPrcVSleep();
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS);
    BET_DRAW(win, bet);
    MBWinInputWait(win, pirateDuel_challenger);
    MBPlayerCoinAdd(pirateDuel_challenger, -pirateDuel_bet);
    MBPlayerCoinAdd(pirateDuel_opponent, -pirateDuel_bet);
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE, WIN_ATTR_OVERWRITE);
    if (gPlayers[pirateDuel_challenger].flags & PLAYER_IS_CPU) {
        pirateDuel_ComKeyStart(pirateDuel_bet, pirateDuel_maxBet, CPU_KEY_BET);
    }
    while (1) {
        pirateDuel_bet = bet;
        keys = ContBtnDown[gPlayers[pirateDuel_challenger].port];
        if (gPlayers[pirateDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = pirateDuel_ComKeyGet();
        }
        if (keys & A_BUTTON) {
            HuAudFXPlay(2);
            HuWinPauseF = 0;
            HuWinKill(win);
            pirateDuel_signal = 1;
            omDelPrcObj(NULL);
        } else if (keys & U_JPAD) {
            if (gPlayers[pirateDuel_challenger].coins > 0 && gPlayers[pirateDuel_opponent].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(pirateDuel_challenger, -1);
                MBPlayerCoinAdd(pirateDuel_opponent, -1);
            }
        } else if (keys & D_JPAD) {
            if (bet > pirateDuel_minBet) {
                bet--;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(pirateDuel_challenger, 1);
                MBPlayerCoinAdd(pirateDuel_opponent, 1);
            }
        } else if (keys & L_JPAD) {
            if (bet - 10 >= pirateDuel_minBet) {
                bet -= 10;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(pirateDuel_challenger, 10);
                MBPlayerCoinAdd(pirateDuel_opponent, 10);
            }
        } else if (keys & R_JPAD) {
            if (gPlayers[pirateDuel_challenger].coins >= 10 && gPlayers[pirateDuel_opponent].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(pirateDuel_challenger, -10);
                MBPlayerCoinAdd(pirateDuel_opponent, -10);
            }
        }
        HuPrcVSleep();
    }
}

// Starts the fencing motions.
void pirateDuel_FenceCreate(void) {
    omObjData *obj;
    FenceWork *work;
    s32 side;
    s32 row;
    s32 count;
    s32 i;
    s32 slot;

    obj = omAddObj(16, 0, 0, -1, pirateDuel_FenceMain);
    work = obj->data = HuMemAllocTag(sizeof(FenceWork), OM_OBJ_TAG);
    pirateDuel_isFenceDone[pirateDuel_challenger] = 0;
    pirateDuel_isFenceDone[pirateDuel_opponent] = 0;
    for (side = 0; side < 2; side++) {
        count = rand8() % 5 + 7;
        for (row = 0; row < 5; row++) {
            for (i = 0; i < 30; i++) {
                pirateDuel_strikeFrames[side][row * 30 + i] = 0;
            }
            for (i = 0; i < count; i++) {
                while (TRUE) {
                    slot = rand8() % 30;
                    if (pirateDuel_strikeFrames[side][row * 30 + slot] == 0) {
                        pirateDuel_strikeFrames[side][row * 30 + slot] = 1;
                        break;
                    }
                }
            }
        }
    }
    work->frame = 0;
}

// The players press the buttons in the right order.
void pirateDuel_ButtonMatchMain(void) {
    s32 buttons[3] = { A_BUTTON, B_BUTTON, Z_TRIG };
    s32 wait[2];
    s32 delays[4] = { 4, 3, 2, 1 };
    s32 playerNo;
    s32 key;
    s32 miss;
    s32 i;
    s32 side;

    for (i = 0; i < 2; i++) {
        if (playerNo == 0) { /* used before it is set in the original */
            playerNo = pirateDuel_challenger;
        } else {
            playerNo = pirateDuel_opponent;
        }
        wait[i] = delays[gPlayers[playerNo].cpu_difficulty] * 6 + rand8() % 6 - 3;
        if (wait[i] <= 0) {
            wait[i] = 1;
        }
    }
    while (pirateDuel_signal == 0) {
        key = -1;
        playerNo = pirateDuel_challenger;
        side = 0;
        if (pirateDuel_isMissing[side] == 0) {
            if (!(gPlayers[playerNo].flags & PLAYER_IS_CPU)) {
                for (i = 0; i < 3; i++) {
                    if (HuPadBtnDown[gPlayers[playerNo].port] == buttons[i]) {
                        key = i;
                        break;
                    }
                }
                if (key >= 0) {
                    if (key == pirateDuel_buttonRow[pirateDuel_buttonNos[side]]) {
                        pirateDuel_ButtonHit(side);
                    } else {
                        pirateDuel_MissStart(side);
                    }
                }
            } else {
                wait[side]--;
                if (wait[side] == 0) {
                    miss = FALSE;
                    if (gPlayers[playerNo].cpu_difficulty == 0) {
                        miss = rand8() % 11 == 0;
                    }
                    if (miss) {
                        pirateDuel_MissStart(side);
                    } else {
                        pirateDuel_ButtonHit(side);
                    }
                    wait[side] = delays[gPlayers[playerNo].cpu_difficulty] * 6 + rand8() % 6 - 3;
                    if (wait[side] <= 0) {
                        wait[side] = 1;
                    }
                }
            }
        }
        key = -1;
        playerNo = pirateDuel_opponent;
        side = 1;
        if (pirateDuel_isMissing[side] == 0) {
            if (!(gPlayers[playerNo].flags & PLAYER_IS_CPU)) {
                for (i = 0; i < 3; i++) {
                    if (HuPadBtnDown[gPlayers[playerNo].port] == buttons[i]) {
                        key = i;
                        break;
                    }
                }
                if (key >= 0) {
                    if (key == pirateDuel_buttonRow[pirateDuel_buttonNos[side]]) {
                        pirateDuel_ButtonHit(side);
                    } else {
                        pirateDuel_MissStart(side);
                    }
                }
            } else {
                wait[side]--;
                if (wait[side] == 0) {
                    miss = FALSE;
                    if (gPlayers[playerNo].cpu_difficulty == 0) {
                        miss = rand8() % 11 == 0;
                    }
                    if (miss) {
                        pirateDuel_MissStart(side);
                    } else {
                        pirateDuel_ButtonHit(side);
                    }
                    wait[side] = delays[gPlayers[playerNo].cpu_difficulty] * 6 + rand8() % 6 - 3;
                    if (wait[side] <= 0) {
                        wait[side] = 1;
                    }
                }
            }
        }
        if (pirateDuel_buttonNos[0] == 5) {
            if (pirateDuel_buttonNos[1] == pirateDuel_buttonNos[0]) {
                pirateDuel_matchState = MATCH_DRAW;
            } else {
                pirateDuel_matchState = MATCH_CHALLENGER_WINS;
            }
            break;
        }
        if (pirateDuel_buttonNos[1] == 5) {
            pirateDuel_matchState = MATCH_OPPONENT_WINS;
            break;
        }
        HuPrcVSleep();
    }
    pirateDuel_signal = 1;
    for (i = 0; i < 2; i++) {
        espDispOff(pirateDuel_markSprites[i]);
        espDispOff(pirateDuel_markBackSprites[i]);
    }
    for (i = 0; i < 10; i++) {
        espDispOff(pirateDuel_buttonSprites1[i]);
    }
    omDelPrcObj(NULL);
}

// Runs the fencing motions.
void pirateDuel_FenceMain(omObjData *obj) {
    FenceWork *work;

    pirateDuel_SwordHitCheck();
    if (pirateDuel_isMissing[0] == 0 && pirateDuel_isMissing[1] == 0) {
        work = obj->data;
        if (pirateDuel_strikeFrames[0][work->frame] != 0) {
            if (pirateDuel_isStriking[0] == 0) {
                MBMotionSet(gPlayers[pirateDuel_challenger].player_obj, 3, 0);
            }
            pirateDuel_isStriking[0] = 1;
        }
        if (pirateDuel_strikeFrames[1][work->frame] != 0) {
            if (pirateDuel_isStriking[1] == 0) {
                MBMotionShiftSet(gPlayers[pirateDuel_opponent].player_obj, 3, 0, 5, 0);
            }
            pirateDuel_isStriking[1] = 1;
        }
        if (Hu3DMotionTimeGet(*gPlayers[pirateDuel_challenger].player_obj->omObj1->model) >= Hu3DModelMotionMaxTimeGet(*gPlayers[pirateDuel_challenger].player_obj->omObj1->model)) {
            pirateDuel_isStriking[0] = 0;
        }
        if (Hu3DMotionTimeGet(*gPlayers[pirateDuel_opponent].player_obj->omObj1->model) >= Hu3DModelMotionMaxTimeGet(*gPlayers[pirateDuel_opponent].player_obj->omObj1->model)) {
            pirateDuel_isStriking[1] = 0;
        }
        if (pirateDuel_signal == 1) {
            omDelObj(obj);
        }
        work->frame = (work->frame + 1) % 150;
    }
}

// Computer: chooses the richest opponent.
s32 pirateDuel_RichestChoose(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < pirateDuel_playerNum - 1; i++) {
        if (MBPlayerRankGet(pirateDuel_panelPlayers[i]) == 0 && gPlayers[pirateDuel_panelPlayers[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < pirateDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(pirateDuel_panelPlayers[i]) == 1 && gPlayers[pirateDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < pirateDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(pirateDuel_panelPlayers[i]) == 2 && gPlayers[pirateDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < pirateDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(pirateDuel_panelPlayers[i]) == 3 && gPlayers[pirateDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

// Starts the button presses of the computer.
void pirateDuel_ComKeyStart(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, pirateDuel_ComKeyMain);
    work = obj->data = HuMemAllocTag(sizeof(CpuKeyWork), OM_OBJ_TAG);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    pirateDuel_comKey = 0;
    if (mode == CPU_KEY_OPPONENT) {
        if (gPlayers[pirateDuel_challenger].coins >= 20) {
            count = 0;
            for (i = 0; i < pirateDuel_playerNum - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < pirateDuel_playerNum - 1; i++) {
                if (MBPlayerRankGet(pirateDuel_panelPlayers[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < pirateDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(pirateDuel_panelPlayers[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < pirateDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(pirateDuel_panelPlayers[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < pirateDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(pirateDuel_panelPlayers[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < pirateDuel_playerNum - 1; i++) {
                if (leaders[i] != 0 && gPlayers[pirateDuel_panelPlayers[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < pirateDuel_playerNum - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[pirateDuel_panelPlayers[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = pirateDuel_RichestChoose();
            }
        } else {
            work->target = pirateDuel_RichestChoose();
        }
    }
    if (mode == CPU_KEY_BET) {
        i = MBPlayerRankGet(pirateDuel_challenger) * 8;
        i += MBPlayerRankGet(pirateDuel_challenger) * 2;
        ownStars = gPlayers[pirateDuel_challenger].stars;
        count = ownStars;
        otherStars = gPlayers[pirateDuel_opponent].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * pirateDuel_maxBet / 100;
        if (work->target < pirateDuel_minBet) {
            work->target = pirateDuel_minBet;
        }
    }
}

// Presses the buttons for the computer. While it sets the bet it presses up for every difference below
// 10, also if the bet is too high, so that the last test (down) is never reached.
void pirateDuel_ComKeyMain(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    pirateDuel_comKey = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
        case CPU_KEY_START:
            if (work->timer >= 30) {
                pirateDuel_comKey = START_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_A:
            if (work->timer >= 30) {
                pirateDuel_comKey = A_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_OPPONENT:
            if (work->cursor == work->target) {
                pirateDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor < work->target) {
                pirateDuel_comKey = D_JPAD;
                work->cursor++;
                work->timer = 0;
            } else if (work->cursor > work->target) {
                pirateDuel_comKey = U_JPAD;
                work->cursor--;
                work->timer = 0;
            }
            break;
        case CPU_KEY_BET:
            work->cursor = pirateDuel_bet;
            if (work->cursor == work->target) {
                pirateDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor - work->target >= 10) {
                pirateDuel_comKey = L_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target <= -10) {
                pirateDuel_comKey = R_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target < 10) {
                pirateDuel_comKey = U_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target > -10) {
                pirateDuel_comKey = D_JPAD;
                work->timer = 0;
            }
            break;
    }
}

// Button that the computer presses now.
s32 pirateDuel_ComKeyGet(void) {
    return pirateDuel_comKey;
}

// Checks if the swords meet: one player is at the moment of the hit while the other one also strikes.
// Then there are sparks and light on both players.
void pirateDuel_SwordHitCheck(void) {
    Vec dir;
    Vec pos;
    Object *left;
    Object *right;
    Object *other;
    Object *striker;
    f32 leftTime;
    f32 rightTime;
    f32 angle;
    s32 side;

    side = -1;
    left = gPlayers[pirateDuel_challenger].player_obj;
    right = gPlayers[pirateDuel_opponent].player_obj;
    leftTime = Hu3DMotionTimeGet(*left->omObj1->model);
    rightTime = Hu3DMotionTimeGet(*right->omObj1->model);
    if (leftTime == pirateDuel_swordHitTime && rightTime > 0.0f && rightTime < 15.0f && pirateDuel_swordHit.isActive == 0) {
        side = 0;
        pirateDuel_swordHit.isActive = 1;
    }
    if (rightTime == pirateDuel_swordHitTime && leftTime > 0.0f && leftTime < 15.0f && pirateDuel_swordHit.isActive == 0) {
        side = 1;
        pirateDuel_swordHit.isActive = 1;
    }
    if (leftTime < pirateDuel_swordHitTime && pirateDuel_swordHit.isActive == 1) {
        pirateDuel_swordHit.isActive = 0;
    }
    if (pirateDuel_swordHitWait == 0 && side >= 0) {
        if (side == 0) {
            striker = left;
            other = right;
        } else {
            striker = right;
            other = left;
        }
        angle = MBVecAngleGet(&other->rot);
        pos.x = pirateDuel_swordHit.offset.x;
        pos.y = pirateDuel_swordHit.offset.y;
        pos.z = pirateDuel_swordHit.offset.z;
        MBVecRotateY(&pos, angle);
        pos.x += other->coords.x;
        pos.y += other->coords.y;
        pos.z += other->coords.z;
        pirateDuel_SparkStart(pos.x, pos.y, pos.z, 9);
        HuAudFXPlay(0x3AE);
        pirateDuel_swordHitWait = 4;
        dir.x = pirateDuel_swordHit.offset.x;
        dir.y = pirateDuel_swordHit.offset.y;
        dir.z = pirateDuel_swordHit.offset.z;
        MBVecNormalize(&dir);
        MBVecRotateY(&dir, angle);
        Hu3DModelLightDirSet(*other->omObj1->model, dir.x, dir.y, dir.z);
        Hu3DModelLightColorSet(*other->omObj1->model, 0xF0, 0x96, 0x50);
        dir.x = other->coords.x + pirateDuel_swordHit.offset.x - striker->coords.x;
        dir.y = other->coords.y + pirateDuel_swordHit.offset.y - striker->coords.y;
        dir.z = other->coords.z + pirateDuel_swordHit.offset.z - striker->coords.z;
        MBVecNormalize(&dir);
        angle = MBVecAngleGet(&striker->rot) - 180.0f;
        MBVecRotateY(&dir, angle);
        Hu3DModelLightDirSet(*striker->omObj1->model, dir.x, dir.y, dir.z);
        Hu3DModelLightColorSet(*striker->omObj1->model, 0xF0, 0x96, 0x50);
    }
    if (pirateDuel_swordHitWait != 0) {
        pirateDuel_swordHitWait--;
        if (pirateDuel_swordHitWait == 0) {
            Hu3DModelLightColorSet(*left->omObj1->model, 0, 0, 0);
            Hu3DModelLightColorSet(*right->omObj1->model, 0, 0, 0);
        }
    }
}

// Sets up the sparks.
void pirateDuel_SparkInit(void) {
    s32 i;

    pirateDuel_sparkObj = omAddObj(500, 1, 0, -1, pirateDuel_SparkMain);
    pirateDuel_sparkObj->data = HuMemAllocTag(16 * sizeof(SparkWork), OM_OBJ_TAG);
    for (i = 0; i < Hu3DBufNum; i++) {
        pirateDuel_sparkVtx[i] = HuMemAllocTag(48 * sizeof(Vtx), OM_OBJ_TAG);
        pirateDuel_sparkDl[i] = HuMemAllocTag(114 * sizeof(Gfx), OM_OBJ_TAG);
    }
    pirateDuel_SparkGfxBuild();
    *pirateDuel_sparkObj->model = Hu3DDisplayListModelCreate(0x684, pirateDuel_sparkDl[Hu3DBufNo], 4);
    pirateDuel_sparkObj->work[0] = 0;
}

// Builds the draw commands of the sparks.
void pirateDuel_SparkGfxBuild(void) {
    Gfx *gfx;
    Vtx *vtx;
    s32 left;
    s32 first;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = pirateDuel_sparkDl[i];
        vtx = pirateDuel_sparkVtx[i];
        left = 48;
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
        gSPTexture(gfx++, 0, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
        first = 0;
        do {
            count = left;
            if (count >= 30) {
                count = 30;
            }
            left -= count;
            gSPVertex(gfx++, &vtx[first], count, 0);
            for (j = 0; j < count; j += 3) {
                gSP1Triangle(gfx++, j, j + 1, j + 2, 0);
            }
            first += count;
        } while (left != 0);
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
}

// Moves the sparks.
void pirateDuel_SparkMain(omObjData *obj) {
    Vec dir;
    Vtx *vtx;
    SparkWork *spark;
    s32 i;
    s32 j;
    s16 value;

    *HmfModelData[*obj->model].hmf->dispList = pirateDuel_sparkDl[Hu3DBufNo];
    if (pirateDuel_sparkObj->work[0] != 0) {
        vtx = pirateDuel_sparkVtx[Hu3DBufNo];
        spark = obj->data;
        for (i = 0; i < 16; i++, spark++) {
            dir.x = spark->dir.x;
            dir.y = spark->dir.y;
            dir.z = spark->dir.z;
            MBVecNormalize(&dir);
            for (j = 0; j < 4; j++) {
                vtx->v.cn[j] = spark->color[0][j];
            }
            vtx->v.ob[0] = spark->pos.x;
            vtx->v.ob[1] = spark->pos.y;
            vtx->v.ob[2] = spark->pos.z;
            vtx++;
            for (j = 0; j < 4; j++) {
                vtx->v.cn[j] = spark->color[1][j];
            }
            vtx->v.ob[0] = dir.x * spark->length + spark->pos.x;
            vtx->v.ob[1] = dir.y * spark->length + spark->pos.y;
            vtx->v.ob[2] = dir.z * spark->length + spark->pos.z;
            vtx++;
            for (j = 0; j < 4; j++) {
                vtx->v.cn[j] = spark->color[1][j];
            }
            vtx->v.ob[0] = (dir.x + 0.08f) * (spark->length - 15.0f) + spark->pos.x;
            vtx->v.ob[1] = (spark->length - 15.0f) * dir.y + spark->pos.y;
            vtx->v.ob[2] = (spark->length - 15.0f) * dir.z + spark->pos.z;
            vtx++;
            spark->pos.x = dir.x * spark->speed + spark->pos.x;
            spark->pos.y = dir.y * spark->speed + spark->pos.y;
            spark->pos.z = dir.z * spark->speed + spark->pos.z;
            for (j = 0; j < 3; j++) {
                value = spark->color[j][0];
                value -= 5;
                if (value < 0) {
                    value = 0;
                }
                spark->color[j][0] = value;
                value = spark->color[j][1];
                value -= 13;
                if (value < 0) {
                    value = 0;
                }
                spark->color[j][1] = value;
                value = spark->color[j][2];
                value -= 18;
                if (value < 0) {
                    value = 0;
                }
                spark->color[j][2] = value;
            }
        }
        if (++obj->work[2] >= obj->work[1]) {
            obj->work[0] = 0;
            Hu3DModelAttrChange(*obj->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Starts the sparks where the swords meet.
void pirateDuel_SparkStart(f32 x, f32 y, f32 z, u8 time) {
    SparkWork *spark;
    s32 i;
    s32 j;
    s32 k;

    omSetTra(pirateDuel_sparkObj, x, y, z);
    pirateDuel_sparkObj->work[1] = time;
    pirateDuel_sparkObj->work[0] = 1;
    pirateDuel_sparkObj->work[2] = 0;
    Hu3DModelAttrChange(*pirateDuel_sparkObj->model, HU3D_ATTR_DISPOFF, 0);
    spark = pirateDuel_sparkObj->data;
    for (i = 0; i < 16; i++, spark++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 4; k++) {
                spark->color[j][k] = pirateDuel_sparkColors[j][k];
            }
        }
        spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
        spark->length = rand8() % 120 - 40;
        spark->speed = rand8() % 110 - 50;
        spark->dir.x = sindf((rand8() + rand8()) % 360);
        spark->dir.y = sindf((rand8() + rand8()) % 360);
        spark->dir.z = sindf((rand8() + rand8()) % 360);
        if (spark->dir.x == 0.0f && spark->dir.y == 0.0f && spark->dir.z == 0.0f) {
            spark->dir.y = 1.0f;
        }
        MBVecNormalize(&spark->dir);
    }
}

// The sword flies out of the loser's hand.
void pirateDuel_SwordFly(void) {
    f32 speedY;
    f32 x;
    f32 y;
    f32 z;
    f32 rotX;
    f32 rotY;
    f32 rotZ;

    MBModelHookReset(pirateDuel_swordModels[pirateDuel_swordPlayer]);
    Hu3DModelRotSet(pirateDuel_swordModels[pirateDuel_swordPlayer], 0.0f, 0.0f, 0.0f);
    speedY = 20.0f;
    if (pirateDuel_swordState == 2) {
        speedY = 0.0f;
    }
    x = gPlayers[pirateDuel_swordPlayer].player_obj->coords.x;
    y = gPlayers[pirateDuel_swordPlayer].player_obj->coords.y + 100.0f;
    z = gPlayers[pirateDuel_swordPlayer].player_obj->coords.z;
    rotX = 0.0f;
    rotY = 90.0f;
    rotZ = rotX;
    while (y > 0.0f) {
        if (pirateDuel_swordState == 2) {
            x -= 40.0f;
        } else if (pirateDuel_swordPlayer == pirateDuel_challenger) {
            x -= 20.0f;
        } else {
            x += 20.0f;
        }
        y += speedY;
        speedY -= 2.0f;
        if (pirateDuel_swordState == 1) {
            if (pirateDuel_swordPlayer == pirateDuel_challenger) {
                rotZ -= 45.0f;
            } else {
                rotZ += 45.0f;
            }
        }
        Hu3DModelPosSet(pirateDuel_swordModels[pirateDuel_swordPlayer], x, y, z);
        Hu3DModelRotSet(pirateDuel_swordModels[pirateDuel_swordPlayer], rotX, rotY, rotZ);
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Works out the way of the shadow during a motion (SHADOW_MOVE_...). The players have different sizes,
// so each character has its own distances.
void pirateDuel_ShadowMoveStart(s32 playerNo, s32 kind) {
    f32 near[6] = { 55.0f, 30.0f, 55.0f, 50.0f, 30.0f, 20.0f };
    f32 far[6] = { 70.0f, 80.0f, 80.0f, 80.0f, 70.0f, 50.0f };
    f32 back[6] = { 40.0f, 30.0f, 0.0f, 0.0f, 0.0f, -10.0f };
    f32 backTime[6] = { 10.0f, 10.0f, 10.0f, 0.0f, 0.0f, 0.0f };
    omObjData *obj;
    ShadowMoveWork *work;
    f32 start;
    f32 end;
    s32 i;

    obj = omAddObj(16, 0, 0, -1, pirateDuel_ShadowMoveMain);
    work = obj->data = HuMemAllocTag(sizeof(ShadowMoveWork), OM_OBJ_TAG);
    if (kind == SHADOW_MOVE_DRAW) {
        start = 0.0f;
        end = near[gPlayers[playerNo].character];
        work->count = Hu3DModelMotionMaxTimeGet(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == pirateDuel_opponent) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == SHADOW_MOVE_STRIKE) {
        start = near[gPlayers[playerNo].character];
        end = far[gPlayers[playerNo].character];
        work->count = Hu3DModelMotionMaxTimeGet(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == pirateDuel_opponent) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == SHADOW_MOVE_STRIKE_BACK) {
        start = far[gPlayers[playerNo].character];
        end = near[gPlayers[playerNo].character];
        work->count = Hu3DModelMotionMaxTimeGet(*gPlayers[playerNo].player_obj->omObj1->model) * 10.0f;
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == pirateDuel_opponent) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == SHADOW_MOVE_LOWER) {
        start = near[gPlayers[playerNo].character];
        end = 0.0f;
        work->count = Hu3DModelMotionMaxTimeGet(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == pirateDuel_opponent) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == SHADOW_MOVE_HIT) {
        start = near[gPlayers[playerNo].character];
        end = back[gPlayers[playerNo].character];
        work->count = Hu3DModelMotionMaxTimeGet(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            if (i < (s32)backTime[gPlayers[playerNo].character]) {
                work->points[i] = start;
            } else {
                work->points[i] = end;
            }
            if (playerNo == pirateDuel_opponent) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == SHADOW_MOVE_GET_UP) {
        start = back[gPlayers[playerNo].character];
        end = 0.0f;
        work->count = Hu3DModelMotionMaxTimeGet(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == pirateDuel_opponent) {
                work->points[i] = -work->points[i];
            }
        }
    }
    work->index = 0;
    work->playerNo = playerNo;
    work->x = gPlayers[playerNo].player_obj->omObj2->trans.x;
}

// Moves the shadow along that way.
void pirateDuel_ShadowMoveMain(omObjData *obj) {
    ShadowMoveWork *work = obj->data;
    f32 x;

    x = work->x + work->points[work->index];
    Hu3DModelPosSet(pirateDuel_shadowModels[work->playerNo], x, 0.0f, gPlayers[work->playerNo].player_obj->coords.z);
    work->index += 2;
    if (work->index >= work->count) {
        omDelObj(obj);
    }
}

// Shows the marks of the players.
void pirateDuel_MarkShow(void) {
    s16 pos[2][2] = { { 88, 46 }, { 232, 46 } };
    s32 i;

    for (i = 0; i < 2; i++) {
        espPosSet(pirateDuel_markSprites[i], pos[i][0], pos[i][1]);
        espPosSet(pirateDuel_markBackSprites[i], pos[i][0], pos[i][1]);
        espDispOn(pirateDuel_markSprites[i]);
        espDispOn(pirateDuel_markBackSprites[i]);
        espPriSet(pirateDuel_markSprites[i], 0x100);
        espPriSet(pirateDuel_markBackSprites[i], 0xF8);
    }
}

// Shows the row of buttons.
void pirateDuel_ButtonRowShow(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        espPosSet(pirateDuel_buttonSprites1[i], i * 24 + 40, 46);
        espPosSet(pirateDuel_buttonSprites2[i], i * 24 + 184, 46);
        espDispOn(pirateDuel_buttonSprites1[i]);
        espDispOn(pirateDuel_buttonSprites2[i]);
        espPriSet(pirateDuel_buttonSprites1[i], 0xF0);
        espPriSet(pirateDuel_buttonSprites2[i], 0xF0);
    }
}

// Makes the next button of each player bigger and smaller.
void pirateDuel_ButtonPulse(void) {
    f32 angle;
    f32 scale;
    s32 i;

    angle = 0.0f;
    do {
        scale = sindf(angle) * 0.2f + 1.0f;
        for (i = 0; i < 2; i++) {
            if (pirateDuel_buttonNos[i] < 5) {
                espScaleSet(pirateDuel_buttonSprites1[i * 5 + pirateDuel_buttonNos[i]], scale, scale);
            }
        }
        angle += 30.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();
    } while (pirateDuel_buttonNos[0] < 5 && pirateDuel_buttonNos[1] < 5);
}

// The right button was pressed: goes on to the next one and lets the picture disappear.
void pirateDuel_ButtonHit(s32 side) {
    omObjData *obj;
    ButtonShrinkWork *work;

    obj = omAddObj(16, 0, 0, -1, pirateDuel_ButtonShrinkMain);
    work = obj->data = HuMemAllocTag(sizeof(ButtonShrinkWork), OM_OBJ_TAG);
    work->side = side;
    work->slot = pirateDuel_buttonNos[side];
    pirateDuel_buttonNos[side]++;
    work->angle = 60.0f;
}

// Makes the picture of the pressed button smaller until it is gone.
void pirateDuel_ButtonShrinkMain(omObjData *obj) {
    ButtonShrinkWork *work = obj->data;
    f32 scale;

    if (work->angle > 270.0f) {
        work->angle = 270.0f;
    }
    scale = sindf(work->angle) + 1.0f;
    espScaleSet(pirateDuel_buttonSprites1[work->side * 5 + work->slot], scale, scale);
    work->angle += 15.0f;
    if (work->angle == 270.0f || pirateDuel_isMissing[work->side] == 1) {
        omDelObj(obj);
    }
}

// A player pressed the wrong button: the row disappears for a moment.
void pirateDuel_MissStart(s32 side) {
    omObjData *obj;
    MissWork *work;
    s32 i;
    s16 sound;

    obj = omAddObj(16, 0, 0, -1, pirateDuel_MissMain);
    work = obj->data = HuMemAllocTag(sizeof(MissWork), OM_OBJ_TAG);
    work->side = side;
    if (side == 0) {
        work->playerNo = pirateDuel_challenger;
    } else {
        work->playerNo = pirateDuel_opponent;
    }
    work->time = 0;
    pirateDuel_isMissing[side] = 1;
    MBMotionShiftSet(gPlayers[work->playerNo].player_obj, 11, 0, 5, 0);
    for (i = 0; i < 5; i++) {
        espDispOff(pirateDuel_buttonSprites1[side * 5 + i]);
        espScaleSet(pirateDuel_buttonSprites1[side * 5 + i], 1.0f, 1.0f);
    }
    sound = HuAudFXPlay(0x3B7);
    if (side == 0) {
        HuAudFXPanSet(sound, 32);
    } else {
        HuAudFXPanSet(sound, 96);
    }
}

// The wait after a wrong button. Then the player starts again with the first button.
void pirateDuel_MissMain(omObjData *obj) {
    MissWork *work = obj->data;
    s32 i;

    work->time++;
    if (work->time == 15) {
        pirateDuel_isMissing[work->side] = 0;
        if (pirateDuel_signal == 0) {
            for (i = 0; i < 5; i++) {
                espDispOn(pirateDuel_buttonSprites1[work->side * 5 + i]);
                espScaleSet(pirateDuel_buttonSprites1[work->side * 5 + i], 1.0f, 1.0f);
            }
            pirateDuel_buttonNos[work->side] = 0;
        }
        omDelObj(obj);
    }
    if (pirateDuel_signal == 1) {
        pirateDuel_isMissing[work->side] = 0;
        omDelObj(obj);
    }
}

// Counts the time down.
void pirateDuel_TimeLimitMain(void) {
    s32 count;
    s32 timer;

    for (timer = 0; timer < 1650; timer++) {
        if (pirateDuel_signal != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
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
        if (pirateDuel_signal != 0) {
            GMesTimerEnd();
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    } while (count > 0);
    GMesTimerEnd();
    if (pirateDuel_isPractice != 0) {
        HuAudSeqFadeOut(30);
    }
    pirateDuel_signal = 1;
    pirateDuel_matchState = MATCH_DRAW;
    omDelPrcObj(NULL);
}
