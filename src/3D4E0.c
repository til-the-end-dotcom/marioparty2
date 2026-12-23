#include "common.h"

void func_8003C8E0_3D4E0(s16);

extern u8 D_800FDBE0_FE7E0;

void func_8003C8E0_3D4E0(s16 model) {
    HmfData *hmf;
    s16 i;

    func_8002A00C_2AC0C(model);
    hmf = D_800FC834_FD434[model].hmf;
    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        bcopy(hmf->unk40, hmf->unk44[i], hmf->unk18 * sizeof(Vtx));
    }
}

void func_8003C984_3D584(s16 modelId, Vec *normal) {
    HmfModel *model = &D_800FC834_FD434[modelId];
    Vtx *vtx = model->hmf->unk44[D_800FDBE0_FE7E0];
    f32 d = normal->x * model->pos.x + normal->y * model->pos.y + normal->z * model->pos.z;
    f32 x;
    f32 z;
    s16 i;

    for (i = 0; i < model->hmf->unk18; i++, vtx++) {
        x = vtx->v.ob[0] + model->pos.x;
        z = vtx->v.ob[2] + model->pos.z;
        vtx->v.ob[1] = (d - x * normal->x - z * normal->z) / normal->y - model->pos.y + 0.5f;
    }
}
