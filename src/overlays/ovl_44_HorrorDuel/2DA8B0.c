/*
 * Mushroom Brew, the duel of Horror Land.
 *
 * 16 pictures of mushrooms are shown one after the other, faster and faster. The players throw the
 * same mushroom (A, B or Z) into their pots. The one with more right mushrooms wins.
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
    MATCH_DRAW = 1,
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

typedef struct FlashWork {
    /* 0x00 */ s32 time;
    /* 0x04 */ s32 index;
} FlashWork;

typedef struct MushroomWork {
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 index;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 speed;
    /* 0x10 */ s32 time;
    /* 0x14 */ s32 playerNo;
    /* 0x18 */ s32 screenX;
    /* 0x1C */ s32 screenY;
    /* 0x20 */ s32 flags;
    /* 0x24 */ f32 scale;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 isRight;
} MushroomWork;

/* answers of the computer players, 16 for each player */
typedef struct ChoiceWork {
    /* 0x000 */ s32 delay[32];
    /* 0x080 */ s32 step[2];
    /* 0x088 */ s32 isWrong[32];
    /* 0x108 */ s32 choice[32];
    /* 0x188 */ s32 timer[2];
} ChoiceWork;

extern s32 horrorDuel_comKey; // button that the computer player presses in the menu
extern s32 horrorDuel_opponent; // player who was challenged
extern s32 horrorDuel_challenger; // player who started the duel
extern s32 horrorDuel_isTakingPart[]; // the player can be part of the duel
extern s32 horrorDuel_playerNum; // number of players in isTakingPart
extern s32 horrorDuel_signal; // set by a process when it has finished
extern s32 horrorDuel_bet; // coins that both players bet
extern Object *horrorDuel_hostParachute; // parachute on which the host comes down
extern s32 horrorDuel_isPractice; // the duel is played without the board and without a bet
extern s32 horrorDuel_panelPlayers[]; // player of each place on the screen
extern PanelMove horrorDuel_panelMoves[]; // places of the player panels before and after each movement
extern s32 horrorDuel_lastPanelMove; // number of the movement of the panels, 6 also moves the coins
extern s32 horrorDuel_maxBet; // highest bet
extern s32 horrorDuel_minBet; // lowest bet
extern s32 horrorDuel_turn; // current turn of the game
extern s32 horrorDuel_messageType; // kind of text in the message and how it is closed
extern s32 horrorDuel_messagePlayer; // player whose name is in the message
extern s32 horrorDuel_message; // number of the message
extern s32 horrorDuel_messageX; // x of the message window
extern s32 horrorDuel_messageFlags; // bit 0: the message ends only when the button is pressed
extern s32 horrorDuel_messageY; // y of the message window
extern s32 horrorDuel_unusedFlags[]; // set to 0 for each player and never read
extern omObjData *horrorDuel_flashObjs[]; // object of the flash above the pot of each player
extern s32 horrorDuel_scores[]; // right mushrooms of each player
extern omObjData *horrorDuel_mushroomObjs[]; // object of the falling mushroom of each player
extern s32 horrorDuel_isFlashStopped[]; // the flash above the pot has to end
extern s32 horrorDuel_isRumbleDone; // ends RumbleMain
extern s32 horrorDuel_pictureOrder[]; // random order of the 16 pictures
extern s32 horrorDuel_pictureSprites[]; // sprites of the three kinds of mushrooms
extern s32 horrorDuel_potFlashSprites[]; // flash above the pot of each player
extern s32 horrorDuel_shownKind; // kind of mushroom that is shown now
extern s32 horrorDuel_showTimes[]; // frames each picture is shown, shorter and shorter
extern Vec horrorDuel_potPos[]; // places of the two pots
extern s32 horrorDuel_handFlashSprites[]; // flash in the hand of each player
extern s32 horrorDuel_mushroomModels[]; // the three mushrooms for each player
extern s32 horrorDuel_isMushroomFalling[]; // a mushroom of the player is on its way
extern omObjData *horrorDuel_choiceObj; // object that reads the buttons
extern Vec horrorDuel_handPos[]; // place of the hand of each player

extern s32 *horrorDuel_playerMotions[]; // motions of each character
extern Vec horrorDuel_hostStartPos; // place where the host lands
extern Vec horrorDuel_hostWaitPos; // place where the host waits during the duel
extern Vec horrorDuel_hostRulePos; // place from which the host explains the rules
extern Vec horrorDuel_challengerPos; // place of the player who started the duel
extern Vec horrorDuel_opponentPos; // place of the opponent
extern Vec horrorDuel_challengerPotPos; // place of the challenger behind the pot
extern Vec horrorDuel_opponentPotPos; // place of the opponent behind the pot
extern f32 horrorDuel_shadowScales[]; // size of the shadow of each character
extern s32 horrorDuel_matchState; // state of the duel (MATCH_...)
extern s16 horrorDuel_wandModels[]; // thing on a wooden stick in the hand of each player, probably a wand
extern s16 horrorDuel_shadowModels[]; // shadow of each player
extern s32 horrorDuel_pictureAnims[]; // pictures of the three kinds of mushrooms
extern s32 horrorDuel_handFlashAnim; // picture of the flash in the player's hand
extern s32 horrorDuel_potFlashAnim; // picture of the flash above the pot
extern s32 horrorDuel_winnerSide; // pot of the winner, -1 a draw
extern s16 horrorDuel_endSound; // sound after the winner is known
extern Object *horrorDuel_host; // the host of the duel
extern s16 horrorDuel_potModels[]; // the two pots
extern s16 horrorDuel_potShadowModels[]; // shadows of the two pots

void horrorDuel_PictureReset(void);
void horrorDuel_EmptyObjMain(omObjData *obj);
void horrorDuel_FadeOut(omObjData *obj);
void horrorDuel_ParachuteShrinkMain(omObjData *obj);
void horrorDuel_FadeOutWait(omObjData *obj);
void horrorDuel_PanelMoveMain(omObjData *obj);
void horrorDuel_ComKeyStart(s32 cursor, s32 target, s32 mode);
s32 horrorDuel_ComKeyGet(void);
s32 horrorDuel_PadGet(void);
void horrorDuel_ComKeyMain(omObjData *obj);
s16 horrorDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed);
void horrorDuel_Init(void);
void horrorDuel_Main(void);
void horrorDuel_ExitWait(omObjData *obj);
void horrorDuel_FlashMain(omObjData *obj);
void horrorDuel_MushroomMain(omObjData *obj);
void horrorDuel_FlashStart(s32 index, f32 y);
void horrorDuel_PictureOrderSet(void);
void horrorDuel_ChoiceMain(omObjData *obj);
void horrorDuel_MushroomThrow(s32 kind, s32 index, s32 playerNo, s32 isRight);
void horrorDuel_MessageShow(void);
void horrorDuel_PanelMoveStart(s32 index);
void horrorDuel_ExitStart(void);
void horrorDuel_ParachuteShrinkStart(void);
void horrorDuel_OpponentChoose(void);
void horrorDuel_BetChoose(void);
void horrorDuel_ChoiceStart(void);
void horrorDuel_PictureShow(void);
void horrorDuel_EmptyObjCreate(void);
void horrorDuel_RumbleMain(void);

// Starts the duel.
void horrorDuel_OvlEntry(void) {
    omInitObjMan(40, 40);
    omSysObjInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    horrorDuel_Init();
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
    omAddPrcObj(horrorDuel_Main, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, horrorDuel_ExitWait);
}

// Sets the start values of the duel.
void horrorDuel_Init(void) {
    s32 mask;
    s32 i;

    horrorDuel_opponent = -1;
    horrorDuel_messageFlags = 0;
    horrorDuel_isPractice = 0;
    if (_CheckFlag(FLAG_BOARD_GAME) == 0) {
        horrorDuel_isPractice = 1;
    }
    mask = mbBoardData.duelPlayerMask;
    if (_CheckFlag(FLAG_DEBUG_MENU)) {
        if (HuPadBtn[0] & A_BUTTON) {
            mask = 1;
            horrorDuel_isPractice = 0;
        }
        if (HuPadBtn[0] & B_BUTTON) {
            mask = 1;
            horrorDuel_isPractice = 1;
        }
    }
    horrorDuel_challenger = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        horrorDuel_challenger++;
    }
    horrorDuel_playerNum = 1;
    horrorDuel_isTakingPart[i] = 1;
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
            horrorDuel_playerNum++;
            horrorDuel_isTakingPart[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        horrorDuel_unusedFlags[i] = 0;
    }
    if (horrorDuel_playerNum == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (horrorDuel_isTakingPart[i] == 1 && i != horrorDuel_challenger) {
                horrorDuel_opponent = i;
                break;
            }
        }
    }
    horrorDuel_PictureOrderSet();
    for (i = 0; i < 2; i++) {
        horrorDuel_scores[i] = 0;
        horrorDuel_mushroomObjs[i] = NULL;
        horrorDuel_flashObjs[i] = NULL;
        horrorDuel_isFlashStopped[i] = 0;
    }
    horrorDuel_isRumbleDone = 0;
    mbKettouWinner = 0;
    mbKettouLoser = 0;
    horrorDuel_turn = GwSystem.current_turn;
}

// Leaves the duel when the end is reached.
void horrorDuel_ExitWait(omObjData *obj) {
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
void horrorDuel_CameraInit(void) {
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
void horrorDuel_Main(void) {
    MBModelPath *moves[4];
    Vec pos[2];
    s32 sprites[3] = { 0xA0239, 0xA023A, 0xA023B };
    s32 models[3] = { 0xA0236, 0xA0237, 0xA0238 };
    Vec places[2] = { { -200.0f, 0.0f, 500.0f }, { 200.0f, 0.0f, 500.0f } };
    f32 shake[32] = {
        0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, -1.0f,
        0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, -1.0f,
        0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, -1.0f,
        0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, -1.0f,
    };
    Vec center;
    s32 files[3] = { 2, 0x800A7, 0x800AA };
    s32 delays[6] = { 35, 30, 50, 35, 30, 35 };
    s32 character;
    s32 index;
    s32 count;
    s32 j;
    s16 voice;
    u16 done;
    s32 i;
    f32 power;
    f32 height;
    f32 speed;
    f32 scale;
    Object *star;
    MBTrail *effect;

    MBBackLoad(17);
    MBCameraNearFarSet(80.0f, 8000.0f);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (horrorDuel_isTakingPart[i] != 0) {
            character = gPlayers[i].character;
            MBPlayerModelCreate(i, horrorDuel_playerMotions[character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 1, 0);
            gPlayers[i].player_obj->coords.x = -1000.0f;
            gPlayers[i].player_obj->coords.y = 0.0f;
            gPlayers[i].player_obj->coords.z = 700.0f;
            gPlayers[i].flags |= 2;
            MBModelTempAllocFree(gPlayers[i].player_obj);
            horrorDuel_wandModels[i] = ModelRead3(0xA0230, 0x489);
            horrorDuel_shadowModels[i] = ModelRead3(0xD, 0x48D);
            Hu3DModelScaleSet(horrorDuel_shadowModels[i], horrorDuel_shadowScales[character], 1.0f, horrorDuel_shadowScales[character]);
            MBModelHookSet(gPlayers[i].player_obj, "item_hook", horrorDuel_wandModels[i]);
        }
    }
    horrorDuel_host = MBModelFileCreate(0x800A6, 13, 1.0f, 1.0f, files);
    MBGuideFaceCreate(horrorDuel_host, 1, 11, 0x800AD);
    horrorDuel_host->coords.x = horrorDuel_hostStartPos.x;
    horrorDuel_host->coords.y = 0.0f;
    horrorDuel_host->coords.z = horrorDuel_hostStartPos.z;
    MBVecDirGet(&horrorDuel_host->coords, &horrorDuel_hostStartPos, &horrorDuel_host->rot);
    if (horrorDuel_isPractice == 0) {
        horrorDuel_host->velocity.x = horrorDuel_hostStartPos.y;
        horrorDuel_host->velocity.y = 7.5f;
        horrorDuel_host->velocity.z = 0.0f;
        horrorDuel_hostParachute = MBModelFileCreate(0xA019D, 13, 1.0f, 1.0f, NULL);
        horrorDuel_hostParachute->coords.x = horrorDuel_hostStartPos.x;
        horrorDuel_hostParachute->coords.y = 0.0f;
        horrorDuel_hostParachute->coords.z = horrorDuel_hostStartPos.z;
        horrorDuel_hostParachute->velocity.x = horrorDuel_hostStartPos.y;
        horrorDuel_hostParachute->velocity.y = 7.5f;
        horrorDuel_hostParachute->velocity.z = 0.0f;
    }
    scale = 0.0f;
    horrorDuel_potModels[0] = ModelRead3(0xA0234, 0x699);
    horrorDuel_potModels[1] = ModelRead3(0xA0235, 0x699);
    horrorDuel_potShadowModels[0] = ModelRead3(0xD, 0x699);
    horrorDuel_potShadowModels[1] = Hu3DModelLink(horrorDuel_potShadowModels[0]);
    for (i = 0; i < 2; i++) {
        horrorDuel_potFlashAnim = espFileLoad(0xA024C);
        horrorDuel_potFlashSprites[i] = InitEspriteSlot(horrorDuel_potFlashAnim, 0, 0);
        espPosSet(horrorDuel_potFlashSprites[i], 160, 120);
        espDispOff(horrorDuel_potFlashSprites[i]);
        espColorSet(horrorDuel_potFlashSprites[i], 255, 255, 255);
        espAttrSet(horrorDuel_potFlashSprites[i], 0x4000);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSet(horrorDuel_potModels[i], horrorDuel_potPos[i].x, horrorDuel_potPos[i].y + 0.0f, horrorDuel_potPos[i].z);
        Hu3DModelPosSet(horrorDuel_potShadowModels[i], horrorDuel_potPos[i].x, 0.0f, horrorDuel_potPos[i].z);
        Hu3DModelScaleSet(horrorDuel_potShadowModels[i], scale, 1.0f, scale);
        horrorDuel_handFlashAnim = espFileLoad(0xA0248);
        horrorDuel_handFlashSprites[i] = InitEspriteSlot(horrorDuel_handFlashAnim, 0, 1);
        espPosSet(horrorDuel_handFlashSprites[i], 160, 120);
        espDispOff(horrorDuel_handFlashSprites[i]);
        espColorSet(horrorDuel_handFlashSprites[i], 255, 255, 255);
    }
    for (i = 0; i < 3; i++) {
        horrorDuel_pictureAnims[i] = espFileLoad(sprites[i]);
        horrorDuel_pictureSprites[i] = InitEspriteSlot(horrorDuel_pictureAnims[i], 0, 1);
        espPosSet(horrorDuel_pictureSprites[i], 160, 120);
        espDispOff(horrorDuel_pictureSprites[i]);
        horrorDuel_mushroomModels[i * 2] = ModelRead3(models[i], 0x69D);
        horrorDuel_mushroomModels[i * 2 + 1] = Hu3DModelLink(horrorDuel_mushroomModels[i * 2]);
        Hu3DModelPosSet(horrorDuel_mushroomModels[i * 2], places[0].x, places[0].y, places[0].z);
        Hu3DModelPosSet(horrorDuel_mushroomModels[i * 2 + 1], places[1].x, places[1].y, places[1].z);
    }
    star = MBModelFileCreate(0xA0159, 13, 1.0f, 1.0f, NULL);
    star->coords.x = 0.0f;
    star->coords.y = 0.0f;
    star->coords.z = 0.0f;
    MBModelDispOff(star);
    PlayMusic(37);
    InitFadeIn(0, 16);
    if (horrorDuel_isPractice == 0) {
        for (;; HuPrcVSleep()) {
            horrorDuel_hostParachute->velocity.x = horrorDuel_host->velocity.x;
            horrorDuel_host->velocity.x -= horrorDuel_host->velocity.y;
            if (horrorDuel_host->velocity.x <= horrorDuel_host->coords.y) {
                horrorDuel_host->velocity.x = horrorDuel_host->coords.y;
                break;
            }
        }
        horrorDuel_ParachuteShrinkStart();
        index = (horrorDuel_playerNum == 4) ? 0 : -1;
        if (horrorDuel_playerNum == 3) {
            index = 6;
        }
        if (index != -1) {
            horrorDuel_PanelMoveStart(index);
            WAIT_UNTIL(horrorDuel_signal != 0);
            HuAudFXPlay(232);
            omAddPrcObj(horrorDuel_OpponentChoose, 0x12, 0, 0);
            horrorDuel_signal = 0;
            WAIT_UNTIL(horrorDuel_signal != 0);
            horrorDuel_PanelMoveStart(1);
            WAIT_UNTIL(horrorDuel_signal != 0);
            horrorDuel_PanelMoveStart(2);
            WAIT_UNTIL(horrorDuel_signal != 0);
        } else {
            horrorDuel_PanelMoveStart(7);
            WAIT_UNTIL(horrorDuel_signal != 0);
        }
        MBVsSprCreateY(160.0f, 90.0f);
        HuPrcSleep(10);
        horrorDuel_lastPanelMove = 1;
        horrorDuel_PanelMoveStart(3);
        WAIT_UNTIL(horrorDuel_signal != 0);
        omAddPrcObj(horrorDuel_BetChoose, 0x12, 0, 0);
        horrorDuel_signal = 0;
        WAIT_UNTIL(horrorDuel_signal != 0);
        horrorDuel_PanelMoveStart(4);
        MBVsSprKill();
        WAIT_UNTIL(horrorDuel_signal != 0);
    }
    gPlayers[horrorDuel_challenger].player_obj->coords.x = -400.0f;
    gPlayers[horrorDuel_opponent].player_obj->coords.x = 400.0f;
    MBMotionShiftSet(gPlayers[horrorDuel_challenger].player_obj, 0, 0, 5, 2);
    moves[0] = MBModelPathCreate(gPlayers[horrorDuel_challenger].player_obj, 15.0f, 1, &horrorDuel_challengerPos);
    MBMotionShiftSet(gPlayers[horrorDuel_opponent].player_obj, 0, 0, 5, 2);
    moves[1] = MBModelPathCreate(gPlayers[horrorDuel_opponent].player_obj, 15.0f, 1, &horrorDuel_opponentPos);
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
    MBMotionShiftSet(gPlayers[horrorDuel_challenger].player_obj, 1, 0, 5, 2);
    MBMotionShiftSet(gPlayers[horrorDuel_opponent].player_obj, 1, 0, 5, 2);
    moves[0] = MBModelPathCreate(horrorDuel_host, 30.0f, 1, &horrorDuel_hostRulePos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    horrorDuel_host->rot.x = sinf(0.34906584f);
    horrorDuel_host->rot.y = 0.0f;
    horrorDuel_host->rot.z = cosf(0.34906584f);
    horrorDuel_host->omObj1->rot.z = 20.0f;
    HuAudFXPlay(232);
    horrorDuel_message = 0x224;
    horrorDuel_messageX = 90;
    horrorDuel_messageY = 33;
    horrorDuel_messageType = MESSAGE_RULES;
    omAddPrcObj(horrorDuel_MessageShow, 0x12, 0, 0);
    horrorDuel_signal = 0;
    WAIT_UNTIL(horrorDuel_signal != 0);
    horrorDuel_host->rot.x = sindf(0.0f);
    horrorDuel_host->rot.y = 0.0f;
    horrorDuel_host->rot.z = cosdf(horrorDuel_host->rot.y);
    horrorDuel_host->omObj1->rot.z = 0.0f;
    moves[0] = MBModelPathCreate(horrorDuel_host, 30.0f, 1, &horrorDuel_hostWaitPos);
    WAIT_UNTIL(MBModelPathStep(moves[0]) != 0);
    HuMemMemoryFreePerm(moves[0]);
    horrorDuel_host->rot.x = sindf(0.0f);
    horrorDuel_host->rot.y = 0.0f;
    horrorDuel_host->rot.z = cosdf(horrorDuel_host->rot.y);
    speed = 0.0f;
    height = horrorDuel_potPos[0].y;
    HuAudFXPlay(0x3D6);
    while (height > 0.0f) {
        for (i = 0; i < 2; i++) {
            HmfModelData[horrorDuel_potModels[i]].pos.y = height + 0.0f;
            Hu3DModelScaleSet(horrorDuel_potShadowModels[i], scale, 1.0f, scale);
        }
        height -= speed;
        if (height < 0.0f) {
            height = 0.0f;
        }
        scale += 3.0 / 28.0;
        speed += 2.0;
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HmfModelData[horrorDuel_potModels[i]].pos.y = 0.0f;
    }
    HuAudFXPlay(0x3D4);
    MBMotionShiftSet(gPlayers[horrorDuel_challenger].player_obj, 0, 0, 5, 2);
    moves[0] = MBModelPathCreate(gPlayers[horrorDuel_challenger].player_obj, 15.0f, 1, &horrorDuel_challengerPotPos);
    MBMotionShiftSet(gPlayers[horrorDuel_opponent].player_obj, 0, 0, 5, 2);
    moves[1] = MBModelPathCreate(gPlayers[horrorDuel_opponent].player_obj, 15.0f, 1, &horrorDuel_opponentPotPos);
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
    MBMotionShiftSet(gPlayers[horrorDuel_challenger].player_obj, 1, 0, 5, 2);
    MBMotionShiftSet(gPlayers[horrorDuel_opponent].player_obj, 1, 0, 5, 2);
    HuVecCopyXYZ(&pos[0], horrorDuel_potPos[0].x, 0.0f, horrorDuel_potPos[0].z);
    HuVecCopyXYZ(&pos[1], horrorDuel_potPos[1].x, 0.0f, horrorDuel_potPos[1].z);
    MBModelTurnCreate(gPlayers[horrorDuel_challenger].player_obj, &pos[0], 10);
    MBModelTurnCreate(gPlayers[horrorDuel_opponent].player_obj, &pos[1], 10);
    HuPrcSleep(20);
    HuPrcSleep(15);
    HuAudFXPlay(232);
    horrorDuel_message = 0x225;
    horrorDuel_messageX = 80;
    horrorDuel_messageY = 70;
    horrorDuel_messageType = MESSAGE_PLAIN;
    omAddPrcObj(horrorDuel_MessageShow, 0x12, 0, 0);
    horrorDuel_signal = 0;
    WAIT_UNTIL(horrorDuel_signal != 0);
    HuWinAllKill();
    GMesCreate(GMES_MES_START_B);
    WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    horrorDuel_EmptyObjCreate();
    HuPrcSleep(18);
    omAddPrcObj(horrorDuel_PictureShow, 0x12, 0, 0);
    horrorDuel_ChoiceStart();
    horrorDuel_signal = 0;
    WAIT_UNTIL(horrorDuel_signal != 0);
    omDelObj(horrorDuel_choiceObj);
    if (horrorDuel_scores[0] > horrorDuel_scores[1]) {
        horrorDuel_matchState = MATCH_CHALLENGER_WINS;
        mbKettouWinner = horrorDuel_challenger;
        mbKettouLoser = horrorDuel_opponent;
        horrorDuel_winnerSide = 0;
    }
    if (horrorDuel_scores[0] < horrorDuel_scores[1]) {
        horrorDuel_matchState = MATCH_OPPONENT_WINS;
        mbKettouLoser = horrorDuel_challenger;
        mbKettouWinner = horrorDuel_opponent;
        horrorDuel_winnerSide = 1;
    }
    if (horrorDuel_scores[0] == horrorDuel_scores[1]) {
        horrorDuel_matchState = MATCH_DRAW;
        mbKettouWinner = -1;
        mbKettouLoser = -1;
        horrorDuel_winnerSide = -1;
    }
    MBMotionShiftSet(horrorDuel_host, 1, 0, 5, 0);
    HuPrcSleep(23);
    MBMotionShiftSet(horrorDuel_host, 0, 0, 20, 2);
    HuAudFXPlay(232);
    HuWinInit();
    omPauseDisableF = 1;
    horrorDuel_message = 0x226;
    horrorDuel_messageX = 90;
    horrorDuel_messageY = 70;
    horrorDuel_messageType = MESSAGE_PLAIN;
    omAddPrcObj(horrorDuel_MessageShow, 0x12, 0, 0);
    horrorDuel_signal = 0;
    WAIT_UNTIL(horrorDuel_signal != 0);
    if (horrorDuel_matchState == MATCH_DRAW) {
        speed = 0.0f;
        count = 0;
        height = 0.0f;
        if (horrorDuel_isPractice != 0) {
            HuAudSeqFadeOut(30);
        }
        HuAudFXPlay(0x3D7);
        while (height < 500.0f) {
            for (i = 0; i < 2; i++) {
                HmfModelData[horrorDuel_potModels[i]].pos.y = height + 0.0f;
                Hu3DModelScaleSet(horrorDuel_potShadowModels[i], scale, 1.0f, scale);
            }
            scale -= 3.0 / 23.0;
            height += speed;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            speed += 2.0;
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrChange(horrorDuel_potShadowModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (horrorDuel_isPractice == 0) {
            horrorDuel_signal = 0;
            horrorDuel_PanelMoveStart(2);
            WAIT_UNTIL(horrorDuel_signal != 0);
        }
        MBMotionShiftSet(gPlayers[horrorDuel_challenger].player_obj, 0, 0, 5, 2);
        moves[0] = MBModelPathCreate(gPlayers[horrorDuel_challenger].player_obj, 15.0f, 1, &horrorDuel_challengerPos);
        MBMotionShiftSet(gPlayers[horrorDuel_opponent].player_obj, 0, 0, 5, 2);
        moves[1] = MBModelPathCreate(gPlayers[horrorDuel_opponent].player_obj, 15.0f, 1, &horrorDuel_opponentPos);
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
        MBMotionShiftSet(gPlayers[horrorDuel_challenger].player_obj, 1, 0, 5, 2);
        MBMotionShiftSet(gPlayers[horrorDuel_opponent].player_obj, 1, 0, 5, 2);
        HuVecCopyXYZ(&pos[0], gCameraList->pos.x, gPlayers[horrorDuel_challenger].player_obj->coords.y, gCameraList->pos.z);
        HuVecCopyXYZ(&pos[1], gCameraList->pos.x, gPlayers[horrorDuel_opponent].player_obj->coords.y, gCameraList->pos.z);
        MBModelTurnCreate(gPlayers[horrorDuel_challenger].player_obj, &pos[0], 10);
        MBModelTurnCreate(gPlayers[horrorDuel_opponent].player_obj, &pos[1], 10);
        HuPrcSleep(20);
        if (horrorDuel_isPractice == 0) {
            HuAudFXPlay(232);
            horrorDuel_message = 0x216;
            horrorDuel_messageX = 85;
            horrorDuel_messageY = 70;
            horrorDuel_messageType = MESSAGE_BET;
            omAddPrcObj(horrorDuel_MessageShow, 0x12, 0, 0);
            horrorDuel_signal = 0;
            WAIT_UNTIL(horrorDuel_signal != 0);
            MBCoinTakeCreate(horrorDuel_challenger, horrorDuel_bet);
            MBCoinTakeCreateSound(horrorDuel_opponent, horrorDuel_bet, 0);
            HuAudSeqFadeOut(30);
            HuPrcSleep(30);
        }
        PlayMusic(87);
        GMesCreate(GMES_MES_DRAW);
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    } else {
        HuAudSeqFadeOut(30);
        omAddPrcObj(horrorDuel_RumbleMain, 0x12, 0, 0);
        HuAudFXPlay(1000);
        /* both pots shake more and more */
        for (count = 1; count < 5; count++) {
            power = count;
            for (i = 0; i < 30; i++) {
                for (j = 0; j < 2; j++) {
                    HmfModelData[horrorDuel_potModels[j]].pos.x = horrorDuel_potPos[j].x + power * shake[i];
                }
                HuPrcVSleep();
                if (count == 4 && i == 0) {
                    horrorDuel_isRumbleDone = 1;
                }
            }
        }
        horrorDuel_endSound = HuAudFXPlay(0x4B5);
        center.x = horrorDuel_potPos[horrorDuel_winnerSide].x;
        center.y = 100.0f;
        center.z = horrorDuel_potPos[horrorDuel_winnerSide].z;
        MBModelDispOn(star);
        effect = MBTrailCreate(star, 3);
        star->coords.x = center.x;
        star->coords.y = center.y;
        star->coords.z = center.z;
        HuPrcVSleep();
        voice = HuAudFXPlay(0x34E);
        if (horrorDuel_winnerSide == 0) {
            HuAudFXPanSet(voice, 32);
        } else {
            HuAudFXPanSet(voice, 96);
        }
        for (i = 0; i < 15; i++) {
            if (i == 4) {
                omVibrate(mbKettouWinner, 20, 0, 20);
            }
            height = sindf(i * 90.0f / 15.0f) * 250.0f;
            star->coords.x = center.x;
            star->coords.y = height + center.y;
            star->coords.z = center.z;
            HuPrcVSleep();
        }
        center.y = height + center.y;
        for (i = 0; i < 60; i++) {
            height = sindf(i * 4.5f + 90.0f) * 50.0f - 50.0f;
            star->coords.x = center.x;
            star->coords.y = height + center.y;
            star->coords.z = center.z;
            HuPrcVSleep();
        }
        center.y = height + center.y;
        for (i = 0; i < 15; i++) {
            height = sindf(i * 90.0f / 15.0f + 270.0) * 500.0f + 500.0f;
            star->coords.x = center.x;
            star->coords.y = height + center.y;
            star->coords.z = center.z;
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        MBTrailStop(effect);
        MBTrailKillAll();
        if (horrorDuel_isPractice == 0) {
            horrorDuel_signal = 0;
            horrorDuel_PanelMoveStart(2);
            WAIT_UNTIL(horrorDuel_signal != 0);
        }
        HuPrcSleep(20);
        speed = 0.0f;
        count = 0;
        height = 0.0f;
        HuAudFXPlay(0x3D7);
        while (height < 500.0f) {
            for (i = 0; i < 2; i++) {
                HmfModelData[horrorDuel_potModels[i]].pos.y = height + 0.0f;
                Hu3DModelScaleSet(horrorDuel_potShadowModels[i], scale, 1.0f, scale);
            }
            scale -= 3.0 / 23.0;
            height += speed;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            speed += 2.0;
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrChange(horrorDuel_potShadowModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        MBMotionShiftSet(gPlayers[horrorDuel_challenger].player_obj, 0, 0, 5, 2);
        moves[0] = MBModelPathCreate(gPlayers[horrorDuel_challenger].player_obj, 15.0f, 1, &horrorDuel_challengerPos);
        MBMotionShiftSet(gPlayers[horrorDuel_opponent].player_obj, 0, 0, 5, 2);
        moves[1] = MBModelPathCreate(gPlayers[horrorDuel_opponent].player_obj, 15.0f, 1, &horrorDuel_opponentPos);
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
        MBMotionShiftSet(gPlayers[horrorDuel_challenger].player_obj, 1, 0, 5, 2);
        MBMotionShiftSet(gPlayers[horrorDuel_opponent].player_obj, 1, 0, 5, 2);
        HuVecCopyXYZ(&pos[0], gCameraList->pos.x, gPlayers[horrorDuel_challenger].player_obj->coords.y, gCameraList->pos.z);
        HuVecCopyXYZ(&pos[1], gCameraList->pos.x, gPlayers[horrorDuel_opponent].player_obj->coords.y, gCameraList->pos.z);
        MBModelTurnCreate(gPlayers[horrorDuel_challenger].player_obj, &pos[0], 10);
        MBModelTurnCreate(gPlayers[horrorDuel_opponent].player_obj, &pos[1], 10);
        HuPrcSleep(20);
        if (horrorDuel_isPractice == 0) {
            HuWinInit();
            omPauseDisableF = 1;
            HuAudFXPlay(232);
            horrorDuel_messagePlayer = mbKettouWinner;
            horrorDuel_message = 0x215;
            horrorDuel_messageX = 90;
            horrorDuel_messageY = 70;
            horrorDuel_messageType = MESSAGE_WINNER;
            omAddPrcObj(horrorDuel_MessageShow, 0x12, 0, 0);
            horrorDuel_signal = 0;
            WAIT_UNTIL(horrorDuel_signal != 0);
            MBCoinTakeCreate(mbKettouWinner, horrorDuel_bet * 2);
            if (horrorDuel_endSound != -1) {
                HuAudFXFadeOut(horrorDuel_endSound, 40);
            }
            HuPrcSleep(30);
        }
        MBMotionSet(gPlayers[mbKettouWinner].player_obj, 3, 0);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouWinner], 1);
        HuPrcSleep(delays[gPlayers[mbKettouWinner].character]);
        MBMotionSet(gPlayers[mbKettouLoser].player_obj, 4, 0);
        MBPlayerEyeMotionSet(&gPlayers[mbKettouLoser], 2);
        character = gPlayers[mbKettouWinner].character;
        GMesCreate(GMES_MES_WINNER, character);
        PlayMusic(81);
        voice = CharFXPlayPlayer(245, mbKettouWinner);
        if (mbKettouWinner == horrorDuel_challenger) {
            HuAudFXPanSet(voice, 44);
        } else {
            HuAudFXPanSet(voice, 84);
        }
        voice = CharFXPlayPlayer(252, mbKettouLoser);
        if (mbKettouLoser == horrorDuel_challenger) {
            HuAudFXPanSet(voice, 44);
        } else {
            HuAudFXPanSet(voice, 84);
        }
        WAIT_UNTIL(GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE));
    }
    HuPrcSleep(8);
    horrorDuel_ExitStart();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows a message with a number or a name.
void horrorDuel_MessageShow(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (horrorDuel_messageType == MESSAGE_BET) {
        sprintf(coins, "%d", horrorDuel_bet);
        HuWinInsertMesSizeSet((u32)coins, 0);
    }
    if (horrorDuel_messageType == MESSAGE_WINNER) {
        sprintf(coins, "%d", horrorDuel_bet);
        sprintf(player, "%c%c", 24, gPlayers[horrorDuel_messagePlayer].character);
        HuWinInsertMesSizeSet((u32)player, 0);
        HuWinInsertMesSizeSet((u32)coins, 1);
        HuWinInsertMesSizeSet((u32)player, 2);
    }
    if (horrorDuel_messageType == MESSAGE_PLAYER) {
        sprintf(coins, "%c%c", 24, gPlayers[horrorDuel_messagePlayer].character);
        HuWinInsertMesSizeSet((u32)coins, 0);
    }
    HuWinMesMaxSizeGet(1, size, horrorDuel_message);
    win = horrorDuel_WinCreate(horrorDuel_messageX, horrorDuel_messageY, size[0], size[1], 0, 0, 200);
    if (horrorDuel_messageFlags & 1) {
        MBWinSpinOpen(win);
    }
    if (horrorDuel_messageType == MESSAGE_BET || horrorDuel_messageType == MESSAGE_PLAYER) {
        HuWinInsertMesSet(win, (u32)coins, 0);
    }
    if (horrorDuel_messageType == MESSAGE_WINNER) {
        HuWinInsertMesSet(win, (u32)player, 0);
        HuWinInsertMesSet(win, (u32)coins, 1);
        HuWinInsertMesSet(win, (u32)player, 2);
    }
    HuWinMesClear(win);
    HuWinMesSet(win, horrorDuel_message, -1, -1);
    MBWinPairInputWait(win, horrorDuel_challenger, horrorDuel_opponent);
    if (horrorDuel_messageType == MESSAGE_RULES && (gPlayers[horrorDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[horrorDuel_opponent].flags & PLAYER_IS_CPU)) {
        horrorDuel_ComKeyStart(0, 0, CPU_KEY_START);
    }
    while (1) {
        switch (horrorDuel_messageType) {
            case MESSAGE_RULES:
                if ((gPlayers[horrorDuel_challenger].flags & PLAYER_IS_CPU) && (gPlayers[horrorDuel_opponent].flags & PLAYER_IS_CPU)) {
                    pressed = horrorDuel_ComKeyGet() & START_BUTTON;
                } else {
                    pressed = horrorDuel_PadGet() & START_BUTTON;
                }
                if (pressed != 0) {
                    HuAudFXPlay(2);
                    horrorDuel_signal = 1;
                    HuWinKill(win);
                    omDelPrcObj(NULL);
                }
                break;
            case MESSAGE_PLAIN:
            case MESSAGE_BET:
            case MESSAGE_WINNER:
            case MESSAGE_PLAYER:
                if (horrorDuel_messageFlags & 1) {
                    MBWinSpinClose(win);
                } else {
                    HuWinKill(win);
                }
                horrorDuel_signal = 1;
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Opens a message window.
s16 horrorDuel_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s32 speed) {
    s16 win;

    win = HuWinCreate(x, y, w, h, arg4, flags);
    HuWinAttrChange(win, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    HuWinMesSpeedSet(win, 0);
    HuWinStub(win);
    HuWinBGTPLvlSet(win, speed);
    if (horrorDuel_opponent != -1) {
        HuWinPadMaskSet(win, (1 << gPlayers[horrorDuel_challenger].port) | (1 << gPlayers[horrorDuel_opponent].port));
    } else {
        HuWinPadMaskSet(win, 1 << gPlayers[horrorDuel_challenger].port);
    }
    return win;
}

// Buttons of the players of the duel.
s32 horrorDuel_PadGet(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[horrorDuel_challenger].flags & PLAYER_IS_CPU)) {
        keys = ContBtnDown[gPlayers[horrorDuel_challenger].port];
    }
    if (horrorDuel_opponent != -1 && keys == 0) {
        if (!(gPlayers[horrorDuel_opponent].flags & PLAYER_IS_CPU)) {
            keys = ContBtnDown[gPlayers[horrorDuel_opponent].port];
        }
    }
    return keys;
}

// Moves the panels of the players to their places.
void horrorDuel_PanelMoveStart(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    horrorDuel_signal = 0;
    obj = omAddObj(0x12, 0, 0, -1, horrorDuel_PanelMoveMain);
    work = obj->data = HuMemAllocTag(sizeof(PanelWork), OM_OBJ_TAG);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (horrorDuel_isTakingPart[i] != 0) {
            status = &mbStatusData[i];
            if (i == horrorDuel_challenger) {
                slot = 3;
            } else if (i == horrorDuel_opponent) {
                slot = 2;
            } else {
                slot = others;
                horrorDuel_panelPlayers[slot] = i;
                others = slot + 1;
            }
            if (horrorDuel_panelMoves[index].pos[slot][0] != -1) {
                status->xPos = horrorDuel_panelMoves[index].pos[slot][0];
            }
            if (horrorDuel_panelMoves[index].pos[slot][1] != -1) {
                status->yPos = horrorDuel_panelMoves[index].pos[slot][1];
            }
            MBStatusPosSet(i, status->xPos, status->yPos);
            status->moveFrames = horrorDuel_panelMoves[index].time - 1;
            if (horrorDuel_panelMoves[index].pos[slot][2] != -1) {
                status->targetX = horrorDuel_panelMoves[index].pos[slot][2];
            }
            if (horrorDuel_panelMoves[index].pos[slot][3] != -1) {
                status->targetY = horrorDuel_panelMoves[index].pos[slot][3];
            }
            status->speedX = status->accelX = 2.0f * (status->targetX - status->xPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
            status->speedY = status->accelY = 2.0f * (status->targetY - status->yPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
        }
    }
    if (horrorDuel_lastPanelMove == 1) {
        status = &mbStatusData[horrorDuel_challenger];
        mbVsSprVel.x = mbStatusMoveAccel.x = status->accelX;
        mbVsSprVel.y = mbStatusMoveAccel.y = status->accelY;
        mbStatusMoveTime = horrorDuel_panelMoves[index].time - 1;
    }
}

// Waits until all panels are in place.
void horrorDuel_PanelMoveMain(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (horrorDuel_isTakingPart[i] != 0) {
            BoardStatus *status = &mbStatusData[i];

            if (status->moveFrames == 0) {
                status->xPos = status->targetX;
                status->yPos = status->targetY;
                count++;
            }
        }
    }
    if (count == horrorDuel_playerNum) {
        horrorDuel_signal = 1;
        omDelObj(obj);
    }
}

// Starts the end of the duel.
void horrorDuel_ExitStart(void) {
    omAddObj(0x10, 0, 0, -1, horrorDuel_FadeOut);
    GMesDelaySet(60);
}

// Fades out after the message.
void horrorDuel_FadeOut(omObjData *obj) {
    if (GMesBusyCheck() == 0) {
        InitFadeOut(0, 20);
        if (horrorDuel_isPractice != 0) {
            HuAudFXFadeOutAll(20);
        }
        obj->func = horrorDuel_FadeOutWait;
    }
}

// Leaves the duel when the fade is over.
void horrorDuel_FadeOutWait(omObjData *obj) {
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
void horrorDuel_ParachuteShrinkStart(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, horrorDuel_ParachuteShrinkMain);
    work = obj->data = HuMemAllocTag(sizeof(ShrinkWork), OM_OBJ_TAG);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

// Turns the parachute over and makes it smaller until it is gone.
void horrorDuel_ParachuteShrinkMain(omObjData *obj) {
    ShrinkWork *work = obj->data;

    horrorDuel_hostParachute->scale.x += work->scaleSpeed;
    horrorDuel_hostParachute->scale.y += work->scaleSpeed;
    horrorDuel_hostParachute->scale.z += work->scaleSpeed;
    horrorDuel_hostParachute->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        MBModelDispOff(horrorDuel_hostParachute);
        omDelObj(obj);
    }
}

// The player chooses the opponent.
void horrorDuel_OpponentChoose(void) {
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
    win = horrorDuel_WinCreate(70, 178, size[0], size[1], 0, 0, 200);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x212, -1, -1);
    cursor = 0;
    count = horrorDuel_playerNum - 1;
    if (horrorDuel_playerNum == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < horrorDuel_playerNum; i++) {
        rows[i] = *src++;
    }
    sprite = InitEspriteSlot(espFileLoad(66), 0, 1);
    espDispOn(sprite);
    if (gPlayers[horrorDuel_challenger].flags & PLAYER_IS_CPU) {
        horrorDuel_ComKeyStart(cursor, 0, CPU_KEY_OPPONENT);
    }
    while (1) {
        keys = horrorDuel_PadGet();
        if (gPlayers[horrorDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = horrorDuel_ComKeyGet();
        }
        if ((keys & A_BUTTON) && BoardSpaceGet(horrorDuel_panelPlayers[cursor], 1)) {
            HuAudFXPlay(2);
            horrorDuel_signal = 1;
            horrorDuel_opponent = horrorDuel_panelPlayers[cursor];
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
void horrorDuel_BetChoose(void) {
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

    turn = horrorDuel_turn;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(horrorDuel_challenger)->coins;
    otherCoins = BoardPlayerGet(horrorDuel_opponent)->coins;
    horrorDuel_maxBet = ownCoins;
    if (ownCoins > otherCoins) {
        horrorDuel_maxBet = otherCoins;
    }
    kind++;
    while (horrorDuel_maxBet < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    horrorDuel_bet = horrorDuel_minBet = minBets[kind];
    x = 47;
    y = 46;
    bet = horrorDuel_bet;
    sprintf(header, "", bet);
    HuWinInsertMesSizeSet((u32)header, 0);
    HuWinMesMaxSizeGet(1, size, 0x213);
    win = horrorDuel_WinCreate(24, 72, size[0], size[1], 0, 0, 200);
    HuWinInsertMesSet(win, (u32)header, 0);
    HuWinMesClear(win);
    HuWinMesSet(win, 0x213, -1, -1);
    HuPrcVSleep();
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS, WIN_ATTR_OVERWRITE | WIN_ATTR_ALT_DIGITS);
    BET_DRAW(win, bet);
    MBWinInputWait(win, horrorDuel_challenger);
    MBPlayerCoinAdd(horrorDuel_challenger, -horrorDuel_bet);
    MBPlayerCoinAdd(horrorDuel_opponent, -horrorDuel_bet);
    HuWinAttrChange(win, WIN_ATTR_OVERWRITE, WIN_ATTR_OVERWRITE);
    if (gPlayers[horrorDuel_challenger].flags & PLAYER_IS_CPU) {
        horrorDuel_ComKeyStart(horrorDuel_bet, horrorDuel_maxBet, CPU_KEY_BET);
    }
    while (1) {
        horrorDuel_bet = bet;
        keys = ContBtnDown[gPlayers[horrorDuel_challenger].port];
        if (gPlayers[horrorDuel_challenger].flags & PLAYER_IS_CPU) {
            keys = horrorDuel_ComKeyGet();
        }
        if (keys & A_BUTTON) {
            HuAudFXPlay(2);
            HuWinPauseF = 0;
            HuWinKill(win);
            horrorDuel_signal = 1;
            omDelPrcObj(NULL);
        } else if (keys & U_JPAD) {
            if (gPlayers[horrorDuel_challenger].coins > 0 && gPlayers[horrorDuel_opponent].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(horrorDuel_challenger, -1);
                MBPlayerCoinAdd(horrorDuel_opponent, -1);
            }
        } else if (keys & D_JPAD) {
            if (bet > horrorDuel_minBet) {
                bet--;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(horrorDuel_challenger, 1);
                MBPlayerCoinAdd(horrorDuel_opponent, 1);
            }
        } else if (keys & L_JPAD) {
            if (bet - 10 >= horrorDuel_minBet) {
                bet -= 10;
                HuAudFXPlay(892);
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(horrorDuel_challenger, 10);
                MBPlayerCoinAdd(horrorDuel_opponent, 10);
            }
        } else if (keys & R_JPAD) {
            if (gPlayers[horrorDuel_challenger].coins >= 10 && gPlayers[horrorDuel_opponent].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    HuAudFXPlay(891);
                }
                BET_DRAW(win, bet);
                MBPlayerCoinAdd(horrorDuel_challenger, -10);
                MBPlayerCoinAdd(horrorDuel_opponent, -10);
            }
        }
        HuPrcVSleep();
    }
}

// Starts to read the buttons. The answers of the computer players are chosen here, the wrong ones too.
void horrorDuel_ChoiceStart(void) {
    omObjData *obj;
    ChoiceWork *work;
    s32 playerNo;
    s32 count;
    s32 side;
    s32 slot;
    s32 i;

    obj = omAddObj(16, 0, 0, -1, horrorDuel_ChoiceMain);
    work = obj->data = HuMemAllocTag(sizeof(ChoiceWork), OM_OBJ_TAG);
    count = 0;
    horrorDuel_choiceObj = obj;
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            playerNo = horrorDuel_challenger;
        } else {
            playerNo = horrorDuel_opponent;
        }
        if (gPlayers[playerNo].flags & PLAYER_IS_CPU) {
            switch (gPlayers[playerNo].cpu_difficulty) {
                case 0:
                    count = rand8() % 5 + 3;
                    break;
                case 1:
                    count = rand8() % 5 + 6;
                    break;
                case 2:
                    count = rand8() % 5 + 10;
                    break;
                case 3:
                    count = (rand8() & 3) + 12;
                    break;
            }
            count = 16 - count;
            for (i = 0; i < 16; i++) {
                work->isWrong[side * 16 + i] = 0;
                work->choice[side * 16 + i] = horrorDuel_pictureOrder[i];
            }
            for (i = 0; i < count; i++) {
                while (TRUE) {
                    slot = rand8() & 0xF;
                    if (work->isWrong[side * 16 + slot] == 0) {
                        while (work->choice[side * 16 + slot] == horrorDuel_pictureOrder[slot]) {
                            work->choice[side * 16 + slot] = rand8() % 3;
                            work->isWrong[side * 16 + slot] = 1;
                        }
                        break;
                    }
                }
            }
            work->step[side] = -1;
            work->delay[0] = 4;
            for (i = 1; i < 16; i++) {
                work->delay[i] = horrorDuel_showTimes[i - 1] + 5;
            }
            work->timer[side] = 4;
        }
    }
}

// Reads the buttons of the players.
void horrorDuel_ChoiceMain(omObjData *obj) {
    ChoiceWork *work = obj->data;

    if (!(gPlayers[horrorDuel_challenger].flags & PLAYER_IS_CPU)) {
        if (HuPadBtnDown[gPlayers[horrorDuel_challenger].port] == A_BUTTON) {
            horrorDuel_MushroomThrow(0, 0, horrorDuel_challenger, horrorDuel_shownKind == 0);
        }
        if (HuPadBtnDown[gPlayers[horrorDuel_challenger].port] == B_BUTTON) {
            horrorDuel_MushroomThrow(1, 0, horrorDuel_challenger, horrorDuel_shownKind == 1);
        }
        if (HuPadBtnDown[gPlayers[horrorDuel_challenger].port] == Z_TRIG) {
            horrorDuel_MushroomThrow(2, 0, horrorDuel_challenger, horrorDuel_shownKind == 2);
        }
    } else if (work->timer[0] != 0) {
        work->timer[0]--;
        if (work->timer[0] == 0) {
            horrorDuel_MushroomThrow(work->choice[work->step[0]], 0, horrorDuel_challenger, work->choice[work->step[0]] == horrorDuel_shownKind);
        }
    }
    if (!(gPlayers[horrorDuel_opponent].flags & PLAYER_IS_CPU)) {
        if (HuPadBtnDown[gPlayers[horrorDuel_opponent].port] == A_BUTTON) {
            horrorDuel_MushroomThrow(0, 1, horrorDuel_opponent, horrorDuel_shownKind == 0);
        }
        if (HuPadBtnDown[gPlayers[horrorDuel_opponent].port] == B_BUTTON) {
            horrorDuel_MushroomThrow(1, 1, horrorDuel_opponent, horrorDuel_shownKind == 1);
        }
        if (HuPadBtnDown[gPlayers[horrorDuel_opponent].port] == Z_TRIG) {
            horrorDuel_MushroomThrow(2, 1, horrorDuel_opponent, horrorDuel_shownKind == 2);
        }
    } else if (work->timer[1] != 0) {
        work->timer[1]--;
        if (work->timer[1] == 0) {
            horrorDuel_MushroomThrow(work->choice[work->step[1] + 16], 1, horrorDuel_opponent, work->choice[work->step[1] + 16] == horrorDuel_shownKind);
        }
    }
}

// Computer: chooses the richest opponent.
s32 horrorDuel_RichestChoose(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < horrorDuel_playerNum - 1; i++) {
        if (MBPlayerRankGet(horrorDuel_panelPlayers[i]) == 0 && gPlayers[horrorDuel_panelPlayers[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < horrorDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(horrorDuel_panelPlayers[i]) == 1 && gPlayers[horrorDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < horrorDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(horrorDuel_panelPlayers[i]) == 2 && gPlayers[horrorDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < horrorDuel_playerNum - 1; i++) {
            if (MBPlayerRankGet(horrorDuel_panelPlayers[i]) == 3 && gPlayers[horrorDuel_panelPlayers[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

// Starts the button presses of the computer.
void horrorDuel_ComKeyStart(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, horrorDuel_ComKeyMain);
    work = obj->data = HuMemAllocTag(sizeof(CpuKeyWork), OM_OBJ_TAG);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    horrorDuel_comKey = 0;
    if (mode == CPU_KEY_OPPONENT) {
        if (gPlayers[horrorDuel_challenger].coins >= 20) {
            count = 0;
            for (i = 0; i < horrorDuel_playerNum - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < horrorDuel_playerNum - 1; i++) {
                if (MBPlayerRankGet(horrorDuel_panelPlayers[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < horrorDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(horrorDuel_panelPlayers[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < horrorDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(horrorDuel_panelPlayers[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < horrorDuel_playerNum - 1; i++) {
                    if (MBPlayerRankGet(horrorDuel_panelPlayers[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < horrorDuel_playerNum - 1; i++) {
                if (leaders[i] != 0 && gPlayers[horrorDuel_panelPlayers[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < horrorDuel_playerNum - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[horrorDuel_panelPlayers[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = horrorDuel_RichestChoose();
            }
        } else {
            work->target = horrorDuel_RichestChoose();
        }
    }
    if (mode == CPU_KEY_BET) {
        i = MBPlayerRankGet(horrorDuel_challenger) * 8;
        i += MBPlayerRankGet(horrorDuel_challenger) * 2;
        ownStars = gPlayers[horrorDuel_challenger].stars;
        count = ownStars;
        otherStars = gPlayers[horrorDuel_opponent].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * horrorDuel_maxBet / 100;
        if (work->target < horrorDuel_minBet) {
            work->target = horrorDuel_minBet;
        }
    }
}

// Presses the buttons for the computer. While it sets the bet it presses up for every difference below
// 10, also if the bet is too high, so that the last test (down) is never reached.
void horrorDuel_ComKeyMain(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    horrorDuel_comKey = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
        case CPU_KEY_START:
            if (work->timer >= 30) {
                horrorDuel_comKey = START_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_A:
            if (work->timer >= 30) {
                horrorDuel_comKey = A_BUTTON;
                omDelObj(obj);
            }
            break;
        case CPU_KEY_OPPONENT:
            if (work->cursor == work->target) {
                horrorDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor < work->target) {
                horrorDuel_comKey = D_JPAD;
                work->cursor++;
                work->timer = 0;
            } else if (work->cursor > work->target) {
                horrorDuel_comKey = U_JPAD;
                work->cursor--;
                work->timer = 0;
            }
            break;
        case CPU_KEY_BET:
            work->cursor = horrorDuel_bet;
            if (work->cursor == work->target) {
                horrorDuel_comKey = A_BUTTON;
                omDelObj(obj);
            } else if (work->cursor - work->target >= 10) {
                horrorDuel_comKey = L_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target <= -10) {
                horrorDuel_comKey = R_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target < 10) {
                horrorDuel_comKey = U_JPAD;
                work->timer = 0;
            } else if (work->cursor - work->target > -10) {
                horrorDuel_comKey = D_JPAD;
                work->timer = 0;
            }
            break;
    }
}

// Button that the computer presses now.
s32 horrorDuel_ComKeyGet(void) {
    return horrorDuel_comKey;
}

// Sets a random order of the 16 pictures, with limits for the same picture several times in a row.
void horrorDuel_PictureOrderSet(void) {
    s32 run;
    s32 value;
    s32 i;
    s32 ok;

    run = 0;
    for (i = 0; i < 16; i++) {
        do {
            value = rand8() % 3;
            ok = TRUE;
            if (i > 0 && value == horrorDuel_pictureOrder[i - 1]) {
                run++;
                if (run == 3) {
                    run = 2;
                    ok = FALSE;
                }
                if (i >= 4 && horrorDuel_pictureOrder[i - 3] == horrorDuel_pictureOrder[i - 2]) {
                    run--;
                    ok = FALSE;
                }
            } else {
                run = 1;
            }
        } while (!ok);
        horrorDuel_pictureOrder[i] = value;
    }
}

// Shows the 16 pictures one after the other.
void horrorDuel_PictureShow(void) {
    s32 i;
    s32 value;

    for (i = 0; i < 16; i++) {
        horrorDuel_PictureReset();
        value = horrorDuel_pictureOrder[i];
        horrorDuel_shownKind = value;
        espPosSet(horrorDuel_pictureSprites[value], 160, 80);
        espDispOn(horrorDuel_pictureSprites[value]);
        HuPrcSleep(horrorDuel_showTimes[i]);
        espDispOff(horrorDuel_pictureSprites[value]);
        HuPrcSleep(5);
    }
    horrorDuel_signal = 1;
    omDelPrcObj(NULL);
}

// A player throws a mushroom towards the pot.
void horrorDuel_MushroomThrow(s32 kind, s32 index, s32 playerNo, s32 isRight) {
    Vec2f screen;
    Vec pos;
    f32 offsetX[12] = { 40.0f, 40.0f, 25.0f, 45.0f, 50.0f, 40.0f, 80.0f, 80.0f, 5.0f, 95.0f, 100.0f, 110.0f };
    f32 offsetY[12] = { 110.0f, 120.0f, 110.0f, 110.0f, 110.0f, 95.0f, 110.0f, 120.0f, 110.0f, 110.0f, 110.0f, 95.0f };
    f32 offsetZ[6] = { -100.0f, -65.0f, -65.0f, -88.0f, -110.0f, -115.0f };
    omObjData *obj;
    MushroomWork *work;

    if (horrorDuel_isMushroomFalling[index] == 0) {
        obj = omAddObj(16, 0, 0, -1, horrorDuel_MushroomMain);
        obj->data = HuMemAllocTag(sizeof(MushroomWork), OM_OBJ_TAG);
        horrorDuel_mushroomObjs[index] = obj;
        work = obj->data;
        work->time = 0;
        work->kind = kind;
        work->index = index;
        work->y = 250.0f;
        work->speed = 30.0f;
        work->playerNo = playerNo;
        horrorDuel_isMushroomFalling[index] = 1;
        MBMotionSet(gPlayers[playerNo].player_obj, 2, 0);
        Hu3DMotionSpeedSet(*gPlayers[playerNo].player_obj->omObj1->model, 6.0f);
        HuAudFXPlay(0x3EA);
        work->flags = 0;
        work->scale = 1.0f;
        work->unk_28 = 255.0f;
        work->isRight = isRight;
        horrorDuel_handPos[index].x = gPlayers[playerNo].player_obj->coords.x + offsetX[index * 6 + gPlayers[playerNo].character];
        horrorDuel_handPos[index].y = gPlayers[playerNo].player_obj->coords.y + offsetY[index * 6 + gPlayers[playerNo].character];
        horrorDuel_handPos[index].z = gPlayers[playerNo].player_obj->coords.z + offsetZ[gPlayers[playerNo].character];
        pos.x = horrorDuel_handPos[index].x;
        pos.y = horrorDuel_handPos[index].y;
        pos.z = horrorDuel_handPos[index].z;
        Hu3DCam3DToScreen(0, &pos, &screen);
        work->screenX = screen.x;
        work->screenY = screen.y;
    }
}

// Lets the mushroom fall into the pot and counts the right ones.
void horrorDuel_MushroomMain(omObjData *obj) {
    MushroomWork *work = obj->data;
    u32 step;

    work->time++;
    if (work->time == 6) {
        espPosSet(horrorDuel_handFlashSprites[work->index], work->screenX - 10, work->screenY - 10);
        espDispOn(horrorDuel_handFlashSprites[work->index]);
        espAnimFrameSet(horrorDuel_handFlashSprites[work->index], 0, 0);
        horrorDuel_FlashStart(work->index, work->y);
    }
    if (work->time == 12) {
        espDispOff(horrorDuel_handFlashSprites[work->index]);
    }
    if (work->time == 10) {
        Hu3DModelAttrChange(horrorDuel_mushroomModels[work->kind * 2 + work->index], HU3D_ATTR_DISPOFF, 0);
        HmfModelData[horrorDuel_mushroomModels[work->kind * 2 + work->index]].pos.y = work->y;
        work->scale = 1.0f;
        Hu3DModelScaleSet(horrorDuel_mushroomModels[work->kind * 2 + work->index], 0.0f, 0.0f, 0.0f);
        MBMotionShiftSet(gPlayers[work->playerNo].player_obj, 1, 0, 5, 2);
        Hu3DMotionSpeedSet(*gPlayers[work->playerNo].player_obj->omObj1->model, 1.0f);
        HuAudFXPlayPlayer(0x3D5, work->playerNo);
        if (work->kind == horrorDuel_shownKind) {
            horrorDuel_scores[work->index]++;
            work->isRight = TRUE;
        } else {
            work->isRight = FALSE;
        }
    }
    step = work->time - 11;
    if (step < 7) {
        work->scale = sindf((s32)step * 270.0f / 6.0f + -90.0f) + 1.0f;
        Hu3DModelScaleSet(horrorDuel_mushroomModels[work->kind * 2 + work->index], work->scale, work->scale, work->scale);
        HmfModelData[horrorDuel_mushroomModels[work->kind * 2 + work->index]].pos.y = work->y;
    }
    if (work->time >= 18 && !(work->flags & 1)) {
        HmfModelData[horrorDuel_mushroomModels[work->kind * 2 + work->index]].pos.y = work->y;
        work->y -= work->speed;
        work->speed += 2.0f;
        if (work->y <= 100.0f) {
            work->flags |= 1;
            horrorDuel_isMushroomFalling[work->index] = 0;
            Hu3DModelAttrChange(horrorDuel_mushroomModels[work->kind * 2 + work->index], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    if (work->time == 23) {
        horrorDuel_mushroomObjs[work->index] = NULL;
        omDelObj(obj);
    }
}

// Ends a throw that is still running and lets the computer players wait for the next picture.
void horrorDuel_PictureReset(void) {
    s32 players[2] = { horrorDuel_challenger, horrorDuel_opponent };
    ChoiceWork *work;
    s32 i;
    s32 j;

    work = horrorDuel_choiceObj->data;
    for (i = 0; i < 2; i++) {
        if (horrorDuel_mushroomObjs[i] != NULL) {
            horrorDuel_isMushroomFalling[i] = 0;
            MBMotionShiftSet(gPlayers[players[i]].player_obj, 1, 0, 5, 2);
            Hu3DMotionSpeedSet(*gPlayers[players[i]].player_obj->omObj1->model, 1.0f);
            omDelObj(horrorDuel_mushroomObjs[i]);
            horrorDuel_mushroomObjs[i] = NULL;
            if (horrorDuel_flashObjs[i] != NULL) {
                horrorDuel_isFlashStopped[i] = 1;
                espDispOff(horrorDuel_potFlashSprites[i]);
            }
            espDispOff(horrorDuel_handFlashSprites[i]);
            for (j = 0; j < 3; j++) {
                Hu3DModelAttrChange(horrorDuel_mushroomModels[j * 2 + i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(horrorDuel_mushroomModels[j * 2 + i], 1.0f, 1.0f, 1.0f);
                HmfModelData[horrorDuel_mushroomModels[j * 2 + i]].pos.y = 0.0f;
            }
        }
        work->step[i]++;
        work->timer[i] = 4;
    }
}

// Starts the flash above the pot.
void horrorDuel_FlashStart(s32 index, f32 y) {
    Vec pos;
    Vec2f screen;
    s32 offsetX[5] = { 0, 0, -16, 0, 0 };
    s32 offsetY[5] = { 0, 16, 0, -16, 0 };
    omObjData *obj;
    FlashWork *work;
    s32 x;
    s32 screenY;

    if (horrorDuel_flashObjs[index] != NULL) {
        omDelObj(horrorDuel_flashObjs[index]);
    }
    obj = omAddObj(16, 0, 0, -1, horrorDuel_FlashMain);
    obj->data = HuMemAllocTag(0x48, OM_OBJ_TAG);
    horrorDuel_flashObjs[index] = obj;
    work = obj->data;
    pos.x = horrorDuel_potPos[index].x;
    pos.y = y;
    pos.z = horrorDuel_potPos[index].z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    x = (s32)screen.x + offsetX[0];
    screenY = (s32)screen.y + offsetY[0];
    espPosSet(horrorDuel_potFlashSprites[index], x, screenY);
    work->time = 0;
    work->index = index;
}

// Runs the flash above the pot.
void horrorDuel_FlashMain(omObjData *obj) {
    FlashWork *work = obj->data;

    if (work->time == 0) {
        espDispOn(horrorDuel_potFlashSprites[work->index]);
        espAnimFrameSet(horrorDuel_potFlashSprites[work->index], 0, 0);
        espAnimTypeSet(horrorDuel_potFlashSprites[work->index], 1);
    }
    if (work->time == 11) {
        espDispOff(horrorDuel_potFlashSprites[work->index]);
    }
    if (work->time == 12 || horrorDuel_isFlashStopped[work->index] == 1) {
        horrorDuel_flashObjs[work->index] = NULL;
        horrorDuel_isFlashStopped[work->index] = 0;
        omDelObj(obj);
    }
    work->time++;
}

// Adds an object that does nothing.
void horrorDuel_EmptyObjCreate(void) {
    omAddObj(0x10, 0, 0, -1, horrorDuel_EmptyObjMain);
}

// Does nothing.
void horrorDuel_EmptyObjMain(omObjData *obj) {
}

// Lets the controllers rumble while the pots shake.
void horrorDuel_RumbleMain(void) {
    while (horrorDuel_isRumbleDone == 0) {
        omVibrate(horrorDuel_challenger, 10, 0, 10);
        omVibrate(horrorDuel_opponent, 10, 0, 10);
        HuPrcSleep(20);
    }
    omDelPrcObj(NULL);
}
