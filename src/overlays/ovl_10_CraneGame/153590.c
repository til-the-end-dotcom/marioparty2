/*
 * Crane Game: collision.
 * Finds what a moving ball or face touches in the models, with matrices, cut polygons and the highest point below a
 * place.
 */
#include "common.h"
#include "types.h"
#include "variables.h"
#include "math.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "overlays/ovl_10.h"
#include "game/matrix.h"
#include "libfuncs.h"

#define MODEL_MAX 64
#define CLIP_VTX_MAX 16

typedef struct HitVec {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} HitVec; // sizeof 0x6

/* a triangle or a square, with the plane that it lies in */
typedef struct HitFace {
    /* 0x00 */ Vec normal;
    /* 0x0C */ f32 dist;
    /* 0x10 */ s16 vtx[4];
    /* 0x18 */ s16 axis;
} HitFace; // sizeof 0x1C

typedef struct HitPart {
    /* 0x00 */ s16 faceNum;
    /* 0x02 */ s16 radius;
    /* 0x04 */ f32 mtx[4][4];
    /* 0x44 */ HitFace *face;
} HitPart; // sizeof 0x48

typedef struct HitModel {
    /* 0x00 */ s16 modelNo;
    /* 0x02 */ u8 wait;
    /* 0x03 */ u8 partNum;
    /* 0x04 */ HitPart *part;
    /* 0x08 */ HitVec *vtx;
} HitModel; // sizeof 0xC

extern s16 craneGame_HitSprite;
extern HitModel craneGame_HitModels[MODEL_MAX];
extern s16 craneGame_HitModelNum;
extern HitVec *craneGame_HitVtx;
extern f32 craneGame_HitRate; // how far a move gets before it hits a face

void craneGame_HitUpdate(Gfx **gfx, s32 camera, s32);
void craneGame_HitModelInit(HitModel *hit, s16 modelNo);
void craneGame_HitFaceInit(HitVec *vtx, HitFace *face, HmfObjFace *src, s16 faceNum);
void craneGame_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);
s32 craneGame_HitBall(f32 *pos, f32 *move, f32 radius);
void craneGame_HitFace(HitFace *face, s16 faceNum, f32 *pos, f32 *move);
void craneGame_MtxTransApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ, f32 *outW);
s32 craneGame_PolygonCut(f32 minX, f32 minZ, f32 maxX, f32 maxZ, s32 num, Vec *points);

// Starts the list of models that things can fall onto.
void craneGame_HitInit(void) {
    craneGame_HitModelNum = 0;
    craneGame_HitSprite = Hu3DHookFuncCreate(0, craneGame_HitUpdate, 2);
}

// Frees the list of models that things can fall onto.
void craneGame_HitKill(void) {
    HitPart *part;
    s32 i;
    s32 j;

    if (craneGame_HitModelNum != 0) {
        for (i = 0; i < craneGame_HitModelNum; i++) {
            part = craneGame_HitModels[i].part;
            for (j = 0; j < craneGame_HitModels[i].partNum; j++) {
                HuMemMemoryFreePerm(part->face);
                part++;
            }
            HuMemMemoryFreePerm(craneGame_HitModels[i].part);
            HuMemMemoryFreePerm(craneGame_HitModels[i].vtx);
        }
    }
    craneGame_HitModelNum = 0;
    Hu3DModelKill(craneGame_HitSprite);
}

/* adds a model that things can fall onto */
void craneGame_HitAdd(s16 modelNo) {
    craneGame_HitModelInit(&craneGame_HitModels[craneGame_HitModelNum], modelNo);
    craneGame_HitModelNum++;
}

/* keeps the matrices that turn a place in the world into one in a part of a model */
void craneGame_HitUpdate(Gfx **gfx, s32 camera, s32 layer) {
    f32 mtx[4][4];
    f32 workMtx[4][4];
    f32 viewMtx[4][4];
    HitModel *hit;
    HitPart *part;
    HmfModel *model;
    HmfData *hmf;
    HmfObjData *mesh;
    s32 i;
    s32 j;

    HuMtxL2F(mtx, &((HuCamMtxs *)camera)->lookAtMtx);
    HuMtxTransF(workMtx, -mtx[3][0], -mtx[3][1], -mtx[3][2]);
    Hu3DMtxInverse33(mtx, viewMtx);
    HuMtxCatF(workMtx, viewMtx, viewMtx);
    for (i = 0; i < craneGame_HitModelNum; i++) {
        hit = &craneGame_HitModels[i];
        model = &HmfModelData[hit->modelNo];
        if (model->hmf != NULL && !(model->attr & HU3D_ATTR_DISPOFF)) {
            hmf = model->hmf;
            if (hit->wait != 0) {
                hit->wait--;
            }
            for (j = 0; j < (hmf->objNum & 0x3F); j++) {
                mesh = &hmf->objs[j];
                part = &hit->part[j];
                HuMtxL2F(mtx, Hu3DSortEntryTbl[Hu3DSortList[hmf->sortNo][mesh->sortNo].idx].mtx);
                HuMtxCatF(mtx, viewMtx, mtx);
                Hu3DMtxInverse33(mtx, workMtx);
                HuMtxTransF(mtx, -mtx[3][0], -mtx[3][1], -mtx[3][2]);
                HuMtxCatF(mtx, workMtx, part->mtx);
            }
        }
    }
}

// Makes the data of one model.
void craneGame_HitModelInit(HitModel *hit, s16 modelNo) {
    HmfData *hmf = HmfModelData[modelNo].hmf;
    HmfObjData *mesh;
    HitPart *part;
    s32 i;

    hit->modelNo = modelNo;
    hit->wait = 4;
    i = hmf->srcVtxNum;
    i *= sizeof(HitVec);
    hit->vtx = HuMemMemoryAllocPerm(i);
    bcopy(hmf->srcVtx, hit->vtx, i);
    hit->partNum = hmf->objNum;
    i = hit->partNum;
    hit->part = HuMemMemoryAllocPerm(i * sizeof(HitPart));
    for (i = 0; i < hmf->objNum; i++) {
        mesh = &hmf->objs[i];
        part = &hit->part[i];
        part->radius = sqrtf(mesh->maxX * mesh->maxX + mesh->maxY * mesh->maxY + mesh->maxZ * mesh->maxZ);
        part->faceNum = mesh->faceNum;
        part->face = HuMemMemoryAllocPerm(part->faceNum * sizeof(HitFace));
        craneGame_HitFaceInit(hit->vtx, part->face, mesh->faces, part->faceNum);
    }
}

/* works out the plane of each face */
void craneGame_HitFaceInit(HitVec *vtx, HitFace *face, HmfObjFace *src, s16 faceNum) {
    Vec pos;
    Vec a;
    Vec b;
    f32 scale;
    s32 i;
    s32 j;

    for (i = 0; i < faceNum; i++, src++) {
        for (j = 0; j < 4; j++) {
            face->vtx[j] = src->vtxNo[j];
        }
        if ((src->vtxNum & 7) < 4) {
            face->vtx[3] = -1;
        }
        pos.x = vtx[face->vtx[1]].x;
        a.x = vtx[face->vtx[0]].x - pos.x;
        b.x = vtx[face->vtx[2]].x - pos.x;
        pos.y = vtx[face->vtx[1]].y;
        a.y = vtx[face->vtx[0]].y - pos.y;
        b.y = vtx[face->vtx[2]].y - pos.y;
        pos.z = vtx[face->vtx[1]].z;
        a.z = vtx[face->vtx[0]].z - pos.z;
        b.z = vtx[face->vtx[2]].z - pos.z;
        face->normal.x = a.y * b.z - a.z * b.y;
        face->normal.y = a.z * b.x - a.x * b.z;
        face->normal.z = a.x * b.y - a.y * b.x;
        scale = 1.0 / sqrtf(face->normal.x * face->normal.x + face->normal.y * face->normal.y + face->normal.z * face->normal.z);
        face->normal.x = scale * face->normal.x;
        face->normal.y = scale * face->normal.y;
        face->normal.z = scale * face->normal.z;
        face->dist = -(pos.x * face->normal.x + pos.y * face->normal.y + pos.z * face->normal.z);
        if (ABS(face->normal.x) >= ABS(face->normal.y)) {
            face->axis = ABS(face->normal.x) >= ABS(face->normal.z) ? 0 : 2;
        } else {
            face->axis = ABS(face->normal.y) >= ABS(face->normal.z) ? 1 : 2;
        }
        face++;
    }
}

// A place times a matrix.
void craneGame_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

/* moves a point until it hits a model (but not the model "except"); returns whether it did */
s32 craneGame_HitMove(f32 *pos, f32 x, f32 y, f32 z, s16 except) {
    Vec end;
    Vec start;
    Vec move;
    HitPart *part;
    s32 result;
    s32 i;
    s32 j;

    craneGame_HitRate = 1.1f;
    end.x = x + pos[0];
    end.y = y + pos[1];
    end.z = z + pos[2];
    for (i = 0; i < craneGame_HitModelNum; i++) {
        if (craneGame_HitModels[i].modelNo != except && craneGame_HitModels[i].wait == 0) {
            craneGame_HitVtx = craneGame_HitModels[i].vtx;
            part = craneGame_HitModels[i].part;
            for (j = 0; j < craneGame_HitModels[i].partNum; j++, part++) {
                craneGame_MtxVecApply(part->mtx, pos[0], pos[1], pos[2], &start.x);
                craneGame_MtxVecApply(part->mtx, end.x, end.y, end.z, &move.x);
                move.x -= start.x;
                move.y -= start.y;
                move.z -= start.z;
                if (craneGame_HitBall(&start.x, &move.x, part->radius) != 0) {
                    craneGame_HitFace(part->face, part->faceNum, &start.x, &move.x);
                }
            }
        }
    }
    result = 0;
    if (craneGame_HitRate < 0.0 || craneGame_HitRate > 1.0) {
        craneGame_HitRate = 1.0f;
    } else {
        result = 1;
    }
    pos[0] = x * craneGame_HitRate + pos[0];
    pos[1] = y * craneGame_HitRate + pos[1];
    pos[2] = z * craneGame_HitRate + pos[2];
    return result;
}

/* returns whether a movement goes through a ball around the origin */
s32 craneGame_HitBall(f32 *pos, f32 *move, f32 radius) {
    f32 length = move[0] * move[0] + move[1] * move[1] + move[2] * move[2];
    f32 rate = -length;
    f32 range;
    f32 x;
    f32 y;
    f32 z;

    rate = (pos[0] * move[0] + pos[1] * move[1] + pos[2] * move[2]) / rate;
    range = radius / sqrtf(length);
    if (rate + range < 0.0 || rate - range > 1.0) {
        return 0;
    }
    x = rate * move[0] + pos[0];
    y = rate * move[1] + pos[1];
    z = rate * move[2] + pos[2];
    if (x * x + y * y + z * z >= radius * radius) {
        return 0;
    }
    return 1;
}

/* finds the first of the faces that a movement goes through */
void craneGame_HitFace(HitFace *face, s16 faceNum, f32 *pos, f32 *move) {
    f32 posX = pos[0];
    f32 posY = pos[1];
    f32 posZ = pos[2];
    f32 moveX = move[0];
    f32 moveY = move[1];
    f32 moveZ = move[2];
    f32 rate;
    HitVec *prev;
    HitVec *next;
    s16 x;
    s16 y;
    s16 z;
    s32 num = faceNum;
    s32 vtxNum;
    s32 sign;
    s32 side;
    s32 i;
    s32 j;

    for (i = 0; i < num; i++, face++) {
        rate = moveX * face->normal.x + moveY * face->normal.y + moveZ * face->normal.z;
        if (rate == 0.0) {
            continue;
        }
        rate = -(posX * face->normal.x + posY * face->normal.y + posZ * face->normal.z + face->dist) / rate;
        if (rate < 0.0 || rate >= craneGame_HitRate) {
            continue;
        }
        x = posX + rate * moveX;
        y = posY + rate * moveY;
        z = posZ + rate * moveZ;
        if (face->vtx[3] >= 0) {
            next = &craneGame_HitVtx[face->vtx[3]];
            vtxNum = 4;
        } else {
            next = &craneGame_HitVtx[face->vtx[2]];
            vtxNum = 3;
        }
        switch (face->axis) {
        case 0:
            sign = face->normal.x >= 0.0f ? 1 : -1;
            for (j = 0; j < vtxNum; j++) {
                prev = next;
                next = &craneGame_HitVtx[face->vtx[j]];
                side = (y - prev->y) * (next->z - prev->z) - (z - prev->z) * (next->y - prev->y);
                if (side != 0 && (sign ^ side) < 0) {
                    break;
                }
            }
            break;
        case 1:
            sign = face->normal.y >= 0.0f ? 1 : -1;
            for (j = 0; j < vtxNum; j++) {
                prev = next;
                next = &craneGame_HitVtx[face->vtx[j]];
                side = (z - prev->z) * (next->x - prev->x) - (x - prev->x) * (next->z - prev->z);
                if (side != 0 && (sign ^ side) < 0) {
                    break;
                }
            }
            break;
        case 2:
            sign = face->normal.z >= 0.0f ? 1 : -1;
            for (j = 0; j < vtxNum; j++) {
                prev = next;
                next = &craneGame_HitVtx[face->vtx[j]];
                side = (x - prev->x) * (next->y - prev->y) - (y - prev->y) * (next->x - prev->x);
                if (side != 0 && (sign ^ side) < 0) {
                    break;
                }
            }
            break;
        default:
            osSyncPrintf("Normal Error!\n");
            continue;
        }
        if (j >= vtxNum) {
            craneGame_HitRate = rate;
        }
    }
}

// A place times a matrix, with the fourth value.
void craneGame_MtxTransApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ, f32 *outW) {
    *outX = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *outY = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *outZ = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
    *outW = x * m[0][3] + y * m[1][3] + z * m[2][3] + m[3][3];
}

/* cuts a polygon off at the sides of a rectangle; returns how many corners are left */
s32 craneGame_PolygonCut(f32 minX, f32 minZ, f32 maxX, f32 maxZ, s32 num, Vec *points) {
    Vec work[CLIP_VTX_MAX];
    Vec start;
    Vec end;
    s32 inside = 0;
    f32 rate = 0.0f;
    f32 diffX;
    f32 diffZ;
    s32 visible;
    s32 side;
    s32 last;
    s32 next;
    s32 count;
    s32 i;

    for (side = 0; side < 4; side++) {
        for (i = 0; i < num; i++) {
            work[i].x = points[i].x;
            work[i].y = points[i].y;
            work[i].z = points[i].z;
        }
        last = -1;
        count = 0;
        for (i = 0; i < num; i++) {
            next = i + 1;
            next = next < num ? next : 0;
            switch (side) {
            case 0:
                diffZ = work[next].z - work[i].z;
                rate = diffZ != 0.0f ? (minZ - work[i].z) / diffZ : -1.0f;
                inside = work[i].z >= minZ;
                break;
            case 1:
                diffZ = work[next].z - work[i].z;
                rate = diffZ != 0.0f ? (maxZ - work[i].z) / diffZ : -1.0f;
                inside = work[i].z < maxZ;
                break;
            case 2:
                diffX = work[next].x - work[i].x;
                rate = diffX != 0.0f ? (minX - work[i].x) / diffX : -1.0f;
                inside = work[i].x >= minX;
                break;
            case 3:
                diffX = work[next].x - work[i].x;
                rate = diffX != 0.0f ? (maxX - work[i].x) / diffX : -1.0f;
                inside = work[i].x < maxX;
                break;
            }
            visible = 0;
            if (rate >= 0.0f && rate < 1.0f) {
                if (inside) {
                    start.x = work[i].x;
                    start.y = work[i].y;
                    start.z = work[i].z;
                    end.x = work[i].x + rate * (work[next].x - work[i].x);
                    end.y = work[i].y + rate * (work[next].y - work[i].y);
                    end.z = work[i].z + rate * (work[next].z - work[i].z);
                } else {
                    start.x = work[i].x + rate * (work[next].x - work[i].x);
                    start.y = work[i].y + rate * (work[next].y - work[i].y);
                    start.z = work[i].z + rate * (work[next].z - work[i].z);
                    end.x = work[next].x;
                    end.y = work[next].y;
                    end.z = work[next].z;
                }
                visible = 1;
            } else if (inside) {
                start.x = work[i].x;
                start.y = work[i].y;
                start.z = work[i].z;
                end.x = work[next].x;
                end.y = work[next].y;
                end.z = work[next].z;
                visible = 1;
            }
            if (visible) {
                if (last < 0 || start.x != points[last].x || start.y != points[last].y || start.z != points[last].z) {
                    points[count].x = start.x;
                    points[count].y = start.y;
                    points[count].z = start.z;
                    count++;
                }
                points[count].x = end.x;
                points[count].y = end.y;
                points[count].z = end.z;
                last = count;
                count++;
            }
        }
        num = count;
        if (count == 0) {
            return 0;
        }
    }
    return count;
}

/* returns the height of the highest point of the models in a rectangle */
f32 craneGame_HighestGet(f32 minX, f32 minZ, f32 maxX, f32 maxZ) {
    f32 mtx[4][4];
    f32 transMtx[4][4];
    f32 viewMtx[4][4];
    Vec points[CLIP_VTX_MAX];
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    HuCamera *camera = gCameraList;
    f32 height = 0.0f;
    HmfModel *model;
    HmfData *hmf;
    HmfObjData *mesh;
    HmfObjFace *face;
    HitVec *vtx;
    s32 no;
    s32 num;
    s32 i;
    s32 j;
    s32 k;
    s32 l;

    no = Hu3DBufNo - 1;
    if (no < 0) {
        no = Hu3DBufNum - 1;
    }
    HuMtxL2F(mtx, &camera->mtxs[no].lookAtMtx);
    HuMtxTransF(transMtx, -mtx[3][0], -mtx[3][1], -mtx[3][2]);
    Hu3DMtxInverse33(mtx, viewMtx);
    HuMtxCatF(transMtx, viewMtx, viewMtx);
    for (i = 0; i < craneGame_HitModelNum; i++) {
        model = &HmfModelData[craneGame_HitModels[i].modelNo];
        if (model->hmf != NULL && !(model->attr & HU3D_ATTR_DISPOFF)) {
            hmf = model->hmf;
            for (j = 0; j < (hmf->objNum & 0x3F); j++) {
                mesh = &hmf->objs[j];
                HuMtxL2F(mtx, Hu3DSortEntryTbl[Hu3DSortList[hmf->sortNo][mesh->sortNo].idx].mtx);
                HuMtxCatF(mtx, viewMtx, mtx);
                for (k = 0; k < mesh->faceNum; k++) {
                    face = &mesh->faces[k];
                    num = 0;
                    if ((face->vtxNum & 0x7F) == 0) {
                        continue;
                    }
                    for (l = 0; l < (face->vtxNum & 0x7F); l++) {
                        vtx = &((HitVec *)hmf->srcVtx)[face->vtxNo[l]];
                        craneGame_MtxTransApply(mtx, vtx->x, vtx->y, vtx->z, &x, &y, &z, &w);
                        points[num].x = x;
                        points[num].y = y;
                        points[num].z = z;
                        num++;
                    }
                    num = craneGame_PolygonCut(minX, minZ, maxX, maxZ, num, points);
                    if (num > 2) {
                        for (l = 0; l < num; l++) {
                            if (height < points[l].y) {
                                height = points[l].y;
                            }
                        }
                    }
                }
            }
        }
    }
    return height;
}
