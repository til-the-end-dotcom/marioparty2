/*
 * Mallet-Go-Round, the disc: its six stacks (malletGoRound_slots), the prizes that come on it and leave
 * it, and the sparkles around a prize.
 */
#include "common.h"
#include "types.h"
#include "game/careffect.h"
#include "overlays/ovl_06.h"
#include "libfuncs.h"

/* change of the turning speed in one frame */
#define DISC_ACCEL (360.0f / (malletGoRound_turnTime / 2.0f) / 30.0f)

extern s8 malletGoRound_isSparkling; // the sparkles are shown
extern u32 malletGoRound_sparkleTimer; // frames of the sparkles
extern u8 malletGoRound_sparkleNo; // next model of the sparkles
extern omObjData *malletGoRound_prizeObj; // object of the items and Koopa Kid
extern s8 malletGoRound_hitSlot; // slot that was hit last

/* image file of each prize; the first one is Koopa Kid, for which a model is used instead */
const s32 malletGoRound_prizeFiles[] = {
    0x00140008, 0x00140009, 0x0014000A, 0x0014000C, 0x0014000D, 0x0014000E, 0x0014000F, 0x00140010, 0x00140011, 0x00140012, 0x00140013,
};

/* angles where the disc can stop, for both turning directions */
const f32 malletGoRound_stopAngles[2][6] = {
    { 0.0f, 60.0f, 120.0f, 180.0f, 240.0f, 300.0f },
    { 0.0f, 60.0f, 120.0f, 180.0f, 240.0f, 300.0f },
};
extern s8 malletGoRound_isGameOver; // the stack that was struck has sunk or the time is up
extern s8 malletGoRound_isPrizeDropStarted; // the items begin to fall on the stacks
extern s8 malletGoRound_isPrizeDropDone; // Koopa Kid stands on its stack too, the game can start
extern s8 malletGoRound_result; // RESULT_...
extern s8 malletGoRound_phase; // phase of the game (PHASE_...)
extern s8 malletGoRound_prizeItem; // prize that was won: PRIZE_KOOPA_KID or the item number plus 1, -1 none
extern s8 malletGoRound_isStopNext; // the disc stops at the next slot
extern s8 malletGoRound_discDir; // direction in which the disc turns, it changes with each hit
extern f32 malletGoRound_discAngle; // angle of the disc
extern s8 malletGoRound_isDiscStopped; // the disc stands still after a hit
extern s8 malletGoRound_isDiscLocked; // the disc does not start again
extern s8 malletGoRound_isKoopaKidLeaving; // an item was won, Koopa Kid leaves the disc
extern s16 malletGoRound_stopTimer; // frames since the disc stopped
extern f32 malletGoRound_discX; // x of the center of the disc
extern f32 malletGoRound_discZ; // z of the center of the disc
extern f32 malletGoRound_discSpeed; // speed of the disc
extern f32 malletGoRound_turnTime; // frames for one turn of the disc
extern s8 malletGoRound_isOutReady; // PrizeEndMain has set its values
extern s8 malletGoRound_isOutMotionSet; // PrizeEndMain has started the motion of Koopa Kid
extern f32 malletGoRound_outX; // x of the center in PrizeEndMain
extern f32 malletGoRound_outZ; // z of the center in PrizeEndMain
extern u32 malletGoRound_outMoveTimer; // frames of the movement in PrizeEndMain
extern u32 malletGoRound_outWaitTimer; // frames before the movement in PrizeEndMain
extern f32 malletGoRound_outJumpY; // height of the jump in PrizeEndMain
extern f32 malletGoRound_outJumpSpeed; // speed of the jump in PrizeEndMain
extern s8 malletGoRound_isOutDone; // the movement in PrizeEndMain has ended
extern s8 malletGoRound_isInReady; // PrizeDropMain has set its values
extern s8 malletGoRound_isInLanded; // the items have landed in PrizeDropMain
extern f32 malletGoRound_inX; // x of the center in PrizeDropMain
extern f32 malletGoRound_inZ; // z of the center in PrizeDropMain
extern f32 malletGoRound_inPos[3]; // place of Koopa Kid, which jumps to the disc
extern f32 malletGoRound_inJumpY; // height of the jump in PrizeDropMain
extern f32 malletGoRound_inJumpSpeed; // speed of the jump in PrizeDropMain
extern u16 malletGoRound_inMoveTimer; // frames of the movement in PrizeDropMain
extern f32 malletGoRound_outPos[3]; // place of Koopa Kid in PrizeEndMain
extern f32 malletGoRound_outStep[3]; // movement per frame in PrizeEndMain
extern f32 malletGoRound_inStep[3]; // movement per frame in PrizeDropMain
extern f32 malletGoRound_inTarget[3]; // place on the disc to which Koopa Kid jumps
extern DiscSlot malletGoRound_slots[6]; // the six slots of the disc
extern omObjData *malletGoRound_discObj; // object of the disc

void malletGoRound_SparkleStop(void);
void malletGoRound_ModelColorTimeSet(s16 model, s32 value);

u16 malletGoRound_SpriteLoad(s32 file, s32 attr, u8 flags);
void malletGoRound_DiscMain(omObjData *obj);
void malletGoRound_PrizeEndMain(omObjData *obj);
void malletGoRound_PrizeDropMain(omObjData *obj);

/* turns the disc, stops it at the slot that was hit, and lets each stack sink to the height of its level */
void malletGoRound_DiscMain(omObjData *obj) {
    f32 limit = 0.0f;
    f32 angle = malletGoRound_discAngle;
    f32 x;
    f32 z;
    f32 turn;
    f32 wrap;
    f32 offset;
    s8 i;

    for (i = 0; i < 6; i++) {
        turn = angle + 220.0f;
        x = cosdf(turn) * 210.0f - sindf(turn) * 210.0f;
        z = sindf(turn) * 210.0f + cosdf(turn) * 210.0f;
        malletGoRound_slots[i].baseY -= 18.0f;
        if (i != 0) {
            switch (malletGoRound_slots[i].level) {
                case 0:
                    limit = -200.0f;
                    break;
                case 1:
                    limit = -100.0f;
                    break;
                case 2:
                    limit = 0.0f;
                    break;
            }
        } else {
            switch (malletGoRound_slots[i].level) {
                case 0:
                    limit = -100.0f;
                    break;
                case 1:
                case 2:
                    limit = 0.0f;
                    break;
            }
        }
        if (malletGoRound_slots[i].baseY <= limit) {
            malletGoRound_slots[i].baseY = limit;
        }
        Hu3DModelPosSet(obj->model[i + 1], x + malletGoRound_discX, malletGoRound_slots[i].baseY, z + malletGoRound_discZ);
        Hu3DModelPosSet(obj->model[i + 7], x + malletGoRound_discX, malletGoRound_slots[i].baseY, z + malletGoRound_discZ);
        Hu3DModelRotSet(obj->model[i + 1], 0.0f, -angle, 0.0f);
        Hu3DModelRotSet(obj->model[i + 7], 0.0f, -angle, 0.0f);
        angle -= 60.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
    }
    if (malletGoRound_phase >= PHASE_PLAY && malletGoRound_phase < PHASE_RESULT_WAIT) {
        if (malletGoRound_isDiscLocked == 0) {
            if (malletGoRound_isDiscStopped == 0) {
                if (malletGoRound_discDir == 0) {
                    malletGoRound_discSpeed += DISC_ACCEL;
                    if (malletGoRound_discSpeed >= 360.0f / (malletGoRound_turnTime / 2.0f)) {
                        malletGoRound_discSpeed = 360.0f / (malletGoRound_turnTime / 2.0f);
                    }
                    angle += malletGoRound_discSpeed;
                    if (angle >= 360.0f) {
                        angle -= 360.0f;
                    }
                } else {
                    malletGoRound_discSpeed -= DISC_ACCEL;
                    if (malletGoRound_discSpeed <= -360.0f / (malletGoRound_turnTime / 2.0f)) {
                        malletGoRound_discSpeed = -360.0f / (malletGoRound_turnTime / 2.0f);
                    }
                    angle += malletGoRound_discSpeed;
                    if (angle < 0.0f) {
                        angle += 360.0f;
                    }
                }
            } else if (malletGoRound_stopTimer++ > 30.0f) {
                if (malletGoRound_isGameOver != 1) {
                    malletGoRound_isDiscStopped = 0;
                }
                malletGoRound_isStopNext = 0;
                malletGoRound_turnTime = 54.0f;
                malletGoRound_stopTimer = 0;
            }
        }
        if (malletGoRound_isStopNext == 1 && malletGoRound_isDiscStopped == 0) {
            if (malletGoRound_discDir == 0) {
                if (malletGoRound_stopAngles[0][malletGoRound_hitSlot] == 0.0f) {
                    offset = angle > 300.0f ? 360.0f : 0.0f;
                } else {
                    offset = 0.0f;
                }
                if (angle > offset + malletGoRound_stopAngles[malletGoRound_discDir][malletGoRound_hitSlot]) {
                    malletGoRound_discSpeed = 0.0f;
                    angle = malletGoRound_stopAngles[malletGoRound_discDir][malletGoRound_hitSlot];
                    malletGoRound_discDir = 1;
                    malletGoRound_isDiscStopped = 1;
                    if (malletGoRound_prizeItem != -1) {
                        malletGoRound_isDiscLocked = 1;
                    }
                }
            } else {
                if (malletGoRound_stopAngles[malletGoRound_discDir][malletGoRound_hitSlot] == 0.0f) {
                    offset = angle < 60.0f ? 360.0f : 0.0f;
                    wrap = 360.0f;
                } else {
                    offset = 0.0f;
                    wrap = 0.0f;
                }
                if (angle + offset < malletGoRound_stopAngles[malletGoRound_discDir][malletGoRound_hitSlot] + wrap) {
                    malletGoRound_discSpeed = 0.0f;
                    angle = malletGoRound_stopAngles[malletGoRound_discDir][malletGoRound_hitSlot];
                    malletGoRound_discDir = 0;
                    malletGoRound_isDiscStopped = 1;
                    if (malletGoRound_prizeItem != -1) {
                        malletGoRound_isDiscLocked = 1;
                    }
                }
            }
        }
        malletGoRound_discAngle = angle;
    } else if (malletGoRound_phase >= PHASE_FINISH_MESSAGE && malletGoRound_isDiscLocked == 0 && malletGoRound_isDiscStopped == 0) {
        if (malletGoRound_result == RESULT_NOTHING) {
            if (malletGoRound_discDir == 0) {
                malletGoRound_discSpeed -= DISC_ACCEL;
                if (malletGoRound_discSpeed <= 0.0f) {
                    malletGoRound_discSpeed = 0.0f;
                }
                angle += malletGoRound_discSpeed;
                if (angle >= 360.0f) {
                    angle -= 360.0f;
                }
                malletGoRound_discAngle = angle;
            }
        } else {
            malletGoRound_discSpeed += DISC_ACCEL;
            if (malletGoRound_discSpeed >= 0.0f) {
                malletGoRound_discSpeed = 0.0f;
            }
            angle += malletGoRound_discSpeed;
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            malletGoRound_discAngle = angle;
        }
    }
}

// Loads the disc.
void malletGoRound_DiscInit(omObjData *obj) {
    f32 x;
    f32 z;
    f32 angle;
    f32 turn;
    s8 i;

    obj->model[0] = -1;
    obj->model[1] = ModelRead3(0x160001, 0x2B9);
    for (i = 1; i < 6; i++) {
        obj->model[i + 1] = Hu3DModelLink(obj->model[1]);
    }
    obj->model[7] = ModelRead3(0x160002, 0x2B9);
    for (i = 1; i < 6; i++) {
        obj->model[i + 7] = Hu3DModelLink(obj->model[7]);
    }
    obj->model[13] = ModelRead3(0x160004, 0x2A9);
    obj->model[14] = ModelRead3(0x160005, 0x2A9);
    HmfModelObjAttrSet(obj->model[13], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[13]);
    HmfModelObjAttrSet(obj->model[14], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[14]);
    Hu3DModelAttrChange(obj->model[13], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[14], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    for (i = 1; i < 15; i++) {
        Hu3DModelScaleSet(obj->model[i], 1.9f, 1.9f, 1.9f);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    angle = malletGoRound_discAngle;
    Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 6; i++) {
        turn = angle + 220.0f;
        x = cosdf(turn) * 210.0f - sindf(turn) * 210.0f;
        z = sindf(turn) * 210.0f + cosdf(turn) * 210.0f;
        Hu3DModelPosSet(obj->model[i + 1], x, 0.0f, z);
        Hu3DModelPosSet(obj->model[i + 7], x, 0.0f, z);
        Hu3DModelRotSet(obj->model[i + 1], 0.0f, -angle, 0.0f);
        Hu3DModelRotSet(obj->model[i + 7], 0.0f, -angle, 0.0f);
        angle -= 60.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
    }
    malletGoRound_slots[0].level = 1;
    for (i = 1; i < 6; i++) {
        malletGoRound_slots[i].level = 2;
    }
    for (i = 0; i < 6; i++) {
        malletGoRound_slots[i].hit = 0;
        malletGoRound_slots[i].timer = 0;
        malletGoRound_slots[i].baseY = 0.0f;
    }
    obj->func = malletGoRound_DiscMain;
}

// The prizes at the end: the item that was won rises, and Koopa Kid jumps off the disc.
void malletGoRound_PrizeEndMain(omObjData *obj) {
    f32 limit = 0.0f;
    f32 x;
    f32 z;
    f32 angle;
    f32 turn;
    f32 size;
    s8 i;

    if (malletGoRound_isOutReady == 0) {
        malletGoRound_outPos[0] = HmfModelData[obj->model[1]].pos.x;
        malletGoRound_outPos[1] = HmfModelData[obj->model[1]].pos.y;
        malletGoRound_outPos[2] = HmfModelData[obj->model[1]].pos.z;
        malletGoRound_outStep[0] = (800.0f - malletGoRound_outPos[0]) / 60.0f;
        malletGoRound_outStep[1] = (150.0f - malletGoRound_outPos[1]) / 60.0f;
        malletGoRound_outStep[2] = (-500.0f - malletGoRound_outPos[2]) / 60.0f;
        malletGoRound_isOutReady = 1;
    }
    angle = malletGoRound_discAngle;
    angle -= 60.0f;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    for (i = 1; i < 6; i++) {
        malletGoRound_slots[i].y -= 18.0f;
        switch (malletGoRound_slots[i].level) {
            case 0:
                limit = 100.0f;
                break;
            case 1:
                limit = 200.0f;
                break;
            case 2:
                limit = 300.0f;
                break;
        }
        if (malletGoRound_slots[i].y <= limit) {
            malletGoRound_slots[i].y = limit;
        }
        turn = angle + 220.0f;
        x = cosdf(turn) * 210.0f - sindf(turn) * 210.0f;
        z = sindf(turn) * 210.0f + cosdf(turn) * 210.0f;
        Hu3DModelPosSet(obj->model[i + 1], x + malletGoRound_outX, malletGoRound_slots[i].y + malletGoRound_slots[i].rise + malletGoRound_slots[i].height + malletGoRound_slots[i].bob, z + malletGoRound_outZ + malletGoRound_slots[i].offsetZ);
        if (i == 0) {
            Hu3DModelRotSet(obj->model[1], 0.0f, -angle + 180.0f, 0.0f);
        }
        if (malletGoRound_slots[i].y + malletGoRound_slots[i].rise + malletGoRound_slots[i].height - limit > 150.0f) {
            Hu3DModelAttrChange(obj->model[i + 7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        } else {
            size = malletGoRound_slots[i].y + malletGoRound_slots[i].rise + malletGoRound_slots[i].height - limit;
            if (size < 0.0f) {
                size = 0.0f;
            }
            size = (150.0f - size) / 150.0f;
            if (i == 0) {
                size *= 1.5f;
            }
            Hu3DModelScaleSet(obj->model[i + 7], size, size, size);
            Hu3DModelAttrChange(obj->model[i + 7], HU3D_ATTR_DISPOFF, 0);
            if (i != 0) {
                if (malletGoRound_slots[i].level > 0) {
                    Hu3DModelPosSet(obj->model[i + 7], x + malletGoRound_outX, malletGoRound_slots[i].y + malletGoRound_slots[i].height + -75.0f, z + malletGoRound_outZ + malletGoRound_slots[i].offsetZ);
                } else if (malletGoRound_slots[i].hit == 1) {
                    Hu3DModelPosSet(obj->model[i + 7], x + malletGoRound_outX, limit + -75.0f, z + malletGoRound_outZ + malletGoRound_slots[i].offsetZ);
                } else {
                    Hu3DModelPosSet(obj->model[i + 7], x + malletGoRound_outX, malletGoRound_slots[i].y + malletGoRound_slots[i].height + -75.0f, z + malletGoRound_outZ + malletGoRound_slots[i].offsetZ);
                }
            } else {
                Hu3DModelPosSet(obj->model[i + 7], x + malletGoRound_outX, limit + -75.0f, z + malletGoRound_outZ + malletGoRound_slots[i].offsetZ);
            }
        }
        angle -= 60.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
    }
    if (malletGoRound_isOutDone == 0) {
        if (malletGoRound_outWaitTimer > 30) {
            if (malletGoRound_isOutMotionSet == 0) {
                Hu3DMotionCopy(obj->model[1], obj->motion[1]);
                malletGoRound_isOutMotionSet = 1;
            }
            if (malletGoRound_outMoveTimer < 60) {
                for (i = 0; i < 3; i++) {
                    malletGoRound_outPos[i] += malletGoRound_outStep[i];
                }
                malletGoRound_outJumpY += malletGoRound_outJumpSpeed;
                malletGoRound_outJumpSpeed -= 3.0f;
                if (malletGoRound_outJumpY < 0.0f) {
                    malletGoRound_outJumpY = 0.0f;
                    malletGoRound_outJumpSpeed *= -1.2f;
                    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
                }
                malletGoRound_outMoveTimer++;
            } else {
                malletGoRound_isOutDone = 1;
            }
            Hu3DModelPosSet(obj->model[1], malletGoRound_outPos[0], malletGoRound_outPos[1] + malletGoRound_outJumpY, malletGoRound_outPos[2]);
            size = malletGoRound_outJumpY;
            if (size > 150.0f) {
                Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            } else {
                if (size < 0.0f) {
                    size = 0.0f;
                }
                size = (150.0f - size) / 150.0f;
                Hu3DModelScaleSet(obj->model[7], size * 1.5f, size * 1.5f, size * 1.5f);
                Hu3DModelPosSet(obj->model[7], malletGoRound_outPos[0], malletGoRound_outPos[1], malletGoRound_outPos[2]);
                Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, 0);
            }
            HmfModelData[obj->model[1]].rot.y = atan2df(malletGoRound_outStep[0], -malletGoRound_outStep[1]);
        } else {
            malletGoRound_outWaitTimer++;
        }
    }
}

// The prizes before and during the game: the items fall on the stacks, Koopa Kid jumps on its own, and all turn
// with the disc.
void malletGoRound_PrizeDropMain(omObjData *obj) {
    f32 limit = 0.0f;
    f32 x;
    f32 z;
    f32 angle;
    f32 size;
    s8 i;

    if (malletGoRound_isInReady == 0) {
        for (i = 0; i < 3; i++) {
            malletGoRound_inStep[i] = (malletGoRound_inTarget[i] - malletGoRound_inPos[i]) / 80.0f;
        }
        malletGoRound_isInReady = 1;
    }
    angle = malletGoRound_discAngle;
    if (malletGoRound_isPrizeDropStarted == 1) {
        if (malletGoRound_isPrizeDropDone == 0) {
            angle -= 60.0f;
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            for (i = 1; i < 6; i++) {
                f32 turn;

                malletGoRound_slots[i].y -= 12.0f;
                switch (malletGoRound_slots[i].level) {
                    case 0:
                        limit = 100.0f;
                        break;
                    case 1:
                        limit = 200.0f;
                        break;
                    case 2:
                        limit = 300.0f;
                        break;
                }
                if (malletGoRound_slots[i].y <= limit) {
                    malletGoRound_slots[i].y = limit;
                    malletGoRound_isInLanded = 1;
                }
                turn = angle + 220.0f;
                x = cosdf(turn) * 210.0f - sindf(turn) * 210.0f;
                z = sindf(turn) * 210.0f + cosdf(turn) * 210.0f;
                Hu3DModelPosSet(obj->model[i + 1], x + malletGoRound_inX, malletGoRound_slots[i].y + malletGoRound_slots[i].rise + malletGoRound_slots[i].height + malletGoRound_slots[i].bob, z + malletGoRound_inZ + malletGoRound_slots[i].offsetZ);
                if (i == 0) {
                    Hu3DModelRotSet(obj->model[1], 0.0f, -angle + 180.0f, 0.0f);
                }
                if (malletGoRound_slots[i].y + malletGoRound_slots[i].rise + malletGoRound_slots[i].height - limit > 150.0f) {
                    Hu3DModelAttrChange(obj->model[i + 7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                } else {
                    size = malletGoRound_slots[i].y + malletGoRound_slots[i].rise + malletGoRound_slots[i].height - limit;
                    if (size < 0.0f) {
                        size = 0.0f;
                    }
                    size = (150.0f - size) / 150.0f;
                    if (i == 0) {
                        size *= 1.5f;
                    }
                    Hu3DModelScaleSet(obj->model[i + 7], size, size, size);
                    Hu3DModelPosSet(obj->model[i + 7], x + malletGoRound_inX, limit + -75.0f, z + malletGoRound_inZ + malletGoRound_slots[i].offsetZ);
                    Hu3DModelAttrChange(obj->model[i + 7], HU3D_ATTR_DISPOFF, 0);
                }
                angle -= 60.0f;
                if (angle < 0.0f) {
                    angle += 360.0f;
                }
            }
            if (malletGoRound_isInLanded == 1) {
                if (malletGoRound_inMoveTimer < 80) {
                    for (i = 0; i < 3; i++) {
                        malletGoRound_inPos[i] += malletGoRound_inStep[i];
                    }
                    malletGoRound_inJumpY += malletGoRound_inJumpSpeed;
                    malletGoRound_inJumpSpeed -= 3.0f;
                    if (malletGoRound_inJumpY < 0.0f) {
                        malletGoRound_inJumpY = 0.0f;
                        malletGoRound_inJumpSpeed *= -0.8565f;
                        Hu3DMotionCopy(obj->model[1], obj->motion[1]);
                        HuAudFXPanSet(HuAudFXPlay(0x145), 96.0f - malletGoRound_inMoveTimer / 60.0f * 32.0f);
                    }
                    malletGoRound_inMoveTimer++;
                } else {
                    malletGoRound_isPrizeDropDone = 1;
                    malletGoRound_isInLanded = 1;
                }
                Hu3DModelPosSet(obj->model[1], malletGoRound_inPos[0], malletGoRound_inPos[1] + malletGoRound_inJumpY, malletGoRound_inPos[2]);
                size = malletGoRound_inJumpY;
                if (size > 150.0f) {
                    Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                } else {
                    if (size < 0.0f) {
                        size = 0.0f;
                    }
                    size = (150.0f - size) / 150.0f;
                    Hu3DModelScaleSet(obj->model[7], size * 1.5f, size * 1.5f, size * 1.5f);
                    if (malletGoRound_inMoveTimer >= 70) {
                        Hu3DModelPosSet(obj->model[7], HmfModelData[malletGoRound_discObj->model[1]].pos.x, 100.0f, HmfModelData[malletGoRound_discObj->model[1]].pos.z);
                    } else {
                        Hu3DModelPosSet(obj->model[7], malletGoRound_inPos[0], malletGoRound_inPos[1], malletGoRound_inPos[2]);
                    }
                    Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, 0);
                }
                HmfModelData[obj->model[1]].rot.y = atan2df(malletGoRound_inStep[0], -malletGoRound_inStep[1]);
            }
        } else {
            for (i = 0; i < 6; i++) {
                f32 turn;

                malletGoRound_slots[i].y -= 18.0f;
                switch (malletGoRound_slots[i].level) {
                    case 0:
                        limit = 100.0f;
                        break;
                    case 1:
                        limit = 200.0f;
                        break;
                    case 2:
                        limit = 300.0f;
                        break;
                }
                if (malletGoRound_slots[i].y <= limit) {
                    malletGoRound_slots[i].y = limit;
                    if (malletGoRound_slots[i].level <= 0) {
                        malletGoRound_isGameOver = 1;
                    }
                }
                turn = angle + 220.0f;
                x = cosdf(turn) * 210.0f - sindf(turn) * 210.0f;
                z = sindf(turn) * 210.0f + cosdf(turn) * 210.0f;
                Hu3DModelPosSet(obj->model[i + 1], x + malletGoRound_inX, malletGoRound_slots[i].y + malletGoRound_slots[i].height + malletGoRound_slots[i].bob, z + malletGoRound_inZ);
                if (i == 0) {
                    Hu3DModelRotSet(obj->model[1], 0.0f, -angle + 180.0f, 0.0f);
                }
                if (malletGoRound_slots[i].y + malletGoRound_slots[i].rise + malletGoRound_slots[i].height - limit > 150.0f) {
                    Hu3DModelAttrChange(obj->model[i + 7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                } else {
                    size = malletGoRound_slots[i].y + malletGoRound_slots[i].rise + malletGoRound_slots[i].height - limit;
                    if (size < 0.0f) {
                        size = 0.0f;
                    }
                    size = (150.0f - size) / 150.0f;
                    if (i == 0) {
                        size *= 1.5f;
                    }
                    Hu3DModelScaleSet(obj->model[i + 7], size, size, size);
                    Hu3DModelAttrChange(obj->model[i + 7], HU3D_ATTR_DISPOFF, 0);
                    if (i != 0) {
                        // both branches are the same: the ROM has the test and the code twice
                        if (malletGoRound_slots[i].level > 0) {
                            Hu3DModelPosSet(obj->model[i + 7], x + malletGoRound_inX, malletGoRound_slots[i].y + malletGoRound_slots[i].height + -75.0f, z + malletGoRound_inZ + malletGoRound_slots[i].offsetZ);
                        } else {
                            Hu3DModelPosSet(obj->model[i + 7], x + malletGoRound_inX, malletGoRound_slots[i].y + malletGoRound_slots[i].height + -75.0f, z + malletGoRound_inZ + malletGoRound_slots[i].offsetZ);
                        }
                    } else {
                        Hu3DModelPosSet(obj->model[i + 7], x + malletGoRound_inX, limit + -75.0f, z + malletGoRound_inZ + malletGoRound_slots[i].offsetZ);
                    }
                }
                angle -= 60.0f;
                if (angle < 0.0f) {
                    angle += 360.0f;
                }
            }
        }
    }
    if (malletGoRound_isKoopaKidLeaving == 1) {
        obj->func = malletGoRound_PrizeEndMain;
    }
}

// Loads Koopa Kid, the pictures of the items and their shadows.
void malletGoRound_PrizeInit(omObjData *obj) {
    u8 images[11];
    u16 sprites[6];
    f32 x;
    f32 z;
    f32 angle;
    f32 startTurn;
    s8 i;

    images[0] = PRIZE_KOOPA_KID;
    for (i = 0; i < 5; i++) {
        images[i + 1] = mgItemTbl[i] + 1;
    }
    for (i = 6; i < 11; i++) {
        images[i] = 1;
    }
    obj->model[0] = -1;
    obj->model[1] = ModelRead3(0x800B0, 0x2B9);
    for (i = 1; i < 6; i++) {
        sprites[i] = malletGoRound_SpriteLoad(malletGoRound_prizeFiles[images[i]], 0x689, 8);
        obj->model[i + 1] = HmfSprData[sprites[i]].model;
        HmfModelObjAttrSet(obj->model[i + 1], 0x70000000, 0x70000000);
    }
    obj->model[7] = ModelRead3(0xD, 0x6B9);
    Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    for (i = 1; i < 6; i++) {
        obj->model[i + 7] = Hu3DModelLink(obj->model[7]);
        Hu3DModelAttrChange(obj->model[i + 7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    MotionRead(obj, 0, 0x800B0);
    MotionRead(obj, 1, 0x800B1);
    MotionRead(obj, 2, 0x800B2);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    malletGoRound_slots[0].item = images[0];
    malletGoRound_slots[0].y = 200.0f;
    malletGoRound_slots[0].height = -60.0f;
    malletGoRound_slots[0].rise = 0.0f;
    malletGoRound_slots[0].offsetZ = 0.0f;
    for (i = 1; i < 6; i++) {
        malletGoRound_slots[i].item = images[i];
        malletGoRound_slots[i].y = 1300.0f;
        malletGoRound_slots[i].height = 0.0f;
        malletGoRound_slots[i].bob = 0.0f;
        malletGoRound_slots[i].rise = 0.0f;
    }
    angle = malletGoRound_discAngle;
    startTurn = angle + 220.0f;
    malletGoRound_inTarget[0] = cosdf(startTurn) * 210.0f - sindf(startTurn) * 210.0f + -80.0f;
    malletGoRound_inTarget[1] = 200.0f;
    malletGoRound_inTarget[2] = sindf(startTurn) * 210.0f + cosdf(startTurn) * 210.0f + 30.0f;
    for (i = 0; i < 6; i++) {
        f32 turn;

        turn = angle + 220.0f;
        x = cosdf(turn) * 210.0f - sindf(turn) * 210.0f;
        z = sindf(turn) * 210.0f + cosdf(turn) * 210.0f;
        if (i != 0) {
            Hu3DModelScaleSet(obj->model[i + 1], 3.5f, 3.5f, 3.5f);
        } else {
            Hu3DModelScaleSet(obj->model[i + 1], 1.0f, 1.0f, 1.0f);
        }
        if (i == 0) {
            Hu3DModelRotSet(obj->model[1], 0.0f, -angle + 180.0f, 0.0f);
        }
        Hu3DModelPosSet(obj->model[i + 1], x, 1000.0f, z);
        angle -= 60.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
    }
    obj->func = malletGoRound_PrizeDropMain;
}

// Runs the sparkles.
void malletGoRound_SparkleMain(omObjData *obj) {
    f32 x;
    f32 y;
    f32 z;
    f32 height;

    if (malletGoRound_isSparkling != 0) {
        x = HmfModelData[malletGoRound_prizeObj->model[malletGoRound_hitSlot + 1]].pos.x;
        if (malletGoRound_sparkleTimer < 90.0f) {
            height = (1.0 - malletGoRound_sparkleTimer / 90.0f) * 70.0 + 40.0;
        } else {
            height = 40.0f;
        }
        y = sindf((malletGoRound_sparkleTimer % 60) * 6.0 + 0.0) * height + HmfModelData[malletGoRound_prizeObj->model[malletGoRound_hitSlot + 1]].pos.y;
        z = HmfModelData[malletGoRound_prizeObj->model[malletGoRound_hitSlot + 1]].pos.z;
        if (malletGoRound_sparkleTimer % 10 == 1) {
            Hu3DModelAttrChange(obj->model[malletGoRound_sparkleNo], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionTimeSet(obj->model[malletGoRound_sparkleNo], 27.0f);
            malletGoRound_ModelColorTimeSet(obj->model[malletGoRound_sparkleNo], 27);
            if (malletGoRound_sparkleNo == 0) {
                omSetTra(obj, x + -120.0f, y + 70.0f, z + -210.0f);
            } else {
                Hu3DModelPosSet(obj->model[malletGoRound_sparkleNo], x + -120.0f, y + 70.0f, z + -210.0f);
            }
            malletGoRound_sparkleNo++;
            malletGoRound_sparkleNo %= 8;
        }
        malletGoRound_sparkleTimer++;
    }
}

// Loads the sparkles.
void malletGoRound_SparkleInit(omObjData *obj) {
    s16 i;

    for (i = 0; i < 10; i++) {
        obj->model[i] = ModelRead3(0x1001F, 0x49D);
        HmfModelObjAttrSet(obj->model[i], 0x600, 0x400);
        HmfModelObjAttrSet(obj->model[i], 0x70000000, 0x70000000);
        Hu3DMotionAttrChange(obj->model[i], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        if (i == 0) {
            omSetSca(obj, 1.5f, 1.5f, 1.5f);
        } else {
            Hu3DModelScaleSet(obj->model[i], 1.5f, 1.5f, 1.5f);
        }
    }
    obj->func = malletGoRound_SparkleMain;
}

// Starts the sparkles.
void malletGoRound_SparkleStart(void) {
    malletGoRound_sparkleNo = 0;
    malletGoRound_sparkleTimer = 0;
    malletGoRound_isSparkling = 1;
}

// Stops the sparkles.
void malletGoRound_SparkleStop(void) {
    malletGoRound_isSparkling = 0;
}

// Sets the time of the color animation of a model.
void malletGoRound_ModelColorTimeSet(s16 model, s32 value) {
    HmfModel *m = &HmfModelData[model];

    m->hmf->colorMotion->time = (s16)value;
}
