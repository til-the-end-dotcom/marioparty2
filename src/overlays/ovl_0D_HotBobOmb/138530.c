/*
 * Hot Bob-omb, a battle minigame for four players.
 *
 * The players throw a Bob-omb to each other while its fuse burns. The one who holds it when it
 * explodes is out. There are three rounds, and the fuse gets shorter each time; the last player wins.
 *
 * The state of the game (GAME_...), of each player (PLAYER_...) and of the bomb (BOMB_...) are three
 * state machines. A receiver presses B to catch the bomb: too early or not at all, and it falls. The fuse has a random length that the players cannot see. The bomb gets redder and
 * swells faster towards the end.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "math.h"
#include "variables.h"
#include "engine/graphics.h"
#include "engine/input.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/object.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define PLAYER_NUM 4
#define ROUND_NUM 3
#define AUDIENCE_HOP ROUND_NUM // entry of hotBobOmb_fuseTimes with the length of a hop of the audience
#define BOMB_MODEL_NUM 5
#define EXPLOSION_NUM 3
#define BOMB_SHADOW 5
#define BOMB_MOTION 8
#define BOMB_DROP_TIME 26
#define LERP(from, to, rate) ((from) * (1.0f - (rate)) + (to) * (rate))
#define BOMB_ANIM_SET(obj, no, file)                                                                                  \
    {                                                                                                                 \
        modelNo = (obj)->model[no];                                                                                   \
        data = DataRead(file);                                                                                        \
        hotBobOmb_bombTex[no] = HmfAnimCreate(HmfModelData[(u16)modelNo].hmf, data, 0, "c104_n0_DEF"); \
        HmfAnimFlagSet(hotBobOmb_bombTex[no], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);                                                      \
        HuMemMemoryFreePerm(data);                                                                                    \
        Hu3DModelRemakeStatic(modelNo);                                                                                       \
    }

typedef enum GameState {
    GAME_WAIT,
    GAME_PLAY,
    GAME_END
} GameState;

typedef enum PlayerState {
    PLAYER_IDLE,
    PLAYER_OUT,
    PLAYER_THREW,
    PLAYER_RECEIVE,
    PLAYER_REACH, /* the button was pressed; too early is a miss */
    PLAYER_CATCH,
    PLAYER_THROW,
    PLAYER_MISS, /* drops the bomb and picks it up */
    PLAYER_REACH_WAIT, /* in time, the bomb is still on its way */
    PLAYER_HOLD,
    PLAYER_WINNER
} PlayerState;

typedef enum BombState {
    BOMB_DROP_FIRST,
    BOMB_HELD,
    BOMB_FLY,
    BOMB_FALL, /* the receiver missed it */
    BOMB_BOUNCE,
    BOMB_LIFT_WAIT, /* this and the next one never happen */
    BOMB_LIFT,
    BOMB_EXPLODE,
    BOMB_GONE,
    BOMB_DROP_NEXT,
    BOMB_END
} BombState;

/* direction from one player to another, seen from the first one */
enum {
    DIR_LEFT = 0,
    DIR_RIGHT = 1,
    DIR_ACROSS = 2
};

/* motions of a player; three in a row are for a partner across, to the right and to the left */
typedef enum PlayerMotion {
    MOTION_OUT = 0,
    MOTION_IDLE = 4,
    MOTION_LOOK_LEFT = 6,
    MOTION_LOOK_RIGHT = 7,
    MOTION_WIN = 8,
    MOTION_LOSE = 10,
    MOTION_RECEIVE = 11,
    MOTION_HOLD = 14,
    MOTION_MISS = 17
} PlayerMotion;

/* place of a player and of the bomb that the player holds */
typedef struct BombPlayer {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ f32 scale;
    /* 0x14 */ Vec bombPos;
    /* 0x20 */ f32 bombRotY;
    /* 0x24 */ f32 time;
    /* 0x28 */ s32 playerNo;
    /* 0x2C */ s32 unk2C;
} BombPlayer; // sizeof 0x30

extern Vec hotBobOmb_cameraPos; // position of the camera, not used
extern Vec hotBobOmb_cameraAt; // place the camera looks at, not used
extern Vec hotBobOmb_cameraUp; // direction that is up for the camera, not used
extern s32 hotBobOmb_createNo; // number of the player that is created
extern omObjData *hotBobOmb_bombObj; // object of the bomb
extern s32 hotBobOmb_playerOrder[PLAYER_NUM]; // players in the order in which they are created
extern BombPlayer hotBobOmb_playerSetup[PLAYER_NUM]; // place, direction and bomb position of each player
extern s32 hotBobOmb_throwDirs[PLAYER_NUM][PLAYER_NUM + 1]; // direction (DIR_...) from each player to each other player; the last column is for no receiver
extern s32 hotBobOmb_soundPans[PLAYER_NUM]; // place of the sounds of each player between left and right
extern f32 hotBobOmb_audienceY; // y of the audience
extern s32 hotBobOmb_unusedFrame; // counts from 0 to 3, not used
extern s32 hotBobOmb_isMusicStarted; // the music has been started
extern s32 hotBobOmb_bombFrame; // frame of the pictures of the bomb
extern f32 hotBobOmb_swellAngle; // angle of the wave that lets the bomb swell
extern f32 hotBobOmb_swellDir; // 1 the bomb grows, -1 it shrinks
extern f32 hotBobOmb_lastScale; // size of the bomb in the last frame
extern s32 hotBobOmb_swellCount; // waves since the bomb changed, makes them faster and smaller
extern s32 hotBobOmb_swellTimer; // frames of the current wave
extern s32 hotBobOmb_swellState; // -1 until the first waves are over
extern f32 hotBobOmb_swellHeight; // height of the wave, grows with the time
extern f32 hotBobOmb_bounceRate; // rest of the bounce, falls from 1 to 0
extern s32 hotBobOmb_isSquashed; // the bomb is squashed on the ground
extern s32 hotBobOmb_ports[PLAYER_NUM]; // controller of each player
extern s32 hotBobOmb_round; // number of the round (0 to 2)
extern s16 hotBobOmb_isCoaster; // the game is played in the Minigame Coaster, there is no winner scene
extern s16 hotBobOmb_startSound; // sound at the start, fades out with the start message
extern s32 hotBobOmb_fuseTime; // time until the bomb explodes
extern s32 hotBobOmb_audienceTimer; // frames left in the hop of the audience
extern s32 hotBobOmb_fuseTimes[ROUND_NUM + 1]; // time until the explosion for each round, and AUDIENCE_HOP
extern u16 hotBobOmb_waitTimer; // frames until the next part begins
extern u16 hotBobOmb_fuseTimer; // frames until fuseTime falls by one
extern u16 hotBobOmb_catchWindow; // frames after the arrival in which the bomb is not yet missed
extern s16 hotBobOmb_bombModels[BOMB_MODEL_NUM]; // models of the bomb, from black to red
extern f32 hotBobOmb_flyHeight; // height of the flight of the bomb
extern s16 hotBobOmb_explosionModels[EXPLOSION_NUM]; // models of the explosion, only the first one is used
extern s32 hotBobOmb_isTooEarly[PLAYER_NUM]; // the player has pressed the button too early and can not try again
extern s16 hotBobOmb_audienceSprGrp; // sprite group of the audience at the bottom, shadows of Bob-ombs
extern s16 hotBobOmb_bombTex[BOMB_MODEL_NUM]; // pictures in the models of the bomb
extern s32 D_80106EE4_13CC14_HotBobOmb; // set to 0, never read
extern s32 hotBobOmb_bombState; // state of the bomb (BOMB_...)
extern s32 hotBobOmb_isFree[PLAYER_NUM]; // the player can throw or catch
extern u16 hotBobOmb_lastButtons[PLAYER_NUM]; // buttons of each player in the last frame
extern s32 hotBobOmb_winVoices[PLAYER_NUM]; // files of the winning motions
extern s32 hotBobOmb_colorTimer; // counts the changes of the bomb; every third one makes it redder
extern s8 hotBobOmb_stickXs[PLAYER_NUM]; // x of the stick of each player
extern s32 hotBobOmb_playerStates[PLAYER_NUM]; // state of each player (PLAYER_...)
extern s32 hotBobOmb_isSameSide; // thrower and receiver stand on the same side, left or right
extern s32 hotBobOmb_lookDir; // direction from the current player to the receiver (DIR_...)
extern s16 hotBobOmb_results[PLAYER_NUM]; // place of each player, 0 the winner
extern u16 hotBobOmb_pressedButtons[PLAYER_NUM]; // buttons that each player pressed in this frame
extern u8 hotBobOmb_isExitStarted; // the overlay is left early
extern s16 hotBobOmb_backSprGrp; // sprite group of the background, a ring with Bob-ombs around it
extern s32 hotBobOmb_landTimer; // frames in which the bomb lands with the receiver
extern s32 hotBobOmb_endTimer; // frames until the next step at the end
extern s32 hotBobOmb_holdTimers[PLAYER_NUM]; // frames until the player gets out of the pose with the bomb
extern s32 hotBobOmb_throwDir; // direction of the current throw (DIR_...)
extern s32 hotBobOmb_endStep; // step in GameEnd
extern s16 hotBobOmb_backAnim; // picture of the background
extern s32 hotBobOmb_flyTimer; // frames left in the current movement of the bomb
extern s32 hotBobOmb_flyTime; // length of the current movement of the bomb
extern s32 hotBobOmb_isMotionNew[PLAYER_NUM]; // the player starts the next motion
extern s32 hotBobOmb_thrower; // player who has or throws the bomb
extern s32 hotBobOmb_winner; // number of the winner, -1 none
extern s32 hotBobOmb_state; // state of the game (GAME_...)
extern u8 hotBobOmb_isHuman[PLAYER_NUM]; // the player is not played by the computer
extern s8 hotBobOmb_stickYs[PLAYER_NUM]; // y of the stick of each player
extern s32 hotBobOmb_comTimers[PLAYER_NUM]; // frames until each computer player throws
extern s32 hotBobOmb_receiver; // player who receives the bomb

void hotBobOmb_StageMain(omObjData *obj);
void hotBobOmb_PlayerInit(omObjData *obj);
void hotBobOmb_BombInit(omObjData *obj);
int abs(int);
void hotBobOmb_OvlEntry(void);
void hotBobOmb_FuseInit(void);
void hotBobOmb_FuseMain(omObjData *obj);
void hotBobOmb_StartWait(omObjData *obj);
void hotBobOmb_CameraInit(void);
void hotBobOmb_CameraUpdate(void);
void hotBobOmb_ExitCheck(omObjData *obj);
s16 hotBobOmb_AudienceSpriteCreate(void);
void hotBobOmb_SpriteCreate(void);
void hotBobOmb_StageInit(omObjData *obj);
void hotBobOmb_AudienceMain(omObjData *obj);
void hotBobOmb_ObjectCreateAll(void);
void hotBobOmb_WorkInit(void);
void hotBobOmb_PlayerMain(omObjData *obj);
s32 hotBobOmb_StickDirGet(s8 stickX, s8 stickY);
s32 hotBobOmb_TargetGet(s32 playerNo, s32 dir);
void hotBobOmb_PlayerPad(s32 playerNo);
void hotBobOmb_ComMain(s32 playerNo);
void hotBobOmb_ExplosionInit(void);
void hotBobOmb_ExplosionMain(void);
void hotBobOmb_ExplosionCreate(f32 x, f32 y, f32 z, f32 scale);
void hotBobOmb_BombModelsUpdate(omObjData *obj, s32 frame);
void hotBobOmb_BombMain(omObjData *obj);
void hotBobOmb_GameEnd(omObjData *obj);

// Starts the minigame and adds its objects.
void hotBobOmb_OvlEntry(void) {
    Hu3DAnimInit(4);
    HmfSprInit(80);
    omInitObjMan(32, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omAddObj(10, 0, 0, -1, hotBobOmb_ExitCheck);
    Hu3DBGColorSet(0, 0, 0);
    hotBobOmb_CameraInit();
    HmfLightMaxSet(1);
    HmfLightDirSet(0, 0.0f, 30.0f, 115.0f);
    HmfLightColorSet(0, 255, 255, 255);
    hotBobOmb_WorkInit();
    hotBobOmb_FuseInit();
    hotBobOmb_SpriteCreate();
    hotBobOmb_ObjectCreateAll();
    InitFadeIn(0, 16);
}

/* chooses how long the bomb of each round burns */
void hotBobOmb_FuseInit(void) {
    hotBobOmb_fuseTimes[0] = rand8() % 9 + 10;
    hotBobOmb_fuseTimes[1] = rand8() % 9 + 8;
    hotBobOmb_fuseTimes[2] = rand8() % 9 + 6;
    hotBobOmb_fuseTimes[AUDIENCE_HOP] = rand8() % 7 + 4;
    hotBobOmb_fuseTime = hotBobOmb_fuseTimes[hotBobOmb_round];
    hotBobOmb_audienceTimer = hotBobOmb_fuseTimes[AUDIENCE_HOP];
    hotBobOmb_waitTimer = 40;
    hotBobOmb_fuseTimer = 30;
    omAddObj(0, 0, 0, -1, hotBobOmb_StartWait);
}

/* the time until the explosion falls by one every second */
void hotBobOmb_FuseMain(omObjData *obj) {
    hotBobOmb_fuseTimer--;
    if (hotBobOmb_fuseTimer == 0) {
        hotBobOmb_fuseTimer = 30;
        if (hotBobOmb_fuseTime > 0) {
            hotBobOmb_fuseTime--;
        }
    }
}

// Starts the message after 40 frames, and the game after the message.
void hotBobOmb_StartWait(omObjData *obj) {
    if (hotBobOmb_waitTimer == 40) {
        hotBobOmb_startSound = HuAudFXPlay(0x4A3);
    }
    if (hotBobOmb_waitTimer != 0) {
        hotBobOmb_waitTimer--;
        if (hotBobOmb_waitTimer == 0) {
            HuAudFXFadeOut(hotBobOmb_startSound, 90);
            GMesCreate(GMES_MES_START_A);
        }
    }
    if ((s16)GMesStatGet() == GMES_STAT_DONE) {
        hotBobOmb_state = GAME_PLAY;
        obj->func = hotBobOmb_FuseMain;
    }
}

// Sets the start position and the lens of the camera.
void hotBobOmb_CameraInit(void) {
    s16 camNo;

    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = 20.0f;
    CRot.x = -52.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1050.0f;
    hotBobOmb_cameraPos.x = 0.0f;
    hotBobOmb_cameraPos.y = 50.0f;
    hotBobOmb_cameraPos.z = 50.0f;
    hotBobOmb_cameraAt.x = 0.0f;
    hotBobOmb_cameraAt.y = 0.0f;
    hotBobOmb_cameraAt.z = -120.0f;
    hotBobOmb_cameraUp.x = 0.0f;
    hotBobOmb_cameraUp.y = 1.0f;
    hotBobOmb_cameraUp.z = 0.0f;
    omCameraInit(1);
    camNo = omCameraViewAdd();
    ScissorSet(camNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camNo, 45.0f, 80.0f, 8000.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Sets the camera from cameraPos, cameraAt and cameraUp. Nothing calls it.
void hotBobOmb_CameraUpdate(void) {
    Hu3DCamSetPositionOrientation(0, &hotBobOmb_cameraPos, &hotBobOmb_cameraAt, &hotBobOmb_cameraUp);
    Hu3DCamUpdateMtx(0);
}

// Leaves the game early.
void hotBobOmb_ExitCheck(omObjData *obj) {
    if (hotBobOmb_isExitStarted) {
        if (WipeStatGet() == 0) {
            omOvlReturnEx(1);
        }
    } else if (omSysExitReq == 1) {
        HuAudFXFadeOutAll(60);
        HuAudSeqFadeOut(60);
        InitFadeOut(0, 20);
        hotBobOmb_isExitStarted = TRUE;
    }
}

// Starts the music.
void hotBobOmb_StageMain(omObjData *obj) {
    MgPlayStatUpdate();
    if (!hotBobOmb_isMusicStarted) {
        PlayMusic(27);
        hotBobOmb_isMusicStarted = TRUE;
    }
}

// Creates the audience at the bottom.
s16 hotBobOmb_AudienceSpriteCreate(void) {
    s16 group = SprCreate(1, 5);
    void *data = DataRead(0x1C0004);
    s16 anim = SprAnimRead(data);

    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPosSet(group, 0, 160, 200);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_BILERP);
    SprPrioSet(group, 0, 0x7000);
    return group;
}

// Creates the background, the audience and the stage.
void hotBobOmb_SpriteCreate(void) {
    void *data;

    hotBobOmb_backSprGrp = SprCreate(1, 5);
    data = DataRead(0x1C0003);
    hotBobOmb_backAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(hotBobOmb_backSprGrp, 0, hotBobOmb_backAnim, 0);
    SprPosSet(hotBobOmb_backSprGrp, 0, 160, 120);
    SprAttrReset(hotBobOmb_backSprGrp, 0, 0xFFFF);
    SprAttrSet(hotBobOmb_backSprGrp, 0, HUSPR_ATTR_BACK);
    SprPrioSet(hotBobOmb_backSprGrp, 0, 0x8000);
    hotBobOmb_audienceSprGrp = hotBobOmb_AudienceSpriteCreate();
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 4, 0, -1, hotBobOmb_StageInit);
    hotBobOmb_audienceY = 280.0f;
    omAddObj(1, 4, 0, -1, hotBobOmb_AudienceMain);
}

// Loads the stage.
void hotBobOmb_StageInit(omObjData *obj) {
    obj->model[0] = ModelRead(0x1C0001, 0x28D);
    obj->func = hotBobOmb_StageMain;
}

/* the audience comes up at the start and hops, faster at the end */
void hotBobOmb_AudienceMain(omObjData *obj) {
    f32 phase;
    s32 min;
    s32 max;

    switch (hotBobOmb_state) {
        case GAME_WAIT:
            hotBobOmb_audienceY = hotBobOmb_audienceY > 200.0f ? hotBobOmb_audienceY - 4.0f : 200.0f;
            min = 10;
            max = 16;
            break;
        case GAME_PLAY:
            hotBobOmb_audienceY = 200.0f;
            min = 8;
            max = 16;
            break;
        case GAME_END:
            hotBobOmb_audienceY = 200.0f;
            min = 4;
            max = 6;
            break;
    }
    if (--hotBobOmb_audienceTimer == 0) {
        if (hotBobOmb_bombState == BOMB_EXPLODE) {
            hotBobOmb_audienceTimer = 4;
        } else {
            hotBobOmb_audienceTimer = hotBobOmb_fuseTimes[AUDIENCE_HOP] = rand8() % (max - min + 1) + min;
        }
    }
    phase = hotBobOmb_fuseTimes[AUDIENCE_HOP];
    phase -= hotBobOmb_audienceTimer;
    phase /= hotBobOmb_fuseTimes[AUDIENCE_HOP];
    obj->trans.y = sindf(phase * 180.0f) * 8.0f + hotBobOmb_audienceY;
    SprPosSet(hotBobOmb_audienceSprGrp, 0, 160, obj->trans.y);
}

// Creates all objects.
void hotBobOmb_ObjectCreateAll(void) {
    s32 i;

    hotBobOmb_createNo = 0;
    MgPlayerNum = 0;
    for (i = 0; i < 4; i++) {
        MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 1, 20, -1, hotBobOmb_PlayerInit);
    }
    hotBobOmb_bombObj = omAddObj(2, 12, 10, -1, hotBobOmb_BombInit);
}

// Sets the start values of the game.
void hotBobOmb_WorkInit(void) {
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++) {
        hotBobOmb_ports[i] = gPlayers[i].port;
        hotBobOmb_holdTimers[i] = 0;
        hotBobOmb_isMotionNew[i] = TRUE;
        hotBobOmb_playerStates[i] = PLAYER_IDLE;
        hotBobOmb_isMotionNew[i] = TRUE;
        hotBobOmb_isTooEarly[i] = 0;
        hotBobOmb_isFree[i] = TRUE;
        hotBobOmb_lookDir = hotBobOmb_throwDirs[i][hotBobOmb_receiver];
        hotBobOmb_results[i] = 0;
        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
            hotBobOmb_isHuman[i] = TRUE;
        } else {
            hotBobOmb_isHuman[i] = FALSE;
        }
    }
    hotBobOmb_state = GAME_WAIT;
    hotBobOmb_throwDir = DIR_ACROSS;
    D_80106EE4_13CC14_HotBobOmb = 0;
    hotBobOmb_round = 0;
    hotBobOmb_receiver = 0;
    hotBobOmb_winner = -1;
    hotBobOmb_isSameSide = FALSE;
    hotBobOmb_isExitStarted = FALSE;
    hotBobOmb_isMotionNew[0] = TRUE;
    hotBobOmb_playerStates[0] = PLAYER_RECEIVE;
    if (_CheckFlag(FLAG_COASTER) != 0) {
        hotBobOmb_isCoaster = TRUE;
    } else {
        hotBobOmb_isCoaster = FALSE;
    }
}

// Loads the model and motions of a player.
void hotBobOmb_PlayerInit(omObjData *obj) {
    s8 chr = gPlayers[hotBobOmb_playerOrder[hotBobOmb_createNo]].character;
    s32 dir = CharFileNoTbl[chr].motionDir;

    obj->model[0] = ModelRead3(dir | CharFileNoTbl[chr].model[0], 0x2D9);
    obj->model[1] = ModelRead2(13, 0x2D9);
    obj->work[0] = 0;
    MotionRead(obj, MOTION_IDLE, dir);
    MotionRead(obj, MOTION_OUT, dir | 0x16);
    MotionRead(obj, MOTION_LOOK_LEFT, dir | 0x48);
    MotionRead(obj, MOTION_LOOK_RIGHT, dir | 0x47);
    if (!(rand8() & 1)) {
        MotionRead(obj, MOTION_WIN, hotBobOmb_winVoices[hotBobOmb_createNo] = dir | 0x4E);
    } else {
        MotionRead(obj, MOTION_WIN, hotBobOmb_winVoices[hotBobOmb_createNo] = dir | 0x4F);
    }
    MotionRead(obj, MOTION_LOSE, dir | 0x55);
    MotionRead(obj, MOTION_RECEIVE, dir | 0x61);
    MotionRead(obj, MOTION_RECEIVE + 1, dir | 0x62);
    MotionRead(obj, MOTION_RECEIVE + 2, dir | 0x63);
    MotionRead(obj, MOTION_HOLD, dir | 0x64);
    MotionRead(obj, MOTION_HOLD + 1, dir | 0x65);
    MotionRead(obj, MOTION_HOLD + 2, dir | 0x66);
    MotionRead(obj, MOTION_MISS, dir | 0x67);
    MotionRead(obj, MOTION_MISS + 1, dir | 0x68);
    MotionRead(obj, MOTION_MISS + 2, dir | 0x69);
    obj->scale.x = hotBobOmb_playerSetup[hotBobOmb_createNo].scale;
    obj->scale.y = hotBobOmb_playerSetup[hotBobOmb_createNo].scale;
    obj->scale.z = hotBobOmb_playerSetup[hotBobOmb_createNo].scale;
    obj->trans.x = hotBobOmb_playerSetup[hotBobOmb_createNo].pos.x;
    obj->trans.y = 0.0f;
    obj->trans.z = hotBobOmb_playerSetup[hotBobOmb_createNo].pos.z;
    obj->rot.y = hotBobOmb_playerSetup[hotBobOmb_createNo].rotY;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_IDLE]);
    obj->data = &hotBobOmb_playerSetup[hotBobOmb_createNo];
    hotBobOmb_createNo++;
    obj->func = hotBobOmb_PlayerMain;
}

// Runs the player each frame.
void hotBobOmb_PlayerMain(omObjData *obj) {
    s32 flyTime[ROUND_NUM] = { 16, 14, 12 };
    BombPlayer *player = obj->data;
    s32 playerNo = player->playerNo;
    f32 time;
    f32 timeMax;
    s32 i;

    hotBobOmb_lookDir = hotBobOmb_throwDirs[playerNo][hotBobOmb_receiver];
    if (hotBobOmb_state == GAME_PLAY) {
        hotBobOmb_PlayerPad(playerNo);
    }
    switch (hotBobOmb_playerStates[playerNo]) {
        case PLAYER_IDLE:
            if (hotBobOmb_isMotionNew[playerNo] && playerNo != hotBobOmb_receiver) {
                s32 motion;

                hotBobOmb_isMotionNew[playerNo] = FALSE;
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP);
                if (hotBobOmb_lookDir == DIR_RIGHT) {
                    motion = obj->motion[MOTION_LOOK_RIGHT];
                } else if (hotBobOmb_lookDir == DIR_LEFT) {
                    motion = obj->motion[MOTION_LOOK_LEFT];
                } else {
                    motion = obj->motion[MOTION_IDLE];
                }
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(motion), 0, hotBobOmb_flyTime + 8, 2);
            }
            break;
        case PLAYER_THREW:
            if (!hotBobOmb_isMotionNew[playerNo]) {
                hotBobOmb_isTooEarly[playerNo] = 0;
                hotBobOmb_isMotionNew[playerNo] = TRUE;
                hotBobOmb_playerStates[playerNo] = PLAYER_IDLE;
            }
            break;
        case PLAYER_RECEIVE:
            if (hotBobOmb_isMotionNew[playerNo]) {
                s32 motion;

                hotBobOmb_isMotionNew[playerNo] = FALSE;
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, 0);
                if (hotBobOmb_throwDir == DIR_LEFT) {
                    motion = obj->motion[MOTION_RECEIVE + 1];
                } else if (hotBobOmb_throwDir == DIR_RIGHT) {
                    motion = obj->motion[MOTION_RECEIVE + 2];
                } else {
                    motion = obj->motion[MOTION_RECEIVE];
                }
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(motion), 0, 8, 0);
                hotBobOmb_catchWindow = 2;
            }
            if (hotBobOmb_flyTimer == 0 && hotBobOmb_landTimer == 0) {
                if (hotBobOmb_bombState == BOMB_DROP_FIRST || hotBobOmb_bombState == BOMB_DROP_NEXT) {
                    for (i = 0; i < PLAYER_NUM; i++) {
                        if (hotBobOmb_playerStates[i] == PLAYER_IDLE) {
                            hotBobOmb_isFree[i] = TRUE;
                        }
                    }
                    hotBobOmb_isMotionNew[playerNo] = TRUE;
                    hotBobOmb_playerStates[playerNo] = PLAYER_CATCH;
                } else if (hotBobOmb_catchWindow == 0) {
                    if (hotBobOmb_throwDir == DIR_LEFT) {
                        Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_MISS + 1]);
                    } else if (hotBobOmb_throwDir == DIR_RIGHT) {
                        Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_MISS + 2]);
                    } else {
                        Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_MISS]);
                    }
                    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_REV, 0);
                    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, 0);
                    hotBobOmb_thrower = playerNo;
                    hotBobOmb_holdTimers[playerNo] = 45;
                    hotBobOmb_playerStates[playerNo] = PLAYER_MISS;
                    hotBobOmb_flyTimer = 4;
                    hotBobOmb_bombState = BOMB_FALL;
                    HuSndSePanSet(HuAudFXPlay(0x17B), hotBobOmb_soundPans[playerNo]);
                }
                if (hotBobOmb_catchWindow != 0) {
                    hotBobOmb_catchWindow--;
                }
            }
            break;
        case PLAYER_REACH:
            if (hotBobOmb_flyTimer < 8) {
                if (hotBobOmb_flyTimer > 0) {
                    hotBobOmb_playerStates[playerNo] = PLAYER_REACH_WAIT;
                } else if (hotBobOmb_landTimer != 0) {
                    hotBobOmb_isMotionNew[playerNo] = TRUE;
                    hotBobOmb_playerStates[playerNo] = PLAYER_CATCH;
                }
            } else {
                hotBobOmb_isMotionNew[playerNo] = FALSE;
                hotBobOmb_catchWindow = 0;
                hotBobOmb_playerStates[playerNo] = PLAYER_RECEIVE;
            }
            break;
        case PLAYER_CATCH:
            hotBobOmb_isFree[playerNo] = TRUE;
            hotBobOmb_thrower = playerNo;
            if (hotBobOmb_isMotionNew[playerNo]) {
                hotBobOmb_isMotionNew[playerNo] = FALSE;
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, 0);
                if (hotBobOmb_throwDir == DIR_LEFT) {
                    Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_HOLD + 1]);
                } else if (hotBobOmb_throwDir == DIR_RIGHT) {
                    Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_HOLD + 2]);
                } else {
                    Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_HOLD]);
                }
                HuSndSePanSet(HuAudFXPlay(0x17A), hotBobOmb_soundPans[playerNo]);
            }
            time = Hu3DMotionTimeGet(obj->model[0]);
            timeMax = Hu3DModelMotionMaxTimeGet(obj->model[0]);
            if (time == 6.0f) {
                for (i = 0; i < BOMB_MODEL_NUM; i++) {
                    Hu3DModelHookSet(hotBobOmb_bombModels[i], obj->model[0], "item_hook");
                    Hu3DModelAttrChange(hotBobOmb_bombModels[i], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
                }
            }
            if (time == 14.0f) {
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_STOP, HU3D_MOTATTR_STOP);
                if (hotBobOmb_bombState != BOMB_DROP_FIRST && hotBobOmb_bombState != BOMB_DROP_NEXT) {
                    hotBobOmb_holdTimers[playerNo] = 30;
                }
                hotBobOmb_bombState = BOMB_HELD;
                hotBobOmb_playerStates[playerNo] = PLAYER_HOLD;
            }
            break;
        case PLAYER_MISS:
            hotBobOmb_isFree[playerNo] = FALSE;
            hotBobOmb_isMotionNew[playerNo] = FALSE;
            time = Hu3DMotionTimeGet(obj->model[0]);
            timeMax = Hu3DModelMotionMaxTimeGet(obj->model[0]);
            if (time == 0.0f) {
                for (i = 0; i < BOMB_MODEL_NUM; i++) {
                    Hu3DModelAttrChange(hotBobOmb_bombModels[i], HU3D_ATTR_HOOK, 0);
                }
            }
            if (time == 48.0f) {
                for (i = 0; i < BOMB_MODEL_NUM; i++) {
                    Hu3DModelHookSet(hotBobOmb_bombModels[i], obj->model[0], "item_hook");
                    Hu3DModelAttrChange(hotBobOmb_bombModels[i], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
                }
            }
            if (time == timeMax) {
                for (i = 0; i < BOMB_MODEL_NUM; i++) {
                    Hu3DModelAttrChange(hotBobOmb_bombModels[i], HU3D_ATTR_HOOK, 0);
                }
                hotBobOmb_bombObj->trans.x = hotBobOmb_playerSetup[hotBobOmb_thrower].bombPos.x;
                hotBobOmb_bombObj->trans.y = hotBobOmb_playerSetup[hotBobOmb_thrower].bombPos.y;
                hotBobOmb_bombState = BOMB_HELD;
                hotBobOmb_isFree[playerNo] = TRUE;
                hotBobOmb_playerStates[playerNo] = PLAYER_HOLD;
            }
            break;
        case PLAYER_THROW:
            if (hotBobOmb_thrower + hotBobOmb_receiver == 3) {
                hotBobOmb_isSameSide = TRUE;
            } else {
                hotBobOmb_isSameSide = FALSE;
            }
            if (playerNo == hotBobOmb_thrower) {
                if (hotBobOmb_isMotionNew[playerNo]) {
                    hotBobOmb_isMotionNew[playerNo] = FALSE;
                    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_STOP, 0);
                    if (hotBobOmb_throwDir == DIR_LEFT) {
                        Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_HOLD + 2]);
                    } else if (hotBobOmb_throwDir == DIR_RIGHT) {
                        Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_HOLD + 1]);
                    } else {
                        Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_HOLD]);
                    }
                    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, 0);
                    Hu3DMotionNext(&HmfModelData[obj->model[0]], 2);
                    if (hotBobOmb_holdTimers[playerNo] == 0) {
                        Hu3DMotionNext(&HmfModelData[obj->model[0]], 14);
                    }
                    for (i = 0; i < BOMB_MODEL_NUM; i++) {
                        Hu3DModelHookSet(hotBobOmb_bombModels[i], obj->model[0], "item_hook");
                        Hu3DModelAttrChange(hotBobOmb_bombModels[i], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
                    }
                    for (i = 0; i < PLAYER_NUM; i++) {
                        if (hotBobOmb_playerStates[i] == PLAYER_IDLE) {
                            hotBobOmb_isMotionNew[i] = TRUE;
                        }
                    }
                    HuSndSePanSet(HuAudFXPlay(0x179), hotBobOmb_soundPans[playerNo]);
                }
                time = Hu3DMotionTimeGet(obj->model[0]);
                timeMax = Hu3DModelMotionMaxTimeGet(obj->model[0]);
                if (time == timeMax) {
                    for (i = 0; i < BOMB_MODEL_NUM; i++) {
                        Hu3DModelAttrChange(hotBobOmb_bombModels[i], HU3D_ATTR_HOOK, 0);
                    }
                    hotBobOmb_holdTimers[playerNo] = 15;
                    hotBobOmb_playerStates[playerNo] = PLAYER_THREW;
                    hotBobOmb_isMotionNew[hotBobOmb_receiver] = TRUE;
                    hotBobOmb_holdTimers[hotBobOmb_receiver] = 0;
                    hotBobOmb_playerStates[hotBobOmb_receiver] = PLAYER_RECEIVE;
                    hotBobOmb_bombState = BOMB_FLY;
                    hotBobOmb_flyTime = flyTime[hotBobOmb_round] - (flyTime[hotBobOmb_round] - hotBobOmb_fuseTime) * 0.2;
                    hotBobOmb_flyHeight = (f32)hotBobOmb_flyTime - hotBobOmb_flyTimer;
                    hotBobOmb_flyTimer = hotBobOmb_flyTime;
                    hotBobOmb_landTimer = 0;
                }
            }
            break;
        case PLAYER_REACH_WAIT:
            hotBobOmb_isFree[playerNo] = FALSE;
            if (hotBobOmb_flyTimer == 0) {
                hotBobOmb_isMotionNew[playerNo] = TRUE;
                hotBobOmb_isFree[playerNo] = TRUE;
                hotBobOmb_playerStates[playerNo] = PLAYER_CATCH;
            }
            break;
        case PLAYER_HOLD:
            hotBobOmb_thrower = playerNo;
            if (hotBobOmb_holdTimers[playerNo] == 0) {
                hotBobOmb_bombObj->trans.x = hotBobOmb_playerSetup[playerNo].bombPos.x;
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_STOP, 0);
            }
            break;
        case PLAYER_OUT:
            hotBobOmb_isFree[playerNo] = FALSE;
            if (hotBobOmb_isMotionNew[playerNo]) {
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_STOP, 0);
                for (i = 0; i < BOMB_MODEL_NUM; i++) {
                    Hu3DModelAttrChange(hotBobOmb_bombObj->model[i], HU3D_ATTR_HOOK, 0);
                }
                hotBobOmb_isMotionNew[playerNo] = FALSE;
                hotBobOmb_receiver = hotBobOmb_TargetGet(playerNo, 0);
                Hu3DMotionCopy(obj->model[0], obj->motion[MOTION_OUT]);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            break;
        case PLAYER_WINNER:
            break;
    }
    if (player->time > 1.0f) {
        player->time = 0.0f;
    } else {
        player->time += 1.0f / 30.0f;
    }
    if (hotBobOmb_holdTimers[playerNo] != 0) {
        hotBobOmb_holdTimers[playerNo]--;
    }
    if (hotBobOmb_comTimers[playerNo] != 0) {
        hotBobOmb_comTimers[playerNo]--;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
}

/* returns the direction of the stick, 0 to 8 (4: not moved) */
s32 hotBobOmb_StickDirGet(s8 stickX, s8 stickY) {
    s32 x = stickX;
    s32 y = stickY;
    s32 absX = abs(x);
    s32 absY = abs(y);

    if (absY < absX) {
        if (absX / 2 < absY) {
            if (y > 0) {
                y = 1;
            } else {
                y = -1;
            }
        } else {
            y = 0;
        }
        if (x > 8) {
            x = 1;
        } else {
            x = x < -8 ? -1 : 0;
        }
    } else {
        if (absY / 2 < absX) {
            if (x > 0) {
                x = 1;
            } else {
                x = -1;
            }
        } else {
            x = 0;
        }
        if (y > 8) {
            y = 1;
        } else {
            y = y < -8 ? -1 : 0;
        }
    }
    return (y + 1) * 3 + (x + 1);
}

/* returns the player that stands in a direction, or another one if that player is out */
s32 hotBobOmb_TargetGet(s32 playerNo, s32 dir) {
    s32 dirTarget[PLAYER_NUM][9] = {
        { 3, 3, 2, 3, 2, 1, 3, 1, 1 },
        { 3, 3, 2, 0, 3, 2, 0, 0, 2 },
        { 3, 3, 3, 3, 0, 1, 0, 1, 1 },
        { 2, 2, 2, 0, 1, 2, 0, 0, 1 }
    };
    s32 nextTarget[PLAYER_NUM][PLAYER_NUM] = {
        { 1, 2, 3, 0 },
        { 2, 3, 0, 1 },
        { 3, 0, 1, 2 },
        { 0, 1, 2, 3 }
    };
    s32 target;
    s32 i;

    if (dir < 0 || dir > 9) {
        dir = 4;
    }
    target = dirTarget[playerNo][dir];
    i = 0;
    while (hotBobOmb_playerStates[target] == PLAYER_OUT) {
        if (i >= 3) {
            target = playerNo;
            break;
        }
        target = nextTarget[playerNo][i++];
    }
    return target;
}

// Reads the controller of a player.
void hotBobOmb_PlayerPad(s32 playerNo) {
    hotBobOmb_lastButtons[playerNo] = 0;
    hotBobOmb_pressedButtons[playerNo] = 0;
    hotBobOmb_stickXs[hotBobOmb_ports[playerNo]] = 0;
    hotBobOmb_stickYs[hotBobOmb_ports[playerNo]] = 0;
    hotBobOmb_TargetGet(playerNo, hotBobOmb_StickDirGet(hotBobOmb_stickXs[playerNo], hotBobOmb_stickYs[playerNo]));
    if (hotBobOmb_isHuman[playerNo] == TRUE) {
        hotBobOmb_lastButtons[playerNo] = HuPadBtn[hotBobOmb_ports[playerNo]];
        hotBobOmb_pressedButtons[playerNo] = HuPadBtnDown[hotBobOmb_ports[playerNo]];
        hotBobOmb_stickXs[playerNo] = HuPadStkX[hotBobOmb_ports[playerNo]];
        hotBobOmb_stickYs[playerNo] = HuPadStkY[hotBobOmb_ports[playerNo]];
    } else {
        hotBobOmb_ComMain(playerNo);
    }
    if (hotBobOmb_pressedButtons[playerNo] & A_BUTTON) {
        if (hotBobOmb_playerStates[playerNo] == PLAYER_HOLD) {
            hotBobOmb_receiver = hotBobOmb_TargetGet(playerNo, hotBobOmb_StickDirGet(hotBobOmb_stickXs[playerNo], hotBobOmb_stickYs[playerNo]));
            hotBobOmb_holdTimers[playerNo] = 0;
            hotBobOmb_throwDir = hotBobOmb_throwDirs[playerNo][hotBobOmb_receiver];
            hotBobOmb_isMotionNew[playerNo] = TRUE;
            Hu3DMotionAttrChange(MgPlayerObjs[playerNo]->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, 0);
            hotBobOmb_playerStates[playerNo] = PLAYER_THROW;
        }
    }
    if (hotBobOmb_pressedButtons[playerNo] & B_BUTTON) {
        if (hotBobOmb_isTooEarly[playerNo] == 0 && hotBobOmb_playerStates[playerNo] == PLAYER_RECEIVE && hotBobOmb_isFree[playerNo]) {
            hotBobOmb_holdTimers[playerNo] = 15;
            hotBobOmb_isMotionNew[playerNo] = TRUE;
            if (hotBobOmb_flyTimer >= 7) {
                hotBobOmb_isTooEarly[playerNo]++;
            }
            hotBobOmb_playerStates[playerNo] = PLAYER_REACH;
        }
    }
}

// Steers a computer player.
void hotBobOmb_ComMain(s32 playerNo) {
    u8 difficulty = gPlayers[playerNo].cpu_difficulty;
    s32 level = difficulty;

    switch (difficulty) {
        case 0:
            level = 10;
            break;
        case 1:
            level = 20;
            break;
        case 2:
            level = 30;
            break;
        case 3:
            level = 40;
            break;
    }
    if (hotBobOmb_playerStates[playerNo] == PLAYER_RECEIVE) {
        if (hotBobOmb_flyTimer < (rand8() & 3) + 5 && rand8() % (level + 1) != 0) {
            hotBobOmb_holdTimers[playerNo] = 15;
            hotBobOmb_isMotionNew[playerNo] = TRUE;
            hotBobOmb_playerStates[playerNo] = PLAYER_REACH;
        }
        hotBobOmb_comTimers[playerNo] = rand8() % (hotBobOmb_fuseTime + 9) + 10;
    }
    if (hotBobOmb_playerStates[playerNo] == PLAYER_HOLD) {
        hotBobOmb_thrower = playerNo;
        if (hotBobOmb_fuseTime != 0 && hotBobOmb_comTimers[playerNo] == 0) {
            hotBobOmb_receiver = hotBobOmb_TargetGet(playerNo, rand8() & 7);
            hotBobOmb_throwDir = hotBobOmb_throwDirs[playerNo][hotBobOmb_receiver];
            hotBobOmb_holdTimers[playerNo] = 0;
            hotBobOmb_isMotionNew[playerNo] = TRUE;
            Hu3DMotionAttrChange(MgPlayerObjs[playerNo]->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, 0);
            hotBobOmb_playerStates[playerNo] = PLAYER_THROW;
        }
    }
}

// Loads the explosions. Nothing calls it, BombInit does the same.
void hotBobOmb_ExplosionInit(void) {
    HmfModel *model;
    s32 i;

    for (i = 0; i < EXPLOSION_NUM; i++) {
        hotBobOmb_explosionModels[i] = ModelRead(0x3B000E, 0x99);
        Hu3DModelAttrChange(hotBobOmb_explosionModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        model = &HmfModelData[hotBobOmb_explosionModels[i]];
        model->motionTime = 0.0f;
        model->motionSpeed = 0.0f;
        if (model->hmf->colorMotion != NULL) {
            model->hmf->colorMotion->time = 0.0f;
        }
    }
}

/* hides the explosions that have ended */
void hotBobOmb_ExplosionMain(void) {
    HmfModel *model;
    s32 i;

    for (i = 0; i < EXPLOSION_NUM; i++) {
        model = &HmfModelData[hotBobOmb_explosionModels[i]];
        if (model->motionTime >= Hu3DModelMotionMaxTimeGet(hotBobOmb_explosionModels[i])) {
            Hu3DModelAttrChange(hotBobOmb_explosionModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            model->motionTime = 0.0f;
            model->motionSpeed = 0.0f;
            if (model->hmf->colorMotion != NULL) {
                model->hmf->colorMotion->time = 0.0f;
            }
        }
    }
}

// Starts an explosion.
void hotBobOmb_ExplosionCreate(f32 x, f32 y, f32 z, f32 scale) {
    s32 no = 0;
    HmfModel *model = &HmfModelData[hotBobOmb_explosionModels[no]];

    if (y < 0.0) {
        y = 0.0f;
    }
    scale *= (z + 600.0) / 600.0;
    Hu3DModelAttrChange(hotBobOmb_explosionModels[no], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(hotBobOmb_explosionModels[no], x, y + 8.0 + 100.0, z + 100.0f);
    Hu3DModelScaleSet(hotBobOmb_explosionModels[no], scale, scale, scale);
    model->motionSpeed = 1.0f;
}

// Moves the models of the bomb and plays the motion of all but the last. frame is not used.
void hotBobOmb_BombModelsUpdate(omObjData *obj, s32 frame) {
    HmfModel *model;
    s32 i;

    if (obj->scale.x > 2.0f) {
        obj->scale.x = 2.0f;
        obj->scale.y = 2.0f;
        obj->scale.z = 2.0f;
    }
    for (i = 0; i < BOMB_MODEL_NUM - 1; i++) {
        model = &HmfModelData[obj->model[i]];
        if (++hotBobOmb_bombFrame >= Hu3DMotionData[model->motionNo].length * 2) {
            hotBobOmb_bombFrame = 0;
        }
        model->motionTime = hotBobOmb_bombFrame / 2;
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelRotSet(obj->model[i], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
    }
    Hu3DModelScaleSet(obj->model[BOMB_MODEL_NUM - 1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelRotSet(obj->model[BOMB_MODEL_NUM - 1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[BOMB_MODEL_NUM - 1], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Loads the bomb in five colors, and the explosions.
void hotBobOmb_BombInit(omObjData *obj) {
    HmfModel *model;
    s32 attr = 0x99;
    void *data;
    s16 modelNo;
    s32 i;

    hotBobOmb_bombModels[0] = obj->model[0] = ModelRead3(0x1C0000, 0x68D);
    hotBobOmb_bombModels[1] = obj->model[1] = ModelRead3(0x1C0000, 0x68D);
    hotBobOmb_bombModels[2] = obj->model[2] = ModelRead3(0x1C0000, 0x68D);
    hotBobOmb_bombModels[3] = obj->model[3] = ModelRead3(0x1C0000, 0x68D);
    hotBobOmb_bombModels[4] = obj->model[4] = ModelRead3(0x1C0000, 0x28D);
    BOMB_ANIM_SET(obj, 0, 0x1C0005)
    BOMB_ANIM_SET(obj, 1, 0x1C0006)
    BOMB_ANIM_SET(obj, 2, 0x1C0007)
    BOMB_ANIM_SET(obj, 3, 0x1C0008)
    BOMB_ANIM_SET(obj, 4, 0x1C0009)
    for (i = 0; i < EXPLOSION_NUM; i++) {
        hotBobOmb_explosionModels[i] = obj->model[BOMB_SHADOW + 1 + i] = ModelRead(0x3B000E, attr);
        Hu3DModelAttrChange(hotBobOmb_explosionModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(hotBobOmb_explosionModels[i], 0x70000000, 0x70000000);
        model = &HmfModelData[hotBobOmb_explosionModels[i]];
        model->motionTime = 0.0f;
        model->motionSpeed = 0.0f;
        if (model->hmf->colorMotion != NULL) {
            model->hmf->colorMotion->time = 0.0f;
        }
    }
    Hu3DModelAttrChange(hotBobOmb_bombModels[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(hotBobOmb_bombModels[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(hotBobOmb_bombModels[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(hotBobOmb_bombModels[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(hotBobOmb_bombModels[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->model[BOMB_SHADOW] = ModelRead2(13, 0x2D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 500.0f;
    obj->trans.z = 700.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    obj->rot.y = 0.0f;
    MotionRead(obj, BOMB_MOTION, 0x1C0002);
    for (i = 0; i < BOMB_MODEL_NUM; i++) {
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[i], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DMotionCopy(obj->model[i], obj->motion[BOMB_MOTION]);
        Hu3DMotionAttrChange(obj->model[i], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    }
    Hu3DModelPosSet(obj->model[BOMB_SHADOW], obj->trans.x, 1.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[BOMB_SHADOW], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[BOMB_SHADOW], obj->scale.x, obj->scale.y, obj->scale.z);
    hotBobOmb_bombState = BOMB_DROP_FIRST;
    hotBobOmb_flyTimer = BOMB_DROP_TIME;
    hotBobOmb_colorTimer = 0;
    hotBobOmb_flyTime = BOMB_DROP_TIME;
    hotBobOmb_flyTimer = BOMB_DROP_TIME;
    hotBobOmb_landTimer = 0;
    obj->func = hotBobOmb_BombMain;
}

// Runs the bomb: it is held, flies, falls, swells and explodes.
void hotBobOmb_BombMain(omObjData *obj) {
    Vec dropPos[PLAYER_NUM] = {
        { 340.0f, 500.0f, 700.0f },
        { -340.0f, 500.0f, 700.0f },
        { -340.0f, 500.0f, -700.0f },
        { 340.0f, 500.0f, -700.0f }
    };
    f32 rate = ((f32)hotBobOmb_flyTime - hotBobOmb_flyTimer - 1.0f) / (hotBobOmb_flyTime - 1.0f);
    f32 shadowScale;
    s32 i;

    hotBobOmb_isSquashed = FALSE;
    hotBobOmb_ExplosionMain();
    switch (hotBobOmb_bombState) {
        case BOMB_HELD:
            hotBobOmb_flyTimer = 0;
            if (hotBobOmb_fuseTime == 0) {
                hotBobOmb_bombState = BOMB_EXPLODE;
            }
            break;
        case BOMB_FLY:
            if (hotBobOmb_isSameSide) {
                obj->trans.x = LERP(hotBobOmb_playerSetup[hotBobOmb_thrower].pos.x, hotBobOmb_playerSetup[hotBobOmb_receiver].pos.x, rate);
            } else {
                obj->trans.x = LERP(hotBobOmb_playerSetup[hotBobOmb_thrower].bombPos.x, hotBobOmb_playerSetup[hotBobOmb_receiver].bombPos.x, rate);
            }
            obj->trans.z = LERP(hotBobOmb_playerSetup[hotBobOmb_thrower].bombPos.z, hotBobOmb_playerSetup[hotBobOmb_receiver].bombPos.z, rate);
            obj->rot.y = LERP(hotBobOmb_playerSetup[hotBobOmb_thrower].rotY, hotBobOmb_playerSetup[hotBobOmb_receiver].rotY, rate);
            obj->trans.y = sindf(rate * 180.0f) * hotBobOmb_flyHeight * hotBobOmb_flyHeight + hotBobOmb_playerSetup[hotBobOmb_thrower].bombPos.y;
            if (hotBobOmb_flyTimer == 0 && hotBobOmb_landTimer == 0) {
                hotBobOmb_landTimer = 4;
            }
            // Unused in the game: nothing uses i after this test
            if (obj->trans.x == hotBobOmb_playerSetup[hotBobOmb_receiver].bombPos.x) {
                i = 0;
            }
            break;
        case BOMB_FALL:
            if (hotBobOmb_flyTimer != 0) {
                if (hotBobOmb_isSameSide) {
                    obj->trans.x = hotBobOmb_playerSetup[hotBobOmb_receiver].pos.x;
                } else {
                    obj->trans.x = hotBobOmb_playerSetup[hotBobOmb_receiver].bombPos.x;
                }
                obj->trans.z = hotBobOmb_playerSetup[hotBobOmb_receiver].bombPos.z;
                obj->trans.y = LERP(hotBobOmb_playerSetup[hotBobOmb_receiver].bombPos.y, 0.0f, rate);
                hotBobOmb_bounceRate = 1.0f;
            } else {
                hotBobOmb_isSquashed = TRUE;
            }
            break;
        case BOMB_BOUNCE:
            obj->trans.y = sindf(hotBobOmb_bounceRate * 180.0f) * 100.0f;
            if (hotBobOmb_bounceRate > 0.0f) {
                hotBobOmb_bounceRate -= 0.1f;
            }
            break;
        case BOMB_LIFT_WAIT:
            if (hotBobOmb_flyTimer == 0) {
                hotBobOmb_flyTimer = 8;
                hotBobOmb_bombState = BOMB_LIFT;
            }
            break;
        case BOMB_LIFT:
            if (hotBobOmb_flyTimer != 0) {
                if (hotBobOmb_isSameSide) {
                    obj->trans.x = hotBobOmb_playerSetup[hotBobOmb_receiver].pos.x;
                } else {
                    obj->trans.x = hotBobOmb_playerSetup[hotBobOmb_receiver].bombPos.x;
                }
                obj->trans.z = hotBobOmb_playerSetup[hotBobOmb_receiver].bombPos.z;
                obj->trans.y = LERP(0.0f, hotBobOmb_playerSetup[hotBobOmb_receiver].bombPos.y, rate);
            }
            break;
        case BOMB_EXPLODE:
            hotBobOmb_flyTimer = 0;
            for (i = 0; i < PLAYER_NUM; i++) {
                hotBobOmb_isFree[i] = FALSE;
            }
            if (obj->scale.x < 2.5 && obj->scale.y < 2.5 && obj->scale.z < 2.5) {
                obj->scale.x += obj->scale.x * obj->scale.x / ((rand8() & 1) + 17);
                obj->scale.y += obj->scale.y * obj->scale.y / ((rand8() & 1) + 17);
                obj->scale.z += obj->scale.z * obj->scale.z / ((rand8() & 1) + 17);
            } else {
                HuAudFXPlay(0x17C);
                hotBobOmb_ExplosionCreate(obj->trans.x, obj->trans.y, obj->trans.z, obj->scale.x);
                for (i = 0; i < BOMB_MODEL_NUM; i++) {
                    Hu3DModelAttrChange(hotBobOmb_bombModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelAttrChange(obj->model[BOMB_SHADOW], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                obj->scale.x = 1.0f;
                obj->scale.y = 1.0f;
                obj->scale.z = 1.0f;
                for (i = 0; i < BOMB_MODEL_NUM; i++) {
                    Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
                    Hu3DModelRotSet(obj->model[i], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
                }
                hotBobOmb_waitTimer = 60;
                hotBobOmb_bombState = BOMB_GONE;
                hotBobOmb_isMotionNew[hotBobOmb_thrower] = TRUE;
                HuSndSePanSet(CharFXPlayPlayer(0xFC, hotBobOmb_thrower), hotBobOmb_soundPans[hotBobOmb_thrower]);
                HuAudFXPlay(0xA8);
                omVibrate(hotBobOmb_thrower, 20, 0, 20);
                hotBobOmb_playerStates[hotBobOmb_thrower] = PLAYER_OUT;
                hotBobOmb_results[hotBobOmb_thrower] = 3 - hotBobOmb_round;
            }
            break;
        case BOMB_GONE:
            hotBobOmb_waitTimer--;
            if (hotBobOmb_waitTimer == 0) {
                hotBobOmb_swellAngle = 0.0f;
                hotBobOmb_swellDir = -1.0f;
                hotBobOmb_lastScale = 0.0f;
                hotBobOmb_swellCount = 0;
                hotBobOmb_swellTimer = 0;
                hotBobOmb_swellState = -1;
                hotBobOmb_colorTimer = hotBobOmb_round;
                if (hotBobOmb_round < ROUND_NUM - 1) {
                    hotBobOmb_flyTime = BOMB_DROP_TIME;
                    hotBobOmb_flyTimer = BOMB_DROP_TIME;
                    hotBobOmb_round++;
                    hotBobOmb_thrower = hotBobOmb_receiver;
                    hotBobOmb_receiver = 4;
                    hotBobOmb_throwDir = DIR_ACROSS;
                    hotBobOmb_isMotionNew[hotBobOmb_thrower] = TRUE;
                    hotBobOmb_playerStates[hotBobOmb_thrower] = PLAYER_RECEIVE;
                    hotBobOmb_flyTime = BOMB_DROP_TIME;
                    hotBobOmb_flyTimer = BOMB_DROP_TIME;
                    hotBobOmb_fuseTime = hotBobOmb_fuseTimes[hotBobOmb_round];
                    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
                    for (i = 0; i < PLAYER_NUM; i++) {
                        if (hotBobOmb_playerStates[i] == PLAYER_IDLE) {
                            hotBobOmb_isMotionNew[i] = TRUE;
                            hotBobOmb_isFree[i] = TRUE;
                        }
                    }
                    hotBobOmb_bombState = BOMB_DROP_NEXT;
                } else {
                    hotBobOmb_winner = hotBobOmb_receiver;
                    hotBobOmb_playerStates[hotBobOmb_receiver] = PLAYER_WINNER;
                    hotBobOmb_bombState = BOMB_END;
                    hotBobOmb_state = GAME_END;
                }
            }
            break;
        case BOMB_DROP_NEXT:
            Hu3DModelAttrChange(hotBobOmb_bombModels[0], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(hotBobOmb_bombModels[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(hotBobOmb_bombModels[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(hotBobOmb_bombModels[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(hotBobOmb_bombModels[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[BOMB_SHADOW], HU3D_ATTR_DISPOFF, 0);
            /* fallthrough */
        case BOMB_DROP_FIRST:
            obj->trans.x = LERP(dropPos[hotBobOmb_thrower].x, hotBobOmb_playerSetup[hotBobOmb_thrower].bombPos.x, rate);
            obj->trans.z = LERP(dropPos[hotBobOmb_thrower].z, hotBobOmb_playerSetup[hotBobOmb_thrower].bombPos.z, rate);
            obj->trans.y = sindf(rate * 180.0f) * 500.0f + hotBobOmb_playerSetup[hotBobOmb_thrower].bombPos.y;
            obj->rot.y = hotBobOmb_playerSetup[hotBobOmb_thrower].rotY;
            break;
        case BOMB_END:
            hotBobOmb_endStep = 0;
            obj->func = hotBobOmb_GameEnd;
            break;
    }
    if (hotBobOmb_bombState < BOMB_EXPLODE) {
        f32 swell;
        s32 time;

        if (hotBobOmb_swellCount == 0) {
            s32 count = hotBobOmb_colorTimer++;
            s32 no = count / 3;
            s32 fuse;

            if (count == no * 3) {
                if (no != 0 && no < BOMB_MODEL_NUM) {
                    Hu3DModelAttrChange(hotBobOmb_bombModels[no], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(hotBobOmb_bombModels[no - 1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
            }
            fuse = hotBobOmb_fuseTimes[hotBobOmb_round] * 0.8;
            if (hotBobOmb_fuseTime < fuse) {
                hotBobOmb_swellHeight = (f32)(fuse - hotBobOmb_fuseTime) / fuse + 0.1f;
            } else {
                hotBobOmb_swellHeight = 0.1f;
            }
            hotBobOmb_swellCount++;
        }
        swell = sindf(hotBobOmb_swellAngle * 2.0f) * hotBobOmb_swellHeight / hotBobOmb_swellCount;
        if (swell > 1.0f) {
            swell = 1.0f;
        }
        if (swell < 0.0f) {
            swell = -swell;
        }
        if (hotBobOmb_bombState != BOMB_FLY) {
            obj->scale.x = obj->scale.y = obj->scale.z = swell + 1.0f;
        }
        hotBobOmb_swellTimer++;
        if (obj->scale.x > hotBobOmb_lastScale) {
            if (hotBobOmb_swellDir == -1.0f) {
                hotBobOmb_swellCount++;
                if (hotBobOmb_swellState == -1) {
                    if (hotBobOmb_swellTimer > 10) {
                        hotBobOmb_swellTimer = 0;
                        hotBobOmb_swellCount = 0;
                        hotBobOmb_swellState = 0;
                    }
                } else if (hotBobOmb_swellCount >= 5 - hotBobOmb_round) {
                    hotBobOmb_swellTimer = 0;
                    hotBobOmb_swellCount = 0;
                }
            }
            hotBobOmb_swellDir = 1.0f;
        } else {
            hotBobOmb_swellDir = -1.0f;
        }
        hotBobOmb_lastScale = obj->scale.x;
        time = 16 - hotBobOmb_swellCount * 2;
        time -= hotBobOmb_round;
        hotBobOmb_swellAngle += 0.6f / time;
        if (hotBobOmb_isSquashed) {
            obj->scale.x += sindf(hotBobOmb_bounceRate * 180.0f);
            obj->scale.z += sindf(hotBobOmb_bounceRate * 180.0f);
            obj->scale.y = 1.0f - sindf(hotBobOmb_bounceRate * 180.0f) + hotBobOmb_bounceRate;
            if (hotBobOmb_bounceRate > 0.0f) {
                hotBobOmb_bounceRate -= 0.1f;
            } else {
                hotBobOmb_isSquashed = FALSE;
                hotBobOmb_bounceRate = 1.0f;
                hotBobOmb_bombState = BOMB_BOUNCE;
            }
        }
        hotBobOmb_BombModelsUpdate(obj, hotBobOmb_unusedFrame);
        if (++hotBobOmb_unusedFrame >= 4) {
            hotBobOmb_unusedFrame = 0;
        }
    }
    if (hotBobOmb_flyTimer > 0) {
        hotBobOmb_flyTimer--;
    }
    if (hotBobOmb_landTimer > 0) {
        hotBobOmb_landTimer--;
    }
    if (obj->trans.y > 0.0 && obj->trans.y < 400.0f) {
        shadowScale = 1.0f - obj->trans.y * 0.0025f;
    } else {
        shadowScale = 0.0f;
    }
    Hu3DModelPosSet(obj->model[BOMB_SHADOW], obj->trans.x, 1.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[BOMB_SHADOW], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[BOMB_SHADOW], shadowScale * obj->scale.x, shadowScale * obj->scale.y, shadowScale * obj->scale.z);
    if (hotBobOmb_bombState == BOMB_EXPLODE) {
        for (i = 0; i < BOMB_MODEL_NUM; i++) {
            Hu3DModelScaleSet(obj->model[i], shadowScale * obj->scale.x, shadowScale * obj->scale.y, shadowScale * obj->scale.z);
        }
    }
}

// Shows the winner and ends the game.
void hotBobOmb_GameEnd(omObjData *obj) {
    switch (hotBobOmb_endStep) {
        case 0:
            HuAudSeqFadeOut(40);
            hotBobOmb_endTimer = 30;
            hotBobOmb_endStep++;
            break;
        case 1:
            if (--hotBobOmb_endTimer < 0) {
                GMesCreate(GMES_MES_FINISH_A);
                HuAudFXFadeOutAll(4);
                if (hotBobOmb_isCoaster == TRUE) {
                    hotBobOmb_endStep += 2;
                    hotBobOmb_endTimer = 60;
                } else {
                    hotBobOmb_endStep++;
                }
            }
            break;
        case 2:
            if (GMesStatGet() == GMES_STAT_DONE) {
                Hu3DMotionCopy(MgPlayerObjs[hotBobOmb_winner]->model[0], MgPlayerObjs[hotBobOmb_winner]->motion[MOTION_WIN]);
                Hu3DMotionCopy(MgPlayerObjs[(hotBobOmb_winner + 1) % PLAYER_NUM]->model[0],
                              MgPlayerObjs[(hotBobOmb_winner + 1) % PLAYER_NUM]->motion[MOTION_LOSE]);
                Hu3DMotionCopy(MgPlayerObjs[(hotBobOmb_winner + 2) % PLAYER_NUM]->model[0],
                              MgPlayerObjs[(hotBobOmb_winner + 2) % PLAYER_NUM]->motion[MOTION_LOSE]);
                Hu3DMotionCopy(MgPlayerObjs[(hotBobOmb_winner + 3) % PLAYER_NUM]->model[0],
                              MgPlayerObjs[(hotBobOmb_winner + 3) % PLAYER_NUM]->motion[MOTION_LOSE]);
                CharVoicePlay(hotBobOmb_winVoices[hotBobOmb_winner]);
                gPlayers[0].coins_mg_bonus = hotBobOmb_results[0];
                gPlayers[1].coins_mg_bonus = hotBobOmb_results[1];
                gPlayers[2].coins_mg_bonus = hotBobOmb_results[2];
                gPlayers[3].coins_mg_bonus = hotBobOmb_results[3];
                MgPlayerObjs[hotBobOmb_winner]->rot.y = 0.0f;
                PlayMusic(0x51);
                hotBobOmb_endTimer = 120;
                hotBobOmb_endStep += 2;
            }
            break;
        case 3:
            if (GMesStatGet() == GMES_STAT_DONE) {
                gPlayers[0].coins_mg_bonus = hotBobOmb_results[0];
                gPlayers[1].coins_mg_bonus = hotBobOmb_results[1];
                gPlayers[2].coins_mg_bonus = hotBobOmb_results[2];
                gPlayers[3].coins_mg_bonus = hotBobOmb_results[3];
                hotBobOmb_endStep++;
            }
            break;
        case 4:
            if (--hotBobOmb_endTimer == 84) {
                HuAudFXVolSetAll(127);
            }
            if (hotBobOmb_endTimer < 0) {
                InitFadeOut(0, 20);
                hotBobOmb_endStep++;
            }
            break;
        case 5:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            break;
    }
}
