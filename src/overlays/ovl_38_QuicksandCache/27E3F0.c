#include "common.h"
#include "game/mgobj.h"
#include "game/mgactor.h"

void func_80107410_27EF40_QuicksandCache(omObjData *);
extern UnkActor D_801079E0_27F510_QuicksandCache[];
extern s16 D_80107F80_27FAB0_QuicksandCache[];

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", D_80107910_27F440_QuicksandCache);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", D_8010791C_27F44C_QuicksandCache);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", func_801068C0_27E3F0_QuicksandCache);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", func_80106CC0_27E7F0_QuicksandCache);

void func_80106E68_27E998_QuicksandCache(omObjData *obj) {
    MgObjWork *work = func_80027154_27D54(sizeof(MgObjWork), 0x7918);

    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    work->unk03 = 1;
    work->unk04 = 0;
    obj->model[0] = func_80018A30_19630(0x480000, 0x202B9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    func_8000BEA4_CAA4(obj, 1.0f);
    func_8000BE8C_CA8C(obj, 0.5f);
    func_800298A4_2A4A4(obj->model[0], 4, 4);
    obj->func = NULL;
}

void func_80106F14_27EA44_QuicksandCache(omObjData *obj) {
    MgObjWork *work = func_80027154_27D54(sizeof(MgObjWork), 0x7918);

    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    work->unk03 = 1;
    work->unk04 = 1;
    obj->model[0] = -1;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    func_8000BEA4_CAA4(obj, 1.0f);
    func_8000BE8C_CA8C(obj, 0.5f);
    func_800298A4_2A4A4(obj->model[0], 4, 4);
    func_8000BF8C_CB8C(obj, 0.0f, 700.0f);
    obj->func = NULL;
}

void func_80106FC4_27EAF4_QuicksandCache(void) {
    UnkActor *actor = D_801079E0_27F510_QuicksandCache;
    u32 i;

    for (i = 0; i < 20; i++, actor++) {
        actor->obj = NULL;
        actor->unk04 = 0;
        actor->unk08 = 0.0f;
        actor->unk0C = 0.0f;
        actor->unk10 = 0.0f;
        actor->unk14 = 0.0f;
        actor->unk18 = 0.0f;
        actor->unk1C = 0.0f;
        actor->unk20[0] = 0;
        actor->unk20[1] = 0;
        actor->unk20[2] = 0;
        actor->unk20[3] = 0;
        actor->unk20[4] = 0;
        actor->unk20[5] = 0;
        actor->unk20[6] = 0;
        actor->unk2E = 0;
        actor->unk30[0] = 0;
        actor->unk30[1] = 0;
        actor->unk30[2] = 0;
        actor->unk30[3] = 0;
        actor->unk38[0] = 0;
        actor->unk38[1] = 0;
        actor->unk38[2] = 0;
        actor->unk38[3] = 0;
    }
}

void func_80107048_27EB78_QuicksandCache(void) {
    s16 *anim = D_80107F80_27FAB0_QuicksandCache;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", func_80107074_27EBA4_QuicksandCache);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", func_8010712C_27EC5C_QuicksandCache);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", D_80107960_27F490_QuicksandCache);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", D_80107978_27F4A8_QuicksandCache);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", D_80107988_27F4B8_QuicksandCache);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", D_80107998_27F4C8_QuicksandCache);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", D_801079A8_27F4D8_QuicksandCache);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", D_801079B8_27F4E8_QuicksandCache);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_38_QuicksandCache/27E3F0", func_80107410_27EF40_QuicksandCache);

void func_8010773C_27F26C_QuicksandCache(void) {
    omAddObj(25, 0, 0, -1, func_80107410_27EF40_QuicksandCache);
}
