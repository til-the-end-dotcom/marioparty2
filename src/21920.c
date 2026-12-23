#include "common.h"

typedef struct UnkStruct_800CBB60 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ s32 unk20;
} UnkStruct_800CBB60;

typedef struct UnkMtxAnim {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 step;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 (*mtx)[4][4];
} UnkMtxAnim;

typedef struct UnkStruct_80017320 {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
} UnkStruct_80017320;

typedef struct BoardResultWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ Vec unk_0C;
    /* 0x18 */ Vec unk_18;
    /* 0x24 */ char unk_24[0x28];
} BoardResultWork;

typedef struct UnkStruct_800D1714 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ char unk8[2];
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
} UnkStruct_800D1714;

extern u8 D_800C9C50_CA850;
extern UnkStruct_800CBB60 *D_800F86D8_F92D8;
extern void *D_800F8C20_F9820[];
extern u16 D_800FA18C_FAD8C;
extern UnkOvl81 D_800FD448_FE048;
extern Vtx *D_800FA194_FAD94;
extern Gfx *D_800FD804_FE404;
extern u8 D_800FDBE0_FE7E0;
extern HeapNode *D_800F904C_F9C4C;
extern UnkStruct_800D1714 *D_800FD7F8_FE3F8;
extern u8 D_800FDCA0_FE8A0[][3];

void func_80021160_21D60(s16, s32, s32);
void func_80025830_26430(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_80025884_26484(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_800A3D80_A4980(f32 (*)[4], s32, f32 (*)[4]);
void func_800B37C0_B43C0(Mtx *);
u32 func_80024D58_25958(void);
u32 func_800242BC_24EBC(HeapNode *heap);
void func_8003EE44_3FA44(HmfData *);
void func_8003EEA4_3FAA4(HmfData *);
s16 func_8003DF08_3EB08(void *);
void func_8003E4F4_3F0F4(s16, u8, u8);

void func_80020D20_21920(s32 arg0) {
    s16 count = arg0;
    s16 i;

    D_800FA18C_FAD8C = count;
    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        D_800F8C20_F9820[i] = func_80027154_27D54(count * 128, 30000);
        ((void **)&D_800FD448_FE048)[i] = func_80027154_27D54(count * 256, 30000);
    }
    D_800F86D8_F92D8 = func_80027154_27D54(count * sizeof(UnkStruct_800CBB60), 30000);
    for (i = 0; i < count; i++) {
        D_800F86D8_F92D8[i].unk00 = -1;
    }
    D_800C9C50_CA850 = 1;
    func_80020E70_21A70();
}

void func_80020E70_21A70(void) {
    if (D_800C9C50_CA850 != 0) {
        D_800FA194_FAD94 = D_800F8C20_F9820[D_800FDBE0_FE7E0];
        D_800FD804_FE404 = ((void **)&D_800FD448_FE048)[D_800FDBE0_FE7E0];
    }
}

INCLUDE_ASM("asm/nonmatchings/21920", func_80020EBC_21ABC);

INCLUDE_ASM("asm/nonmatchings/21920", func_8002109C_21C9C);

void func_80021160_21D60(s16 arg0, s32 arg1, s32 arg2) {
    UnkStruct_800CBB60 *p = &D_800F86D8_F92D8[arg0];

    p->unk10 = arg2 | (p->unk10 & ~arg1);
}

void func_80021198_21D98(s16 arg0, s16 arg1) {
    D_800F86D8_F92D8[arg0].unk04 = arg1;
}

u16 func_800211C0_21DC0(s16 arg0) {
    return D_800F86D8_F92D8[arg0].unk04;
}

void func_800211E8_21DE8(s16 arg0, u8 arg1) {
    s32 flag;

    if (arg0 != -1) {
        D_800F86D8_F92D8[arg0].unk12 = arg1;
        flag = (arg1 != 0xFF) ? 0x10000 : 0;
        HmfModelObjAttrSet(D_800F86D8_F92D8[arg0].unk00, 0x10000, flag);
    }
}

void func_80021250_21E50(s16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 != -1) {
        D_800F86D8_F92D8[arg0].unk13 = arg1;
        D_800F86D8_F92D8[arg0].unk14 = arg2;
        D_800F86D8_F92D8[arg0].unk15 = arg3;
    }
}

void func_800212A4_21EA4(s16 arg0) {
    UnkStruct_800CBB60 *p = &D_800F86D8_F92D8[arg0];

    p->unk0A = 0;
    p->unk04 = 0;
    p->unk10 &= 0xFF7F;
    func_800298A4_2A4A4(p->unk00, 4, 0);
}

void func_800212FC_21EFC(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8) {
    if (arg0 != -1) {
        func_80021160_21D60(arg0, 0x40, 0x40);
        D_800F86D8_F92D8[arg0].unk16 = arg1;
        D_800F86D8_F92D8[arg0].unk17 = arg2;
        D_800F86D8_F92D8[arg0].unk18 = arg3;
        D_800F86D8_F92D8[arg0].unk19 = arg4;
        D_800F86D8_F92D8[arg0].unk1A = arg5;
        D_800F86D8_F92D8[arg0].unk1B = arg6;
        D_800F86D8_F92D8[arg0].unk1C = arg7;
        D_800F86D8_F92D8[arg0].unk1D = arg8;
    }
}

void func_80021424_22024(s16 arg0, s32 arg1) {
    if (arg0 != -1) {
        func_80021160_21D60(arg0, 0x40, 0x40);
        D_800F86D8_F92D8[arg0].unk20 = arg1;
        D_800F86D8_F92D8[arg0].unk0E = 0;
        D_800F86D8_F92D8[arg0].unk0C = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/21920", func_80021490_22090);

void func_8002308C_23C8C(s32 arg0) {
    if (D_800C9C50_CA850 != 0) {
        if (D_800F86D8_F92D8[arg0].unk02 != 0xFFFF) {
            func_8003E8E4_3F4E4(D_800F86D8_F92D8[arg0].unk02);
        }
        func_800283DC_28FDC(D_800F86D8_F92D8[arg0].unk00);
        D_800F86D8_F92D8[arg0].unk00 = -1;
    }
}

void func_80023124_23D24(void) {
    s16 i;

    if (D_800C9C50_CA850 != 0) {
        for (i = 0; i < D_800FA18C_FAD8C; i++) {
            if (D_800F86D8_F92D8[i].unk00 != -1) {
                func_8003E8E4_3F4E4(D_800F86D8_F92D8[i].unk02);
            }
        }
        func_800273A8_27FA8(30000);
        D_800C9C50_CA850 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/21920", func_800231D8_23DD8);

INCLUDE_ASM("asm/nonmatchings/21920", func_800232FC_23EFC);

INCLUDE_ASM("asm/nonmatchings/21920", func_80023434_24034);

INCLUDE_ASM("asm/nonmatchings/21920", func_80023554_24154);

INCLUDE_ASM("asm/nonmatchings/21920", func_80023680_24280);

INCLUDE_ASM("asm/nonmatchings/21920", func_80023A08_24608);

void func_80023B7C_2477C(s16 model, UnkMtxAnim *anim, Mtx *mtx, s16 frame) {
    HmfModel *m = &D_800FC834_FD434[model];

    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    func_800B37C0_B43C0(mtx);
    if (m->pos.x != 0.0f || m->pos.y != 0.0f || m->pos.z != 0.0f) {
        func_80025770_26370(mtx, m->pos.x, m->pos.y, m->pos.z);
    }
    if (m->rot.x != 0.0f || m->rot.y != 0.0f || m->rot.z != 0.0f) {
        func_80025884_26484((f32(*)[4])mtx, m->rot.x, m->rot.y, m->rot.z);
    }
    if (m->scale.x != 1.0f || m->scale.y != 1.0f || m->scale.z != 1.0f) {
        func_80025830_26430((f32(*)[4])mtx, m->scale.x, m->scale.y, m->scale.z);
    }
    func_800A3D80_A4980(anim->mtx[frame / anim->step], (s32)mtx, (f32(*)[4])mtx);
}

void func_80023D74_24974(UnkStruct_80017320 *arg0) {
    HuMemMemoryFreePerm(arg0->unk08);
    HuMemMemoryFreePerm(arg0->unk04);
    HuMemMemoryFreePerm(arg0);
}

INCLUDE_ASM("asm/nonmatchings/21920", func_80023DAC_249AC);

INCLUDE_ASM("asm/nonmatchings/21920", func_800240C8_24CC8);

INCLUDE_ASM("asm/nonmatchings/21920", func_80024234_24E34);

INCLUDE_ASM("asm/nonmatchings/21920", func_800242BC_24EBC);

INCLUDE_ASM("asm/nonmatchings/21920", func_800244F4_250F4);

INCLUDE_ASM("asm/nonmatchings/21920", func_800246F8_252F8);

void func_800247EC_253EC(BoardResultWork *arg0, f32 x, f32 y, f32 z) {
    arg0->unk_0C.x = x;
    arg0->unk_0C.y = y;
    arg0->unk_0C.z = z;
}

INCLUDE_ASM("asm/nonmatchings/21920", func_800247FC_253FC);

INCLUDE_ASM("asm/nonmatchings/21920", func_8002480C_2540C);

INCLUDE_ASM("asm/nonmatchings/21920", func_80024938_25538);

INCLUDE_ASM("asm/nonmatchings/21920", func_80024AB4_256B4);

INCLUDE_ASM("asm/nonmatchings/21920", func_80024B00_25700);

INCLUDE_ASM("asm/nonmatchings/21920", func_80024D10_25910);

/*
 * Returns the total size of allocated buffers in the permanent heap.
 */
u32 func_80024D58_25958(void) {
    return func_800242BC_24EBC(D_800F904C_F9C4C);
}

INCLUDE_ASM("asm/nonmatchings/21920", func_80024D78_25978);

INCLUDE_ASM("asm/nonmatchings/21920", func_8002523C_25E3C);

INCLUDE_ASM("asm/nonmatchings/21920", func_8002529C_25E9C);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D2110_D2D10);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D211C_D2D1C);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D2128_D2D28);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D2134_D2D34);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D2140_D2D40);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D214C_D2D4C);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D2158_D2D58);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D2164_D2D64);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D2170_D2D70);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D217C_D2D7C);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D2188_D2D88);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D2194_D2D94);

INCLUDE_ASM("asm/nonmatchings/21920", func_800252C4_25EC4);

INCLUDE_ASM("asm/nonmatchings/21920", func_80025384_25F84);

void func_80025554_26154(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    UnkStruct_800D1714 *p;

    if (D_800FDCA0_FE8A0[arg2][arg1] != 0xFF) {
        if (arg3 == -1) {
            func_8003EE44_3FA44(D_800FC834_FD434[arg0].hmf);
        } else {
            func_8003EEA4_3FAA4(D_800FC834_FD434[arg0].hmf);
            p = &D_800FD7F8_FE3F8[D_800FDCA0_FE8A0[arg2][arg1]];
            p->unk0 = arg3;
            p->unk4 = 0;
            p->unkA = 0;
            p->unk6 = 0;
            p->unk2 = 0;
        }
    }
}

s16 func_80025684_26284(s32 id) {
    void *data = DataRead(id);
    s16 ret = func_8003DF08_3EB08(data);

    DataClose(data);
    return ret;
}

void func_800256CC_262CC(s16 arg0, s16 arg1, u8 arg2, u8 arg3) {
    func_8003E4F4_3F0F4(D_800FDCA0_FE8A0[arg1][arg0], arg2, arg3);
}

INCLUDE_ASM("asm/nonmatchings/21920", func_80025718_26318);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21B8_D2DB8);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21C4_D2DC4);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21D0_D2DD0);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21DC_D2DDC);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21E8_D2DE8);
