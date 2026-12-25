#ifndef GAME_INSTPLAYER_H
#define GAME_INSTPLAYER_H

#include "game/object.h"

/* one player on the minigame introduction screen (overlays 5F and 60). Each minigame uses the fields from time on
   as it needs them, velocity.x is the time in a jump */
typedef struct InstPlayer {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 scale;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec velocity;
    /* 0x2C */ f32 groundY;
    /* 0x30 */ u16 flags;
    /* 0x32 */ u16 idleF;
    /* 0x34 */ s16 model;
    /* 0x36 */ s16 motion[11];
    /* 0x4C */ s16 item[16];
    /* 0x6C */ s16 sprite;
    /* 0x6E */ char unk_6E[0x1E];
    /* 0x8C */ s16 time;
    /* 0x8E */ s16 bowlTime;
    /* 0x90 */ s16 idleTime;
    /* 0x92 */ s16 stick;
    /* 0x94 */ f32 speed;
    /* 0x98 */ f32 baseY;
    /* 0x9C */ f32 baseZ;
    /* 0xA0 */ char unk_A0[4];
    /* 0xA4 */ omObjFunc jumpFunc;
    /* 0xA8 */ omObjFunc attackFunc;
} InstPlayer; // size 0xAC

/* the functions that show one minigame in the introduction */
typedef struct InstGame {
    /* 0x00 */ void (*init)(void);
    /* 0x04 */ void (*place)(void);
    /* 0x08 */ omObjFunc control;
    /* 0x0C */ omObjFunc leave;
    /* 0x10 */ u16 flags[2];
} InstGame;

/* the guide while it leaves, and the messages of the coaster */
typedef struct InstWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 angle;
    /* 0x10 */ Vec rot;
    /* 0x1C */ s16 model;
    /* 0x1E */ s16 time;
    /* 0x20 */ s32 unk_20[2];
    /* 0x28 */ f32 rotSpeed;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s16 questMess[3];
} InstWork;

/* what a player can do in the demo (InstPlayer.flags) */
#define INST_PLAYER_WALK 0x1
#define INST_PLAYER_RUN 0x2
#define INST_PLAYER_JUMP 0x4
#define INST_PLAYER_POUND 0x8 // ground pound with Z in the air
#define INST_PLAYER_PUNCH 0x10
#define INST_PLAYER_KICK 0x20 // kick with B in the air
#define INST_PLAYER_NO_STICK_X 0x40
#define INST_PLAYER_NO_STICK_Y 0x80
#define INST_PLAYER_CARRY 0x100 // motions with something in the hands

#define INST_DEMO_LEAVE 11

extern InstPlayer *instPlayer[];
extern InstWork *instWork;
extern s16 instItemSetNo; // list of items of this item minigame, kept for the practice

#endif
