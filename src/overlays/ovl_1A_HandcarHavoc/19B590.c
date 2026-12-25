/*
 * Handcar Havoc, two against two: the whole minigame.
 * Both players of a team pump their car with A, brake with B and lean with the stick in the curves; a car that is
 * too fast in a curve tilts and loses speed. The first car at the goal wins, and the time is compared with a record.
 * Parts: rules (handcarHavoc_GameMain, handcarHavoc_ResultMain), cars on the points of the rails
 * (handcarHavoc_CarRailMove), jump of the winners, sparks, cameras, signs, speed and time.
 */
#include "common.h"
#include "types.h"
#include "game/object.h"
#include "game/hmfman.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/audio.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/util.h"
#include "game/pause.h"
#include "game/mgplayer.h"
#include "engine/pad.h"
#include "variables.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/coaster.h"
#include "game/sysflag.h"

#define HEAP_TAG 31000
#define TEAM_MAX 2
#define SPARK_MAX 6
#define SPARK_POINT_MAX 18
#define KMPH(speed) ((speed) * 1000.0f * 100.0f / 60.0f / 60.0f / 30.0f)
#define MPH(speed) ((speed) * 30.0f * 60.0f * 60.0f / 1000.0f / 100.0f / 1.6093f)
#define MAX_SPEED KMPH(220.0f)
#define PAD_PUMP A_BUTTON
#define PAD_BRAKE B_BUTTON
#define CAR_TILTING 0x08
#define CAR_LEVEL 0x10
#define CAR_TILT_RIGHT 0x20
#define CAR_TILT_LEFT 0x40
#define NO_SIGN 0xFF
#define WRAP_ANGLE(angle)      \
    if ((angle) < 0.0f) {      \
        (angle) += 360.0f;     \
    }                          \
    if ((angle) >= 360.0f) {   \
        (angle) -= 360.0f;     \
    }

/* handcarHavoc_ResultState: steps after the finish */
enum {
    RESULT_GOAL,
    RESULT_BRAKE, // until the winners have stopped
    RESULT_STOPPED,
    RESULT_DRAW_WAIT,
    RESULT_END,
    RESULT_WINNER, // gives the coins
    RESULT_LEAVE,
    RESULT_DRAW,
    RESULT_TIME_UP,
    RESULT_TIME_UP_WAIT,
    RESULT_FINISH,
    RESULT_FINISH_END
};

/* parts of the rail, for a handcar that is fast enough to jump */
enum { ZONE_RAIL, ZONE_JUMP, ZONE_LAND };

/* steps of a sign */
enum { SIGN_FADE_IN, SIGN_SHOW, SIGN_FADE_OUT };

/* handcarHavoc_JumpState: steps of the jump of the winners */
enum { JUMP_TURN, JUMP_FLY, JUMP_TURN_BACK };

typedef enum HandcarState {
    HANDCAR_INTRO,
    HANDCAR_PLAY,
    HANDCAR_RESULT
} HandcarState;

typedef struct HandcarPad {
    /* 0x00 */ s8 stickX;
    /* 0x01 */ s8 stickY;
    /* 0x02 */ u16 press;
    /* 0x04 */ u16 hold;
} HandcarPad; // size: 0x06

typedef struct RailPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} RailPoint; // size: 0x06

typedef struct HandcarWork {
    /* 0x00 */ f32 unk00; // only written
    /* 0x04 */ f32 pump;
    /* 0x08 */ f32 speed; // negative when moving forward
    /* 0x0C */ f32 maxSpeed;
    /* 0x10 */ f32 leanTarget;
    /* 0x14 */ f32 lean;
    /* 0x18 */ f32 tilt;
    /* 0x1C */ char unk1C[4];
    /* 0x20 */ f32 rot[3];
    /* 0x2C */ f32 oldRot[3];
    /* 0x38 */ f32 dir[3];
    /* 0x44 */ f32 oldDir[3];
    /* 0x50 */ char unk50[0xC];
    /* 0x5C */ f32 railPos[2];
    /* 0x64 */ f32 distance;
    /* 0x68 */ char unk68[4];
    /* 0x6C */ f32 brake;
    /* 0x70 */ f32 riderOfs[2];
    /* 0x78 */ f32 tiltTime;
    /* 0x7C */ f32 levelTime;
    /* 0x80 */ f32 unk80; // only written
    /* 0x84 */ char unk84[0x14];
    /* 0x98 */ u16 rumbleTime;
    /* 0x9A */ u16 lastPoint;
    /* 0x9C */ u16 isAllCpu;
    /* 0x9E */ u16 unk9E; // only written
    /* 0xA0 */ u16 team;
    /* 0xA2 */ u16 playerNo[2];
    /* 0xA6 */ char unkA6[4];
    /* 0xAA */ u16 motionDir[5];
    /* 0xB4 */ char unkB4[4];
    /* 0xB8 */ u16 railPoint[2];
    /* 0xBC */ u16 sparkNum[2][2];
    /* 0xC4 */ u16 isBraking;
    /* 0xC6 */ u16 isRunSe;
    /* 0xC8 */ s16 runSe;
    /* 0xCA */ u16 isSparkSe;
    /* 0xCC */ s16 sparkSe;
    /* 0xCE */ char unkCE[2];
    /* 0xD0 */ u16 markSpr;
    /* 0xD2 */ u16 riderSpr[2];
    /* 0xD6 */ u16 isGoal;
    /* 0xD8 */ u16 stopTime;
    /* 0xDA */ char unkDA[4];
    /* 0xDE */ u16 comLeanTime[2];
    /* 0xE2 */ u16 comBrakeTime[2];
    /* 0xE6 */ s8 comStick[2];
    /* 0xE8 */ u8 comPumpWait[2];
    /* 0xEA */ u8 isCourseSet;
    /* 0xEB */ u8 isSpark1;
    /* 0xEC */ u8 isSpark2;
    /* 0xED */ u8 isSignOff;
    /* 0xEE */ u8 signTime;
    /* 0xEF */ char unkEF;
    /* 0xF0 */ s32 winMotion[2];
    /* 0xF8 */ s32 loseMotion[2];
} HandcarWork; // size: 0x100

typedef struct HandcarSpark {
    /* 0x000 */ u16 isActive;
    /* 0x002 */ u16 time;
    /* 0x004 */ u16 unk004;
    /* 0x006 */ u16 side;
    /* 0x008 */ u16 wheel;
    /* 0x00C */ Vec points[SPARK_POINT_MAX][3];
    /* 0x294 */ u16 color;
} HandcarSpark; // size: 0x298

typedef struct HandcarCamera {
    /* 0x00 */ u16 team;
    /* 0x02 */ u16 time;
    /* 0x04 */ f32 rotX;
    /* 0x08 */ f32 rotY;
} HandcarCamera;

typedef struct HandcarTimer {
    /* 0x00 */ u16 timeSpr[7];
    /* 0x0E */ u16 recordSpr[7];
    /* 0x1C */ u16 time;
    /* 0x1E */ u16 record;
} HandcarTimer; // size: 0x20

typedef struct HandcarSpeedMeter {
    /* 0x00 */ u16 unk00[2]; // only written
    /* 0x04 */ u16 unk04[2]; // only written
    /* 0x08 */ u16 spr[2][5];
} HandcarSpeedMeter; // size: 0x1C

typedef struct HandcarSign {
    /* 0x00 */ u8 no; // NO_SIGN when no sign is shown
    /* 0x01 */ u8 spr[3];
    /* 0x04 */ u8 state;
    /* 0x06 */ u16 wait;
    /* 0x08 */ f32 scale;
    /* 0x0C */ s16 alpha;
    /* 0x0E */ u16 time;
    /* 0x10 */ u16 fadeIn;
    /* 0x12 */ u16 fadeOut;
} HandcarSign; // size: 0x14

static const s16 handcarHavoc_StartText[] = { 0x8260, 0x8261, 0x8262, 0 };
extern u16 handcarHavoc_IsLeaving;
extern s32 handcarHavoc_RiderSpriteFiles[];
extern f32 handcarHavoc_AxleOffset[];
extern u16 handcarHavoc_SparkMax[][2];
extern f32 handcarHavoc_RiderOffset[]; // where a player stands on the car, for each character
extern s32 handcarHavoc_LandBoost[];
extern u16 handcarHavoc_JumpState;
extern f32 handcarHavoc_JumpAngle;
extern u16 handcarHavoc_StartWait;
extern u16 handcarHavoc_IsOver;
extern Vec handcarHavoc_WheelPos[];
extern f32 handcarHavoc_SparkRadius[];
extern u16 handcarHavoc_IsFadeStarted;
extern s16 handcarHavoc_SpeedX[];
extern s16 handcarHavoc_SignPos[][2];
extern Vec handcarHavoc_JumpGoal[];
extern Vec handcarHavoc_JumpStart[];
extern f32 handcarHavoc_JumpStepX[];
extern f32 handcarHavoc_JumpStepZ[];
extern f32 handcarHavoc_JumpSpeedY[];
extern f32 handcarHavoc_JumpTime;
extern f32 handcarHavoc_JumpShadowY;
extern u16 handcarHavoc_ResultTimer;
extern s16 handcarHavoc_IsCoaster;
extern s16 handcarHavoc_SecondTimer;
extern s16 handcarHavoc_TimeLeft;
extern RailPoint handcarHavoc_UnusedDir; // only set; looks like the direction of a light
extern s32 handcarHavoc_Unused370; // only cleared
extern s16 handcarHavoc_Unused374; // only set
extern s16 handcarHavoc_RailModel[]; // the path that each car is on
extern s16 handcarHavoc_RailModelMain;
extern s16 handcarHavoc_RailModelLast; // the path behind the jump
extern RailPoint *handcarHavoc_Rail[];
extern RailPoint *handcarHavoc_RailMain;
extern RailPoint *handcarHavoc_RailLast;
extern s16 handcarHavoc_RailNum[];
extern s16 handcarHavoc_RailNumMain;
extern s16 handcarHavoc_RailNumLast;
extern f32 handcarHavoc_RailLength[];
extern f32 handcarHavoc_RailLengthMain;
extern f32 handcarHavoc_RailLengthLast;
extern omObjData *handcarHavoc_TrackObj;
extern omObjData *handcarHavoc_StartObj;
extern omObjData *handcarHavoc_ResultObj;
extern Vtx *handcarHavoc_SparkVtx1[][SPARK_MAX][8];
extern Vtx *handcarHavoc_SparkVtx2[][SPARK_MAX][8];
extern Gfx *handcarHavoc_SparkGfx[][SPARK_MAX][8];
extern HandcarSpark handcarHavoc_Sparks[][SPARK_MAX];
extern s16 handcarHavoc_SparkModel[][SPARK_MAX];
extern omObjData **handcarHavoc_CameraObjs;
extern s16 handcarHavoc_RecordDigitAnim;
extern u16 handcarHavoc_Phase;
extern s16 handcarHavoc_MarkAnim1;
extern omObjData *handcarHavoc_TimeObj;
extern s16 handcarHavoc_SignRightAnim;
extern omObjData *handcarHavoc_SignObjs[];
extern omObjData **handcarHavoc_CarObjs;
extern u16 handcarHavoc_ResultState;
extern s16 handcarHavoc_MarkAnim2;
extern s16 handcarHavoc_MapAnim;
extern s16 handcarHavoc_SignLeftAnim;
extern omObjData *handcarHavoc_SpeedObj;
extern s16 handcarHavoc_DigitAnim;
extern u16 handcarHavoc_IsRecord;
extern u16 handcarHavoc_Unused860; // only cleared
extern s16 handcarHavoc_Winner;
extern u16 handcarHavoc_StartState;
extern s16 handcarHavoc_SpeedMaxAnim;
extern s16 handcarHavoc_SpeedUnitAnim;
extern s16 handcarHavoc_MapGoalAnim;
extern s16 handcarHavoc_SignBrakeAnim;
void handcarHavoc_OvlEntry(void);
void handcarHavoc_GameInit(omObjData *obj);
void handcarHavoc_GameMain(omObjData *obj);
void handcarHavoc_TrackInit(omObjData *obj);
void handcarHavoc_TrackMain(omObjData *obj);
void handcarHavoc_MapCreate(void);
void handcarHavoc_Car1Init(omObjData *obj);
void handcarHavoc_Car2Init(omObjData *obj);
void handcarHavoc_CarInit(omObjData *obj, u16 team, f32 x, f32 y, f32 z);
void handcarHavoc_CarMain(omObjData *obj);
void handcarHavoc_CarTiltMain(omObjData *obj);
u16 handcarHavoc_CarTurnGet(omObjData *obj);
void handcarHavoc_CarModelSet(omObjData *obj);
f32 handcarHavoc_LeanGet(s8 stick);
void handcarHavoc_CarStopStart(omObjData *obj);
void handcarHavoc_CarStopMain(omObjData *obj);
void handcarHavoc_CarJumpMain(omObjData *obj);
void handcarHavoc_WinnerPoseStart(omObjData *obj);
void handcarHavoc_LoserPoseStart(omObjData *obj);
void handcarHavoc_StartMain(omObjData *obj);
void handcarHavoc_ResultMain(omObjData *obj);
void handcarHavoc_RailLengthInit(void);
void handcarHavoc_RailCenterGet(u16 team, u16 point, Vec *center);
f32 handcarHavoc_RailPointLengthGet(u16 team, u16 point);
f32 handcarHavoc_RailPointDistGet(u16 team, f32 x, f32 y, f32 z, u16 point);
void handcarHavoc_RailDirGet(u16 team, u16 point, Vec *dir);
void handcarHavoc_CarRailPosGet(omObjData *obj, Vec *rot, Vec *center);
u16 handcarHavoc_CarRailMove(omObjData *obj);
void handcarHavoc_CarSparkAdd(omObjData *obj, u16 side);
void handcarHavoc_CarMarkSet(omObjData *obj);
void handcarHavoc_TimeInit(omObjData *obj);
void handcarHavoc_TimeMain(omObjData *obj);
void handcarHavoc_TimeShow(u16 time, u16 *spr);
u16 handcarHavoc_WinnerGet(void);
void handcarHavoc_ComMain(omObjData *obj, HandcarPad *pad, u16 no);
void handcarHavoc_PadUnused(omObjData *obj);
void handcarHavoc_GameExit(s32);
void handcarHavoc_CameraMain(omObjData *obj);
f32 handcarHavoc_FaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);
void handcarHavoc_RiderPosGet(omObjData *obj, u16 side, Vec *out);
void handcarHavoc_WheelPosGet(omObjData *obj, u16 side, Vec *out);
void handcarHavoc_CarMotionMain(omObjData *obj);
u16 handcarHavoc_MotionSwing(s16 model, u16 dir, f32 step);
void handcarHavoc_SparkInit(s32 team);
void handcarHavoc_SparkGfxMake(s32 team, s32 no, s32 buffer, s32 color);
s16 handcarHavoc_SparkAdd(s32 team, u16 side, u16 wheel, s32 color);
void handcarHavoc_SparkMain(HandcarWork *car);
void handcarHavoc_Camera1Init(omObjData *obj);
void handcarHavoc_Camera2Init(omObjData *obj);
void handcarHavoc_CameraInit(omObjData *obj, u16 team);
void handcarHavoc_CameraFollow(omObjData *obj);
void handcarHavoc_CameraFallStart(omObjData *obj);
void handcarHavoc_CameraFallMain(omObjData *obj);
void handcarHavoc_CameraEndStart(omObjData *obj);
void handcarHavoc_CameraEndTurn(omObjData *obj);
void handcarHavoc_CameraEndSlide(omObjData *obj);
void handcarHavoc_AngleLimit(f32 *angle, f32 max);
f32 handcarHavoc_Asin(f32 x);
void handcarHavoc_StopCheck(omObjData *obj);
void handcarHavoc_SpeedInit(omObjData *obj);
void handcarHavoc_SpeedMain(omObjData *obj);
void handcarHavoc_SpeedShow(f32 speed, f32 maxSpeed, u16 *spr);
void handcarHavoc_SignInit(omObjData *obj);
void handcarHavoc_SignMain(omObjData *obj);
void handcarHavoc_SignShow(omObjData *obj, u8 no, u16 wait, u16 fadeIn, u16 fadeOut);
u8 handcarHavoc_SignNoGet(omObjData *obj);
void handcarHavoc_SignWaitSet(omObjData *obj, u16 wait);

// Sets up memory, cameras and pictures and adds the objects of the minigame.
void handcarHavoc_OvlEntry(void) {
    omObjData *obj;
    s32 i;

    omInitObjMan(25, 0);
    omSysObjInit();
    HmfSprInit(16);
    Hu3DAnimInit(4);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    omCameraInitMulti(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < TEAM_MAX; i++) {
        CZoomM[i] = 1100.0f;
        CRotM[i].x = -27.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 0.0f;
        CenterM[i].z = 0.0f;
        gCameraList[i].fov = 45.0f;
        Hu3DCamSetPerspective(i, 45.0f, 80.0f, 20000.0f);
    }
    ScissorSet(0, 0.0f, 0.0f, 144.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, 480.0f, 511.0f);
    ScissorSet(1, 176.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
    Hu3DBackClearSet(1);
    Hu3DBGColorSet(200, 255, 255);
    Hu3DFogSet(960, 1000, 200, 255, 255);
    obj = omAddObj(300, 0, 0, -1, handcarHavoc_CameraMain);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    handcarHavoc_CameraMain(obj);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0, 0, 0);
    HmfLightColorSet(1, 0, 0, 0);
    HmfLightDirSet(1, 42.0f, -107.0f, 32.0f);
    handcarHavoc_UnusedDir.x = -19;
    handcarHavoc_UnusedDir.y = -114;
    handcarHavoc_UnusedDir.z = 31;
    handcarHavoc_Unused374 = 215;
    HmfLightColorSet(2, 209, 207, 206);
    HmfLightDirSet(2, -67.0f, 37.0f, 91.0f);
    HmfLightStatSet(2, 1, 1);
    handcarHavoc_IsCoaster = _CheckFlag(FLAG_COASTER);
    omMakeGroup(0, TEAM_MAX);
    handcarHavoc_CarObjs = omGetGroupMemberList(0);
    omMakeGroup(1, TEAM_MAX);
    handcarHavoc_CameraObjs = omGetGroupMemberList(1);
    omAddObj(100, 7, 15, 0, handcarHavoc_Car1Init);
    omAddObj(100, 7, 15, 0, handcarHavoc_Car2Init);
    omAddObj(200, 0, 0, 1, handcarHavoc_Camera1Init);
    omAddObj(200, 0, 0, 1, handcarHavoc_Camera2Init);
    handcarHavoc_SpeedObj = omAddObj(150, 0, 0, -1, handcarHavoc_SpeedInit);
    handcarHavoc_SignObjs[0] = omAddObj(170, 0, 0, -1, handcarHavoc_SignInit);
    handcarHavoc_SignObjs[1] = omAddObj(170, 0, 0, -1, handcarHavoc_SignInit);
    handcarHavoc_SignObjs[1]->work[0] = 1;
    handcarHavoc_TimeObj = omAddObj(600, 0, 0, -1, handcarHavoc_TimeInit);
    omSetStatBit(omAddObj(1000, 0, 0, -1, handcarHavoc_PadUnused), OM_STAT_NO_ALL_PAUSE);
    omAddObj(0, 0, 0, -1, handcarHavoc_GameInit);
    handcarHavoc_TrackObj = omAddObj(50, 9, 0, -1, handcarHavoc_TrackInit);
    omSetStatBit(handcarHavoc_TrackObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omAddObj(10000, 0, 0, -1, handcarHavoc_StopCheck);
    handcarHavoc_MarkAnim1 = espFileLoad(0x2A0009);
    handcarHavoc_MarkAnim2 = espFileLoad(0x2A000A);
    handcarHavoc_MapAnim = espFileLoad(0x2A0007);
    handcarHavoc_MapGoalAnim = espFileLoad(0x2A0008);
    handcarHavoc_DigitAnim = espFileLoad(0x43);
    handcarHavoc_RecordDigitAnim = espFileLoad(0x43);
    handcarHavoc_SpeedMaxAnim = espFileLoad(0x10016);
    handcarHavoc_SpeedUnitAnim = espFileLoad(0x10015);
    espFilePaletteScale(handcarHavoc_RecordDigitAnim, 0.0f, 1.0f, 0.0f);
    handcarHavoc_SignBrakeAnim = espFileLoad(0x2A0013);
    handcarHavoc_SignRightAnim = espFileLoad(0x2A0011);
    handcarHavoc_SignLeftAnim = espFileLoad(0x2A0012);
    GMesPreload(handcarHavoc_StartText, 1);
    InitFadeIn(0, 16);
}

// Clears the state of the game.
void handcarHavoc_GameInit(omObjData *obj) {
    handcarHavoc_Phase = HANDCAR_INTRO;
    handcarHavoc_ResultObj = NULL;
    handcarHavoc_StartObj = NULL;
    handcarHavoc_StartState = 0;
    handcarHavoc_IsOver = 0;
    handcarHavoc_Winner = -1;
    handcarHavoc_Unused860 = 0;
    handcarHavoc_IsRecord = 0;
    handcarHavoc_SecondTimer = 30;
    handcarHavoc_TimeLeft = 300;
    obj->func = handcarHavoc_GameMain;
}

// Phases of the game: intro, play and result.
void handcarHavoc_GameMain(omObjData *obj) {
    s32 i;

    switch (handcarHavoc_Phase) {
        case HANDCAR_INTRO:
            if (handcarHavoc_StartObj == NULL) {
                handcarHavoc_StartObj = omAddObj(40, 0, 0, -1, handcarHavoc_StartMain);
            }
            break;
        case HANDCAR_PLAY:
            for (i = 0; i < TEAM_MAX; i++) {
                if (((HandcarWork *)handcarHavoc_CarObjs[i]->data)->isGoal == 1) {
                    break;
                }
            }
            if (i != TEAM_MAX) {
                handcarHavoc_Phase = HANDCAR_RESULT;
                handcarHavoc_ResultState = RESULT_GOAL;
                handcarHavoc_Winner = handcarHavoc_WinnerGet();
                handcarHavoc_CarStopStart(handcarHavoc_CarObjs[0]);
                handcarHavoc_CarStopStart(handcarHavoc_CarObjs[1]);
                handcarHavoc_CameraEndStart(handcarHavoc_CarObjs[handcarHavoc_Winner]);
            }
            if (--handcarHavoc_SecondTimer == 0) {
                if (--handcarHavoc_TimeLeft == 0 && handcarHavoc_Phase == HANDCAR_PLAY) {
                    handcarHavoc_Phase = HANDCAR_RESULT;
                    handcarHavoc_ResultState = RESULT_TIME_UP;
                    GMesTimerEnd();
                    handcarHavoc_IsLeaving = 1;
                    for (i = 0; i < TEAM_MAX; i++) {
                        omObjData *car = handcarHavoc_CarObjs[i];

                        if (!(car->work[0] & 2) && !(car->work[0] & 4)) {
                            handcarHavoc_CarStopStart(car);
                        }
                    }
                }
                handcarHavoc_SecondTimer = 30;
            }
            GMesTimerValueSet(handcarHavoc_TimeLeft);
            break;
        case HANDCAR_RESULT:
            if (handcarHavoc_ResultObj == NULL) {
                handcarHavoc_ResultObj = omAddObj(40, 0, 0, -1, handcarHavoc_ResultMain);
            }
            break;
    }
}

// Loads the stage and the paths of the rails.
void handcarHavoc_TrackInit(omObjData *obj) {
    s32 i;

    obj->model[0] = ModelRead3(0x2A0000, 0x689);
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = ModelRead3(0x2A0006, 0x68D);
    Hu3DModelCameraSet(obj->model[2], 1);
    obj->model[3] = Hu3DModelLink(obj->model[2]);
    Hu3DModelCameraSet(obj->model[3], 2);
    handcarHavoc_RailModelMain = ModelRead3(0x2A0004, 0x80D);
    handcarHavoc_RailModelLast = ModelRead3(0x2A0005, 0x80D);
    handcarHavoc_RailMain = HmfModelData[handcarHavoc_RailModelMain].hmf->srcVtx;
    handcarHavoc_RailLast = HmfModelData[handcarHavoc_RailModelLast].hmf->srcVtx;
    handcarHavoc_RailNumMain = HmfModelData[handcarHavoc_RailModelMain].hmf->srcVtxNum;
    handcarHavoc_RailNumLast = HmfModelData[handcarHavoc_RailModelLast].hmf->srcVtxNum;
    handcarHavoc_RailLengthInit();
    for (i = 0; i < TEAM_MAX; i++) {
        handcarHavoc_RailModel[i] = handcarHavoc_RailModelMain;
        handcarHavoc_Rail[i] = handcarHavoc_RailMain;
        handcarHavoc_RailNum[i] = handcarHavoc_RailNumMain;
        handcarHavoc_RailLength[i] = handcarHavoc_RailLengthMain;
    }
    handcarHavoc_MapCreate();
    handcarHavoc_Unused370 = 0;
    omSetObjPrio(obj, 400);
    obj->func = handcarHavoc_TrackMain;
}

// The stage does not change.
void handcarHavoc_TrackMain(omObjData *obj) {
}

// Adds the display of the way in the middle of the screen.
void handcarHavoc_MapCreate(void) {
    s32 i;
    u16 spr;

    for (i = 0; i < 16; i++) {
        spr = InitEspriteSlot(handcarHavoc_MapAnim, 0, 1);
        espAttrSet(spr, 8);
        espPosSet(spr, 160, i * 16);
        espDispOn(spr);
    }
    spr = InitEspriteSlot(handcarHavoc_MapGoalAnim, 0, 1);
    espAttrSet(spr, 8);
    espPosSet(spr, 160, 24);
    espDispOn(spr);
}

// Sets up the car of the first team.
void handcarHavoc_Car1Init(omObjData *obj) {
    handcarHavoc_CarInit(obj, 0, 9870.0f, 0.0f, 12375.0f);
}

// Sets up the car of the second team.
void handcarHavoc_Car2Init(omObjData *obj) {
    handcarHavoc_CarInit(obj, 1, 9870.0f, 0.0f, 12375.0f);
}

// Loads a car and its two players.
void handcarHavoc_CarInit(omObjData *obj, u16 team, f32 x, f32 y, f32 z) {
    Vec pos;
    Vec rot;
    HandcarWork *car;
    s32 i;
    s32 file;
    u8 character;
    u16 no = 0;
    u16 cpuNum;
    u16 camera = (team == 0) ? 1 : 2;

    car = obj->data = HuMemAllocTag(sizeof(HandcarWork), HEAP_TAG);
    car->lastPoint = 423;
    car->team = team;
    car->leanTarget = 0.0f;
    car->lean = 0.0f;
    car->tilt = 0.0f;
    car->unk00 = 0.0f;
    car->pump = 0.0f;
    car->railPoint[0] = car->railPoint[1] = 0;
    car->distance = 0.0f;
    car->isGoal = 0;
    car->isRunSe = 0;
    car->isSparkSe = 0;
    car->sparkNum[0][0] = 0;
    car->sparkNum[0][1] = 0;
    car->sparkNum[1][0] = 0;
    car->sparkNum[1][1] = 0;
    car->isBraking = 0;
    car->unk80 = car->tiltTime = car->levelTime = 0.0f;
    car->comLeanTime[0] = car->comLeanTime[1] = 0;
    car->comStick[0] = car->comStick[1] = 0;
    car->comBrakeTime[0] = car->comBrakeTime[1] = 0;
    car->comPumpWait[0] = car->comPumpWait[1] = 0;
    car->unk9E = 0;
    car->isCourseSet = 0;
    car->isSpark1 = car->isSpark2 = 0;
    car->rumbleTime = 0;
    obj->work[0] = 1;
    obj->work[1] = 0;
    car->isSignOff = 0;
    car->signTime = 0;
    car->markSpr = InitEspriteSlot((team == 0) ? handcarHavoc_MarkAnim1 : handcarHavoc_MarkAnim2, 0, 1);
    espAttrSet(car->markSpr, 8);
    espDispOn(car->markSpr);
    Hu3DMatColScale = 1.3f;
    if (team == 0) {
        obj->model[0] = ModelRead3(0x2A0002, 0xA99);
        obj->model[1] = ModelRead3(0x2A0001, 0x20A99);
        obj->model[5] = ModelRead2(0xD, 0xA89);
        obj->model[6] = Hu3DModelLink(handcarHavoc_CarObjs[0]->model[5]);
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        ModelRead3(0x2A0003, 0x2068D);
        obj->model[2] = ModelRead3(0x2A0001, 0x20A8D);
        Hu3DModelTexReplace(obj->model[2], "130mt00_DEF", "130mt04_DEF");
        Hu3DModelRemakeStatic(obj->model[2]);
        Hu3DModelDynamicFree(obj->model[2]);
    } else {
        obj->model[0] = Hu3DModelLink(handcarHavoc_CarObjs[0]->model[0]);
        obj->model[1] = Hu3DModelLink(handcarHavoc_CarObjs[0]->model[1]);
        obj->model[5] = Hu3DModelLink(handcarHavoc_CarObjs[0]->model[5]);
        obj->model[6] = Hu3DModelLink(handcarHavoc_CarObjs[0]->model[5]);
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        obj->model[2] = Hu3DModelLink(handcarHavoc_CarObjs[0]->model[2]);
    }
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelCameraSet(obj->model[0], camera);
    Hu3DModelCameraSet(obj->model[1], camera);
    Hu3DModelCameraSet(obj->model[2], camera);
    Hu3DModelCameraSet(obj->model[5], camera);
    Hu3DModelCameraSet(obj->model[6], camera);
    car->speed = 0.0f;
    car->maxSpeed = MAX_SPEED;
    car->motionDir[0] = car->motionDir[1] = 0;
    cpuNum = 0;
    if (handcarHavoc_IsCoaster != 0) {
        for (i = 0; i < 4; i++) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                if (gPlayers[i].group == team) {
                    gPlayers[i].cpu_difficulty = 1;
                } else {
                    gPlayers[i].cpu_difficulty = coasterWork.difficulty;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == team) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                switch (gPlayers[i].cpu_difficulty) {
                    case 0:
                        car->maxSpeed -= KMPH(4.0);
                        break;
                    case 1:
                        car->maxSpeed -= KMPH(3.0);
                        break;
                    case 2:
                        car->maxSpeed -= KMPH(2.0);
                        break;
                    case 3:
                        car->maxSpeed -= KMPH(1.0);
                        break;
                }
                cpuNum++;
            }
            car->playerNo[no] = i;
            character = gPlayers[i].character;
            file = CharFileNoTbl[character].motionDir;
            obj->model[no + 3] = ModelRead3(file | CharFileNoTbl[character].model[0], 0xA99);
            MotionRead(obj, no + 1, file | 0x15);
            MotionRead(obj, no + 5, file);
            MotionRead(obj, no + 9, file | 1);
            MotionRead(obj, no + 7, file | 4);
            if (rand8() & 1) {
                MotionRead(obj, no + 11, file | 0x4E);
                car->winMotion[no] = file | 0x4E;
            } else {
                MotionRead(obj, no + 11, file | 0x4F);
                car->winMotion[no] = file | 0x4F;
            }
            if (rand8() & 1) {
                MotionRead(obj, no + 13, file | 0x55);
                car->loseMotion[no] = file | 0x55;
            } else {
                MotionRead(obj, no + 13, file | 0x56);
                car->loseMotion[no] = file | 0x56;
            }
            Hu3DMotionCopy(obj->model[no + 3], obj->motion[no + 1]);
            Hu3DMotionAttrChange(obj->model[no + 3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            car->riderSpr[no] = InitEspriteSlot(espFileLoad(handcarHavoc_RiderSpriteFiles[character]), 0, 1);
            espDispOn(car->riderSpr[no]);
            car->riderOfs[no] = handcarHavoc_RiderOffset[gPlayers[i].character];
            if (no == 0) {
                car->motionDir[3] = 1;
                espAttrSet(car->riderSpr[0], 8);
            } else {
                car->motionDir[no + 3] = 0;
                espAttrSet(car->riderSpr[no], 8);
                car->riderOfs[no] = -car->riderOfs[no];
            }
            Hu3DModelCameraSet(obj->model[no + 3], camera);
            no++;
        }
    }
    if (cpuNum < 2) {
        car->maxSpeed = MAX_SPEED;
        car->isAllCpu = 0;
    } else {
        car->isAllCpu = 1;
    }
    handcarHavoc_RailCenterGet(car->team, car->railPoint[1], &pos);
    omSetTra(obj, pos.x, pos.y, pos.z);
    rot.x = 0.0f;
    rot.y = 90.0f;
    rot.z = 0.0f;
    for (i = 0; i < 2; i++) {
        car->railPos[i] = handcarHavoc_RailPointDistGet(car->team, sindf(rot.y) * handcarHavoc_AxleOffset[i] + obj->trans.x, obj->trans.y,
                                        cosdf(rot.y) * handcarHavoc_AxleOffset[i] + obj->trans.z, car->railPoint[i]);
    }
    handcarHavoc_RailLength[car->team] -= car->railPos[0];
    handcarHavoc_CarRailPosGet(obj, &rot, &pos);
    car->oldRot[0] = car->rot[0] = rot.x;
    car->oldRot[1] = car->rot[1] = rot.y;
    car->oldRot[2] = car->rot[2] = rot.z;
    omSetTra(obj, pos.x, pos.y, pos.z);
    handcarHavoc_CarModelSet(obj);
    car->oldDir[0] = car->dir[0];
    car->oldDir[1] = car->dir[1];
    car->oldDir[2] = car->dir[2];
    handcarHavoc_CarMotionMain(obj);
    handcarHavoc_CarMarkSet(obj);
    handcarHavoc_SparkInit(team);
    Hu3DMatColScale = 1.0f;
    obj->func = handcarHavoc_CarMain;
}

// One step of a car: pads, pumping, leaning, rails and sound.
void handcarHavoc_CarMain(omObjData *obj) {
    Vec rot;
    Vec pos;
    HandcarPad pads[2];
    HandcarWork *car = obj->data;
    u16 team = car->team;
    u16 zone = ZONE_RAIL;
    u16 point;
    s16 i;

    if (handcarHavoc_Phase != HANDCAR_INTRO) {
        if (handcarHavoc_Phase == HANDCAR_PLAY) {
            point = car->railPoint[0];
            if (handcarHavoc_RailModel[car->team] == handcarHavoc_RailModelMain) {
                if (point >= 116 && point <= 130) {
                    zone = ZONE_JUMP;
                } else if (point >= 193 && point <= 207) {
                    zone = ZONE_LAND;
                }
            }
            for (i = 0; i < 2; i++) {
                u16 port = gPlayers[car->playerNo[i]].port;

                if (!(gPlayers[car->playerNo[i]].flags & PLAYER_IS_CPU)) {
                    pads[i].stickX = HuPadStkX[port];
                    pads[i].stickY = HuPadStkY[port];
                    pads[i].press = HuPadBtnDown[port];
                    pads[i].hold = HuPadBtn[port];
                } else {
                    handcarHavoc_ComMain(obj, &pads[i], i);
                }
            }
            car->leanTarget = 0.0f;
            for (i = 0; i < 2; i++) {
                if ((pads[i].press & PAD_PUMP) && zone == ZONE_RAIL) {
                    car->pump += 0.3f;
                    if (car->pump > 5.0f) {
                        car->pump = 5.0f;
                    }
                    car->speed -= 3.7f;
                }
                car->leanTarget += handcarHavoc_LeanGet(pads[i].stickX);
            }
            if (zone == ZONE_RAIL) {
                f32 friction;

                car->speed += -car->dir[1] * 5.0f;
                friction = 0.2f;
                if (car->speed < 0.0f) {
                    car->speed += friction;
                    if (car->speed > 0.0f) {
                        car->speed = 0.0f;
                    }
                } else {
                    car->speed -= friction;
                    if (car->speed < 0.0f) {
                        car->speed = 0.0f;
                    }
                }
            } else if (zone == ZONE_LAND) {
                car->speed -= handcarHavoc_LandBoost[car->team];
                handcarHavoc_LandBoost[car->team] *= handcarHavoc_LandBoost[car->team];
            }
            car->isBraking = 0;
            for (i = 0; i < 2; i++) {
                if (pads[i].hold & PAD_BRAKE) {
                    if (zone == ZONE_RAIL && car->railPoint[0] != 115) {
                        car->speed *= 0.97f;
                    }
                    car->isBraking = 1;
                }
            }
        }
        if (car->speed > car->maxSpeed) {
            car->speed = car->maxSpeed;
        }
        if (car->speed < -car->maxSpeed) {
            car->speed = -car->maxSpeed;
        }
        if (car->speed != 0.0f && car->isRunSe == 0) {
            car->runSe = HuAudFXPlayPlayerChecked(team + 0x204, team);
            car->isRunSe = 1;
        }
        if (car->isRunSe == 1) {
            HuAudFXPitchSet(car->runSe, (s16)(__builtin_fabs(car->speed) * (400.0f / MAX_SPEED)));
            if (__builtin_fabs(car->speed) <= 0.5) {
                HuAudFXPitchSet(car->runSe, 0);
                HuAudFXStop(car->runSe);
                car->isRunSe = 0;
            }
        }
        if (handcarHavoc_CarRailMove(obj) == 1 && handcarHavoc_Phase != HANDCAR_RESULT) {
            car->isGoal = 1;
        }
        handcarHavoc_CarRailPosGet(obj, &rot, &pos);
        car->rot[0] = rot.x;
        car->rot[1] = rot.y;
        car->rot[2] = rot.z;
        WRAP_ANGLE(car->rot[0]);
        WRAP_ANGLE(car->rot[1]);
        WRAP_ANGLE(car->rot[2]);
        if (handcarHavoc_RailModel[car->team] == handcarHavoc_RailModelMain) {
            point = car->railPoint[0];
            if (point >= 131 && car->isSpark1 == 0) {
                handcarHavoc_CarSparkAdd(obj, 0);
                handcarHavoc_CarSparkAdd(obj, 1);
                HuAudFXPlay(car->team + 0x208);
                handcarHavoc_SignShow(handcarHavoc_SignObjs[car->team], 1, 45, 1, 6);
                car->isSpark1 = 1;
            } else if (point >= 208 && car->isSpark2 == 0) {
                handcarHavoc_CarSparkAdd(obj, 0);
                handcarHavoc_CarSparkAdd(obj, 1);
                HuAudFXPlay(car->team + 0x208);
                car->isSpark2 = 1;
            }
        }
        if (car->lean > car->leanTarget) {
            car->lean -= 2.0f;
            if (car->lean < car->leanTarget) {
                car->lean = car->leanTarget;
            }
        } else if (car->lean < car->leanTarget) {
            car->lean += 2.0f;
            if (car->lean > car->leanTarget) {
                car->lean = car->leanTarget;
            }
        }
        handcarHavoc_CarTiltMain(obj);
        omSetTra(obj, pos.x, pos.y, pos.z);
        handcarHavoc_CarModelSet(obj);
        handcarHavoc_CarMarkSet(obj);
        handcarHavoc_CarMotionMain(obj);
        if (car->pump >= 0.1f) {
            car->pump -= 0.06f;
        } else {
            car->pump = 0.0f;
        }
        for (i = 0; i < 3; i++) {
            car->oldDir[i] = car->dir[i];
            car->oldRot[i] = car->rot[i];
        }
        handcarHavoc_SparkMain(car);
        if (car->railPoint[0] >= 110 && car->railPoint[0] <= 115) {
            if (handcarHavoc_SignNoGet(handcarHavoc_SignObjs[car->team]) != 0) {
                handcarHavoc_SignShow(handcarHavoc_SignObjs[car->team], 0, 2, 6, 6);
            } else {
                f32 interval;

                handcarHavoc_SignWaitSet(handcarHavoc_SignObjs[car->team], 2);
                interval = handcarHavoc_RailPointDistGet(car->team, obj->trans.x, obj->trans.y, obj->trans.z, 115) / 400.0f;
                if (interval < 4.0f) {
                    interval = 4.0f;
                }
                if (++car->signTime >= interval) {
                    HandcarSign *sign;

                    car->signTime = 0;
                    car->isSignOff ^= 1;
                    sign = handcarHavoc_SignObjs[car->team]->data;
                    if (car->isSignOff == 1) {
                        espDispOff(sign->spr[sign->no]);
                    } else {
                        espDispOn(sign->spr[sign->no]);
                    }
                }
            }
        }
        if (handcarHavoc_RailModel[car->team] == handcarHavoc_RailModelLast && car->railPoint[0] >= 120 && obj->work[1] == 0) {
            obj->work[1] = 1;
            handcarHavoc_SignShow(handcarHavoc_SignObjs[car->team], 2, 45, 1, 1);
        }
    }
}

// Tilts a car that is too fast in a curve; it loses half of its speed in every step while it tilts far.
void handcarHavoc_CarTiltMain(omObjData *obj) {
    HandcarWork *car = obj->data;
    f32 step;

    if (car->tilt != 0.0f) {
        step = car->leanTarget * 0.021f;
        if (car->tilt < 0.0f) {
            if (step > 0.0f) {
                car->tilt += step;
                if (car->tilt > 0.0f) {
                    car->tilt = 0.0f;
                }
            }
        } else if (step < 0.0f) {
            car->tilt += step;
            if (car->tilt < 0.0f) {
                car->tilt = 0.0f;
            }
        }
    }
    switch (handcarHavoc_CarTurnGet(obj)) {
        case 0:
            obj->work[0] &= ~(CAR_TILTING | CAR_LEVEL | CAR_TILT_RIGHT | CAR_TILT_LEFT);
            if (car->tilt > 0.0f) {
                car->tilt -= 2.0f;
                if (car->tilt < 0.0f) {
                    car->tilt = 0.0f;
                }
            } else {
                car->tilt += 2.0f;
                if (car->tilt > 0.0f) {
                    car->tilt = 0.0f;
                }
            }
            if (car->tiltTime != 0.0f) {
                car->tiltTime -= 1.0f;
            }
            if (car->levelTime != 0.0f) {
                car->levelTime -= 1.0f;
            }
            car->rumbleTime = 0;
            break;
        case 1:
            obj->work[0] |= CAR_TILTING;
            if (__builtin_fabs(car->tilt) >= 21.0) {
                car->tiltTime += 1.0f;
                car->speed *= 0.5f;
            } else {
                car->tiltTime = 0.0f;
            }
            if (car->rumbleTime == 0) {
                omVibrate(car->playerNo[0], 3, 4, 7);
                omVibrate(car->playerNo[1], 3, 4, 7);
                car->rumbleTime++;
            } else {
                car->rumbleTime++;
                if (car->rumbleTime >= 7) {
                    car->rumbleTime = 0;
                }
            }
            if (obj->work[0] & CAR_TILT_RIGHT) {
                car->tilt += 1.25f;
                if (car->tilt >= 25.0f) {
                    car->tilt = 25.0f;
                }
            } else {
                car->tilt -= 1.25f;
                if (car->tilt <= -25.0f) {
                    car->tilt = -25.0f;
                }
            }
            if (car->tiltTime >= 15.0f) {
                car->tiltTime = 15.0f;
            }
            break;
        case 2:
            car->rumbleTime = 0;
            obj->work[0] |= CAR_LEVEL;
            car->levelTime += 1.0f;
            if (car->levelTime >= 15.0f) {
                car->levelTime = 0.0f;
            }
            break;
    }
}

// 1 when a car is too fast for the curve that it is in, also sets the side that it tilts to. It never returns the 2
// that handcarHavoc_CarTiltMain has a case for.
u16 handcarHavoc_CarTurnGet(omObjData *obj) {
    HandcarWork *car = obj->data;
    f32 turn;
    f32 curve;
    f32 lean;

    if (car->speed == 0.0f) {
        return 0;
    }
    if (car->oldRot[1] == car->rot[1]) {
        return 0;
    }
    turn = car->oldRot[1] - car->rot[1];
    if (__builtin_fabs(turn) > 180.0) {
        if (turn < 0.0f) {
            turn += 360.0f;
        } else {
            turn -= 360.0f;
        }
    }
    if (car->speed > 0.0f) {
        turn = -turn;
    }
    curve = __builtin_fabsf(turn);
    if (curve < 0.7f) {
        return 0;
    }
    if (turn > 0.0f) {
        lean = car->lean * 0.55f;
        curve += lean;
    } else {
        lean = -car->lean * 0.55f;
        curve += lean;
    }
    curve *= 10.0f;
    if (curve + __builtin_fabs(car->speed) < KMPH(110.0f)) {
        return 0;
    }
    if (turn > 0.0f) {
        handcarHavoc_CarSparkAdd(obj, 0);
        obj->work[0] = (obj->work[0] | CAR_TILT_RIGHT) & ~CAR_TILT_LEFT;
    } else {
        handcarHavoc_CarSparkAdd(obj, 1);
        obj->work[0] = (obj->work[0] | CAR_TILT_LEFT) & ~CAR_TILT_RIGHT;
    }
    return 1;
}

// Places the models of a car and its players.
void handcarHavoc_CarModelSet(omObjData *obj) {
    HandcarWork *car = obj->data;
    Vec pos;
    f32 tiltX = sindf(car->rot[1]) * car->tilt;
    f32 tiltZ = cosdf(car->rot[1]) * car->tilt;
    f32 leanX = sindf(car->rot[1]) * car->lean + tiltX;
    f32 leanZ = cosdf(car->rot[1]) * car->lean + tiltZ;
    f32 height = __builtin_fabs(sindf(car->tilt)) * 75.0;

    omSetTra(obj, obj->trans.x, height + obj->trans.y, obj->trans.z);
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, car->rot[1], 0.0f);
    omSetRot(obj, tiltX + car->rot[0], 0.0f, tiltZ + car->rot[2]);
    if (car->isBraking == 0) {
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx, 0.0f, car->rot[1], 0.0f);
        Hu3DModelRotSet(obj->model[1], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    } else {
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
        HuMtxRotXYZF(HmfModelData[obj->model[2]].mtx, 0.0f, car->rot[1], 0.0f);
        Hu3DModelRotSet(obj->model[2], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    }
    handcarHavoc_RiderPosGet(obj, 0, &pos);
    Hu3DModelPosSet(obj->model[3], pos.x, pos.y, pos.z);
    HuMtxRotXYZF(HmfModelData[obj->model[3]].mtx, 0.0f, car->rot[1] + 180.0f, 0.0f);
    Hu3DModelRotSet(obj->model[3], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    Hu3DModelPosSet(obj->model[5], pos.x, pos.y, pos.z);
    Hu3DModelRotSet(obj->model[5], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    handcarHavoc_RiderPosGet(obj, 1, &pos);
    Hu3DModelPosSet(obj->model[4], pos.x, pos.y, pos.z);
    HuMtxRotXYZF(HmfModelData[obj->model[4]].mtx, 0.0f, car->rot[1], 0.0f);
    Hu3DModelRotSet(obj->model[4], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    Hu3DModelPosSet(obj->model[6], pos.x, pos.y, pos.z);
    Hu3DModelRotSet(obj->model[6], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
}

// How far a player leans, from the stick.
f32 handcarHavoc_LeanGet(s8 stick) {
    f32 lean = (stick < 0.0f) ? 1.0f : -1.0f;

    stick = __builtin_fabs(stick);
    if (stick == 0.0f) {
        lean *= 0.0f;
    } else {
        lean *= (stick >= 70) ? 9.0f : 4.5f;
    }
    return lean;
}

// Lets a car stop after the end.
void handcarHavoc_CarStopStart(omObjData *obj) {
    HandcarWork *car = obj->data;

    if (!(obj->work[0] & 2) && !(obj->work[0] & 4)) {
        if (__builtin_fabs(car->speed) < 60.0 && car->team == handcarHavoc_Winner) {
            car->speed = -60.0f;
        }
        car->brake = __builtin_fabs(car->speed) / 30.0;
        car->stopTime = 30;
        car->leanTarget = 0.0f;
        if (car->team == handcarHavoc_Winner && car->speed > KMPH(-50.0f)) {
            car->speed = KMPH(-50.0f);
        }
        obj->func = handcarHavoc_CarStopMain;
    }
}

// A car brakes until it stands.
void handcarHavoc_CarStopMain(omObjData *obj) {
    Vec pos;
    Vec rot;
    HandcarWork *car = obj->data;
    f32 brake;
    s32 i;

    if (car->speed != 0.0f) {
        if (__builtin_fabs(car->speed) >= KMPH(110.0f)) {
            brake = car->brake * 1.9f;
        } else {
            brake = car->brake;
        }
        if (car->speed < 0.0f) {
            car->speed += brake;
            if (car->speed >= 0.0f) {
                car->speed = 0.0f;
            }
        } else {
            car->speed -= brake;
            if (car->speed <= 0.0f) {
                car->speed = 0.0f;
            }
        }
    }
    handcarHavoc_CarRailMove(obj);
    if (car->speed != 0.0f && car->isRunSe == 0) {
        car->runSe = HuAudFXPlayPlayerChecked(car->team + 0x204, car->team);
        car->isRunSe = 1;
    }
    if (car->isRunSe == 1) {
        HuAudFXPitchSet(car->runSe, (s16)(__builtin_fabs(car->speed) * (400.0f / MAX_SPEED)));
        if (__builtin_fabs(car->speed) <= 0.5) {
            HuAudFXPitchSet(car->runSe, 0);
            HuAudFXStop(car->runSe);
            car->isRunSe = 0;
        }
    }
    handcarHavoc_CarRailPosGet(obj, &rot, &pos);
    car->rot[0] = rot.x;
    car->rot[1] = rot.y;
    car->rot[2] = rot.z;
    WRAP_ANGLE(car->rot[0]);
    WRAP_ANGLE(car->rot[1]);
    WRAP_ANGLE(car->rot[2]);
    if (car->lean > car->leanTarget) {
        car->lean -= 2.0f;
        if (car->lean < car->leanTarget) {
            car->lean = car->leanTarget;
        }
    } else if (car->lean < car->leanTarget) {
        car->lean += 2.0f;
        if (car->lean > car->leanTarget) {
            car->lean = car->leanTarget;
        }
    }
    if (car->tilt > 0.0f) {
        car->tilt -= 4.0f;
        if (car->tilt < 0.0f) {
            car->tilt = 0.0f;
        }
    } else {
        car->tilt += 4.0f;
        if (car->tilt > 0.0f) {
            car->tilt = 0.0f;
        }
    }
    omSetTra(obj, pos.x, pos.y, pos.z);
    handcarHavoc_CarModelSet(obj);
    handcarHavoc_SparkMain(car);
    handcarHavoc_CarMarkSet(obj);
    for (i = 0; i < 3; i++) {
        car->oldDir[i] = car->dir[i];
        car->oldRot[i] = car->rot[i];
    }
    if (--car->stopTime == 0) {
        car->speed = 0.0f;
        if (car->isRunSe == 1) {
            HuAudFXPitchSet(car->runSe, 0);
            HuAudFXStop(car->runSe);
            car->isRunSe = 0;
        }
        if (handcarHavoc_IsCoaster == 0) {
            if (car->team == handcarHavoc_Winner) {
                for (i = 0; i < 2; i++) {
                    Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 9]), 0, 20, 0);
                    Hu3DMotionAttrChange(obj->model[i + 3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                }
                obj->func = handcarHavoc_CarJumpMain;
            } else {
                obj->func = NULL;
            }
        } else {
            obj->func = NULL;
            if ((handcarHavoc_ResultState < RESULT_FINISH || handcarHavoc_ResultState > RESULT_FINISH_END) && handcarHavoc_ResultState != RESULT_DRAW) {
                handcarHavoc_ResultState = RESULT_STOPPED;
            }
        }
    } else if (car->team == handcarHavoc_Winner && __builtin_fabs(car->speed) > 60.0) {
        handcarHavoc_CarSparkAdd(obj, 0);
        handcarHavoc_CarSparkAdd(obj, 1);
    }
}

// The players jump off a car that stopped: turn, fly and land.
void handcarHavoc_CarJumpMain(omObjData *obj) {
    HandcarWork *car = obj->data;
    f32 angle;
    f32 height;
    s32 i;

    handcarHavoc_SparkMain(car);
    switch (handcarHavoc_JumpState) {
        case JUMP_TURN:
            angle = handcarHavoc_JumpAngle;
            for (i = 0; i < 2; i++) {
                if (i == 0) {
                    angle = -angle;
                }
                HuMtxRotXYZF(HmfModelData[obj->model[i + 3]].mtx, 0.0f, car->rot[1] - angle, 0.0f);
                if (handcarHavoc_JumpAngle >= 90.0f) {
                    handcarHavoc_JumpState = JUMP_FLY;
                    Hu3DMotionCopy(obj->model[i + 3], obj->motion[i + 7]);
                    handcarHavoc_RiderPosGet(obj, i, &handcarHavoc_JumpStart[i]);
                    handcarHavoc_JumpShadowY = handcarHavoc_JumpStart[0].y;
                    handcarHavoc_JumpGoal[i].x = sindf(car->rot[1] - handcarHavoc_JumpAngle) * 300.0f + handcarHavoc_JumpStart[i].x;
                    handcarHavoc_JumpGoal[i].y = obj->trans.y;
                    handcarHavoc_JumpGoal[i].z = cosdf(car->rot[1] - handcarHavoc_JumpAngle) * 300.0f + handcarHavoc_JumpStart[i].z;
                    handcarHavoc_JumpSpeedY[i] = (handcarHavoc_JumpGoal[i].y - handcarHavoc_JumpStart[i].y + 562.5f) / (sindf(70.0f) * 15.0f);
                    handcarHavoc_JumpStepX[i] = sindf(car->rot[1] + 90.0f) * 300.0f / 15.0f;
                    handcarHavoc_JumpStepZ[i] = cosdf(car->rot[1] + 90.0f) * 300.0f / 15.0f;
                    handcarHavoc_JumpTime = 0.0f;
                    handcarHavoc_CameraObjs[car->team]->func = handcarHavoc_CameraEndSlide;
                }
            }
            handcarHavoc_JumpAngle += 9.0f;
            break;
        case JUMP_FLY:
            handcarHavoc_JumpTime += 1.0f;
            for (i = 0; i < 2; i++) {
                height = sindf(70.0f) * handcarHavoc_JumpSpeedY[i] * handcarHavoc_JumpTime - handcarHavoc_JumpTime * 2.5f * handcarHavoc_JumpTime;
                Hu3DModelPosSet(obj->model[i + 3], handcarHavoc_JumpStart[i].x + handcarHavoc_JumpStepX[i] * handcarHavoc_JumpTime,
                                    handcarHavoc_JumpStart[i].y + height, handcarHavoc_JumpStart[i].z + handcarHavoc_JumpStepZ[i] * handcarHavoc_JumpTime);
                if (handcarHavoc_JumpTime > 3.0f) {
                    Hu3DModelPosSet(obj->model[i + 5], handcarHavoc_JumpStart[i].x + handcarHavoc_JumpStepX[i] * handcarHavoc_JumpTime, obj->trans.y,
                                        handcarHavoc_JumpStart[i].z + handcarHavoc_JumpStepZ[i] * handcarHavoc_JumpTime);
                } else {
                    Hu3DModelPosSet(obj->model[i + 5], handcarHavoc_JumpStart[i].x + handcarHavoc_JumpStepX[i] * handcarHavoc_JumpTime, handcarHavoc_JumpShadowY,
                                        handcarHavoc_JumpStart[i].z + handcarHavoc_JumpStepZ[i] * handcarHavoc_JumpTime);
                }
            }
            if (handcarHavoc_JumpTime >= 15.0f) {
                for (i = 0; i < 2; i++) {
                    Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 9]), 0, 20, 0);
                    Hu3DMotionAttrChange(obj->model[i + 3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                }
                handcarHavoc_JumpState = JUMP_TURN_BACK;
                handcarHavoc_JumpAngle = 90.0f;
            }
            break;
        case JUMP_TURN_BACK:
            angle = handcarHavoc_JumpAngle;
            for (i = 0; i < 2; i++) {
                if (i == 0) {
                    angle = -angle;
                }
                HuMtxRotXYZF(HmfModelData[obj->model[i + 3]].mtx, 0.0f, car->rot[1] - angle, 0.0f);
                if (handcarHavoc_JumpAngle >= 180.0f) {
                    Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 5]), 0, 20, 0);
                    Hu3DMotionAttrChange(obj->model[i + 3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    handcarHavoc_ResultState = RESULT_STOPPED;
                    obj->func = NULL;
                }
            }
            handcarHavoc_JumpAngle += 18.0f;
            break;
    }
}

// The players of the winning team cheer.
void handcarHavoc_WinnerPoseStart(omObjData *obj) {
    HandcarWork *car = handcarHavoc_CarObjs[handcarHavoc_Winner]->data;
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 11]), 0, 20, 0);
        CharVoicePlay(car->winMotion[i]);
    }
    obj->func = NULL;
}

// The players of the other team are sad.
void handcarHavoc_LoserPoseStart(omObjData *obj) {
    HandcarWork *car = handcarHavoc_CarObjs[handcarHavoc_Winner ^ 1]->data;
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 13]), 0, 20, 0);
        CharVoicePlay(car->loseMotion[i]);
    }
    obj->func = NULL;
}

// Shows the start text and starts the clock.
void handcarHavoc_StartMain(omObjData *obj) {
    s32 i;

    switch (handcarHavoc_StartState) {
        case 0:
            if (WipeStatGet() == 0) {
                handcarHavoc_StartState = 1;
                GMesCreate(GMES_MES_READY_GO);
            }
            break;
        case 1:
            if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                handcarHavoc_Phase = HANDCAR_PLAY;
                omDelObj(obj);
                handcarHavoc_StartObj = NULL;
                for (i = 0; i < 2; i++) {
                    handcarHavoc_TimeObj->work[i] = 1;
                }
            }
            break;
    }
    if (handcarHavoc_StartWait == 0) {
        PlayMusic(34);
    }
    handcarHavoc_StartWait--;
}

// End of the game: goal, winner, record, coins and exit.
void handcarHavoc_ResultMain(omObjData *obj) {
    s32 players[2];
    HandcarWork *car;

    s32 i;
    s32 j;

    switch (handcarHavoc_ResultState) {
        case RESULT_GOAL:
            handcarHavoc_ResultState = RESULT_BRAKE;
            HuAudSeqFadeOut(180);
            HuAudFXPlay(15);
            GMesCreate((handcarHavoc_IsCoaster == 0) ? GMES_MES_GOAL : GMES_MES_FINISH_A);
            handcarHavoc_SpeedObj->work[0] = 1;
            break;
        case RESULT_STOPPED:
            if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                car = handcarHavoc_CarObjs[handcarHavoc_Winner]->data;
                for (i = 0; i < 2; i++) {
                    players[i] = car->playerNo[i];
                }
                if (handcarHavoc_IsRecord == 1) {
                    GMesPosSet(GMesCreate(GMES_MES_RECORD), 160.0f, 176.0f);
                    if (handcarHavoc_IsCoaster == 1) {
                        handcarHavoc_ResultTimer = 60;
                    } else {
                        handcarHavoc_ResultTimer = 75;
                    }
                } else {
                    handcarHavoc_ResultTimer = 1;
                }
                handcarHavoc_ResultState = RESULT_WINNER;
            }
            break;
        case RESULT_WINNER:
            if (--handcarHavoc_ResultTimer == 0) {
                car = handcarHavoc_CarObjs[handcarHavoc_Winner]->data;
                for (i = 0; i < 2; i++) {
                    players[i] = car->playerNo[i];
                }
                gPlayers[players[0]].coins_mg_bonus += 10;
                gPlayers[players[1]].coins_mg_bonus += 10;
                // Unused in the game: not used, but the ROM still works out this address before it sets the timer.
                car = handcarHavoc_CarObjs[handcarHavoc_Winner ^ 1]->data;
                handcarHavoc_ResultTimer = 135;
                if (handcarHavoc_IsCoaster == 0) {
                    handcarHavoc_CarObjs[handcarHavoc_Winner]->func = handcarHavoc_WinnerPoseStart;
                    handcarHavoc_CarObjs[handcarHavoc_Winner ^ 1]->func = handcarHavoc_LoserPoseStart;
                    GMesCreate(GMES_MES_WINNERS_2, gPlayers[players[0]].character, gPlayers[players[1]].character);
                    PlayMusic((handcarHavoc_IsRecord == 1) ? 85 : 82);
                    handcarHavoc_ResultState = RESULT_END;
                } else {
                    if (handcarHavoc_IsRecord == 1) {
                        handcarHavoc_ResultTimer = 1;
                    } else {
                        handcarHavoc_ResultTimer = 60;
                    }
                    handcarHavoc_ResultState = RESULT_FINISH_END;
                }
            }
            break;
        case RESULT_DRAW_WAIT:
            if (GMesStatGet() & 2) {
                PlayMusic(87);
                handcarHavoc_ResultState = RESULT_END;
            }
            break;
        case RESULT_TIME_UP_WAIT:
            if (GMesStatGet() & 2) {
                handcarHavoc_ResultState = RESULT_DRAW;
            }
            break;
        case RESULT_LEAVE:
            if (WipeStatGet() == 0) {
                handcarHavoc_IsOver = 1;
            }
            break;
        case RESULT_DRAW:
            if (handcarHavoc_IsCoaster == 0) {
                GMesCreate(GMES_MES_DRAW);
                PlayMusic(87);
                handcarHavoc_ResultTimer = 120;
                handcarHavoc_ResultState = RESULT_DRAW_WAIT;
                for (i = 0; i < TEAM_MAX; i++) {
                    car = handcarHavoc_CarObjs[i]->data;
                    for (j = 0; j < 2; j++) {
                        Hu3DMotionShiftSet(handcarHavoc_CarObjs[i]->model[j + 3], Hu3DModelMotionGet(handcarHavoc_CarObjs[i]->motion[j + 13]), 0, 20, 0);
                        CharVoicePlay(car->loseMotion[j]);
                    }
                    handcarHavoc_CarObjs[i]->func = NULL;
                }
            } else {
                GMesCreate(GMES_MES_FINISH_A);
                handcarHavoc_ResultTimer = 60;
                handcarHavoc_ResultState = RESULT_FINISH_END;
            }
            break;
        case RESULT_TIME_UP:
            HuAudSeqFadeOut(180);
            if (handcarHavoc_IsCoaster == 0) {
                GMesCreate(GMES_MES_TIME_UP);
                handcarHavoc_ResultTimer = 90;
                handcarHavoc_ResultState = RESULT_TIME_UP_WAIT;
            } else {
                GMesCreate(GMES_MES_FINISH_A);
                handcarHavoc_ResultTimer = 60;
                handcarHavoc_ResultState = RESULT_FINISH_END;
            }
            break;
        case RESULT_FINISH:
            GMesCreate(GMES_MES_FINISH_A);
            handcarHavoc_ResultTimer = 105;
            handcarHavoc_ResultState = RESULT_FINISH_END;
            break;
        case RESULT_END:
        case RESULT_FINISH_END:
            if (--handcarHavoc_ResultTimer == 0) {
                handcarHavoc_IsOver = 1;
            }
            break;
    }
}

// Works out the lengths of both paths.
void handcarHavoc_RailLengthInit(void) {
    s32 i;

    handcarHavoc_RailLengthMain = 0.0f;
    handcarHavoc_RailLengthLast = 0.0f;
    handcarHavoc_RailModel[0] = handcarHavoc_RailModelMain;
    handcarHavoc_Rail[0] = handcarHavoc_RailMain;
    handcarHavoc_RailNum[0] = handcarHavoc_RailNumMain;
    for (i = 0; i < handcarHavoc_RailNumMain - 1; i++) {
        handcarHavoc_RailLengthMain += handcarHavoc_RailPointLengthGet(0, i);
    }
    handcarHavoc_RailModel[0] = handcarHavoc_RailModelLast;
    handcarHavoc_Rail[0] = handcarHavoc_RailLast;
    handcarHavoc_RailNum[0] = handcarHavoc_RailNumLast;
    for (i = 0; i < handcarHavoc_RailNumLast - 1; i++) {
        handcarHavoc_RailLengthLast += handcarHavoc_RailPointLengthGet(0, i);
    }
}

// The middle between a point of the rails and the next one.
void handcarHavoc_RailCenterGet(u16 team, u16 point, Vec *center) {
    Vec from;
    Vec to;
    RailPoint *rail;
    RailPoint *next;

    rail = &handcarHavoc_Rail[team][point];
    from.x = rail->x;
    from.y = rail->y;
    from.z = rail->z;
    next = &handcarHavoc_Rail[team][(u16)(point + 1)];
    to.x = next->x;
    to.y = next->y;
    to.z = next->z;
    center->x = (from.x + to.x) * 0.5f;
    center->y = (from.y + to.y) * 0.5f;
    center->z = (from.z + to.z) * 0.5f;
}

// Distance from a point of the rails to the next one.
f32 handcarHavoc_RailPointLengthGet(u16 team, u16 point) {
    Vec from;
    Vec to;
    RailPoint *rail;
    RailPoint *next;

    rail = &handcarHavoc_Rail[team][point];
    from.x = rail->x;
    from.y = rail->y;
    from.z = rail->z;
    next = &handcarHavoc_Rail[team][(u16)(point + 1)];
    to.x = next->x;
    to.y = next->y;
    to.z = next->z;
    return kmc_sqrtf((to.x - from.x) * (to.x - from.x) + (to.y - from.y) * (to.y - from.y) +
                               (to.z - from.z) * (to.z - from.z));
}

// Distance from a position to a point of the rails.
f32 handcarHavoc_RailPointDistGet(u16 team, f32 x, f32 y, f32 z, u16 point) {
    Vec pos;
    RailPoint *rail = &handcarHavoc_Rail[team][point];

    pos.x = rail->x;
    pos.y = rail->y;
    pos.z = rail->z;
    return kmc_sqrtf((pos.x - x) * (pos.x - x) + (pos.y - y) * (pos.y - y) + (pos.z - z) * (pos.z - z));
}

// Direction from a point of the rails to the next one.
void handcarHavoc_RailDirGet(u16 team, u16 point, Vec *dir) {
    Vec from;
    Vec to;
    RailPoint *rail;
    RailPoint *next;
    f32 length;

    rail = &handcarHavoc_Rail[team][point];
    from.x = rail->x;
    from.y = rail->y;
    from.z = rail->z;
    next = &handcarHavoc_Rail[team][(u16)(point + 1)];
    to.x = next->x;
    to.y = next->y;
    to.z = next->z;
    length = handcarHavoc_RailPointLengthGet(team, point);
    dir->x = (to.x - from.x) / length;
    dir->y = (to.y - from.y) / length;
    dir->z = (to.z - from.z) / length;
}

// Position and rotation of a car from the places of its axles on the rails.
void handcarHavoc_CarRailPosGet(omObjData *obj, Vec *rot, Vec *center) {
    f32 pos[3][3];
    Vec start;
    HandcarWork *car = obj->data;
    s32 i;
    f32 dist;
    f32 pitch;

    for (i = 0; i < 2; i++) {
        u16 point = car->railPoint[i];
        u16 team = car->team;
        RailPoint *rail = &handcarHavoc_Rail[team][point];
        Vec *p;

        start.x = rail->x;
        start.y = rail->y;
        start.z = rail->z;

        p = (Vec *)pos + i;
        handcarHavoc_RailDirGet(car->team, point, p);
        dist = car->railPos[i];
        p->x = dist * p->x + start.x;
        p->y = dist * p->y + start.y;
        p->z = dist * p->z + start.z;
    }
    for (i = 0; i < 3; i++) {
        car->dir[i] = pos[2][i] = (pos[1][i] - pos[0][i]) / 400.0f;
        ((f32 *)center)[i] = (pos[1][i] + pos[0][i]) / 2.0f;
    }
    rot->y = atan2df(pos[2][0], pos[2][2]);
    pitch = handcarHavoc_Asin(pos[2][1]);
    rot->x = pitch * -pos[2][2];
    rot->z = pitch * pos[2][0];
}

// Moves both axles of a car along the rails; 1 when it reaches the goal.
u16 handcarHavoc_CarRailMove(omObjData *obj) {
    Vec pos;
    Vec start;
    f32 oldRailPos[2];
    u16 oldRailPoint[2];
    HandcarWork *car = obj->data;
    f32 speed = car->speed;
    RailPoint *rail;
    RailPoint *nextRail;
    RailPoint *prevRail;
    f32 oldDistance;
    f32 length;
    u16 isGoal = 0;
    s32 i;

    if (speed == 0.0f) {
        return 0;
    }
    do {
        oldDistance = car->distance;
        car->distance = oldDistance - speed;
        for (i = 0; i < 2; i++) {
            oldRailPoint[i] = car->railPoint[i];
            oldRailPos[i] = car->railPos[i];
            car->railPos[i] -= speed;
            handcarHavoc_RailDirGet(car->team, car->railPoint[i], &pos);
            rail = &handcarHavoc_Rail[car->team][car->railPoint[i]];
            start.x = rail->x;
            start.y = rail->y;
            start.z = rail->z;
            pos.x = pos.x * car->railPos[i] + start.x;
            pos.y = pos.y * car->railPos[i] + start.y;
            pos.z = pos.z * car->railPos[i] + start.z;
            if (speed < 0.0f) {
                length = handcarHavoc_RailPointLengthGet(car->team, car->railPoint[i]);
                while (car->railPos[i] > length) {
                    car->railPoint[i]++;
                    car->railPos[i] -= length;
                    length = handcarHavoc_RailPointLengthGet(car->team, car->railPoint[i]);
                    handcarHavoc_RailDirGet(car->team, car->railPoint[i], &pos);
                    nextRail = &handcarHavoc_Rail[car->team][car->railPoint[i]];
                    start.x = nextRail->x;
                    start.y = nextRail->y;
                    start.z = nextRail->z;
                    pos.x = pos.x * car->railPos[i] + start.x;
                    pos.y = pos.y * car->railPos[i] + start.y;
                    pos.z = pos.z * car->railPos[i] + start.z;
                }
            } else {
                length = handcarHavoc_RailPointLengthGet(car->team, car->railPoint[i] - 1);
                while (car->railPos[i] < 0.0f) {
                    car->railPoint[i]--;
                    car->railPos[i] = length + car->railPos[i];
                    length = handcarHavoc_RailPointLengthGet(car->team, car->railPoint[i]);
                    handcarHavoc_RailDirGet(car->team, car->railPoint[i], &pos);
                    prevRail = &handcarHavoc_Rail[car->team][car->railPoint[i]];
                    start.x = prevRail->x;
                    start.y = prevRail->y;
                    start.z = prevRail->z;
                    pos.x = pos.x * car->railPos[i] + start.x;
                    pos.y = pos.y * car->railPos[i] + start.y;
                    pos.z = pos.z * car->railPos[i] + start.z;
                }
            }
        }
        if (car->railPoint[0] >= 115) {
            if (car->isCourseSet == 0) {
                car->isCourseSet = 1;
                car->lastPoint = 423;
                if (-car->speed < car->maxSpeed - KMPH(5.0f)) {
                    /* too slow for the jump: carry on along the detour rail */
                    handcarHavoc_RailModel[car->team] = handcarHavoc_RailModelLast;
                    handcarHavoc_Rail[car->team] = handcarHavoc_RailLast;
                    handcarHavoc_RailNum[car->team] = handcarHavoc_RailNumLast;
                    handcarHavoc_RailLength[car->team] = handcarHavoc_RailLengthLast;
                    car->lastPoint = 396;
                    car->distance = oldDistance;
                    for (i = 0; i < 2; i++) {
                        car->railPoint[i] = oldRailPoint[i];
                        car->railPos[i] = oldRailPos[i];
                    }
                    continue;
                }
            }
        } else {
            car->isCourseSet = 0;
        }
        if (car->railPoint[0] >= handcarHavoc_RailNum[car->team] - 2) {
            handcarHavoc_TimeObj->work[0] = 0;
            handcarHavoc_TimeObj->work[1] = 0;
            isGoal = 1;
        } else if (handcarHavoc_RailModel[car->team] == handcarHavoc_RailModelMain) {
            if (car->railPoint[0] >= 424) {
                Hu3DModelAttrChange(handcarHavoc_TrackObj->model[car->team + 2], HU3D_ATTR_DISPOFF, 0);
            } else {
                Hu3DModelAttrChange(handcarHavoc_TrackObj->model[car->team + 2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
        } else if (car->railPoint[0] >= 397) {
            Hu3DModelAttrChange(handcarHavoc_TrackObj->model[car->team + 2], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(handcarHavoc_TrackObj->model[car->team + 2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        return isGoal;
    } while (TRUE); /* again on the other rail */
}

// Adds sparks at the wheels on one side.
void handcarHavoc_CarSparkAdd(omObjData *obj, u16 side) {
    Vec pos[2];
    HandcarWork *car = obj->data;
    s16 model;
    s32 i;

    handcarHavoc_WheelPosGet(obj, side, pos);
    for (i = 0; i < 2; i++) {
        if (car->sparkNum[side][i] < handcarHavoc_SparkMax[side][i]) {
            if (__builtin_fabs(car->tilt) >= 12.5) {
                model = handcarHavoc_SparkAdd(car->team, side, i, 1);
            } else {
                model = handcarHavoc_SparkAdd(car->team, side, i, 0);
            }
            car->sparkNum[side][i]++;
            if (model != -1) {
                Hu3DModelPosSet(model, (pos + i)->x, (pos + i)->y, (pos + i)->z);
                HuMtxRotXYZF(HmfModelData[model].mtx, 0.0f, car->rot[1], 0.0f);
                Hu3DModelRotSet(model, car->rot[0], 0.0f, car->rot[2]);
            }
        }
    }
}

// Moves the mark of a car on the display of the way.
void handcarHavoc_CarMarkSet(omObjData *obj) {
    HandcarWork *car = obj->data;
    s32 x = 168;
    u32 y;

    if (car->team == 0) {
        x = 152;
    }
    y = 176.0f - car->distance / handcarHavoc_RailLength[car->team] * 144.0f;
    espPosSet(car->markSpr, x, y + 8);
    espPosSet(car->riderSpr[0], x, y + 18);
    espPosSet(car->riderSpr[1], x, y - 2);
}

// Loads the displays of the time and the record.
void handcarHavoc_TimeInit(omObjData *obj) {
    HandcarTimer *timer = obj->data = HuMemAllocTag(sizeof(HandcarTimer), HEAP_TAG);
    s32 x;
    s32 i;

    timer->record = GWMgRecordGet(2);
    timer->time = 0;
    obj->work[1] = 0;
    obj->work[0] = 0;
    x = 127;
    for (i = 0; i < 7; i++) {
        timer->timeSpr[i] = InitEspriteSlot(handcarHavoc_DigitAnim, 0, 1);
        espPosSet(timer->timeSpr[i], x, 220);
        espSpeedSet(timer->timeSpr[i], 0.0f);
        timer->recordSpr[i] = InitEspriteSlot(handcarHavoc_RecordDigitAnim, 0, 1);
        espPosSet(timer->recordSpr[i], x, 208);
        espSpeedSet(timer->recordSpr[i], 0.0f);
        if (i == 0) {
            x += 8;
        } else {
            x += 12;
        }
    }
    espAnimFrameSet(timer->timeSpr[1], 10, 0);
    espAnimFrameSet(timer->timeSpr[4], 11, 0);
    espAnimFrameSet(timer->recordSpr[1], 10, 0);
    espAnimFrameSet(timer->recordSpr[4], 11, 0);
    handcarHavoc_TimeShow(timer->record, timer->recordSpr);
    obj->func = handcarHavoc_TimeMain;
}

// Counts the time while the game runs.
void handcarHavoc_TimeMain(omObjData *obj) {
    HandcarTimer *timer = obj->data;

    if (obj->work[0] == 1 || obj->work[1] == 1) {
        timer->time += 2;
        handcarHavoc_TimeShow(timer->time, timer->timeSpr);
    }
}

// Writes a time into its digits.
void handcarHavoc_TimeShow(u16 time, u16 *spr) {
    u16 value;
    u16 digit;

    digit = time / 3600;
    espAnimFrameSet(*spr, digit, 0);
    spr += 2;
    time %= 3600;
    value = time / 60;
    digit = value / 10;
    espAnimFrameSet(*spr, digit, 0);
    spr++;
    digit = value % 10;
    espAnimFrameSet(*spr, digit, 0);
    spr += 2;
    time %= 60;
    value = time * 1.6666666f;
    digit = value / 10;
    espAnimFrameSet(*spr, digit, 0);
    digit = value % 10;
    espAnimFrameSet(spr[1], digit, 0);
}

// The car that is further ahead; also compares the time with the record.
u16 handcarHavoc_WinnerGet(void) {
    f32 dist[TEAM_MAX];
    HandcarWork *car;
    HandcarTimer *timer;
    u16 winner;
    s32 i;

    for (i = 0; i < TEAM_MAX; i++) {
        car = handcarHavoc_CarObjs[i]->data;
        dist[i] = handcarHavoc_RailPointDistGet(i, handcarHavoc_CarObjs[i]->trans.x + sindf(car->rot[1]) * handcarHavoc_AxleOffset[0], handcarHavoc_CarObjs[i]->trans.y,
                                handcarHavoc_CarObjs[i]->trans.z + cosdf(car->rot[1]) * handcarHavoc_AxleOffset[0], handcarHavoc_RailNum[i] - 2);
        if (car->railPoint[0] < handcarHavoc_RailNum[i] - 2) {
            dist[i] = -dist[i];
        }
    }
    if (dist[0] > dist[1]) {
        winner = 0;
    } else if (dist[0] < dist[1]) {
        winner = 1;
    } else {
        winner = 0;
    }
    timer = handcarHavoc_TimeObj->data;
    if (timer->record > timer->time) {
        timer->record = timer->time;
        GWMgRecordSet(2, timer->record);
        handcarHavoc_IsRecord = 1;
    }
    return winner;
}

// A computer player pumps and leans.
void handcarHavoc_ComMain(omObjData *obj, HandcarPad *pad, u16 no) {
    HandcarWork *car;
    u8 level;
    u8 pumpRate;
    u8 limit;
    u16 leanTime;
    u8 reactRate;
    u8 pumpWait;

    pad->stickX = 0;
    pad->stickY = 0;
    pad->press = 0;
    pad->hold = 0;
    if (handcarHavoc_Phase == HANDCAR_PLAY) {
        car = obj->data;
        level = gPlayers[car->playerNo[no]].cpu_difficulty;
        switch (level) {
            case 0:
                pumpRate = 30;
                limit = rand8() % 8 + 12;
                leanTime = rand8() % 20 + 20;
                reactRate = 10;
                if (car->speed >= -5.0f) {
                    pumpWait = rand8() % 3 + 1;
                } else {
                    pumpWait = 0;
                }
                break;
            case 1:
                pumpRate = 45;
                limit = rand8() % 7 + 10;
                leanTime = rand8() % 15 + 15;
                reactRate = 15;
                if (car->speed >= -5.0f) {
                    pumpWait = rand8() % 3;
                } else {
                    pumpWait = 0;
                }
                break;
            case 2:
                pumpRate = 70;
                limit = rand8() % 5 + 5;
                leanTime = rand8() % 10 + 10;
                reactRate = 40;
                if (car->speed >= -5.0f) {
                    pumpWait = rand8() & 1;
                } else {
                    pumpWait = 0;
                }
                break;
            case 3:
                pumpRate = 92;
                limit = rand8() % 5 + 1;
                leanTime = rand8() % 5 + 5;
                reactRate = 90;
                pumpWait = 0;
                break;
        }
        if (obj->work[0] & CAR_TILTING) {
            if (rand8() % 100 < reactRate) {
                if (__builtin_fabs(car->lean) != 18.0) {
                    if (obj->work[0] & CAR_TILT_RIGHT) {
                        if (car->levelTime > limit || __builtin_fabs(car->tilt) > limit) {
                            car->comLeanTime[no] = leanTime;
                            car->comStick[no] = 80;
                        }
                    } else if (obj->work[0] & CAR_TILT_LEFT) {
                        if (car->levelTime > limit || __builtin_fabs(car->tilt) > limit) {
                            car->comLeanTime[no] = leanTime;
                            car->comStick[no] = -80;
                        }
                    }
                }
                switch (level) {
                    case 0:
                        car->comBrakeTime[no] = rand8() % 5 + 3;
                        break;
                    case 1:
                        if (__builtin_fabs(car->lean) >= 9.0) {
                            car->comBrakeTime[no] = rand8() % 4 + 2;
                        }
                        break;
                    case 2:
                        if (__builtin_fabs(car->lean) >= 9.0) {
                            car->comBrakeTime[no] = (rand8() & 1) + 1;
                        }
                        break;
                    case 3:
                        car->comBrakeTime[no] = 0;
                        break;
                }
                if (car->isAllCpu == 0) {
                    car->comBrakeTime[no] /= 2;
                }
            }
        }
        if (car->comLeanTime[no] != 0) {
            car->comLeanTime[no]--;
            pad->stickX = car->comStick[no];
        }
        if (car->comBrakeTime[no] != 0) {
            car->comBrakeTime[no]--;
            pad->hold |= PAD_BRAKE;
        }
        if (car->comPumpWait[no] == 0) {
            if (rand8() % 100 < pumpRate && !(pad->hold & PAD_BRAKE)) {
                pad->press |= PAD_PUMP;
            }
            car->comPumpWait[no] = pumpWait;
        } else {
            car->comPumpWait[no]--;
        }
    }
}

// Has no effect: a loop over the controllers without anything in it.
void handcarHavoc_PadUnused(omObjData *obj) {
    s32 i;

    for (i = 0; i < gNumOfControllers; i++) {
    }
}

// Leaves the minigame.
void handcarHavoc_GameExit(s32 unused) {
    omOvlReturnEx(1);
}

// Works out both cameras from their angles and passes them on.
void handcarHavoc_CameraMain(omObjData *obj) {
    s32 i;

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
        omOutViewData[i].x = pos.x;
        omOutViewData[i].z = pos.z;
        omOutViewData[i].rot = CRotM[i].y;
        omOutViewData[i].fov = 40.0f;
        omOutViewData[i].len = 12000.0f;
        omOutViewData[i].dist = 4400.0f;
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// Height of a face of the stage at a position.
f32 handcarHavoc_FaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face) {
    Vec n;
    Vec p;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 height;
    s16 *v = verts[face[1]];

    p.x = v[0];
    p.y = v[1];
    p.z = v[2];
    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    nx = n.x;
    ny = n.y;
    nz = n.z;
    if (ny != 0.0f) {
        height = y + (nx * (p.x - x) + ny * (p.y - y) + nz * (p.z - z)) / ny;
    } else {
        height = -100000.0f;
    }
    return height;
}

// Position of a player on a car.
void handcarHavoc_RiderPosGet(omObjData *obj, u16 side, Vec *out) {
    f32 mtx[4][4];
    f32 pos[4];
    f32 temp[4];
    HandcarWork *car = obj->data;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    f32 sinY;
    f32 cosY;
    s32 i;
    s32 j;

    pos[0] = 0.0f;
    pos[1] = 162.5f;
    pos[2] = car->riderOfs[side];
    pos[3] = 1.0f;
    sinY = sindf(car->rot[1]);
    cosY = cosdf(car->rot[1]);
    rotX = car->rot[0] + sinY * car->lean + sinY * car->tilt;
    rotY = car->rot[1];
    rotZ = car->rot[2] + cosY * car->lean + cosY * car->tilt;
    WRAP_ANGLE(rotX);
    WRAP_ANGLE(rotY);
    WRAP_ANGLE(rotZ);
    guMtxIdentF(mtx);
    Hu3DMtxRotApply(mtx, 0.0f, rotY, 0.0f);
    for (i = 0; i < 4; i++) {
        temp[i] = 0.0f;
        for (j = 0; j < 4; j++) {
            temp[i] += pos[j] * mtx[j][i];
        }
    }
    guMtxIdentF(mtx);
    Hu3DMtxRotApply(mtx, rotX, 0.0f, rotZ);
    for (i = 0; i < 4; i++) {
        pos[i] = 0.0f;
        for (j = 0; j < 4; j++) {
            pos[i] += temp[j] * mtx[j][i];
        }
    }
    out->x = obj->trans.x + pos[0];
    out->y = obj->trans.y + pos[1];
    out->z = obj->trans.z + pos[2];
}

// Positions of the wheels on one side.
void handcarHavoc_WheelPosGet(omObjData *obj, u16 side, Vec *out) {
    f32 mtx[4][4];
    f32 pos[4];
    f32 temp[4];
    // Unused in the game: written but never read. The ROM still has the stores.
    f32 wheelPos[2 * 3];
    HandcarWork *car = obj->data;
    f32 rotX = sindf(car->rot[1]) + car->rot[0];
    f32 rotY = car->rot[1];
    f32 rotZ = cosdf(rotY) + car->rot[2];
    s32 i;
    s32 j;
    s32 k;

    WRAP_ANGLE(rotX);
    WRAP_ANGLE(rotY);
    WRAP_ANGLE(rotZ);
    for (k = 0; k < 2; k++) {
        pos[0] = handcarHavoc_WheelPos[side * 2 + k].x;
        pos[1] = handcarHavoc_WheelPos[side * 2 + k].y;
        pos[2] = handcarHavoc_WheelPos[side * 2 + k].z;
        pos[3] = 1.0f;
        guMtxIdentF(mtx);
        Hu3DMtxRotApply(mtx, 0.0f, rotY, 0.0f);
        for (i = 0; i < 4; i++) {
            temp[i] = 0.0f;
            for (j = 0; j < 4; j++) {
                temp[i] += pos[j] * mtx[j][i];
            }
        }
        guMtxIdentF(mtx);
        Hu3DMtxRotApply(mtx, rotX, 0.0f, rotZ);
        for (i = 0; i < 4; i++) {
            pos[i] = 0.0f;
            for (j = 0; j < 4; j++) {
                pos[i] += temp[j] * mtx[j][i];
            }
        }
        wheelPos[k * 3] = out[k].x = obj->trans.x + pos[0];
        wheelPos[k * 3 + 1] = out[k].y = obj->trans.y + pos[1];
        wheelPos[k * 3 + 2] = out[k].z = obj->trans.z + pos[2];
    }
}

// Moves the wheels and the lever of a car, and the players with it.
void handcarHavoc_CarMotionMain(omObjData *obj) {
    HandcarWork *car = obj->data;
    f32 step;
    s16 lever;
    u16 value;

    step = __builtin_fabs(car->speed) / 20.0;
    handcarHavoc_MotionSwing(obj->model[0], car->motionDir[0], step);
    step = car->pump;
    value = obj->model[1];
    lever = value;
    value = handcarHavoc_MotionSwing(lever, car->motionDir[1], step);
    car->motionDir[1] = value;
    car->motionDir[2] = handcarHavoc_MotionSwing(obj->model[2], car->motionDir[2], step);
    HmfModelData[obj->model[3]].motionTime = 18.0f - HmfModelData[lever].motionTime;
    HmfModelData[obj->model[4]].motionTime = HmfModelData[lever].motionTime;
}

// Lets a motion run forwards and backwards.
u16 handcarHavoc_MotionSwing(s16 model, u16 dir, f32 step) {
    f32 end = Hu3DModelMotionMaxTimeGet(model);

    if (dir) {
        HmfModelData[model].motionTime -= step;
        if (Hu3DMotionTimeGet(model) <= 0.0f) {
            dir = 0;
            HmfModelData[model].motionTime = __builtin_fabsf(Hu3DMotionTimeGet(model));
        }
    } else {
        HmfModelData[model].motionTime += step;
        if (Hu3DMotionTimeGet(model) >= end) {
            dir = 1;
            HmfModelData[model].motionTime = end + (end - Hu3DMotionTimeGet(model));
        }
    }
    return dir;
}

// Gets the memory for the sparks of a car.
void handcarHavoc_SparkInit(s32 team) {
    Vtx *vtx;
    Vtx *vtx2;
    s32 attr;
    u16 camera;
    s16 model;
    s32 i;
    s32 j;
    s32 k;

    if (team == 0) {
        attr = 0x684;
        camera = 1;
    } else {
        attr = 0x684;
        camera = 2;
    }
    for (i = 0; i < SPARK_MAX; i++) {
        for (j = 0; j < Hu3DBufNum; j++) {
            handcarHavoc_SparkVtx1[team][i][j] = HuMemAllocTag(24 * sizeof(Vtx), HEAP_TAG);
            handcarHavoc_SparkVtx2[team][i][j] = HuMemAllocTag(24 * sizeof(Vtx), HEAP_TAG);
            handcarHavoc_SparkGfx[team][i][j] = HuMemAllocTag(50 * sizeof(Gfx), HEAP_TAG);
            vtx = handcarHavoc_SparkVtx1[team][i][j];
            vtx2 = handcarHavoc_SparkVtx2[team][i][j];
            for (k = 0; k < 8; k++) {
                vtx->v.ob[0] = 0;
                vtx->v.ob[1] = 0;
                vtx->v.ob[2] = 0;
                vtx2->v.ob[0] = 0;
                vtx2->v.ob[1] = 0;
                vtx2->v.ob[2] = 0;
                vtx->v.cn[0] = 255;
                vtx->v.cn[1] = 245;
                vtx->v.cn[2] = 64;
                vtx->v.cn[3] = 255;
                vtx++;
                vtx->v.cn[0] = 255;
                vtx->v.cn[1] = 32;
                vtx->v.cn[2] = 0;
                vtx->v.cn[3] = 255;
                vtx++;
                vtx->v.cn[0] = 255;
                vtx->v.cn[1] = 96;
                vtx->v.cn[2] = 0;
                vtx->v.cn[3] = 255;
                vtx++;
                vtx2->v.cn[0] = 128;
                vtx2->v.cn[1] = 245;
                vtx2->v.cn[2] = 255;
                vtx2->v.cn[3] = 255;
                vtx2++;
                vtx2->v.cn[0] = 0;
                vtx2->v.cn[1] = 32;
                vtx2->v.cn[2] = 255;
                vtx2->v.cn[3] = 255;
                vtx2++;
                vtx2->v.cn[0] = 0;
                vtx2->v.cn[1] = 96;
                vtx2->v.cn[2] = 255;
                vtx2->v.cn[3] = 255;
                vtx2++;
            }
        }
        model = Hu3DDisplayListModelCreate(attr, handcarHavoc_SparkGfx[team][i][Hu3DBufNo], 4);
        handcarHavoc_SparkModel[team][i] = model;
        Hu3DModelCameraSet(model, camera);
    }
    for (j = 0; j < SPARK_MAX; j++) {
        handcarHavoc_Sparks[team][j].isActive = 0;
    }
}

// Makes the drawing commands of a spark.
void handcarHavoc_SparkGfxMake(s32 team, s32 no, s32 buffer, s32 color) {
    Gfx *gfx = handcarHavoc_SparkGfx[team][no][buffer];
    Vtx *vtx;
    s32 i;

    if (color == 0) {
        vtx = handcarHavoc_SparkVtx1[team][no][buffer];
    } else {
        vtx = handcarHavoc_SparkVtx2[team][no][buffer];
    }
    if (handcarHavoc_Sparks[team][no].isActive == 1) {
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
        gSPTexture(gfx++, 0, 0x8000, 0, 0, G_OFF);
        gSPVertex(gfx++, vtx, 24, 0);
        for (i = 0; i < 24; i += 3) {
            gSP1Triangle(gfx++, i, i + 1, i + 2, 0);
        }
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
}

// Starts a spark.
s16 handcarHavoc_SparkAdd(s32 team, u16 side, u16 wheel, s32 color) {
    HandcarSpark *spark;
    f32 angleX;
    f32 angleY;
    f32 radius;
    f32 endAngle;
    u16 kind;
    s32 no;
    s32 i;

    kind = side * 2 + wheel;
    for (no = 0; no < SPARK_MAX; no++) {
        if (handcarHavoc_Sparks[team][no].isActive == 0) {
            break;
        }
    }
    if (no == SPARK_MAX) {
        return -1;
    }
    spark = &handcarHavoc_Sparks[team][no];
    spark->isActive = 1;
    spark->time = 4;
    spark->side = side;
    spark->wheel = wheel;
    Hu3DModelAttrChange(handcarHavoc_SparkModel[team][no], HU3D_ATTR_DISPOFF, 0);
    for (i = 0; i < 8; i++) {
        angleY = rand8() % 5 + 3;
        switch (kind) {
            case 0:
                angleX = -5 - rand8() % 31;
                break;
            case 1:
                angleX = -(rand8() % 36) + 5;
                break;
            case 2:
                angleX = rand8() % 31 + 5;
                break;
            case 3:
                angleX = rand8() % 36 - 5;
                break;
        }
        radius = handcarHavoc_SparkRadius[i];
        spark->points[i][1].x = sindf(angleX) * radius;
        spark->points[i][1].y = sindf(angleY) * radius;
        spark->points[i][1].z = cosdf(angleX) * radius;
        endAngle = angleX + 1.5f;
        spark->points[i][2].x = sindf(endAngle) * radius;
        spark->points[i][2].y = sindf(angleY) * radius;
        spark->points[i][2].z = cosdf(endAngle) * radius;
    }
    spark->color = color;
    return handcarHavoc_SparkModel[team][no];
}

// Moves the sparks of a car.
void handcarHavoc_SparkMain(HandcarWork *car) {
    HandcarSpark *spark;

    Vtx *vtx;
    u16 team;
    s32 i;
    s32 j;
    u16 isActive = 0;

    team = car->team;
    for (i = 0; i < SPARK_MAX; i++) {
        *HmfModelData[handcarHavoc_SparkModel[team][i]].hmf->dispList = handcarHavoc_SparkGfx[team][i][Hu3DBufNo];
        spark = &handcarHavoc_Sparks[team][i];
        if (spark->isActive != 0) {
            isActive = 1;
            if (spark->color == 0) {
                vtx = handcarHavoc_SparkVtx1[team][i][Hu3DBufNo];
            } else {
                vtx = handcarHavoc_SparkVtx2[team][i][Hu3DBufNo];
            }

            for (j = 0; j < 8; j++) {
                Vec *point = spark->points[j];

                vtx++;
                vtx->v.ob[0] = point[1].x;
                vtx->v.ob[1] = point[1].y;
                vtx->v.ob[2] = point[1].z;
                vtx++;
                vtx->v.ob[0] = point[2].x;
                vtx->v.ob[1] = point[2].y;
                vtx->v.ob[2] = point[2].z;
                vtx++;
            }
            handcarHavoc_SparkGfxMake(team, i, Hu3DBufNo, spark->color);
            if (--spark->time == 0) {
                spark->isActive = 0;
                Hu3DModelAttrChange(handcarHavoc_SparkModel[team][i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                car->sparkNum[spark->side][spark->wheel]--;
            }
        }
    }
    if (isActive == 1) {
        if (car->isSparkSe == 0) {
            car->sparkSe = HuAudFXPlayPlayerChecked(car->team + 0x206, car->team + 2);
            car->isSparkSe = 1;
        }
    } else if (car->isSparkSe == 1) {
        HuAudFXStop(car->sparkSe);
        car->isSparkSe = 0;
    }
}

// Sets up the camera of the first team.
void handcarHavoc_Camera1Init(omObjData *obj) {
    handcarHavoc_CameraInit(obj, 0);
}

// Sets up the camera of the second team.
void handcarHavoc_Camera2Init(omObjData *obj) {
    handcarHavoc_CameraInit(obj, 1);
}

// Places a camera behind a car.
void handcarHavoc_CameraInit(omObjData *obj, u16 team) {
    HandcarCamera *camera = obj->data = HuMemAllocTag(sizeof(HandcarCamera) + 4, HEAP_TAG);
    HandcarWork *car;

    camera->team = team;
    car = handcarHavoc_CarObjs[team]->data;
    CRotM[team].x = camera->rotX = car->rot[0] + car->rot[2] - 25.0f;
    CRotM[team].y = camera->rotY = car->rot[1];
    CenterM[team].x = handcarHavoc_CarObjs[team]->trans.x - sindf(CRotM[team].y) * 300.0f;
    CenterM[team].y = handcarHavoc_CarObjs[team]->trans.y;
    CenterM[team].z = handcarHavoc_CarObjs[team]->trans.z - cosdf(CRotM[team].y) * 300.0f;
    obj->func = handcarHavoc_CameraFollow;
}

// A camera follows a car.
void handcarHavoc_CameraFollow(omObjData *obj) {
    f32 turnY;
    f32 turnX;
    HandcarCamera *camera = obj->data;
    u16 team = camera->team;
    omObjData *carObj = handcarHavoc_CarObjs[team];
    HandcarWork *car = carObj->data;
    f32 targetX;
    f32 targetY;
    f32 angle;

    targetX = -handcarHavoc_Asin(car->dir[1]) - 25.0f;
    turnX = targetX - camera->rotX;
    targetY = car->rot[1];
    if (targetY > 180.0f) {
        targetY -= 360.0f;
    }
    turnY = targetY - camera->rotY;
    WRAP_ANGLE(turnX);
    WRAP_ANGLE(turnY);
    handcarHavoc_AngleLimit(&turnY, fmod(__builtin_fabs(car->rot[1] - camera->rotY), 3.0) + 3.0);
    handcarHavoc_AngleLimit(&turnX, 3.0f);
    CRotM[team].x += turnX;
    if (turnX > 0.0f) {
        if (CRotM[team].x > targetX) {
            CRotM[team].x = targetX;
        }
    } else {
        if (CRotM[team].x < targetX) {
            CRotM[team].x = targetX;
        }
    }
    CRotM[team].y += turnY;
    angle = CRotM[team].y;
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    if (turnY > 0.0f) {
        if (angle > targetY) {
            CRotM[team].y = targetY;
        }
    } else {
        if (angle < targetY) {
            CRotM[team].y = targetY;
        }
    }
    WRAP_ANGLE(CRotM[team].x);
    WRAP_ANGLE(CRotM[team].y);
    camera->rotX = CRotM[team].x;
    camera->rotY = CRotM[team].y;
    CenterM[team].x = carObj->trans.x - sindf(CRotM[team].y) * 100.0f;
    CenterM[team].y = carObj->trans.y;
    CenterM[team].z = carObj->trans.z - cosdf(CRotM[team].y) * 100.0f;
}

// Unused in the game: shows a falling car from the side. No car falls in the final game.
void handcarHavoc_CameraFallStart(omObjData *obj) {
    u16 team = ((HandcarWork *)obj->data)->team;
    omObjData *camera = handcarHavoc_CameraObjs[team];

    CZoomM[team] = 2000.0f;
    if (obj->work[0] & CAR_TILT_RIGHT) {
        CRotM[team].y -= 90.0f;
    } else {
        CRotM[team].y += 90.0f;
    }
    WRAP_ANGLE(CRotM[team].y);
    CenterM[team].x = obj->trans.x - sindf(CRotM[team].y) * 0.0f;
    CenterM[team].y = obj->trans.y;
    CenterM[team].z = obj->trans.z - cosdf(CRotM[team].y) * 0.0f;
    camera->func = handcarHavoc_CameraFallMain;
}

// The camera stands still while a car falls.
void handcarHavoc_CameraFallMain(omObjData *obj) {
}

// Starts the turn of the camera at the end.
void handcarHavoc_CameraEndStart(omObjData *obj) {
    omObjData *camera = handcarHavoc_CameraObjs[((HandcarWork *)obj->data)->team];

    ((HandcarCamera *)camera->data)->time = 30;
    camera->func = handcarHavoc_CameraEndTurn;
}

// The camera turns around a car at the end.
void handcarHavoc_CameraEndTurn(omObjData *obj) {
    HandcarCamera *camera = obj->data;
    u16 team = camera->team;
    omObjData *car = handcarHavoc_CarObjs[team];

    CRotM[team].y += 6.0f;
    CRotM[team].x += 0.16666667f;
    CenterM[team].x = car->trans.x - sindf(CRotM[team].y) * 300.0f;
    CenterM[team].y = car->trans.y;
    CenterM[team].z = car->trans.z - cosdf(CRotM[team].y) * 300.0f;
    CZoomM[team] += 6.6666665f;
    if (--camera->time == 0) {
        camera->time = 15;
        obj->func = NULL;
    }
}

// The camera slides to the side at the end.
void handcarHavoc_CameraEndSlide(omObjData *obj) {
    HandcarCamera *camera = obj->data;
    u16 team = camera->team;

    CenterM[team].x += sindf(CRotM[team].y - 90.0f) * 20.0f;
    CenterM[team].z += cosdf(CRotM[team].y - 90.0f) * 20.0f;
    if (--camera->time == 0) {
        obj->func = NULL;
    }
}

// Limits an angle to both sides.
void handcarHavoc_AngleLimit(f32 *angle, f32 max) {
    if (*angle < 0.0f) {
        *angle += 360.0f;
    }
    if (*angle < 180.0f) {
        if (*angle > max) {
            *angle = max;
        }
    } else {
        if (360.0f - *angle > max) {
            *angle = -max;
        } else {
            *angle = -(360.0f - *angle);
        }
    }
}

// Arc sine in degrees.
f32 handcarHavoc_Asin(f32 x) {
    f32 angle;

    if (x > 1.0f) {
        x = 1.0f;
    } else if (x < -1.0f) {
        x = -1.0f;
    }
    angle = kmc_asin(x);
    return angle / 3.14159265358979323846 * 180.0;
}

// Leaves when the game is over or asked to stop.
void handcarHavoc_StopCheck(omObjData *obj) {
    if (handcarHavoc_IsOver != 0 || omSysExitReq != 0) {
        if (handcarHavoc_IsFadeStarted == 0) {
            handcarHavoc_IsFadeStarted = 1;
            handcarHavoc_Phase = HANDCAR_RESULT;
            handcarHavoc_ResultState = RESULT_LEAVE;
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(20);
        } else if (WipeStatGet() == 0) {
            handcarHavoc_GameExit(0);
        }
    }
}

// Loads the displays of the speed.
void handcarHavoc_SpeedInit(omObjData *obj) {
    HandcarSpeedMeter *meter = obj->data = HuMemAllocTag(sizeof(HandcarSpeedMeter), HEAP_TAG);
    s32 i;
    s32 j;

    meter->unk00[0] = meter->unk00[1] = 0;
    meter->unk04[0] = meter->unk04[1] = 0;
    for (i = 0; i < TEAM_MAX; i++) {
        for (j = 0; j < 3; j++) {
            meter->spr[i][j] = InitEspriteSlot(handcarHavoc_DigitAnim, 0, 1);
            espPosSet(meter->spr[i][j], handcarHavoc_SpeedX[i] + j * 12, 24);
            espSpeedSet(meter->spr[i][j], 0.0f);
        }
        meter->spr[i][3] = InitEspriteSlot(handcarHavoc_SpeedMaxAnim, 0, 1);
        espPosSet(meter->spr[i][3], handcarHavoc_SpeedX[i] + 24, 24);
        meter->spr[i][4] = InitEspriteSlot(handcarHavoc_SpeedUnitAnim, 0, 1);
        espPosSet(meter->spr[i][4], handcarHavoc_SpeedX[i] + 42, 24);
        handcarHavoc_SpeedShow(0.0f, 220.0f, meter->spr[i]);
    }
    obj->func = handcarHavoc_SpeedMain;
}

// Shows the speed of both cars.
void handcarHavoc_SpeedMain(omObjData *obj) {
    HandcarWork *car;
    HandcarSpeedMeter *meter;
    f32 speed;
    s32 i;
    s32 j;

    for (i = 0; i < TEAM_MAX; i++) {
        car = handcarHavoc_CarObjs[i]->data;
        meter = handcarHavoc_SpeedObj->data;
        if (obj->work[0] == 1) {
            for (j = 0; j < 5; j++) {
                espDispOff(meter->spr[i][j]);
            }
        } else {
            speed = __builtin_fabs(kmc_floor(MPH(car->speed)));
            handcarHavoc_SpeedShow(speed, kmc_floor(MPH(car->maxSpeed)), meter->spr[i]);
        }
    }
}

// Writes a speed into its digits; at the limit a picture takes the place of the digits.
void handcarHavoc_SpeedShow(f32 speed, f32 maxSpeed, u16 *spr) {
    s32 value = speed;
    s32 digit;
    s32 i;

    if (speed < maxSpeed) {
        digit = value / 100;
        if (digit != 0) {
            value %= 100;
        }
        espDispOn(*spr);
        espAnimFrameSet(*spr, digit, 0);
        spr++;
        digit = value / 10;
        value %= 10;
        espDispOn(*spr);
        espAnimFrameSet(*spr, digit, 0);
        spr++;
        digit = value;
        espDispOn(*spr);
        espAnimFrameSet(*spr, digit, 0);
        spr++;
        espDispOff(*spr);
        espDispOn(spr[1]);
    } else {
        for (i = 0; i < 3; i++) {
            espDispOff(*spr++);
        }
        espDispOn(*spr++);
        espDispOff(*spr);
    }
}

// Loads the signs that warn of curves.
void handcarHavoc_SignInit(omObjData *obj) {
    HandcarSign *sign = obj->data = HuMemAllocTag(sizeof(HandcarSign), HEAP_TAG);
    s32 x = (obj->work[0] == 1) ? 160 : 0;
    s32 i;

    sign->no = NO_SIGN;
    sign->spr[1] = InitEspriteSlot(handcarHavoc_SignRightAnim, 0, 1);
    sign->spr[0] = InitEspriteSlot(handcarHavoc_SignBrakeAnim, 0, 1);
    sign->spr[2] = InitEspriteSlot(handcarHavoc_SignLeftAnim, 0, 1);
    for (i = 0; i < 3; i++) {
        espDispOff(sign->spr[i]);
        espPosSet(sign->spr[i], x + handcarHavoc_SignPos[i][0], handcarHavoc_SignPos[i][1]);
    }
    obj->func = handcarHavoc_SignMain;
}

// Fades a sign in, shows it and fades it out.
void handcarHavoc_SignMain(omObjData *obj) {
    HandcarSign *sign = obj->data;
    s32 spr;

    if (sign->no != NO_SIGN) {
        spr = sign->spr[sign->no];
        switch (sign->state) {
            case SIGN_FADE_IN:
                sign->scale += 0.9f / sign->fadeIn;
                sign->alpha += 254 / sign->fadeIn;
                espScaleSet(spr, sign->scale, sign->scale);
                espTPLvlSet(spr, sign->alpha);
                if (--sign->time == 0) {
                    sign->state = SIGN_SHOW;
                }
                break;
            case SIGN_SHOW:
                if (sign->wait-- == 0) {
                    sign->time = sign->fadeOut;
                    sign->state = SIGN_FADE_OUT;
                }
                break;
            case SIGN_FADE_OUT:
                sign->scale += 2.0f / sign->fadeOut;
                sign->alpha -= 254 / sign->fadeOut;
                espScaleSet(spr, sign->scale, sign->scale);
                espTPLvlSet(spr, sign->alpha);
                if (--sign->time == 0) {
                    espDispOff(spr);
                    sign->no = NO_SIGN;
                }
                break;
        }
    }
}

// Starts to show a sign.
void handcarHavoc_SignShow(omObjData *obj, u8 no, u16 wait, u16 fadeIn, u16 fadeOut) {
    HandcarSign *sign = obj->data;

    if (sign->no != NO_SIGN) {
        espDispOff(sign->spr[sign->no]);
    }
    sign->no = no;
    sign->wait = wait;
    espDispOn(sign->spr[no]);
    sign->scale = 0.1f;
    sign->alpha = 1;
    sign->time = fadeIn;
    sign->state = SIGN_FADE_IN;
    sign->fadeIn = fadeIn;
    sign->fadeOut = fadeOut;
    espScaleSet(sign->spr[sign->no], sign->scale, sign->scale);
    espTPLvlSet(sign->spr[sign->no], sign->alpha);
}

// The sign that is shown now.
u8 handcarHavoc_SignNoGet(omObjData *obj) {
    HandcarSign *sign = obj->data;

    return sign->no;
}

// Sets how long a sign is still shown.
void handcarHavoc_SignWaitSet(omObjData *obj, u16 wait) {
    HandcarSign *sign = obj->data;

    sign->wait = wait;
}
