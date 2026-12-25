/*
 * Mecha Marathon, everyone for themselves: the game itself.
 * The players wind up a flying robot by pressing A and B together as often as they can for 10 seconds. The robots then
 * fly, and the one that gets the farthest wins; the distance is compared with a record.
 * mechaMarathon_Phase: phases of the game. Objects: ground, distance signs, players, robots, the winner and the
 * displays.
 */
#include "common.h"
#include "game/mgactor.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "math.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "overlays/ovl_25.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define ACTOR_WINNER 4
#define ACTOR_GROUND 5
#define ACTOR_SIGN 6
#define ACTOR_RECORD 8
#define ACTOR_ROBOT 9
#define PAD_TIME 20
#define ROBOTS (&mechaMarathon_Actors[ACTOR_ROBOT])
#define GROUND_LENGTH 4500.0f
#define FLAG_DONE 1
#define FLAG_SHOW_WINNER 2
#define FLAG_NO_WINNER 4
#define FLAG_NOBODY_PLAYED 0x10

/* mechaMarathon_Phase: phases of the game */
enum {
    MARATHON_GAME_INTRO, MARATHON_GAME_START, MARATHON_GAME_WIND, MARATHON_GAME_FLY,
    MARATHON_GAME_FINISH, MARATHON_GAME_NOBODY, MARATHON_GAME_RESULT, MARATHON_GAME_EXIT
};

/* states of a player */
enum {
    RUNNER_WAIT, RUNNER_GET_READY, RUNNER_READY, RUNNER_WIND, RUNNER_TIME_UP,
    RUNNER_LET_GO, RUNNER_STEP_BACK, RUNNER_STAND, RUNNER_WATCH, RUNNER_END
};

/* states of the winner */
enum { WINNER_START, WINNER_START_RUN, WINNER_RUN, WINNER_BRAKE, WINNER_STAND, WINNER_WAIT_TEXT, WINNER_END };

/* states of a robot */
enum { ROBOT_WAIT, ROBOT_WIND, ROBOT_START, ROBOT_FLY = 4, ROBOT_LAND, ROBOT_DOWN, ROBOT_END };

/* mechaMarathon_DistanceState: steps of the display of the distance */
enum { DISTANCE_WAIT, DISTANCE_SHOW, DISTANCE_RECORD, DISTANCE_FADE_RECORD, DISTANCE_FADE, DISTANCE_DONE, DISTANCE_END };

/* object list entry; every kind of object uses the arrays in its own way */
typedef struct MarathonActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ f32 unk08[6];
    /* 0x20 */ u16 state;
    /* 0x22 */ u16 counts[7];
    // player: 0 speed of the winding, 1 winds in the last PAD_TIME frames, 2 place in the list of button presses,
    //         3 all winds, 5 is a computer player
    // robot:  0 lies on the ground, 1 has reached its height, 2 frames until it starts to rise,
    //         3 step of the fall (0: it was not wound up), 4 frames until it counts as landed
    // sign:   number that is shown on each of the three signs
    /* 0x30 */ s16 values[2];     // robot: 0 frames until the landing sound; distance: sprites of the record and of the distance
    /* 0x34 */ s16 pitch;
    /* 0x38 */ f32 places[4];
    // robot: 0 x, 1 x of the landing, 2 speed, 3 distance of the shadow; winner: 0 x, then the speed and the way of a step
    // ground: x of the three parts and of the record line; sign: x of the three signs
} MarathonActor; // sizeof 0x48

/* how a computer player presses its buttons */
typedef struct MarathonCom {
    /* 0x00 */ s32 wait;
    /* 0x04 */ s32 interval;
    /* 0x08 */ s32 change;
} MarathonCom; // sizeof 0xC

/* how a robot wobbles in the air */
typedef struct RobotFlight {
    /* 0x00 */ f32 offset;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 speedY;
    /* 0x0C */ f32 accelY;
    /* 0x10 */ f32 height;
    /* 0x14 */ u16 flags;
} RobotFlight; // sizeof 0x18

extern s16 mechaMarathon_PlayerSound[];
extern s16 mechaMarathon_Winner;
extern void *mechaMarathon_FaceData[2];
extern s16 mechaMarathon_FaceAnim;
extern char *mechaMarathon_FaceNames[];
extern s16 mechaMarathon_DistanceX[];
extern s16 mechaMarathon_DistanceShowX[];
extern s16 mechaMarathon_RecordDigits[];
extern s32 mechaMarathon_VoiceFiles[];
extern u16 mechaMarathon_WinVoice[];
extern s32 mechaMarathon_IsWinCameraStart;
extern u8 mechaMarathon_SignSkip; // signs that go by before the numbers change
extern s32 mechaMarathon_IsGroundSwitched; // the start line is out of the picture and hidden
extern s32 mechaMarathon_PlayerMotions[][8];
extern f32 mechaMarathon_PlayerPos[][3];
extern f32 mechaMarathon_WindSpeed[];
extern u16 mechaMarathon_ComWindMax[];
extern s16 mechaMarathon_MotionTime;
extern s16 mechaMarathon_FaceDirs[];
extern u16 mechaMarathon_FaceFiles[];
extern s16 mechaMarathon_WinnerBrakeStep;
extern s32 mechaMarathon_RobotMotions[];
extern s32 mechaMarathon_RobotTexFiles[][3];
extern char *mechaMarathon_RobotTexNames[];
extern s16 mechaMarathon_RobotMotionTime;
extern u16 mechaMarathon_HasRobotStarted; // nothing uses it but the place that sets it
extern s16 mechaMarathon_DistanceState;
extern s16 mechaMarathon_DistanceTimer;
extern s16 mechaMarathon_TimeHideTimer;
extern s16 mechaMarathon_RecordText;
extern s16 mechaMarathon_DistanceAlpha;
extern u8 mechaMarathon_Phase;
extern u8 mechaMarathon_Flags;
extern f32 mechaMarathon_FarthestX;
extern s16 mechaMarathon_TimeLeft;
extern s16 mechaMarathon_Timer;
extern s16 mechaMarathon_FlyingNum;
extern u8 mechaMarathon_SignTexture[];
extern u8 mechaMarathon_IsScrolling;
extern s16 mechaMarathon_DistanceDigits[];
extern u16 mechaMarathon_Record;
extern u16 mechaMarathon_Distance;
extern u8 mechaMarathon_WinMotion[][2];
extern u16 mechaMarathon_PadHistory[][PAD_TIME];
extern MarathonCom mechaMarathon_Coms[];
extern RobotFlight mechaMarathon_Flights[];
extern MarathonActor mechaMarathon_Actors[];

void mechaMarathon_StageInit(void);
void mechaMarathon_GroundInit(omObjData *obj);
void mechaMarathon_SignInit(omObjData *obj);
void mechaMarathon_TimeMain(omObjData *obj);
void mechaMarathon_WinnerInit(omObjData *obj);
void mechaMarathon_FadeOutWait(omObjData *obj);
void mechaMarathon_RobotInit(omObjData *obj);
void mechaMarathon_GameInit(omObjData *obj);
void mechaMarathon_MotionChange(omObjData *obj, u16 motion, s16 start, s16 time, s16 attr);
int abs(int);
void mechaMarathon_OvlEntry(void);
u8 mechaMarathon_RandomPick(u8 max, u64 *used);
void mechaMarathon_GroundMain(omObjData *obj);
void mechaMarathon_SignMain(omObjData *obj);
void mechaMarathon_PlayerMain(omObjData *obj);
void mechaMarathon_PlayerInit(omObjData *obj);
void mechaMarathon_WinnerMain(omObjData *obj);
void mechaMarathon_RobotMain(omObjData *obj);
void mechaMarathon_DistanceMain(omObjData *obj);
void mechaMarathon_DistanceInit(omObjData *obj);
void mechaMarathon_TimeHide(omObjData *obj);
void mechaMarathon_TimeShow(omObjData *obj);
void mechaMarathon_StartShow(omObjData *obj);
void mechaMarathon_GameExit(omObjData *);
void mechaMarathon_StopCheck(omObjData *obj);
void mechaMarathon_GameMain(omObjData *obj);

// Starts the minigame.
void mechaMarathon_OvlEntry(void) {
    mechaMarathon_StageInit();
}

/* picks one of the numbers below max that isn't used yet */
u8 mechaMarathon_RandomPick(u8 max, u64 *used) {
    u64 bits;
    u8 i;
    u8 skip;

    for (bits = *used, i = max; bits != 0; bits >>= 1) {
        if (bits & 1) {
            i--;
        }
    }
    skip = rand8() % i;
    bits = *used;
    for (i = 0; i < max; i++) {
        if (bits & 1) {
        } else if (skip-- == 0) {
            break;
        }
        bits >>= 1;
    }
    if (i >= max) {
        i = 0;
    }
    *used |= 1 << i;
    return i;
}

/* plays a sound instead of the last one of a player */
void mechaMarathon_SoundPlay(s16 seId, s16 player) {
    if (mechaMarathon_PlayerSound[player] != -1) {
        HuAudFXStop(mechaMarathon_PlayerSound[player]);
    }
    mechaMarathon_PlayerSound[player] = HuAudFXPlayPlayerChecked(seId, player);
}

/* moves the camera towards the winner */
void mechaMarathon_CameraWinnerMove() {
    omObjData *winner;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 zoom;
    s32 i;

    if (mechaMarathon_IsWinCameraStart != 0) {
        mechaMarathon_IsWinCameraStart = 0;
        for (i = 0; i < 2; i++) {
            Hu3DCamSetPerspective(i, 24.0f, 80.0f, 8000.0f);
            CZoomM[i] = 1120.0f;
            CRotM[i].x = 337.0f;
            CRotM[i].y = 322.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = -150.0f;
            CenterM[i].y = 160.0f;
            CenterM[i].z = 220.0f;
        }
    }
    if (mechaMarathon_Flags & FLAG_SHOW_WINNER) {
        winner = mechaMarathon_Actors[ACTOR_WINNER].obj;
        y = sind(23.0) * 100.0;
        x = cosd(23.0) * 100.0 * sind(38.0);
        dx = CenterM[0].x - (winner->trans.x - x);
        dy = CenterM[0].y - (y + winner->trans.y);
        dz = CenterM[0].z - winner->trans.z;
        zoom = CZoomM[0] - 700.0f;
        if (abs(dx) > 20.0f) {
            CenterM[0].x = CenterM[0].x - dx * 0.07;
        }
        if (abs(dy) > 40.0f) {
            CenterM[0].y = CenterM[0].y - dy * 0.07;
        }
        if (abs(dz) > 20.0f) {
            CenterM[0].z = CenterM[0].z - dz * 0.07;
        }
        if (abs(zoom) > 100.0f) {
            CZoomM[0] = CZoomM[0] - zoom * 0.07;
        }
    }
}

/* scrolls the ground and the distance signs along with the robot that is in front */
void mechaMarathon_GroundMain(omObjData *obj) {
    MarathonActor *ground = &mechaMarathon_Actors[ACTOR_GROUND];
    MarathonActor *signActor;
    omObjData *sign = mechaMarathon_Actors[ACTOR_SIGN].obj;
    f32 start[3] = { -1500.0f, 0.0f, 1500.0f };
    f32 *lastX;
    u16 *num;

    f32 scroll;
    f32 x;
    s16 i;

    if (mechaMarathon_IsScrolling != 0) {
        x = 0.0f;
        for (i = 0; i < 4; i++) {
            MarathonActor *robot = &ROBOTS[i];

            if (robot->places[0] < x) {
                x = robot->places[0];
            }
        }
        scroll = mechaMarathon_FarthestX = -x;
        while (scroll >= GROUND_LENGTH) {
            scroll -= GROUND_LENGTH;
        }
        signActor = &mechaMarathon_Actors[ACTOR_SIGN];
        lastX = signActor->places;
        num = signActor->counts;
        for (i = 0; i < 3; i++, lastX++, num++) {
            x = scroll + start[i];
            if (i != 0) {
                if (x >= 3000.0f) {
                    x -= GROUND_LENGTH;
                }
                Hu3DModelPosSet(obj->model[i], x, 0.0f, 0.0f);
                Hu3DModelPosSet(obj->model[i + 6], x, 0.0f, 0.0f);
                Hu3DModelPosSet(obj->model[i + 9], x, 0.0f, 0.0f);
                Hu3DModelPosSet(sign->model[i], x, 0.0f, -500.0f);
                Hu3DModelPosSet(sign->model[i + 3], x, 0.0f, -500.0f);
            } else {
                obj->trans.x = x;
                Hu3DModelPosSet(obj->model[i + 6], x, 0.0f, 0.0f);
                Hu3DModelPosSet(obj->model[i + 9], x, 0.0f, 0.0f);
                sign->trans.x = x;
                Hu3DModelPosSet(sign->model[i + 3], x, 0.0f, -500.0f);
            }
            if ((*lastX > 0.0f) & (x < 0.0f)) {
                if (mechaMarathon_SignSkip != 0) {
                    mechaMarathon_SignSkip--;
                } else {
                    if ((*num += 3) >= 6) {
                        *num = 5;
                        Hu3DModelAttrChange(sign->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrChange(sign->model[i + 3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    }
                    HmfAnimTimeSet(mechaMarathon_SignTexture[i], *num);
                }
                Hu3DModelAttrChange(obj->model[i + 6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[i + 9], HU3D_ATTR_DISPOFF, 0);
            }
            *lastX = x;
        }
        if (mechaMarathon_IsGroundSwitched == 0 && mechaMarathon_FarthestX > 1500.0f) {
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            mechaMarathon_IsGroundSwitched = 1;
        } else {
            Hu3DModelPosSet(obj->model[3], mechaMarathon_FarthestX - 60.0f, -2.0f, 0.0f);
            Hu3DModelPosSet(obj->model[4], mechaMarathon_FarthestX - 60.0f, 0.0f, 0.0f);
        }
        x = mechaMarathon_FarthestX + ground->places[3];
        if ((x > -750.0f) & (x < 1500.0f)) {
            Hu3DModelPosSet(obj->model[5], x, -2.0f, 0.0f);
            Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

/* loads the ground */
void mechaMarathon_GroundInit(omObjData *obj) {
    MarathonActor *ground = &mechaMarathon_Actors[ACTOR_GROUND];
    s16 i;

    obj->model[0] = ModelRead3(0x350000, 0x3699);
    obj->model[1] = ModelRead3(0x350000, 0x3699);
    obj->model[2] = ModelRead3(0x350000, 0x3699);
    obj->model[3] = ModelRead3(0x350004, 0x3699);
    obj->model[4] = ModelRead3(0x350005, 0x36B9);
    obj->model[5] = ModelRead3(0x350006, 0x36DD);
    obj->model[6] = ModelRead3(0x35000B, 0x3699);
    obj->model[7] = ModelRead3(0x350007, 0x3699);
    obj->model[8] = ModelRead3(0x350007, 0x3699);
    obj->model[9] = ModelRead3(0x350008, 0x369D);
    obj->model[10] = ModelRead3(0x350009, 0x369D);
    obj->model[11] = ModelRead3(0x35000A, 0x369D);
    ground->places[0] = -1500.0f;
    ground->places[1] = 0.0f;
    ground->places[2] = 1500.0f;
    ground->places[3] = (mechaMarathon_Record & 0xFF) * -1.5f;
    ground->places[3] += (mechaMarathon_Record >> 8) * -150.0f;
    obj->trans.x = -1500.0f;
    Hu3DModelPosSet(obj->model[1], ground->places[1], 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[2], ground->places[2], 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], -60.0f, -2.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], -60.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[5], ground->places[3], -2.0f, 0.0f);
    Hu3DModelPosSet(obj->model[6], ground->places[0], 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[7], ground->places[1], 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[8], ground->places[2], 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[9], ground->places[0], 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[10], ground->places[1], 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[11], ground->places[2], 0.0f, 0.0f);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.003f;
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[6], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[7], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[8], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[9], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[10], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[11], obj->scale.x, obj->scale.y, obj->scale.z);
    for (i = 0; i < 12; i++) {
        Hu3DModelCameraSet(obj->model[i], 1);
    }
    obj->func = mechaMarathon_GroundMain;
}

// Adds the ground.
void mechaMarathon_GroundCreate(void) {
    mechaMarathon_Actors[ACTOR_GROUND].obj = omAddObj(10, 12, 0, -1, mechaMarathon_GroundInit);
}

/* shows the distance signs once the robots are on their way */
void mechaMarathon_SignMain(omObjData *obj) {
    if (mechaMarathon_IsScrolling != 0 && mechaMarathon_FarthestX < 3000.0f) {
        if (mechaMarathon_FarthestX > 750.0f) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
        }
        if (mechaMarathon_FarthestX > 1500.0f) {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[4], HU3D_ATTR_DISPOFF, 0);
        }
        if (mechaMarathon_FarthestX > 2250.0) {
            Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, 0);
        }
    }
}

/* loads the distance signs */
void mechaMarathon_SignInit(omObjData *obj) {
    MarathonActor *sign = &mechaMarathon_Actors[ACTOR_SIGN];
    f32 *x = mechaMarathon_Actors[ACTOR_GROUND].places;
    s16 start[3] = { 0, 2, 1 };
    u16 *num = sign->counts;
    s32 texture = 0;
    void *data;
    s16 i;

    for (i = 0; i < 3; i++) {
        obj->model[i] = ModelRead3(0x350001, 0x3689);
        if (i != 0) {
            mechaMarathon_SignTexture[i] = HmfAnimLink(HmfModelData[obj->model[i]].hmf, texture & 0xFF, 0, "147_suji_DEF");
        } else {
            data = DataRead(0x350003);
            texture = HmfAnimCreate(HmfModelData[obj->model[i]].hmf, data, 0, "147_suji_DEF");
            mechaMarathon_SignTexture[i] = texture;
            DataClose(data);
        }
        Hu3DModelRemakeStatic(obj->model[i]);
        Hu3DModelDynamicFree(obj->model[i]);
        HmfAnimFlagSet(mechaMarathon_SignTexture[i], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        HmfAnimTimeSet(mechaMarathon_SignTexture[i], *num++ = start[i]);
        if (i != 0) {
            Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelCameraSet(obj->model[i], 1);
    }
    for (; i < 6; i++) {
        obj->model[i] = ModelRead3(0x350002, 0x1699);
        if (i != 3) {
            Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelCameraSet(obj->model[i], 1);
    }
    sign->places[0] = *x++;
    sign->places[1] = *x++;
    sign->places[2] = *x;
    obj->trans.x = sign->places[0];
    obj->trans.z = -500.0f;
    Hu3DModelPosSet(obj->model[1], sign->places[1], 0.0f, -500.0f);
    Hu3DModelPosSet(obj->model[2], sign->places[2], 0.0f, -500.0f);
    Hu3DModelPosSet(obj->model[3], sign->places[0], 0.0f, -500.0f);
    Hu3DModelPosSet(obj->model[4], sign->places[1], 0.0f, -500.0f);
    Hu3DModelPosSet(obj->model[5], sign->places[2], 0.0f, -500.0f);
    obj->func = mechaMarathon_SignMain;
}

// Adds the distance signs.
void mechaMarathon_SignCreate(void) {
    mechaMarathon_Actors[ACTOR_SIGN].obj = omAddObj(20, 6, 0, -1, mechaMarathon_SignInit);
}

/* clears the buttons of a player */
void mechaMarathon_PadClear(s32 player) {
    HuPadBtn[gPlayers[player].port] = 0;
    HuPadBtnDown[gPlayers[player].port] = 0;
    HuPadStkX[gPlayers[player].port] = 0;
    HuPadStkY[gPlayers[player].port] = 0;
}

/* changes softly to another motion */
void mechaMarathon_MotionChange(omObjData *obj, u16 motion, s16 start, s16 time, s16 attr) {
    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[motion]), start, time, attr);
}

/* counts how often A and B are pressed together in one third of a second */
void mechaMarathon_PlayerWind(omObjData *obj) {
    MarathonActor *actor = &mechaMarathon_Actors[obj->work[0]];
    MarathonCom *com = &mechaMarathon_Coms[obj->work[0]];
    u16 changeTime[4] = { 30, 20, 10, 5 };
    u16 rate[4] = { 30, 70, 90, 90 };
    u16 rest[4][2] = { { 96, 12 }, { 64, 12 }, { 32, 12 }, { 16, 12 } };
    u16 buttons;
    s16 difficulty;
    s16 num;
    s8 hasA;
    s16 hasB;
    s16 i;
    s16 j;

    if (actor->counts[2] < PAD_TIME) {
        buttons = 0;
        if (actor->counts[5] != 0) {
            difficulty = gPlayers[obj->work[0]].cpu_difficulty;
            if (com->change != 0) {
                com->change--;
            } else {
                com->change = (rand8() % 10) + *(changeTime + difficulty);
                if (rand8() < *rest[difficulty]) {
                    com->interval = rest[difficulty][1];
                } else {
                    com->interval = 300 / ((rand8() % 70) + rate[difficulty]);
                }
            }
            if (com->wait != 0) {
                com->wait--;
            } else {
                buttons = A_BUTTON | B_BUTTON;
                com->wait = com->interval;
            }
        } else {
            buttons = HuPadBtnDown[gPlayers[obj->work[0]].port];
        }
        mechaMarathon_PadHistory[obj->work[0]][actor->counts[2]++] = buttons;
        if (actor->counts[2] >= PAD_TIME) {
            num = 0;
            for (i = 0; i < PAD_TIME;) {
                hasA = FALSE;
                hasB = FALSE;
                for (j = 0; j < 2; j++, i++) {
                    buttons = mechaMarathon_PadHistory[obj->work[0]][i];
                    if (buttons & A_BUTTON) {
                        hasA = TRUE;
                    }
                    if (buttons & B_BUTTON) {
                        hasB = TRUE;
                    }
                    mechaMarathon_PadHistory[obj->work[0]][i] = 0;
                }
                if (hasA & hasB) {
                    num++;
                }
            }
            actor->counts[3] += num;
            actor->counts[1] = num;
            actor->counts[2] = 0;
        }
    }
}

/* a player who winds up the robot */
void mechaMarathon_PlayerMain(omObjData *obj) {
    MarathonActor *actor = &mechaMarathon_Actors[obj->work[0]];
    MarathonActor *other;
    s8 flag = FALSE;
    s16 best;
    s16 num;
    s16 skip;
    s16 i;

    switch (actor->state) {
    case RUNNER_WAIT:
        if (mechaMarathon_TimeLeft > 30) {
            mechaMarathon_MotionChange(obj, 1, 0, 30, 1);
            actor->state = RUNNER_GET_READY;
            PlayMusic(34);
        }
        break;
    case RUNNER_GET_READY:
        if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
            Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            if (obj->work[0] == 0) {
                mechaMarathon_MotionTime = Hu3DModelMotionMaxTimeGet(obj->model[0]);
            }
            actor->state = RUNNER_READY;
        }
        break;
    case RUNNER_READY:
        if (mechaMarathon_Phase == MARATHON_GAME_WIND) {
            mechaMarathon_PlayerWind(obj);
            if (actor->counts[1] != 0) {
                actor->counts[0] = actor->counts[1] - 1;
                Hu3DMotionSpeedSet(obj->model[0], mechaMarathon_WindSpeed[actor->counts[0]]);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
                actor->state = RUNNER_WIND;
                mechaMarathon_SoundPlay((actor->counts[0] < 5) ? 0x26C : 0x26D, obj->work[0]);
            }
        } else if (mechaMarathon_Phase == MARATHON_GAME_FLY) {
            actor->state = RUNNER_TIME_UP;
        }
        break;
    case RUNNER_WIND:
        if (Hu3DMotionTimeGet(obj->model[0]) >= mechaMarathon_MotionTime) {
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            actor->state = RUNNER_READY;
        }
        mechaMarathon_PlayerWind(obj);
        break;
    case RUNNER_TIME_UP:
        if (obj->work[0] == 0) {
            best = -1;
            num = 0;
            for (i = 0; i < 4; i++) {
                other = &mechaMarathon_Actors[i];
                if (other->state != RUNNER_TIME_UP) {
                    flag = TRUE;
                } else if (best < other->counts[3]) {
                    best = other->counts[3];
                    num = 1;
                } else if (best == other->counts[3]) {
                    num++;
                }
            }
            if (!flag) {
                actor->state = RUNNER_LET_GO;
                if (best != 0) {
                    skip = rand8() % num;
                    for (i = 0; i < 4; i++) {
                        other = &mechaMarathon_Actors[i];
                        if (other->counts[3] == best) {
                            if (skip == 0) {
                                other = &ROBOTS[i];
                                other->counts[3] = 1;
                                break;
                            }
                            skip--;
                        }
                    }
                }
            }
        } else {
            other = &mechaMarathon_Actors[0];
            if (other->state == RUNNER_LET_GO) {
                actor->state = other->state;
            }
        }
        if (actor->state == RUNNER_LET_GO) {
            mechaMarathon_MotionChange(obj, 3, 0, 10, 1);
            if (actor->counts[5] == 0) {
                if (actor->counts[3] != 0) {
                    omVibrate(obj->work[0], 20, 0, 20);
                }
            } else {
                if (actor->counts[3] > mechaMarathon_ComWindMax[gPlayers[obj->work[0]].cpu_difficulty]) {
                    actor->counts[3] = mechaMarathon_ComWindMax[gPlayers[obj->work[0]].cpu_difficulty];
                }
            }
        }
        break;
    case RUNNER_LET_GO:
        if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
            Hu3DMotionCopy(obj->model[0], obj->motion[3]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
            actor->state = RUNNER_STEP_BACK;
        }
        break;
    case RUNNER_STEP_BACK:
        actor->places[0] += 4.0f;
        if (actor->places[0] > 190.0f) {
            mechaMarathon_MotionChange(obj, 0, 0, 10, 1);
            actor->state = RUNNER_STAND;
        }
        break;
    case RUNNER_STAND:
        if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_REV, 0);
            actor->state = RUNNER_WATCH;
            mechaMarathon_Flags |= FLAG_NOBODY_PLAYED;
        }
        break;
    case RUNNER_WATCH:
        if (mechaMarathon_FarthestX > 1500.0f) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            actor->state = RUNNER_END;
        } else if (mechaMarathon_Phase == MARATHON_GAME_FINISH) {
            if ((mechaMarathon_Flags & FLAG_SHOW_WINNER) && obj->work[0] != mechaMarathon_Winner) {
                flag = TRUE;
            }
        } else if (mechaMarathon_Phase == MARATHON_GAME_RESULT) {
            flag = TRUE;
        }
        if (flag && _CheckFlag(FLAG_COASTER) == 0) {
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, 0);
            actor->state = RUNNER_END;
        }
        break;
    case RUNNER_END:
        break;
    }
    obj->trans.x = actor->places[0] + mechaMarathon_FarthestX;
    if (actor->state >= RUNNER_STEP_BACK && actor->state <= RUNNER_WATCH) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 9.0f, obj->trans.z + 2.5f);
    }
}

/* sets up a player */
void mechaMarathon_PlayerInit(omObjData *obj) {
    MarathonActor *actor = &mechaMarathon_Actors[obj->work[0]];
    u8 character;
    s32 dir;
    s32 overlayDir;

    // The original clears only the first row.
    memset(mechaMarathon_PadHistory, 0, sizeof(mechaMarathon_PadHistory[0]));
    memset(mechaMarathon_Coms, 0, sizeof(MarathonCom) * 4);
    character = gPlayers[obj->work[0]].character;
    dir = CharFileNoTbl[character].motionDir;
    overlayDir = 0x350000;
    obj->model[0] = ModelRead3(dir | CharFileNoTbl[character].model[0], 0x26A9);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    MotionRead(obj, 0, dir | mechaMarathon_PlayerMotions[character][0]);
    MotionRead(obj, 1, mechaMarathon_PlayerMotions[character][1] | overlayDir);
    MotionRead(obj, 2, dir | mechaMarathon_PlayerMotions[character][6]);
    MotionRead(obj, 3, dir | mechaMarathon_PlayerMotions[character][7]);
    obj->model[1] = ModelRead(1, 0x14C9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        actor->counts[5] = 1;
    }
    actor->places[0] = obj->trans.x = mechaMarathon_PlayerPos[obj->work[1]][0];
    obj->trans.y = mechaMarathon_PlayerPos[obj->work[1]][1];
    obj->trans.z = mechaMarathon_PlayerPos[obj->work[1]][2];
    obj->rot.y = 270.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 9.0f, obj->trans.z + 2.5f);
    Hu3DModelScaleSet(obj->model[1], 1.25f, obj->scale.y, 1.25f);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, 0);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    mechaMarathon_PadClear(obj->work[0]);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = mechaMarathon_PlayerMain;
}

static inline u8 GetMarathonPlayerNo(s16 no) {
    u8 playerNo;

    switch (no) {
    case 1:
        playerNo = 1;
        break;
    case 2:
        playerNo = 2;
        break;
    case 3:
        playerNo = 3;
        break;
    default:
    case 0:
        playerNo = 0;
        break;
    }
    return playerNo;
}

/* makes the players, in a random order */
void mechaMarathon_PlayerCreate(void) {
    MarathonActor *actor;
    omObjData *obj;
    u64 used = 0;
    s16 i;

    for (i = 0; i < 4; i++) {
        s32 no = i;

        actor = &mechaMarathon_Actors[no];
        obj = omAddObj(200, 2, 4, -1, mechaMarathon_PlayerInit);
        obj->work[0] = GetMarathonPlayerNo(no);
        obj->work[1] = mechaMarathon_RandomPick(4, &used);
        actor->obj = obj;
        MgPlayerNum++;
    }
}

/* changes the face of the winner */
void mechaMarathon_WinnerFaceSet(omObjData *obj, u8 anim) {
    s8 character = gPlayers[obj->work[0]].character;

    HmfAnimKill(mechaMarathon_FaceAnim);
    mechaMarathon_FaceAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, mechaMarathon_FaceData[anim], 0, mechaMarathon_FaceNames[character]);
}

const char mechaMarathon_FaceName5[] = "c005l_0_DEF";
const char mechaMarathon_FaceName4[] = "c004l_0_DEF";
const char mechaMarathon_FaceName3[] = "c003l_0_DEF";
const char mechaMarathon_FaceName2[] = "c002l_0_DEF";
const char mechaMarathon_FaceName1[] = "c001l_0_DEF";
const char mechaMarathon_FaceName0[] = "c000l_0_DEF";

/* the winner runs to the robot */
void mechaMarathon_WinnerMain(omObjData *obj) {
    MarathonActor *actor = &mechaMarathon_Actors[ACTOR_WINNER];
    omObjData *robot = ROBOTS[obj->work[0]].obj;
    f32 x;
    s16 character = gPlayers[obj->work[0]].character;
    f32 frame;

    x = robot->trans.x + 90.0f + 50.0f;
    switch (actor->state) {
    case WINNER_START:
        if (obj->trans.x > x) {
            mechaMarathon_MotionChange(obj, 1, 0, 10, 1);
            actor->state = WINNER_START_RUN;
        } else {
            actor->state = WINNER_STAND;
        }
        break;
    case WINNER_START_RUN:
        if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
            Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            actor->places[0] = -0.0f;
            actor->places[1] = -0.0f;
            actor->state = WINNER_RUN;
            HmfAnimFlagSet(mechaMarathon_FaceAnim, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        }
        break;
    case WINNER_RUN:
        actor->places[0] += -0.4f;
        if (actor->places[0] < -4.0f) {
            actor->places[0] = -4.0f;
        }
        actor->places[1] += actor->places[0];
        if (actor->places[1] < -16.0f) {
            actor->places[1] = -16.0f;
        }
        if (mechaMarathon_WinnerBrakeStep == 0) {
            if (obj->trans.x < x + ((character == 5) ? 140.0f : 130.0f)) {
                mechaMarathon_MotionChange(obj, 2, 0, (character == 5) ? 10 : 2, 1);
                mechaMarathon_WinnerBrakeStep = 1;
            }
        } else if (mechaMarathon_WinnerBrakeStep == 1) {
            if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, 0);
                mechaMarathon_WinnerBrakeStep = 2;
            }
        }
        obj->trans.x += actor->places[1];
        if (obj->trans.x < x) {
            obj->trans.x = x;
            actor->state = WINNER_BRAKE;
        }
        break;
    case WINNER_BRAKE:
        frame = Hu3DMotionTimeGet(obj->model[0]);
        if (frame >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
            mechaMarathon_MotionChange(obj, 0, 0, 10, 1);
            HuAudSeqFadeOut(40);
            actor->state = WINNER_STAND;
        }
        break;
    case WINNER_STAND:
        if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            mechaMarathon_Flags |= FLAG_DONE;
            actor->state = WINNER_WAIT_TEXT;
        }
        break;
    case WINNER_WAIT_TEXT:
        if (mechaMarathon_Flags & FLAG_SHOW_WINNER) {
            mechaMarathon_WinnerFaceSet(obj, 1);
            obj->rot.y = CRotM[0].y;
            Hu3DMotionCopy(obj->model[0], obj->motion[3]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            actor->state = WINNER_END;
            CharVoicePlay(mechaMarathon_VoiceFiles[gPlayers[obj->work[0]].character] | mechaMarathon_WinVoice[mechaMarathon_WinMotion[obj->work[0]][0]]);
        }
        break;
    case WINNER_END:
        break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 9.0f, obj->trans.z + 2.5f);
    Hu3DModelScaleSet(obj->model[1], 1.25f, obj->scale.y, 1.25f);
}

/* the winner replaces the player's own object */
void mechaMarathon_WinnerInit(omObjData *obj) {
    MarathonActor *actor = &mechaMarathon_Actors[ACTOR_WINNER];
    s32 no = obj->work[0];
    MarathonActor *playerActor = &mechaMarathon_Actors[no];
    MarathonActor *robotActor = &mechaMarathon_Actors[no + ACTOR_ROBOT];
    omObjData *player = playerActor->obj;
    omObjData *robot = robotActor->obj;
    u16 character = gPlayers[obj->work[0]].character;
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 motion;
    f32 range;
    u16 i;

    obj->model[0] = ModelRead3(dir | CharFileNoTbl[character].model[1], 0x26A9);
    for (i = 0; i < 2; i++) {
        dir = mechaMarathon_FaceDirs[character] << 16;
        mechaMarathon_FaceData[i] = DataRead(dir | mechaMarathon_FaceFiles[i]);
    }
    mechaMarathon_FaceAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, mechaMarathon_FaceData[0], 0, mechaMarathon_FaceNames[character]);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    MotionRead(obj, 0, dir | mechaMarathon_PlayerMotions[character][0]);
    MotionRead(obj, 1, dir | mechaMarathon_PlayerMotions[character][2]);
    MotionRead(obj, 2, dir | mechaMarathon_PlayerMotions[character][3]);
    motion = (rand8() & 1) + 4;
    MotionRead(obj, 3, dir | mechaMarathon_PlayerMotions[character][motion]);
    mechaMarathon_WinMotion[obj->work[0]][0] = motion - 4;
    obj->model[1] = ModelRead(1, 0x14C9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    range = 1125.0f;
    if (abs(robot->trans.x - player->trans.x) > range) {
        actor->places[0] = robot->trans.x + range;
    } else {
        actor->places[0] = player->trans.x;
    }
    obj->trans.x = actor->places[0];
    obj->trans.y = player->trans.y;
    obj->trans.z = player->trans.z;
    obj->rot.y = player->rot.y;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 9.0f, obj->trans.z + 2.5f);
    Hu3DModelScaleSet(obj->model[1], 1.25f, obj->scale.y, 1.25f);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionTimeSet(obj->model[0], Hu3DMotionTimeGet(player->model[0]));
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelAttrChange(player->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(player->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->func = mechaMarathon_WinnerMain;
}

/* makes the winner */
void mechaMarathon_WinnerCreate(u16 no) {
    omObjData *obj = omAddObj(100, 2, 4, -1, mechaMarathon_WinnerInit);

    obj->work[0] = no;
    mechaMarathon_Actors[ACTOR_WINNER].obj = obj;
}

/* plays the sound of a landing after some frames */
void mechaMarathon_LandingSound(omObjData *obj, s16 player) {
    MarathonActor *actor = &mechaMarathon_Actors[obj->work[0]];

    if (actor->values[0] != 0) {
        actor->values[0]--;
        if (actor->values[0] == 0) {
            mechaMarathon_SoundPlay(0x26F, player);
        }
    }
}

const char mechaMarathon_RobotHeadName[] = "heiho_mario_head_DEF";
const char mechaMarathon_RobotElbowName[] = "heiho_mario_elbow_DEF";
const char mechaMarathon_RobotBodyName[] = "heiho_mario_body_DEF";

/* a robot flies as far as it was wound up */
void mechaMarathon_RobotMain(omObjData *obj) {
    MarathonActor *actor = &mechaMarathon_Actors[obj->work[0]];
    MarathonActor *player = &(mechaMarathon_Actors - ACTOR_ROBOT)[obj->work[0]];
    RobotFlight *flight = &(mechaMarathon_Flights - ACTOR_ROBOT)[obj->work[0]];
    omObjData *robot;
    f32 unit[4] = { 1500.0f, 150.0f, 15.0f, 1.5f };
    f32 dist;
    f32 frame;
    f32 scale;
    f32 limit;
    s8 busy = FALSE;
    s16 no = obj->work[0] - ACTOR_ROBOT;
    s16 i;
    s16 digit;

    switch (actor->state) {
    case ROBOT_WAIT:
        if (player->state == RUNNER_WIND) {
            Hu3DMotionSpeedSet(obj->model[0], mechaMarathon_WindSpeed[player->counts[0]]);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
            actor->state = ROBOT_WIND;
        } else if (player->state >= RUNNER_LET_GO) {
            if (player->counts[3] != 0) {
                Hu3DMotionCopy(obj->model[0], obj->motion[1]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
                actor->state = ROBOT_START;
                if (mechaMarathon_HasRobotStarted == 0) {
                    mechaMarathon_HasRobotStarted = 1;
                }
                mechaMarathon_SoundPlay(0x26E, no);
            } else {
                actor->state = ROBOT_DOWN;
                mechaMarathon_FlyingNum--;
            }
        }
        break;
    case ROBOT_WIND:
        if (Hu3DMotionTimeGet(obj->model[0]) >= mechaMarathon_RobotMotionTime) {
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            actor->state = ROBOT_WAIT;
        }
        break;
    case ROBOT_START:
        frame = Hu3DMotionTimeGet(obj->model[0]);
        if (frame >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
            actor->places[1] = -(player->counts[3] * 75 / 1.5);
            if (actor->counts[3] != 0) {
                actor->places[1] -= (rand8() % 15) + 35;
            } else {
                actor->places[1] -= (rand8() % 50) - 25;
            }
            CharFXPlayPlayer(0x103, no);
            mechaMarathon_IsScrolling = 1;
            actor->state = ROBOT_FLY;
        }
        break;
    case ROBOT_FLY:
        if (actor->places[0] < actor->places[1]) {
            if ((actor->counts[3] != 0) & (actor->counts[3] < 4)) {
                switch (actor->counts[3]) {
                case 1:
                    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, 0);
                    actor->counts[3] = 2;
                    break;
                case 2:
                    if (actor->places[2] > 4.0f) {
                        actor->places[2] -= 0.2f;
                    }
                    if (obj->trans.y < 50.0f) {
                        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                        actor->counts[3] = 3;
                    } else if (flight->speedY > -2.0f) {
                        flight->speedY -= 0.2f;
                    }
                    break;
                case 3:
                    if (flight->speedY < 2.0f) {
                        flight->speedY += 0.2f;
                    } else {
                        actor->counts[3] = 4;
                    }
                    break;
                case 4:
                case 5:
                    break;
                }
            } else {
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, 0);
                if (actor->places[2] != 0.0f) {
                    actor->places[2] -= (actor->counts[3] != 0) ? 0.01f : 0.1f;
                    if (actor->places[2] < 0.0f) {
                        actor->places[2] = 0.0f;
                    }
                } else if (actor->counts[3] == 0 && flight->offset != 0.0f) {
                    flight->offset -= 0.1f;
                    if (flight->offset < 0.0f) {
                        flight->offset = 0.0f;
                    }
                }
                if (flight->speedY != -4.0f) {
                    flight->speedY -= 0.2f;
                    if (flight->speedY < -4.0f) {
                        flight->speedY = -4.0f;
                    }
                }
            }
        } else {
            if (actor->places[2] != 8.0f) {
                actor->places[2] += 0.2f;
                if (actor->places[2] > 8.0f) {
                    actor->places[2] = 8.0f;
                }
            }
            limit = (actor->counts[1] != 0) ? 100.0f : 75.0f;
            if (flight->flags & 0x10) {
                if (!(flight->flags & 1)) {
                    if (actor->counts[2] != 0) {
                        actor->counts[2]--;
                    } else {
                        flight->speedY = -(((rand8() % 11) + 5) / 10 + 2.0f);
                        actor->counts[2] = rand8() & 0x3C;
                        flight->flags = 1;
                    }
                }
            } else if (obj->trans.y > limit) {
                if (flight->speedY > 0.0f) {
                    flight->accelY = -0.2f;
                    flight->speedY += flight->accelY;
                    if (flight->speedY < 0.0f) {
                        actor->counts[1] = 1;
                        flight->height = obj->trans.y;
                        flight->flags = 0x10;
                    }
                }
            } else if (flight->speedY != 4.0f) {
                flight->accelY = 0.2f;
                flight->speedY += flight->accelY;
                if (flight->speedY > 4.0f) {
                    flight->speedY = 4.0f;
                }
            }
            if (actor->counts[1] != 0) {
                if (!(flight->flags & 0x10) && flight->speedY < 0.0f) {
                    flight->speed = 2.0f;
                    flight->offset += flight->speed;
                } else {
                    if (flight->flags & 0x10) {
                        if (flight->flags & 0x20) {
                            flight->accelY += 0.5f;
                            if (flight->accelY > 1.0f) {
                                flight->accelY = 1.0f;
                            }
                            flight->speedY += flight->accelY;
                            if (flight->speedY >= 1.0f) {
                                flight->speedY = 1.0f;
                            }
                            if (obj->trans.y + flight->speedY >= flight->height) {
                                flight->flags ^= 0x20;
                            }
                        } else {
                            flight->accelY += -0.5f;
                            if (flight->accelY < -1.0f) {
                                flight->accelY = -1.0f;
                            }
                            flight->speedY += flight->accelY;
                            if (flight->speedY <= -1.0f) {
                                flight->speedY = -1.0f;
                            }
                            if (obj->trans.y + flight->speedY <= flight->height) {
                                flight->flags ^= 0x20;
                            }
                        }
                    }
                    if (flight->flags & 1) {
                        if (flight->offset < 0.0f) {
                            flight->speed += 0.2f;
                            if (flight->speed > 2.0f) {
                                flight->speed = 2.0f;
                            }
                            flight->offset += flight->speed;
                            if (flight->offset >= 0.0f) {
                                flight->flags |= 0x10;
                            }
                        } else {
                            flight->speed -= 0.5f;
                            if (flight->speed < -3.0f) {
                                flight->speed = -3.0f;
                            }
                            flight->offset += flight->speed;
                        }
                    } else if (flight->flags & 2) {
                        flight->speed += -0.2f;
                        if (flight->speed < -1.0f) {
                            flight->speed = -1.0f;
                        }
                        flight->offset += flight->speed;
                        if (flight->offset < -2.0f) {
                            flight->flags ^= 2;
                        }
                    } else {
                        flight->speed += 0.2f;
                        if (flight->speed > 1.0f) {
                            flight->speed = 1.0f;
                        }
                        flight->offset += flight->speed;
                        if (flight->offset > 2.0f) {
                            flight->flags ^= 2;
                        }
                    }
                }
            }
        }
        actor->places[0] -= actor->places[2];
        obj->trans.y += flight->speedY;
        if (obj->trans.y < 10.0f) {
            if (actor->counts[3] != 0) {
                actor->counts[4] = 20;
            } else {
                Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
            }
            obj->trans.y = 10.0f;
            actor->values[0] = 9;
            if (mechaMarathon_PlayerSound[no] != -1) {
                HuAudFXStop(mechaMarathon_PlayerSound[no]);
            }
            mechaMarathon_PlayerSound[no] = HuAudFXPlayPlayerChecked(0x270, no);
            Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_PAUSE, 0);
            actor->state = ROBOT_LAND;
        }
        break;
    case ROBOT_LAND:
        frame = Hu3DMotionTimeGet(obj->model[0]);
        if (frame >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
            if (actor->counts[4] != 0) {
                actor->counts[4]--;
            } else {
                mechaMarathon_FlyingNum--;
                actor->state = ROBOT_DOWN;
            }
        }
        if (actor->counts[3] == 0) {
            actor->places[3] -= 1.5f;
        }
        mechaMarathon_LandingSound(obj, no);
        break;
    case ROBOT_DOWN:
        if (mechaMarathon_Phase == MARATHON_GAME_FINISH) {
            if (mechaMarathon_FarthestX != 0.0f && obj->work[0] == ACTOR_ROBOT) {
                dist = 65535.0f;
                for (i = 0; i < 4; i++) {
                    player = &ROBOTS[i];
                    robot = player->obj;
                    if (player->state != ROBOT_DOWN) {
                        busy = TRUE;
                        break;
                    }
                    if (robot->trans.x - mechaMarathon_FarthestX < dist) {
                        dist = robot->trans.x - mechaMarathon_FarthestX;
                        mechaMarathon_Winner = i;
                    }
                }
                if (!busy) {
                    if (dist < 0.0f) {
                        dist = -dist;
                    }
                    for (i = 0; i < 4; i++) {
                        digit = 0;
                        while (dist - unit[i] >= 0.0f) {
                            dist -= unit[i];
                            digit++;
                        }
                        if (digit >= 10) {
                            digit = 9;
                        }
                        mechaMarathon_DistanceDigits[i] = digit;
                    }
                    mechaMarathon_Distance = mechaMarathon_DistanceDigits[0] * 10 * 256;
                    mechaMarathon_Distance += mechaMarathon_DistanceDigits[1] << 8;
                    mechaMarathon_Distance += mechaMarathon_DistanceDigits[2] * 10;
                    mechaMarathon_Distance += mechaMarathon_DistanceDigits[3];
                    if (_CheckFlag(FLAG_COASTER) == 0) {
                        mechaMarathon_WinnerCreate(mechaMarathon_Winner);
                    }
                    actor->state = ROBOT_END;
                }
            }
            mechaMarathon_LandingSound(obj, no);
        }
        break;
    case 3:
    case ROBOT_END:
    case 8:
        break;
    }
    if (actor->state == ROBOT_FLY) {
        actor->pitch = obj->trans.y * 10.0f;
        HuAudFXPitchSet(mechaMarathon_PlayerSound[no], actor->pitch);
    }
    if (mechaMarathon_IsScrolling != 0) {
        obj->trans.x = actor->places[0] + mechaMarathon_FarthestX + flight->offset;
        if (actor->counts[0] == 0) {
            if (abs(obj->trans.x) > 1500) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                actor->counts[0] = 1;
            } else {
                Hu3DModelPosSet(obj->model[1], obj->trans.x + actor->places[3], 9.0f, obj->trans.z + 2.5f);
                scale = 1.0 - obj->trans.y * 0.0025;
                Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
                Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z + 2.5f);
            }
        }
    }
}

/* sets up a robot */
void mechaMarathon_RobotInit(omObjData *obj) {
    MarathonActor *actor = &mechaMarathon_Actors[obj->work[0]];
    omObjData *player = (mechaMarathon_Actors - ACTOR_ROBOT)[obj->work[0]].obj;
    void *data;
    s32 dir;
    s16 i;

    memset(mechaMarathon_Flights, 0, sizeof(RobotFlight) * 4);
    for (i = 0; i < 4; i++) {
        mechaMarathon_PlayerSound[i] = -1;
    }
    dir = 0x350000;
    obj->model[0] = ModelRead3(0x35000C, 0x34A9);
    for (i = 0; i < 3; i++) {
        data = DataRead(mechaMarathon_RobotTexFiles[0][obj->work[1] * 3 + i] | dir);
        HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, mechaMarathon_RobotTexNames[i]);
        DataClose(data);
    }
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    MotionRead(obj, 0, mechaMarathon_RobotMotions[0] | dir);
    MotionRead(obj, 1, mechaMarathon_RobotMotions[1] | dir);
    MotionRead(obj, 2, mechaMarathon_RobotMotions[2] | dir);
    MotionRead(obj, 3, mechaMarathon_RobotMotions[3] | dir);
    obj->model[1] = ModelRead(1, 0x14C9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    obj->model[2] = ModelRead(11, 0x14CD);
    HmfModelObjAttrSet(obj->model[2], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[2]);
    Hu3DModelDynamicFree(obj->model[2]);
    HuMtxTransF(HmfModelData[obj->model[2]].mtx, 0.0f, 15.0f, 0.0f);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    actor->places[0] = obj->trans.x = player->trans.x - 90.0f;
    obj->trans.y = player->trans.y;
    obj->trans.z = player->trans.z;
    obj->rot.y = player->rot.y;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.7f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 9.0f, obj->trans.z + 2.5f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, 0);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    if (obj->work[0] == ACTOR_ROBOT) {
        mechaMarathon_RobotMotionTime = Hu3DModelMotionMaxTimeGet(obj->model[0]);
    }
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[2], 1);
    actor->counts[2] = rand8() & 0x3C;
    obj->func = mechaMarathon_RobotMain;
}

/* makes the robots */
void mechaMarathon_RobotCreate(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        MarathonActor *actor = &mechaMarathon_Actors[i + ACTOR_ROBOT];
        omObjData *obj = omAddObj(300, 3, 4, -1, mechaMarathon_RobotInit);

        obj->work[0] = i + 9;
        obj->work[1] = gPlayers[i].character;
        actor->obj = obj;
    }
}

/* shows the distance and compares it with the record */
void mechaMarathon_DistanceMain(omObjData *obj) {
    MarathonActor *actor = &mechaMarathon_Actors[ACTOR_RECORD];
    s16 i;

    switch (mechaMarathon_DistanceState) {
    case DISTANCE_WAIT:
        if (mechaMarathon_Phase == MARATHON_GAME_FINISH && GMesStatGet() == 0) {
            mechaMarathon_DistanceState = DISTANCE_SHOW;
            mechaMarathon_DistanceTimer = 5;
        }
        break;
    case DISTANCE_SHOW:
        if (--mechaMarathon_DistanceTimer == 0) {
            for (i = 0; i < 10; i++) {
                if (i < 4) {
                    SprBankSet(actor->values[1], i, mechaMarathon_DistanceDigits[i]);
                }
                if (i != 0 || mechaMarathon_DistanceDigits[0] != 0) {
                    SprAttrReset(actor->values[1], i, HUSPR_ATTR_DISPOFF);
                }
            }
            if (mechaMarathon_Distance > mechaMarathon_Record) {
                mechaMarathon_DistanceTimer = 10;
                mechaMarathon_DistanceState = DISTANCE_RECORD;
            } else {
                mechaMarathon_DistanceTimer = 45;
                mechaMarathon_DistanceState = DISTANCE_FADE;
            }
            mechaMarathon_DistanceAlpha = 255;
        }
        break;
    case DISTANCE_RECORD:
        if (--mechaMarathon_DistanceTimer == 0) {
            mechaMarathon_RecordText = GMesCreate(GMES_MES_RECORD);
            mechaMarathon_DistanceTimer = 60;
            mechaMarathon_DistanceState = DISTANCE_FADE_RECORD;
        }
        break;
    case DISTANCE_FADE_RECORD:
        if (mechaMarathon_DistanceTimer != 0) {
            mechaMarathon_DistanceTimer--;
            break;
        }
        for (i = 0; i < 10; i++) {
            HuSprAlphaSet(actor->values[1], i, mechaMarathon_DistanceAlpha);
        }
        if (mechaMarathon_DistanceAlpha != 0) {
            mechaMarathon_DistanceAlpha -= 16;
            if (mechaMarathon_DistanceAlpha < 0) {
                mechaMarathon_DistanceAlpha = 0;
            }
        } else {
            mechaMarathon_DistanceState = DISTANCE_DONE;
            GWMgRecordSet(4, mechaMarathon_Distance);
        }
        break;
    case DISTANCE_FADE:
        if (mechaMarathon_DistanceTimer != 0) {
            mechaMarathon_DistanceTimer--;
            break;
        }
        for (i = 0; i < 10; i++) {
            HuSprAlphaSet(actor->values[1], i, mechaMarathon_DistanceAlpha);
        }
        if (mechaMarathon_DistanceAlpha != 0) {
            mechaMarathon_DistanceAlpha -= 16;
            if (mechaMarathon_DistanceAlpha < 0) {
                mechaMarathon_DistanceAlpha = 0;
            }
        } else {
            mechaMarathon_DistanceState = DISTANCE_DONE;
        }
        break;
    case DISTANCE_DONE:
        if (_CheckFlag(FLAG_COASTER) != 0) {
            mechaMarathon_Flags |= FLAG_NO_WINNER;
            mechaMarathon_DistanceState = DISTANCE_END;
        } else if (mechaMarathon_Flags & FLAG_DONE) {
            mechaMarathon_Flags |= FLAG_SHOW_WINNER;
            mechaMarathon_DistanceState = DISTANCE_END;
        }
        break;
    case DISTANCE_END:
        break;
    }
}

/* makes the sprites of the record and the distance */
void mechaMarathon_DistanceInit(omObjData *obj) {
    MarathonActor *actor = &mechaMarathon_Actors[ACTOR_RECORD];
    s16 pos[2][2] = { { 32, 22 }, { 92, 120 } };
    u16 num[2] = { 6, 10 };
    u16 recordAnim;
    u16 recordDotAnim;
    u16 dotAnim;
    u16 anim;
    s16 *group;
    s16 i;
    s16 j;

    actor->state = espFileLoad(0x45);
    actor->counts[0] = espFileLoad(0x38);
    actor->counts[1] = espFileLoad(0x44);
    recordAnim = espFileLoad(0x350028);
    recordDotAnim = espFileLoad(0x350029);
    dotAnim = espFileLoad(0x35002A);
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            group = &actor->values[0];
        } else {
            group = &actor->values[1];
        }
        *group = SprCreate(num[i], 5);
        SprPosSet(*group, 0, *pos[i], pos[i][1]);
        SprAnimSet(*group, 0, (i != 0) ? actor->counts[0] : actor->state, 0);
        HuSprAnmModeSet(*group, 0, HUSPR_ANM_STOP);
        SprAttrSet(*group, 0, HUSPR_ATTR_XLU);
        SprAttrSet(*group, 0, (i != 0) << 15);
        for (j = 1; j < num[i]; j++) {
            HuSprParentSet(*group, j, 0);
            if (i != 0) {
                if (j < 4) {
                    anim = actor->counts[0];
                } else if (j == 4) {
                    anim = dotAnim;
                } else {
                    anim = actor->counts[1];
                }
            } else {
                if (j < 4) {
                    anim = actor->state;
                } else if (j == 4) {
                    anim = recordDotAnim;
                } else {
                    anim = recordAnim;
                }
            }
            SprAnimSet(*group, j, anim, 0);
            HuSprAnmModeSet(*group, j, HUSPR_ANM_STOP);
            SprPosSet(*group, j, (i != 0) ? mechaMarathon_DistanceShowX[j] : mechaMarathon_DistanceX[j], 0);
            SprAttrSet(*group, j, HUSPR_ATTR_XLU);
            SprAttrSet(*group, j, (i != 0) << 15);
            // Unused in the game: both sides are the same. The ROM still tests i and has both copies of the test of j.
            if (i != 0) {
                if (j == 4) {
                    SprBankSet(*group, 4, 0);
                }
            } else {
                if (j == 4) {
                    SprBankSet(*group, 4, 0);
                }
            }
        }
        if (i != 0) {
            SprBankSet(*group, 5, 24);
            SprBankSet(*group, 6, 0);
            SprBankSet(*group, 7, 17);
            SprBankSet(*group, 8, 3);
            SprBankSet(*group, 9, 18);
        } else {
            SprBankSet(*group, 5, 0);
        }
    }
    for (j = 0; j < 4; j++) {
        SprBankSet(actor->values[0], j, mechaMarathon_RecordDigits[j]);
    }
    obj->func = mechaMarathon_DistanceMain;
}

/* splits the record into its digits, or takes the default digits when there is no record */
void mechaMarathon_RecordGet(void) {
    u16 record = GWMgRecordGet(4);

    mechaMarathon_Record = record;
    if (mechaMarathon_Record != 0) {
        mechaMarathon_RecordDigits[0] = (mechaMarathon_Record >> 8) / 10;
        mechaMarathon_RecordDigits[1] = (mechaMarathon_Record >> 8) % 10;
        mechaMarathon_RecordDigits[2] = (record & 0xFF) / 10;
        mechaMarathon_RecordDigits[3] = (record & 0xFF) % 10;
    } else {
        mechaMarathon_Record = mechaMarathon_RecordDigits[0] * 10 * 256;
        mechaMarathon_Record += mechaMarathon_RecordDigits[1] << 8;
        mechaMarathon_Record += mechaMarathon_RecordDigits[2] * 10;
        mechaMarathon_Record += mechaMarathon_RecordDigits[3];
    }
    mechaMarathon_Actors[ACTOR_RECORD].obj = omAddObj(400, 0, 0, -1, mechaMarathon_DistanceInit);
}

/* hides the time some frames after the end */
void mechaMarathon_TimeHide(omObjData *obj) {
    if (mechaMarathon_TimeHideTimer != 0) {
        if (--mechaMarathon_TimeHideTimer == 0) {
            GMesTimerEnd();
        }
    }
    if (mechaMarathon_Timer != 0) {
        mechaMarathon_Timer--;
    }
}

/* counts the time down */
void mechaMarathon_TimeMain(omObjData *obj) {
    if (mechaMarathon_TimeLeft != 0) {
        mechaMarathon_TimeLeft--;
    } else if (mechaMarathon_Phase == MARATHON_GAME_FLY) {
        obj->func = mechaMarathon_TimeHide;
    }
    GMesTimerValueSet((mechaMarathon_TimeLeft + 29) / 30);
}

/* shows the time: 10 seconds */
void mechaMarathon_TimeShow(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, 10, 160, 28);
    obj->func = mechaMarathon_TimeMain;
}

/* shows "start" */
void mechaMarathon_StartShow(omObjData *obj) {
    switch (mechaMarathon_Phase) {
    case MARATHON_GAME_START:
        if (mechaMarathon_TimeLeft == 0) {
            GMesCreate(GMES_MES_START_A);
            mechaMarathon_TimeLeft++;
        }
        break;
    case MARATHON_GAME_WIND:
        obj->func = mechaMarathon_TimeShow;
        break;
    }
}

// Leaves the minigame.
void mechaMarathon_GameExit(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

/* leaves after the picture is dark */
void mechaMarathon_FadeOutWait(omObjData *obj) {
    s16 i;

    if (WipeStatGet() == 0) {
        if (mechaMarathon_Winner != -1) {
            for (i = 0; i < 2; i++) {
                DataClose(mechaMarathon_FaceData[i]);
            }
        }
        obj->func = mechaMarathon_GameExit;
    }
}

/* leaves when the game is stopped */
void mechaMarathon_StopCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = mechaMarathon_FadeOutWait;
    }
}

/* rules of the game */
void mechaMarathon_GameMain(omObjData *obj) {
    switch (mechaMarathon_Phase) {
    case MARATHON_GAME_INTRO:
        if (mechaMarathon_TimeLeft == 0) {
            HuAudFXPlay(0x4A1);
        }
        if (mechaMarathon_TimeLeft++ > 60) {
            mechaMarathon_Phase = MARATHON_GAME_START;
            mechaMarathon_TimeLeft = 0;
        }
        break;
    case MARATHON_GAME_START:
        if (GMesStatGet() == 0) {
            mechaMarathon_Phase = MARATHON_GAME_WIND;
            mechaMarathon_TimeLeft = 301;
        }
        break;
    case MARATHON_GAME_WIND:
        if (mechaMarathon_TimeLeft == 0) {
            mechaMarathon_Phase = MARATHON_GAME_FLY;
        }
        break;
    case MARATHON_GAME_FLY:
        if (mechaMarathon_FlyingNum == 0) {
            GMesCreate(GMES_MES_FINISH_A);
            if (mechaMarathon_FarthestX != 0.0f) {
                mechaMarathon_Phase = MARATHON_GAME_FINISH;
            } else {
                mechaMarathon_Phase = MARATHON_GAME_NOBODY;
                HuAudSeqFadeOut(40);
            }
            mechaMarathon_Timer = 60;
        }
        break;
    case MARATHON_GAME_FINISH:
        if (mechaMarathon_Flags & FLAG_NO_WINNER) {
            mechaMarathon_Phase = MARATHON_GAME_RESULT;
            mechaMarathon_TimeLeft = 1;
            gPlayers[mechaMarathon_Winner].coins_mg_bonus = 10;
        } else if ((mechaMarathon_Flags & FLAG_SHOW_WINNER) && mechaMarathon_Winner >= 0) {
            GMesCreate(GMES_MES_WINNER, gPlayers[mechaMarathon_Winner].character);
            if (mechaMarathon_Distance <= mechaMarathon_Record) {
                PlayMusic(81);
                mechaMarathon_TimeLeft = 120;
            } else {
                PlayMusic(85);
                mechaMarathon_TimeLeft = 162;
            }
            mechaMarathon_Phase = MARATHON_GAME_RESULT;
            gPlayers[mechaMarathon_Winner].coins_mg_bonus = 10;
        }
        break;
    case MARATHON_GAME_NOBODY:
        if (GMesStatGet() == 0) {
            if (_CheckFlag(FLAG_COASTER) != 0) {
                if (mechaMarathon_Timer == 0) {
                    mechaMarathon_Phase = MARATHON_GAME_EXIT;
                }
            } else if (mechaMarathon_Flags & FLAG_NOBODY_PLAYED) {
                GMesCreate(GMES_MES_DRAW);
                PlayMusic(87);
                mechaMarathon_Phase = MARATHON_GAME_RESULT;
                mechaMarathon_TimeLeft = 120;
            }
        }
        break;
    case MARATHON_GAME_RESULT:
        if (--mechaMarathon_TimeLeft == 0) {
            mechaMarathon_Phase = MARATHON_GAME_EXIT;
            if (mechaMarathon_Flags & FLAG_NO_WINNER) {
                HuAudSeqFadeOut(40);
            }
        }
        break;
    case MARATHON_GAME_EXIT:
        InitFadeOut(0, 20);
        obj->func = mechaMarathon_FadeOutWait;
        break;
    }
    mechaMarathon_CameraWinnerMove();
}

/* makes the objects of the game */
void mechaMarathon_GameInit(omObjData *obj) {
    mechaMarathon_ActorClear();
    mechaMarathon_AnimClear();
    mechaMarathon_Phase = MARATHON_GAME_INTRO;
    mechaMarathon_Flags = 0;
    mechaMarathon_FarthestX = 0.0f;
    mechaMarathon_TimeLeft = 0;
    mechaMarathon_Phase = MARATHON_GAME_INTRO;
    mechaMarathon_FlyingNum = 4;
    mechaMarathon_Winner = -1;
    mechaMarathon_GroundCreate();
    mechaMarathon_SignCreate();
    mechaMarathon_PlayerCreate();
    mechaMarathon_RobotCreate();
    mechaMarathon_RecordGet();
    InitFadeIn(0, 16);
    obj->func = mechaMarathon_GameMain;
    omAddObj(5, 0, 0, -1, mechaMarathon_CameraWinnerMove);
    mechaMarathon_Phase = MARATHON_GAME_INTRO;
    omAddObj(1000, 0, 0, -1, mechaMarathon_StartShow);
}

/* sets up the game */
void mechaMarathon_StageInit(void) {
    omObjData *obj;

    Hu3DAnimInit(30);
    HmfSprInit(20);
    omInitObjMan(30, 0);
    omSysObjInit();
    HmfLightMaxSet(1);
    HmfLightDirSet(0, -100.0f, 60.0f, 100.0f);
    HmfLightColorSet(0, 144, 144, 144);
    HmfLightDirSet(1, -100.0f, 60.0f, 100.0f);
    HmfLightColorSet(1, 255, 255, 255);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 22.386f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(1, 22.386f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(900, 0, 0, -1, mechaMarathon_GameInit);
    omAddObj(900, 0, 0, -1, mechaMarathon_StopCheck);
    GMesPreload("\x82\x60\x82\x61\x82\x62", 0); // "ABC" in full width letters (Shift-JIS)
    GMesPreload("\x82\x60\x82\x61\x82\x62", 1); // "ABC" in full width letters (Shift-JIS)
}
