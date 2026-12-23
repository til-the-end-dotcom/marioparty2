#include "common.h"
#include "game/mgobj.h"
#include "types.h"

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80106F90_141320_BowlOver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", D_80109BD0_143F60_BowlOver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", D_80109BDC_143F6C_BowlOver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", D_80109BE8_143F78_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_801070DC_14146C_BowlOver);

void func_801072F0_141680_BowlOver(omObjData *obj) {
    MgObjWork *work = func_80027154_27D54(sizeof(MgObjWork), 0x7918);

    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    work->unk03 = 1;
    work->unk04 = 1;
    obj->model[0] = -1;
    func_8000BF24_CB24(obj, 0.0f, -250.0f, -5000.0f, 250.0f, 500.0f);
    obj->func = NULL;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80107390_141720_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80107570_141900_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80107738_141AC8_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_8010782C_141BBC_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_801079EC_141D7C_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80107DB4_142144_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_801082B8_142648_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_801087A0_142B30_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80108DCC_14315C_BowlOver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", D_80109C30_143FC0_BowlOver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", D_80109C34_143FC4_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80108ECC_14325C_BowlOver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", D_80109DE0_144170_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80109148_1434D8_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80109354_1436E4_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_8010947C_14380C_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_801096A0_143A30_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_8010977C_143B0C_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_801097F4_143B84_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80109870_143C00_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_801098EC_143C7C_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80109910_143CA0_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/141320", func_80109934_143CC4_BowlOver);
