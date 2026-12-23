#include "common.h"
#include "types.h"

typedef struct SlotCarAnim {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ char unk_26[0xA];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ Vec unk_38;
    /* 0x44 */ Vec unk_44;
    /* 0x50 */ Vec unk_50;
} SlotCarAnim; //sizeof 0x5C

void func_8010ADB0_240C90_SlotCarDerby(void *ptr);
void func_8010AD94_240C74_SlotCarDerby(void *ptr);
s16 func_8010D644_243524_SlotCarDerby(s32);

extern SlotCarAnim *D_8011097C_24685C_SlotCarDerby;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_80109140_23F020_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_801091DC_23F0BC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_80109240_23F120_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_80109468_23F348_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_801096D4_23F5B4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_80109CDC_23FBBC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_80109EC0_23FDA0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010A190_240070_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010A55C_24043C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010A8CC_2407AC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010AC5C_240B3C_SlotCarDerby);

void func_8010AD94_240C74_SlotCarDerby(void *ptr) {
    func_8010ADB0_240C90_SlotCarDerby(ptr);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010ADB0_240C90_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010B098_240F78_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010B0B8_240F98_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010B0E4_240FC4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010B4D0_2413B0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010B688_241568_SlotCarDerby);

void func_8010C8D4_2427B4_SlotCarDerby(s16 id, s16 value) {
    SlotCarAnim *work;

    if (id != -1) {
        work = &D_8011097C_24685C_SlotCarDerby[id];
        work->unk_24 = value;
        work->unk_30 = 0;
    }
}

void func_8010C914_2427F4_SlotCarDerby(s16 id, f32 value) {
    SlotCarAnim *work;

    if (id != -1) {
        work = &D_8011097C_24685C_SlotCarDerby[id];
        work->unk_34 = value;
    }
}

void func_8010C954_242834_SlotCarDerby(s16 id, f32 x, f32 y, f32 z) {
    SlotCarAnim *work;

    if (id != -1) {
        work = &D_8011097C_24685C_SlotCarDerby[id];
        work->unk_38.x = x;
        work->unk_38.y = y;
        work->unk_38.z = z;
    }
}

void func_8010C9A4_242884_SlotCarDerby(s16 id, f32 x, f32 y, f32 z) {
    SlotCarAnim *work;

    if (id != -1) {
        work = &D_8011097C_24685C_SlotCarDerby[id];
        work->unk_44.x = x;
        work->unk_44.y = y;
        work->unk_44.z = z;
    }
}

void func_8010C9F4_2428D4_SlotCarDerby(s16 id, f32 x, f32 y, f32 z) {
    SlotCarAnim *work;

    if (id != -1) {
        work = &D_8011097C_24685C_SlotCarDerby[id];
        work->unk_50.x = x;
        work->unk_50.y = y;
        work->unk_50.z = z;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010CA44_242924_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010CA88_242968_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010CAD0_2429B0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010CB1C_2429FC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010CC3C_242B1C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010D0B0_242F90_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010D590_243470_SlotCarDerby);

s16 func_8010D644_243524_SlotCarDerby(s32 arg0) {
    s16 temp_s0;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s0 = SprAnimRead(temp_v0);
    DataClose(temp_v0);
    return temp_s0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010D68C_24356C_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", D_80110210_2460F0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010D6DC_2435BC_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", D_80110228_246108_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/23F020", func_8010DAD8_2439B8_SlotCarDerby);
