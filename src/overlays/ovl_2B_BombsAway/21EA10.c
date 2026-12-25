/*
 * Bombs Away: helpers.
 * Finds parts of models by name and changes their form, vectors, angles and matrices, places on the screen, and sounds
 * from the side.
 */
#include "common.h"
#include "types.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "overlays/ovl_2B.h"
#include "libfuncs.h"

extern f32 bombsAway_ViewMtx[4][4];
extern f32 bombsAway_ViewScale;
s16 bombsAway_PartFind(HmfData *hmf, char *name);
HmfNodeData *bombsAway_NodeFind(HmfData *hmf, s16 objNo, s32 entryNo);
HmfNodeData *bombsAway_NodeFindName(s16 model, char *name);
void bombsAway_ScreenPosGet(Vec *pos, Vec *out);
int strcmp(const char *,const char *);

/* find a part of a model by its name */
s16 bombsAway_PartFind(HmfData *hmf, char *name) {
    HmfObjData *part = hmf->objs;
    s32 i;

    for (i = 0; i < hmf->objNum; i++, part++) {
        if (strcmp(part->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Finds the node that holds a part.
HmfNodeData *bombsAway_NodeFind(HmfData *hmf, s16 objNo, s32 entryNo) {
    HmfNodeData *entry = &hmf->nodes[entryNo & 0x7FFF];
    HmfNodeData *found;
    s16 child;
    s32 i;

    if (entry == (HmfNodeData *)-1) {
        return NULL;
    }
    for (i = 0; i < entry->childNum; i++) {
        child = entry->children[i];
        if (child & 0x8000) {
            if (child != -1) {
                found = bombsAway_NodeFind(hmf, objNo, child & 0x7FFF);
                if (found != NULL) {
                    return found;
                }
            }
        } else if (child == objNo) {
            return entry;
        }
    }
    return NULL;
}

// Finds the node of a part by its name.
HmfNodeData *bombsAway_NodeFindName(s16 model, char *name) {
    HmfData *hmf = HmfModelData[model].hmf;
    HmfNodeData *entry;
    s16 partNo = bombsAway_PartFind(hmf, name);

    if (partNo < 0) {
        return NULL;
    }
    entry = bombsAway_NodeFind(hmf, partNo, 0);
    if (entry == NULL) {
        return NULL;
    }
    return entry;
}

// Rotation of a node of a model.
Vec *bombsAway_NodeRotGet(s16 model, char *name) {
    HmfNodeData *entry = bombsAway_NodeFindName(model, name);

    if (entry == NULL) {
        return NULL;
    }
    return &entry->rot;
}

// Scale of a node of a model.
Vec *bombsAway_NodeScaleGet(s16 model, char *name) {
    HmfNodeData *entry = bombsAway_NodeFindName(model, name);

    if (entry == NULL) {
        return NULL;
    }
    return &entry->scale;
}

/* give a model a shape between those of two other models */
void bombsAway_ModelMorph(s16 model, s16 modelA, s16 modelB, f32 rate) {
    HmfData *hmf = HmfModelData[model].hmf;
    void *verts = hmf->vtx;

    hmf->vtx = HmfModelData[modelA].hmf->vtx;
    Hu3DModelVtxBlend(model, modelB, rate);
    HmfModelData[model].hmf->vtx = verts;
}

// Moves a point with a matrix.
void bombsAway_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

// Makes the length of a vector 1.
void bombsAway_VecNormalize(f32 *vec) {
    f32 length = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];

    length = sqrtf(length);
    if (length != 0.0f) {
        length = 1.0 / length;
        vec[0] = length * vec[0];
        vec[1] = length * vec[1];
        vec[2] = length * vec[2];
    }
}

// Direction of a vector from 0 to 360.
f32 bombsAway_Atan2Deg(f32 x, f32 y) {
    f32 angle = atan2df(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

// Angles that point into a direction.
void bombsAway_DirToAngles(f32 *dir, f32 *out) {
    f32 xz = sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);

    *out++ = bombsAway_Atan2Deg(xz, -dir[1]);
    *out++ = bombsAway_Atan2Deg(dir[2], dir[0]);
    *out = 0.0f;
}

/* the angles of a rotation matrix */
void bombsAway_MtxToRot(f32 m[4][4], f32 *rot) {
    f32 sinY;
    f32 cosY;
    f64 square;

    rot[0] = bombsAway_Atan2Deg(m[2][2], m[1][2]);
    rot[2] = bombsAway_Atan2Deg(m[0][0], m[0][1]);
    sinY = -m[0][2];
    square = 1.0 - sinY * sinY;
    if (square < 0.0) {
        square = -square;
    }
    cosY = sqrtf(square);
    if (rot[0] > 90.0 && rot[0] < 270.0 && rot[2] > 90.0 && rot[2] < 270.0) {
        rot[0] += 180.0;
        if (rot[0] >= 360.0) {
            rot[0] -= 360.0;
        }
        rot[2] += 180.0;
        if (rot[2] >= 360.0) {
            rot[2] -= 360.0;
        }
        cosY = -cosY;
    }
    rot[1] = bombsAway_Atan2Deg(cosY, sinY);
}

// Keeps the matrix of the camera.
void bombsAway_ViewMtxSet(s16 cameraNo) {
    HuCamera *camera = &gCameraList[cameraNo];

    HuMtxLookAtF(bombsAway_ViewMtx, camera->pos.x, camera->pos.y, camera->pos.z,
                  camera->at.x, camera->at.y, camera->at.z,
                  camera->up.x, camera->up.y, camera->up.z);
    bombsAway_ViewScale = sindf(camera->fov * 0.5) / cosdf(camera->fov * 0.5);
}

/* where a position is seen on the screen, from -1 to 1 */
void bombsAway_ScreenPosGet(Vec *pos, Vec *out) {
    Vec view;
    f32 depth;

    bombsAway_MtxVecApply(bombsAway_ViewMtx, pos->x, pos->y, pos->z, &view.x);
    depth = view.z * bombsAway_ViewScale;
    if (depth < 0.0f) {
        depth = -depth;
    }
    out->x = view.x * 0.75 / depth;
    out->y = -view.y / depth;
    out->z = 400.0 / depth;
}

/* let a sound come from the side where its position is seen */
void bombsAway_SoundPan(s16 seNo, Vec *pos) {
    Vec screen;
    f32 pan;

    bombsAway_ScreenPosGet(pos, &screen);
    pan = screen.x * 32.0f;
    if (pan < -32.0f) {
        pan = -32.0f;
    } else if (pan > 32.0f) {
        pan = 32.0f;
    }
    HuAudFXPanSet(seNo, (s16)((s32)pan + 0x40));
}
