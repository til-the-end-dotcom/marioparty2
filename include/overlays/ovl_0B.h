#ifndef _OVERLAYS_OVL_0B_H
#define _OVERLAYS_OVL_0B_H

#include "common.h"

/* modes of the game, each has a function in modeFuncs and in gameFuncs */
enum {
    MODE_START = 0, /* the camera moves to the start */
    MODE_SELECT = 1, /* the players choose their runners */
    MODE_RACE = 2,
    MODE_REPLAY = 3,
    MODE_RESULT = 4,
    MODE_EXIT = 5
};

typedef struct RaceCameraKey {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 fov;
    /* 0x1C */ s32 time;
} RaceCameraKey; // sizeof 0x20

typedef struct RaceCameraAnim {
    /* 0x00 */ s16 time;
    /* 0x02 */ s16 lastKey;
    /* 0x04 */ s16 key;
    /* 0x08 */ RaceCameraKey *keys;
} RaceCameraAnim;

/* 126030.c */
void dayAtTheRaces_SceneKill(void);
void dayAtTheRaces_GoombaStart(void);
void dayAtTheRaces_PodiumStart(void);
void dayAtTheRaces_GateStart(void);
void dayAtTheRaces_ConfettiStart(void);
void dayAtTheRaces_ConfettiHide(void);
void dayAtTheRaces_ScenePause(s32 stop);

/* 1277D0.c */
void dayAtTheRaces_RunnerKill(void);

/* 12BE50.c */
void dayAtTheRaces_RandSeedSet(s32 seed);
s32 dayAtTheRaces_RandSeedGet(void);
s32 dayAtTheRaces_Rand(s32 range);
u16 dayAtTheRaces_PadDirPressGet(s32 no);
void dayAtTheRaces_CameraPosGet(s32 no, Vec *pos);
void dayAtTheRaces_CameraSet(s32 no, Vec *pos, Vec *rot, f32 fov, f32 aspect);
void dayAtTheRaces_CameraAnimSet(s32 no, RaceCameraAnim *anim);
s32 dayAtTheRaces_CameraAnimEndCheck(s32 no);
u8 dayAtTheRaces_ModeGet(void);
void dayAtTheRaces_ModeSet(u8 mode);
u16 dayAtTheRaces_FrameGet(void);
void dayAtTheRaces_ResultSet(s16 no, s16 result);

#endif
