#ifndef _OVERLAYS_OVL_31_H
#define _OVERLAYS_OVL_31_H

#include "game/object.h"

#define SHY_PLAYER_MAX 4
#define SHY_CLOUD_MAX 3
#define SHY_SOUND_MAX 10
#define SHY_SPARK_MAX 16
#define SHY_BALL_MAX 4

/* ShyPlayer.answer */
enum {
    SHY_ANSWER_NONE = 0,
    SHY_ANSWER_A = 1,
    SHY_ANSWER_B = 2,
    SHY_ANSWER_OUT = 0x200 // the player is out of the game
};

/* states of a flag: held down or raised */
enum {
    SHY_FLAG_DOWN = 1,
    SHY_FLAG_UP = 2
};

/* what the captain or a player does next */
enum {
    SHY_ACT_NONE = 0,
    SHY_ACT_RAISE_A = 1,
    SHY_ACT_RAISE_B = 2,
    SHY_ACT_RAISE_BOTH = 3,
    SHY_ACT_SWAP_TO_B = 4,
    SHY_ACT_SWAP_TO_A = 5,
    SHY_ACT_LOWER = 6,
    SHY_ACT_HOLD = 7,
    SHY_ACT_WIN = 10,
    SHY_ACT_LOSE = 11,
    SHY_ACT_AIM = 12,
    SHY_ACT_SHOOT = 13,
    SHY_ACT_RELOAD = 14,
    SHY_ACT_AIM_END = 15
};

/* shyGuySays_GameState: phases of the game */
enum { SHY_GAME_LOAD, SHY_GAME_START, SHY_GAME_PLAY, SHY_GAME_OVER };

/* shyGuySays_CaptainState: what the captain does */
enum {
    CAPTAIN_WAIT,        // until the next round
    CAPTAIN_FEINT,       // both flags go up, one of them goes down again ...
    CAPTAIN_FEINT_END,   // ... and up again
    CAPTAIN_RAISE_BOTH,
    CAPTAIN_CHOOSE,      // one of the two raised flags goes down
    CAPTAIN_RAISE,
    CAPTAIN_ANSWER,      // the players have time to answer
    CAPTAIN_TIME_UP,
    CAPTAIN_LOWER,
    CAPTAIN_JUDGE,       // looks for the next player who is wrong
    CAPTAIN_TAKE_CANNON,
    CAPTAIN_SHOOT,       // Unused in the game: only CAPTAIN_TURN_BACK leads here
    CAPTAIN_FIRE,
    CAPTAIN_PUT_CANNON,  // Unused in the game: nothing sets this step
    CAPTAIN_TURN_BACK,   // Unused in the game: nothing sets this step
    CAPTAIN_AIMED,
    CAPTAIN_SHOT         // Unused in the game: only CAPTAIN_SHOOT leads here
};

/* ShyPose.cannon */
enum { CANNON_NONE, CANNON_TAKE, CANNON_TURN, CANNON_RAISE, CANNON_READY };

/* ShyPlayer.motion */
enum {
    SHY_MOTION_A = 0,
    SHY_MOTION_B = 1,
    SHY_MOTION_WIN = 2,
    SHY_MOTION_LOSE = 3,
    SHY_MOTION_IDLE = 4
};

typedef struct ShyMotion {
    /* 0x00 */ s16 motion;
    /* 0x02 */ s16 length;
} ShyMotion; // sizeof 0x04

typedef struct ShyPlayer {
    /* 0x00 */ s16 inGame;
    /* 0x04 */ s32 answer;
    /* 0x08 */ s16 port; // -1 for a computer player
    /* 0x0A */ s16 delay;
    /* 0x0C */ s16 mistakes; // how fast a computer player gets worse
    /* 0x0E */ s16 rank;
    /* 0x10 */ s32 flagA;
    /* 0x14 */ s32 flagB;
    /* 0x18 */ u32 time;
    /* 0x1C */ ShyMotion motion[5];
    /* 0x30 */ char unk30[0x60];
    /* 0x90 */ f32 baseX;
    /* 0x94 */ s16 angleX;
    /* 0x96 */ s16 angleY;
    /* 0x98 */ s16 waited;
    /* 0x9A */ s16 deciding;
    /* 0x9C */ s16 answered;
    /* 0x9E */ s16 angleFlag;
    /* 0xA0 */ s16 unkA0; // only written
    /* 0xA4 */ s32 outTime;
} ShyPlayer; // sizeof 0xA8

typedef struct ShyEndMotion {
    /* 0x00 */ s32 win;
    /* 0x04 */ s32 lose;
    /* 0x08 */ char unk08[8];
} ShyEndMotion; // sizeof 0x10

/* what the captain holds */
typedef struct ShyPose {
    /* 0x00 */ u32 flagB;
    /* 0x04 */ u32 flagA;
    /* 0x08 */ u32 unk08; // only written
    /* 0x0C */ u32 swapTime;
    /* 0x10 */ u32 cannon; // 0 while the flags are held
} ShyPose; // sizeof 0x14

typedef struct ShySpark {
    /* 0x00 */ s16 inUse;
    /* 0x02 */ s16 group;
    /* 0x04 */ Vec pos;
    /* 0x10 */ s16 time;
    /* 0x12 */ u16 flags;
} ShySpark; // sizeof 0x14

typedef struct ShySound {
    /* 0x00 */ s16 seNo; // -1 for a free entry
    /* 0x02 */ s16 delay;
    /* 0x04 */ s16 player; // -1 for no player
} ShySound; // sizeof 0x06

typedef struct ShyBall {
    /* 0x00 */ omObjData *target;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec rot;
    /* 0x1C */ Vec speed;
    /* 0x28 */ f32 power;
    /* 0x2C */ f32 radius;
    /* 0x30 */ s32 model;
    /* 0x34 */ s32 spin;
} ShyBall; // sizeof 0x38

typedef struct ShyCloud {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 angle;
    /* 0x04 */ f32 scale;
    /* 0x08 */ Vec pos;
} ShyCloud; // sizeof 0x14

/* a corner of the captain's flag that waves in the wind */
typedef struct ShyFlagPoint {
    /* 0x00 */ s32 index;
    /* 0x04 */ f32 scale;
} ShyFlagPoint; // sizeof 0x08

typedef struct ShyVertex {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ s16 index;
} ShyVertex; // sizeof 0x08

typedef struct ShyOffset {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} ShyOffset; // sizeof 0x08

extern u32 shyGuySays_RandomSeed; // seed
extern u16 shyGuySays_GameStep;
extern s16 shyGuySays_EndStep;
extern s16 shyGuySays_EndWait;
extern s16 shyGuySays_IsWinnerCamera;
extern s16 shyGuySays_WinnerCameraTime;
extern s16 shyGuySays_CoasterEndStep;
extern s16 shyGuySays_CoasterEndWait;
extern s32 shyGuySays_ExitStep;
extern char shyGuySays_HandNames[][2][32]; // names of the hands of each character
extern s32 shyGuySays_PlayerFiles[][4];
extern u16 shyGuySays_ShadowFiles[];
extern s16 shyGuySays_VoicePans[];
extern s32 shyGuySays_ComRoundCount;
extern s32 shyGuySays_ComRoundNo;
extern Vec shyGuySays_SparkOffsets[];
extern f32 shyGuySays_ShadowHeights[]; // by character
extern Vec shyGuySays_CloudPos[];
extern f32 shyGuySays_CloudScales[];
extern s32 shyGuySays_FlagWaveTime;
extern u32 shyGuySays_FlagWaveAngle;
extern s32 shyGuySays_ShotNum; // players that were shot in this round
extern u16 shyGuySays_ShownAnswer;
extern u16 shyGuySays_ShownAction;
extern u16 shyGuySays_TargetNo;
extern f32 shyGuySays_RoundWait; // frames between two rounds, less in every round
extern ShyFlagPoint shyGuySays_FlagTopPoints[];
extern ShyFlagPoint shyGuySays_FlagSidePoints[];
extern f32 shyGuySays_PlayerAngles[]; // angle from the captain to each player
extern f32 shyGuySays_CaptainAngle;
extern Gfx shyGuySays_PictureDl[];
extern f32 shyGuySays_PictureScales[];
extern ShyOffset shyGuySays_PictureOffsets[];

extern Vec shyGuySays_WinnerCameraEnd; // end of the camera movement
extern Vec shyGuySays_WinnerCameraStart; // start of the camera movement
extern omObjData *shyGuySays_GameObj;
extern s32 shyGuySays_CaptainTime;
extern s32 shyGuySays_AnswerTime;
extern s32 shyGuySays_GameState;
extern u16 shyGuySays_PlayersLeft; // players in the game
extern s16 shyGuySays_LastPlayersLeft;
extern s16 shyGuySays_RoundNo; // round
extern ShyEndMotion shyGuySays_EndMotions[];
extern ShyPlayer shyGuySays_Players[];
extern s16 shyGuySays_Characters[];
extern s16 shyGuySays_IsEndMotionOn;
extern s16 shyGuySays_IsCoaster;
extern s16 shyGuySays_Winner;
extern omObjData *shyGuySays_CaptainObj;
extern ShyPose shyGuySays_CaptainPose;
extern ShyMotion shyGuySays_CaptainMotions[];
extern s32 shyGuySays_CaptainState;
extern s16 shyGuySays_CaptainFlagMeshes[];
extern f32 shyGuySays_AnswerLimit; // frames a player has to answer, less in every round
extern s32 shyGuySays_IsAnswerOpen;
extern f32 *shyGuySays_InverseTable; // 1 / n for the camera
extern s16 shyGuySays_StageAnims[];
extern ShySpark shyGuySays_Sparks[];
extern ShySound shyGuySays_Sounds[];
extern ShyBall shyGuySays_Balls[];
extern ShyCloud shyGuySays_Clouds[];
extern s32 shyGuySays_TimeMarkSprite;

#endif
