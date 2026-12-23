#include "common.h"
#include "types.h"

typedef struct DuelObjWork {
    /* 0x000 */ char unk_00[0x180];
    /* 0x180 */ s16 unk_180[16];
    /* 0x1A0 */ s16 unk_1A0[16];
} DuelObjWork;

extern omObjData *D_80107508_3D4D58_name_61;
extern omObjData *D_801074D8_3D4D28_name_61[];

void func_8010622C_3D3A7C_name_61(s16);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102800_3D0050_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102A10_3D0260_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102AC8_3D0318_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102B50_3D03A0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102BC0_3D0410_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_80107440_3D4C90_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_80107458_3D4CA8_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_80107470_3D4CC0_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_80107488_3D4CD8_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102F74_3D07C4_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80103EA0_3D16F0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801046E0_3D1F30_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010492C_3D217C_name_61);

void func_80104A88_3D22D8_name_61(void) {
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_801074A0_3D4CF0_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_801074B4_3D4D04_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80104A90_3D22E0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80104C14_3D2464_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80104DA8_3D25F8_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80104F24_3D2774_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010509C_3D28EC_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80105160_3D29B0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80105398_3D2BE8_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801053AC_3D2BFC_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010544C_3D2C9C_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801054A0_3D2CF0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010568C_3D2EDC_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80105744_3D2F94_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801057D4_3D3024_name_61);

void func_80105858_3D30A8_name_61(s32 index, s32 motion, s16 arg2, s16 arg3, s16 arg4) {
    omObjData *obj = D_801074D8_3D4D28_name_61[index];

    func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], arg2, arg3, arg4);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801058B0_3D3100_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801058F0_3D3140_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801059B0_3D3200_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80105ABC_3D330C_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80105C6C_3D34BC_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80105DEC_3D363C_name_61);

s32 func_80106168_3D39B8_name_61(void) {
    DuelObjWork *work = D_80107508_3D4D58_name_61->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->unk_180[i] != 0) {
            return 1;
        }
    }
    return 0;
}

void func_801061A8_3D39F8_name_61(void) {
    DuelObjWork *work = D_80107508_3D4D58_name_61->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        func_8002308C_23C8C(work->unk_1A0[i]);
    }
    omDelObj(D_80107508_3D4D58_name_61);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106208_3D3A58_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010621C_3D3A6C_name_61);

void func_8010622C_3D3A7C_name_61(s16 arg0) {
    func_8008D5D8_8E1D8(arg0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010624C_3D3A9C_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801062B8_3D3B08_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801064A0_3D3CF0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010652C_3D3D7C_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801066B8_3D3F08_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106A04_3D4254_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106D18_3D4568_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106D54_3D45A4_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106E88_3D46D8_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106EAC_3D46FC_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106EE0_3D4730_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106F44_3D4794_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106F64_3D47B4_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106F84_3D47D4_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80107030_3D4880_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80107054_3D48A4_name_61);
