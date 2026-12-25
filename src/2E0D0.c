/*
 * Maps made of a grid of cells (Hu3DGrid): drawing the cells in view and finding the faces near a
 * position for collision. It also has helpers for angles and
 * triangles.
 *
 * Mario Party 3: src/20A20.c.
 */
#include "common.h"
#include "types.h"
#include "game/mgobj.h"
#include "game/matrix.h"
#include "libfuncs.h"
#include "game/hmfman.h"

#define HU3D_GRID_TAG 22000 // memory of the grids

#define FACE_VTX_NUM(head) (((u16)(head) >> 14) + 2) // the top bits of the first number of a face

#define CLAMP_S16(dst, expr)          \
    {                                 \
        s32 _v = (expr);              \
                                      \
        if (_v > 0x7FFF) {            \
            _v = 0x7FFF;              \
        } else if (_v < -0x8000) {    \
            _v = -0x8000;             \
        }                             \
        dst = _v;                     \
    }

typedef struct HmfMapVtx {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} HmfMapVtx;

typedef struct HmfGridRect {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 range[2];
} HmfGridRect;

typedef struct HmfGridCell {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s16 count;
} HmfGridCell;

extern s16 Hu3DAnimGridMax;
extern s16 Hu3DGridNum;
extern s16 Hu3DGridHead;
extern s16 *Hu3DAnimFreeTbl;

void Hu3DGridMtxMake(HmfModel *model, f32 (*mf)[4]);
s32 HuPointInTriXZ(f32 x, f32 z, HmfMapVtx *tri);

f32 HuTriBoundCircle(HmfMapVtx *v, s16 a, s16 b, s16 c, f32 *outX, f32 *outZ);

// Allocate the grid table for count grids and its free list.
void Hu3DAnimInit(s16 count) {
    s32 i;

    Hu3DGridNum = 0;
    Hu3DGridTbl = HuMemAllocTag(count * sizeof(Hu3DGrid), HU3D_GRID_TAG);
    Hu3DAnimGridMax = count;
    Hu3DAnimFreeTbl = HuMemAllocTag(count * sizeof(s16), HU3D_GRID_TAG);
    for (i = 0; i < count; i++) {
        Hu3DAnimFreeTbl[i] = i + 1;
    }
    Hu3DGridHead = 0;
}

// True if the grid has as many columns as rows.
s32 Hu3DGridIsSquare(s16 grid) {
    return Hu3DGridTbl[grid].numX == Hu3DGridTbl[grid].numZ;
}

// Load the grid data stored with a model. Returns the grid number, or -1 if all slots are in use.
s16 Hu3DGridCreate(s16 model) {
    s16 id;
    u8 *p;
    u32 size;
    Hu3DGrid *grid;
    HmfGridCell *key;
    s16 *dst;
    u16 i;
    u16 j;
    u32 k;
    union {
        s32 i;
        f32 f;
    } u;

    if (Hu3DGridNum == Hu3DAnimGridMax) {
        return -1;
    }
    id = Hu3DGridHead;
    Hu3DGridHead = Hu3DAnimFreeTbl[id];
    p = (u8 *)HmfModelData[model].hmf->gridData;
    size = ((p[4] << 24) | (p[5] << 16) | (p[6] << 8) | p[7]) - 0x10;
    grid = &Hu3DGridTbl[id];
    grid->numX = (p[8] << 8) | p[9];
    grid->numZ = (p[10] << 8) | p[11];
    u.i = (p[16] << 24) | (p[17] << 16) | (p[18] << 8) | p[19];
    grid->cellW = u.f;
    u.i = (p[20] << 24) | (p[21] << 16) | (p[22] << 8) | p[23];
    grid->cellD = u.f;
    key = grid->cells = HuMemAllocTag(grid->numX * sizeof(HmfGridCell) * grid->numZ, HU3D_GRID_TAG);
    p += 0x18;
    grid->objNo = HuMemAllocTag(grid->numX * sizeof(s16) * grid->numZ, HU3D_GRID_TAG);
    grid->objNo2 = HuMemAllocTag(grid->numX * sizeof(s16) * grid->numZ, HU3D_GRID_TAG);
    grid->objNo3 = HuMemAllocTag(grid->numX * sizeof(s16) * grid->numZ, HU3D_GRID_TAG);
    for (i = 0; i < grid->numZ; i++) {
        for (j = 0; j < grid->numX; j++) {
            grid->objNo[i * grid->numX + j] = (p[0] << 8) | p[1];
            grid->objNo2[i * grid->numX + j] = (p[2] << 8) | p[3];
            grid->objNo3[i * grid->numX + j] = (p[4] << 8) | p[5];
            key->offset = (p[6] << 24) | (p[7] << 16) | (p[8] << 8) | p[9];
            key->count = (p[10] << 8) | p[11];
            p += 12;
            key++;
            size -= 12;
        }
    }
    grid->hitFaces = HuMemAllocTag(size, HU3D_GRID_TAG);
    dst = grid->hitFaces;
    for (k = 0; k < size; k += 2) {
        *dst++ = (p[0] << 8) | p[1];
        p += 2;
    }
    Hu3DGridNum++;
    return id;
}

// Bring an angle that is at most one turn out back into [0, 360).
f32 HuAngleWrap(f32 angle) {
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Normalize a vector in place. Returns 0 and leaves it alone if its length is 0.
s32 HuVecNormalizeCheck(Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 len = kmc_sqrtf(x * x + y * y + z * z);

    if (len == 0.0f) {
        return 0;
    }
    v->x /= len;
    v->y /= len;
    v->z /= len;
    return 1;
}

// Unit normal of the face through three points.
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out) {
    f32 d1x = (f32)b[0] - (f32)a[0];
    f32 d1y = (f32)b[1] - (f32)a[1];
    f32 d1z = (f32)b[2] - (f32)a[2];
    f32 d2x = (f32)c[0] - (f32)a[0];
    f32 d2y = (f32)c[1] - (f32)a[1];
    f32 d2z = (f32)c[2] - (f32)a[2];

    out->x = d1y * d2z - d1z * d2y;
    out->y = d1z * d2x - d1x * d2z;
    out->z = d1x * d2y - d1y * d2x;
    HuVecNormalizeCheck(out);
}

// Which side of the edge a-b the point (x, z) is on, seen from above (sign of the 2D cross product).
f32 HuTriSideXZ(f32 x, f32 z, s16 *a, s16 *b) {
    f32 dx1 = a[0] - x;
    f32 dz1 = a[2] - z;
    f32 dx2 = b[0] - x;
    f32 dz2 = b[2] - z;

    return -(dz1 * dx2 - dx1 * dz2);
}

// Height of a face's plane at (x, z). y is only the starting value; the result does not depend on it.
f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face) {
    Vec n;
    Vec p;
    f32 nx;
    f32 ny;
    f32 nz;
    s16 *v = verts[face[1]];

    p.x = v[0];
    p.y = v[1];
    p.z = v[2];
    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    nx = n.x;
    ny = n.y;
    nz = n.z;
    return y + (nx * (p.x - x) + ny * (p.y - y) + nz * (p.z - z)) / ny;
}

// True if (x, z) lies inside the face seen from above. False for vertical faces.
s32 HuFaceContainsXZ(f32 x, f32 z, s16 *face, s16 verts[][3]) {
    Vec n;
    s32 count;
    s32 i;
    s32 j;

    HuVecFaceNormal((s16 *)verts[face[1]], (s16 *)verts[face[2]], (s16 *)verts[face[3]], &n);
    if (n.y == 0.0f) {
        return 0;
    }
    count = FACE_VTX_NUM(face[0]);
    face++;
    if (HuTriSideXZ(x, z, verts[face[0]], verts[face[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            j = (i + 1) % count;
            if (HuTriSideXZ(x, z, verts[face[i]], verts[face[j]]) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            j = (i + 1) % count;
            if (HuTriSideXZ(x, z, verts[face[i]], verts[face[j]]) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

// Build the map's matrix from the camera, the model's position, rotation and scale, and its root transform, and write it to the next matrix buffer slot.
void Hu3DGridMtxMake(HmfModel *model, f32 (*mf)[4]) {
    f32 tmp[4][4];
    HmfHierNode *root;

    Hu3DModelAttrCur = model->attr;
    guMtxL2F(mf, &Hu3DCameraCur->mtxs[Hu3DCamBufNo].lookAtMtx);
    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
        Hu3DMtxTransApply(mf, model->pos.x, model->pos.y, model->pos.z);
    }
    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
        Hu3DMtxRotApply(mf, model->rot.x, model->rot.y, model->rot.z);
    }
    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
        Hu3DMtxScaleApply(mf, model->scale.x, model->scale.y, model->scale.z);
    }
    Hu3DMtxCat((f32(*)[4])model->mtx, mf, mf);
    root = model->hmf->hier;
    guMtxIdentF(tmp);
    // The tests of position and rotation are the wrong way round in the original: a root that is moved or turned on all
    // axes is left where it is.
    if (root->basePos.x == 0.0f || root->basePos.y == 0.0f || root->basePos.z == 0.0f) {
        Hu3DMtxTransApply(tmp, root->basePos.x, root->basePos.y, root->basePos.z);
    }
    if (root->baseRot.x == 0.0f || root->baseRot.y == 0.0f || root->baseRot.z == 0.0f) {
        Hu3DMtxRotApply(tmp, root->baseRot.x, root->baseRot.y, root->baseRot.z);
    }
    if (root->baseScale.x != 1.0f || root->baseScale.y != 1.0f || root->baseScale.z != 1.0f) {
        Hu3DMtxScaleApply(tmp, root->baseScale.x, root->baseScale.y, root->baseScale.z);
    }
    guMtxCatF(tmp, mf, mf);
    guMtxF2L(mf, &MTXBuf[MTXBufNum]);
}

// Draw the cells within range[0] columns and range[1] rows of a point offset from (x, z) by the angle.
void Hu3DGridDrawRange(HmfGridRect *cam, HmfModel *model) {
    f32 mf[4][4];
    f32 ident[4][4];
    s32 *range;
    s16 id;
    s32 x;
    s32 z;
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 idx;
    s32 n;

    range = cam->range;
    model->hmf->light = model->light;
    if (model->light != NULL) {
        HmfLightLocalExec(model->light);
    }
    id = model->gridNo;
    Hu3DGridMtxMake(model, mf);
    guMtxIdentF(ident);
    x = (Hu3DGridTbl[id].numX * Hu3DGridTbl[id].cellW / 2.0f + cam->x + model->pos.x - sindf(cam->rot) * 2.0f * Hu3DGridTbl[id].cellW) / Hu3DGridTbl[id].cellW;
    x = abs(x);
    z = (Hu3DGridTbl[id].numZ * Hu3DGridTbl[id].cellD / 2.0f + cam->z + model->pos.z - cosdf(cam->rot) * 2.0f * Hu3DGridTbl[id].cellD) / Hu3DGridTbl[id].cellD;
    z = abs(z);
    x0 = x - range[0];
    x1 = x + range[0] + 1;
    z0 = z - range[1];
    z1 = z + range[1] + 1;
    if (x0 < 0) {
        x0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    if (Hu3DGridTbl[id].numX < x1) {
        x1 = Hu3DGridTbl[id].numX;
    }
    if (Hu3DGridTbl[id].numZ < z1) {
        z1 = Hu3DGridTbl[id].numZ;
    }
    for (z = z0; z < z1; z++) {
        for (x = x0; x < x1; x++) {
            idx = z * Hu3DGridTbl[id].numX + x;
            n = Hu3DGridTbl[id].objNo[idx];
            if (n != -1) {
                Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
            }
            n = Hu3DGridTbl[id].objNo2[idx];
            if (n != -1) {
                Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
            }
            n = Hu3DGridTbl[id].objNo3[idx];
            if (n != -1) {
                Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
            }
        }
    }
    MTXBufNum++;
}

// Draw the cells that have a corner inside the triangle of the view: its tip is offset from (x, z) by dist along angle rot, and it spreads fov degrees over length len.
void Hu3DGridDrawView(HmfGridCone *cam, HmfModel *model) {
    HmfMapVtx tri[3];
    f32 mf[4][4];
    f32 ident[4][4];
    f32 *cone;
    s16 id;
    s32 i;
    s32 j;
    s32 idx;
    s32 n;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;

    cone = &cam->fov;
    model->hmf->light = model->light;
    if (model->light != NULL) {
        HmfLightLocalExec(model->light);
    }
    id = model->gridNo;
    Hu3DGridMtxMake(model, mf);
    guMtxIdentF(ident);
    x0 = Hu3DGridTbl[id].numX * Hu3DGridTbl[id].cellW / 2.0f + cam->x + sindf(cam->rot) * cone[2];
    z0 = Hu3DGridTbl[id].numZ * Hu3DGridTbl[id].cellD / 2.0f + cam->z + cosdf(cam->rot) * cone[2];
    tri[0].y = tri[1].y = tri[2].y = 0;
    CLAMP_S16(tri[0].x, Hu3DGridTbl[id].numX * Hu3DGridTbl[id].cellW / 2.0f + cam->x + sindf(cam->rot) * cone[2]);
    CLAMP_S16(tri[0].z, Hu3DGridTbl[id].numZ * Hu3DGridTbl[id].cellD / 2.0f + cam->z + cosdf(cam->rot) * cone[2]);
    CLAMP_S16(tri[1].x, tri[0].x - sindf(cone[0] / 2.0f + cam->rot) * cone[1]);
    CLAMP_S16(tri[1].z, tri[0].z - cosdf(cone[0] / 2.0f + cam->rot) * cone[1]);
    CLAMP_S16(tri[2].x, tri[0].x - sindf(cam->rot - cone[0] / 2.0f) * cone[1]);
    CLAMP_S16(tri[2].z, tri[0].z - cosdf(cam->rot - cone[0] / 2.0f) * cone[1]);
    for (i = 0; i < Hu3DGridTbl[id].numZ; i++) {
        z0 = i * Hu3DGridTbl[id].cellD + model->pos.z;
        z1 = z0 + Hu3DGridTbl[id].cellD;
        for (j = 0; j < Hu3DGridTbl[id].numX; j++) {
            idx = i * Hu3DGridTbl[id].numX + j;
            x0 = j * Hu3DGridTbl[id].cellW + model->pos.x;
            x1 = x0 + Hu3DGridTbl[id].cellW;
            n = Hu3DGridTbl[id].objNo[idx];
            if (n != -1) {
                if (HuPointInTriXZ(x0, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], ident);
                } else if (HuPointInTriXZ(x1, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], ident);
                } else if (HuPointInTriXZ(x0, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], ident);
                } else if (HuPointInTriXZ(x1, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], ident);
                }
            }
            n = Hu3DGridTbl[id].objNo2[idx];
            if (n != -1) {
                if (HuPointInTriXZ(x0, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                } else if (HuPointInTriXZ(x1, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                } else if (HuPointInTriXZ(x0, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                } else if (HuPointInTriXZ(x1, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                }
            }
            n = Hu3DGridTbl[id].objNo3[idx];
            if (n != -1) {
                if (HuPointInTriXZ(x0, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                } else if (HuPointInTriXZ(x1, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                } else if (HuPointInTriXZ(x0, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                } else if (HuPointInTriXZ(x1, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                }
            }
        }
    }
    MTXBufNum++;
}

// True if (x, z) is inside or on the triangle, seen from above.
s32 HuPointInTriXZ(f32 x, f32 z, HmfMapVtx *tri) {
    s32 i;
    s32 j;
    f32 r;

    if (HuTriSideXZ(x, z, &tri[0].x, &tri[1].x) > 0.0f) {
        for (i = 1; i < 3; i++) {
            j = (i + 1) % 3;
            r = HuTriSideXZ(x, z, &tri[i].x, &tri[j].x);
            if (r == 0.0f) {
                return 1;
            }
            if (r < 0.0f) {
                return 0;
            }
        }
        return 1;
    } else {
        for (i = 1; i < 3; i++) {
            j = (i + 1) % 3;
            r = HuTriSideXZ(x, z, &tri[i].x, &tri[j].x);
            if (r == 0.0f) {
                return 1;
            }
            if (r > 0.0f) {
                return 0;
            }
        }
        return 1;
    }
}

// Draw the cells whose center is within radius r of (x, z).
void Hu3DGridDrawCircle(HmfGridCircle *s, HmfModel *model) {
    f32 mf[4][4];
    f32 ident[4][4];
    f32 *r;
    s16 id;
    s32 x;
    s32 z;
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 idx;
    s32 n;
    f32 dz;
    f32 dx;

    r = &s->r;
    model->hmf->light = model->light;
    if (model->light != NULL) {
        HmfLightLocalExec(model->light);
    }
    id = model->gridNo;
    Hu3DGridMtxMake(model, mf);
    guMtxIdentF(ident);
    x0 = (s->x - *r + Hu3DGridTbl[id].numX * Hu3DGridTbl[id].cellW / 2.0f) / Hu3DGridTbl[id].cellW;
    x1 = (s->x + *r + Hu3DGridTbl[id].numX * Hu3DGridTbl[id].cellW / 2.0f) / Hu3DGridTbl[id].cellW;
    z0 = (s->z - *r + Hu3DGridTbl[id].numZ * Hu3DGridTbl[id].cellD / 2.0f) / Hu3DGridTbl[id].cellD;
    z1 = (s->z + *r + Hu3DGridTbl[id].numZ * Hu3DGridTbl[id].cellD / 2.0f) / Hu3DGridTbl[id].cellD;
    if (x0 < 0) {
        x0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    if (Hu3DGridTbl[id].numX < x1) {
        x1 = Hu3DGridTbl[id].numX;
    }
    if (Hu3DGridTbl[id].numZ < z1) {
        z1 = Hu3DGridTbl[id].numZ;
    }
    for (z = z0; z < z1; z++) {
        dz = z * Hu3DGridTbl[id].cellD + model->pos.z + Hu3DGridTbl[id].cellD / 2.0f - (Hu3DGridTbl[id].numZ * Hu3DGridTbl[id].cellD / 2.0f + s->z);
        for (x = x0; x < x1; x++) {
            dx = x * Hu3DGridTbl[id].cellW + model->pos.x + Hu3DGridTbl[id].cellW / 2.0f - (Hu3DGridTbl[id].numX * Hu3DGridTbl[id].cellW / 2.0f + s->x);
            if (kmc_sqrtf(dx * dx + dz * dz) < *r) {
                idx = z * Hu3DGridTbl[id].numX + x;
                n = Hu3DGridTbl[id].objNo[idx];
                if (n != -1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                }
                n = Hu3DGridTbl[id].objNo2[idx];
                if (n != -1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                }
                n = Hu3DGridTbl[id].objNo3[idx];
                if (n != -1) {
                    Hu3DObjQueue(model->hmf, n, &MTXBuf[MTXBufNum], mf);
                }
            }
        }
    }
    MTXBufNum++;
}

// Free all grid data.
void Hu3DGridKillAll(void) {
    HuMemFreeAllWithTag(HU3D_GRID_TAG);
    Hu3DAnimGridMax = 0;
    Hu3DGridNum = 0;
}

// Free one grid and return its slot to the free list.
void Hu3DGridKill(s16 gridNo) {
    Hu3DGrid *grid;

    if (Hu3DGridNum != 0) {
        grid = &Hu3DGridTbl[gridNo];
        HuMemFree(grid->cells);
        HuMemFree(grid->objNo);
        HuMemFree(grid->objNo2);
        HuMemFree(grid->objNo3);
        HuMemFree(grid->hitFaces);
        Hu3DGridNum--;
        Hu3DAnimFreeTbl[gridNo] = Hu3DGridHead;
        Hu3DGridHead = gridNo;
    }
}

// Allocate room for max faces in a hit list.
void Hu3DGridHitListInit(HmfHitList *list, u16 max) {
    list->faces = HuMemAllocTag(max * sizeof(s16 *), HU3D_GRID_TAG);
}

// Put into the list every face of the 3x3 cells around the position for which func returns true.
void Hu3DGridHitCheck(s16 model, HmfHitList *list, Hu3DAnimHitFunc func, Vec *pos) {
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 x;
    s32 z;
    s32 i;
    HmfData *hmf;
    Hu3DGrid *grid;
    HmfGridCell *cell;
    u16 *p;
    s16 **out;

    list->index = 0;
    list->count = 0;
    hmf = HmfModelData[model].hmf;
    grid = &Hu3DGridTbl[HmfModelData[model].gridNo];
    x = (grid->numX * grid->cellW / 2.0f + pos->x) / grid->cellW;
    z = (grid->numZ * grid->cellD / 2.0f + pos->z) / grid->cellD;
    x0 = x - 1;
    x1 = x + 2;
    z0 = z - 1;
    z1 = z + 2;
    x0 = (x0 < 0) ? 0 : x0;
    z0 = (z0 < 0) ? 0 : z0;
    if (grid->numX < x1) {
        x1 = grid->numX;
    }
    if (grid->numZ < z1) {
        z1 = grid->numZ;
    }
    out = list->faces;
    for (z = z0; z < z1; z++) {
        for (x = x0; x < x1; x++) {
            cell = &((HmfGridCell *)grid->cells)[z * grid->numX + x];
            if (cell->count == 0) {
                continue;
            }
            p = (u16 *)grid->hitFaces + cell->offset;
            for (i = 0; i < cell->count; i++) {
                if (func(FACE_VTX_NUM(*p), (s16 *)(p + 1), hmf->srcVtx, pos)) {
                    *out++ = (s16 *)p;
                    list->count++;
                }
                p += FACE_VTX_NUM(*p) + 1;
            }
        }
    }
}

// Face test for Hu3DGridHitCheck: true if the face's bounding circle overlaps the target circle. A quad is tested as two triangles.
s32 Hu3DGridHitCircle(u16 vertNum, s16 *face, HmfMapVtx *verts, HmfHitCircle *sphere) {
    f32 x;
    f32 z;
    f32 r;

    if (vertNum == 4) {
        r = HuTriBoundCircle(verts, face[0], face[2], face[3], &x, &z) + sphere->radius;
        x -= sphere->pos.x;
        z -= sphere->pos.z;
        if (x * x + z * z < r * r) {
            return 1;
        }
    }
    r = HuTriBoundCircle(verts, face[0], face[1], face[2], &x, &z) + sphere->radius;
    x -= sphere->pos.x;
    z -= sphere->pos.z;
    return x * x + z * z < r * r;
}

// Center of a triangle (x, z) and the distance to its farthest corner.
f32 HuTriBoundCircle(HmfMapVtx *v, s16 a, s16 b, s16 c, f32 *outX, f32 *outZ) {
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;

    *outX = (v[a].x + v[b].x + v[c].x) / 3;
    *outZ = (v[a].z + v[b].z + v[c].z) / 3;
    dx = v[a].x - *outX;
    dz = v[a].z - *outZ;
    dx2 = v[b].x - *outX;
    dz2 = v[b].z - *outZ;
    if (dx * dx + dz * dz < dx2 * dx2 + dz2 * dz2) {
        dx = dx2;
        dz = dz2;
    }
    dx2 = v[c].x - *outX;
    dz2 = v[c].z - *outZ;
    if (dx * dx + dz * dz < dx2 * dx2 + dz2 * dz2) {
        dx = dx2;
        dz = dz2;
    }
    return kmc_sqrtf(dx * dx + dz * dz);
}

// Return the next face of a hit list, or NULL at the end.
s16 *Hu3DGridHitListNext(HmfHitList *list) {
    if (list->index == list->count) {
        return NULL;
    }
    return list->faces[list->index++];
}

// Move the read position of a hit list. mode: 0 from the start, 1 from here, 2 from the end.
void Hu3DGridHitListSeek(HmfHitList *list, s32 offset, u16 whence) {
    s32 pos;

    switch (whence) {
        case 0:
            if (offset >= 0 && offset + list->index < list->count) {
                list->index = offset;
            }
            break;
        case 1:
            pos = offset + list->index;
            if (pos >= 0 && pos < list->count) {
                list->index += offset;
            }
            break;
        case 2:
            if (offset <= 0 && offset + list->index >= 0) {
                s32 last = offset + 0xFFFF; // offset - 1, since index has 16 bits

                list->index = list->count + last;
            }
            break;
    }
}

// Free a hit list's array.
void Hu3DGridHitListKill(void **list) {
    HuMemFree(*list);
}
