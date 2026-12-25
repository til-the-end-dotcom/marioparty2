/*
 * Motions of a minigame player: which motion may interrupt which, the slots that hold the motions,
 * face animations, effect models and the squash after being flattened. It belongs to the physics code
 * of 1060.c.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/mgplayer_defs.h"

// Current motion number.
u16 MgPlayerMotionGet(omObjData *obj) {
    MgPlayerData *work = obj->data;

    return work->timer.motionNo & 0x3FFF;
}

// Groups the current motion into a state bit.
s32 MgPlayerStateGet(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 ret;
    u16 id;

    if (work->loopCount == 0xFFFF) {
        return MG_STATE_END;
    }
    id = MgPlayerMotionGet(obj);
    switch (id) {
        case MG_MOTION_IDLE:
        case 11:
        case 24:
            ret = MG_STATE_IDLE;
            break;
        case MG_MOTION_SINK:
            ret = MG_STATE_SINK;
            break;
        case MG_MOTION_WALK:
        case MG_MOTION_RUN:
        case MG_MOTION_RUN_TURN_L:
        case MG_MOTION_RUN_TURN_R:
            ret = MG_STATE_MOVE;
            break;
        case 25:
        case 27:
            ret = MG_STATE_8;
            break;
        case 26:
            ret = MG_STATE_10;
            break;
        case MG_MOTION_JUMP:
            ret = MG_STATE_JUMP;
            break;
        case MG_MOTION_THROW:
            ret = MG_STATE_THROW;
            break;
        case MG_MOTION_PUNCH:
            ret = MG_STATE_PUNCH;
            break;
        case MG_MOTION_AIR_ATTACK:
            ret = MG_STATE_AIR_ATTACK;
            break;
        case MG_MOTION_HIPDROP:
            ret = MG_STATE_HIPDROP;
            break;
        case MG_MOTION_LAND:
            ret = MG_STATE_LAND;
            break;
        case MG_MOTION_HIPDROP_END:
        case MG_MOTION_RECOVER:
        case 28:
        case MG_MOTION_HIT_FRONT:
        case MG_MOTION_HIT_BACK:
        case MG_MOTION_GETUP_FRONT:
        case MG_MOTION_GETUP_BACK:
            ret = MG_STATE_RECOVER;
            break;
        case MG_MOTION_HURT_FRONT:
        case 12:
        case 29:
            ret = MG_STATE_HURT_FRONT;
            break;
        case MG_MOTION_HURT_BACK:
        case 23:
            ret = MG_STATE_HURT_BACK;
            break;
        case 13:
        case 14:
        case 15:
            ret = MG_STATE_STOP;
            break;
        case MG_MOTION_BRAKE:
            ret = MG_STATE_BRAKE;
            break;
        case MG_MOTION_TURN:
            ret = MG_STATE_TURN;
            break;
        case MG_MOTION_SWING_DOWN:
            ret = MG_STATE_SWING_DOWN;
            break;
        case MG_MOTION_SWING_ROUND:
            ret = MG_STATE_SWING_ROUND;
            break;
        case MG_MOTION_DIZZY:
            ret = MG_STATE_DIZZY;
            break;
        default:
            ret = id >= MG_MOTION_FREE ? MG_STATE_FREE : 0;
            break;
    }
    work->actionFlags = ret;
    return ret;
}

// Hides a model once its motion has finished.
void MgModelMotionEndHide(u8 mdl) {
    f32 frame;

    if (mdl != 0) {
        frame = Hu3DMotionTimeGet(mdl);
        if (frame >= Hu3DModelMotionMaxTimeGet(mdl)) {
            Hu3DModelAttrChange(mdl, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Hides the effect models (slots 3 to 8) whose motion has finished.
void MgPlayerEffectRewind(omObjData *obj) {
    s32 i;

    for (i = 3; i < 9; i++) {
        if (i >= obj->mdlcnt) {
            break;
        }
        MgModelMotionEndHide((u8)obj->model[i]);
    }
}

// Shows one effect model at a position.
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY) {
    u8 mdl = obj->model[index];
    f32 frame;

    if (obj->mdlcnt <= index) {
        return;
    }
    if (mdl != 0) {
        frame = Hu3DMotionTimeGet(mdl);
        if (frame >= Hu3DModelMotionMaxTimeGet(mdl)) {
            if (HmfModelData[mdl].hmf->colorMotion != NULL) {
                HmfModelData[mdl].hmf->colorMotion->time = 0.0f;
            }
            Hu3DMotionTimeSet(mdl, 0.0f);
        }
        Hu3DModelAttrChange(mdl, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(mdl, x, y, z);
        Hu3DModelRotSet(mdl, rotX, rotY, 0.0f);
    }
}

// Sets the face animation for the current motion.
void MgPlayerMotionTexSet(omObjData *obj) {
    MgPlayerData *work = obj->data;
    MgMotionTimer *timer = &work->timer;
    s16 *motions = obj->motion;
    s16 motion;
    s16 attr = 0;

    if (timer->attr & MG_MOTION_ATTR_LOOP) {
        attr = 2;
    }
    if (work->motions[MG_MOTION_FACE].attr & MG_MOTION_ATTR_FILE) {
        motion = motions[MG_MOTION_FACE] & 0x3FFF;
        Hu3DMotionOverlaySet(obj->model[0], motion, attr);
    } else {
        motion = Hu3DModelMotionGet(obj->motion[MG_MOTION_FACE] & 0x3FFF);
        Hu3DMotionOverlaySet(obj->model[0], motion, attr);
    }
}

// Starts a requested motion on the model, or else counts the finished loops of the current one.
void MgPlayerMotionUpdate(omObjData *obj) {
    u16 model = obj->model[0];
    MgPlayerData *work = obj->data;
    MgMotionTimer *timer;
    f32 frame;
    s16 motion;
    s32 attr;
    u16 interp;
    s16 chr;
    MgPlayerMotion *entry;

    if (work->motionChangeF != 0) {
        chr = gPlayers[work->playerNo].character;
        attr = 0;
        if (work->loopNum != 0) {
            timer = &work->timer;
            if (timer->attr & MG_MOTION_ATTR_FILE) {
                motion = obj->motion[timer->motionNo] & 0x3FFF;
                work->frameMax = Hu3DMotionMaxTimeGet(motion);
                interp = work->frameMax / 5.0f;
            } else {
                motion = Hu3DModelMotionGet(obj->motion[timer->motionNo] & 0x3FFF);
                work->frameMax = Hu3DModelMotionMaxTimeGet(obj->motion[timer->motionNo] & 0x3FFF);
                interp = work->frameMax / 5.0f;
            }
            if (timer->attr & MG_MOTION_ATTR_LOOP) {
                attr = 2;
            }
            if (timer->texAnimNo >= 0) {
                HuCharTexAnimStart(work->texAnimModelNo, work->texAnimMotionNo, chr, timer->texAnimNo);
            }
            Hu3DMotionShiftSet(model, motion, 0, interp, attr);
            Hu3DMotionShiftStartSet(model, timer->loopStart);
            if (work->stateFlags & MG_PLAYER_HOLD_MOTION) {
                MgPlayerMotionTexSet(obj);
            }
        }
        work->motionChangeF = 0;
    } else {
        entry = &work->motions[(u16)MgPlayerMotionGet(obj)];
        if (entry->attr & MG_MOTION_ATTR_LOOP) {
            return;
        }
        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(model);
        }
        if (frame >= work->frameMax) {
            work->loopCount++;
            if (work->loopNum <= work->loopCount) {
                work->loopNum = 0;
                // 0xFFFF marks the motion as over.
                work->loopCount = 0xFFFF;
            }
        }
    }
}

// Squash and stretch after being flattened, squeezing under something overhead, and the blinking after a hit.
void MgPlayerSquashUpdate(omObjData *obj) {
    MgPlayerData *work = obj->data;
    u16 start;
    u16 end;
    u16 time;
    f32 width;
    f32 height;
    f32 t;
    s16 attr;

    if (work->stateFlags & MG_PLAYER_SQUASH_ANY) {
        work->squashTime += 2;
        if (work->stateFlags & MG_PLAYER_SQUASHED) {
            start = 60;
            end = 106;
            height = 0.6f;
            width = work->squashScale * 1.4f;
        } else {
            start = 120;
            end = 166;
            height = 0.1f;
            width = work->squashScale * 1.6f;
            if (work->squashTime >= 120 && (work->stateFlags & MG_PLAYER_FLAT)) {
                work->stateFlags = (work->stateFlags & ~MG_PLAYER_FLAT) | MG_PLAYER_FLAT_END;
            }
        }
        // Flat for a while, then four swings between tall and wide.
        if (work->squashTime < end) {
            if (work->squashTime <= start) {
                obj->scale.x = obj->scale.z = width;
                obj->scale.y = height;
            } else if (work->squashTime <= start + 10) {
                t = work->squashTime - start;
                obj->scale.y = t * 0.05f + 0.2;
                obj->scale.z = obj->scale.x = 1.8 - t * 0.08f;
            } else if (work->squashTime <= start + 20) {
                t = work->squashTime - (start + 10);
                obj->scale.y = 0.9 - t * 0.05f;
                obj->scale.z = obj->scale.x = t * 0.05f + 1.0;
            } else if (work->squashTime <= start + 30) {
                t = work->squashTime - (start + 20);
                obj->scale.y = t * 0.05f + 0.7;
                obj->scale.z = obj->scale.x = 1.4 - t * 0.04f;
            } else if (work->squashTime <= start + 38) {
                t = work->squashTime - (start + 30);
                obj->scale.y = 1.3 - t * 0.1f;
                obj->scale.z = obj->scale.x = t * 0.02f + 1.0;
            } else {
                t = work->squashTime - (start + 38);
                obj->scale.y = t * 0.1f + 0.3;
                obj->scale.z = obj->scale.x = 1.1 - t * 0.01f;
            }
        } else {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            work->stateFlags &= ~MG_PLAYER_SQUASH_ANY;
            work->squashTime = 0;
        }
    } else if (work->ceilingY != MG_HEIGHT_NONE) {
        // Something overhead presses the player down; below half the height the player is flattened.
        if (work->velY == VEL_Y_GROUNDED) {
            if (obj->scale.y <= 0.5f) {
                MgPlayerSquashStart(obj, 1);
            } else {
                obj->scale.y = work->duckScale;
                obj->scale.x = obj->scale.z = (1.0f - work->duckScale) * 2.0f + 1.0f;
            }
        }
    } else {
        work->duckScale = obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    }
    if (work->blinkTime != 0) {
        time = work->blinkTime;
        work->blinkTime--;
        if (work->blinkTime == 0) {
            if (mgBlinkHoldCnt != 0) {
                work->blinkTime = time;
            } else {
                work->blinkFrame = 1;
            }
        }
        attr = (work->blinkFrame & 1) ? 0 : 4;
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, attr);
        if (attr != 0) {
            Hu3DMotionNext(&HmfModelData[obj->model[0]], 2);
        }
        work->blinkFrame = (work->blinkFrame + 1) & 3;
    }
    MgPlayerEffectRewind(obj);
}

// Starts a squash effect.
void MgPlayerSquashStart(omObjData *obj, u8 bits) {
    MgPlayerData *work = obj->data;

    work->stateFlags |= bits;
    work->squashTime = 0;
}

// Fills in the request for the next motion.
void MgMotionTimerSet(MgMotionTimer *change, u16 attr, u16 motionNo, u16 loopStart, s16 texAnimNo) {
    change->attr = attr;
    change->motionNo = motionNo;
    change->time = 0;
    change->loopStart = loopStart;
    change->texAnimNo = texAnimNo;
}

// True if the player is in this motion.
s32 MgPlayerMotionCheck(omObjData *obj, u16 motion) {
    MgPlayerData *work = obj->data;

    return work->timer.motionNo == motion;
}

// True if the player that owns this work is in this motion.
s32 MgWorkMotionCheck(MgPlayerData *work, u16 motion) {
    return work->timer.motionNo == motion;
}

// Changes motion if the current one can be interrupted.
s32 MgPlayerMotionSet(omObjData *obj, u16 motion) {
    MgPlayerData *work = obj->data;
    MgPlayerMotion *entry;
    u16 attr;
    u16 loopStart;
    s16 texAnimNo;

    if (work->motionLockF != 0) {
        return 0;
    }
    entry = &work->motions[(u16)MgPlayerMotionGet(obj)];
    if (work->loopCount != 0xFFFF) {
        if (entry->attr & MG_MOTION_ATTR_LOCK) {
            return 0;
        }
        if (MgWorkMotionCheck(work, motion) != 0) {
            return 0;
        }
    }
    entry = &work->motions[motion];
    if ((u16)obj->motion[motion] == 0xFFFF) {
        return 0;
    }
    attr = entry->attr;
    loopStart = entry->loopStart;
    texAnimNo = entry->texAnimNo;
    work->loopCount = 0;
    work->loopNum = 1;
    MgMotionTimerSet(&work->timer, attr, motion, loopStart, texAnimNo);
    work->motionChangeF = 1;
    return 1;
}

// Changes motion even if the current one can't be interrupted.
s32 MgPlayerMotionForce(omObjData *obj, u16 motion) {
    MgPlayerData *work = obj->data;
    MgPlayerMotion *entry;
    u16 attr;
    u16 loopStart;
    s16 texAnimNo;

    if (work->motionLockF != 0 || (entry = &work->motions[motion], (u16)obj->motion[motion] == 0xFFFF)) {
        return 0;
    }
    attr = entry->attr;
    loopStart = entry->loopStart;
    texAnimNo = entry->texAnimNo;
    work->loopCount = 0;
    work->loopNum = 1;
    MgMotionTimerSet(&work->timer, attr, motion, loopStart, texAnimNo);
    work->motionChangeF = 1;
    return 1;
}

// Plays a motion, with the motion of another slot on top of it.
s32 MgPlayerMotionSwapPlay(omObjData *obj, u16 motion, u16 topMotion) {
    MgPlayerData *work = obj->data;

    if (MgPlayerMotionForce(obj, motion) == 1) {
        MgPlayerMotionSwap(obj, MG_MOTION_FACE, topMotion);
        work->stateFlags |= MG_PLAYER_HOLD_MOTION;
        return 1;
    }
    return 0;
}

// Copies one motion slot to another.
void MgPlayerMotionCopy(omObjData *obj, s32 src, s32 dst) {
    obj->motion[dst] = obj->motion[src];
}

// Sets a motion slot's flags and the frame it starts again from.
void MgPlayerMotionAttrSet(omObjData *obj, s32 slot, s16 attr, s16 loopStart) {
    MgPlayerData *work = obj->data;
    MgPlayerMotion *entry = &work->motions[slot];

    entry->attr = attr;
    entry->loopStart = loopStart;
}

// Swaps two motion slots.
void MgPlayerMotionSwap(omObjData *obj, s32 a, s32 b) {
    MgPlayerData *data = obj->data;
    MgPlayerMotion *entryA;
    MgPlayerMotion *entryB;
    s32 motion;
    s16 attr;
    s16 loopStart;
    s16 texAnimNo;

    motion = obj->motion[a];
    obj->motion[a] = obj->motion[b];
    obj->motion[b] = motion;
    entryA = &data->motions[a];
    entryB = &data->motions[b];
    loopStart = entryA->loopStart;
    attr = entryA->attr;
    texAnimNo = entryA->texAnimNo;
    entryA->loopStart = entryB->loopStart;
    entryA->attr = entryB->attr;
    entryA->texAnimNo = entryB->texAnimNo;
    entryB->loopStart = loopStart;
    entryB->attr = attr;
    entryB->texAnimNo = texAnimNo;
}

// Puts a motion file in a slot.
void MgPlayerMotionRegister(omObjData *obj, u16 index, s32 dataNum, s16 attr, u16 loopStart) {
    s16 motion = MotionModelRead(dataNum);
    MgPlayerData *data;
    MgPlayerMotion *entry;

    if (motion >= 0) {
        data = obj->data;
        obj->motion[index] = motion;
        entry = &data->motions[index];
        entry->attr = attr;
        entry->loopStart = loopStart;
    }
}

// Reads a motion from a data file and puts it in a slot.
void MgPlayerMotionRegisterData(omObjData *obj, u16 index, s32 dataNum, s32 attr, u16 loopStart) {
    MgPlayerData *data;
    MgPlayerMotion *entry;
    s16 motion;

    motion = Hu3DMotionCreate(DataRead(dataNum), 0x18);
    if (motion < 0) {
        return;
    }
    data = obj->data;
    obj->motion[index] = motion;
    entry = &data->motions[index];
    entry->attr = attr | MG_MOTION_ATTR_FILE;
    entry->loopStart = loopStart;
}

// Returns the texture animation for a data number: the one of a motion that uses it already, or a new one.
s16 MgPlayerMotionSeFind(omObjData *obj, s32 dataNum) {
    MgPlayerData *data = obj->data;
    s32 i;

    for (i = 0; i < obj->mtncnt; i++) {
        if (data->motions[i].dataNum == dataNum) {
            return data->motions[i].texAnimNo;
        }
    }
    return HuSprAnimDataLoad(dataNum);
}

// Registers a motion together with one of the character's face animations.
void MgPlayerMotionRegisterChr(omObjData *obj, u16 index, s32 dataNum, s16 attr, u16 loopStart, s32 faceNo) {
    s16 motion = MotionModelRead(dataNum);
    MgPlayerData *data;
    MgPlayerMotion *entry;
    s32 chr;
    s32 file;

    if (motion >= 0) {
        data = obj->data;
        obj->motion[index] = motion;
        entry = &data->motions[index];
        entry->attr = attr;
        entry->loopStart = loopStart;
        chr = gPlayers[data->playerNo].character;
        file = mgCharMotFileTbl[chr][(s16)faceNo] | CharFileNoTbl[chr].motionDir;
        entry->texAnimNo = MgPlayerMotionSeFind(obj, file);
        entry->dataNum = file;
    }
}

// Reads a motion from a data file and registers it together with one of the character's face animations.
void MgPlayerMotionRegisterChrData(omObjData *obj, u16 index, s32 dataNum, s32 attr, u16 loopStart, s32 faceNo) {
    s16 motion = Hu3DMotionCreate(DataRead(dataNum), 0x18);
    MgPlayerData *data;
    MgPlayerMotion *entry;
    s32 chr;
    s32 file;

    if (motion >= 0) {
        data = obj->data;
        obj->motion[index] = motion;
        entry = &data->motions[index];
        entry->attr = attr | MG_MOTION_ATTR_FILE;
        entry->loopStart = loopStart;
        chr = gPlayers[data->playerNo].character;
        file = mgCharMotFileTbl[chr][(s16)faceNo] | CharFileNoTbl[chr].motionDir;
        entry->texAnimNo = MgPlayerMotionSeFind(obj, file);
        entry->dataNum = file;
    }
}
