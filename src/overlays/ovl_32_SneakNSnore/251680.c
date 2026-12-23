#include "common.h"
#include "game/mgobj.h"

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/251680", func_80106010_251680_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/251680", func_801060F0_251760_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/251680", func_80106418_251A88_SneakNSnore);

void func_80106570_251BE0_SneakNSnore(omObjData *obj) {
    MgObjWork *work = func_80027154_27D54(sizeof(MgObjWork), 0x7918);

    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    work->unk03 = 1;
    work->unk04 = 1;
    work->unk08 = 0.5f;
    work->unk0C = 10.0f;
    obj->model[0] = -1;
    obj->func = NULL;
    func_8000BF24_CB24(obj, 0.0f, -350.0f, -500.0f, 350.0f, 350.0f);
    func_8000BFF0_CBF0(obj);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/251680", func_80106628_251C98_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/251680", func_80106868_251ED8_SneakNSnore);
