#ifndef _OVERLAYS_OVL_1D_H
#define _OVERLAYS_OVL_1D_H

#include "game/mgsetup.h"
#include "game/object.h"

/* mode of the game */
enum { GAME_INTRO, GAME_COUNT, GAME_PLAY, GAME_RESULT, GAME_LEAVE };

typedef struct HockeyRect {
    /* 0x00 */ f32 minX;
    /* 0x04 */ f32 maxX;
    /* 0x08 */ f32 minZ;
    /* 0x0C */ f32 maxZ;
} HockeyRect;

typedef struct HockeyEdge {
    /* 0x00 */ Vec start;
    /* 0x0C */ Vec end;
    /* 0x18 */ s32 paddle;
} HockeyEdge; // sizeof 0x1C

/* work of the paddles (0-3), the puck (4) and its two shadows (5, 6) */
typedef struct HockeyWork {
    /* 0x00 */ omObjData *target;
    /* 0x04 */ s32 goal;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 hit;
    /* 0x10 */ s16 timer;
    /* 0x12 */ s8 score[2];
    /* 0x14 */ Vec pos;
    /* 0x20 */ Vec prevPos;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ Vec dir;
    /* 0x3C */ f32 speed;
    /* 0x40 */ f32 rotSpeed;
} HockeyWork; // sizeof 0x44

void speedHockey_StageInit(void);
void speedHockey_StageKill(void);
void speedHockey_PaddleOwnerSet(s32 no, omObjData *obj);
void speedHockey_PuckGet(Vec *dir, Vec *pos, Vec *prevPos);
s32 speedHockey_PaddleHitCheck(omObjData *obj);
s32 speedHockey_LeaderGet(void);
void speedHockey_PlayersCreate(void);
void speedHockey_PlayersKill(void);
void speedHockey_VecNormalize(Vec *vec);
void speedHockey_SystemInit(void);
void speedHockey_CameraCreate(void);
void speedHockey_LightInit(void);
void speedHockey_GameCreate(void);
void speedHockey_PadSet(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold);
u8 speedHockey_ModeGet(void);
void speedHockey_ModeSet(u8 mode);
void speedHockey_WinnerSideSet(s16 side);
s16 speedHockey_WinnerSideGet(void);
void speedHockey_WinnerAdd(s16 player);

#endif
