#ifndef _GAME_MGOBJ_H
#define _GAME_MGOBJ_H

#include "game/mgitem.h"
#include "ultra64.h"
#include "game/object.h"
#include "game/mgplayer.h"
#include "game/hmfman.h"

/* work data of a minigame object (not a player) */
typedef struct MgObjWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 type;
    /* 0x04 */ u8 no;
    /* 0x05 */ char unk05[1];
    /* 0x06 */ u16 flags;
    /* 0x08 */ f32 slowdown;
    /* 0x0C */ f32 grip;
    /* 0x10 */ f32 tiltScale;
    /* 0x14 */ f32 topY;
    union {
        /* 0x18 */ f32 mtx[2][4][4]; // of an object that players stand on: its matrix and the inverse
        struct {
            /* 0x18 */ char unk18[4];
            /* 0x1C */ s16 motion;
        } coffin; // of a coffin in Coffin Congestion
    } u;
    /* 0x98 */ f32 height;
    /* 0x9C */ f32 radius;
    /* 0xA0 */ f32 minX;
    /* 0xA4 */ f32 minZ;
    /* 0xA8 */ f32 maxX;
    /* 0xAC */ f32 maxZ;
    /* 0xB0 */ void *work;
} MgObjWork; // sizeof 0xB4

typedef struct HmfHitCircle {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 radius;
} HmfHitCircle;

/* sphere that is tested against the triangles of a model, with its center in world coordinates */
typedef struct MgWallSphere {
    /* 0x00 */ HmfHitCircle local;
    /* 0x10 */ Vec world;
} MgWallSphere;

#define OBJ_WORK_ALLOC(obj, type)                             \
    do {                                                      \
        (obj)->data = HuMemAllocTag(sizeof(type), OM_OBJ_TAG); \
        memset((obj)->data, 0, sizeof(type));    \
    } while (0)

/* velocity of something that stands on a floor */
#define VEL_Y_GROUNDED 1000.0f
/* height that is returned when there is no floor */
#define FLOOR_NONE -65536.0f

/* camera position of a move; a table holds the start and the target */
typedef struct LogJamCamSave {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
} LogJamCamSave;

typedef struct MgPlayerSetting {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[4];
    /* 0x06 */ s16 unk06;
    /* 0x08 */ char unk08[2];
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ char unk0C[0x10];
} MgPlayerSetting; // sizeof 0x1C

extern u8 MgStageObjNo;
extern u8 MgFloorNoCur; // number of the floor object under the player that is being handled
extern f32 MgJumpSpeed;
extern f32 MgFloorPushX; // how far the floor carries the player or item in this step
extern f32 MgFloorPushZ; // how far the floor carries the player or item in this step
extern HmfHitList MgHitList;

// src/3D4E0.c
void MgModelVtxBufCopy(s16 model);
void Hu3DShadowConform(s16 modelId, Vec *normal);

// src/19BF0.c
u16 MgPlayerMotionGet(omObjData *obj);
s32 MgPlayerStateGet(omObjData *obj);
void MgModelMotionEndHide(u8 mdl);
void MgPlayerEffectRewind(omObjData *obj);
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);
void MgPlayerMotionTexSet(omObjData *obj);
void MgPlayerMotionUpdate(omObjData *obj);
void MgPlayerSquashUpdate(omObjData *obj);
void MgPlayerSquashStart(omObjData *obj, u8 bits);
s32 MgPlayerMotionCheck(omObjData *obj, u16 motion);
s32 MgPlayerMotionSet(omObjData *obj, u16 motion);
s32 MgPlayerMotionForce(omObjData *obj, u16 motion);
void MgPlayerMotionSwap(omObjData *obj, s32 a, s32 b);
void MgPlayerMotionRegister(omObjData *obj, u16 index, s32 dataNum, s16 attr, u16 loopStart);
void MgPlayerMotionRegisterData(omObjData *obj, u16 index, s32 dataNum, s32 attr, u16 loopStart);
void MgPlayerMotionRegisterChrData(omObjData *obj, u16 index, s32 dataNum, s32 attr, u16 loopStart, s32 faceNo);

// src/1060.c
void MgItemMain(omObjData *obj);
void MgItemThrow(omObjData *playerObj, omObjData *obj);
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal);
f32 MgFloorFallCheck(omObjData *obj, f32 x, f32 y, f32 z, f32 prevY);
f32 MgFloorStandCheck(omObjData *obj, f32 rotY, f32 x, f32 y, f32 z);
f32 MgFloorHeightSelect(omObjData *obj, f32 y);
s32 MgFaceCallInsideCheck(s32 model, s16 *face, s16 (*verts)[3], Vec *pos);
void MgPlayerPosSave(omObjData *obj);
void MgPlayerMain(omObjData *obj);
void MgPlayerPushAdd(f32 dx, f32 dz, f32 dist);
void MgPlayerHitDownUpdate(omObjData *obj);
void MgPlayerPunchHitCheck(omObjData *obj, f32 x, f32 y, f32 z);

// src/B6E0.c
void MgPlayerButtonA(omObjData *obj, MgPlayerData *work);
void MgPlayerButtonB(omObjData *obj, MgPlayerData *work);
void MgPlayerStickAction(omObjData *obj, MgPlayerData *work, MgObjWork *floor, s16 stickX, s16 stickY);
void MgPlayerHipDrop(omObjData *obj, MgPlayerData *work);
void MgPlayerStomped(omObjData *obj, MgPlayerData *work, MgObjWork *floor, f32 x, f32 y, f32 z);
void MgPlayerLand(omObjData *obj, MgPlayerData *work, MgObjWork *floor, f32 x, f32 y, f32 z);
void MgPlayerAirAttack(omObjData *obj, MgPlayerData *work);
void MgPlayerPunchHitCall(omObjData *obj, f32 x, f32 y, f32 z);
void MgPlayerActionUpdateCall(omObjData *obj, s32 flags, f32 x, f32 y, f32 z);
void MgPlayerSwingDownUpdate(omObjData *obj, f32 x, f32 y, f32 z);
void MgPlayerSwingRoundUpdate(omObjData *obj, f32 x, f32 y, f32 z);
s32 MgPlayerCanHitCheck(omObjData *obj, omObjData *other);
void MgPlayerHit(omObjData *obj, omObjData *other, f32 dx, f32 dz, u16 otherNo);
void MgPlayerFallStart(omObjData *obj, f32 y);
void MgPlayerShadowUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 floorY, Vec *normal);

// src/19A30.c
void omCameraInit(s32 count);
s32 omCameraViewAdd(); // one caller passes a different number of arguments
void omCameraInitMulti(s32 count);
s32 omCameraViewAddMulti(s32 count);

// src/C8E0.c
void MgPlayerSubModelCreate(omObjData *obj, u16 index, s32 dataNum, s32 attr, f32 distance);
void MgPlayerFallSpeedSet(omObjData *obj, f32 value);
void MgFloorSlowdownSet(omObjData *obj, f32 value);
void MgFloorGripSet(omObjData *obj, f32 value);
void MgFloorTiltScaleSet(omObjData *obj, f32 value);
void MgPlayerRadiusSet(omObjData *obj, f32 value);
void MgPlayerHeightSet(omObjData *obj, f32 value);
void MgPlayerPunchReachSet(omObjData *obj, f32 value);
void MgPlayerHitReachSet(omObjData *obj, f32 value);
void MgObjFlagSet(omObjData *obj, u8 flags, f32 floorY);
void MgObjBoxSet(omObjData *obj, f32 topY, f32 minX, f32 minZ, f32 maxX, f32 maxZ);
void MgObjBoxWallSet(omObjData *obj, f32 topY, f32 height, f32 minX, f32 minZ, f32 maxX, f32 maxZ);
void MgObjCircleInSet(omObjData *obj, f32 topY, f32 radius);
void MgObjCylinderSet(omObjData *obj, f32 topY, f32 height, f32 radius);
void MgObjNoBounceSet(omObjData *obj);
void MgObjTiltStandSet(omObjData *obj);
void MgStageObjSet(u16 objNo);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
s32 MgWallBumpCheck(s8 no);
void MgObjSpriteModelSet(omObjData *obj, s32 dataNum, s32 sprArg, s32 sprAttr);
void MgObjSpriteModelAdd(omObjData *obj, u8 index, s32 dataNum, s32 sprArg, s32 sprAttr);
void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z);
void MgObjRotSet(omObjData *obj, f32 x, f32 y, f32 z);
void MgObjScaleSet(omObjData *obj, f32 x, f32 y, f32 z);
void MgPlayStatInitSet(void);
void MgPlayStatFinishSet(void);
void MgPlayStatExitSet(void);
void MgPlayStatGameSet(void);
void MgPlayStatUpdate(void);
void MgPhysicsInit(void);
void MgPlayerModelTypeSet(u8 type);
void MgShadowTypeSet(u8 type);
void MgPlayerSePlay2(MgPlayerData *work, s32 se);
void MgPlayerSePlay(MgPlayerData *work, s32 se);
void MgSeStopAll(void);
void MgPlayerCreate(omObjData *obj, u32 dataDir, s32 fileNum, u16 playerNo, s32 modelAttr, s32 shadowAttr);
void MgPlayerTexAnimLoad(omObjData *obj, s32 model, s32 motion);
s32 MgStickSmooth(omObjData *obj, s16 x, s16 z);
void MgStickClamp(s16 *stickX, s16 *stickY);
void MgStickSmoothReset(omObjData *obj);
s16 MgStickRotateGet(s16 index, s16 limit, s8 x, s8 y);
void MgObjMtxUpdate(omObjData *obj);
void MgObjMtxInvGet(f32 (*mtx)[4], f32 (*inv)[4], Vec *pos, omObjData *obj);
void MgMtxRotVec(f32 mtx[4][4], Vec *vec);
void MgMtxMultVec(f32 mtx[4][4], Vec *v);
void MgMtxMultVecY(f32 mtx[4][4], Vec *vec);
void MgPlayerThrow(omObjData *obj, f32 unused);
s32 MgPlayerGrab(omObjData *obj, omObjData *other);
void MgPlayerGrabEnd(omObjData *obj);
f32 MgDirDot(f32 ax, f32 az, f32 bx, f32 bz);
s32 MgAreaCheck(HmfObjData *area, Vec *pos);
s32 MgAreaCheckMargin(HmfObjData *area, Vec *pos, f32 margin);
s32 MgPlayerAreaCheck(Vec *pos, MgObjWork *work);
void MgPlayerStumble(omObjData *obj, f32 x, f32 z);
void MgPlayerKnockbackPair(omObjData *a, omObjData *b);

extern u8 MgKnockbackF;
extern u8 MgShadowType;
extern f32 MgAccelDiv;
extern f32 MgFriction;
extern f32 MgGravity;
extern f32 MgAirStickDiv;
extern f32 MgTurnDiv;
extern f32 MgStickSpeedDiv;
extern f32 MgSpeedMax;
extern f32 MgSpeedRun;
extern f32 MgSpeedWalk;
extern f32 MgSpeedSlow;
extern f32 MgSpeedStop;
extern f32 MgFallTimeMax;
extern f32 mgAirSpeedScaleDef;
extern f32 MgFallSpeedStart;
extern s16 MgPlayerSeTbl[][14];
extern s32 mgCharMotFileTbl[][10];
extern s32 mgPlayStat; // state of a minigame: 0 before the start, 1 game, 2 end, 3 leaving
extern u16 mgBlinkHoldCnt;
extern MgPlayerSetting MgPlayerSettingTbl[];

#endif
