#include "common.h"

typedef struct MinigameTimerC {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ f32 unk0C;
} MinigameTimerC;

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ s32 unk08;
} func_800E1BA8_minigame_UnkE8_ObjData;

typedef struct {
    /* 0x000 */ s8 unk00[6];
    /* 0x006 */ u16 unk06;
    /* 0x008 */ s32 unk08;
    /* 0x00C */ s32 unk0C;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ char unk18[9];
    /* 0x021 */ u8 unk21[0x13];
    /* 0x034 */ f32 unk34;
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ s32 unk40;
    /* 0x044 */ f32 unk44;
    /* 0x048 */ f32 unk48;
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ u16 unk50;
    /* 0x052 */ s8 unk52;
    /* 0x053 */ char unk53[2];
    /* 0x055 */ u8 unk55;
    /* 0x056 */ char unk56[1];
    /* 0x057 */ s8 unk57;
    /* 0x058 */ char unk58[1];
    /* 0x059 */ s8 unk59;
    /* 0x05A */ s8 unk5A;
    /* 0x05B */ s8 unk5B;
    /* 0x05C */ char unk5C[4];
    /* 0x060 */ s32 unk60;
    /* 0x064 */ f32 unk64;
    /* 0x068 */ f32 unk68;
    /* 0x06C */ f32 unk6C;
    /* 0x070 */ f32 unk70;
    /* 0x074 */ char unk74[0x18];
    /* 0x08C */ f32 unk8C;
    /* 0x090 */ char unk90[8];
    /* 0x098 */ f32 unk98;
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ f32 unkA0;
    /* 0x0A4 */ f32 unkA4;
    /* 0x0A8 */ s16 unkA8;
    /* 0x0AA */ char unkAA[2];
    /* 0x0AC */ f32 unkAC;
    /* 0x0B0 */ f32 unkB0;
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ char unkB8[0xB];
    /* 0x0C3 */ s8 unkC3;
    /* 0x0C4 */ s8 unkC4;
    /* 0x0C5 */ char unkC5[7];
    /* 0x0CC */ f32 unkCC;
    /* 0x0D0 */ u16 unkD0;
    /* 0x0D2 */ s16 unkD2;
    /* 0x0D4 */ char unkD4[2];
    /* 0x0D6 */ s16 unkD6;
    /* 0x0D8 */ u16 unkD8;
    /* 0x0DA */ u16 unkDA;
    /* 0x0DC */ char unkDC[0xC];
    /* 0x0E8 */ func_800E1BA8_minigame_UnkE8_ObjData *unkE8;
    /* 0x0EC */ char unkEC[6];
    /* 0x0F2 */ u8 unkF2[0x12];
    /* 0x104 */ s32 unk104[21];
    /* 0x158 */ s32 unk158;
} func_800E1BA8_minigame_ObjData;

void func_80019114_19D14(u8 mdl);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80018FF0_19BF0);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019000_19C00);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019114_19D14);

void func_80019178_19D78(omObjData *obj) {
    s32 i;

    for (i = 3; i < 9; i++) {
        if (i >= obj->mdlcnt) {
            break;
        }
        func_80019114_19D14((u8)obj->model[i]);
    }
}

INCLUDE_ASM("asm/nonmatchings/19BF0", func_800191D4_19DD4);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_800192E4_19EE4);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019378_19F78);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019644_1A244);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019B28_1A728);

void func_80019B44_1A744(MinigameTimerC *arg0, u16 arg1, u16 arg2, u16 arg3, s16 arg4) {
    arg0->unk00 = arg1;
    arg0->unk02 = arg2;
    arg0->unk08 = 0;
    arg0->unk0C = arg3;
    arg0->unk06 = arg4;
}

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019B70_1A770);

s32 func_80019B88_1A788(func_800E1BA8_minigame_ObjData *arg0, u16 arg1) {
    return arg0->unkDA == arg1;
}

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019B9C_1A79C);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019CA4_1A8A4);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019D54_1A954);

void func_80019DC0_1A9C0(omObjData *arg0, s32 arg1, s32 arg2) {
    arg0->motion[arg2] = arg0->motion[arg1];
}

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019DE0_1A9E0);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019E04_1AA04);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019E84_1AA84);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019F0C_1AB0C);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019FA4_1ABA4);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_8001A014_1AC14);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_8001A12C_1AD2C);
