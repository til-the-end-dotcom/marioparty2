#include "common.h"

void func_8003C8E0_3D4E0(s16);

void func_8003C8E0_3D4E0(s16 model) {
    HmfData *hmf;
    s16 i;

    func_8002A00C_2AC0C(model);
    hmf = D_800FC834_FD434[model].hmf;
    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        bcopy(hmf->unk40, hmf->unk44[i], hmf->unk18 * sizeof(Vtx));
    }
}

INCLUDE_ASM("asm/nonmatchings/3D4E0", func_8003C984_3D584);
