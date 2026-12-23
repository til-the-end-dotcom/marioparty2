#include "common.h"
#include "types.h"
#include "game/board.h"

typedef struct UnkObjData4F {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ Object *unk04;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ Object *unk0C;
} UnkObjData4F;

typedef struct UnkSparkleWork {
    /* 0x00 */ f32 alpha;
    /* 0x04 */ f32 scaleStep;
    /* 0x08 */ f32 alphaStep;
    /* 0x0C */ Object *obj;
    /* 0x10 */ u16 unk10;
} UnkSparkleWork;

void func_80104324_336F64_name_4F(void);
void func_80104A0C_33764C_name_4F(void);
void func_80104C48_337888_name_4F(void);
void func_80104E8C_337ACC_name_4F(void);
void func_80105B4C_33878C_name_4F(void);
void func_80104E84_337AC4_name_4F(void);
void func_801064C0_339100_name_4F(omObjData *arg0);

void func_801041A0_336DE0_name_4F(void) {
    func_80104324_336F64_name_4F();
    func_80104A0C_33764C_name_4F();
    func_80104C48_337888_name_4F();
    func_80104E84_337AC4_name_4F();
    func_80104E8C_337ACC_name_4F();
    func_80105B4C_33878C_name_4F();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_801041E4_336E24_name_4F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4F_name/336DE0", D_801103B0_342FF0_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80104324_336F64_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80104A0C_33764C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80104C48_337888_name_4F);

void func_80104E84_337AC4_name_4F(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80104E8C_337ACC_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80105B4C_33878C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80105D14_338954_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80105F60_338BA0_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80106054_338C94_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80106198_338DD8_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_80106360_338FA0_name_4F);

void func_8010636C_338FAC_name_4F(omObjData *obj) {
    UnkObjData4F *work = obj->data;

    if (work->unk04 != NULL) {
        func_8004430C_44F0C(work->unk04);
    }
    omDelObj(obj);
}

omObjData *func_801063AC_338FEC_name_4F(Vec *pos, f32 scaleStep, f32 alphaStep, u16 arg3) {
    omObjData *arg0 = omAddObj(500, 0, 0, -1, func_801064C0_339100_name_4F);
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

void func_801064C0_339100_name_4F(omObjData *arg0) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_801065C8_339208_name_4F);

void func_801065D8_339218_name_4F(omObjData *obj) {
    func_8004430C_44F0C(((UnkObjData4F *)obj->data)->unk0C);
    omDelObj(obj);
}
