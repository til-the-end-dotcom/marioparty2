#ifndef _OVERLAYS_OVL_1F_H
#define _OVERLAYS_OVL_1F_H

#include "game/object.h"
#include "game/sprite.h"

/* dungeonDash_Phase: phases of the game */
enum {
    DASH_GAME_INTRO,
    DASH_GAME_JOIN_SCREENS, // the wall between the two pictures goes away
    DASH_GAME_START,
    DASH_GAME_RUN,
    DASH_GAME_TIME_UP,
    DASH_GAME_GOAL,
    DASH_GAME_WINNER_RUNS,
    DASH_GAME_WINNER_TEXT,
    DASH_GAME_EXIT
};

/* states of a team */
enum {
    DASH_FIRST_STEP = 0,
    DASH_WAIT_FIRST = 1,
    DASH_WALK_FIRST = 3,
    DASH_WAIT_SECOND = 4,
    DASH_WALK_SECOND = 6,
    DASH_TRIP = 7,
    DASH_GET_UP = 8,
    DASH_CRUSHED = 9,
    DASH_FLAT = 10,
    DASH_BLOWN_AWAY = 11,
    DASH_LAND = 12,
    DASH_GOAL = 13,
    DASH_STOP = 14
};

/* two players that run with their legs tied together */
typedef struct DashTeam {
    /* 0x00 */ omObjData *obj[2];
    /* 0x08 */ s8 ready;
    /* 0x09 */ u8 player[2];
    /* 0x0B */ u8 character[2];
    /* 0x0E */ s16 footModel[2];
    /* 0x12 */ s16 shadowModel;
    /* 0x14 */ u16 state;
    /* 0x16 */ u16 floor;
    /* 0x18 */ s16 safeTime;
    /* 0x1A */ s16 time;
    /* 0x1C */ s16 slip; // how long only one of the two has stepped, or how far a flat team is back in shape
    /* 0x1E */ s16 delay;
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec speed;
    /* 0x38 */ char unk38[0x14];
} DashTeam; // sizeof 0x4C

/* camera setting at the goal */
typedef struct DashGoalCamera {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 unk04[2];
    /* 0x0C */ Vec center;
    /* 0x18 */ Vec rot;
} DashGoalCamera;

/* files of the motions for the end of the game */
typedef struct DashEndMotion {
    /* 0x00 */ s32 win;
    /* 0x04 */ s32 lose;
    /* 0x08 */ s32 unk08[2];
} DashEndMotion;

typedef struct DashSmoke {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 model;
    /* 0x04 */ s16 time;
    /* 0x06 */ s16 frame;
    /* 0x08 */ f32 scale;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec speed;
} DashSmoke; // sizeof 0x24

/* states of a blade */
enum { BLADE_TO_LEFT, BLADE_LEFT, BLADE_TO_RIGHT, BLADE_RIGHT, BLADE_OFF = 255 };

/* pendulum with a blade */
typedef struct DashBlade {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 wait;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 model;
    /* 0x08 */ s16 flashModel;
    /* 0x0A */ s16 shadowModel;
    /* 0x0C */ s16 time;
    /* 0x10 */ f32 angle;
    /* 0x14 */ Vec pos;
} DashBlade; // sizeof 0x20

/* states of a block */
enum { CRUSHER_RISE, CRUSHER_FALL, CRUSHER_DOWN, CRUSHER_UP };

/* DashTeam.floor: what the block does to the place of a team */
enum { FLOOR_FREE, FLOOR_UNDER_BLOCK, FLOOR_BLOCKED, FLOOR_CRUSHED };

/* block that falls from the ceiling */
typedef struct DashCrusher {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 hold;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 model;
    /* 0x08 */ s16 shadowModel;
    /* 0x0A */ s16 dustModel;
    /* 0x0C */ char unk0C[8];
    /* 0x14 */ f32 time;
    /* 0x18 */ Vec pos;
} DashCrusher; // sizeof 0x24

typedef struct DashTorch {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 angle;
    /* 0x04 */ f32 rotY;
    /* 0x08 */ f32 scale;
    /* 0x0C */ Vec pos;
} DashTorch; // sizeof 0x18

/* dungeonDash_Flash: the picture gets white after the goal and comes back */
enum { FLASH_NONE, FLASH_FULL, FLASH_BACK };

/* kinds of pictures that dungeonDash_PictureCreate makes a model of */
enum { PICTURE_BLADE, PICTURE_EXIT, PICTURE_TORCH, PICTURE_SMOKE, PICTURE_BLADE_SHADOW, PICTURE_BLADE_FLASH };

extern s32 dungeonDash_Phase;
extern s32 dungeonDash_HeadModels[];
extern s32 dungeonDash_CrusherNum;
extern s32 dungeonDash_SplitTimer;
extern s32 dungeonDash_IsCameraMoving;
extern s32 dungeonDash_IsTimerShown;
extern s32 dungeonDash_FinishTimer;
extern s32 dungeonDash_TimeLeft;
extern s32 dungeonDash_FadeTime;
extern s32 dungeonDash_IsResultShown;
extern DashGoalCamera dungeonDash_GoalCamera;
extern u8 dungeonDash_GoalTeams;
extern s32 dungeonDash_RunSteps;
extern s32 dungeonDash_RunState;
extern Vtx dungeonDash_SmokeVtx[10];
extern u32 dungeonDash_RandomSeed;
extern f32 dungeonDash_CrusherX[];
extern Vtx dungeonDash_BladeVtx[10];
extern Vtx dungeonDash_ExitVtx[10];
extern Vtx dungeonDash_TorchVtx[10];
extern Vtx dungeonDash_BladeFlashVtx[10];
extern Gfx dungeonDash_PictureDl[];
extern u32 dungeonDash_StageTimer1;
extern u32 dungeonDash_StageTimer2;
extern s16 dungeonDash_SplitWait1;
extern s16 dungeonDash_SplitWait2;
extern s16 dungeonDash_IsSplitHidden;
extern s16 dungeonDash_IsSplitShown;
extern f32 dungeonDash_FadeLevel[2][2];
extern s32 dungeonDash_FadeTimer;
extern s32 dungeonDash_StickOffsetX[2];
extern s32 dungeonDash_StepSound[2];
extern s32 dungeonDash_VoiceSound[2];
extern omObjData *dungeonDash_GameObj;
extern omObjData *dungeonDash_CameraObj;
extern s32 dungeonDash_FrameNo;
extern s32 dungeonDash_Unused058[4]; // only cleared
extern DashTeam dungeonDash_Teams[2];
extern s16 dungeonDash_IsOver;
extern s16 dungeonDash_TimeMax;
extern s32 dungeonDash_StickSprite; // shows which way to push the stick
extern s32 dungeonDash_SlipSprite;
extern s32 dungeonDash_PlayerSlot[4];
extern s32 dungeonDash_PhaseStep;
extern s32 dungeonDash_IsCoaster;
extern s32 dungeonDash_Unused128[2]; // only cleared
extern s32 dungeonDash_IsResultDone; // the minigame may end
extern s32 dungeonDash_ResultTimer;
extern s32 dungeonDash_WinnerWait;
extern DashSmoke *dungeonDash_Smoke;
extern s32 dungeonDash_SmokeAnim;
extern s8 dungeonDash_IsLoserSad;
extern DashEndMotion dungeonDash_EndMotions[4];
extern Vec dungeonDash_CameraStartPos[4];
extern Vec dungeonDash_CameraEndPos[4];
extern Vec dungeonDash_CameraStartRot[4];
extern Vec dungeonDash_CameraEndRot[4];
extern f32 dungeonDash_CameraStartZoom[4];
extern f32 dungeonDash_CameraEndZoom[4];
extern s16 dungeonDash_CameraTimeLeft[4];
extern s16 dungeonDash_CameraTime[4];
extern s16 dungeonDash_BladeFrame;
extern omObjData *dungeonDash_StageObjs[5];
extern DashTorch *dungeonDash_Torches;
extern s16 dungeonDash_BladeAnim;
extern s16 dungeonDash_BladeShadowAnim;
extern s16 dungeonDash_BladeFlashAnim;
extern s16 dungeonDash_IsCrusherReady;
extern s16 dungeonDash_IsBladeReady;
extern s16 dungeonDash_StageAnims[4];
extern s16 dungeonDash_StageSprites[4];
extern s16 dungeonDash_IsRunning; // 0 as soon as a team is outside
extern s16 dungeonDash_IsWaiting; // 1 until the way is shown at the start
extern s16 dungeonDash_IsSplitUsed;
extern f64 dungeonDash_TeamZ[2];
extern s16 dungeonDash_Flash;
extern s16 dungeonDash_ExitSoundState; // 1 while the gate at the exit comes down, 2 when it is closed
extern DashBlade *dungeonDash_Blades;
extern DashCrusher *dungeonDash_Crushers;

void dungeonDash_GameInit(omObjData *obj);
void dungeonDash_TeamInit(omObjData *obj);
void dungeonDash_ExitWait(omObjData *obj);
void dungeonDash_Player1Init(omObjData *obj);
void dungeonDash_Player2Init(omObjData *obj);
void dungeonDash_Player3Init(omObjData *obj);
void dungeonDash_Player4Init(omObjData *obj);
void dungeonDash_PlayerPlace(omObjData *obj, s32 player);
void dungeonDash_PlayerInit(omObjData *obj, s32 player);
void dungeonDash_GameMain(omObjData *obj);
s16 dungeonDash_VoicePlay(s32 seId, s16 player, s32 slot);
void dungeonDash_TeamMain(omObjData *obj);
u16 dungeonDash_FloorCheck(f32 z);
void dungeonDash_PlayerMain(omObjData *obj);
void dungeonDash_ComMain(omObjData *obj, s16 *stickX, s16 *stickY);
void dungeonDash_GameClose(void);
void dungeonDash_PlayerTeamSet(omObjData *obj, DashTeam *team);
DashTeam *dungeonDash_PlayerTeamGet(omObjData *obj);
void dungeonDash_MotionSet(omObjData *obj, s32 motion, f32 speed);
s32 dungeonDash_WinnerRunStep(s32 teamNo, s32 steps);
void dungeonDash_LoserHide(void);
s32 dungeonDash_BladeHitCheck(s32 teamNo);
void dungeonDash_SmokeInit(void);
void dungeonDash_SmokeMain(void);
void dungeonDash_SmokeAdd(Vec *pos, Vec *speed, f32 scale, s16 time);
void dungeonDash_CameraSet(s32 camera, f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ);
void dungeonDash_CameraMoveStart(s32 camera, f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, u16 time);
void dungeonDash_CameraEndToStart(s32 camera);
void dungeonDash_CameraNowToStart(s32 camera);
s32 dungeonDash_CameraMoveMain(omObjData *obj, s32 cameras);
void dungeonDash_StageInit(omObjData *obj);
void dungeonDash_StageMain(omObjData *obj);
void dungeonDash_StageUnused(void);
void dungeonDash_SplitLineSet(s16 x);
s32 dungeonDash_FlashCheck(void);
s32 dungeonDash_FlashEnd(void);
void dungeonDash_ExitSoundPlay(void);
u16 dungeonDash_Random(u16 range);
void dungeonDash_RandomSeedSet(u8 seed);
void dungeonDash_CrusherReset(DashCrusher *crusher);
void dungeonDash_SoundSidePlay(s16 seNo, f32 x);
s32 dungeonDash_AnimLoad(s32 file);
void dungeonDash_StageCreate(void);
void dungeonDash_FadeInit(omObjData *obj);
void dungeonDash_FadeMain(omObjData *obj);
void dungeonDash_DungeonInit(omObjData *obj);
void dungeonDash_DungeonMain(omObjData *obj);
s16 dungeonDash_TeamPosSet(u16 camera, f32 z);
void dungeonDash_CrusherCreate(u16 count);
void dungeonDash_CrusherMain(void);
void dungeonDash_CrusherViewSet(s32 camera, f32 z);
void dungeonDash_MotionRestart(s16 model);
void dungeonDash_MotionHideAtEnd(s16 model);
void dungeonDash_BladeCreate(void);
void dungeonDash_BladeMain(void);
void dungeonDash_BladeViewSet(s32 camera, f32 z);
s16 dungeonDash_PictureCreate(Vtx *vtx, HuSprRes *anim, s32 type);
void dungeonDash_PictureFrameSet(s16 modelId, HuSprRes *anim, s16 frame);
s32 dungeonDash_PictureCopy(s32 modelId, s32 baseModel);
s32 dungeonDash_PictureCopyFrameSet(s32 modelId, s32 baseModel, HuSprRes *anim, s32 frame);

#endif
