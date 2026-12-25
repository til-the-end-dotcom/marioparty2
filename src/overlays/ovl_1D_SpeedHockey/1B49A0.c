/*
 * Speed Hockey: the puck, the paddles and the display.
 * The puck bounces off the walls and paddles; three goals win. Its state: shake, move, goal, reset. Objects: puck with
 * a trail, paddles, the stage and the sprites of the score.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_1D.h"
#include "libfuncs.h"

/* where the center of the puck stops at the walls */
#define FIELD_LIMIT_X 83.65f
#define FIELD_LIMIT_Z 54.65f
/* the first edges are the walls, the edges of the paddles come after them */
#define WALL_EDGE_NUM 10
#define PUCK_NO 4
#define GOALS_TO_WIN 3
#define OBJ_WORK(no) ((HockeyWork *)speedHockey_StageObjs[0][no]->data)
#define ADD_EDGE(no) \
    HuVecAdd(&speedHockey_PuckEdges[num].start, &work->pos, &speedHockey_Edges[no].start); \
    HuVecAdd(&speedHockey_PuckEdges[num].end, &work->pos, &speedHockey_Edges[no].end); \
    speedHockey_PuckEdges[num].paddle = paddle; \
    num++
#define WRAP_ROT(obj) \
    if ((obj)->rot.y > 360.0f) { \
        (obj)->rot.y -= 360.0f; \
    } \
    if ((obj)->rot.y < -360.0f) { \
        (obj)->rot.y += 360.0f; \
    }

/* states of the puck */
enum { PUCK_SHAKE, PUCK_MOVE, PUCK_GOAL, PUCK_RESET };

typedef struct HockeySetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s32 file;
    /* 0x10 */ s32 attr;
    /* 0x14 */ u16 func;
} HockeySetup; // sizeof 0x18

typedef struct HockeySprite {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s32 file;
    /* 0x08 */ s32 dispOn;
} HockeySprite; // sizeof 0xC

typedef void (*HockeyFunc)(omObjData *, HockeyWork *);

extern f32 speedHockey_GoalLeftX;
extern f32 speedHockey_GoalRightX;
extern HockeySetup speedHockey_StageSetup[];
extern HockeySprite speedHockey_SpriteSetup[];
extern HockeyEdge speedHockey_Edges[];
extern HockeyRect speedHockey_PaddleRect;
extern HockeyEdge speedHockey_PuckEdges[];
extern HockeyRect speedHockey_FieldRects[];
extern HockeyFunc speedHockey_PuckFuncs[];
extern HockeyFunc speedHockey_PuckModeFuncs[];
extern omObjFunc speedHockey_StageFuncs[];
extern omObjData **speedHockey_StageObjs[];
extern s16 speedHockey_StageSprites[];
extern HockeyRect speedHockey_PaddleRects[];
extern Vec speedHockey_HitPos[];
extern s32 speedHockey_HitNo[];

void speedHockey_StageObjCreate(void);
void speedHockey_StageSpriteCreate(void);
s32 speedHockey_PuckPushOut(HockeyWork *puck, s32 count);
s32 speedHockey_PuckHit(HockeyWork *puck, s32 count);

// Whether a place is inside of a rectangle.
s32 speedHockey_PointInRect(Vec *pos, HockeyRect *rect) {
    s32 result = FALSE;

    if (pos->x >= rect->minX && pos->x <= rect->maxX && pos->z >= rect->minZ && pos->z <= rect->maxZ) {
        result = TRUE;
    }
    return result;
}

// Finds where a line crosses an edge.
s32 speedHockey_EdgeCross(Vec *line, HockeyEdge *edge, Vec *out) {
    f32 ax = line[0].x;
    f32 az = line[0].z;
    f32 bx = line[1].x;
    f32 bz = line[1].z;
    f32 cx = edge->start.x;
    f32 cz = edge->start.z;
    f32 dx = edge->end.x;
    f32 dz = edge->end.z;
    f32 det;
    f32 rate;
    f32 s;
    f32 t;

    det = (bx - ax) * (dz - cz) - (bz - az) * (dx - cx);
    if (det < 1e-6f && det > -1e-6f) {
        return FALSE;
    }
    rate = 1.0f / det;
    s = ((az - cz) * (bx - ax) - (ax - cx) * (bz - az)) * rate;
    t = ((az - cz) * (dx - cx) - (ax - cx) * (dz - cz)) * rate;
    if (s < 0.0f || s > 1.0f) {
        return FALSE;
    }
    if (t < 0.0f || t > 1.0f) {
        return FALSE;
    }
    out->x = (bx - ax) * t + ax;
    out->y = 0.0f;
    out->z = (bz - az) * t + az;
    return TRUE;
}

/* which of the nine parts around a paddle a place is in; 4 is the paddle itself */
s32 speedHockey_RectSideGet(Vec *pos, HockeyRect *rect) {
    s32 result;

    if (pos->z > rect->maxZ) {
        result = 6;
    } else if (pos->z < rect->minZ) {
        result = 0;
    } else {
        result = 3;
    }
    if (pos->x > rect->maxX) {
        result += 2;
    } else if (!(pos->x < rect->minX)) {
        result += 1;
    }
    return result;
}

// Throws the puck back at an edge.
void speedHockey_PuckReflect(HockeyWork *puck, HockeyEdge *edge, Vec *hit) {
    Vec offset;
    Vec *pos = &puck->pos;
    f32 dist = edge->start.x - edge->end.x;

    if (ABS(dist) < 1.0f) {
        puck->dir.x = -puck->dir.x;
        pos->x = (hit->x - pos->x) * 2.0f + pos->x;
    } else {
        puck->dir.z = -puck->dir.z;
        pos->z = (hit->z - pos->z) * 2.0f + pos->z;
    }
    HuVecSubtract(&offset, pos, hit);
    if (HuVecGetLength3F(&offset) != 0.0f) {
        HuVecNormalize3F(&offset);
        HuVecMulScalar(&offset, 0.001f, &offset);
    } else {
        HuVecSubtract(&offset, &puck->prevPos, hit);
        if (HuVecGetLength3F(&offset) != 0.0f) {
            HuVecNormalize3F(&offset);
            HuVecMulScalar(&offset, 0.001f, &offset);
        } else {
            HANG_IF(TRUE);
        }
        HuVecAdd(&puck->pos, hit, &offset);
    }
    HuVecAdd(&puck->prevPos, hit, &offset);
    HuAudFXPlay((edge->paddle < 0) ? 0x21C : 0x220);
}

/* the puck crossed no edge: puts it back if it is outside of the field or inside of a paddle */
s32 speedHockey_PuckPushOut(HockeyWork *puck, s32 count) {
    Vec *pos;
    s32 no = -1;
    s32 outside = FALSE;
    s32 i;
    f32 centerX;
    f32 centerZ;
    f32 diffX;
    f32 diffZ;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; without it, 5 plain rewrites do not match either.
    // Mark accepted this one for the review.
    HockeyRect unused[2];

    pos = &puck->pos;
    if (!speedHockey_PointInRect(pos, &speedHockey_FieldRects[0]) && !speedHockey_PointInRect(pos, &speedHockey_FieldRects[1]) && !speedHockey_PointInRect(pos, &speedHockey_FieldRects[2])) {
        outside = TRUE;
    }
    for (i = 0; i < 4; i++) {
        if (speedHockey_PointInRect(&puck->pos, &speedHockey_PaddleRects[i]) == TRUE) {
            no = i;
        }
    }
    if (no == -1 && !outside) {
        return 0;
    }
    if (outside) {
        if (puck->pos.x < -FIELD_LIMIT_X) {
            puck->pos.x = -FIELD_LIMIT_X + 0.001f;
        } else if (puck->pos.x > FIELD_LIMIT_X) {
            puck->pos.x = FIELD_LIMIT_X - 0.001f;
        }
        if (puck->pos.z < -FIELD_LIMIT_Z) {
            puck->pos.z = -FIELD_LIMIT_Z + 0.001f;
        } else if (puck->pos.z > FIELD_LIMIT_Z) {
            puck->pos.z = FIELD_LIMIT_Z - 0.001f;
        }
    }
    if (no != -1) {
        centerX = (speedHockey_PaddleRects[no].minX + speedHockey_PaddleRects[no].maxX) * 0.5f;
        centerZ = (speedHockey_PaddleRects[no].minZ + speedHockey_PaddleRects[no].maxZ) * 0.5f;
        if (puck->pos.x < centerX) {
            diffX = ABS(puck->pos.x - speedHockey_PaddleRects[no].minX);
        } else {
            diffX = ABS(puck->pos.x - speedHockey_PaddleRects[no].maxX);
        }
        if (puck->pos.z < centerZ) {
            diffZ = ABS(puck->pos.z - speedHockey_PaddleRects[no].minZ);
        } else {
            diffZ = ABS(puck->pos.z - speedHockey_PaddleRects[no].maxZ);
        }
        if (diffX < diffZ) {
            if (puck->pos.x < centerX) {
                puck->pos.x = speedHockey_PaddleRects[no].minX - 0.001f;
            } else {
                puck->pos.x = speedHockey_PaddleRects[no].maxX + 0.001f;
            }
        } else {
            if (puck->pos.z < centerZ) {
                puck->pos.z = speedHockey_PaddleRects[no].minZ - 0.001f;
            } else {
                puck->pos.z = speedHockey_PaddleRects[no].maxZ + 0.001f;
            }
        }
    }
    HuVecMulScalar(&puck->dir, -1.0f, &puck->dir);
    return 0;
}

// Finds the first edge that the puck crosses and throws it back.
s32 speedHockey_PuckHit(HockeyWork *puck, s32 count) {
    HockeyWork *work;
    s32 num = 0;
    s32 best;
    s32 i;
    f32 min;
    f32 dist;
    f32 diffX;
    f32 diffZ;
    f32 power;
    f32 scale;
    f32 length;

    for (i = 0; i < count; i++) {
        if (speedHockey_EdgeCross(&puck->pos, &speedHockey_PuckEdges[i], &speedHockey_HitPos[i])) {
            speedHockey_HitNo[num++] = i;
        }
    }
    if (num == 0) {
        return speedHockey_PuckPushOut(puck, count);
    }
    best = 0;
    if (num >= 2) {
        min = 1e9f;
        for (i = 0; i < num; i++) {
            diffX = puck->prevPos.x - speedHockey_HitPos[speedHockey_HitNo[i]].x;
            diffZ = puck->prevPos.z - speedHockey_HitPos[speedHockey_HitNo[i]].z;
            dist = diffX * diffX + diffZ * diffZ;
            if (dist < min) {
                min = dist;
                best = i;
            }
        }
    }
    i = speedHockey_HitNo[best];
    speedHockey_PuckReflect(puck, &speedHockey_PuckEdges[i], &speedHockey_HitPos[i]);
    if (i >= WALL_EDGE_NUM) {
        work = OBJ_WORK(speedHockey_PuckEdges[i].paddle);
        power = work->pos.z - work->prevPos.z;
        length = speedHockey_PuckEdges[i].start.x - speedHockey_PuckEdges[i].end.x;
        if (ABS(length) < 1.0f && ABS(puck->dir.x) > 0.75f) {
            puck->dir.z += power * 0.3f;
            speedHockey_VecNormalize(&puck->dir);
        }
        scale = power * 0.12f + 1.0f;
        if (scale < 1.025f) {
            scale = 1.025f;
        }
        puck->speed = scale * puck->speed;
        if (puck->speed > 8.0f) {
            puck->speed = 8.0f;
        }
        puck->rotSpeed = power + puck->rotSpeed;
        if (puck->rotSpeed > 25.0f) {
            puck->rotSpeed = 25.0f;
        } else if (puck->rotSpeed < -25.0f) {
            puck->rotSpeed = -25.0f;
        }
        work->hit = TRUE;
    }
    puck->rotSpeed *= -0.93f;
    return TRUE;
}

// Moves the edges of the paddles and lets the puck bounce until it is free.
s32 speedHockey_PuckCollide(HockeyWork *puck) {
    HockeyWork *work;
    s32 count = 0;
    s32 num;
    s32 result;
    s32 paddle;
    s32 i;

    do {
        num = WALL_EDGE_NUM;
        for (i = 0, paddle = 0; i < 4; i++, paddle++) {
            work = OBJ_WORK(paddle);
            speedHockey_PaddleRects[i].minX = speedHockey_PaddleRect.minX + work->pos.x;
            speedHockey_PaddleRects[i].maxX = speedHockey_PaddleRect.maxX + work->pos.x;
            speedHockey_PaddleRects[i].minZ = speedHockey_PaddleRect.minZ + work->pos.z;
            speedHockey_PaddleRects[i].maxZ = speedHockey_PaddleRect.maxZ + work->pos.z;
            switch (speedHockey_RectSideGet(&puck->prevPos, &speedHockey_PaddleRects[i])) {
                case 0:
                    ADD_EDGE(0);
                    ADD_EDGE(2);
                    break;
                case 1:
                    ADD_EDGE(0);
                    break;
                case 2:
                    ADD_EDGE(0);
                    ADD_EDGE(3);
                    break;
                case 3:
                    ADD_EDGE(2);
                    break;
                case 4:
                    break;
                case 5:
                    ADD_EDGE(3);
                    break;
                case 6:
                    ADD_EDGE(1);
                    ADD_EDGE(2);
                    break;
                case 7:
                    ADD_EDGE(1);
                    break;
                case 8:
                    ADD_EDGE(1);
                    ADD_EDGE(3);
                    break;
                default:
                    HANG_IF(TRUE);
                    break;
            }
        }
        result = speedHockey_PuckHit(puck, num);
        if (result == 1 && ++count > 20) {
            return FALSE;
        }
    } while (result != 0);
    return TRUE;
}

/* 3: in the left goal, 2: in the right goal, 0: in the field */
s32 speedHockey_PuckGoalGet(Vec *pos) {
    if (pos->x < speedHockey_GoalLeftX) {
        return 3;
    }
    if (pos->x > speedHockey_GoalRightX) {
        return 2;
    }
    return 0;
}

// The puck shakes and then starts.
void speedHockey_PuckShake(omObjData *obj, HockeyWork *puck) {
    f32 x;
    f32 z;
    s32 dirZ;

    if (puck->timer++ < 30) {
        HuVecCopy3F(&puck->prevPos, &puck->pos);
        x = (rand8() % 20 - 10) * 0.1f;
        z = (rand8() % 20 - 10) * 0.1f;
        HuVecCopyXYZ(&puck->pos, x, 0.0f, z + 0.0f);
        omSetTra(obj, puck->pos.x, puck->pos.y, puck->pos.z);
        puck->rotSpeed = rand8() % 20 - 10;
        obj->rot.y += puck->rotSpeed;
        WRAP_ROT(obj);
    } else {
        puck->state = PUCK_MOVE;
        puck->timer = 0;
        HuVecCopyXYZ(&puck->pos, 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&puck->prevPos, &puck->pos);
        puck->speed = 4.0f;
        dirZ = rand8() % 10 - 5;
        if (dirZ == 0) {
            dirZ = 1;
        }
        if (rand8() & 1) {
            HuVecCopyXYZ(&puck->dir, -3.0f, 0.0f, dirZ);
        } else {
            HuVecCopyXYZ(&puck->dir, 3.0f, 0.0f, dirZ);
        }
        speedHockey_VecNormalize(&puck->dir);
    }
}

// The puck during the game.
void speedHockey_PuckMove(omObjData *obj, HockeyWork *puck) {
    Vec move;

    HuVecCopy3F(&puck->prevPos, &puck->pos);
    HuVecMulScalar(&move, puck->speed, &puck->dir);
    HuVecAdd(&puck->pos, &puck->prevPos, &move);
    obj->rot.y += puck->rotSpeed;
    WRAP_ROT(obj);
    puck->goal = speedHockey_PuckGoalGet(&puck->pos);
    if (puck->goal != 0) {
        puck->state = PUCK_GOAL;
    } else {
        if (!speedHockey_PuckCollide(puck)) {
            puck->state = PUCK_RESET;
        }
        omSetTra(obj, puck->pos.x, puck->pos.y, puck->pos.z);
    }
}

// Counts a goal and shows it.
void speedHockey_PuckGoal(omObjData *obj, HockeyWork *puck) {
    s32 side = puck->goal - 2;
    s32 no;

    if (++puck->score[side] >= GOALS_TO_WIN) {
        speedHockey_WinnerSideSet(side);
        speedHockey_ModeSet(GAME_RESULT);
    } else {
        puck->state = PUCK_RESET;
    }
    HuVecCopy3F(&puck->pos, &puck->prevPos);
    puck->speed = 0.0f;
    if (side == 0) {
        HuAudFXPanSet(HuAudFXPlay(0x21D), 0x20);
    } else {
        HuAudFXPanSet(HuAudFXPlay(0x21D), 0x60);
    }
    no = side * 3 - 1;
    no += puck->score[side];
    no += 3;
    espDispOn(speedHockey_StageSprites[no]);
}

// Puts the puck back to the middle.
void speedHockey_PuckReset(omObjData *obj, HockeyWork *puck) {
    if (puck->timer++ > 30) {
        HuAudFXPlay(0x21F);
        HuVecCopyXYZ(&puck->pos, 0.0f, 0.0f, 0.0f);
        puck->timer = 0;
        puck->state = PUCK_SHAKE;
    }
}

// Runs the function for the state of the puck.
void speedHockey_PuckPlay(omObjData *obj, HockeyWork *puck) {
    if (speedHockey_PuckFuncs[puck->state] != NULL) {
        speedHockey_PuckFuncs[puck->state](obj, puck);
    }
}

// The puck becomes slower after the end.
void speedHockey_PuckStop(omObjData *obj, HockeyWork *puck) {
    Vec move;

    HuVecCopy3F(&puck->prevPos, &puck->pos);
    HuVecMulScalar(&move, puck->speed, &puck->dir);
    HuVecAdd(&puck->pos, &puck->prevPos, &move);
    obj->rot.y += puck->rotSpeed;
    WRAP_ROT(obj);
    puck->goal = speedHockey_PuckGoalGet(&puck->pos);
    if (puck->goal != 0) {
        HuVecCopy3F(&puck->pos, &puck->prevPos);
        puck->speed = 0.0f;
    } else {
        speedHockey_PuckCollide(puck);
        omSetTra(obj, puck->pos.x, puck->pos.y, puck->pos.z);
    }
    puck->speed *= 0.9f;
    puck->rotSpeed *= 0.9f;
}

// The puck.
void speedHockey_PuckMain(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        OBJ_WORK(i)->hit = FALSE;
    }
    if (speedHockey_PuckModeFuncs[speedHockey_ModeGet()] != NULL) {
        speedHockey_PuckModeFuncs[speedHockey_ModeGet()](obj, obj->data);
    }
}

// A shadow that follows the puck one step behind.
void speedHockey_TrailMain(omObjData *obj) {
    HockeyWork *work = obj->data;
    HockeyWork *target;

    if (work->target != NULL) {
        target = work->target->data;
        HuVecCopy3F(&work->prevPos, &work->pos);
        HuVecCopy3F(&work->pos, &target->prevPos);
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        omSetRot(obj, 0.0f, work->target->rot.y, 0.0f);
    }
}

// The paddle under a player.
void speedHockey_PaddleMain(omObjData *obj) {
    HockeyWork *work = obj->data;

    if (work->target != NULL) {
        omSetTra(obj, work->target->trans.x, 0.0f, work->target->trans.z);
        HuVecCopy3F(&work->prevPos, &work->pos);
        HuVecCopyXYZ(&work->pos, work->target->trans.x, 0.0f, work->target->trans.z);
    }
}

// Adds the paddles, the puck and its shadows.
void speedHockey_StageObjCreate(void) {
    HockeyWork *work;
    s32 i;

    omMakeGroup(1, 7);
    speedHockey_StageObjs[0] = omGetGroupMemberList(1);
    for (i = 0; i < 7; i++) {
        speedHockey_StageObjs[0][i] = omAddObj(3, 1, 0, 1, speedHockey_StageFuncs[speedHockey_StageSetup[i].func]);
        speedHockey_StageObjs[0][i]->model[0] = ModelRead(speedHockey_StageSetup[i].file, speedHockey_StageSetup[i].attr);
        omSetTra(speedHockey_StageObjs[0][i], speedHockey_StageSetup[i].pos.x, speedHockey_StageSetup[i].pos.y, speedHockey_StageSetup[i].pos.z);
        omSetSca(speedHockey_StageObjs[0][i], 0.1f, 0.1f, 0.1f);
        work = HuMemAllocTag(sizeof(HockeyWork), OM_OBJ_TAG);
        memset(work, 0, sizeof(HockeyWork));
        speedHockey_StageObjs[0][i]->data = work;
        if (i < 4) {
            omSetSca(speedHockey_StageObjs[0][i], 0.09f, 0.1f, 0.12f);
        }
        if (i == PUCK_NO) {
            HuVecCopyXYZ(&work->pos, speedHockey_StageSetup[i].pos.x, speedHockey_StageSetup[i].pos.y, speedHockey_StageSetup[i].pos.z);
            HuVecCopyXYZ(&work->prevPos, speedHockey_StageSetup[i].pos.x, speedHockey_StageSetup[i].pos.y, speedHockey_StageSetup[i].pos.z);
        }
        if (speedHockey_StageSetup[i].attr == 0x689) {
            Hu3DModelColorChangeInit(speedHockey_StageObjs[0][i]->model[0]);
            if (i == 5) {
                work->target = speedHockey_StageObjs[0][PUCK_NO];
                Hu3DModelTPLvlSet(speedHockey_StageObjs[0][i]->model[0], 0x80);
            } else {
                work->target = speedHockey_StageObjs[0][5];
                Hu3DModelTPLvlSet(speedHockey_StageObjs[0][i]->model[0], 0x40);
            }
            HuVecCopyXYZ(&work->pos, speedHockey_StageSetup[i].pos.x, speedHockey_StageSetup[i].pos.y, speedHockey_StageSetup[i].pos.z);
            HuVecCopyXYZ(&work->prevPos, speedHockey_StageSetup[i].pos.x, speedHockey_StageSetup[i].pos.y, speedHockey_StageSetup[i].pos.z);
        }
    }
}

// Adds the sprites of the score.
void speedHockey_StageSpriteCreate(void) {
    s16 id;
    s32 i;

    for (i = 0; i < 9; i++) {
        id = InitEspriteSlot(espFileLoad(speedHockey_SpriteSetup[i].file), 0, 0);
        HANG_IF(id == -1);
        espPosSet(id, speedHockey_SpriteSetup[i].x, speedHockey_SpriteSetup[i].y);
        if (speedHockey_SpriteSetup[i].dispOn == 0) {
            espDispOff(id);
        }
        speedHockey_StageSprites[i] = id;
    }
}

// Sets up the stage.
void speedHockey_StageInit(void) {
    Hu3DAnimInit(17);
    speedHockey_StageObjCreate();
    speedHockey_StageSpriteCreate();
    Hu3DBGColorSet(0, 0, 0);
    Hu3DBackClearSet(1);
}

// Removes the stage.
void speedHockey_StageKill(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        omDelObj(omGetGroupMember(1, i));
    }
    for (i = 0; i < 9; i++) {
        espKill(speedHockey_StageSprites[i]);
    }
    Hu3DGridKillAll();
    Hu3DBGColorSet(0, 0, 0);
    Hu3DBackClearSet(1);
}

// Says which player holds a paddle.
void speedHockey_PaddleOwnerSet(s32 no, omObjData *obj) {
    OBJ_WORK(no)->target = obj;
}

// Direction and place of the puck.
void speedHockey_PuckGet(Vec *dir, Vec *pos, Vec *prevPos) {
    HockeyWork *puck = OBJ_WORK(PUCK_NO);

    HuVecCopy3F(dir, &puck->dir);
    HuVecCopy3F(pos, &puck->pos);
    HuVecCopy3F(prevPos, &puck->prevPos);
}

// Whether the paddle of a player was hit in this frame.
s32 speedHockey_PaddleHitCheck(omObjData *obj) {
    HockeyWork *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = OBJ_WORK(i);
        if (work->target == obj) {
            return work->hit;
        }
    }
    return FALSE;
}

// The side with more goals, or -1.
s32 speedHockey_LeaderGet(void) {
    HockeyWork *puck = OBJ_WORK(PUCK_NO);

    if (puck->score[0] < puck->score[1]) {
        return 1;
    }
    if (puck->score[0] > puck->score[1]) {
        return 0;
    }
    return -1;
}

// Place and size of a sprite, not called in these files.
void speedHockey_SpriteSet(u32 no, s16 x, s16 y, f32 scale) {
    if (no < 9) {
        espPosSet(speedHockey_StageSprites[no], x, y);
        espScaleSet(speedHockey_StageSprites[no], scale, scale);
    }
}
