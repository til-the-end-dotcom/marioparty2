/*
 * Bowl Over, a minigame for one player against three. This file: rules, the bowler, the ball and the
 * camera.
 *
 * The single player rolls a shell down a lane and tries to knock over the three others, who stand
 * there as pins. There are two throws. The bowler wins ten coins when all three are down, otherwise
 * the pins win ten each. Three more pins carry a coin for the bowler.
 *
 * Main runs the steps STEP_... The screen shows two pictures, the bowler and the pins, until the ball
 * is near the pins. 141720.c has the pins, 141320.c the lane, 140760.c the helpers.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "types.h"
#include "game/mgitem.h"
#include "game/careffect.h"
#include "overlays/ovl_0E.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/mgplayer_defs.h"

/* result of the game */
enum {
    RESULT_NO_HIT = 0, /* no player was hit, the three pins win */
    RESULT_BOWLER_WINS = 1,
    RESULT_PINS_WIN = 2
};

/* bowlOver_bowlerStep */
enum {
    BOWLER_AIM = 0,
    BOWLER_THROW = 1
};

/* models of the bowler. The second one with its own shadow is for the result. */
enum {
    BOWLER_MODEL = 0,
    BOWLER_MODEL_SHADOW = 1,
    BOWLER_MODEL_RESULT = 2,
    BOWLER_MODEL_RESULT_SHADOW = 3
};

/* motions of the bowler */
enum {
    BOWLER_MOTION_LOSE = 0,
    BOWLER_MOTION_WIN = 1,
    BOWLER_MOTION_WALK = 2,
    BOWLER_MOTION_THROW = 3,
    BOWLER_MOTION_IDLE = 4
};

/* steps of the game */
enum {
    STEP_START = 0,
    STEP_SECOND_BALL = 1, /* the screen fades in for the second throw */
    STEP_INTRO = 2,
    STEP_PLAY = 3,
    STEP_FINISH_MESSAGE = 4,
    STEP_NEXT_BALL = 5, /* the screen fades out before the second throw */
    STEP_RESULT_CAMERA = 6,
    STEP_COINS = 7,
    STEP_RESULT = 8,
    STEP_RESULT_WAIT = 9,
    STEP_EXIT = 10,
    STEP_RESET = 11,
    STEP_COASTER_WAIT = 12,
    STEP_COASTER_EXIT = 13
};

extern s16 bowlOver_isBallGone; // the ball has left the lane
extern s32 D_80109964_143CF4_BowlOver; // set to 0, never read
extern u16 bowlOver_isLaneViewOnly; // the ball is near the pins, one camera fills the screen
extern u16 bowlOver_isSplitOff; // the divided screen has been switched off
extern u16 bowlOver_isGutter; // the ball has fallen into the gutter
extern s16 D_8010996E_143CFE_BowlOver; // set to 0, never read
extern s8 bowlOver_ballCount; // number of the throw, 1 or 2
extern s8 bowlOver_isBowlerReset; // the bowler is set to the start values
extern s8 bowlOver_isComReset; // the computer player is set to the start values
extern s8 bowlOver_isBallReset; // the ball is set to the start values
extern s8 D_80109974_143D04_BowlOver; // set to 0, never read
extern s8 bowlOver_downNum; // number of players who were knocked over
extern s8 bowlOver_isTimerShown; // cleared when the time appears, never read
extern s8 bowlOver_isBowlerShown; // the bowler is shown at the end, never read
extern s8 bowlOver_isFadeStarted; // the last fade out has begun
extern s8 bowlOver_result; // result of the game (RESULT_...)
extern s8 bowlOver_step; // step of the game (STEP_...)
extern s32 bowlOver_endTime; // frames of the scene at the end
extern s32 bowlOver_endTimer; // frames in the scene at the end
extern u32 bowlOver_introTimer; // frames of the camera flight at the start
extern s32 bowlOver_aimTime; // frames left to throw the ball
extern s32 bowlOver_bowlerStep; // what the bowler does (BOWLER_...)
extern s16 bowlOver_throwTimer; // frames since the throw began
extern s16 bowlOver_isBallHeld; // the ball is in the bowler's hand
extern s16 bowlOver_isBowlerMoving; // the bowler steps to the side
extern u8 bowlOver_isStandMotion; // the standing motion is set
extern u8 bowlOver_isWalkMotion; // the walking motion is set
extern u8 bowlOver_isRunUp; // the bowler runs up before the throw
extern u16 bowlOver_isComLevelSet; // the strength of the computer player is set
extern u16 bowlOver_comLastButtons; // buttons of the computer player in the last frame
extern s32 bowlOver_comTimer; // frames since the start of the throw
extern f32 bowlOver_comStickX; // x of the stick of the computer player, -1 not touched
extern u8 bowlOver_rollFade; // added to the volume of the ball at the end, 0 and less
extern f32 bowlOver_ballFallSpeed; // speed at which the ball falls onto the lane
extern f32 bowlOver_spinInput; // spin given with the stick
extern f32 bowlOver_ballSpeedX; // speed of the ball to the side
extern f32 bowlOver_ballSpeedZ; // speed of the ball along the lane
extern f32 bowlOver_ballSpin; // spin of the ball
extern s8 bowlOver_isSoundStopped; // the sounds of the ball have been stopped
extern s8 bowlOver_isBallLanded; // the ball has reached the lane
extern Vec bowlOver_viewportScales[2]; // size of the picture of each camera
extern Vec bowlOver_viewportPos[2]; // center of the picture of each camera
extern RectF bowlOver_scissorRects[]; // part of the screen of each camera
extern s16 bowlOver_pinHitCount; // pins that hit another pin, limits the sounds
extern Vec bowlOver_screenPos; // place of the background
extern Vec bowlOver_screenRot; // rotation of the background
extern s16 bowlOver_coasterTimer; // frames until the end in the Minigame Coaster
extern s16 bowlOver_walkDir; // 0 the bowler steps left, 1 right
extern f32 bowlOver_comPower; // how much harder a better computer player steers the ball
extern s16 bowlOver_ballSounds[2]; // sounds of the rolling and the spinning ball
extern s16 bowlOver_lineSprites[40]; // sprites of the line between the two pictures
extern Vec bowlOver_bowlerStartPos; // place where the bowler starts
extern omObjData *bowlOver_ballObj; // object of the ball
extern s16 bowlOver_bowlerView; // cameras that show the bowler, one bit each
extern s8 bowlOver_playerNos[4]; // numbers of the players, first the bowler

void bowlOver_Main(omObjData *obj);
void bowlOver_BowlerInit(omObjData *obj);
void bowlOver_BowlerCreate(omObjData *obj, u32 dir, s32 file, s32 resultFile, u16 player, f32 x, f32 y, f32 z);
void bowlOver_BallInit(omObjData *obj);
void bowlOver_CameraInit(void);
void bowlOver_CameraUpdate(omObjData *obj);
void bowlOver_ScreenDraw(HuScrollBg *bg);
void bowlOver_CameraSet(s16 camera, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void bowlOver_BallRelease(omObjData *obj, f32 x, f32 y, f32 z);
s16 bowlOver_BallWallCheck(omObjData *obj, f32 *velX, f32 *velZ);
void bowlOver_LaneInit(omObjData *obj);
void bowlOver_PitInit(omObjData *obj);
void bowlOver_PinStateInit(void);
void bowlOver_PinStateReset(void);
void bowlOver_PlayerPinReset(omObjData *obj);
void bowlOver_CoinPinReset(omObjData *obj);
void bowlOver_PinShuffle(void);
void bowlOver_PlayerPin1Init(omObjData *obj);
void bowlOver_PlayerPin2Init(omObjData *obj);
void bowlOver_PlayerPin3Init(omObjData *obj);
void bowlOver_CoinPin1Init(omObjData *obj);
void bowlOver_CoinPin2Init(omObjData *obj);
void bowlOver_CoinPin3Init(omObjData *obj);
void bowlOver_ExitCheck(omObjData *obj);
s32 bowlOver_BallHold(omObjData *obj, omObjData *other);

// Starts the minigame and adds its objects.
void bowlOver_OvlEntry(void) {
    s16 i;
    s16 no;
    s16 sprite;
    s16 anim;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            bowlOver_playerNos[0] = 1;
            break;
        case 2:
            bowlOver_playerNos[0] = 2;
            break;
        case 3:
            bowlOver_playerNos[0] = 3;
            break;
        case 0:
        default:
            bowlOver_playerNos[0] = 0;
            break;
    }
    for (i = 1, no = 0; i < 4; i++) {
        if (bowlOver_playerNos[0] == no) {
            no++;
        }
        bowlOver_playerNos[i] = no;
        no++;
    }
    Hu3DAnimInit(5);
    Hu3DGridHitListInit(&MgHitList, 8);
    HmfSprInit(0x20);
    omInitObjMan(20, 0);
    omSysObjInit();
    bowlOver_CameraInit();
    ScissorSet(0, 0.0f, 0.0f, 0.0f, 0.0f);
    ScissorSet(1, 0.0f, 0.0f, 319.0f, 239.0f);
    HmfLightColorSet(1, 0xFF, 0xA4, 0x1B);
    HmfLightDirSet(1, 42.0f, 90.0f, 51.0f);
    Hu3DMatColScale = 0.8f;
    Hu3DAmbColScale = 0.8f;
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "START" in full width letters (Shift-JIS)
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    bowlOver_lane = mgVariantNo;
    bowlOver_ballObj = omAddObj(15, 10, 0, -1, bowlOver_BallInit);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(10, 8, 0, -1, bowlOver_LaneInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(10, 4, 0, -1, bowlOver_PitInit);
    bowlOver_PinStateInit();
    bowlOver_PinShuffle();
    bowlOver_pinObjs[0] = omAddObj(20, 30, 8, -1, bowlOver_PlayerPin1Init);
    bowlOver_pinObjs[1] = omAddObj(20, 30, 8, -1, bowlOver_PlayerPin2Init);
    bowlOver_pinObjs[2] = omAddObj(20, 30, 8, -1, bowlOver_PlayerPin3Init);
    bowlOver_pinObjs[3] = omAddObj(25, 20, 8, -1, bowlOver_CoinPin1Init);
    bowlOver_pinObjs[4] = omAddObj(25, 20, 8, -1, bowlOver_CoinPin2Init);
    bowlOver_pinObjs[5] = omAddObj(25, 20, 8, -1, bowlOver_CoinPin3Init);
    omAddObj(0, 0, 0, -1, bowlOver_Main);
    omAddObj(0, 0, 0, -1, bowlOver_ExitCheck);
    bowlOver_screenRot.x = 0.0f;
    bowlOver_screenRot.y = 400.0f;
    bowlOver_screenRot.z = 0.0f;
    bowlOver_screenPos.x = 0.0f;
    bowlOver_screenPos.y = 885.0f;
    bowlOver_screenPos.z = 1580.0f;
    sprite = InitEspriteSlot(espFileLoad(0x1E0019), 0, 1);
    espDispOff(sprite);
    HuScrollBgCreate(100, espData[sprite].sprGrp, bowlOver_ScreenDraw, 45.0f, &bowlOver_screenPos, &bowlOver_screenRot);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(10, 4, 5, -1, bowlOver_BowlerInit);
    InitFadeIn(0, 16);
    bowlOver_bowlerView = 2;
    anim = espFileLoad(0x1E001B);
    for (i = 0; i < 40; i++) {
        bowlOver_lineSprites[i] = InitEspriteSlot(anim, 0, 1);
        espScaleSet(bowlOver_lineSprites[i], 1.0f, 1.0f);
        espPriSet(bowlOver_lineSprites[i], 7);
        espPosSet(bowlOver_lineSprites[i], i * 8, 0);
        espDispOn(bowlOver_lineSprites[i]);
    }
}

// The rules: start, throw, points and end.
void bowlOver_Main(omObjData *obj) {
    s16 top;
    s16 i;
    f32 offset;
    u16 moving;

    MgPlayStatUpdate();
    switch (bowlOver_step) {
        case STEP_START:
            MgPlayStatInitSet();
            bowlOver_ballCount++;
            PlayMusic(0x1B);
            bowlOver_step += 2;
            break;
        case STEP_SECOND_BALL:
            if (WipeStatGet() == 0) {
                ScissorSet(0, 0.0f, 0.0f, 319.0f, 119.0f);
                ScissorSet(1, 0.0f, 121.0f, 319.0f, 239.0f);
                if (GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE)) {
                    GMesCreate(GMES_MES_TIMER, 30, 160, 24);
                    GMesTimerValueSet(30);
                    MgPlayStatGameSet();
                    bowlOver_isTimerShown = 0;
                    bowlOver_isBowlerShown = 0;
                }
                bowlOver_ballCount++;
                bowlOver_step += 2;
            }
            break;
        case STEP_INTRO:
            if (bowlOver_introTimer < 30) {
                bowlOver_CameraSet(1, 1900.0f, 360.5f, 0.0f, 0.0f, 0.0f, 1240.0 - (f32)bowlOver_introTimer * 29.666666666666668, (f32)bowlOver_introTimer * 150.0 + -5360.0);
            }
            if (bowlOver_introTimer == 30) {
                bowlOver_CameraSet(1, 1900.0f, 360.5f, 0.0f, 0.0f, 0.0f, 350.0f, -860.0f);
            }
            if (bowlOver_introTimer == 43) {
                GMesCreate(GMES_MES_START_A);
            }
            if (bowlOver_introTimer >= 30 && bowlOver_introTimer < 90) {
                top = 2.0 * (bowlOver_introTimer - 30);
                ScissorSet(0, 0.0f, 0.0f, 319.0f, top);
                ScissorSet(1, 0.0f, top + 1, 319.0f, 239.0f);
                for (i = 0; i < 40; i++) {
                    espPosSet(bowlOver_lineSprites[i], i * 8, top + 1);
                }
                offset = top + 1;
                if (offset < 32.0f) {
                    offset = 0.0f;
                } else {
                    offset -= 32.0f;
                }
                for (i = 0; i < 2; i++) {
                    espPosSet(bowlOver_ballIcons[i], 270 - (1 - i) * 24, offset + 16.0f + 32.0f);
                }
            }
            if (bowlOver_introTimer >= 90) {
                ScissorSet(0, 0.0f, 0.0f, 319.0f, 119.0f);
                ScissorSet(1, 0.0f, 121.0f, 319.0f, 239.0f);
                for (i = 0; i < 40; i++) {
                    espPosSet(bowlOver_lineSprites[i], i * 8, 119);
                }
                for (i = 0; i < 2; i++) {
                    espPosSet(bowlOver_ballIcons[i], 270 - (1 - i) * 24, 135);
                }
                if (GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE)) {
                    GMesCreate(GMES_MES_TIMER, 30, 160, 24);
                    GMesTimerValueSet(30);
                    MgPlayStatGameSet();
                    bowlOver_step++;
                    bowlOver_isTimerShown = 0;
                    bowlOver_isBowlerShown = 0;
                }
            }
            bowlOver_introTimer++;
            break;
        case STEP_PLAY:
            if (bowlOver_isLaneViewOnly == 1 && bowlOver_isSplitOff == 0) {
                ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
                ScissorSet(1, 0.0f, 0.0f, 0.0f, 0.0f);
                for (i = 0; i < 40; i++) {
                    espDispOff(bowlOver_lineSprites[i]);
                }
                for (i = 0; i < 2; i++) {
                    espDispOff(bowlOver_ballIcons[i]);
                }
                bowlOver_isSplitOff = 1;
            }
            if (bowlOver_isBallGone == 1) {
                moving = 0;
                for (i = 0; i < 6; i++) {
                    if (bowlOver_pins[i].isDown == 1 && bowlOver_pins[i].isGone == 0) {
                        moving++;
                        break;
                    }
                    if (bowlOver_pinMotions[i].isWobbling != 0) {
                        moving++;
                        break;
                    }
                    if (bowlOver_pinMotions[i].isJumping != 0) {
                        moving++;
                        break;
                    }
                }
                if (moving == 0) {
                    bowlOver_downNum = 0;
                    for (i = 0; i < 3; i++) {
                        if (bowlOver_pins[i].isDown == 1) {
                            bowlOver_downNum++;
                        }
                    }
                    if (bowlOver_ballCount >= 2 || bowlOver_downNum >= 3) {
                        GMesCreate(GMES_MES_FINISH_A);
                        HuAudSeqFadeOut(45);
                        bowlOver_step++;
                    } else {
                        bowlOver_step = STEP_NEXT_BALL;
                    }
                }
            }
            break;
        case STEP_FINISH_MESSAGE:
            if (GMesStatGet() == 0) {
                HuAudFXStopAll();
                MgPlayStatFinishSet();
                bowlOver_step = STEP_RESULT_CAMERA;
            }
            break;
        case STEP_NEXT_BALL:
            InitFadeOut(0, 20);
            MgPlayStatFinishSet();
            bowlOver_step = STEP_RESET;
            break;
        case STEP_RESULT_CAMERA:
            bowlOver_CameraSet(0, 1900.0f, 350.5f, 0.0f, 0.0f, MgPlayerObjs[0]->trans.x, 20.0f, -830.0f);
            bowlOver_bowlerView = 0;
            Hu3DModelCameraSet(MgPlayerObjs[0]->model[BOWLER_MODEL], 0);
            Hu3DModelCameraSet(MgPlayerObjs[0]->model[BOWLER_MODEL_SHADOW], bowlOver_bowlerView);
            ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
            ScissorSet(1, 0.0f, 0.0f, 0.0f, 0.0f);
            for (i = 0; i < 40; i++) {
                espDispOff(bowlOver_lineSprites[i]);
            }
            for (i = 0; i < 2; i++) {
                espDispOff(bowlOver_ballIcons[i]);
            }
            Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
            MgPlayerObjs[0]->rot.y = 0.0f;
            bowlOver_isBowlerShown = 1;
            Hu3DModelCameraSet(MgPlayerObjs[0]->model[BOWLER_MODEL], 0);
            Hu3DModelCameraSet(MgPlayerObjs[0]->model[BOWLER_MODEL_RESULT], 1);
            Hu3DModelCameraSet(MgPlayerObjs[0]->model[BOWLER_MODEL_RESULT_SHADOW], 1);
            Hu3DModelPosSet(MgPlayerObjs[0]->model[BOWLER_MODEL_RESULT], MgPlayerObjs[0]->trans.x, MgPlayerObjs[0]->trans.y, MgPlayerObjs[0]->trans.z);
            Hu3DModelPosSet(MgPlayerObjs[0]->model[BOWLER_MODEL_RESULT_SHADOW], MgPlayerObjs[0]->trans.x, MgPlayerObjs[0]->trans.y, MgPlayerObjs[0]->trans.z);
            Hu3DMotionCopy(MgPlayerObjs[0]->model[BOWLER_MODEL_RESULT], MgPlayerObjs[0]->motion[BOWLER_MOTION_IDLE]);
            bowlOver_step++;
            break;
        case STEP_COINS:
            if (bowlOver_isGutter == 1 || bowlOver_downNum == 0) {
                bowlOver_result = RESULT_NO_HIT;
                for (i = 0; i < 3; i++) {
                    gPlayers[bowlOver_playerNos[i + 1]].coins_mg_bonus += 10;
                }
            } else if (bowlOver_downNum >= 3) {
                bowlOver_result = RESULT_BOWLER_WINS;
                gPlayers[bowlOver_playerNos[0]].coins_mg_bonus += 10;
            } else {
                bowlOver_result = RESULT_PINS_WIN;
                for (i = 0; i < 3; i++) {
                    gPlayers[bowlOver_playerNos[i + 1]].coins_mg_bonus += 10;
                }
            }
            for (i = 0; i < 3; i++) {
                if (bowlOver_pins[i + 3].isDown == 1) {
                    gPlayers[bowlOver_playerNos[0]].coins_mg += 1;
                }
            }
            if (_CheckFlag(FLAG_COASTER) != 0) {
                bowlOver_step = STEP_COASTER_WAIT;
                bowlOver_coasterTimer = 60;
            } else {
                bowlOver_step++;
            }
            break;
        case STEP_RESULT:
            if (GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE)) {
                switch (bowlOver_result) {
                    case RESULT_BOWLER_WINS:
                        Hu3DMotionCopy(MgPlayerObjs[0]->model[BOWLER_MODEL_RESULT], MgPlayerObjs[0]->motion[BOWLER_MOTION_WIN]);
                        CharVoicePlay(CharFileNoTbl[gPlayers[bowlOver_playerNos[0]].character].motionDir | 0x4E);
                        bowlOver_endTime = 120;
                        GMesCreate(GMES_MES_WINNER, gPlayers[bowlOver_playerNos[0]].character);
                        PlayMusic(0x51);
                        break;
                    case RESULT_NO_HIT:
                    case RESULT_PINS_WIN:
                        Hu3DMotionCopy(MgPlayerObjs[0]->model[BOWLER_MODEL_RESULT], MgPlayerObjs[0]->motion[BOWLER_MOTION_LOSE]);
                        CharVoicePlay(CharFileNoTbl[gPlayers[bowlOver_playerNos[0]].character].motionDir | 0x55);
                        bowlOver_endTime = 168;
                        GMesCreate(GMES_MES_WINNERS_3, gPlayers[bowlOver_playerNos[1]].character, gPlayers[bowlOver_playerNos[2]].character, gPlayers[bowlOver_playerNos[3]].character);
                        PlayMusic(0x52);
                        break;
                }
                bowlOver_endTimer = 0;
                bowlOver_step++;
            }
            break;
        case STEP_RESULT_WAIT:
            if (bowlOver_endTimer++ > bowlOver_endTime) {
                MgPlayStatExitSet();
                bowlOver_step++;
            }
            break;
        case STEP_EXIT:
            if (bowlOver_isFadeStarted == 0) {
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(40);
                bowlOver_isFadeStarted = 1;
            } else if (WipeStatGet() == 0) {
                GMesGlyphKill();
                omOvlReturnEx(1);
            }
            break;
        case STEP_RESET:
            if (WipeStatGet() == 0) {
                D_80109964_143CF4_BowlOver = 0;
                bowlOver_bowlerView = 2;
                bowlOver_isLaneViewOnly = 0;
                bowlOver_isSplitOff = 0;
                bowlOver_isGutter = 0;
                D_8010996E_143CFE_BowlOver = 0;
                bowlOver_pinHitCount = 0;
                D_80109974_143D04_BowlOver = 0;
                bowlOver_downNum = 0;
                bowlOver_isTimerShown = 0;
                bowlOver_isBowlerShown = 0;
                bowlOver_isFadeStarted = 0;
                bowlOver_result = RESULT_NO_HIT;
                bowlOver_step = STEP_START;
                bowlOver_endTime = 0;
                bowlOver_endTimer = 0;
                bowlOver_introTimer = 0;
                bowlOver_PinStateReset();
                for (i = 0; i < 3; i++) {
                    bowlOver_PlayerPinReset(bowlOver_pinObjs[i]);
                }
                for (i = 3; i < 6; i++) {
                    bowlOver_CoinPinReset(bowlOver_pinObjs[i]);
                }
                bowlOver_isBowlerReset = 1;
                bowlOver_isComReset = 1;
                bowlOver_isBallReset = 1;
                bowlOver_isBallGone = 0;
                bowlOver_CameraSet(0, 939.0f, 326.0f, 0.0f, 0.0f, 0.0f, -86.8f, -4828.6f);
                bowlOver_CameraSet(1, 1900.0f, 360.5f, 0.0f, 0.0f, 0.0f, 350.0f, -860.0f);
                ScissorSet(0, 0.0f, 0.0f, 319.0f, 119.0f);
                ScissorSet(1, 0.0f, 121.0f, 319.0f, 239.0f);
                for (i = 0; i < 40; i++) {
                    espDispOn(bowlOver_lineSprites[i]);
                }
                for (i = 0; i < 2; i++) {
                    espDispOn(bowlOver_ballIcons[i]);
                }
                InitFadeIn(0, 16);
                MgPlayStatInitSet();
                bowlOver_step = STEP_SECOND_BALL;
            }
            break;
        case STEP_COASTER_WAIT:
            if (bowlOver_coasterTimer-- < 0) {
                bowlOver_step++;
            }
            break;
        case STEP_COASTER_EXIT:
            if (bowlOver_isFadeStarted == 0) {
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(40);
                bowlOver_isFadeStarted = 1;
            } else if (WipeStatGet() == 0) {
                GMesGlyphKill();
                omOvlReturnEx(1);
            }
            break;
    }
}

// Loads the bowler at the place for the lane.
void bowlOver_BowlerInit(omObjData *obj) {
    f32 x = 0.0f;
    s32 dir = CharFileNoTbl[gPlayers[bowlOver_playerNos[0]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[bowlOver_playerNos[0]].character].model[0];
    s32 resultFile = CharFileNoTbl[gPlayers[bowlOver_playerNos[0]].character].model[2];

    switch (bowlOver_lane) {
        case 0:
            x = 35.0f;
            break;
        case 1:
            x = -200.0f;
            break;
        case 2:
            x = -235.0f;
            break;
    }
    bowlOver_BowlerCreate(obj, dir, file, resultFile, bowlOver_playerNos[0], x, 0.0f, 300.0f);
    bowlOver_bowlerStartPos.x = x;
    bowlOver_bowlerStartPos.y = 0.0f;
    bowlOver_bowlerStartPos.z = 300.0f;
}

// Sets the size and place of the shadows of the bowler.
void bowlOver_BowlerShadowSet(omObjData *obj) {
    f32 size = 0.0f;

    switch ((u32)CharFileNoTbl[gPlayers[bowlOver_playerNos[0]].character].motionDir >> 16) {
        case 3:
        case 6:
            size = 0.6f;
            break;
        case 2:
        case 4:
        case 5:
        case 7:
            size = 0.5f;
            break;
    }
    Hu3DModelScaleSet(obj->model[BOWLER_MODEL_SHADOW], size * 4.0f, 1.0f, size * 4.0f);
    Hu3DModelScaleSet(obj->model[BOWLER_MODEL_RESULT_SHADOW], size * 4.0f, 1.0f, size * 4.0f);
    Hu3DModelPosSet(obj->model[BOWLER_MODEL_SHADOW], obj->trans.x, 2.0f, obj->trans.z);
    Hu3DModelPosSet(obj->model[BOWLER_MODEL_RESULT_SHADOW], obj->trans.x, 2.0f, obj->trans.z);
}

/* how far to the sides the bowler can walk on each lane */
const BowlRange bowlOver_bowlerRanges[3] = {
    { -100.0f, 130.0f },
    { -200.0f, -80.0f },
    { -250.0f, -120.0f },
};

// The bowler steps to the side, runs up and throws.
void bowlOver_BowlerMove(omObjData *obj) {
    s8 port;

    if (bowlOver_isBowlerReset == 1) {
        bowlOver_aimTime = 929;
        bowlOver_bowlerStep = BOWLER_AIM;
        bowlOver_throwTimer = 0;
        bowlOver_isBallHeld = 0;
        bowlOver_isBowlerMoving = 0;
        bowlOver_isStandMotion = 0;
        bowlOver_isWalkMotion = 0;
        bowlOver_isRunUp = 1;
        bowlOver_isBowlerReset = 0;
        obj->trans.x = bowlOver_bowlerStartPos.x;
        obj->trans.y = bowlOver_bowlerStartPos.y;
        obj->trans.z = bowlOver_bowlerStartPos.z;
        bowlOver_ballObj->trans.x = bowlOver_bowlerStartPos.x;
        bowlOver_ballObj->trans.y = bowlOver_bowlerStartPos.y;
        bowlOver_ballObj->trans.z = bowlOver_bowlerStartPos.z;
        Hu3DMotionCopy(obj->model[BOWLER_MODEL], obj->motion[BOWLER_MOTION_WALK]);
        Hu3DMotionAttrChange(obj->model[BOWLER_MODEL], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    }
    if (bowlOver_isBallHeld == 0) {
        bowlOver_BallHold(obj, bowlOver_ballObj);
        bowlOver_isBallHeld = 1;
    }
    bowlOver_BowlerShadowSet(obj);
    Hu3DModelCameraSet(MgPlayerObjs[0]->model[BOWLER_MODEL], bowlOver_bowlerView);
    Hu3DModelCameraSet(MgPlayerObjs[0]->model[BOWLER_MODEL_SHADOW], bowlOver_bowlerView);
    if (mgPlayStat == MG_PLAY_GAME) {
        if (CenterM[1].z < -1900.0f) {
            Hu3DModelCameraSet(obj->model[BOWLER_MODEL], 0);
            Hu3DModelCameraSet(obj->model[BOWLER_MODEL_SHADOW], 0);
        }
        port = ((MgPlayerData *)obj->data)->padNo;
        switch (bowlOver_bowlerStep) {
            case BOWLER_AIM:
                GMesTimerValueSet(bowlOver_aimTime / 30);
                if (bowlOver_aimTime > 0) {
                    bowlOver_aimTime--;
                }
                if (HuPadStkX[port] > 50) {
                    obj->trans.x += 5.0f;
                    if (obj->trans.x > bowlOver_bowlerRanges[bowlOver_lane].max) {
                        obj->trans.x = bowlOver_bowlerRanges[bowlOver_lane].max;
                    }
                    bowlOver_walkDir = 1;
                    bowlOver_isBowlerMoving = 1;
                } else if (HuPadStkX[port] < -50) {
                    obj->trans.x -= 5.0f;
                    if (obj->trans.x < bowlOver_bowlerRanges[bowlOver_lane].min) {
                        obj->trans.x = bowlOver_bowlerRanges[bowlOver_lane].min;
                    }
                    bowlOver_walkDir = 0;
                    bowlOver_isBowlerMoving = 1;
                } else {
                    bowlOver_isBowlerMoving = 0;
                }
                if (bowlOver_isBowlerMoving == 0) {
                    if (bowlOver_isStandMotion == 0) {
                        Hu3DMotionCopy(obj->model[BOWLER_MODEL], obj->motion[BOWLER_MOTION_WALK]);
                        Hu3DMotionAttrChange(obj->model[BOWLER_MODEL], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        bowlOver_isStandMotion = 1;
                        bowlOver_isWalkMotion = 0;
                    }
                } else if (bowlOver_isWalkMotion == 0) {
                    Hu3DMotionCopy(obj->model[BOWLER_MODEL], obj->motion[BOWLER_MOTION_WALK]);
                    if (bowlOver_walkDir == 0) {
                        Hu3DMotionAttrChange(obj->model[BOWLER_MODEL], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    } else {
                        Hu3DMotionAttrChange(obj->model[BOWLER_MODEL], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
                    }
                    bowlOver_isStandMotion = 0;
                    bowlOver_isWalkMotion = 1;
                }
                if ((HuPadBtnDown[port] & A_BUTTON) || bowlOver_aimTime == 0) {
                    Hu3DMotionCopy(obj->model[BOWLER_MODEL], obj->motion[BOWLER_MOTION_THROW]);
                    bowlOver_bowlerStep++;
                    bowlOver_throwTimer = 0;
                    GMesTimerEnd();
                }
                Hu3DMotionTimeReset(HmfModelData[obj->model[BOWLER_MODEL]].hmf);
                break;
            case BOWLER_THROW:
                if (bowlOver_isRunUp == 1) {
                    obj->trans.z -= 6.0f;
                    Hu3DModelPosSet(obj->model[BOWLER_MODEL], obj->trans.x, obj->trans.y, obj->trans.z);
                } else {
                    bowlOver_bowlerStep++;
                }
                if (bowlOver_throwTimer++ == 55) {
                    bowlOver_isRunUp = 0;
                    bowlOver_ballNum--;
                    bowlOver_BallRelease(obj, obj->trans.x + 100.0f, obj->trans.y + 50.0f, obj->trans.z - 10.0f);
                    HuAudFXPlayPlayerChecked(0x17D, bowlOver_playerNos[0]);
                }
                break;
        }
    }
}

// Runs the bowler each frame. A computer player presses the button after a fixed time, steers along the lane with
// fixed movements, and then towards the middle of the pins that stand.
void bowlOver_BowlerMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    s8 port = data->padNo;
    omObjData *pin;
    BowlPin *state;
    f32 sum;
    f32 count;
    u16 buttons;
    s16 i;

    if (bowlOver_isComReset == 1) {
        bowlOver_isComLevelSet = 0;
        bowlOver_comLastButtons = 0;
        bowlOver_comTimer = 0;
        bowlOver_comStickX = -1.0f;
        bowlOver_comPower = 0.0f;
        bowlOver_isComReset = 0;
    }
    if (gPlayers[data->playerNo].flags & PLAYER_IS_CPU) {
        if (bowlOver_isComLevelSet == 0) {
            switch (gPlayers[data->playerNo].cpu_difficulty) {
                case 0:
                    bowlOver_comPower = 0.0f;
                    break;
                case 1:
                    bowlOver_comPower = 5.0f;
                    break;
                case 2:
                    bowlOver_comPower = 10.0f;
                    break;
                case 3:
                    bowlOver_comPower = 15.0f;
                    break;
            }
            bowlOver_isComLevelSet = 1;
        }
        sum = 0.0f;
        count = 0.0f;
        for (i = 0; i < 3; i++) {
            pin = bowlOver_pinObjs[i];
            state = &bowlOver_pins[pin->work[3]];
            if (state->isDown != 1) {
                sum += pin->trans.x;
                count += 1.0f;
            } else {
                pin = bowlOver_pinObjs[i + 3];
                state = &bowlOver_pins[pin->work[3]];
                if (state->isDown != 1) {
                    sum += pin->trans.x;
                    count += 1.0f;
                }
            }
        }
        if (count != 0.0f) {
            sum /= count;
        } else {
            sum = 0.0f;
        }
        buttons = bowlOver_comTimer == 110 ? A_BUTTON : 0;
        bowlOver_comStickX = -1.0f;
        switch (bowlOver_lane) {
            case 0:
                if (bowlOver_comTimer == 251) {
                    bowlOver_comStickX = -10.0f;
                }
                if (bowlOver_comTimer > 290) {
                    if (bowlOver_ballObj->trans.x < sum) {
                        bowlOver_comStickX = bowlOver_comPower + 35.0f;
                    } else {
                        bowlOver_comStickX = -35.0f - bowlOver_comPower;
                    }
                }
                break;
            case 1:
                if (bowlOver_comTimer > 300 && bowlOver_comTimer < 309) {
                    bowlOver_comStickX = 12.0f;
                }
                if (bowlOver_comTimer > 290) {
                    if (bowlOver_ballObj->trans.x < sum) {
                        bowlOver_comStickX = bowlOver_comPower + 35.0f;
                    } else {
                        bowlOver_comStickX = -35.0f - bowlOver_comPower;
                    }
                }
                break;
            case 2:
                if (bowlOver_comTimer > 200 && bowlOver_comTimer < 214) {
                    bowlOver_comStickX = 40.0f;
                }
                if (bowlOver_comTimer > 260 && bowlOver_comTimer < 277) {
                    bowlOver_comStickX = -40.0f;
                }
                if (bowlOver_comTimer > 290) {
                    if (bowlOver_ballObj->trans.x < sum) {
                        bowlOver_comStickX = bowlOver_comPower + 35.0f;
                    } else {
                        bowlOver_comStickX = -35.0f - bowlOver_comPower;
                    }
                }
                break;
        }
        if (HuPadBtn[port] & START_BUTTON) {
            buttons |= START_BUTTON;
        }
        HuPadBtnDown[port] = HuPadBtn[port] = buttons;
        HuPadBtnDown[port] = buttons & (buttons ^ bowlOver_comLastButtons);
        bowlOver_comLastButtons = buttons;
        if (bowlOver_comStickX == -1.0f) {
            HuPadStkX[port] = 0;
            HuPadStkY[port] = 0;
        } else {
            HuPadStkX[port] = bowlOver_comStickX;
            HuPadStkY[port] = 0;
        }
    }
    bowlOver_comTimer++;
    bowlOver_BowlerMove(obj);
}

// Loads the models and motions of the bowler.
void bowlOver_BowlerCreate(omObjData *obj, u32 dir, s32 file, s32 resultFile, u16 player, f32 x, f32 y, f32 z) {
    MgPlayerData *data;

    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    data->padNo = gPlayers[player].port;
    obj->model[BOWLER_MODEL] = ModelRead3(dir | file, 0x6B9);
    obj->model[BOWLER_MODEL_SHADOW] = ModelRead3(1, 0x6B9);
    obj->model[BOWLER_MODEL_RESULT] = ModelRead3(dir | resultFile, 0x6B9);
    obj->model[BOWLER_MODEL_RESULT_SHADOW] = Hu3DModelLink(obj->model[BOWLER_MODEL_SHADOW]);
    MotionRead(obj, BOWLER_MOTION_LOSE, dir | 0x55);
    MotionRead(obj, BOWLER_MOTION_WIN, dir | 0x4E);
    MotionRead(obj, BOWLER_MOTION_WALK, dir | 0x36);
    MotionRead(obj, BOWLER_MOTION_THROW, dir | 0x34);
    MotionRead(obj, BOWLER_MOTION_IDLE, dir);
    Hu3DModelLightCreate(obj->model[BOWLER_MODEL], 1);
    Hu3DModelLightColorSet(obj->model[BOWLER_MODEL], 0xFF, 0xA4, 0x1B);
    Hu3DModelLightDirSet(obj->model[BOWLER_MODEL], 42.0f, 90.0f, 51.0f);
    Hu3DModelLightCreate(obj->model[BOWLER_MODEL_RESULT], 1);
    Hu3DModelLightColorSet(obj->model[BOWLER_MODEL_RESULT], 0xFF, 0xA4, 0x1B);
    Hu3DModelLightDirSet(obj->model[BOWLER_MODEL_RESULT], 42.0f, 90.0f, 51.0f);
    Hu3DModelCameraSet(obj->model[BOWLER_MODEL], 2);
    Hu3DModelCameraSet(obj->model[BOWLER_MODEL_RESULT], 0);
    Hu3DModelCameraSet(obj->model[BOWLER_MODEL_RESULT_SHADOW], 0);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[BOWLER_MODEL], x, y, z);
    MgObjRotSet(obj, 0.0f, 180.0f, 0.0f);
    obj->scale.x = 1.5f;
    obj->scale.y = 1.5f;
    obj->scale.z = 1.5f;
    Hu3DModelPosSet(obj->model[BOWLER_MODEL_RESULT], x, y, z);
    Hu3DModelScaleSet(obj->model[BOWLER_MODEL_RESULT], 1.5f, 1.5f, 1.5f);
    Hu3DModelScaleSet(obj->model[BOWLER_MODEL_SHADOW], 4.0f, 1.0f, 4.0f);
    obj->func = bowlOver_BowlerMain;
    data->motionLockF = 0;
    data->speedScale = 1.0f;
    data->loopCount = 0xFFFF;
    data->velY = 1000.0f;
    data->stateFlags = 0;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerHitFlagSet(obj, 0, 2);
    switch (dir >> 16) {
        case 6:
            data->squashScale = 0.7f;
            break;
        case 4:
            data->squashScale = 0.9f;
            break;
        case 5:
            data->squashScale = 0.8f;
            break;
        default:
            data->squashScale = 1.0f;
            break;
    }
    data->playerNo = player;
    Hu3DMotionCopy(obj->model[BOWLER_MODEL], obj->motion[BOWLER_MOTION_WALK]);
    Hu3DMotionAttrChange(obj->model[BOWLER_MODEL], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionCopy(obj->model[BOWLER_MODEL_RESULT], obj->motion[BOWLER_MOTION_WALK]);
    Hu3DMotionAttrChange(obj->model[BOWLER_MODEL_RESULT], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
}

// Runs the shell: it falls onto the lane, rolls, turns with the stick and drops at the end.
void bowlOver_BallMain(omObjData *obj) {
    MgItemWork *work = obj->data;
    f32 squash;
    f32 spin;
    s8 volume;
    s16 pitch;
    s8 rollVolume;
    s8 spinVolume;

    if (bowlOver_isBallReset == 1) {
        bowlOver_rollFade = 0;
        bowlOver_ballFallSpeed = 2.0f;
        bowlOver_spinInput = 0.0f;
        bowlOver_ballSpeedX = 0.0f;
        bowlOver_ballSpeedZ = 0.0f;
        bowlOver_ballSpin = 0.0f;
        bowlOver_ballSounds[0] = 0;
        bowlOver_ballSounds[1] = 0;
        bowlOver_isSoundStopped = 0;
        bowlOver_isBallLanded = 0;
        bowlOver_ballObj->trans.x = 0.0f;
        bowlOver_ballObj->trans.y = 0.0f;
        bowlOver_ballObj->trans.z = 0.0f;
        Hu3DModelPosSet(bowlOver_ballObj->model[0], bowlOver_ballObj->trans.x, bowlOver_ballObj->trans.y, bowlOver_ballObj->trans.z);
        Hu3DModelCameraSet(bowlOver_ballObj->model[1], 0);
        bowlOver_isBallReset = 0;
    }
    if (mgPlayStat == MG_PLAY_GAME && !(work->flags & MG_ITEM_HELD)) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
        if (obj->trans.z > -5550.0f) {
            if (bowlOver_isGutter == 0) {
                if (obj->trans.y <= -5.0f) {
                    obj->trans.y = -5.0f;
                    if (bowlOver_isBallLanded == 0) {
                        bowlOver_ballSounds[0] = HuAudFXPlayPlayerChecked(0x17E, bowlOver_playerNos[0]);
                        bowlOver_ballSounds[1] = HuAudFXPlay(0x17F);
                        HuAudFXVolSet(bowlOver_ballSounds[1], 0);
                        bowlOver_isBallLanded = 1;
                        Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 0.3f);
                    }
                } else {
                    obj->trans.y -= bowlOver_ballFallSpeed;
                    bowlOver_ballFallSpeed *= 1.2f;
                    squash = (obj->trans.y + 5.0f) / 30.0f + 1.0f;
                    if ((obj->trans.y + 5.0f) / 30.0f + 1.0f <= 0.0f) {
                        squash = 1.0f;
                    }
                    Hu3DModelScaleSet(obj->model[1], 1.0f / squash, 1.0f / squash, 0.3f / squash);
                    Hu3DModelCameraSet(bowlOver_ballObj->model[1], 3);
                }
            }
            if (bowlOver_isGutter == 0) {
                bowlOver_ballSpeedZ = 31.25f;
            } else {
                bowlOver_ballSpeedZ = 0.0f;
            }
            bowlOver_spinInput = HuPadStkX[((MgPlayerData *)MgPlayerObjs[0]->data)->padNo] * 1.6;
            bowlOver_ballSpin -= bowlOver_spinInput;
            spin = bowlOver_ballSpin / 9.0f;
            if (!(ABS(spin) < 263.0f)) {
                spin = 263.0f;
            }
            obj->rot.y += spin;
            if (bowlOver_isGutter == 0) {
                bowlOver_ballSpeedX -= bowlOver_ballSpin / 1700.0f;
            }
            bowlOver_ballSpin *= 0.9;
            volume = ABS(spin / 263.0f * 200.0f);
            if (volume > 94) {
                volume = 94;
            }
            pitch = ABS(spin / 120.0f) * 400.0f;
            if (pitch > 400) {
                pitch = 400;
            }
            if (bowlOver_isSoundStopped == 0) {
                if (bowlOver_isLaneViewOnly == 1) {
                    bowlOver_rollFade -= 2;
                    rollVolume = bowlOver_rollFade + 127;
                    if (rollVolume < 0) {
                        rollVolume = 0;
                    }
                    spinVolume = volume + bowlOver_rollFade;
                    if (spinVolume < 0) {
                        spinVolume = 0;
                    }
                    HuAudFXVolSet(bowlOver_ballSounds[0], rollVolume);
                    HuAudFXVolSet(bowlOver_ballSounds[1], spinVolume);
                } else {
                    HuAudFXVolSet(bowlOver_ballSounds[1], volume);
                }
                HuAudFXPitchSet(bowlOver_ballSounds[1], pitch);
            }
            if (bowlOver_isBallGone == 0) {
                bowlOver_ballSpeedZ *= 0.95;
                obj->trans.z -= bowlOver_ballSpeedZ;
            }
            if (bowlOver_BallWallCheck(obj, &bowlOver_ballSpeedX, &bowlOver_ballSpeedZ) == 1) {
                bowlOver_ballSpin = 0.0f;
            }
            if (bowlOver_isBallGone == 0) {
                obj->trans.x += bowlOver_ballSpeedX;
            }
            if (bowlOver_isGutter == 0) {
                CenterM[1].z -= bowlOver_ballSpeedZ;
                CenterM[1].x += bowlOver_ballSpeedX;
                if (bowlOver_isLaneViewOnly == 0 && obj->trans.z < -4300.0f) {
                    bowlOver_isLaneViewOnly = 1;
                }
            } else {
                Hu3DModelCameraSet(bowlOver_ballObj->model[1], 0);
                obj->trans.y -= 20.0f;
                if (obj->trans.y < -500.0f) {
                    if (bowlOver_isSoundStopped == 0) {
                        HuAudFXStop(bowlOver_ballSounds[0]);
                        HuAudFXStop(bowlOver_ballSounds[1]);
                        bowlOver_isSoundStopped = 1;
                    }
                    bowlOver_isBallGone = 1;
                }
            }
        } else {
            Hu3DModelCameraSet(bowlOver_ballObj->model[1], 0);
            bowlOver_ballSpeedZ = 25.0f;
            obj->trans.y -= 20.0f;
            if (obj->trans.y < -500.0f) {
                if (bowlOver_isSoundStopped == 0) {
                    HuAudFXStop(bowlOver_ballSounds[0]);
                    HuAudFXStop(bowlOver_ballSounds[1]);
                    bowlOver_isSoundStopped = 1;
                }
                bowlOver_isBallGone = 1;
            }
        }
    }
}

// Loads the shell.
void bowlOver_BallInit(omObjData *obj) {
    MgItemWork *work;

    work = obj->data = HuMemAllocTag(sizeof(MgItemWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgItemWork));
    obj->model[0] = ModelRead2(5, 0x6B9);
    obj->model[1] = ModelRead2(0x1E0001, 0x6B9);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 0xFF, 0xA4, 0x1B);
    Hu3DModelLightDirSet(obj->model[0], 42.0f, 90.0f, 51.0f);
    work->lifeTime = 0;
    work->active = 1;
    work->unk44 = 0.1f;
    work->radius = 30.0f;
    work->height = 50.0f;
    work->rotY = 0.0f;
    work->timer = 0;
    work->velY = 1000.0f;
    work->type = 3;
    work->holdSpeedScale = 0.5f;
    work->flags = MG_ITEM_CARRY;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[1], 0);
    Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    obj->func = bowlOver_BallMain;
}

// Sets up the two cameras: 0 shows the pins, 1 follows the bowler and the ball.
void bowlOver_CameraInit(void) {
    omObjData *camera;
    s16 i;

    Hu3DCamInit(2);
    camera = omAddObj(0x7FDA, 0, 0, -1, bowlOver_CameraUpdate);
    omSetStatBit(camera, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    for (i = 0; i < 2; i++) {
        Hu3DCamSetPerspective(i, 53.0f, 80.0f, 8000.0f);
        CameraViewportSet(i, &bowlOver_viewportScales[i], &bowlOver_viewportPos[i]);
        CameraScissorSet(i, &bowlOver_scissorRects[i]);
    }
    bowlOver_CameraSet(0, 939.0f, 326.0f, 0.0f, 0.0f, 0.0f, -86.8f, -4828.6f);
    bowlOver_CameraSet(1, 1900.0f, 360.5f, 0.0f, 0.0f, 0.0f, 350.0f, -860.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    bowlOver_CameraUpdate(camera);
}

// Moves the camera each frame.
void bowlOver_CameraUpdate(omObjData *obj) {
    s16 i;

    for (i = 0; i < 2; i++) {
        Vec pos, at, up;
        f32 rotX = CRotM[i].x;
        f32 rotY = CRotM[i].y;

        pos.x = CenterM[i].x + sindf(rotY) * cosdf(rotX) * CZoomM[i];
        pos.y = CenterM[i].y + -sindf(rotX) * CZoomM[i];
        pos.z = CenterM[i].z + cosdf(rotY) * cosdf(rotX) * CZoomM[i];
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        up.x = sindf(rotY) * sindf(rotX);
        up.y = cosdf(rotX);
        up.z = cosdf(rotY) * sindf(rotX);
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

/* draws the background in strips that fit in the texture memory */
void bowlOver_ScreenDraw(HuScrollBg *bg) {
    HuSprite *spr;
    u16 width;
    u16 height;
    u16 rows;
    s16 uly;
    s16 lry;
    s32 t;
    f32 x0;
    f32 y;
    f32 x1;
    f32 y1;
    f32 step;
    f32 yEnd;

    spr = HuSprGet(bg->sprite, 0);
    width = spr->res->width;
    height = spr->res->height;
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
    uly = 0;
    lry = 239;
    gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
    x0 = 0.0f;
    y = 0.0f;
    rows = 0x800 / width - 1;
    x1 = 318.0f;
    y1 = 238.0f;
    step = ABS(y1 - y) / (u16)(height / rows);
    for (t = 0; t < height - 1; t += rows) {
        if (t + rows >= height - 1) {
            rows = height - t - 1;
        }
        yEnd = y + step;
        if (uly <= yEnd) {
            if (y1 < yEnd) {
                step = y1 - y;
            }
            gDPLoadTextureTile(gMainGfxPos++, spr->res->firstPixels, G_IM_FMT_CI, G_IM_SIZ_8b, width, height, 0, t, width,
                               t + rows, 0, G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(gMainGfxPos++, (s32)(x0 * 4.0f), (s32)(y * 4.0f), (s32)(x1 * 4.0f),
                                    (s32)((y + step) * 4.0f), G_TX_RENDERTILE, 0, t << 5, 1024, 1024);
        }
        y += step;
        if (lry <= y) {
            break;
        }
    }
}
