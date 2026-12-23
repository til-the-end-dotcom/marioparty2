#include "common.h"
#include "game/mgobj.h"
#include "types.h"

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/265540", func_8010E440_265540_ChanceTime);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_34_ChanceTime/265540", func_8010E668_265768_ChanceTime);

void func_8010E71C_26581C_ChanceTime(omObjData *obj) {
    MgObjWork *work = func_80027154_27D54(sizeof(MgObjWork), 0x7918);

    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    work->unk03 = 1;
    work->unk04 = 1;
    work->unk08 = 0.5f;
    func_8000BF24_CB24(obj, 10.0f, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
    func_8000BFF0_CBF0(obj);
    obj->func = NULL;
}
