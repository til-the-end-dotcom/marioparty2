#include "common.h"
#include "types.h"

extern s8 D_801084BC_10BC7C_MalletGoRound;
extern u32 D_801084B8_10BC78_MalletGoRound;
extern u8 D_801086B4_10BE74_MalletGoRound;
extern omObjData *D_8010879C_10BF5C_MalletGoRound;
extern s8 D_801087A4_10BF64_MalletGoRound;

void func_801083F8_10BBB8_MalletGoRound(void);
void func_80108404_10BBC4_MalletGoRound(s16 model, s32 value);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", D_801085B0_10BD70_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", D_801085DC_10BD9C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_80105630_108DF0_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_80105EEC_1096AC_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_801062EC_109AAC_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_80106C7C_10A43C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_801079EC_10B1AC_MalletGoRound);

void func_80107F50_10B710_MalletGoRound(omObjData *obj) {
    f32 x;
    f32 y;
    f32 z;
    f32 height;

    if (D_801084BC_10BC7C_MalletGoRound != 0) {
        x = D_800FC834_FD434[D_8010879C_10BF5C_MalletGoRound->model[D_801087A4_10BF64_MalletGoRound + 1]].pos.x;
        if (D_801084B8_10BC78_MalletGoRound < 90.0f) {
            height = (1.0 - D_801084B8_10BC78_MalletGoRound / 90.0f) * 70.0 + 40.0;
        } else {
            height = 40.0f;
        }
        y = func_800B83C0_B8FC0((D_801084B8_10BC78_MalletGoRound % 60) * 6.0 + 0.0) * height + D_800FC834_FD434[D_8010879C_10BF5C_MalletGoRound->model[D_801087A4_10BF64_MalletGoRound + 1]].pos.y;
        z = D_800FC834_FD434[D_8010879C_10BF5C_MalletGoRound->model[D_801087A4_10BF64_MalletGoRound + 1]].pos.z;
        if (D_801084B8_10BC78_MalletGoRound % 10 == 1) {
            func_800298A4_2A4A4(obj->model[D_801086B4_10BE74_MalletGoRound], 4, 0);
            func_80029C74_2A874(obj->model[D_801086B4_10BE74_MalletGoRound], 27.0f);
            func_80108404_10BBC4_MalletGoRound(obj->model[D_801086B4_10BE74_MalletGoRound], 27);
            if (D_801086B4_10BE74_MalletGoRound == 0) {
                omSetTra(obj, x + -120.0f, y + 70.0f, z + -210.0f);
            } else {
                func_80029714_2A314(obj->model[D_801086B4_10BE74_MalletGoRound], x + -120.0f, y + 70.0f, z + -210.0f);
            }
            D_801086B4_10BE74_MalletGoRound++;
            D_801086B4_10BE74_MalletGoRound %= 8;
        }
        D_801084B8_10BC78_MalletGoRound++;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_801082A8_10BA68_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/108DF0", func_801083D8_10BB98_MalletGoRound);

void func_801083F8_10BBB8_MalletGoRound(void) {
    D_801084BC_10BC7C_MalletGoRound = 0;
}

void func_80108404_10BBC4_MalletGoRound(s16 model, s32 value) {
    HmfModel *m = &D_800FC834_FD434[model];

    m->hmf->unk98->unk08 = (s16)value;
}
