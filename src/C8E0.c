/*
 * Setup functions for the minigame physics of 1060.c: loading player models, setting speeds, sizes and
 * reaches, and choosing the collision shape and flags of floors, walls and objects.
 */
#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/mgitem.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "libfuncs.h"
#include "game/hmfman.h"
#include "game/careffect.h"
#include "game/mgplayer_defs.h"

extern s32 mgPlayStatNext; // state that MgPlayStatUpdate copies to mgPlayStat
extern u8 MgPlayerModelType;
extern s16 MgStickRotateTimer[];
extern u8 MgStickRotatePrevDir[];
extern s8 MgStickRotateOut[];
extern s8 MgStickRotateIdleCnt[];
extern s16 MgStickRotateLastTime[];
extern u8 mgStickRotateStartDir[];

extern s32 MgPlayerCharDataIdTbl[];
extern s16 MgPlayerSeNo[];

void MgPlayerKnockback(MgPlayerData *, f32, f32);
void MgPlayerHitRadiusSet(omObjData *obj, f32 value);
void MgPlayerSwingRadiusSet(omObjData *obj, f32 value);

// Loads a character model and starts its first texture animation. The distance is not used.
void MgPlayerModelCreate(omObjData *obj, u16 index, u16 player, s32 dataNum, s32 attr, f32 distance) {
    s32 base = MgPlayerCharDataIdTbl[gPlayers[player].character];
    s16 motion;

    obj->model[index] = ModelRead3(dataNum, attr & ~0x11);
    motion = HuCharTexAnimLoad(obj->model[index], 0, gPlayers[player].character, base);
    HuCharTexAnimStart(obj->model[index], 0, gPlayers[player].character, motion);
}

// Loads a simpler model that replaces the first one from this distance on.
void MgPlayerSubModelCreate(omObjData *obj, u16 index, s32 dataNum, s32 attr, f32 distance) {
    s16 model = ModelRead3(dataNum, attr);

    obj->model[index] = model;
    Hu3DModelLodSet(obj->model[0], model, distance);
}

// Sets the direction the player faces.
void MgPlayerAngleSet(omObjData *obj, f32 value) {
    MgPlayerData *work = obj->data;

    work->angle = HuAngleWrap(value);
}

// Sets the player's speed.
void MgPlayerSpeedSet(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->speed = value;
}

// Sets the player's vertical speed. VEL_Y_GROUNDED: stands on the floor.
void MgPlayerFallSpeedSet(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->velY = value;
}

// Sets a value of the player that nothing reads.
void MgPlayerUnk44Set(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk44 = value;
}

// Sets how much this floor slows a player down.
void MgFloorSlowdownSet(omObjData *obj, f32 value) {
    MgObjWork *work = obj->data;

    work->slowdown = value;
}

// Sets this floor's grip.
void MgFloorGripSet(omObjData *obj, f32 value) {
    MgObjWork *work = obj->data;

    work->grip = value;
}

// Sets how strongly this object tilts what stands on it.
void MgFloorTiltScaleSet(omObjData *obj, f32 value) {
    MgObjWork *work = obj->data;

    work->tiltScale = value;
}

// Sets the player's collision radius.
void MgPlayerRadiusSet(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->radius = value;
}

// Sets the player's collision height.
void MgPlayerHeightSet(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->height = value;
}

// Sets how far in front of the player a punch reaches.
void MgPlayerPunchReachSet(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->punchReach = value;
}

// Sets the radius of the punch. Only Roll Out the Barrels reads it, MgPlayerPunchHitCheck always uses 30.
void MgPlayerHitReachSet(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->hitReach = value;
}

// Sets how far in front of the player an item that is swung reaches. Mario Party 3 has this name for the radius of an attack.
void MgPlayerHitRadiusSet(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->swingReach = value;
}

// Sets the radius of the hit of an item that is swung.
void MgPlayerSwingRadiusSet(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->swingRadius = value;
}

// Sets collision flags on a floor or wall object. With MG_OBJ_NO_WALL the object is a flat floor at the height floorY.
void MgObjFlagSet(omObjData *obj, u8 flags, f32 floorY) {
    MgObjWork *work = obj->data;

    work->flags |= flags;
    if (flags & MG_OBJ_NO_WALL) {
        work->topY = floorY;
    }
}

// Gives an object a box shape for collision (MgBoxCollide).
void MgObjBoxSet(omObjData *obj, f32 topY, f32 minX, f32 minZ, f32 maxX, f32 maxZ) {
    MgObjWork *work = obj->data;

    work->flags |= MG_OBJ_BOX;
    work->topY = topY;
    work->minX = minX;
    work->minZ = minZ;
    work->maxX = maxX;
    work->maxZ = maxZ;
}

// Gives an object box walls for collision (MgBoxWallCollide).
void MgObjBoxWallSet(omObjData *obj, f32 topY, f32 height, f32 minX, f32 minZ, f32 maxX, f32 maxZ) {
    MgObjWork *work = obj->data;

    work->flags |= MG_OBJ_BOX_WALL;
    work->topY = topY;
    work->height = height;
    work->minX = minX;
    work->minZ = minZ;
    work->maxX = maxX;
    work->maxZ = maxZ;
}

// Makes an object a round area that players stay inside (MgCircleInCollide).
void MgObjCircleInSet(omObjData *obj, f32 topY, f32 radius) {
    MgObjWork *work = obj->data;

    work->flags |= MG_OBJ_CIRCLE_IN;
    work->topY = topY;
    work->radius = radius;
}

// Gives an object a cylinder shape for collision (MgCylinderCollide).
void MgObjCylinderSet(omObjData *obj, f32 topY, f32 height, f32 radius) {
    MgObjWork *work = obj->data;

    work->flags |= MG_OBJ_CYLINDER;
    work->topY = topY;
    work->height = height;
    work->radius = radius;
}

// The object's matrices are built once by MgObjMtxUpdate and reused.
void MgObjMtxFixSet(omObjData *obj) {
    MgObjWork *work = obj->data;

    work->flags |= MG_OBJ_MTX_FIX;
}

// Also applies the model's own matrix to the object's collision.
void MgObjModelMtxColSet(omObjData *obj) {
    MgObjWork *work = obj->data;

    work->flags |= MG_OBJ_MODEL_MTX;
}

// Players hitting this object are not bounced back.
void MgObjNoBounceSet(omObjData *obj) {
    MgObjWork *work = obj->data;

    work->flags |= MG_OBJ_NO_BOUNCE;
}

// Players and items on this object tilt to match its slope.
void MgObjTiltStandSet(omObjData *obj) {
    MgObjWork *work = obj->data;

    work->flags |= MG_OBJ_TILT;
}

// Sets which object is the stage. It is tested first for floors and walls.
void MgStageObjSet(u16 objNo) {
    MgStageObjNo = objNo;
}

// Sets the player's collision flags for one object. Bit 0 turns collision off.
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value) {
    MgPlayerData *data = obj->data;

    data->hitFlags[index] = value;
}

// Shows or hides a model of the player.
void MgPlayerModelDispSet(omObjData *obj, u8 index, u8 show) {
    if (show == FALSE) {
        Hu3DModelAttrChange(obj->model[index], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrChange(obj->model[index], HU3D_ATTR_DISPOFF, 0);
    }
}

// FALSE if the object with this number has MG_OBJ_NO_BOUNCE, so that running into it does not bounce a player.
s32 MgWallBumpCheck(s8 no) {
    MgObjWork *work;
    s32 i;

    if (no < 0) {
        return FALSE;
    }
    for (i = 0; i < (u16)MgFloorObjNum; i++) {
        work = MgFloorObjs[i]->data;
        if (work->no == no) {
            if (work->flags & MG_OBJ_NO_BOUNCE) {
                return FALSE;
            }
            break;
        }
    }
    return TRUE;
}

// Makes the item's model from a sprite file.
void MgObjSpriteModelSet(omObjData *obj, s32 dataNum, s32 sprArg, s32 sprAttr) {
    MgItemWork *work = obj->data;

    work->sprModel = SprModelRead(dataNum, sprArg, sprAttr);
    obj->model[0] = HmfSprData[work->sprModel].model;
    HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
}

// Loads a model and replaces one of its textures with an animation.
void MgObjAnimModelSet(omObjData *obj, u8 index, s32 dataNum, s32 animFile, char *animName, s32 attr) {
    MgPlayerData *work = obj->data;
    HmfModel *model;
    u8 anim;

    obj->model[index] = ModelRead2(dataNum, attr);
    model = &HmfModelData[obj->model[index]];
    anim = HmfAnimRead(model->hmf, animFile, animName);
    work->spriteNos[index] = anim;
    Hu3DModelRemakeStatic(obj->model[index]);
    HmfAnimFlagSet(anim, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    HmfAnimFlagSet(anim, HMFANIM_ATTR_ONCE, HMFANIM_ATTR_ONCE);
    Hu3DModelScaleSet(obj->model[index], 2.0f, 2.0f, 2.0f);
}

// Adds a sprite model in one model slot.
void MgObjSpriteModelAdd(omObjData *obj, u8 index, s32 dataNum, s32 sprArg, s32 sprAttr) {
    MgPlayerData *work = obj->data;
    u8 spr = SprModelRead(dataNum, sprArg, sprAttr);

    obj->model[index] = HmfSprData[spr].model;
    work->spriteNos[index] = spr;
    HmfModelObjAttrSet(HmfSprData[spr].model, 0x70000000, 0x70000000);
    HmfSprAttrChange(spr, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
}

// Sets an object's position.
void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

// Sets an object's rotation.
void MgObjRotSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
}

// Sets an object's scale.
void MgObjScaleSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
}

// The next state is 0: before the start.
void MgPlayStatInitSet(void) {
    mgPlayStatNext = MG_PLAY_READY;
}

// The next state is 2: the game is over.
void MgPlayStatFinishSet(void) {
    mgPlayStatNext = MG_PLAY_END;
}

// The next state is 3: the overlay ends.
void MgPlayStatExitSet(void) {
    mgPlayStatNext = MG_PLAY_LEAVE;
}

// The next state is 1: the play starts.
void MgPlayStatGameSet(void) {
    mgPlayStatNext = MG_PLAY_GAME;
}

// Puts the next state into effect.
void MgPlayStatUpdate(void) {
    mgPlayStat = mgPlayStatNext;
}

// Returns the number of the floor object whose work pointer's low byte equals value, else the stage object's number. The comparison looks like a mistake in the game.
s32 MgPlayerIndexGet(s32 value) {
    s32 i;

    for (i = 0; i < (u16)MgFloorObjNum; i++) {
        if ((u8)(u32)MgFloorObjs[i]->data == value) {
            return i;
        }
    }
    return MgStageObjNo;
}

// Does nothing.
void MgDummy(void) {
    u8 sp10;

    memset(&sp10, 0, sizeof(sp10));
}

// Sets the default gravity, speeds and limits.
void MgPhysicsInit(void) {
    MgAccelDiv = 15.0f;
    MgFriction = 0.5f;
    MgJumpSpeed = 1.45f;
    MgGravity = 0.15f;
    MgAirStickDiv = 7.0f;
    MgTurnDiv = 30.0f;
    mgAirSpeedScaleDef = 0.5f;
    MgStickSpeedDiv = 3.3333333f;
    MgSpeedMax = 18.0f;
    MgSpeedRun = 13.5f;
    MgSpeedWalk = 9.0f;
    MgSpeedSlow = 4.5f;
    MgSpeedStop = 0;
    MgFallTimeMax = 1.6f;
    MgFallSpeedStart = 0.14500001f;
    MgKnockbackF = 1;
    MgPlayerModelType = 0;
}

// Chooses how MgPlayerCreate loads the model. 1 uses MgPlayerModelCreate.
void MgPlayerModelTypeSet(u8 type) {
    MgPlayerModelType = type;
}

// Chooses the shadow type used by new players.
void MgShadowTypeSet(u8 type) {
    MgShadowType = type;
}

// Plays a sound of the player, unless it was also the last one.
void MgPlayerSePlay2(MgPlayerData *work, s32 se) {
    u16 id = MgPlayerSeTbl[work->playerNo][se];

    if (work->soundState != se) {
        work->soundNo = HuAudFXPlayPlayerChecked(id, work->playerNo);
        work->soundState = se;
        MgPlayerSeNo[work->playerNo] = id;
    }
}

// Plays a sound of the player, also if it was the last one.
void MgPlayerSePlay(MgPlayerData *work, s32 se) {
    s8 player = work->playerNo;
    s16 id = MgPlayerSeTbl[player][se];

    work->soundNo = HuAudFXPlayPlayerChecked(id, player);
    work->soundState = se;
    MgPlayerSeNo[work->playerNo] = id;
}

// Stops the last sound of every player.
void MgSeStopAll(void) {
    s32 i;

    for (i = 0; i < MgPlayerNum; i++) {
        MgPlayerData *work = MgPlayerObjs[i]->data;

        HuAudFXStop(work->soundNo);
    }
}

// Allocates and sets up a player object.
void MgPlayerCreate(omObjData *obj, u32 dataDir, s32 fileNum, u16 playerNo, s32 modelAttr, s32 shadowAttr) {
    MgPlayerData *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    work = obj->data;
    work->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    if (MgPlayerModelType == 1) {
        MgPlayerModelCreate(obj, 0, playerNo, dataDir | fileNum, modelAttr, 750.0f);
    } else {
        obj->model[0] = ModelRead3(dataDir | fileNum, modelAttr);
    }
    obj->model[1] = ModelRead2((MgShadowType != 0) ? 0xD : 1, shadowAttr);
    MgModelVtxBufCopy(obj->model[1]);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < ARRAY_COUNT(work->cb.table); i++) {
        work->cb.table[i] = 0;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->motions[i].attr = 0;
        work->motions[i].loopStart = 0;
        work->motions[i].texAnimNo = -1;
        work->motions[i].dataNum = -1;
    }
    work->padNo = gPlayers[playerNo].port;
    obj->func = MgPlayerMain;
    work->motionLockF = 0;
    work->speedScale = 1.0f;
    work->ceilingY = MG_HEIGHT_NONE;
    work->loopCount = 0xFFFF;
    work->airSpeedScale = 0.5f;
    work->throwScale = 1.0f;
    work->cameraYaw = 0;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerHitReachSet(obj, 30.0f);
    MgPlayerHitRadiusSet(obj, 50.0f);
    MgPlayerSwingRadiusSet(obj, 40.0f);
    MgPlayerFallSpeedSet(obj, VEL_Y_GROUNDED);
    work->tiltX = work->tiltY = work->tiltZ = 0.0f;
    work->playerNo = (s8)playerNo;
    work->hitPlayerNo = -1;
    work->soundState = -1;
    work->duckScale = 1.0f;
    switch (dataDir >> 16) {
        case 6:
            work->squashScale = 0.7f;
            break;
        case 4:
            work->squashScale = 0.9f;
            break;
        case 5:
            work->squashScale = 0.8f;
            break;
        default:
            work->squashScale = 1.0f;
            break;
    }
    i = gPlayers[playerNo].character + 1;
    MgPlayerSeTbl[work->playerNo][MG_SE_WALK] = i + 0x33;
    MgPlayerSeTbl[work->playerNo][MG_SE_RUN] = i + 0x3A;
    MgPlayerSeTbl[work->playerNo][MG_SE_BRAKE] = i + 0x48;
    MgPlayerSeTbl[work->playerNo][MG_SE_JUMP] = i + 0x41;
    MgPlayerSeTbl[work->playerNo][MG_SE_LAND] = i + 0x4F;
    MgPlayerSeTbl[work->playerNo][MG_SE_PUNCH] = i + 0x56;
    MgPlayerSeTbl[work->playerNo][MG_SE_AIR_ATTACK] = i + 0x5D;
    MgPlayerSeTbl[work->playerNo][MG_SE_BUMP] = 0xA4;
    MgPlayerSeTbl[work->playerNo][MG_SE_HIT] = 0xA5;
    MgPlayerSeTbl[work->playerNo][MG_SE_STOMP] = 0xA6;
    MgPlayerSeTbl[work->playerNo][MG_SE_HIPDROP] = i + 0x64;
    MgPlayerSeTbl[work->playerNo][MG_SE_HIPDROP_LAND] = i + 0x6B;
    MgPlayerSeTbl[work->playerNo][MG_SE_THROW] = 0xAA;
    MgPlayerSeTbl[work->playerNo][MG_SE_FALL] = 0xAC;
}

// Loads the character's texture animation (the face) for one motion.
void MgPlayerTexAnimLoad(omObjData *obj, s32 model, s32 motion) {
    MgPlayerData *work = obj->data;
    s32 chr;
    s32 base;

    work->texAnimModelNo = model;
    work->texAnimMotionNo = motion;
    chr = gPlayers[work->playerNo].character;
    base = CharFileNoTbl[chr].motionDir;
    HuCharTexAnimLoad(model, motion, chr, base | HuCharFaceDataNo2Get(chr, motion, 0));
}

// Loads one of the character's face animations. The directory is always that of player 1's character.
void MgPlayerFaceSet(omObjData *obj, s32 player, s32 index) {
    MgPlayerData *work = obj->data;

    work->faceAnims[index] = HuSprAnimDataLoad(mgCharMotFileTbl[gPlayers[player].character][index] | CharFileNoTbl[gPlayers[0].character].motionDir);
}

// Averages the stick over the last 6 frames.
s32 MgStickSmooth(omObjData *obj, s16 x, s16 z) {
    MgPlayerData *work = obj->data;
    s32 sumX;
    s16 sumZ;
    u8 i;

    sumX = (x << 16) | (z & 0xFFFF);
    work->stickHistory[work->stickHistoryNo++] = sumX;
    if (work->stickHistoryNo >= 6) {
        work->stickHistoryNo = 0;
    }
    sumZ = 0;
    sumX = 0;
    for (i = 0; i < 6; i++) {
        sumX += work->stickHistory[i] >> 16;
        sumZ += work->stickHistory[i];
    }
    sumX <<= 16;
    x = (sumX >> 16) / 6;
    sumZ /= 6;
    return (x << 16) | (sumZ & 0xFFFF);
}

// Limits the stick to a radius of 60.
void MgStickClamp(s16 *stickX, s16 *stickY) {
    f32 x = *stickX;
    f32 y = *stickY;
    Vec dir;

    if (kmc_sqrtf(x * x + y * y) > 60.0f) {
        dir.x = x;
        dir.y = 0.0f;
        dir.z = y;
        HuVecNormalizeCheck(&dir);
        *stickX = dir.x * 60.0f;
        *stickY = dir.z * 60.0f;
    }
}

// Clears the stick history.
void MgStickSmoothReset(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        work->stickHistory[i] = 0;
    }
}

// Detects the stick being turned around. Returns the direction of the turn, 1 or -1, doubled at times, or 0 if the stick is not turning.
s16 MgStickRotateGet(s16 index, s16 limit, s8 x, s8 y) {
    s16 scale = 1;
    s16 dir;
    s16 diff;
    s8 sign;

    if (x == 0 && y == 0) {
        return 0;
    }
    dir = atan2df(y, x);
    if (dir < 0) {
        dir += 360;
    }
    dir /= 90;
    if (dir == MgStickRotatePrevDir[index]) {
        if (++MgStickRotateIdleCnt[index] > limit) {
            MgStickRotateIdleCnt[index] = limit;
            MgStickRotateOut[index] = 0;
            mgStickRotateStartDir[index] = dir;
            MgStickRotateTimer[index] = 0;
            return 0;
        }
        MgStickRotateTimer[index]++;
        return MgStickRotateOut[index];
    }
    MgStickRotateTimer[index]++;
    MgStickRotateIdleCnt[index] = 0;
    if (mgStickRotateStartDir[index] == dir) {
        scale = 2;
        MgStickRotateLastTime[index] = MgStickRotateTimer[index];
        MgStickRotateTimer[index] = 0;
    }
    diff = dir - MgStickRotatePrevDir[index];
    if ((diff < 0 ? -diff : diff) == 3) {
        diff = -diff;
    }
    sign = diff < 0 ? -1 : 1;
    if (sign != 0 && sign != MgStickRotateOut[index]) {
        MgStickRotateOut[index] = sign;
        MgStickRotatePrevDir[index] = dir;
        MgStickRotateIdleCnt[index] = 0;
        mgStickRotateStartDir[index] = dir;
        MgStickRotateTimer[index] = 0;
        return 0;
    }
    MgStickRotateTimer[index]++;
    if (((MgStickRotatePrevDir[index] + MgStickRotateOut[index]) & 3) == dir) {
        MgStickRotatePrevDir[index] = dir;
        return MgStickRotateOut[index] * scale;
    }
    MgStickRotateOut[index] = sign;
    MgStickRotatePrevDir[index] = dir;
    MgStickRotateIdleCnt[index] = 0;
    MgStickRotateTimer[index] = 0;
    return 0;
}

// Builds the object's matrix from its position and rotation, and the inverse of it.
void MgObjMtxUpdate(omObjData *obj) {
    s32 model = obj->model[0];
    MgObjWork *data = obj->data;

    if (obj->trans.x != 0.0f || obj->trans.y != 0.0f || obj->trans.z != 0.0f) {
        HuMtxTransF(data->u.mtx[0], obj->trans.x, obj->trans.y, obj->trans.z);
    } else {
        HuMtxIdentF(data->u.mtx[0]);
    }
    if (obj->rot.x != 0.0f || obj->rot.y != 0.0f || obj->rot.z != 0.0f) {
        Hu3DMtxRotApply(data->u.mtx[0], obj->rot.x, obj->rot.y, obj->rot.z);
    }
    if (data->flags & MG_OBJ_MODEL_MTX) {
        guMtxCatF(HmfModelData[model].mtx, data->u.mtx[0], data->u.mtx[0]);
    }
    HuMtxInverseAffineF(data->u.mtx[0], data->u.mtx[1]);
}

// Gets the object's matrix and inverse, and moves pos into the object's own space.
void MgObjMtxInvGet(f32 (*mtx)[4], f32 (*inv)[4], Vec *pos, omObjData *obj) {
    MgObjWork *data = obj->data;
    s32 model = obj->model[0];
    f32 rotX = obj->rot.x;
    f32 rotY = obj->rot.y;
    f32 rotZ = obj->rot.z;
    f32 transX = obj->trans.x;
    f32 transY = obj->trans.y;
    f32 transZ = obj->trans.z;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    if (data->flags & MG_OBJ_MTX_FIX) {
        Hu3DMtxCopy(mtx, data->u.mtx[0]);
        Hu3DMtxCopy(inv, data->u.mtx[1]);
    } else {
        if (transX != 0.0f || transY != 0.0f || transZ != 0.0f) {
            HuMtxTransF(mtx, transX, transY, transZ);
        } else {
            HuMtxIdentF(mtx);
        }
        if (rotX != 0.0f || rotY != 0.0f || rotZ != 0.0f) {
            Hu3DMtxRotApply(mtx, rotX, rotY, rotZ);
        }
        if (data->flags & MG_OBJ_MODEL_MTX) {
            guMtxCatF(HmfModelData[model].mtx, mtx, mtx);
        }
        HuMtxInverseAffineF(mtx, inv);
    }
    pos->x = x * inv[0][0] + y * inv[1][0] + z * inv[2][0] + inv[3][0];
    pos->y = x * inv[0][1] + y * inv[1][1] + z * inv[2][1] + inv[3][1];
    pos->z = x * inv[0][2] + y * inv[1][2] + z * inv[2][2] + inv[3][2];
}

// Rotates a vector by a matrix.
void MgMtxRotVec(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    vec->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

// Transforms a point by a matrix.
void MgMtxMultVec(f32 mtx[4][4], Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    v->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    v->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    v->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

// Computes only the Y of the transformed point.
void MgMtxMultVecY(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
}

// Throws what the player is holding.
void MgPlayerThrow(omObjData *obj, f32 unused) {
    MgPlayerData *work = obj->data;
    omObjData *held;
    MgItemWork *heldWork;

    if (work->stateFlags & MG_PLAYER_HOLD) {
        held = work->holdObj;
        heldWork = held->data;
        if (work->cb.f.release == NULL || work->cb.f.release(obj, held) != 1) {
            work->stateFlags &= ~(MG_PLAYER_HOLD | MG_PLAYER_WEAPON | MG_PLAYER_HOLD_MOTION);
            heldWork->flags &= ~MG_ITEM_HELD;
            Hu3DModelAttrChange(held->model[0], HU3D_ATTR_HOOK, 0);
            Hu3DMotionOverlayClear(obj->model[0]);
            if (held->model[1] != 0) {
                Hu3DModelAttrChange(held->model[1], HU3D_ATTR_DISPOFF, 0);
            }
            MgItemThrow(obj, held);
            work->holdObj = NULL;
            work->speedScale = 1.0f;
        }
    }
}

// Picks up an object that can be carried, if the player's hands are free.
s32 MgPlayerGrab(omObjData *obj, omObjData *other) {
    MgPlayerData *work = obj->data;
    MgItemWork *otherWork = other->data;

    if (!(otherWork->flags & MG_ITEM_CARRY)) {
        return FALSE;
    }
    if (otherWork->flags & MG_ITEM_HELD) {
        return FALSE;
    }
    if (work->stateFlags & MG_PLAYER_HOLD) {
        return FALSE;
    }
    work->stateFlags |= (MG_PLAYER_HOLD | MG_PLAYER_HOLD_MOTION);
    otherWork->flags |= MG_ITEM_HELD;
    if (otherWork->flags & MG_ITEM_WEAPON) {
        work->stateFlags |= MG_PLAYER_WEAPON;
    }
    work->holdObj = other;
    otherWork->holder = obj;
    Hu3DModelHookSet(other->model[0], obj->model[0], "item_hook");
    Hu3DModelAttrChange(other->model[0], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    work->speedScale = otherWork->holdSpeedScale;
    if (other->model[1] != 0) {
        Hu3DModelAttrChange(other->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    return TRUE;
}

// Ends the motion of carrying something, which plays on top of the others.
void MgPlayerGrabEnd(omObjData *obj) {
    MgPlayerData *data = obj->data;

    Hu3DMotionOverlayClear(obj->model[0]);
    data->stateFlags &= ~MG_PLAYER_HOLD_MOTION;
}

// Dot product of two flat directions.
f32 MgDirDot(f32 ax, f32 az, f32 bx, f32 bz) {
    Vec a;
    Vec b;

    a.x = ax;
    a.y = 0.0f;
    a.z = az;
    HuVecNormalizeCheck(&a);
    b.x = bx;
    b.y = 0.0f;
    b.z = bz;
    HuVecNormalizeCheck(&b);
    return HuVecDot3F(&b, &a);
}

// Tests whether a point is inside a rectangle.
s32 MgAreaCheck(HmfObjData *area, Vec *pos) {
    f32 minX = area->minX;
    f32 minZ = area->minZ;
    f32 maxX = area->maxX;
    f32 maxZ = area->maxZ;

    if (minX <= pos->x && minZ <= pos->z && pos->x <= maxX && pos->z <= maxZ) {
        return 1;
    }
    return 0;
}

// Tests whether a point is inside a rectangle that is wider by a margin.
s32 MgAreaCheckMargin(HmfObjData *area, Vec *pos, f32 margin) {
    f32 maxX, minX;
    f32 maxZ, minZ;
    f32 x = pos->x;
    f32 z = pos->z;

    minX = area->minX - margin;
    minZ = area->minZ - margin;
    maxX = area->maxX + margin;
    maxZ = area->maxZ + margin;

    if ((minX <= x) & (minZ <= z)) {
        if ((x <= maxX) & (z <= maxZ)) {
            return 1;
        }
    }
    return 0;
}

// Tests the player's box or round movement limit.
s32 MgPlayerAreaCheck(Vec *pos, MgObjWork *work) {
    f32 x;
    f32 z;

    if (!(work->flags & (MG_OBJ_BOX_WALL | MG_OBJ_CYLINDER))) {
        return TRUE;
    }
    x = pos->x;
    z = pos->z;
    if (work->flags & MG_OBJ_BOX_WALL) {
        if (work->minX <= x && x <= work->maxX && work->minZ <= z && z <= work->maxZ) {
            return TRUE;
        }
    } else if (kmc_sqrtf(x * x + z * z) <= work->radius) {
        return TRUE;
    }
    return FALSE;
}

// Makes a player stumble: a small jump, moving the way the stick points, or else away from the hit at (x, z).
void MgPlayerStumble(omObjData *obj, f32 x, f32 z) {
    MgPlayerData *work = obj->data;
    s16 stickX;
    s16 stickY;
    s32 stick;
    f32 dirX;

    if (work->actionFlags & MG_STATE_HIPDROP) {
        work->airSpeedScale = 0.7f;
    } else {
        work->airSpeedScale = 0.6f;
    }
    MgPlayerMotionSet(obj, MG_MOTION_JUMP);
    if (abs(HuPadStkX[work->padNo]) > 8 || abs(HuPadStkY[work->padNo]) > 8) {
        stickX = HuPadStkX[work->padNo];
        stickY = HuPadStkY[work->padNo];
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
        MgStickClamp(&stickX, &stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        stick = MgStickSmooth(obj, stickX, stickY);
        stickX = stick >> 16;
        stickY = stick;
        work->angle = atan2df(stickX, -stickY) + work->cameraYaw;
        work->speed = MgSpeedMax;
    } else {
        dirX = sindf(work->angle);
        if (MgDirDot(dirX, cosdf(work->angle), x, z) < 0.0f) {
            work->speed = MgSpeedMax;
        } else {
            work->speed = -MgSpeedMax;
        }
    }
    work->velY = -MgJumpSpeed * 0.9f;
    work->stateFlags |= MG_PLAYER_STUMBLE;
}

// Knocks a player forward or back from the hit side.
void MgPlayerKnockback(MgPlayerData *work, f32 x, f32 z) {
    if (MgDirDot(sindf(work->angle), cosdf(work->angle), x, z) >= 0.0f) {
        work->speed = MgSpeedRun;
    } else {
        work->speed = -MgSpeedRun;
    }
    work->stateFlags |= MG_PLAYER_STUMBLE;
    MgPlayerSePlay2(work, MG_SE_BUMP);
}

// Knocks two players away from each other.
void MgPlayerKnockbackPair(omObjData *a, omObjData *b) {
    void *bData = b->data;

    MgPlayerKnockback(a->data, a->trans.x - b->trans.x, a->trans.z - b->trans.z);
    MgPlayerKnockback(bData, b->trans.x - a->trans.x, b->trans.z - a->trans.z);
}
