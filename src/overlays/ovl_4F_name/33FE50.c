#include "common.h"
#include "game/board.h"
#include "types.h"

typedef struct UnkEntry20 {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ char unk04[0x1C];
} UnkEntry20;

typedef struct UnkWork4F {
    /* 0x000 */ Vec unk000;
    /* 0x00C */ char unk00C[0x924];
    /* 0x930 */ Vec unk930;
} UnkWork4F;

// sizeof 0x20
extern UnkEntry20 D_80110460_3430A0_name_4F[4];
extern UnkEntry20 D_801104E0_343120_name_4F[4];

omObjData *func_8010D248_33FE88_name_4F(omObjFunc, omObjFunc, s32, s32);
void func_8010D528_340168_name_4F(omObjData *);
void func_8010D6FC_34033C_name_4F(omObjData *);
void func_8010DDCC_340A0C_name_4F(omObjData *);
void func_8010DFCC_340C0C_name_4F(omObjData *);
void func_8010E660_3412A0_name_4F(omObjData *);
void func_8010E950_341590_name_4F(omObjData *);
void func_80042D38_43938(Vec *);

void func_8010D210_33FE50_name_4F(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_80110460_3430A0_name_4F[i].unk00 = 0;
        D_801104E0_343120_name_4F[i].unk00 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010D248_33FE88_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010D3E8_340028_name_4F);

omObjData *func_8010D4D8_340118_name_4F(void) {
    omObjData *obj = func_8010D248_33FE88_name_4F(func_8010D528_340168_name_4F, func_8010D6FC_34033C_name_4F, 0x30, 0x72);

    obj->data = func_80027154_27D54(0x2C0, 0x7918);
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010D528_340168_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010D6FC_34033C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010DA90_3406D0_name_4F);

omObjData *func_8010DD7C_3409BC_name_4F(void) {
    omObjData *obj = func_8010D248_33FE88_name_4F(func_8010DDCC_340A0C_name_4F, func_8010DFCC_340C0C_name_4F, 0x11, 0x72);

    obj->data = func_80027154_27D54(0x264, 0x7918);
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010DDCC_340A0C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010DFCC_340C0C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010E430_341070_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010E5D8_341218_name_4F);

omObjData *func_8010E610_341250_name_4F(void) {
    omObjData *obj = func_8010D248_33FE88_name_4F(func_8010E660_3412A0_name_4F, func_8010E950_341590_name_4F, 0x104, 0x2B2);

    obj->data = func_80027154_27D54(0x14FC, 0x7918);
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010E660_3412A0_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010E70C_34134C_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010E950_341590_name_4F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010EF9C_341BDC_name_4F);

void func_8010F128_341D68_name_4F(UnkWork4F *work) {
    f32 angle = func_80042BE0_437E0(&work->unk000) + 90.0f;

    work->unk930.x = func_800B83C0_B8FC0(angle);
    work->unk930.y = 0.0f;
    work->unk930.z = func_800B7890_B8490(angle);
    func_80042D38_43938(&work->unk930);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_name/33FE50", func_8010F188_341DC8_name_4F);
