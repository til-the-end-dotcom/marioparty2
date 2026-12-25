#ifndef _OVERLAYS_OVL_16_H
#define _OVERLAYS_OVL_16_H

#include "game/mgsetup.h"
#include "game/object.h"

/* mode of the game */
enum { GAME_INTRO, GAME_COUNT, GAME_PLAY, GAME_RESULT, GAME_LEAVE };

typedef MgSprite RelaySprite;

typedef struct RelayMotion {
    /* 0x00 */ f32 length;
    /* 0x04 */ s16 loopStart;
} RelayMotion;

typedef struct RelayMotionSetup {
    /* 0x00 */ s32 file;
    /* 0x04 */ s16 time;
} RelayMotionSetup;

void filetRelay_StageInit(void);
void filetRelay_StageKill(void);
s32 filetRelay_JumperHit(Vec *pos, f32 radius, Vec *hitPos);
void filetRelay_CheerStart(void);
s32 filetRelay_StageMove(Vec *pos, Vec *nextPos, Vec *speed, Vec *normal, f32 *move);
void filetRelay_PlayersCreate(void);
void filetRelay_PlayersKill(void);
void filetRelay_FishCreate(void);
void filetRelay_VecNormalize(Vec *vec);
void filetRelay_SystemInit(void);
void filetRelay_CameraCreate(void);
void filetRelay_LightInit(void);
void filetRelay_GameCreate(void);
void filetRelay_PadSet(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold);
void filetRelay_CameraRotGet(s32 no, Vec *rot);
void filetRelay_CameraCenterGet(s32 no, Vec *center);
void filetRelay_CameraSet(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect);
void filetRelay_CameraFix(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect);
u8 filetRelay_ModeGet(void);
void filetRelay_ModeSet(u8 mode);
void filetRelay_WinnerSideSet(s16 side);
s16 filetRelay_WinnerSideGet(void);
void filetRelay_WinnerAdd(s16 player);
void filetRelay_SpriteClear(void);

#endif
