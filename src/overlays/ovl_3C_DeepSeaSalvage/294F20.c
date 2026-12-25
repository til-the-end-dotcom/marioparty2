/*
 * Deep Sea Salvage: camera, random numbers, work memory, collisions with rocks and divers, and the effects (bubbles,
 * splashes).
 */
#include "common.h"
#include "types.h"
#include "math.h"
#include "game/data.h"
#include "game/malloc.h"
#include "game/mgplayer.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/deep_sea_salvage.h"

#define ROCK_NUM 2
#define HIT_MAX 256
#define WORK_MAX 256
#define ROCK_SCALE 5.0
#define ROCK_Y -180.0
#define DIVER_RADIUS 90.0f

typedef struct SalvageObjWork {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 no;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec rot;
    /* 0x24 */ Vec vel;
    /* 0x30 */ char unk30[0xC];
    /* 0x3C */ s16 unk3C[4];
    /* 0x44 */ s16 unk44[4];
    /* 0x4C */ s16 unk4C[4];
    /* 0x54 */ s16 unk54[4];
} SalvageObjWork; // sizeof 0x5C
extern Vec *deepSeaSalvage_RockPoints[ROCK_NUM]; // outlines of the rocks
extern s16 deepSeaSalvage_RockPointCount[ROCK_NUM]; // number of points of each outline
extern s16 deepSeaSalvage_WorkCount; // number of work areas
extern s16 deepSeaSalvage_EffectAnims[]; // pictures of the effects
extern omObjData *deepSeaSalvage_TreasureObj; // object with the treasure
extern SalvageEffect deepSeaSalvage_Effects[EFFECT_NUM]; // bubbles and other effects
extern SalvageObjWork *deepSeaSalvage_Works[WORK_MAX]; // all work areas
void deepSeaSalvage_CameraInit(void);
void deepSeaSalvage_WorkInit(void);
void deepSeaSalvage_WorkCreate(omObjData *obj);
void deepSeaSalvage_WorkFree(void);
u32 deepSeaSalvage_Rand(void);
u16 deepSeaSalvage_RandMax(u16 range);
void deepSeaSalvage_LimitPos(f32 *x, f32 *y, f32 *z);
void deepSeaSalvage_PushOut(f32 *x, f32 *y, f32 radius, Vec2f *hit, s16 hitNum, s16 isFloor, f32 *pushX, f32 *pushY);
s16 deepSeaSalvage_HitRocks(f32 *x, f32 *y, s16 radius, s16 isFloor, f32 *pushX, f32 *pushY);
f32 deepSeaSalvage_FloorHeight(f32 x, f32 y);
s16 deepSeaSalvage_TreasureFind(f32 x, f32 y);
void deepSeaSalvage_DiverPush(omObjData *obj, f32 velX, f32 velY);
s16 deepSeaSalvage_SprAnimLoad(s32 dirAndFile);
void deepSeaSalvage_EffectInit(void);
s16 deepSeaSalvage_EffectAdd(s16 type, f32 x, f32 y, f32 z, u16 attr);
void deepSeaSalvage_EffectEnd(s16 no);
void deepSeaSalvage_EffectMain(void);

// Sets the camera.
void deepSeaSalvage_CameraInit(void) {
    CZoom = 8000.0f;
    CRot.x = 2.92490005f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 200.0f;
    Center.z = -110.0f;
}

// Clears the list of work memory.
void deepSeaSalvage_WorkInit(void) {
    s16 i;

    deepSeaSalvage_WorkCount = 0;
    for (i = 0; i < WORK_MAX; i++) {
        deepSeaSalvage_Works[i] = NULL;
    }
}

// Gets work memory for an object. Nothing calls it.
void deepSeaSalvage_WorkCreate(omObjData *obj) {
    SalvageObjWork *work = deepSeaSalvage_Works[deepSeaSalvage_WorkCount] = HuMemMemoryAllocPerm(sizeof(SalvageObjWork));

    obj->work[0] = (u32)work >> 24;
    obj->work[1] = (u32)work >> 16;
    obj->work[2] = (u32)work >> 8;
    obj->work[3] = (u32)work;
    work->unk00 = 0;
    work->unk02 = 0;
    work->unk08 = 0;
    work->no = deepSeaSalvage_WorkCount;
    work->pos.x = work->pos.y = work->pos.z = 0.0f;
    work->rot.x = work->rot.y = work->rot.z = 0.0f;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    work->unk3C[0] = work->unk3C[1] = work->unk3C[2] = work->unk3C[3] = 0;
    work->unk44[0] = work->unk44[1] = work->unk44[2] = work->unk44[3] = 0;
    work->unk4C[0] = work->unk4C[1] = work->unk4C[2] = work->unk4C[3] = 0;
    work->unk54[0] = work->unk54[1] = work->unk54[2] = work->unk54[3] = 0;
    deepSeaSalvage_WorkCount++;
}

// Frees all work memory.
void deepSeaSalvage_WorkFree(void) {
    s16 i;

    for (i = 0; i < deepSeaSalvage_WorkCount; i++) {
        if (deepSeaSalvage_Works[i] != NULL) {
            HuMemMemoryFreePerm(deepSeaSalvage_Works[i]);
        }
    }
}

// Random number.
u32 deepSeaSalvage_Rand(void) {
    return rand16();
}

// Random number below range.
u16 deepSeaSalvage_RandMax(u16 range) {
    return (deepSeaSalvage_Rand() * range) >> 16;
}

// Keeps a position in the picture.
void deepSeaSalvage_LimitPos(f32 *x, f32 *y, f32 *z) {
    if (*x < -712.0f) {
        *x = -712.0f;
    }
    if (*x > 712.0f) {
        *x = 712.0f;
    }
    if (*y > 380.0f) {
        *y = 380.0f;
    }
    if (*y < -372.0f) {
        *y = -372.0f;
    }
}

// Pushes a circle out of the points where it touches a rock.
void deepSeaSalvage_PushOut(f32 *x, f32 *y, f32 radius, Vec2f *hit, s16 hitNum, s16 isFloor, f32 *pushX, f32 *pushY) {
    s16 i;
    f32 centerX;
    f32 centerY;
    f32 prevX;
    f32 prevY;
    f32 normalX;
    f32 normalY;
    f32 sumX;
    f32 sumY;
    f32 dist;

    if (hitNum < 2) {
        return;
    }
    centerX = centerY = 0.0f;
    for (i = 0; i < hitNum; i++) {
        centerX += hit[i].x;
        centerY += hit[i].y;
    }
    centerX /= hitNum;
    centerY /= hitNum;
    prevX = hit[0].x;
    prevY = hit[0].y;
    sumX = sumY = 0.0f;
    for (i = 0; i < hitNum - 1; i++) {
        normalX = -(hit[i + 1].y - prevY);
        normalY = hit[i + 1].x - prevX;
        if (normalX * (*x - centerX) + normalY * (*y - centerY) < 0.0) {
            normalX = -normalX;
            normalY = -normalY;
        }
        dist = sqrtf(normalX * normalX + normalY * normalY);
        if (dist != 0.0) {
            normalX /= dist;
            normalY /= dist;
            sumX += normalX;
            sumY += normalY;
        }
        prevX = hit[i + 1].x;
        prevY = hit[i + 1].y;
    }
    if (isFloor && sumY < 0.0) {
        sumX = sumX * 2.0;
        dist = sqrtf(sumX * sumX + sumY * sumY);
        sumX /= dist;
        sumY /= dist;
    }
    *pushX = sumX;
    *pushY = sumY;
    dist = sqrtf(sumX * sumX + sumY * sumY);
    if (dist != 0.0) {
        sumX /= dist;
        sumY /= dist;
        *x = centerX + sumX * radius;
        *y = centerY + sumY * radius;
    }
}

// Checks a circle against all rocks and pushes it out.
s16 deepSeaSalvage_HitRocks(f32 *x, f32 *y, s16 radius, s16 isFloor, f32 *pushX, f32 *pushY) {
    Vec2f hit[HIT_MAX];
    s16 hitNum = 0;
    s16 hitTotal = 0;
    f32 centerX = *x;
    f32 centerY = *y;
    s16 i = 0; /* set to 0 twice: the ROM copies the second 0 from hitTotal */
    s16 j;
    s8 cur;
    s8 next;
    Vec *point;
    f32 lineX;
    f32 lineY;
    f32 startX;
    f32 startY;
    f32 a;
    f32 b;
    f32 c;
    f32 disc;
    f32 near;
    f32 far;

    for (i = 0; i < ROCK_NUM; i++) {
        point = deepSeaSalvage_RockPoints[i];
        for (j = 0; j < deepSeaSalvage_RockPointCount[i]; j++) {
            cur = j;
            next = cur + 1;
            if (next >= deepSeaSalvage_RockPointCount[i]) {
                next = 0;
            }
            lineX = (point[next].x - point[cur].x) * ROCK_SCALE;
            lineY = (point[next].y - point[cur].y) * ROCK_SCALE;
            startX = point[cur].x * ROCK_SCALE - centerX;
            startY = point[cur].y * ROCK_SCALE + ROCK_Y - centerY;
            a = lineX * lineX + lineY * lineY;
            b = 2.0f * (lineX * startX + lineY * startY);
            c = -(radius * radius) + startX * startX + startY * startY;
            disc = b * b - a * 4.0 * c;
            if (disc > 0.0f) {
                disc = sqrtf(disc);
                near = (-b - disc) / (2.0f * a);
                far = (-b + disc) / (2.0f * a);
                if (near >= 0.0 && near <= 1.0) {
                    hit[hitNum].x = point[cur].x * ROCK_SCALE + near * lineX;
                    hit[hitNum].y = point[cur].y * ROCK_SCALE + ROCK_Y + near * lineY;
                    hitNum++;
                    hitTotal++;
                }
                if (far >= 0.0 && far <= 1.0) {
                    hit[hitNum].x = point[cur].x * ROCK_SCALE + far * lineX;
                    hit[hitNum].y = point[cur].y * ROCK_SCALE + ROCK_Y + far * lineY;
                    hitNum++;
                    hitTotal++;
                }
            }
        }
        if (hitNum >= 2) {
            deepSeaSalvage_PushOut(x, y, radius, hit, hitNum, isFloor, pushX, pushY);
            hitNum -= 2;
        }
    }
    return hitTotal;
}

// Height of the rock below a position.
f32 deepSeaSalvage_FloorHeight(f32 x, f32 y) {
    s16 isFound = FALSE;
    f32 floorY = -9999.0f;
    s16 i;
    s16 j;
    s8 cur;
    s8 next;
    Vec *point;
    f32 width;
    f32 height;
    f32 rate;

    for (i = 0; i < ROCK_NUM; i++) {
        point = deepSeaSalvage_RockPoints[i];
        for (j = 0; j < deepSeaSalvage_RockPointCount[i]; j++) {
            cur = j;
            next = cur + 1;
            if (next >= deepSeaSalvage_RockPointCount[i]) {
                next = 0;
            }
            if ((point[cur].x * ROCK_SCALE <= x && x < point[next].x * ROCK_SCALE) || (x < point[cur].x * ROCK_SCALE && point[next].x * ROCK_SCALE <= x)) {
                width = point[next].x - point[cur].x;
                if (width != 0.0) {
                    rate = (x - point[cur].x * ROCK_SCALE) / (width * ROCK_SCALE);
                    height = point[cur].y * ROCK_SCALE + ROCK_Y + rate * (point[next].y - point[cur].y) * ROCK_SCALE;
                    if ((width >= 0.0f) & (height <= y) && height > floorY) {
                        floorY = height;
                        isFound = TRUE;
                    }
                }
            }
        }
    }
    if (isFound) {
        return floorY;
    }
    return -372.0f;
}

// Finds a treasure near a position; returns its number or -1.
s16 deepSeaSalvage_TreasureFind(f32 x, f32 y) {
    TreasureWork *work = GET_WORK(deepSeaSalvage_TreasureObj, TreasureWork);
    s16 i;
    f32 distX;
    f32 distY;

    for (i = 0; i < TREASURE_NUM; i++, work++) {
        if (work->flags < 0 && work->taken == 0) {
            distX = work->pos.x - x;
            distY = work->pos.y - y;
            if (distX * distX + distY * distY < 7400.0f) {
                return i;
            }
        }
    }
    return -1;
}

// Pushes a diver out of the others.
void deepSeaSalvage_DiverPush(omObjData *obj, f32 velX, f32 velY) {
    DiverWork *work = GET_WORK(obj, DiverWork);
    DiverWork *other;
    s16 i;
    f32 distX;
    f32 distY;
    f32 dist;
    f32 radius = DIVER_RADIUS;
    f32 otherRadius;
    f32 posX;
    f32 posY;

    for (i = 0; i < MAX_PLAYERS; i++) {
        other = GET_WORK(MgPlayerObjs[i], DiverWork);
        if (obj == MgPlayerObjs[i]) {
            continue;
        }
        distX = other->pos.x - work->pos.x;
        distY = other->pos.y - work->pos.y;
        otherRadius = DIVER_RADIUS;
        dist = sqrtf(distX * distX + distY * distY);
        if (dist < radius + otherRadius) {
            if (dist != 0.0) {
                distX /= dist;
                distY /= dist;
            }
            posX = work->pos.x - distX * (radius + otherRadius - dist);
            posY = work->pos.y - distY * (radius + otherRadius - dist);
            work->pos.x = posX;
            work->pos.y = posY;
        }
    }
}

// Loads a picture file.
s16 deepSeaSalvage_SprAnimLoad(s32 dirAndFile) {
    void *data = DataRead(dirAndFile);
    u8 anim = SprAnimRead(data);

    DataClose(data);
    return anim;
}

// Creates the sprites of the effects.
void deepSeaSalvage_EffectInit(void) {
    s16 i;
    s16 group;

    deepSeaSalvage_EffectAnims[0] = deepSeaSalvage_SprAnimLoad(0x4C000F);
    deepSeaSalvage_EffectAnims[4] = deepSeaSalvage_SprAnimLoad(0x4C0010);
    deepSeaSalvage_EffectAnims[3] = deepSeaSalvage_SprAnimLoad(0x4C000D);
    group = SprCreate(1, 0);
    SprAnimSet(group, 0, deepSeaSalvage_EffectAnims[3], 0);
    SprAttrSet(group, 0, HUSPR_ATTR_BACK);
    SprPosSet(group, 0, 160, 120);
    SprScaleSet(group, 0, 1.0f, 1.0f);
    for (i = 0; i < EFFECT_NUM; i++) {
        deepSeaSalvage_Effects[i].flags = 0;
        deepSeaSalvage_Effects[i].type = 0;
        deepSeaSalvage_Effects[i].group = SprCreate(1, 0);
        SprAttrReset(deepSeaSalvage_Effects[i].group, 0, -1);
        SprAttrSet(deepSeaSalvage_Effects[i].group, 0, HUSPR_ATTR_BACK | HUSPR_ATTR_DISPOFF);
        deepSeaSalvage_Effects[i].unk06 = 0;
        deepSeaSalvage_Effects[i].pos.x = 0.0f;
        deepSeaSalvage_Effects[i].pos.y = 0.0f;
        deepSeaSalvage_Effects[i].pos.z = 0.0f;
        deepSeaSalvage_Effects[i].work[0] = deepSeaSalvage_Effects[i].work[1] = deepSeaSalvage_Effects[i].work[2] = deepSeaSalvage_Effects[i].work[3] = 0;
        deepSeaSalvage_Effects[i].unk24[0] = deepSeaSalvage_Effects[i].unk24[1] = deepSeaSalvage_Effects[i].unk24[2] = deepSeaSalvage_Effects[i].unk24[3] = 0;
    }
}

// Starts an effect; returns its number or -1.
s16 deepSeaSalvage_EffectAdd(s16 type, f32 x, f32 y, f32 z, u16 attr) {
    s16 i;

    for (i = 0; i < EFFECT_NUM; i++) {
        if (deepSeaSalvage_Effects[i].flags == 0) {
            deepSeaSalvage_Effects[i].flags = 1;
            deepSeaSalvage_Effects[i].type = type;
            deepSeaSalvage_Effects[i].unk06 = attr;
            deepSeaSalvage_Effects[i].pos.x = x;
            deepSeaSalvage_Effects[i].pos.y = y;
            deepSeaSalvage_Effects[i].pos.z = z;
            deepSeaSalvage_Effects[i].scaleX = 1.0f;
            deepSeaSalvage_Effects[i].scaleY = 1.0f;
            if (deepSeaSalvage_Effects[i].group >= 0) {
                HuSprAlphaSet(deepSeaSalvage_Effects[i].group, 0, 0x100);
                SprAttrReset(deepSeaSalvage_Effects[i].group, 0, 0xFFFF);
                SprAttrSet(deepSeaSalvage_Effects[i].group, 0, HUSPR_ATTR_XLU);
                SprScaleSet(deepSeaSalvage_Effects[i].group, 0, 1.0f, 1.0f);
                HuSprAnmModeSet(deepSeaSalvage_Effects[i].group, 0, HUSPR_ANM_FRAMES);
                SprPrioSet(deepSeaSalvage_Effects[i].group, 0, 0x8000);
            }
            deepSeaSalvage_Effects[i].work[0] = deepSeaSalvage_Effects[i].work[1] = deepSeaSalvage_Effects[i].work[2] = deepSeaSalvage_Effects[i].work[3] = 0;
            deepSeaSalvage_Effects[i].unk24[0] = deepSeaSalvage_Effects[i].unk24[1] = deepSeaSalvage_Effects[i].unk24[2] = deepSeaSalvage_Effects[i].unk24[3] = 0;
            return i;
        }
    }
    return -1;
}

// Ends an effect.
void deepSeaSalvage_EffectEnd(s16 no) {
    deepSeaSalvage_Effects[no].flags = 0;
    if (deepSeaSalvage_Effects[no].group >= 0) {
        SprAttrSet(deepSeaSalvage_Effects[no].group, 0, HUSPR_ATTR_DISPOFF);
    }
}

// Runs all effects.
void deepSeaSalvage_EffectMain(void) {
    s16 i;

    omOutView(NULL);
    for (i = 0; i < EFFECT_NUM; i++) {
        if (deepSeaSalvage_Effects[i].flags == 0) {
            continue;
        }
        switch (deepSeaSalvage_Effects[i].type) {
            case 0:
                deepSeaSalvage_EffectBubble(i);
                break;
            case 1:
                deepSeaSalvage_EffectSplash(i);
                break;
        }
        if (deepSeaSalvage_Effects[i].flags != 0 && deepSeaSalvage_Effects[i].group >= 0) {
            HuSprGet(deepSeaSalvage_Effects[i].group, 0);
            if ((s8)deepSeaSalvage_Effects[i].flags < 0) {
                SprPos3DSet(deepSeaSalvage_Effects[i].group, 0, 0, deepSeaSalvage_Effects[i].pos.x, deepSeaSalvage_Effects[i].pos.y, deepSeaSalvage_Effects[i].pos.z);
            } else {
                SprPosPerspectiveSet(deepSeaSalvage_Effects[i].group, 0, 0, deepSeaSalvage_Effects[i].pos.x, deepSeaSalvage_Effects[i].pos.y, deepSeaSalvage_Effects[i].pos.z);
            }
        }
    }
}
