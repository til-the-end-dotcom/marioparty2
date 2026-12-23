#include "common.h"
#include "game/board.h"

typedef struct UnkSparkleWork {
    /* 0x00 */ f32 alpha;
    /* 0x04 */ f32 scaleStep;
    /* 0x08 */ f32 alphaStep;
    /* 0x0C */ Object *obj;
    /* 0x10 */ u16 unk10;
} UnkSparkleWork;

void func_80107744_366634_name_55(omObjData *arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/365650", func_80106760_365650_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/365650", func_801068B0_3657A0_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/365650", func_80106940_365830_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/365650", func_80106AA0_365990_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/365650", func_80106F44_365E34_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/365650", func_801071E0_3660D0_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/365650", func_80107330_366220_name_55);

omObjData *func_80107630_366520_name_55(Vec *pos, f32 scaleStep, f32 alphaStep, u16 arg3) {
    omObjData *arg0 = omAddObj(500, 0, 0, -1, func_80107744_366634_name_55);
    UnkSparkleWork *work = arg0->data = func_80027154_27D54(sizeof(UnkSparkleWork), 0x7918);
    Object *obj;

    work->alpha = 255.0f;
    work->scaleStep = scaleStep;
    work->alphaStep = alphaStep;
    obj = MBModelFileCreate(0xA015C, 0, 1.0f, 0.0f, NULL);
    obj->coords.x = pos->x;
    obj->coords.y = pos->y;
    obj->coords.z = pos->z;
    func_8002D124_2DD24(obj->omObj1->model[0]);
    func_8002D0A0_2DCA0(obj->omObj1->model[0], 0xFF);
    work->obj = obj;
    work->unk10 = arg3;
    return arg0;
}

void func_80107744_366634_name_55(omObjData *arg0) {
    UnkSparkleWork *work = arg0->data;
    Object *obj = work->obj;
    f32 scale = obj->scale.z + work->scaleStep;

    obj->scale.z = scale;
    obj->scale.y = scale;
    obj->scale.x = scale;
    work->alpha -= work->alphaStep;
    if (work->alpha < 0.0f) {
        work->alpha = 0.0f;
        if (work->unk10 != 0) {
            func_8004430C_44F0C(work->obj);
            omDelObj(arg0);
            return;
        }
        omSetStatBit(arg0, 8);
    }
    func_8002D0A0_2DCA0(obj->omObj1->model[0], work->alpha);
}
