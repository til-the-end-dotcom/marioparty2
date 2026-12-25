/*
 * Bends the flat shadow of a minigame player to the slope of the floor.
 */
#include "common.h"
#include "game/mgobj.h"

// Copies the model's vertices into each frame buffer.
void MgModelVtxBufCopy(s16 model) {
    HmfData *hmf;
    s16 i;

    Hu3DModelVtxBufferCopy(model);
    hmf = HmfModelData[model].hmf;
    for (i = 0; i < Hu3DBufNum; i++) {
        bcopy(hmf->vtx, hmf->vtxBuf[i], hmf->vtxNum * sizeof(Vtx));
    }
}

// Bends a flat shadow model onto a sloped floor.
void Hu3DShadowConform(s16 modelId, Vec *normal) {
    HmfModel *model = &HmfModelData[modelId];
    Vtx *vtx = model->hmf->vtxBuf[Hu3DBufNo];
    f32 d = normal->x * model->pos.x + normal->y * model->pos.y + normal->z * model->pos.z;
    f32 x;
    f32 z;
    s16 i;

    for (i = 0; i < model->hmf->vtxNum; i++, vtx++) {
        x = vtx->v.ob[0] + model->pos.x;
        z = vtx->v.ob[2] + model->pos.z;
        vtx->v.ob[1] = (d - x * normal->x - z * normal->z) / normal->y - model->pos.y + 0.5f;
    }
}
