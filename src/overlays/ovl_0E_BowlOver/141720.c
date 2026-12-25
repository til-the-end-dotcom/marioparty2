/*
 * Bowl Over, the pins: three players (0 to 2) and three pins with a coin (3 to 5). They are knocked
 * over by the shell and by each other, and the players can step aside.
 */
#include "common.h"
#include "game/mgobj.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/careffect.h"
#include "overlays/ovl_0E.h"
#include "game/effect.h"
#include "game/mgplayer_defs.h"
#include "libfuncs.h"

#define BOWL_DTOR 0.017453289f

extern s16 bowlOver_isBallGone; // the ball has left the lane
extern s16 bowlOver_pinHitCount; // pins that hit another pin, limits the sounds
extern Vec bowlOver_pinPos[]; // places of the pins
extern f32 bowlOver_pinMinZ; // rear limit for the pins
extern f32 bowlOver_pinMaxZ; // front limit for the pins, the tip of their triangle
extern u16 bowlOver_pinOrder[6]; // places of the pins in random order
extern omObjData *bowlOver_ballObj; // object of the ball
extern s8 bowlOver_playerNos[4]; // numbers of the players, first the bowler
void bowlOver_AxisMtxGet(Vec *point, Vec *axis, f32 angle, f32 (*mtx)[4]);
void bowlOver_PinKeepInside(omObjData *obj, f32 *velX, f32 *velZ);
void bowlOver_PinMove(omObjData *obj, f32 velX, f32 velZ);
void bowlOver_PinKnock(omObjData *obj);
void bowlOver_BallHitCheck(omObjData *obj);
void bowlOver_PinComMain(omObjData *obj, BowlPinMotion *motion, s8 *stickX, s8 *stickY);
void bowlOver_PlayerPinMain(omObjData *obj);
void bowlOver_PlayerPinReset(omObjData *obj);
void bowlOver_PlayerPinCreate(omObjData *obj, u32 dir, s32 file, u16 player, u16 place, u16 pin);
void bowlOver_CoinPinMain(omObjData *obj);
void bowlOver_CoinPinReset(omObjData *obj);
void bowlOver_CoinPinCreate(omObjData *obj, u16 place, s8 pin);
void bowlOver_ShadowUpdate(omObjData *obj);

// Sets the start values of all pins.
void bowlOver_PinStateInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        bowlOver_pins[i].isDown = 0;
        bowlOver_pins[i].isGone = 0;
        bowlOver_pins[i].blinkTime = 0;
        bowlOver_pins[i].coinHeight = 0.0f;
        bowlOver_pins[i].coinSpeed = 30.0f;
        bowlOver_pins[i].unk14 = 0;
        bowlOver_pins[i].tilt = 30.0f;
        bowlOver_pins[i].direction = 0.0f;
        bowlOver_pins[i].maxTilt = 90.0f;
    }
    for (i = 0; i < 6; i++) {
        bowlOver_pinMotions[i].speedY = 0.0f;
        bowlOver_pinMotions[i].direction = 0.0f;
        bowlOver_pinMotions[i].isJumping = 0;
        bowlOver_pinMotions[i].wobbleTime = 0;
        bowlOver_pinMotions[i].onGround = 0;
        bowlOver_pinMotions[i].isWobbling = 0;
        bowlOver_pinMotions[i].stickPos = 0;
        bowlOver_pinMotions[i].wobbleSpeed = 0.0f;
        bowlOver_pinMotions[i].wobbleSide = -1;
        bowlOver_pinMotions[i].wobbleSpeed = 0.0f;
        for (j = 0; j < 8; j++) {
            bowlOver_pinMotions[i].stickX[j] = 0;
            bowlOver_pinMotions[i].stickY[j] = 0;
        }
        bowlOver_pinMotions[i].cpuJump = 0;
        bowlOver_pinMotions[i].cpuMode = 0;
        bowlOver_pinMotions[i].oldX = 0.0f;
        bowlOver_pinMotions[i].oldZ = 0.0f;
        bowlOver_pinMotions[i].lastX = 0;
        bowlOver_pinMotions[i].lastY = -50;
    }
}

/* for the second ball: the pins that are down stay down */
void bowlOver_PinStateReset(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        bowlOver_pins[i].blinkTime = 0;
        bowlOver_pins[i].coinHeight = 0.0f;
        bowlOver_pins[i].coinSpeed = 30.0f;
        bowlOver_pins[i].unk14 = 0;
        bowlOver_pins[i].tilt = 30.0f;
        bowlOver_pins[i].direction = 0.0f;
        bowlOver_pins[i].maxTilt = 90.0f;
    }
    for (i = 0; i < 6; i++) {
        bowlOver_pinMotions[i].speedY = 0.0f;
        bowlOver_pinMotions[i].direction = 0.0f;
        bowlOver_pinMotions[i].isJumping = 0;
        bowlOver_pinMotions[i].wobbleTime = 0;
        bowlOver_pinMotions[i].onGround = 0;
        bowlOver_pinMotions[i].isWobbling = 0;
        bowlOver_pinMotions[i].stickPos = 0;
        bowlOver_pinMotions[i].wobbleSpeed = 0.0f;
        bowlOver_pinMotions[i].wobbleSide = -1;
        bowlOver_pinMotions[i].wobbleSpeed = 0.0f;
        for (j = 0; j < 8; j++) {
            bowlOver_pinMotions[i].stickX[j] = 0;
            bowlOver_pinMotions[i].stickY[j] = 0;
        }
        bowlOver_pinMotions[i].cpuJump = 0;
        bowlOver_pinMotions[i].cpuMode = 0;
        bowlOver_pinMotions[i].oldX = 0.0f;
        bowlOver_pinMotions[i].oldZ = 0.0f;
        bowlOver_pinMotions[i].lastX = 0;
        bowlOver_pinMotions[i].lastY = -50;
    }
}

/* keep a player inside the triangle where the pins stand */
void bowlOver_PinKeepInside(omObjData *obj, f32 *velX, f32 *velZ) {
    f32 dx = *velX;
    f32 dz = *velZ;
    f32 x = dx + obj->trans.x;
    f32 z = dz + obj->trans.z;
    f32 edge;

    if (z < bowlOver_pinMinZ) {
        dz = 0.0f;
        obj->trans.z = bowlOver_pinMinZ;
    } else if (z > bowlOver_pinMaxZ - 50.0f) {
        dz = 0.0f;
        obj->trans.z = bowlOver_pinMaxZ - 50.0f;
    }
    z = dz + obj->trans.z;
    edge = z - bowlOver_pinMaxZ;
    if (x < 0.0f) {
        edge = edge / 2.0f;
        if (x <= edge) {
            dx = 0.0f;
            x = edge;
            obj->trans.x = x;
        }
    } else {
        edge = -edge / 2.0f;
        if (x >= edge) {
            dx = 0.0f;
            x = edge;
            obj->trans.x = x;
        }
    }
    *velX = dx;
    *velZ = dz;
}

/* move a player and push it out of the other pins. The movement is added once for each pin that is not touched. */
void bowlOver_PinMove(omObjData *obj, f32 velX, f32 velZ) {
    omObjData *other;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 depth;
    s16 i;

    bowlOver_PinKeepInside(obj, &velX, &velZ);
    for (i = 0; i < 6; i++) {
        other = bowlOver_pinObjs[i];
        if (obj != other) {
            if (bowlOver_pins[other->work[3]].isDown != 1) {
                dx = obj->trans.x + velX - other->trans.x;
                dz = obj->trans.z + velZ - other->trans.z;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist < 90.0f) {
                    if (dist != 0.0f) {
                        depth = 90.0f - dist;
                        obj->trans.x += velX - (velX - dx / dist * depth);
                        obj->trans.z += velZ - (velZ - dz / dist * depth);
                    } else {
                        velX = 0.0f;
                        velZ = 0.0f;
                    }
                    continue;
                }
            }
            obj->trans.x += velX;
            obj->trans.z += velZ;
        }
    }
}

/* a falling pin knocks over the pins that its head touches */
void bowlOver_PinKnock(omObjData *obj) {
    BowlPin *pin = &bowlOver_pins[obj->work[3]];
    BowlPin *other;
    Vec dir;
    Vec head;
    Vec dist;
    f32 tilt;
    f32 yaw;
    f32 angle;
    s32 sound;
    s16 i;

    if (pin->isDown == 1) {
        tilt = pin->tilt;
        yaw = 360.0f - pin->direction;
        angle = tilt * BOWL_DTOR;
        dir.x = 0.0f;
        dir.y = cosf(angle) * 130.0f;
        dir.z = sinf(angle) * 130.0f;
        angle = yaw * BOWL_DTOR;
        head.x = sinf(angle) * dir.z;
        head.y = dir.y;
        head.z = cosf(angle) * dir.z;
        head.x += obj->trans.x;
        head.y += obj->trans.y;
        head.z += obj->trans.z;
        for (i = 0; i < 6; i++) {
            if (obj->work[3] != i) {
                other = &bowlOver_pins[bowlOver_pinObjs[i]->work[3]];
                if (other->isDown != 1) {
                    dist.x = bowlOver_pinObjs[i]->trans.x - head.x;
                    dist.y = bowlOver_pinObjs[i]->trans.y - head.y;
                    dist.z = bowlOver_pinObjs[i]->trans.z - head.z;
                    if (sqrtf(dist.x * dist.x + dist.y * dist.y + dist.z * dist.z) < 75.0f) {
                        other->direction = pin->direction;
                        other->tilt = 40.0f;
                        bowlOver_pinObjs[i]->trans.y += 30.0;
                        Hu3DModelCameraSet(bowlOver_pinObjs[i]->model[1], 0);
                        other->isDown = 1;
                        other->isGone = 0;
                        other->maxTilt = 90.0f;
                        pin->maxTilt = 90.0f;
                        sound = 0x182;
                        if (bowlOver_pinHitCount != 0) {
                            sound = 0x183;
                            if (bowlOver_pinHitCount != 1) {
                                sound = 0x184;
                            }
                        }
                        HuAudFXPlay(sound);
                        bowlOver_pinHitCount++;
                        if (bowlOver_pinObjs[0] == obj) {
                            omVibrate(bowlOver_playerNos[1], 2, 2, 20);
                        }
                        if (bowlOver_pinObjs[1] == obj) {
                            omVibrate(bowlOver_playerNos[2], 2, 2, 20);
                        }
                        if (bowlOver_pinObjs[2] == obj) {
                            omVibrate(bowlOver_playerNos[3], 2, 2, 20);
                        }
                        // Models 5 and 6 of a pin are never loaded
                        Hu3DMotionTimeSet(obj->model[5], 0.0f);
                        Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
                        Hu3DModelScaleSet(obj->model[5], 5.0f, 5.0f, 5.0f);
                        Hu3DMotionTimeSet(obj->model[6], 0.0f);
                        Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y, obj->trans.z);
                    }
                }
            }
        }
    }
}

/* the ball hits a pin, and the pin falls over */
void bowlOver_BallHitCheck(omObjData *obj) {
    BowlPin *pin = &bowlOver_pins[obj->work[3]];
    HmfModel *model;
    Vec point;
    Vec axis;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 angle;
    f32 fall;
    f32 dir;
    f32 yaw;
    f32 value;
    s32 turns;
    s32 sound;

    if (mgPlayStat == MG_PLAY_GAME) {
        model = &HmfModelData[obj->model[0]];
        if (pin->isDown == 0) {
            if (obj->trans.y <= 43.0f) {
                dx = bowlOver_ballObj->trans.x - obj->trans.x;
                dz = bowlOver_ballObj->trans.z - obj->trans.z;
                value = dx * dx;
                dist = sqrtf(value + dz * dz);
                if (dist < 88.0f) {
                    pin->direction = atan2df(dx, dz);
                    pin->tilt = 30.0f;
                    obj->trans.y += 30.0;
                    Hu3DModelCameraSet(obj->model[1], 0);
                    pin->isDown = 1;
                    pin->isGone = 0;
                    pin->maxTilt = 90.0f;
                    if (bowlOver_pinHitCount != 0) {
                        sound = 0x183;
                        if (bowlOver_pinHitCount != 1) {
                            sound = 0x184;
                        }
                    } else {
                        sound = 0x182;
                    }
                    HuAudFXPlay(sound);
                    bowlOver_pinHitCount++;
                    if (bowlOver_pinObjs[0] == obj) {
                        omVibrate(bowlOver_playerNos[1], 2, 2, 20);
                    }
                    if (bowlOver_pinObjs[1] == obj) {
                        omVibrate(bowlOver_playerNos[2], 2, 2, 20);
                    }
                    if (bowlOver_pinObjs[2] == obj) {
                        omVibrate(bowlOver_playerNos[3], 2, 2, 20);
                    }
                }
            }
        } else {
            fall = pin->direction;
            dir = fall + obj->rot.y;
            turns = dir / 360.0f;
            yaw = dir - turns * 360.0;
            yaw = 360.0f - yaw;
            point.x = 0.0f;
            point.y = 30.0f;
            point.z = 0.0f;
            angle = yaw * BOWL_DTOR;
            axis.x = cosf(angle);
            axis.y = 0.0f;
            axis.z = -sinf(angle);
            if (pin->tilt < pin->maxTilt) {
                Hu3DModelRotSet(obj->model[1], 0.0f, -fall, 0.0f);
                value = pin->tilt / 45.0f + 1.0f;
                Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0000000149011612 / value);
                Hu3DModelPosSet(obj->model[1], obj->trans.x, 3.0f, obj->trans.z);
                pin->tilt += 8.0f;
            } else {
                pin->tilt = bowlOver_pins[obj->work[3]].maxTilt;
                value = pin->tilt / 45.0f + 1.0f;
                Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0000000149011612 / value);
                Hu3DModelPosSet(obj->model[1], obj->trans.x, 3.0f, obj->trans.z);
                if (pin->isGone != 1) {
                    if (pin->blinkTime++ > 30) {
                        pin->isGone = 1;
                        Hu3DModelCameraSet(obj->model[0], 0);
                        Hu3DModelCameraSet(obj->model[1], 0);
                    } else if (pin->blinkTime & 1) {
                        Hu3DModelCameraSet(obj->model[0], 0);
                        Hu3DModelCameraSet(obj->model[1], 0);
                    } else {
                        Hu3DModelCameraSet(obj->model[0], 3);
                        Hu3DModelCameraSet(obj->model[1], 3);
                    }
                }
            }
            bowlOver_AxisMtxGet(&point, &axis, pin->tilt, model->mtx[0]);
            if (pin->isGone != 1 && pin->blinkTime == 0) {
                bowlOver_PinKnock(obj);
            }
        }
    }
}

/* computer players: where to run, and when to jump. They choose again when the ball is near, or at random. */
void bowlOver_PinComMain(omObjData *obj, BowlPinMotion *motion, s8 *stickX, s8 *stickY) {
    MgPlayerData *data = obj->data;
    s32 range = 0;
    u32 seed;
    f32 dx;
    f32 dz;
    f32 dist;

    if (motion->onGround == 1) {
        dx = bowlOver_ballObj->trans.x - obj->trans.x;
        dz = bowlOver_ballObj->trans.z - obj->trans.z;
        dx = dx * dx + dz * dz;
        seed = guRandom() & 3;
        switch (gPlayers[data->playerNo].cpu_difficulty) {
            case 0:
                range = 80 * 80;
                break;
            case 1:
                range = 70 * 70;
                break;
            case 2:
                range = 60 * 60;
                break;
            case 3:
                range = 50 * 50;
                break;
        }
        if (seed == 0 || dx <= range) {
            if (obj->trans.x < motion->oldX + 30.0f && obj->trans.x > motion->oldX - 30.0f && obj->trans.z < motion->oldZ + 30.0f && obj->trans.z > motion->oldZ - 30.0f) {
                motion->cpuMode = guRandom() & 3;
            }
            seed = guRandom();
            switch (motion->cpuMode) {
                case 0: // bends slowly away from the ball
                    if (bowlOver_ballObj->trans.z < obj->trans.z) {
                        *stickY = motion->lastY - (seed & 7);
                    } else {
                        *stickY = motion->lastY + ((seed >> 3) & 7);
                    }
                    if (bowlOver_ballObj->trans.x + 1000.0f < obj->trans.x + 1000.0f) {
                        *stickX = motion->lastX - ((seed >> 6) & 7);
                    } else {
                        *stickX = motion->lastX + ((seed >> 9) & 7);
                    }
                    break;
                case 1: // the same, but to the other half of the lane
                    if (bowlOver_ballObj->trans.z < obj->trans.z) {
                        *stickY = motion->lastY - (seed & 7);
                    } else {
                        *stickY = motion->lastY + ((seed >> 3) & 7);
                    }
                    if (bowlOver_ballObj->trans.x > 0.0f) {
                        *stickX = motion->lastX - ((seed >> 6) & 7);
                    } else {
                        *stickX = motion->lastX + ((seed >> 9) & 7);
                    }
                    break;
                case 2: // away from the ball at once, in x and z
                    if (bowlOver_ballObj->trans.z < obj->trans.z) {
                        *stickY = -((seed & 0x1F) + 20);
                    } else {
                        *stickY = ((seed >> 5) & 0x1F) + 20;
                    }
                    if (bowlOver_ballObj->trans.x + 1000.0f < obj->trans.x + 1000.0f) {
                        *stickX = -(((seed >> 10) & 0x1F) + 20);
                    } else {
                        *stickX = ((seed >> 15) & 0x1F) + 20;
                    }
                    break;
                case 3: // straight away from the ball
                    dx = obj->trans.x - bowlOver_ballObj->trans.x;
                    dz = -(obj->trans.z - bowlOver_ballObj->trans.z);
                    dist = sqrtf(dx * dx + dz * dz);
                    if (dist != 0.0f) {
                        *stickX = dx / dist * 50.0f;
                        *stickY = dz / dist * -50.0f;
                    } else {
                        *stickX = seed & 0x3F;
                        *stickY = -((seed >> 6) & 0x3F);
                    }
                    break;
            }
            motion->oldX = obj->trans.x;
            motion->oldZ = obj->trans.z;
            motion->lastX = *stickX;
            motion->lastY = *stickY;
            if (((seed >> 20) & 3) == 0) {
                motion->cpuJump = 1;
            }
        } else {
            *stickX = motion->lastX;
            *stickY = motion->lastY;
        }
    }
}

// Runs a player pin each frame.
void bowlOver_PlayerPinMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    BowlPin *pin = &bowlOver_pins[obj->work[3]];
    BowlPinMotion *motion;
    s8 stickX;
    s8 stickY;
    s16 stickPos;
    s16 useLast;
    s16 i;
    f32 sumX;
    f32 sumY;
    HmfModel *model;

    if (pin->isDown == 0) {
        bowlOver_ShadowUpdate(obj);
    }
    motion = &bowlOver_pinMotions[obj->work[3]];
    if (motion->isJumping == 0) {
        if (mgPlayStat > MG_PLAY_READY && bowlOver_isBallGone != 1 && pin->isDown != 1) {
            if (!(gPlayers[data->playerNo].flags & PLAYER_IS_CPU)) {
                if (HuPadBtnDown[data->padNo] & A_BUTTON) {
                    motion->speedY = 40.0f;
                    motion->isJumping = 1;
                    motion->onGround = 0;
                    motion->wobbleTime = 0;
                    motion->wobbleSpeed = 2.5f;
                    motion->wobbleSide = -1;
                    HuAudFXPlayPlayerChecked(0x185, data->playerNo);
                }
            } else if (motion->cpuJump == 1) {
                motion->speedY = 40.0f;
                motion->isJumping = 1;
                motion->onGround = 0;
                motion->wobbleTime = 0;
                motion->wobbleSpeed = 2.5f;
                motion->wobbleSide = -1;
                motion->cpuJump = 0;
                HuAudFXPlayPlayerChecked(0x185, data->playerNo);
            }
        }
    } else if (motion->onGround == 1) {
        if (motion->wobbleTime > 20) {
            motion->isWobbling = 0;
            motion->isJumping = 0;
            obj->rot.x = 0.0f;
        } else {
            motion->isWobbling = 1;
            if (motion->wobbleSide < 0) {
                if (obj->rot.x > 8.0f) {
                    motion->wobbleSpeed = -4.1f;
                    motion->wobbleSide = ~motion->wobbleSide;
                }
            } else {
                if (obj->rot.x < -8.0f) {
                    motion->wobbleSpeed = 4.1f;
                    motion->wobbleSide = ~motion->wobbleSide;
                }
            }
            obj->rot.x += motion->wobbleSpeed / (motion->wobbleTime / 5.0f + 1.0);
        }
        motion->wobbleTime++;
    }
    obj->trans.y += motion->speedY;
    motion->speedY -= 9.8f;
    if (obj->trans.y < 0.0f) {
        motion->onGround = 1;
        motion->speedY = 0.0f;
        obj->trans.y = 0.0f;
    }
    if (motion->isWobbling == 0) {
        stickPos = motion->stickPos;
        stickX = stickY = 0;
        useLast = 1;
        if (mgPlayStat > MG_PLAY_READY && motion->onGround == 1 && bowlOver_isBallGone != 1 && pin->isDown != 1) {
            if (!(gPlayers[data->playerNo].flags & PLAYER_IS_CPU)) {
                motion->lastX = stickX = HuPadStkX[data->padNo];
                motion->lastY = stickY = HuPadStkY[data->padNo];
            } else {
                bowlOver_PinComMain(obj, motion, &stickX, &stickY);
            }
            useLast = 0;
        }
        if (useLast == 1) {
            stickX = motion->lastX;
            stickY = motion->lastY;
        }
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
        motion->stickX[stickPos] = stickX;
        motion->stickY[stickPos] = stickY;
        sumX = sumY = 0.0f;
        for (i = 0; i < 8; i++) {
            sumX += motion->stickX[i];
            sumY += motion->stickY[i];
        }
        sumX /= 8.0f;
        sumY /= 8.0f;
        motion->stickPos = (motion->stickPos + 1) & 7;
        if (sumX * sumX + sumY * sumY > 100.0f) {
            obj->rot.y = motion->direction = atan2df(sumX, -sumY);
        }
        if (motion->isJumping == 1) {
            bowlOver_PinMove(obj, sumX / 40.0f, -sumY / 40.0f);
        }
    }
    if (pin->isDown == 1) {
        obj->rot.y = motion->direction = 180.0f;
    }
    model = &HmfModelData[obj->model[0]];
    if (model->hmf != NULL) {
        if (model->attr & HU3D_ATTR_DISPOFF) {
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
        }
    }
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[3], obj->rot.x, obj->rot.y, obj->rot.z);
    bowlOver_BallHitCheck(obj);
}

// Puts a player pin back on its place for the second ball. One that is down stays away.
void bowlOver_PlayerPinReset(omObjData *obj) {
    BowlPin *pin = &bowlOver_pins[obj->work[3]];
    u16 *place = (u16 *)((MgPlayerData *)obj->data)->gameWork;

    obj->trans.x = bowlOver_pinPos[*place].x;
    obj->trans.y = bowlOver_pinPos[*place].y;
    obj->trans.z = bowlOver_pinPos[*place].z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    bowlOver_ShadowUpdate(obj);
    if (pin->isDown == 1) {
        obj->func = NULL;
        Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

/* the head of each character and the pin that it goes on */
const BowlHead bowlOver_headSetup[6] = {
    { 2, 11, "atama_2", "114_Bowring0-kaodamy_4" },
    { 3, 12, "c001_000-atama_2", "114_Bowring1-kaodamy_2" },
    { 4, 14, "c003_000-head_1", "114_Bowring1-kaodamy_5" },
    { 5, 15, "Luigi1-atama_1", "114_Bowring1-kaodamy_1" },
    { 6, 16, "c005_000-bmerge1", "114_Bowring1-kaodamy_3" },
    { 7, 13, "C002_000b-bmerge10_1", "114_Bowring1-kaodamy" },
};
const s32 bowlOver_pinFiles[6] = { 0x1E0012, 0x1E0013, 0x1E0015, 0x1E0016, 0x1E0017, 0x1E0014 };

// Loads a player pin.
void bowlOver_PlayerPinCreate(omObjData *obj, u32 dir, s32 file, u16 player, u16 place, u16 pin) {
    MgPlayerData *data;
    u16 *placeWork;
    u32 character;
    s16 i;

    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    placeWork = HuMemAllocTag(sizeof(u16), OM_OBJ_TAG);
    data->gameWork = (s32)placeWork;
    memset(placeWork, 0, sizeof(u16));
    *placeWork = place;
    data->padNo = gPlayers[player].port;
    data->playerNo = player;
    character = dir >> 16;
    for (i = 0; i < 6; i++) {
        if (bowlOver_headSetup[i].character == character) {
            break;
        }
    }
    obj->model[0] = ModelRead3(bowlOver_headSetup[i].file | 0x1E0000, 0x206B9);
    obj->model[1] = ModelRead2(0x1E0001, 0x6B9);
    obj->model[2] = ModelRead3(dir | file, 0xA99);
    Hu3DModelObjLink(obj->model[2], bowlOver_headSetup[i].headName, obj->model[0], bowlOver_headSetup[i].pinName);
    obj->model[3] = ModelRead3(bowlOver_pinFiles[i], 0xA99);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 0xFF, 0xA4, 0x1B);
    Hu3DModelLightDirSet(obj->model[0], 42.0f, 90.0f, 51.0f);
    Hu3DModelCameraSet(obj->model[2], 0);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[3], 2);
    obj->work[3] = pin;
    bowlOver_PlayerPinReset(obj);
    obj->func = bowlOver_PlayerPinMain;
}

/* a pin with a coin under it */
void bowlOver_CoinPinMain(omObjData *obj) {
    BowlPin *pin = &bowlOver_pins[obj->work[3]];
    HmfModel *model;
    f32 height;

    bowlOver_BallHitCheck(obj);
    if (pin->isDown == 1) {
        Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[8], HU3D_ATTR_DISPOFF, 0);
        pin->coinHeight += pin->coinSpeed;
        if (pin->coinHeight < 0.0f) {
            pin->coinSpeed = -(pin->coinHeight * 0.8f);
            pin->coinHeight = 0.0f;
        } else {
            pin->coinSpeed -= 2.0f;
        }
        Hu3DModelPosSet(obj->model[7], obj->trans.x, pin->coinHeight + 10.0f, obj->trans.z);
        Hu3DModelPosSet(obj->model[8], obj->trans.x, 0.0f, obj->trans.z);
        height = pin->coinHeight / 200.0f;
        Hu3DModelScaleSet(obj->model[8], 1.0f - height, 1.0f - height, 0.5f - height);
    }
    if (pin->isDown == 0) {
        bowlOver_ShadowUpdate(obj);
    }
    model = &HmfModelData[obj->model[0]];
    if (model->hmf != NULL) {
        if (model->attr & HU3D_ATTR_DISPOFF) {
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
        }
    }
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[3], obj->rot.x, obj->rot.y, obj->rot.z);
}

// Puts a pin with a coin back on its place for the second ball. One that is down stays away.
void bowlOver_CoinPinReset(omObjData *obj) {
    BowlPin *pin = &bowlOver_pins[obj->work[3]];
    u16 *place = ((MgObjWork *)obj->data)->work;

    obj->trans.x = bowlOver_pinPos[*place].x;
    obj->trans.y = bowlOver_pinPos[*place].y;
    obj->trans.z = bowlOver_pinPos[*place].z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[8], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    bowlOver_ShadowUpdate(obj);
    if (pin->isDown == 1) {
        obj->func = NULL;
        Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Loads a pin with a coin.
void bowlOver_CoinPinCreate(omObjData *obj, u16 place, s8 pin) {
    MgObjWork *work;
    u16 *placeWork;

    obj->model[0] = ModelRead3(0x1E0011, 0x206B9);
    obj->model[1] = ModelRead2(0x1E0001, 0x6B9);
    obj->model[2] = -1;
    obj->model[3] = ModelRead3(0x1E0018, 0xA99);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[3], 2);
    obj->model[7] = HmfSprData[SprModelRead(14, 0x289, 8)].model;
    HmfModelObjAttrSet(obj->model[7], 0x70000000, 0x70000000);
    Hu3DModelScaleSet(obj->model[7], 2.0f, 2.0f, 2.0f);
    Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->model[8] = Hu3DModelLink(obj->model[1]);
    Hu3DModelScaleSet(obj->model[8], 1.0f, 1.0f, 0.5f);
    Hu3DModelAttrChange(obj->model[8], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 0xFF, 0xA4, 0x1B);
    Hu3DModelLightDirSet(obj->model[0], 42.0f, 90.0f, 51.0f);
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    placeWork = work->work = HuMemAllocTag(sizeof(u16), OM_OBJ_TAG);
    memset(placeWork, 0, sizeof(u16));
    *placeWork = place;
    obj->work[3] = pin;
    bowlOver_CoinPinReset(obj);
    obj->func = bowlOver_CoinPinMain;
}

/* put the pins in a random order */
void bowlOver_PinShuffle(void) {
    s16 i;
    u32 a;
    u32 b;
    u32 seed;
    u16 temp;

    for (i = 0; i < 6; i++) {
        bowlOver_pinOrder[i] = i;
    }
    for (i = 0; i < 10; i++) {
        seed = guRandom();
        a = seed & 7;
        if (a >= 6) {
            a = (seed >> 3) & 3;
        }
        b = (seed >> 5) & 7;
        if (b >= 6) {
            b = (seed >> 8) & 3;
        }
        temp = bowlOver_pinOrder[a];
        bowlOver_pinOrder[a] = bowlOver_pinOrder[b];
        bowlOver_pinOrder[b] = temp;
    }
}

// Loads the first player pin.
void bowlOver_PlayerPin1Init(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[bowlOver_playerNos[1]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[bowlOver_playerNos[1]].character].model[0];

    bowlOver_PlayerPinCreate(obj, dir, file, bowlOver_playerNos[1], bowlOver_pinOrder[0], 0);
}

// Loads the second player pin.
void bowlOver_PlayerPin2Init(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[bowlOver_playerNos[2]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[bowlOver_playerNos[2]].character].model[0];

    bowlOver_PlayerPinCreate(obj, dir, file, bowlOver_playerNos[2], bowlOver_pinOrder[1], 1);
}

// Loads the third player pin.
void bowlOver_PlayerPin3Init(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[bowlOver_playerNos[3]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[bowlOver_playerNos[3]].character].model[0];

    bowlOver_PlayerPinCreate(obj, dir, file, bowlOver_playerNos[3], bowlOver_pinOrder[2], 2);
}

// Loads the first other pin.
void bowlOver_CoinPin1Init(omObjData *obj) {
    bowlOver_CoinPinCreate(obj, bowlOver_pinOrder[3], 3);
}

// Loads the second other pin.
void bowlOver_CoinPin2Init(omObjData *obj) {
    bowlOver_CoinPinCreate(obj, bowlOver_pinOrder[4], 4);
}

// Loads the third other pin.
void bowlOver_CoinPin3Init(omObjData *obj) {
    bowlOver_CoinPinCreate(obj, bowlOver_pinOrder[5], 5);
}
