#include "common.h"
#include "game/board.h"

typedef struct UnkSparkleWork {
    /* 0x00 */ f32 alpha;
    /* 0x04 */ f32 scaleStep;
    /* 0x08 */ f32 alphaStep;
    /* 0x0C */ Object *obj;
} UnkSparkleWork;

extern omObjData *D_801125D4_352E34_name_50;
extern omObjData *D_801125D8_352E38_name_50;
extern omObjData *D_801125DC_352E3C_name_50;
extern omObjData *D_801125E0_352E40_name_50;

void func_8002308C_23C8C(s16);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80102800_343060_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80102974_3431D4_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80102B2C_34338C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80102BB4_343414_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80102C40_3434A0_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80102D04_343564_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80102D94_3435F4_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80102DDC_34363C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80103AA4_344304_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80103E48_3446A8_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80103ED8_344738_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_801041C8_344A28_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80104280_344AE0_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80104324_344B84_name_50);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_50_name/343060", D_801124F0_352D50_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_801044DC_344D3C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80105900_346160_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80105E58_3466B8_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80106A90_3472F0_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80106CF8_347558_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80106FDC_34783C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_801077E0_348040_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80107A3C_34829C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010804C_3488AC_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80108290_348AF0_name_50);

void func_80108414_348C74_name_50(void) {
    func_8002308C_23C8C(D_801125D4_352E34_name_50->model[1]);
    omDelObj(D_801125D4_352E34_name_50);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80108448_348CA8_name_50);

void func_801085FC_348E5C_name_50(void) {
    func_8002308C_23C8C(D_801125D8_352E38_name_50->model[1]);
    omDelObj(D_801125D8_352E38_name_50);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80108630_348E90_name_50);

void func_801087FC_34905C_name_50(void) {
    func_8002308C_23C8C(D_801125DC_352E3C_name_50->model[1]);
    omDelObj(D_801125DC_352E3C_name_50);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80108830_349090_name_50);

void func_801089CC_34922C_name_50(void) {
    func_8002308C_23C8C(D_801125E0_352E40_name_50->model[1]);
    omDelObj(D_801125E0_352E40_name_50);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80108A00_349260_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80108C6C_3494CC_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80108F1C_34977C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80108F2C_34978C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80108F98_3497F8_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80109070_3498D0_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_801090FC_34995C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_80109290_349AF0_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010A2A4_34AB04_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010A580_34ADE0_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010A9B8_34B218_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010AB4C_34B3AC_name_50);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_50_name/343060", D_80112500_352D60_name_50);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_50_name/343060", D_80112514_352D74_name_50);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_50_name/343060", D_80112528_352D88_name_50);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_50_name/343060", D_80112540_352DA0_name_50);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_50_name/343060", D_80112554_352DB4_name_50);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_50_name/343060", D_80112568_352DC8_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010B230_34BA90_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010CD24_34D584_name_50);

void func_8010CE28_34D688_name_50(omObjData *arg0) {
    UnkSparkleWork *work = arg0->data;
    Object *obj = work->obj;
    f32 scale = obj->scale.z + work->scaleStep;

    obj->scale.z = scale;
    obj->scale.y = scale;
    obj->scale.x = scale;
    work->alpha -= work->alphaStep;
    if (work->alpha < 0.0f) {
        work->alpha = 0.0f;
        func_8004430C_44F0C(work->obj);
        omDelObj(arg0);
        return;
    }
    func_8002D0A0_2DCA0(obj->omObj1->model[0], work->alpha);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010CF08_34D768_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010CFE8_34D848_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/343060", func_8010D198_34D9F8_name_50);

void func_8010D320_34DB80_name_50(omObjData *obj) {
    func_8002308C_23C8C(obj->model[1]);
    omDelObj(obj);
}
