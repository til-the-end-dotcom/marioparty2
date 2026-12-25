/*
 * Slot Car Derby, everyone for themselves: the race, the cars and the camera.
 * The players set the speed of their car with the stick; one that is too fast in a curve spins around and
 * loses time, and one that is hit from behind falls off. The first car around the track wins.
 * slotCarDerby_Game.state: phases of the game; a car has the CAR_ states. The track is a curve through points. The
 * camera moves so that all given points are in the picture. The starter, the signs and the effects are in 23F020.c.
 */
#include "common.h"
#include "types.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/object.h"
#include "game/wipe.h"
#include "overlays/ovl_30.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define SMALLEST_DIST 40.0 // cars that are closer can bump into each other

#define VIEW_POINT_MAX 16

#define VIEW_HISTORY_NUM 5

#define BALLOON_NUM 16

#define FLASH_NUM 3

/* state of the minigame */
typedef struct SlotCarGame {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 countdown;
    /* 0x04 */ s16 winner;
    /* 0x06 */ s16 time;
    /* 0x08 */ s16 timeLeft;
    /* 0x0A */ s16 viewTime;
    /* 0x0C */ s16 lastPlace; // place of the last player that is not a com
} SlotCarGame;

/* a point that the camera has to show */
typedef struct ViewPoint {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 speed; // speed of the camera
} ViewPoint; // sizeof 0x10

/* position of the camera */
typedef struct SlotCarView {
    /* 0x00 */ f32 at[3];
    /* 0x0C */ f32 eye[3];
    /* 0x18 */ f32 dist;
} SlotCarView; // sizeof 0x1C

/* a balloon in front of the picture */
typedef struct SlotCarBalloon {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 anim;
    /* 0x04 */ s16 group;
    /* 0x06 */ s16 member;
    /* 0x08 */ s16 time;
    /* 0x0A */ s16 angle;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 velY;
    /* 0x1C */ f32 scaleX;
    /* 0x20 */ f32 scaleY;
    /* 0x24 */ f32 sway;
    /* 0x28 */ f32 scale;
    /* 0x2C */ f32 unk2C;
} SlotCarBalloon; // sizeof 0x30

/* light of two cars that bump into each other */
typedef struct SlotCarFlash {
    /* 0x00 */ s32 group;
    /* 0x04 */ s32 isActive;
    /* 0x08 */ s32 time;
    /* 0x0C */ Vec pos;
} SlotCarFlash; // sizeof 0x18

// "START", then what is shown at the end, in Shift-JIS
const s16 slotCarDerby_StartMess[] = {
    0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0x8266, 0x826E, 0x8260, 0x826B, 0x8276, 0x8268, 0x826D, 0x8149, 0,
};

extern s16 slotCarDerby_IsExitStart;
extern s16 slotCarDerby_IsFadeOut;
extern s16 slotCarDerby_IsGameClosed;
extern s16 slotCarDerby_IsGoalPassed; // set for the first car, not read
extern s16 slotCarDerby_NewRecordNum;
extern s16 slotCarDerby_GoalTime;
extern Vec *slotCarDerby_TrackPoints[]; // the points of each course
extern s16 slotCarDerby_TrackPointNums[];
extern s16 slotCarDerby_StartPoints[][CAR_NUM]; // the point each place starts at, by course
extern s16 slotCarDerby_StartOffsets[];
extern Vec *slotCarDerby_Track;
extern s16 slotCarDerby_TrackPointNum;
extern f32 *slotCarDerby_TrackLengths; // length of each part
extern f32 *slotCarDerby_TrackDists; // distance from the start to each point
extern f32 slotCarDerby_TrackTotal;
extern Vec *slotCarDerby_TrackCenters;
extern s32 slotCarDerby_Unused258[16]; // only cleared
extern s32 slotCarDerby_CarIntroStep[CAR_NUM];
extern s32 slotCarDerby_CarIntroY[CAR_NUM];
extern f32 slotCarDerby_CarIntroRot[CAR_NUM];
extern SlotCar slotCarDerby_Cars[CAR_NUM];
extern HmfNodeData *slotCarDerby_CarHeads[CAR_NUM];
extern s16 slotCarDerby_StartSlotNo;
extern s16 slotCarDerby_StartOrder[CAR_NUM];
extern s16 slotCarDerby_NextRank;
extern s16 slotCarDerby_StartSlotCount;

extern s32 slotCarDerby_SpeedLevels[]; // speeds of the players for the stick, and the safe speeds of the curves
extern s32 slotCarDerby_PlaceSpeeds[CAR_NUM]; // speed that is added by lane
extern SlotCarCurve *slotCarDerby_TrackCurves[];

extern SlotCarGame slotCarDerby_Game;
extern f32 slotCarDerby_CameraStarts[][6];
extern ViewPoint slotCarDerby_IntroViews[];
extern ViewPoint slotCarDerby_IntroViewsClose[];
extern Vec slotCarDerby_CameraMoves[];
extern f32 *slotCarDerby_ViewHistory;
extern s32 slotCarDerby_ViewHistoryNo;
extern f32 *slotCarDerby_DefaultViews[]; // view of each course when no car has to be in the picture
extern f32 slotCarDerby_CameraFollowRate;
extern s32 slotCarDerby_IsCameraInit;
extern f32 slotCarDerby_CameraDistAdd;
extern s16 slotCarDerby_EngineSound;
extern s16 slotCarDerby_ResultWait;
extern f32 slotCarDerby_IntroRate;
extern s16 slotCarDerby_EndWait;
extern f32 slotCarDerby_ViewZRange;
extern f32 slotCarDerby_ViewZMax;
extern f32 slotCarDerby_ViewZMin;
extern SlotCarBalloon slotCarDerby_Balloons[BALLOON_NUM];
extern s32 slotCarDerby_CameraPointNum;
extern ViewPoint slotCarDerby_CameraPoints[VIEW_POINT_MAX];
extern SlotCarView slotCarDerby_Views[2];
extern SlotCarFlash *slotCarDerby_Flashes;
extern s32 slotCarDerby_FlashAnim;
extern u16 slotCarDerby_CarFiles[];
extern const char *slotCarDerby_BodyNames[];
extern f32 slotCarDerby_HeadOffsets[][2]; // y and z
extern f32 slotCarDerby_HeadScales[];

void slotCarDerby_CarStartSet(omObjData *obj);
f32 slotCarDerby_TrackPosGet(f32 start, f32 dist, f32 step, Vec *pos, Vec *dir);
SlotCar *slotCarDerby_CarGet(omObjData *obj);
void slotCarDerby_CarEffectAdd(s16 type, SlotCar *car);
void slotCarDerby_CameraPointAdd(f32 *pos, f32 weight);
void slotCarDerby_RaceMain(s32 x, s32 y, s32 z);
void slotCarDerby_GameInit(omObjData *obj);
void slotCarDerby_GameMain(omObjData *obj);
void slotCarDerby_RaceEnd(void);
void slotCarDerby_MtxPosGet(HuMtx4F mtx, f32 x, f32 y, f32 z, f32 *out);
void slotCarDerby_CarMain(omObjData *obj);

void slotCarDerby_TrackModelInit(omObjData *obj);
void slotCarDerby_RaceInit(void);
s32 slotCarDerby_CarPowerGet(omObjData *obj);
void slotCarDerby_CarUpdate(omObjData *obj, s32 speed);

void slotCarDerby_MotionSpeedSet(s16, f32);
void slotCarDerby_Car1Init(omObjData *obj);
void slotCarDerby_CarInit(omObjData *obj, s32 playerNo);
void slotCarDerby_Car2Init(omObjData *obj);
void slotCarDerby_Car3Init(omObjData *obj);
void slotCarDerby_Car4Init(omObjData *obj);
f32 slotCarDerby_CurveGet(f32, f32, f32, f32);
void slotCarDerby_CurvePosGet(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out);
f32 slotCarDerby_AngleGet(f32 x, f32 y);
void slotCarDerby_DirToRot(Vec *, f32 *);

f32 slotCarDerby_CurveSlopeGet(f32, f32, f32, f32);
void slotCarDerby_CurveDirGet(f32, f32 *, f32 *, f32 *, f32 *);
void slotCarDerby_DriverHeadTurn(SlotCar *car, f32 ahead);
void slotCarDerby_CarRace(omObjData *obj, f32 power);
void slotCarDerby_CarGoal(omObjData *obj);
void slotCarDerby_CarFall(omObjData *obj);
void slotCarDerby_CarWait(omObjData *obj);
s32 slotCarDerby_TrackSpeedGet(f32 pos);
s32 slotCarDerby_TrackFloorGet(f32 *pos, f32 *height);
void slotCarDerby_MtxToRot(HuMtx4F mtx, Vec *rot);
int abs(int);

f32 fabsf(f32);
void slotCarDerby_CameraInit(void);
void slotCarDerby_CameraMain(Vec *pos);
void slotCarDerby_BalloonCreate(void);
void slotCarDerby_BalloonStart(void);
void slotCarDerby_BalloonMain(void);
void slotCarDerby_PlaceUpdate(void);
void slotCarDerby_FlashCreate(void);
void slotCarDerby_FlashMain(omObjData *obj);

/* sets up the game */
void slotCarDerby_OvlEntry(void) {
    omObjData *obj;
    u8 cam;

    slotCarDerby_IsGameClosed = 0;
    slotCarDerby_IsExitStart = 0;
    slotCarDerby_IsFadeOut = 0;
    slotCarDerby_IsGoalPassed = 0;
    slotCarDerby_NewRecordNum = 0;
    slotCarDerby_GoalTime = 0;
    Hu3DAnimInit(50);
    HmfSprInit(32);
    omInitObjMan(32, 0);
    omSysObjInit();
    slotCarDerby_IsComOn = 0;
    slotCarDerby_IsWinnerIn = 0;
    slotCarDerby_GameKind = 0;
    if (_CheckFlag(FLAG_COASTER) != 0) {
        slotCarDerby_GameKind = 1;
    }
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omOutView(obj);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 4000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    slotCarDerby_TrackNo = mgVariantNo;
    if (slotCarDerby_TrackNo < 0) {
        slotCarDerby_TrackNo = 0;
    } else if (slotCarDerby_TrackNo > 2) {
        slotCarDerby_TrackNo = 2;
    }
    HmfLightColorSet(0, 0x88, 0x88, 0x88);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 2000.0f, 2000.0f);
    MgFloorObjNum = 0;
    MgFloorObjs[MgFloorObjNum++] = omAddObj(0, 0, 0, -1, slotCarDerby_GameInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 3, 0, -1, slotCarDerby_TrackModelInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(4, 3, 2, -1, slotCarDerby_Car1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 3, 2, -1, slotCarDerby_Car2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(6, 3, 2, -1, slotCarDerby_Car3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(7, 3, 2, -1, slotCarDerby_Car4Init);
    slotCarDerby_StageCreate(slotCarDerby_TrackNo);
    GMesPreload(slotCarDerby_StartMess, 1);
}

/* starts the game */
void slotCarDerby_GameInit(omObjData *obj) {
    obj->func = slotCarDerby_GameMain;
    slotCarDerby_RaceInit();
}

/* one step of the game; leaves after the picture is dark */
void slotCarDerby_GameMain(omObjData *obj) {
    if (slotCarDerby_IsExitStart != 0 && slotCarDerby_IsFadeOut == 0) {
        InitFadeOut(0, 20);
        slotCarDerby_IsFadeOut = 1;
        HuAudFXFadeOutAll(40);
    } else if (slotCarDerby_IsFadeOut != 0 && slotCarDerby_IsGameClosed == 0 && WipeStatGet() == 0) {
        slotCarDerby_IsGameClosed = 1;
        slotCarDerby_RaceEnd();
        omOvlReturnEx(1);
        return;
    }
    slotCarDerby_RaceMain(0, 270, 400);
}

/* read the points of the track */
void slotCarDerby_TrackInit(void) {
    s32 i;
    s32 next;
    f32 total;
    f32 x;
    f32 y;
    f32 z;

    slotCarDerby_Track = slotCarDerby_TrackPoints[slotCarDerby_TrackNo];
    slotCarDerby_TrackPointNum = slotCarDerby_TrackPointNums[slotCarDerby_TrackNo];
    slotCarDerby_TrackLengths = HuMemAllocTag(slotCarDerby_TrackPointNum * sizeof(f32), OM_OBJ_TAG);
    slotCarDerby_TrackDists = HuMemAllocTag((slotCarDerby_TrackPointNum + 1) * sizeof(f32), OM_OBJ_TAG);
    slotCarDerby_TrackCenters = HuMemAllocTag(slotCarDerby_TrackPointNum * sizeof(Vec), OM_OBJ_TAG);
    total = 0.0f;
    for (i = 0; i < slotCarDerby_TrackPointNum; i++) {
        next = (i + 1) % slotCarDerby_TrackPointNum;
        x = slotCarDerby_Track[next].x - slotCarDerby_Track[i].x;
        y = slotCarDerby_Track[next].y - slotCarDerby_Track[i].y;
        z = slotCarDerby_Track[next].z - slotCarDerby_Track[i].z;
        slotCarDerby_TrackLengths[i] = sqrtf(x * x + y * y + z * z);
        slotCarDerby_TrackDists[i] = total;
        total += slotCarDerby_TrackLengths[i];
        (&slotCarDerby_TrackCenters[i].x)[0] = slotCarDerby_Track[i].x + x * 0.5;
        slotCarDerby_TrackCenters[i].y = slotCarDerby_Track[i].y + y * 0.5;
        slotCarDerby_TrackCenters[i].z = slotCarDerby_Track[i].z + z * 0.5;
    }
    slotCarDerby_TrackDists[i] = total;
    slotCarDerby_TrackTotal = total;
    for (i = 0; i < 16; i++) {
        slotCarDerby_Unused258[i] = 0;
    }
}

/* clear the cars and shuffle their places at the start */
void slotCarDerby_CarClear(void) {
    s32 i;
    s32 j;

    for (i = 0; i < CAR_NUM; i++) {
        memset(&slotCarDerby_Cars[i], 0, sizeof(SlotCar));
    }
    for (i = 0; i < CAR_NUM; i++) {
        slotCarDerby_StartOrder[i] = i;
    }
    for (i = 0; i < CAR_NUM; i++) {
        for (j = 0; j < CAR_NUM; j++) {
            if (i != j && ((rand16() * 1000) >> 16) < 500) {
                s32 temp = slotCarDerby_StartOrder[i];

                slotCarDerby_StartOrder[i] = slotCarDerby_StartOrder[j];
                slotCarDerby_StartOrder[j] = temp;
            }
        }
    }
    slotCarDerby_StartSlotNo = 0;
    slotCarDerby_NextRank = 1;
    slotCarDerby_StartSlotCount = 1;
}

/* does a sound still play? */
s32 slotCarDerby_SoundCheck(s16 seNo) {
    return HuSndSeStateGet(seNo) != 0;
}

/* stop the engine sound of a car and play another sound */
void slotCarDerby_CarSoundPlay(SlotCar *car, s16 seNo) {
    if (car->seNo >= 0) {
        HuAudFXStop(car->seNo);
    }
    car->seNo = -1;
    if (seNo >= 0 && car->seWait == 0) {
        s16 handle = HuAudFXPlayPlayerChecked(seNo, car->playerNo);

        if (handle != -1) {
            car->seWait = 30;
        }
    }
}

/* put the car of an object on the line */
void slotCarDerby_CarStartSet(omObjData *obj) {
    SlotCar *car;
    s32 playerNo;
    s32 no;
    s32 i;

    playerNo = slotCarDerby_StartSlotNo;
    if (playerNo < CAR_NUM) {
        slotCarDerby_StartSlotNo++;
        no = slotCarDerby_StartOrder[playerNo];
        slotCarDerby_StartSlotCount = slotCarDerby_StartSlotNo;
        car = &slotCarDerby_Cars[no];
        car->flags = CAR_ACTIVE;
        car->state = CAR_WAIT;
        car->playerNo = playerNo;
        car->seNo = car->unk78 = -1;
        car->slide = 0;
        car->obj = obj;
        obj->work[1] = no;
        for (i = 0; i < slotCarDerby_StartPoints[slotCarDerby_TrackNo][no]; i++) {
            car->start += slotCarDerby_TrackLengths[i];
        }
        car->start += slotCarDerby_StartOffsets[slotCarDerby_TrackNo];
        slotCarDerby_MotionSpeedSet(obj->model[0], 0.0f);
    }
}

/* sets up the car of a player */
void slotCarDerby_CarSetup(omObjData *obj) {
    slotCarDerby_CarStartSet(obj);
    MgPlayerMotionSet(obj, 0);
    slotCarDerby_MotionSpeedSet(obj->model[0], 0.0f);
}

/* returns the car of an object */
SlotCar *slotCarDerby_CarGet(omObjData *obj) {
    return &slotCarDerby_Cars[obj->work[1]];
}

/* let cars bump into each other; returns the number of cars that still drive */
s32 slotCarDerby_CarBump(void) {
    struct {
        s8 hit[8];
        s16 no[CAR_NUM];
        f32 dist[CAR_NUM];
    } list;
    SlotCar *car;
    SlotCar *other;
    s16 num;
    s32 i;
    s32 j;
    s32 k;
    f32 limit;
    f32 dist;
    f32 d;

    num = 0;
    car = slotCarDerby_Cars;
    for (i = 0; i < CAR_NUM; i++, car++) {
        if ((car->flags & CAR_ACTIVE) && (car->state == CAR_RACE || car->state == CAR_GOAL)) {
            list.hit[num] = 0;
            list.no[num] = i;
            dist = car->start + car->dist;
            list.dist[num] = fmod(dist, slotCarDerby_TrackTotal);
            num++;
        }
    }
    if (num < 2) {
        return num;
    }
    limit = slotCarDerby_Game.state == DERBY_GAME_RACE ? 15.0f : 30.0f;
    for (i = 0; i < num; i++) {
        for (j = 0; j < num; j++) {
            if (i != j) {
                dist = list.dist[j] - list.dist[i];
                if (dist < 0.0) {
                    dist += slotCarDerby_TrackTotal;
                }
                if (!(dist > SMALLEST_DIST)) {
                    car = &slotCarDerby_Cars[list.no[i]];
                    other = &slotCarDerby_Cars[list.no[j]];
                    dist = 0.0f;
                    for (k = 0; k < 3; k++) {
                        d = (&car->pos.x)[k] - (&other->pos.x)[k];
                        dist += d * d;
                    }
                    if (!(limit < sqrtf(dist))) {
                        list.hit[j] = -1;
                        if (list.hit[i] == 0) {
                            list.hit[i] = 1;
                        }
                    }
                }
            }
        }
    }
    j = num;
    for (i = 0; i < num; i++) {
        if (list.hit[i] != 0) {
            car = &slotCarDerby_Cars[list.no[i]];
            if (list.hit[i] > 0) {
                if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
                    slotCarDerby_CarEffectAdd(2, car);
                }
            } else if (slotCarDerby_Game.state != DERBY_GAME_RACE) {
                car->speed = 13.65f;
            } else {
                car->state = CAR_FALL;
                car->time = car->isStarted = 0;
                j--;
            }
        }
    }
    return j;
}

/* show an effect at the car: 0 fire, 1 smoke, 2 a flash of light */
void slotCarDerby_CarEffectAdd(s16 type, SlotCar *car) {
    f32 offsetZ[3] = { -8.0f, -10.0f, 10.0f };
    f32 offsetY[3] = { -0.0f, -5.0f, 0.0f };
    Vec pos;
    Vec dir;
    Vec rot;
    HuMtx4F mtx;

    slotCarDerby_TrackPosGet(car->start, car->dist, offsetZ[type], &pos, &dir);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    slotCarDerby_DirToRot(&dir, &rot.x);
    if (type < 2) {
        if (type == 0) {
            slotCarDerby_TrackPosGet(car->start, car->dist, car->speed, &pos, &dir);
            HuMtxTransF(mtx, pos.x, pos.y, pos.z);
        } else {
            HuMtxTransF(mtx, car->pos.x, car->pos.y, car->pos.z);
        }
        Hu3DMtxRotApply(mtx, car->rot.x, car->rot.y, car->rot.z);
        slotCarDerby_MtxPosGet(mtx, 0.0f, 0.0f, offsetZ[type], &pos.x);
    }
    pos.y += offsetY[type];
    if (type < 2) {
        slotCarDerby_EffectAdd(type, &pos, &rot);
        if (type == 1 && slotCarDerby_Game.state == DERBY_GAME_RACE) {
            HuAudFXPlayPlayerChecked(0x2AF, car->playerNo);
        }
    } else {
        slotCarDerby_FlashAdd(pos.x * 10.0, pos.y * 10.0, pos.z * 10.0);
    }
}

/* sets the speed of a motion */
void slotCarDerby_MotionSpeedSet(s16 model, f32 time) {
    HmfModel *hmfModel = &HmfModelData[model];

    hmfModel->motionSpeed = time;
}

// Sets up the car of the first player.
void slotCarDerby_Car1Init(omObjData *obj) {
    slotCarDerby_CarInit(obj, 0);
}

// Sets up the car of the second player.
void slotCarDerby_Car2Init(omObjData *obj) {
    slotCarDerby_CarInit(obj, 1);
}

// Sets up the car of the third player.
void slotCarDerby_Car3Init(omObjData *obj) {
    slotCarDerby_CarInit(obj, 2);
}

// Sets up the car of the fourth player.
void slotCarDerby_Car4Init(omObjData *obj) {
    slotCarDerby_CarInit(obj, 3);
}

const char slotCarDerby_BodyName6[] = "c100_1-atama";
const char slotCarDerby_BodyName5[] = "c005_000-bmerge1";
const char slotCarDerby_BodyName4[] = "Luigi1-atama_1";
const char slotCarDerby_BodyName3[] = "c003_000-head_1";
const char slotCarDerby_BodyName2[] = "C002_000b-bmerge10_1";
const char slotCarDerby_BodyName1[] = "c001_000-atama_2";
const char slotCarDerby_BodyName0[] = "atama_2";

/* create the car and the driver of a player */
void slotCarDerby_CarInit(omObjData *obj, s32 playerNo) {
    MgPlayerData *data;
    HmfNodeData *head;
    u32 character;
    s32 file;
    s16 no = playerNo;

    obj->func = slotCarDerby_CarMain;
    obj->work[0] = no;
    OBJ_WORK_ALLOC(obj, MgPlayerData);
    data = obj->data;
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    memset(data->motions, 0, obj->mtncnt * sizeof(MgPlayerMotion));
    character = gPlayers[(s16)playerNo].character;
    if ((slotCarDerby_GameKind == 2) & ((s16)playerNo == 3)) {
        character = 6;
    }
    if (character < 6) {
        s32 dir = CharFileNoTbl[character].motionDir;

        file = CharFileNoTbl[character].model[1];
        dir |= file;
        file = dir;
    } else {
        character = 6;
        file = 0x80000;
    }
    obj->model[1] = ModelRead3(file, 0x6BD);
    obj->model[0] = ModelRead3(slotCarDerby_CarFiles[character] | 0x400000, 0x6B9);
    obj->model[2] = ModelRead3(0xC, 0x68D);
    Hu3DModelScaleSet(obj->model[2], 0.5f, 0.5f, 0.5f);
    Hu3DMotionKill(HmfModelData[obj->model[1]].motionNo);
    head = Hu3DModelObjGroupGet(obj->model[0], "head");
    slotCarDerby_CarHeads[obj->work[0]] = head;
    Hu3DModelObjLink(obj->model[1], slotCarDerby_BodyNames[character], obj->model[0], "head");
    head->pos.y += slotCarDerby_HeadOffsets[character][0];
    head->pos.z += slotCarDerby_HeadOffsets[character][1];
    head->scale.x = slotCarDerby_HeadScales[character];
    head->scale.y = slotCarDerby_HeadScales[character];
    head->scale.z = slotCarDerby_HeadScales[character];
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.4f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    data->loopCount = 0xFFFF;
    MgPlayerMotionRegister(obj, 0, 0x400014, 1, 0);
    HmfModelData[obj->model[0]].motionNo = 0;
    data->padNo = gPlayers[no].port;
    slotCarDerby_CarSetup(obj);
    slotCarDerby_CarGet(obj)->character = character;
    slotCarDerby_CarIntroStep[obj->work[1]] = 0;
    slotCarDerby_CarIntroRot[obj->work[1]] = -30.0f;
    slotCarDerby_CarIntroY[obj->work[1]] = ((3 - obj->work[1]) * 10 + 100) * 40.0 + 6.0;
    slotCarDerby_SpeedCreate(character, obj->work[0]);
}

/* one step of a car: it drops onto the track first */
void slotCarDerby_CarMain(omObjData *obj) {
    SlotCar *car;
    s32 speed;

    if (slotCarDerby_IsGameClosed != 0) {
        return;
    }
    car = slotCarDerby_CarGet(obj);
    speed = 0;
    if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
        speed = slotCarDerby_CarPowerGet(obj);
    }
    slotCarDerby_CarUpdate(obj, speed);
    if (slotCarDerby_Game.state == DERBY_GAME_INTRO) {
        switch (slotCarDerby_CarIntroStep[obj->work[1]]) {
            case 0:
                slotCarDerby_CarIntroY[obj->work[1]] -= 40.0;
                if (slotCarDerby_CarIntroY[obj->work[1]] <= 6.0) {
                    slotCarDerby_CarIntroY[obj->work[1]] = 6;
                    slotCarDerby_CarIntroStep[obj->work[1]]++;
                }
                break;
            case 1:
                slotCarDerby_CarIntroRot[obj->work[1]] += 5.0f;
                slotCarDerby_CarIntroY[obj->work[1]] -= 1.0f;
                if (slotCarDerby_CarIntroRot[obj->work[1]] >= 0.0) {
                    slotCarDerby_CarIntroRot[obj->work[1]] = 0.0f;
                    slotCarDerby_CarIntroY[obj->work[1]] = 0;
                    slotCarDerby_CarIntroStep[obj->work[1]]++;
                }
                break;
            case 2:
                MgPlayerEffectPlay(obj, 2, obj->trans.x - 20.0, obj->trans.y - 30.0, obj->trans.z, 0.0f, 0.0f);
                HmfModelData[obj->model[2]].motionSpeed *= 2.0;
                HuAudFXPlay(0x2B2);
                slotCarDerby_CarIntroStep[obj->work[1]]++;
                break;
        }
        obj->rot.x += slotCarDerby_CarIntroRot[obj->work[1]];
        obj->trans.y += slotCarDerby_CarIntroY[obj->work[1]];
    }
    if (car->seWait != 0) {
        car->seWait--;
    }
    MgPlayerMotionUpdate(obj);
    MgPlayerEffectRewind(obj);
}

/* returns how far the stick of a player is pushed, as a speed from 0 to 100 */
s32 slotCarDerby_CarPowerGet(omObjData *obj) {
    SlotCar *car;
    s32 speed;
    s32 step;
    s32 isNew;
    s32 temp;
    s32 base;
    u8 level;
    u8 skill;
    u8 slow;
    s8 port;

    car = slotCarDerby_CarGet(obj);
    car->isHuman = 0;
    level = gPlayers[obj->work[0]].cpu_difficulty & 3;
    skill = level + 1;
    slow = 5 - level;
    port = ((MgPlayerData *)obj->data)->padNo;
    if (!(gPlayers[obj->work[0]].flags & PLAYER_IS_CPU)) {
        temp = kmc_sqrtf(HuPadStkX[port] * HuPadStkX[port] + HuPadStkY[port] * HuPadStkY[port]) / 64.0f * 5.0f;
        if (temp > 5) {
            temp = 5;
        }
        speed = slotCarDerby_SpeedLevels[temp];
        if (speed != 0) {
            speed += slotCarDerby_PlaceSpeeds[car->place];
        }
        if (speed > 100) {
            speed = 100;
        }
        car->isHuman = 1;
        if (speed < 10 || speed > 90) {
            rand16();
        }
    } else if (slotCarDerby_GameKind == 0) {
        step = 1600 - slow * 200;
        if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
            speed = car->comGoal;
            isNew = 0;
            if (car->comStep == 0) {
                level = RANDOM(100) < slow * 8; // level is not needed any more here
                isNew = level;
                car->comError = RANDOM(skill * 25 + 10);
            } else if (car->overSpeed == 0 && (car->comStep & 7) == 1) {
                isNew = 1;
            }
            if (isNew) {
                speed = 10000 - (slotCarDerby_TrackSpeedGet(car->start + car->dist + 40.0) + slotCarDerby_PlaceSpeeds[car->place]) * 100;
                if (speed < 0) {
                    speed = 0;
                }
                isNew = slow + 1;
                if (isNew > 4) {
                    isNew = 4;
                }
                base = 9900 - RANDOM(300);
                speed = base - speed * isNew / 4 - car->comError;
            }
            if (car->overSpeed == 0) {
                car->comReact = slow * 6 + RANDOM(slow * 6) + car->comError * 0.03;
            } else {
                if (car->overSpeed > skill * 6 - car->comReact) {
                    speed = 0;
                    car->comStep = 0;
                }
                step = 4500 / (car->comReact + 1) - RANDOM(slow * 100) - car->comError * 0.5;
            }
            car->comGoal = speed;
        }
        if (car->comGoal > car->comSpeed) {
            car->comSpeed += step;
            if (car->comSpeed > car->comGoal) {
                car->comSpeed = car->comGoal;
            }
        } else {
            car->comSpeed -= step;
            if (car->comSpeed < car->comGoal) {
                car->comSpeed = car->comGoal;
            }
        }
        speed = car->comSpeed * 0.01;
        car->comStep++;
    } else {
        if (car->character == 6) {
            slow = 1;
            if (slotCarDerby_IsComOn != 0 && car->comTime < car->comError * 4 + 390) {
                slow = 2;
            }
        } else {
            slow = 3;
            if (slotCarDerby_IsComOn != 0 && car->comTime > 600 - car->comError * 2) {
                slow = 5;
            }
        }
        if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
            speed = car->comGoal;
            if (car->overSpeed == 0 && (car->comStep & 7) == 1) {
                speed = 9800 - RANDOM(280);
                speed -= slow * 200;
                if (level == 5) {
                    speed -= car->comError * 5;
                }
            }
            if (car->comTime == 0) {
                car->comError = RANDOM(skill * 25 + 10);
                if (slotCarDerby_IsComOn != 0 && car->character == 6) {
                    speed = 10000;
                }
            }
            if (car->overSpeed == 0) {
                car->comReact = slow * 5 + RANDOM(slow * 2) + car->comError * 0.03;
            } else {
                if (car->overSpeed > skill * 6 - car->comReact) {
                    speed = 0;
                    car->comStep = 0;
                }
                rand16();
            }
            car->comGoal = speed;
        }
        if (car->comGoal > car->comSpeed) {
            car->comSpeed += 1700 - slow * 200;
            if (car->comSpeed > car->comGoal) {
                car->comSpeed = car->comGoal;
            }
        } else {
            car->comSpeed -= 1700 - slow * 200;
            if (car->comSpeed < car->comGoal) {
                car->comSpeed = car->comGoal;
            }
        }
        speed = car->comSpeed * 0.01;
        car->comStep++;
        car->comTime++;
    }
    if (speed < 0) {
        speed = 0;
    } else if (speed > 100) {
        speed = 100;
    }
    return speed;
}

/* move a car; speed is 0 to 100 */
void slotCarDerby_CarUpdate(omObjData *obj, s32 speed) {
    HuMtx4F mtx;
    HuMtx4F dirMtx;
    Vec rot;
    Vec pos;
    SlotCar *car;
    HmfNodeData *head;
    f32 power;
    f32 angle;

    power = speed * 0.01;
    car = slotCarDerby_CarGet(obj);
    if (car->state == CAR_WAIT && slotCarDerby_Game.state == DERBY_GAME_RACE) {
        car->state = CAR_RACE;
        car->time = car->isStarted = 0;
    }
    switch (car->state) {
        case CAR_GONE:
            slotCarDerby_SpeedSet(obj->work[0], -1.0f);
            break;
        case CAR_RACE:
            slotCarDerby_CarRace(obj, power);
            break;
        case CAR_GOAL:
            slotCarDerby_CarGoal(obj);
            break;
        case CAR_FALL:
            slotCarDerby_CarFall(obj);
            break;
        case CAR_WAIT:
            slotCarDerby_CarWait(obj);
            break;
    }
    car->time++;
    if (car->flags & CAR_ON_ROAD) {
        car->rollAngle -= 24.0;
        if (car->rollAngle < 0.0) {
            if (car->overSpeed != 0 || car->stall != 0) {
                car->rollAngle += 360.0;
            } else {
                car->rollAngle = 0.0f;
            }
        }
        if (car->stall != 0) {
            angle = sindf(car->rollAngle) * 45.0;
        } else {
            angle = car->overSpeed;
            if (angle > 20.0f) {
                angle = 20.0f;
            }
            angle = (angle + 40.0f) * sindf(car->rollAngle);
        }
        HuMtxIdentF(mtx);
        HuMtxIdentF(dirMtx);
        HuMtxRotAxisF(mtx, angle + car->spin, 0.0f, 1.0f, 0.0f);
        mtx[3][3] = 1.0f;
        slotCarDerby_DirToRot(&car->dir, &rot.x);
        Hu3DMtxRotApply(dirMtx, rot.x, rot.y, rot.z);
        HuMtxCatF(mtx, dirMtx, mtx);
        slotCarDerby_MtxToRot(mtx, &car->rot);
        power = car->speed / CAR_MAX_SPEED * 2.5;
        slotCarDerby_MotionSpeedSet(obj->model[0], power);
        if (((car->time + car->playerNo) & 3) == 0 && car->rollAngle != 0.0f) {
            slotCarDerby_CarEffectAdd(1, car);
        }
        head = slotCarDerby_CarHeads[obj->work[0]];
        if (car->state == CAR_GOAL) {
            car->spinTime = 0;
        }
        if (head != (HmfNodeData *)-1 && car->spinTime == 0) {
            head->rot.x = car->headRot.x;
            head->rot.z = car->headRot.z;
            slotCarDerby_TrackPosGet(car->start, car->dist, car->speed * 12.0f + 1.0, &pos, &rot);
            pos.x -= car->pos.x;
            pos.y -= car->pos.y;
            pos.z -= car->pos.z;
            slotCarDerby_DirToRot(&pos, &rot.x);
            angle = rot.y - car->rot.y;
            if (angle < 0.0) {
                angle += 360.0;
            }
            if (angle > 180.0) {
                angle -= 360.0;
            }
            head->rot.y = angle * 0.75;
            HuMtxTransF(head->mtx, head->basePos.x, head->basePos.y, head->basePos.z);
            Hu3DMtxRotApply(head->mtx, head->rot.x, head->rot.y, head->rot.z);
            Hu3DMtxScaleApply(head->mtx, head->scale.x, head->scale.y, head->scale.z);
        }
    }
    if (car->blink != 0) {
        HmfModelData[obj->model[0]].attr ^= 4;
        if (--car->blink == 0) {
            HmfModelData[obj->model[0]].attr |= 4;
            HmfModelData[obj->model[0]].motionAttr |= 1;
            car->state = CAR_GONE;
        }
    }
    obj->trans.x = car->pos.x * 10.0;
    obj->trans.y = car->pos.y * 10.0;
    obj->trans.z = car->pos.z * 10.0;
    obj->rot.x = car->rot.x;
    obj->rot.y = car->rot.y;
    obj->rot.z = car->rot.z;
}

/* turn the head of the driver to the point that is ahead */
void slotCarDerby_DriverHeadTurn(SlotCar *car, f32 ahead) {
    Vec pos;
    Vec dir;
    Vec rot;
    f32 angle;

    slotCarDerby_TrackPosGet(car->start, car->dist, ahead, &pos, &dir);
    slotCarDerby_DirToRot(&car->dir, &pos.x);
    slotCarDerby_DirToRot(&dir, &rot.x);
    car->headRot.y = pos.y;
    angle = rot.y - pos.y;
    if (angle < 0.0f) {
        angle += 360.0;
    }
    if (angle > 180.0) {
        angle -= 360.0;
    }
    car->headRot.z = angle * 0.3;
}

/* a car in the race; power is 0 to 1 */
void slotCarDerby_CarRace(omObjData *obj, f32 power) {
    Vec pos;
    Vec dir;
    f32 accel[CAR_NUM] = { CAR_MAX_SPEED / 150, CAR_MAX_SPEED / 120, CAR_MAX_SPEED / 90, CAR_MAX_SPEED / 60 };
    SlotCar *car;
    f32 speed;
    f32 step;
    f32 dist;
    f32 pitch;
    s32 limit;

    car = slotCarDerby_CarGet(obj);
    if (car->spinTime != 0) {
        power = 0.1f;
        car->spinTime--;
    }
    if (car->time == 0 && car->isStarted == 0) {
        car->isStarted = 1;
        if (power != 0.0f) {
            car->stall = 1;
            HuAudFXPlayPlayerChecked(0x2AC, car->playerNo);
        }
    }
    step = power * CAR_MAX_SPEED;
    if (car->speed < step) {
        speed = car->speed + accel[car->place];
        if (speed > step) {
            speed = step;
        }
    } else if (car->speed > step) {
        if (car->slide != 0) {
            speed = car->speed - (f32)(20 - car->slide) / 10.0 * (CAR_MAX_SPEED * 0.06);
        } else {
            speed = car->speed - CAR_MAX_SPEED * 0.06;
        }
        if (speed < step) {
            speed = step;
        }
    } else {
        speed = car->speed;
    }
    car->speed = speed;
    step = speed;
    if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
        if (car->seNo < 0 && car->seWait == 0) {
            car->seNo = HuAudFXPlayPlayerChecked(0x2AE, car->playerNo);
        }
        if (car->seNo >= 0) {
            if (slotCarDerby_SoundCheck(car->seNo) == 0) {
                car->seNo = HuAudFXPlayPlayerChecked(0x2AE, car->playerNo);
            }
            pitch = speed / CAR_MAX_SPEED - 0.2;
            if (pitch >= 0.0) {
                pitch = pitch / 0.8 * 1000.0 - 400.0;
            } else {
                pitch = pitch / 0.2 * 1400.0 - 400.0;
            }
            HuAudFXPitchSet(car->seNo, (s16)pitch);
        }
    }
    if (car->stall != 0) {
        speed = 0.0f;
        car->speed = speed;
        step = speed;
        if (++car->stall > 30) {
            car->stall = 0;
        }
    }
    dist = car->dist;
    car->dist = slotCarDerby_TrackPosGet(car->start, dist, step, &car->pos, &car->dir);
    if (car->flags & CAR_LAP_END) {
        if (slotCarDerby_GameKind == 0) {
            HmfModelData[obj->model[0]].attr ^= 4;
        }
    } else if (dist > slotCarDerby_TrackTotal * 0.9 && car->dist < slotCarDerby_TrackTotal * 0.1) {
        car->flags |= CAR_LAP_END;
        if (car->rank == 0) {
            car->rank = slotCarDerby_NextRank++;
            if (car->rank == 1) {
                HuAudFXPlay(0x4AD);
                slotCarDerby_IsGoalPassed = 1;
                slotCarDerby_IsWinnerIn = 1;
            }
        }
        car->overSpeed = 0;
        slotCarDerby_Game.viewTime = 60;
        slotCarDerby_NewRecordNum += slotCarDerby_RecordStop(car->playerNo, 1);
    }
    if (car->spinTime != 0 && car->speed < CAR_MAX_SPEED * 0.2) {
        slotCarDerby_SpeedSet(obj->work[0], 0.0f);
    } else {
        slotCarDerby_SpeedSet(obj->work[0], car->speed / CAR_MAX_SPEED);
    }
    limit = slotCarDerby_TrackSpeedGet(car->dist + car->start) + slotCarDerby_PlaceSpeeds[car->place];
    if (limit > 100) {
        limit = 100;
    }
    speed = (f32)limit * CAR_MAX_SPEED / 100.0;
    if (speed < step && (!(car->flags & CAR_LAP_END) & (power != 0.0f))) {
        if (car->overSpeed == 0) {
            omVibrate(car->playerNo, 10, 0, 10);
        } else if ((car->overSpeed & 3) == 0) {
            omVibrate(car->playerNo, 2, 3, 10);
        }
        if (car->overSpeed++ > 25) {
            if (power > 0.0f) {
                car->spinTime = 40;
                car->spin = 0.0f;
            }
            car->overSpeed = 0;
            omVibrate(car->playerNo, 20, 0, 20);
            HuAudFXPlayPlayerChecked(0x2AF, car->playerNo);
        }
    } else {
        car->overSpeed = 0;
    }
    if (car->overSpeed > 7) {
        car->slide = car->overSpeed - 6;
    }
    if (car->slide != 0) {
        car->slide--;
        if (car->slide < 0) {
            car->slide = 0;
        }
    }
    car->flags |= CAR_ON_ROAD;
    if (car->spinTime == 0) {
        slotCarDerby_DriverHeadTurn(car, -car->speed * 16.0f);
        car->spin = 0.0f;
    } else {
        car->headRot.y = 0.0f;
        car->spin += 27.0;
        if (car->spin > 360.0f) {
            car->spin -= 360.0f;
        }
        if ((car->spinTime & 3) == 0) {
            slotCarDerby_CarEffectAdd(1, car);
        }
    }
    if (slotCarDerby_Game.state != DERBY_GAME_NOBODY && slotCarDerby_Game.state != DERBY_GAME_TIME_UP) {
        slotCarDerby_CameraPointAdd(&car->pos.x, 0.15f);
    }
    slotCarDerby_TrackPosGet(car->start, car->dist, 40.0f, &pos, &dir);
    if (slotCarDerby_Game.state != DERBY_GAME_NOBODY && slotCarDerby_Game.state != DERBY_GAME_TIME_UP) {
        if (car->place == 0) {
            pos.y -= 10.0;
            slotCarDerby_CameraPointAdd(&pos.x, 0.3f);
        } else {
            pos.y -= 10.0;
            slotCarDerby_CameraPointAdd(&pos.x, 0.15f);
        }
    }
    if ((car->time & 0xF) == 0 && car->speed >= CAR_MAX_SPEED * 0.9) {
        slotCarDerby_CarEffectAdd(0, car);
    }
}

/* a car after the race */
void slotCarDerby_CarGoal(omObjData *obj) {
    Vec pos;
    Vec dir;
    Vec rot;
    Vec offset[3] = {
        { 20.0f, 0.0f, 0.0f },
        { -20.0f, 0.0f, 0.0f },
        { 0.0f, 20.0f, 0.0f },
    };
    SlotCar *car;
    s32 i;

    car = slotCarDerby_CarGet(obj);
    HmfModelData[obj->model[0]].attr &= ~4;
    car->speed += CAR_MAX_SPEED / 60;
    if (car->speed > CAR_MAX_SPEED * 0.8) {
        car->speed = CAR_MAX_SPEED * 0.8;
    }
    slotCarDerby_SpeedSet(obj->work[0], car->speed / CAR_MAX_SPEED);
    if (car->seNo >= 0) {
        HuAudFXFadeOut(car->seNo, 20);
    }
    car->seNo = -1;
    car->dist = slotCarDerby_TrackPosGet(car->start, car->dist, car->speed, &car->pos, &car->dir);
    slotCarDerby_DriverHeadTurn(car, -car->speed * 16.0f);
    car->spin = 0.0f;
    if (car->rank == 1) {
        slotCarDerby_TrackPosGet(car->start, car->dist, car->speed * 10.0f, &pos, &dir);
        slotCarDerby_DirToRot(&car->dir, &pos.x);
        slotCarDerby_DirToRot(&dir, &rot.x);
        car->spin = rot.y - pos.y;
        if (slotCarDerby_GameKind == 0) {
            slotCarDerby_CameraPointAdd(&car->pos.x, 0.5f);
        }
        slotCarDerby_TrackPosGet(car->start, car->dist, car->isHuman ? 80.0f : 20.0f, &pos, &dir);
        for (i = 0; i < 3; i++) {
            dir.x = pos.x + offset[i].x;
            dir.y = pos.y + offset[i].y;
            dir.z = pos.z + offset[i].z;
            if (slotCarDerby_GameKind == 0) {
                slotCarDerby_CameraPointAdd(&dir.x, 0.2f);
            }
        }
        if ((car->time & 0xF) == 0) {
            slotCarDerby_CarEffectAdd(0, car);
        }
    }
    car->flags |= CAR_ON_ROAD;
}

/* a car that falls off the track */
void slotCarDerby_CarFall(omObjData *obj) {
    Vec rot;
    Vec pos;
    f32 height;
    SlotCar *car;
    s16 isFloor;
    s16 j;
    s16 i;

    car = slotCarDerby_CarGet(obj);
    slotCarDerby_SpeedSet(obj->work[0], 0.0f);
    if (car->time == 0 && car->isStarted == 0) {
        slotCarDerby_RecordStop(car->playerNo, 0);
        car->rank = 4;
        car->flags |= CAR_OUT;
        if (car->seNo >= 0) {
            HuAudFXStop(car->seNo);
        }
        HuAudFXPlayPlayerChecked(0x2AD, car->playerNo);
        car->seNo = car->unk78 = -1;
        omVibrate(car->playerNo, 30, 0, 30);
        CharFXPlayPlayer(0x111, obj->work[0]);
        car->vel.x = car->dir.x * 8.0;
        car->vel.y = car->dir.y * 8.0 + 8.0;
        car->vel.z = car->dir.z * 8.0;
    }
    for (i = 0; i < 3; i++) {
        (&car->pos.x)[i] += (&car->vel.x)[i];
        (&rot.x)[i] = -(&car->vel.x)[i];
    }
    car->vel.y -= 1.0;
    if (car->vel.y < -20.0) {
        car->vel.y = -20.0f;
    }
    if (car->vel.y < 0.0f) {
        isFloor = slotCarDerby_TrackFloorGet(&car->pos.x, &height);
        if (isFloor != 0) {
            if (isFloor > 0) {
                car->pos.y = height;
                car->vel.y = 8.0f;
                rot.x = 30.0f;
                rot.y = guRandom() % 90;
                rot.z = 0.0f;
                pos.y = car->pos.y;
                for (j = 0; j < 3; j++) {
                    pos.x = car->pos.x + cosdf(rot.y) * 20.0f * 0.5;
                    pos.z = car->pos.z + sindf(rot.y) * 20.0f * 0.5;
                    slotCarDerby_EffectAdd(1, &pos, &rot);
                    rot.y = fmod(rot.y + 120.0, 360.0);
                }
            }
        } else if (car->blink == 0) {
            car->blink = 30;
        }
    }
    car->rot.y = fmod(car->rot.y + 30.0, 360.0);
    car->rot.z = fmod(car->rot.z + 15.0, 360.0);
    car->flags &= ~CAR_ON_ROAD;
    if (slotCarDerby_Game.state != DERBY_GAME_NOBODY && slotCarDerby_Game.state != DERBY_GAME_TIME_UP && car->blink == 0) {
        slotCarDerby_CameraPointAdd(&car->pos.x, 0.2f);
    }
}

/* a car that waits for the start */
void slotCarDerby_CarWait(omObjData *obj) {
    SlotCar *car;

    car = slotCarDerby_CarGet(obj);
    if (car->time == 0 && car->isStarted == 0) {
        slotCarDerby_TrackPosGet(car->start, 0.0f, 0.0f, &car->pos, &car->dir);
        car->flags |= CAR_ON_ROAD;
    }
    car->headRot.y = car->rot.y;
    car->headRot.x = car->headRot.z = 0.0f;
    if (car->seNo < 0 && car->seWait <= 0) {
        car->seNo = HuAudFXPlayPlayerChecked(0x2AE, car->playerNo);
        HuAudFXPitchSet(car->seNo, -1800);
    }
}

/* returns the highest safe speed at a point of the track */
s32 slotCarDerby_TrackSpeedGet(f32 pos) {
    SlotCarCurve *curve;
    s32 type;

    if (pos >= 0.0f) {
        pos = fmod(pos, slotCarDerby_TrackTotal);
    } else {
        pos += slotCarDerby_TrackTotal;
    }
    type = 6;
    for (curve = slotCarDerby_TrackCurves[slotCarDerby_TrackNo]; curve->from != CURVE_END; curve++) {
        if (slotCarDerby_TrackDists[curve->from] <= pos && pos < slotCarDerby_TrackDists[curve->to]) {
            type = curve->type;
            break;
        }
    }
    return slotCarDerby_SpeedLevels[type] + 1;
}

/* find the point that is step ahead of dist; returns its distance from start */
f32 slotCarDerby_TrackPosGet(f32 start, f32 dist, f32 step, Vec *pos, Vec *dir) {
    Vec *from;
    Vec *to;
    f32 point;
    f32 sum;
    f32 prev;
    f32 t;
    f32 ratio;
    s16 i;
    s16 next;

    dist += step;
    if (dist >= 0.0f) {
        dist = fmod(dist, slotCarDerby_TrackTotal);
    } else {
        dist += slotCarDerby_TrackTotal;
    }
    point = start + dist;
    if (point >= 0.0f) {
        point = fmod(point, slotCarDerby_TrackTotal);
    } else {
        point += slotCarDerby_TrackTotal;
    }
    prev = 0.0f;
    sum = 0.0f;
    for (i = 0; i < slotCarDerby_TrackPointNum; i++) {
        sum += slotCarDerby_TrackLengths[i];
        if (point <= sum) {
            break;
        }
        prev = sum;
    }
    if (i >= slotCarDerby_TrackPointNum) {
        i = 0;
        point -= slotCarDerby_TrackTotal;
        prev = 0.0f;
    }
    point -= prev;
    ratio = point / slotCarDerby_TrackLengths[i];
    t = fabsf(ratio);
    if (t >= 0.5) {
        t -= 0.5;
    } else {
        t += 0.5;
        i = i != 0 ? i - 1 : slotCarDerby_TrackPointNum - 1;
    }
    if (i < slotCarDerby_TrackPointNum - 1) {
        next = i + 1;
    } else {
        next = 0;
    }
    point = t;
    if (point < 0.5) {
        t = 2.0 * point;
        from = &slotCarDerby_TrackCenters[i];
        to = &slotCarDerby_Track[next];
    } else {
        t = t - 0.5;
        t = 2.0 * t;
        from = &slotCarDerby_Track[next];
        to = &slotCarDerby_TrackCenters[next];
    }
    pos->x = t * (to->x - from->x) + from->x;
    pos->y = t * (to->y - from->y) + from->y;
    pos->z = t * (to->z - from->z) + from->z;
    slotCarDerby_CurveDirGet(point, &slotCarDerby_TrackCenters[i].x, &slotCarDerby_Track[next].x, &slotCarDerby_TrackCenters[next].x, &dir->x);
    return dist;
}

/* find the highest track piece under a point: 0 none, -1 all are above, 1 height is set */
s32 slotCarDerby_TrackFloorGet(f32 *pos, f32 *height) {
    Vec *middle;
    f32 *length;
    f32 x;
    f32 y;
    f32 z;
    f32 lowest;
    f32 size;
    s32 isFound;
    s32 i;

    lowest = 30000.0f;
    middle = slotCarDerby_TrackCenters;
    length = slotCarDerby_TrackLengths;
    x = *pos++;
    y = *pos++;
    z = *pos;
    isFound = 0;
    for (i = 0; i < slotCarDerby_TrackPointNum; i++, middle++) {
        size = *length++ * 0.75;
        if (abs(middle->x - x) < size && abs(middle->z - z) < size) {
            isFound = 1;
            if (y <= middle->y && middle->y < lowest) {
                lowest = middle->y;
            }
        }
    }
    if (!isFound) {
        return 0;
    }
    if (lowest == 30000.0f) {
        return -1;
    }
    *height = lowest;
    return 1;
}

/* a point of a curve through three points, one axis */
f32 slotCarDerby_CurveGet(f32 t, f32 a, f32 b, f32 c) {
    f32 inv = 1.0 - t;

    return inv * inv * a + 2.0 * (inv * t * b) + t * t * c;
}

/* a point of a curve through three points */
void slotCarDerby_CurvePosGet(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out) {
    s32 i;

    for (i = 0; i < 3; i++) {
        *out++ = slotCarDerby_CurveGet(t, *p0++, *p1++, *p2++);
    }
}

/* the direction of a curve, one axis */
f32 slotCarDerby_CurveSlopeGet(f32 t, f32 a, f32 b, f32 c) {
    return 2.0 * ((t - 1.0) * a + (1.0 - 2.0 * t) * b + t * c);
}

/* the direction of a curve, with length 1 */
void slotCarDerby_CurveDirGet(f32 t, f32 *a, f32 *b, f32 *c, f32 *out) {
    f32 v[3];
    f32 len;
    s32 i;

    for (i = 0; i < 3; i++) {
        v[i] = slotCarDerby_CurveSlopeGet(t, *a++, *b++, *c++);
    }
    len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (len != 0.0f) {
        len = 1.0 / len;
        for (i = 0; i < 3; i++) {
            *out++ = len * v[i];
        }
    } else {
        *out++ = 0.0f;
        *out++ = 0.0f;
        *out = 1.0f;
    }
}

/* returns a direction in degrees, 0 to 360 */
f32 slotCarDerby_AngleGet(f32 x, f32 y) {
    f32 angle = atan2df(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

/* turns a direction into angles */
void slotCarDerby_DirToRot(Vec *dir, f32 *out) {
    f32 xz = sqrtf(dir->x * dir->x + dir->z * dir->z);

    *out++ = slotCarDerby_AngleGet(xz, -dir->y);
    *out++ = slotCarDerby_AngleGet(dir->z, dir->x);
    *out = 0.0f;
}

/* moves a point with a matrix */
void slotCarDerby_MtxPosGet(HuMtx4F mtx, f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    *out++ = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    *out = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

/* read the angles of a matrix */
void slotCarDerby_MtxToRot(HuMtx4F mtx, Vec *rot) {
    f32 sinY;
    f32 cosY;

    rot->x = slotCarDerby_AngleGet(mtx[2][2], mtx[1][2]);
    rot->z = slotCarDerby_AngleGet(mtx[0][0], mtx[0][1]);
    sinY = -mtx[0][2];
    cosY = sqrtf(ABS(1.0 - sinY * sinY));
    if (rot->x > 90.0 && rot->x < 270.0 && rot->z > 90.0 && rot->z < 270.0) {
        rot->x = fmod(rot->x + 180.0, 360.0);
        rot->z = fmod(rot->z + 180.0, 360.0);
        cosY = -cosY;
    }
    rot->y = slotCarDerby_AngleGet(cosY, sinY);
}

/* place the camera at the start position of the course */
void slotCarDerby_CameraInit(void) {
    f32 *start[3] = { slotCarDerby_CameraStarts[0], slotCarDerby_CameraStarts[1], slotCarDerby_CameraStarts[2] };
    f32 *src;
    s32 no;
    SlotCarView *view;
    SlotCarView *shown;
    f32 d;
    f32 sum;

    gCameraList->fov = 45.0f;
    gCameraList->near = 80.0f;
    gCameraList->far = 16000.0f;
    gCameraList->up.x = gCameraList->up.z = 0.0f;
    gCameraList->up.y = 1.0f;
    no = 0;
    view = &slotCarDerby_Views[no];
    src = start[slotCarDerby_TrackNo];
    slotCarDerby_Views[no].at[0] = view[1].at[0] = *src++;
    slotCarDerby_Views[no].at[1] = view[1].at[1] = *src++;
    slotCarDerby_Views[no].at[2] = view[1].at[2] = *src++;
    slotCarDerby_Views[no].eye[0] = view[1].eye[0] = *src++;
    slotCarDerby_Views[no].eye[1] = view[1].eye[1] = *src++;
    slotCarDerby_Views[no].eye[2] = view[1].eye[2] = *src;
    d = slotCarDerby_Views[no].eye[0] - slotCarDerby_Views[no].at[0];
    sum = d * d;
    d = slotCarDerby_Views[no].eye[1] - slotCarDerby_Views[no].at[1];
    sum += d * d;
    d = slotCarDerby_Views[no].eye[2] - slotCarDerby_Views[no].at[2];
    sum += d * d;
    shown = &view[1];
    view->dist = shown->dist = sqrtf(sum);
    slotCarDerby_CameraPointNum = 0;
}

/* add a point that the camera has to show in this frame */
void slotCarDerby_CameraPointAdd(f32 *pos, f32 speed) {
    if (slotCarDerby_CameraPointNum < VIEW_POINT_MAX) {
        slotCarDerby_CameraPoints[slotCarDerby_CameraPointNum].pos[0] = *pos++;
        slotCarDerby_CameraPoints[slotCarDerby_CameraPointNum].pos[1] = *pos++;
        slotCarDerby_CameraPoints[slotCarDerby_CameraPointNum].pos[2] = *pos;
        slotCarDerby_CameraPoints[slotCarDerby_CameraPointNum].speed = speed;
        slotCarDerby_CameraPointNum++;
    }
}

/* the same with whole numbers, 100 for 1.0 */
void slotCarDerby_CameraPointAddInt(s32 x, s32 y, s32 z, s32 speed) {
    Vec pos;

    pos.x = x * 0.01;
    pos.y = y * 0.01;
    pos.z = z * 0.01;
    slotCarDerby_CameraPointAdd(&pos.x, speed * 0.01);
}

/* move the camera so that it shows all points */
void slotCarDerby_CameraMain(Vec *pos) {
    f32 max[3];
    f32 min[3];
    HuMtx4F mtx;
    Vec out;
    Vec up;
    SlotCarView *view;
    SlotCarView *shown;
    Vec *point;
    f32 *high;
    f32 *low;
    f32 speed;
    f32 rise;
    f32 dist;
    f32 value;
    f64 slope;
    s32 no;
    s32 i;
    s32 j;

    rise = 0.0f;
    no = 0;
    view = &slotCarDerby_Views[no];
    slotCarDerby_Views[no].eye[0] = pos->x;
    slotCarDerby_Views[no].eye[1] = pos->y;
    slotCarDerby_Views[no].eye[2] = pos->z;
    up.x = up.z = 0.0f;
    up.y = 1.0f;
    shown = view + 1;
    if (slotCarDerby_IsCameraInit != 0) {
        slotCarDerby_IsCameraInit = 0;
        slotCarDerby_ViewZMax = 0.0f;
        slotCarDerby_ViewZMin = 0.0f;
        point = slotCarDerby_Track;
        for (i = 0; i < slotCarDerby_TrackPointNum; i++, point++) {
            if (point->z > slotCarDerby_ViewZMax) {
                slotCarDerby_ViewZMax = point->z;
            }
            if (point->z < slotCarDerby_ViewZMin) {
                slotCarDerby_ViewZMin = point->z;
            }
        }
        slotCarDerby_ViewZRange = fabsf(slotCarDerby_ViewZMax - slotCarDerby_ViewZMin);
    }
    speed = 0.0f;
    if (slotCarDerby_CameraPointNum != 0) {
        for (i = 0; i < 3; i++) {
            max[i] = -30000.0f;
            min[i] = 30000.0f;
        }
        for (i = 0; i < slotCarDerby_CameraPointNum; i++) {
            high = max;
            low = min;
            for (j = 0; j < 3; j++) {
                if (slotCarDerby_CameraPoints[i].pos[j] > *high) {
                    *high = slotCarDerby_CameraPoints[i].pos[j];
                }
                if (slotCarDerby_CameraPoints[i].pos[j] < *low) {
                    *low = slotCarDerby_CameraPoints[i].pos[j];
                }
                high++;
                low++;
            }
        }
        if (slotCarDerby_Game.state == DERBY_GAME_GOAL) {
            view->eye[1] = 170.0 - view->at[2] / 1.5;
            rise = 0.3f;
        } else if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
            view->eye[2] += view->at[2] * 0.5;
            rise = (shown->eye[2] - slotCarDerby_ViewZMax) / slotCarDerby_ViewZRange;
        }
        for (i = 0; i < 3; i++) {
            view->at[i] = min[i] + (max[i] - min[i]) * 0.5;
            view->eye[i] -= view->at[i];
        }
        if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
            view->eye[0] = 0.0f;
        }
        for (i = 0; i < slotCarDerby_CameraPointNum; i++) {
            for (j = 0; j < 3; j++) {
                slotCarDerby_CameraPoints[i].pos[j] -= view->at[j];
            }
        }
        HuMtxLookAtF(mtx, view->eye[0], view->eye[1], view->eye[2], 0.0f, 0.0f, 0.0f, up.x, up.y, up.z);
        mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
        dist = 0.0f;
        slope = sindf(gCameraList->fov * 0.5) / cosdf(gCameraList->fov * 0.5);
        for (i = 0; i < slotCarDerby_CameraPointNum; i++) {
            slotCarDerby_MtxPosGet(mtx, slotCarDerby_CameraPoints[i].pos[0], slotCarDerby_CameraPoints[i].pos[1], slotCarDerby_CameraPoints[i].pos[2], &out.x);
            max[0] = fabs(fabs(out.x) / slope) + out.z;
            max[1] = fabs(fabs(out.y) / slope) + out.z;
            value = max[0] >= max[1] ? max[0] : max[1];
            max[2] = value;
            max[2] = max[2] * (1.0 - max[2] / 6000.0 * 0.3);
            if (max[2] > dist) {
                dist = max[2];
            }
        }
        dist *= 1.0 / 0.65;
        if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
            if (slotCarDerby_CameraDistAdd < 5.0) {
                slotCarDerby_CameraDistAdd += 0.5;
            }
        } else if (slotCarDerby_CameraDistAdd > 0.0) {
            slotCarDerby_CameraDistAdd -= 0.5;
        }
        dist += slotCarDerby_CameraDistAdd;
        switch (slotCarDerby_TrackNo) {
            case 0:
            case 1:
                if (dist > 600.0) {
                    dist = 600.0f;
                }
                break;
            default:
                if (dist > 700.0) {
                    dist = 700.0f;
                }
                break;
        }
        if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
            if (dist < 160.0) {
                dist = 160.0f;
            }
        } else if (dist < 40.0) {
            dist = 40.0f;
        }
        view->dist = dist;
        if (slotCarDerby_ViewHistory == NULL) {
            slotCarDerby_ViewHistory = HuMemAllocTag(VIEW_HISTORY_NUM * sizeof(f32), Hu3DMallocTag);
            for (i = 0; i < VIEW_HISTORY_NUM; i++) {
                slotCarDerby_ViewHistory[i] = 160.0f;
            }
        } else {
            if (++slotCarDerby_ViewHistoryNo >= VIEW_HISTORY_NUM) {
                slotCarDerby_ViewHistoryNo = 0;
            }
            slotCarDerby_ViewHistory[slotCarDerby_ViewHistoryNo] = dist;
            if (slotCarDerby_Game.state == DERBY_GAME_GOAL && slotCarDerby_GoalTime == 0 && slotCarDerby_Game.viewTime == 0) {
                slotCarDerby_GoalTime = 1;
            } else if (slotCarDerby_GoalTime != 0) {
                slotCarDerby_GoalTime++;
            }
        }
    } else {
        high = slotCarDerby_DefaultViews[slotCarDerby_TrackNo];
        view->at[0] = *high++;
        view->at[1] = *high++;
        view->at[2] = *high++;
        view->eye[0] = *high++;
        view->eye[1] = *high++;
        view->eye[2] = *high;
        value = view->eye[0] - view->at[0];
        speed = value * value;
        value = view->eye[1] - view->at[1];
        speed += value * value;
        value = view->eye[2] - view->at[2];
        speed += value * value;
        view->dist = sqrtf(speed);
        slotCarDerby_CameraFollowRate += 0.002;
        if (slotCarDerby_CameraFollowRate > 0.075) {
            slotCarDerby_CameraFollowRate = 0.075f;
        }
        speed = slotCarDerby_CameraFollowRate;
    }
    j = 0;
    for (i = 0; i < slotCarDerby_CameraPointNum; i++) {
        if (slotCarDerby_CameraPoints[i].speed != 0.0f) {
            speed += slotCarDerby_CameraPoints[i].speed;
        }
        j++;
    }
    if (j != 0) {
        speed /= j;
    }
    for (i = 0; i < 3; i++) {
        shown->at[i] = (view->at[i] - shown->at[i]) * speed + shown->at[i];
        shown->eye[i] = (view->eye[i] - shown->eye[i]) * speed + shown->eye[i];
    }
    shown->dist = (view->dist - shown->dist) * speed + shown->dist;
    CZoom = shown->dist * 10.0;
    slotCarDerby_DirToRot((Vec *)shown->eye, &CRot.x);
    rise = 2.0 * rise;
    CRot.x -= rise * rise * rise * 17.0;
    Center.x = shown->at[0] * 10.0;
    Center.y = shown->at[1] * 10.0;
    Center.z = shown->at[2] * 10.0;
    slotCarDerby_CameraPointNum = 0;
}

/* create the balloons */
void slotCarDerby_BalloonCreate(void) {
    SlotCarBalloon *balloon;
    void *file;
    s32 anim;
    s32 group;
    s32 i;
    s16 no;

    for (i = 0; i < BALLOON_NUM; i++) {
        slotCarDerby_Balloons[i].flags = 0;
    }
    file = DataRead(0x400018);
    anim = SprAnimRead(file);
    DataClose(file);
    group = SprCreate(BALLOON_NUM, 0);
    balloon = slotCarDerby_Balloons;
    for (i = 0; i < BALLOON_NUM; i++, balloon++) {
        SprAnimSet(group, i, anim, 0);
        HuSprAnmModeSet(group, i, HUSPR_ANM_STOP);
        no = i;
        SprBankSet(group, i, i & 3);
        HuSprAlphaSet(group, i, 0xE8);
        SprAttrSet(group, i, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        balloon->flags = 0x8001;
        balloon->anim = anim;
        balloon->group = group;
        balloon->member = no;
    }
}

/* let the balloons start at random places */
void slotCarDerby_BalloonStart(void) {
    SlotCarBalloon *balloon;
    s32 i;

    balloon = slotCarDerby_Balloons;
    for (i = 0; i < BALLOON_NUM; i++, balloon++) {
        if (balloon->flags != 0) {
            balloon->flags &= 1;
            balloon->pos.x = 160.0 - (f32)(RANDOM(256) - 128);
            balloon->pos.y = 200.0 - (f32)(RANDOM(64) - 32);
            balloon->velY = -(f32)(RANDOM(600) + 200) * 0.01;
            balloon->sway = (f32)RANDOM(300) * 0.01;
            balloon->scaleX = balloon->scaleY = balloon->scale = (f32)RANDOM(120) * 0.01 + 0.8;
            balloon->time = 0;
            balloon->angle = RANDOM(360);
            SprPosSet(balloon->group, balloon->member, balloon->pos.x, balloon->pos.y);
            SprScaleSet(balloon->group, balloon->member, balloon->scaleX, balloon->scaleY);
            SprAttrReset(balloon->group, balloon->member, HUSPR_ATTR_DISPOFF);
        }
    }
}

/* move the balloons */
void slotCarDerby_BalloonMain(void) {
    SlotCarBalloon *balloon;
    s32 i;

    balloon = slotCarDerby_Balloons;
    for (i = 0; i < BALLOON_NUM; i++, balloon++) {
        if (balloon->flags > 0) {
            balloon->pos.x += sindf(balloon->angle) * balloon->sway;
            balloon->pos.y += balloon->velY;
            balloon->scaleX = balloon->scaleY = balloon->scale;
            SprPosSet(balloon->group, balloon->member, balloon->pos.x, balloon->pos.y);
            SprScaleSet(balloon->group, balloon->member, balloon->scaleX, balloon->scaleY);
            balloon->angle = (balloon->angle + 2) % 360;
            if (balloon->pos.y < -100.0) {
                balloon->flags |= 0x8000;
                SprAttrSet(balloon->group, balloon->member, HUSPR_ATTR_DISPOFF);
            }
            balloon->time++;
        }
    }
}

/* create the track */
void slotCarDerby_TrackModelInit(omObjData *obj) {
    s32 files[3][2] = { { 6, 7 }, { 8, 9 }, { 10, 11 } };
    void *file;
    s16 anim;
    s16 group;

    obj->func = NULL;
    file = DataRead(0x400017);
    anim = SprAnimRead(file);
    DataClose(file);
    group = SprCreate(1, 0);
    SprAnimSet(group, 0, anim, 0);
    SprPosSet(group, 0, 160, 120);
    SprAttrSet(group, 0, HUSPR_ATTR_BACK);
    obj->model[0] = ModelRead(files[slotCarDerby_TrackNo][0] | 0x400000, 0x2B9);
    obj->model[1] = ModelRead(files[slotCarDerby_TrackNo][1] | 0x400000, 0x299);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
}

/* set up a new race */
void slotCarDerby_RaceInit(void) {
    slotCarDerby_StageStateSet(DERBY_GAME_RESET);
    slotCarDerby_Game.state = DERBY_GAME_INTRO;
    slotCarDerby_Game.time = 0;
    slotCarDerby_Game.timeLeft = 9000;
    slotCarDerby_Game.lastPlace = 0;
    slotCarDerby_StageStateSet(DERBY_GAME_INTRO);
    slotCarDerby_TrackInit();
    slotCarDerby_CarClear();
    slotCarDerby_CameraInit();
    slotCarDerby_BalloonCreate();
    slotCarDerby_BalloonStart();
}

/* count for each car how many cars are in front of it */
void slotCarDerby_PlaceUpdate(void) {
    SlotCar *car;
    SlotCar *other;
    s32 last;
    s32 i;
    s32 j;

    if ((slotCarDerby_Game.time & 0xF) == 0) {
        last = 0;
        car = slotCarDerby_Cars;
        for (i = 0; i < CAR_NUM; i++, car++) {
            car->place = 0;
            if ((car->flags & CAR_ACTIVE) && car->rank == 0) {
                other = slotCarDerby_Cars;
                for (j = 0; j < CAR_NUM; j++, other++) {
                    if ((other->flags & CAR_ACTIVE) && other->rank == 0 && car->dist < other->dist) {
                        car->place++;
                    }
                }
            }
            if (car->isHuman != 0 && car->place > last) {
                last = car->place;
            }
        }
        slotCarDerby_Game.lastPlace = last;
    }
}

/* run the race; x, y and z are the position of the camera */
void slotCarDerby_RaceMain(s32 x, s32 y, s32 z) {
    s16 players[8];
    s16 cars[8];
    Vec eye;
    Vec points[2];
    Vec *move;
    SlotCar *car;
    f32 rate;
    s32 viewNo;
    s16 num;
    s32 isHumanLeft;
    s32 winner;
    s32 i;
    s32 j;

    eye.x = x;
    eye.y = y;
    eye.z = z;
    move = &slotCarDerby_CameraMoves[slotCarDerby_TrackNo];
    viewNo = slotCarDerby_TrackNo * 3;
    switch (slotCarDerby_Game.state) {
        case DERBY_GAME_INTRO:
            if (slotCarDerby_Game.time == 1) {
                slotCarDerby_Game.viewTime = 0;
                slotCarDerby_ResultWait = 0;
                PlayMusic(0x58);
                slotCarDerby_FlashCreate();
                InitFadeIn(0, 16);
            }
            if (slotCarDerby_EngineSound < 0) {
                slotCarDerby_EngineSound = HuAudFXPlay(0x4AC);
                slotCarDerby_IsGoalPassed = 0;
            }
            if (slotCarDerby_IntroRate > 0.0) {
                if (slotCarDerby_Game.time >= 140) {
                    rate = (slotCarDerby_Game.time - 140) / 29.0f;
                    if (rate < 0.0) {
                        rate = 0.0f;
                    } else if (rate > 1.0) {
                        rate = 1.0f;
                    }
                    slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[viewNo].pos, slotCarDerby_IntroViews[viewNo + 1].speed * slotCarDerby_IntroRate * 0.7);
                    slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[viewNo + 1].pos, slotCarDerby_IntroViews[viewNo + 1].speed * slotCarDerby_IntroRate * 0.7);
                    eye.x = rate * (slotCarDerby_IntroViews[viewNo + 2].pos[0] - slotCarDerby_IntroViewsClose[viewNo + 2].pos[0]) + slotCarDerby_IntroViewsClose[viewNo + 2].pos[0];
                    eye.y = rate * (slotCarDerby_IntroViews[viewNo + 2].pos[1] - slotCarDerby_IntroViewsClose[viewNo + 2].pos[1]) + slotCarDerby_IntroViewsClose[viewNo + 2].pos[1];
                    eye.z = rate * (slotCarDerby_IntroViews[viewNo + 2].pos[2] - slotCarDerby_IntroViewsClose[viewNo + 2].pos[2]) + slotCarDerby_IntroViewsClose[viewNo + 2].pos[2];
                } else {
                    if (slotCarDerby_Game.time >= 96) {
                        rate = (slotCarDerby_Game.time - 95) / 45.0f;
                        if (rate > 1.0) {
                            rate = 1.0f;
                        }
                    } else {
                        rate = 0.0f;
                    }
                    points[0].x = slotCarDerby_IntroViewsClose[viewNo].pos[0] + rate * move->x;
                    points[0].y = slotCarDerby_IntroViewsClose[viewNo].pos[1] + rate * move->y;
                    points[0].z = slotCarDerby_IntroViewsClose[viewNo].pos[2] + rate * move->z;
                    points[1].x = slotCarDerby_IntroViewsClose[viewNo + 1].pos[0] + rate * move->x;
                    points[1].y = slotCarDerby_IntroViewsClose[viewNo + 1].pos[1] + rate * move->y;
                    points[1].z = slotCarDerby_IntroViewsClose[viewNo + 1].pos[2] + rate * move->z;
                    slotCarDerby_CameraPointAdd(&points[0].x, slotCarDerby_IntroViewsClose[viewNo].speed * slotCarDerby_IntroRate);
                    slotCarDerby_CameraPointAdd(&points[1].x, slotCarDerby_IntroViewsClose[viewNo + 1].speed * slotCarDerby_IntroRate);
                    eye.x = slotCarDerby_IntroViewsClose[viewNo + 2].pos[0];
                    eye.y = slotCarDerby_IntroViewsClose[viewNo + 2].pos[1];
                    eye.z = slotCarDerby_IntroViewsClose[viewNo + 2].pos[2];
                }
            } else {
                eye.x = slotCarDerby_IntroViewsClose[viewNo + 2].pos[0];
                eye.y = slotCarDerby_IntroViewsClose[viewNo + 2].pos[1];
                eye.z = slotCarDerby_IntroViewsClose[viewNo + 2].pos[2];
            }
            if (slotCarDerby_Game.time == 60) {
                slotCarDerby_IntroRate = 0.01f;
            } else if (slotCarDerby_Game.time >= 170) {
                slotCarDerby_Game.state = DERBY_GAME_COUNTDOWN;
                slotCarDerby_Game.time = 0;
                slotCarDerby_Game.winner = -1;
                slotCarDerby_Game.countdown = 3;
                slotCarDerby_StageStateSet(DERBY_GAME_COUNTDOWN);
            }
            break;
        case DERBY_GAME_COUNTDOWN:
            slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[viewNo].pos, slotCarDerby_IntroViews[viewNo].speed * slotCarDerby_IntroRate);
            slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[viewNo + 1].pos, slotCarDerby_IntroViews[viewNo + 1].speed * slotCarDerby_IntroRate);
            eye.x = slotCarDerby_IntroViews[viewNo + 2].pos[0];
            eye.y = slotCarDerby_IntroViews[viewNo + 2].pos[1];
            eye.z = slotCarDerby_IntroViews[viewNo + 2].pos[2];
            if (slotCarDerby_Game.time > 30) {
                slotCarDerby_Game.countdown--;
                slotCarDerby_Game.time = 0;
                if (slotCarDerby_Game.countdown == 0) {
                    slotCarDerby_Game.state = DERBY_GAME_RACE;
                    slotCarDerby_StageStateSet(slotCarDerby_Game.state);
                    slotCarDerby_Game.viewTime = 60;
                    slotCarDerby_Game.lastPlace = 0;
                    HuAudFXPlay(0x2AB);
                    PlayMusic(0x22);
                } else {
                    HuAudFXPlay(0x2AA);
                }
            }
            if (slotCarDerby_Game.countdown == 1 && slotCarDerby_Game.time == 0) {
                GMesCreate(GMES_MES_READY_GO);
            }
            break;
        case DERBY_GAME_RACE:
            if (slotCarDerby_IsFadeOut != 0) {
                break;
            }
            slotCarDerby_Game.timeLeft--;
            if (slotCarDerby_Game.viewTime != 0) {
                for (j = 0; j < 3; j++) {
                    slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[j + 9].pos, slotCarDerby_IntroViews[j + 9].speed);
                }
                if (slotCarDerby_GameKind == 0) {
                    slotCarDerby_Game.viewTime--;
                }
            }
            slotCarDerby_CarBump();
            slotCarDerby_PlaceUpdate();
            car = slotCarDerby_Cars;
            isHumanLeft = 0;
            num = 0;
            winner = -1;
            for (j = 0; j < CAR_NUM; j++, car++) {
                if (car->flags & CAR_ACTIVE) {
                    if (car->rank != 0 || (car->flags & CAR_OUT)) {
                        if (car->rank == 1) {
                            winner = j;
                        } else if (slotCarDerby_GameKind != 0 && gPlayers[car->obj->work[0]].group == 0) {
                            isHumanLeft = 1;
                        }
                    } else {
                        num++;
                    }
                }
            }
            if (isHumanLeft == 1) {
                num = 0;
            }
            if ((s16)winner >= 0) {
                slotCarDerby_Game.winner = winner;
                car = slotCarDerby_Cars;
                for (j = 0; j < CAR_NUM; j++, car++) {
                    if ((car->flags & CAR_ACTIVE) && car->state == CAR_RACE) {
                        car->state = CAR_GOAL;
                        car->overSpeed = 0;
                        car->time = car->isStarted = 0;
                        if (car->rank == 1) {
                            gPlayers[car->obj->work[0]].coins_mg_bonus += 10;
                        }
                    }
                }
                HuAudSeqFadeOut(75);
                slotCarDerby_Game.state = DERBY_GAME_GOAL;
                slotCarDerby_Game.time = 0;
                slotCarDerby_StageStateSet(DERBY_GAME_GOAL);
            } else if ((slotCarDerby_Game.timeLeft <= 0) | (num == 0)) {
                HuAudSeqFadeOut(75);
                slotCarDerby_Game.time = 0;
                if (slotCarDerby_GameKind == 0) {
                    GMesCreate(GMES_MES_TIME_UP);
                    slotCarDerby_Game.state = DERBY_GAME_TIME_UP;
                } else {
                    GMesCreate(slotCarDerby_Game.timeLeft > 0 ? GMES_MES_FINISH_A : GMES_MES_TIME_UP);
                    slotCarDerby_Game.state = DERBY_GAME_END;
                    slotCarDerby_EndWait = 60;
                }
                for (i = 0; i < CAR_NUM; i++) {
                    slotCarDerby_CarSoundPlay(&slotCarDerby_Cars[i], -1);
                    slotCarDerby_RecordStop(slotCarDerby_Cars[i].playerNo, 0);
                }
            }
            break;
        case DERBY_GAME_GOAL:
            if (slotCarDerby_IsFadeOut != 0) {
                break;
            }
            slotCarDerby_CarBump();
            if (slotCarDerby_GameKind != 0) {
                if (slotCarDerby_IsRecordDone != 0) {
                    slotCarDerby_Game.state = DERBY_GAME_END;
                    slotCarDerby_EndWait = 60;
                }
            } else if (slotCarDerby_ResultWait == 0) {
                if ((GMesStatGet() == 0 || slotCarDerby_Game.time == 100) && slotCarDerby_IsRecordDone != 0 && slotCarDerby_GoalTime > 10 && slotCarDerby_Game.viewTime < 15) {
                    if (slotCarDerby_NewRecordNum != 0) {
                        slotCarDerby_ResultWait = 48;
                        PlayMusic(0x55);
                    } else {
                        slotCarDerby_ResultWait = 36;
                        PlayMusic(0x51);
                    }
                    for (i = 0; i < CAR_NUM; i++) {
                        if (slotCarDerby_Cars[i].rank == 1) {
                            GMesCreate(GMES_MES_WINNER, gPlayers[slotCarDerby_Cars[i].obj->work[0]].character);
                            break;
                        }
                    }
                    slotCarDerby_ResultWait = 1;
                    slotCarDerby_Game.time = 101;
                }
            } else if (--slotCarDerby_ResultWait == 0) {
                for (i = 0; i < CAR_NUM; i++) {
                    if (slotCarDerby_Cars[i].rank == 1) {
                        break;
                    }
                }
                // The original uses the second entry, not the first.
                players[1] = slotCarDerby_Cars[i].obj->work[0];
                cars[1] = i; // Unused in the game: the ROM stores it, nothing reads it
                CharFXPlay(0x103, gPlayers[players[1]].character);
                slotCarDerby_Game.state = DERBY_GAME_END;
                slotCarDerby_Game.time = 233;
                slotCarDerby_Game.state = DERBY_GAME_END;
                if (slotCarDerby_NewRecordNum != 0) {
                    slotCarDerby_EndWait = 162;
                } else {
                    slotCarDerby_EndWait = 120;
                }
            }
            if (slotCarDerby_Game.viewTime != 0) {
                for (j = 0; j < 3; j++) {
                    s32 no = j + 9;

                    slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[viewNo + no].pos, slotCarDerby_IntroViews[viewNo + no].speed);
                }
                slotCarDerby_Game.viewTime--;
            }
            break;
        case DERBY_GAME_NOBODY:
            slotCarDerby_CarBump();
            for (j = 0; j < 3; j++) {
                slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[j + 9].pos, slotCarDerby_IntroViews[j + 9].speed);
            }
            if ((slotCarDerby_Game.time < 300 && GMesStatGet() == 2) || (slotCarDerby_GameKind != 0 && slotCarDerby_Game.time == 90)) {
                if (slotCarDerby_GameKind == 0) {
                    slotCarDerby_ResultWait = 90;
                    PlayMusic(0x57);
                } else {
                    if (slotCarDerby_Game.time != 90) {
                        slotCarDerby_ResultWait = 60;
                    } else {
                        slotCarDerby_ResultWait = 10;
                    }
                }
                slotCarDerby_Game.time = 300;
            }
            if (slotCarDerby_ResultWait != 0) {
                if (--slotCarDerby_ResultWait == 0) {
                    slotCarDerby_IsExitStart = 1;
                }
            }
            break;
        case DERBY_GAME_TIME_UP:
            slotCarDerby_CarBump();
            for (j = 0; j < 3; j++) {
                slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[j + 9].pos, slotCarDerby_IntroViews[j + 9].speed);
            }
            if (GMesStatGet() == 0) {
                GMesCreate(GMES_MES_DRAW);
                slotCarDerby_EndWait = 120;
                slotCarDerby_Game.state = DERBY_GAME_END;
                if (slotCarDerby_GameKind == 0) {
                    PlayMusic(0x57);
                }
            }
            break;
        case DERBY_GAME_END:
            if (slotCarDerby_EndWait <= 0) {
                slotCarDerby_IsExitStart = 1;
            } else {
                slotCarDerby_EndWait--;
            }
            break;
    }
    slotCarDerby_Game.time++;
    if (slotCarDerby_IntroRate > 0.0 && slotCarDerby_IntroRate < 1.0) {
        slotCarDerby_IntroRate += 0.05;
    }
    slotCarDerby_CameraMain(&eye);
    slotCarDerby_BalloonMain();
    if (omSysExitReq == 1) {
        slotCarDerby_IsExitStart = 1;
    }
}

/* the end of the game */
void slotCarDerby_RaceEnd(void) {
    HuAudSeqStop();
    slotCarDerby_StageStateSet(DERBY_GAME_EXIT);
}

/* create the lights */
void slotCarDerby_FlashCreate(void) {
    SlotCarFlash *flash;
    void *file;
    s32 i;

    slotCarDerby_Flashes = HuMemAllocTag(FLASH_NUM * sizeof(SlotCarFlash), Hu3DMallocTag);
    flash = slotCarDerby_Flashes;
    memset(flash, 0, FLASH_NUM * sizeof(SlotCarFlash));
    file = DataRead(0x11);
    slotCarDerby_FlashAnim = SprAnimRead(file);
    DataClose(file);
    for (i = 0; i < FLASH_NUM; i++, flash++) {
        flash->group = SprCreate(1, 0);
        flash->isActive = flash->time = 0;
        flash->pos.x = flash->pos.y = flash->pos.z = 0.0f;
        SprAnimSet(flash->group, 0, slotCarDerby_FlashAnim, 0);
        SprAttrSet(flash->group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(flash->group, 0, 0, 0);
        HuSprColorAlphaSet(flash->group, 0, 0xFF, 0xFF, 0xBE, 0x40);
        SprScaleSet(flash->group, 0, 1.0f, 1.0f);
        HuSprAnmSpeedSet(flash->group, 0, 1.0f);
        SprPrioSet(flash->group, 0, i - 16);
        HuSprAnmModeSet(flash->group, 0, HUSPR_ANM_FRAMES);
    }
    omAddObj(0, 0, 0, -1, slotCarDerby_FlashMain);
}

/* show the lights */
void slotCarDerby_FlashMain(omObjData *obj) {
    SlotCarFlash *flash;
    s32 i;

    flash = slotCarDerby_Flashes;
    for (i = 0; i < FLASH_NUM; i++, flash++) {
        if (flash->isActive != 0) {
            SprScaleSet(flash->group, 0, 15.0f, 15.0f);
            SprPosPerspectiveSet(flash->group, 0, 0, flash->pos.x, flash->pos.y - 600.0, flash->pos.z);
            if (--flash->time < 0) {
                flash->time = 0;
                flash->isActive = 0;
                SprAttrSet(flash->group, 0, HUSPR_ATTR_DISPOFF);
            }
        }
    }
}

/* start a light; returns its number or -1 */
s32 slotCarDerby_FlashAdd(f32 x, f32 y, f32 z) {
    SlotCarFlash *flash;
    s32 i;

    flash = slotCarDerby_Flashes;
    for (i = 0; i < FLASH_NUM; i++, flash++) {
        if (flash->isActive == 0) {
            flash->isActive = 1;
            flash->time = 31;
            flash->pos.x = x;
            flash->pos.y = y;
            flash->pos.z = z;
            SprAnimSet(flash->group, 0, slotCarDerby_FlashAnim, 0);
            SprAttrReset(flash->group, 0, HUSPR_ATTR_DISPOFF);
            SprScaleSet(flash->group, 0, 15.0f, 15.0f);
            SprPosPerspectiveSet(flash->group, 0, 0, flash->pos.x, flash->pos.y - 600.0, flash->pos.z);
            HuSprColorAlphaSet(flash->group, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            SprBankSet(flash->group, 0, 0);
            HuSprAnmSpeedSet(flash->group, 0, 1.0f);
            return i;
        }
    }
    return -1;
}
