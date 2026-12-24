#ifndef _GAME_MGPLAYER_DEFS_H
#define _GAME_MGPLAYER_DEFS_H

// Numbers of the shared minigame player: motion slots, states, flags, sounds and effects.
// They are used by 1060.c, 19BF0.c, B6E0.c and C8E0.c.

// Motion slots of a player (MgPlayerMotionSet). Missing numbers have no known meaning.
enum {
    MG_MOTION_IDLE = 0,
    MG_MOTION_WALK = 1,
    MG_MOTION_RUN = 2,
    MG_MOTION_RUN_TURN_L = 3, // running in a curve; which side is which is a guess
    MG_MOTION_RUN_TURN_R = 4,
    MG_MOTION_PUNCH = 5,
    MG_MOTION_JUMP = 6,
    MG_MOTION_AIR_ATTACK = 7,
    MG_MOTION_HIPDROP = 8, // ground pound
    MG_MOTION_HURT_FRONT = 9, // thrown back by something in front
    MG_MOTION_HURT_BACK = 10,
    MG_MOTION_SINK = 16,
    MG_MOTION_BRAKE = 17,
    MG_MOTION_HIPDROP_END = 18,
    MG_MOTION_RECOVER = 19,
    MG_MOTION_THROW = 20,
    MG_MOTION_LAND = 21,
    MG_MOTION_FACE = 22, // plays on top of the others
    MG_MOTION_HIT_FRONT = 30, // hit by a punch, or flattened
    MG_MOTION_HIT_BACK = 31,
    MG_MOTION_TURN = 32,
    MG_MOTION_GETUP_FRONT = 33,
    MG_MOTION_GETUP_BACK = 34,
    MG_MOTION_SWING_DOWN = 35,
    MG_MOTION_SWING_ROUND = 36,
    MG_MOTION_DIZZY = 37,
    MG_MOTION_FREE = 38 // from here on the motions belong to the minigame
};

// State of a player: the bit for the current motion (MgPlayerStateGet).
#define MG_STATE_END 0x1 // the motion is over
#define MG_STATE_IDLE 0x2
#define MG_STATE_MOVE 0x4 // walking and running
#define MG_STATE_8 0x8 // motions 25 and 27
#define MG_STATE_10 0x10 // motion 26, can still be steered a little
#define MG_STATE_JUMP 0x20
#define MG_STATE_PUNCH 0x40
#define MG_STATE_THROW 0x80
#define MG_STATE_AIR_ATTACK 0x100
#define MG_STATE_HIPDROP 0x200
#define MG_STATE_HURT_FRONT 0x400
#define MG_STATE_HURT_BACK 0x800
#define MG_STATE_STOP 0x1000 // motions 13 to 15
#define MG_STATE_BRAKE 0x2000
#define MG_STATE_TURN 0x4000
#define MG_STATE_RECOVER 0x8000 // getting up and the like
#define MG_STATE_LAND 0x10000
#define MG_STATE_SINK 0x20000
#define MG_STATE_SWING_DOWN 0x40000
#define MG_STATE_SWING_ROUND 0x80000
#define MG_STATE_DIZZY 0x100000
#define MG_STATE_FREE 0x200000 // a motion of the minigame

// MgPlayerData.stateFlags
#define MG_PLAYER_FLAT 0x1 // flattened, can't move
#define MG_PLAYER_SQUASHED 0x2 // pressed down by a jump on the head, slow
#define MG_PLAYER_FLAT_END 0x4 // getting back into shape, slow
#define MG_PLAYER_SQUASH_ANY (MG_PLAYER_FLAT | MG_PLAYER_SQUASHED | MG_PLAYER_FLAT_END)
#define MG_PLAYER_SLOW (MG_PLAYER_SQUASHED | MG_PLAYER_FLAT_END)
#define MG_PLAYER_STUMBLE 0x8 // in the small jump of MgPlayerStumble
#define MG_PLAYER_HOLD 0x10 // carries an item
#define MG_PLAYER_WEAPON 0x40 // the item can be swung
#define MG_PLAYER_POUNDED 0x80 // has bounced off the floor after a ground pound
#define MG_PLAYER_HOLD_MOTION 0x100 // the carrying motion plays on top
#define MG_PLAYER_STEADY 0x200 // is not moved or flattened by hits
#define MG_PLAYER_GHOST 0x400 // does not touch other players
#define MG_PLAYER_NO_STOMP 0x8000 // can't jump on other players

// MgItemWork.flags
#define MG_ITEM_HELD 0x10
#define MG_ITEM_CARRY 0x20 // can be carried; other items are collected
#define MG_ITEM_WEAPON 0x40

// MgObjWork.flags: how a floor or wall object collides
#define MG_OBJ_NO_WALL 0x2 // a flat floor without walls
#define MG_OBJ_AREA 0x4 // counts only above the model's area
#define MG_OBJ_BOX 0x8
#define MG_OBJ_BOX_WALL 0x10
#define MG_OBJ_CIRCLE_IN 0x20
#define MG_OBJ_CYLINDER 0x40
#define MG_OBJ_SHAPE_ANY (MG_OBJ_NO_WALL | MG_OBJ_BOX | MG_OBJ_BOX_WALL | MG_OBJ_CIRCLE_IN | MG_OBJ_CYLINDER)
#define MG_OBJ_MTX_FIX 0x80 // the matrices were made in advance
#define MG_OBJ_MODEL_MTX 0x100 // the model's own matrix counts too
#define MG_OBJ_NO_BOUNCE 0x200
#define MG_OBJ_TILT 0x400 // what stands on it tilts

// MgPlayerMotion.attr
#define MG_MOTION_ATTR_LOOP 0x1
#define MG_MOTION_ATTR_LOCK 0x2 // can't be interrupted
#define MG_MOTION_ATTR_FILE 0x4 // read from a data file, not from the character's model

// Sounds of a player (MgPlayerSePlay, MgPlayerSePlay2).
enum {
    MG_SE_WALK,
    MG_SE_RUN,
    MG_SE_BRAKE,
    MG_SE_JUMP,
    MG_SE_LAND,
    MG_SE_PUNCH,
    MG_SE_AIR_ATTACK,
    MG_SE_BUMP,
    MG_SE_HIT,
    MG_SE_STOMP,
    MG_SE_HIPDROP,
    MG_SE_HIPDROP_LAND,
    MG_SE_THROW,
    MG_SE_FALL
};

// Effect models of a player (MgPlayerEffectPlay). The number is the slot in obj->model.
enum {
    MG_EFFECT_DUST = 3,
    MG_EFFECT_BRAKE,
    MG_EFFECT_HURT,
    MG_EFFECT_HIT,
    MG_EFFECT_POUND,
    MG_EFFECT_LAND
};

// mgPlayStat
#define MG_PLAY_READY 0
#define MG_PLAY_GAME 1
#define MG_PLAY_END 2
#define MG_PLAY_LEAVE 3

#define MG_HEIGHT_NONE 65536.0f // no height: no floor to stand on, or nothing overhead

#endif
