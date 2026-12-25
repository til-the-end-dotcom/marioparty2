#ifndef _OVERLAYS_OVL_0C_H
#define _OVERLAYS_OVL_0C_H

#include "game/hmfman.h"
#include "game/object.h"

#define ROPE_PLAYER_MAX 4
#define ROPE_SEGMENT_MAX 13
#define ROPE_TORCH_MAX 2
#define ROPE_LIGHT_MAX 32
#define ROPE_FLOOR_VTX_MAX 768
#define ROPE_BUFFER_MAX 3
#define ROPE_DIGIT_MAX 2

/* states of the game */
enum {
    ROPE_GAME_FADE_IN = 0,
    ROPE_GAME_ENTER = 1,
    ROPE_GAME_START = 2,
    ROPE_GAME_PLAY = 3,
    ROPE_GAME_FINISH = 9,
    ROPE_GAME_FINISH_COASTER = 10,
    ROPE_GAME_EXIT = 11
};

/* RopePlayer.state on the way to the rope */
enum {
    ROPE_ENTER_RUN = 0,
    ROPE_ENTER_BRAKE = 1,
    ROPE_ENTER_TURN = 2
};

/* result of hotRopeJump_RopeHitCheck */
enum {
    ROPE_HIT_NONE = 0,
    ROPE_HIT = 1,
    ROPE_HIT_SOON = 2 /* time to jump */
};

/* RopePlayer.flags */
#define ROPE_PLAYER_STAND 0x1
#define ROPE_PLAYER_JUMP 0x2
#define ROPE_PLAYER_LAND 0x4
#define ROPE_PLAYER_FALL 0x8
#define ROPE_PLAYER_WIN 0x10
#define ROPE_PLAYER_BOUNCED 0x20
#define ROPE_PLAYER_ENTER 0x100
#define ROPE_PLAYER_OUT 0x400

/* RopeEffect.flags */
#define ROPE_EFFECT_STOP 0x1 // the picture does not change
#define ROPE_EFFECT_KEEP 0x2 // stays at the last picture
#define ROPE_EFFECT_HIDE_END 0x4 // is hidden after the last picture
#define ROPE_EFFECT_FILTER 0x18 // number in hotRopeJump_effectFilters (shares a bit with ROPE_EFFECT_HIDE)
#define ROPE_EFFECT_HIDE 0x10
#define ROPE_EFFECT_ONCE 0x20 // is removed after the last picture

/* RopeEffect.dl of an effect that is not in use */
#define ROPE_EFFECT_FREE ((Gfx *)-1)

typedef struct RopePlayer {
    /* 0x00 */ s16 fallen;
    /* 0x02 */ u16 flags;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s16 speed; // on the way to the rope
    /* 0x0A */ s16 miss; // a computer player jumps no more
    /* 0x0C */ s16 jumpMax; // a computer player stops jumping after this many
    /* 0x0E */ char unk0E[6];
    /* 0x14 */ Vec target; // place on the rope
    /* 0x20 */ Vec fallPos; // where the rope hit, never read
    /* 0x2C */ char unk2C[0xC];
    /* 0x38 */ Vec move; // offset of the dust when it brakes
    /* 0x44 */ s16 state; // ROPE_ENTER_...
    /* 0x46 */ s16 smokeTime;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ char unk4C[0x18];
    /* 0x64 */ s16 bounceSound; // next entry of hotRopeJump_bounceSounds
    /* 0x66 */ s16 motion; // the jump
    /* 0x68 */ s16 animOn; // the baked jump plays, never set
    /* 0x6C */ HmfBakedMotion *anim; // the jump, computed ahead
} RopePlayer; // sizeof 0x70

typedef struct RopeEndMotion {
    /* 0x00 */ s32 winFile;
    /* 0x04 */ s32 loseFile;
    /* 0x08 */ char unk08[8];
} RopeEndMotion; // sizeof 0x10

typedef struct RopeEffect {
    /* 0x00 */ Gfx *dl;
    /* 0x04 */ HmfData *hmf;
    /* 0x08 */ s8 type;
    /* 0x0A */ s16 anim;
    /* 0x0C */ s16 pattern;
    /* 0x0E */ s16 tick;
    /* 0x10 */ u8 flags;
    /* 0x11 */ u8 a;
    /* 0x12 */ u8 r;
    /* 0x13 */ u8 g;
    /* 0x14 */ u8 b;
    /* 0x18 */ f32 time;
    /* 0x1C */ f32 speed;
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec scale;
} RopeEffect; // sizeof 0x38

/* RopePattern.type */
enum {
    ROPE_SPEED_FIXED = 0,
    ROPE_SPEED_RANDOM = 1,
    ROPE_SPEED_ADD = 2,
    ROPE_SPEED_MOSTLY_FIRST = 3 /* the first speed three times out of four */
};

typedef struct RopePattern {
    /* 0x00 */ s32 count; // turns, -1 until the end
    /* 0x04 */ s32 type; // how the speed is chosen (ROPE_SPEED_...)
    /* 0x08 */ f32 dark; // 1 the light is off
    /* 0x0C */ f32 speed[3];
} RopePattern; // sizeof 0x18

typedef struct RopeSegment {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec dir; // to the next flame
    /* 0x18 */ Vec move; // offset of the dust when it brakes
    /* 0x24 */ Vec trail; // follows the flame, bends its tip
    /* 0x30 */ f32 angle; // in the circle at the start
    /* 0x34 */ f32 swing; // angle of the rope
    /* 0x38 */ f32 radius; // of its light
    /* 0x3C */ s16 light; // number of its light on the floor
    /* 0x3E */ s16 model;
    /* 0x40 */ s16 frame;
    /* 0x42 */ s16 state; // FLAME_...
    /* 0x44 */ s16 time;
    /* 0x46 */ s16 wait;
    /* 0x48 */ char unk48[8];
    /* 0x50 */ Mtx mtx[3];
} RopeSegment; // sizeof 0x110

typedef struct RopeLight {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 z;
    /* 0x08 */ s32 radius;
    /* 0x0C */ f32 scale; // radius in x divided by radius in z
    /* 0x10 */ s32 radiusSquare;
    /* 0x14 */ s32 time; // frames until it is off
    /* 0x18 */ s32 timeMax;
    /* 0x1C */ f32 radiusStart;
} RopeLight; // sizeof 0x20

typedef struct RopePalette {
    /* 0x00 */ u16 color[12];
} RopePalette; // sizeof 0x18

typedef struct RopePaletteBuffer {
    /* 0x00 */ RopePalette palette;
    /* 0x18 */ u16 unused[4];
} RopePaletteBuffer; // sizeof 0x20

#endif
