#include "common.h"
#include "types.h"
#include "game/board.h"

typedef struct UnkObjData4F {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ Object *unk04;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ Object *unk0C;
} UnkObjData4F;

void func_80104324_336F64_name_4F(void);
void func_80104A0C_33764C_name_4F(void);
void func_80104C48_337888_name_4F(void);
void func_80104E8C_337ACC_name_4F(void);
void func_80105B4C_33878C_name_4F(void);
void func_80104E84_337AC4_name_4F(void);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_801063AC_338FEC_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_801064C0_339100_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/336DE0", func_801065C8_339208_name_4F);

void func_801065D8_339218_name_4F(omObjData *obj) {
    func_8004430C_44F0C(((UnkObjData4F *)obj->data)->unk0C);
    omDelObj(obj);
}
