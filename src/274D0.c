#include "common.h"
#include "types.h"
#include "game/hmflight.h"
#include "game/board.h"
#include "game/camera.h"
#include "game/hmfman.h"

typedef struct {
    /* 0x00 */ s8 r;
    /* 0x01 */ s8 g;
    /* 0x02 */ s8 b;
    /* 0x03 */ u8 stat;
    /* 0x04 */ s8 unk04;
    /* 0x05 */ s8 unk05;
    /* 0x06 */ s8 unk06;
} UnkLightData_unk02;

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ UnkLightData_unk02 unk02[8];
    /* 0x3A */ char unk3A[6];
    /* 0x40 */ Light unk40[4][8][8];
} UnkLightData;

#define PACK_FILL_COLOR(r, g, b, a) (GPACK_RGBA5551(r, g, b, a) << 0x10) | GPACK_RGBA5551(r, g, b, a)

#define SCREEN_WIDTH 320.0f

extern Light *D_800F8424_F9024;
extern UnkLightData *D_800FA620_FB220;
extern u8 D_800FDBE0_FE7E0;
extern s32 D_800FDC98_FE898;
extern u16 D_800F8710_F9310[];
extern u16 D_800F9564_FA164;
extern u8 D_800FA5D8_FB1D8;
extern HuCamMtxs *D_800FC88C_FD48C;
extern u16 D_800FCA00_FD600[][128];
extern HuCamera *D_800FD2A8_FDEA8;
extern Gfx *D_800FDBCC_FE7CC;
extern s16 D_800F64B2_F70B2;
extern u16 D_800FDCD0_FE8D0;
extern u8 D_800C9B70_CA770;
extern u8 D_800C9B71_CA771;
extern u8 D_800C9B72_CA772;
extern Gfx D_800C9F60_CAB60[];
extern Gfx D_800C9FB8_CABB8[];
extern Gfx D_800C9FE8_CABE8[];
extern u8 D_800F94A4_FA0A4;
extern s16 D_800CA028_CAC28;
extern s16 D_800F8C54_F9854;
extern u8 D_800F9D2C_FA92C;
extern s8 D_800FA60C_FB20C;
extern u8 D_800FC9E9_FD5E9;
extern u8 D_8010002C_100C2C;
extern s16 D_801027FA_1033FA;
extern s8 D_800F8C48_F9848;
extern s32 D_800F8F80_F9B80[];

s32 func_80027FA4_28BA4(s32, void*, s32);
u8 func_8001D054_1DC54(void *arg0, u16 arg1, s32 arg2, void *arg3, s32 arg4);
Gfx *func_80029368_29F68(Gfx *arg0, s16 arg1, u16 arg2);
void func_8002A5D4_2B1D4(HmfData *arg0, HmfData *arg1, f32 arg2, s16 arg3, s16 arg4, s32 arg5);
s16 func_80038398_38F98(HmfData *, s32);
void func_8002AF2C_2BB2C(HmfData *hmf, f32 arg1, f32 arg2, s32 arg3, u16 arg4);
void func_8002B184_2BD84(HmfData *hmf, f32 arg1, f32 arg2, s32 arg3, u16 arg4);
void func_8002B4C4_2C0C4(HmfData *hmf, f32 progress, f32 distance, s32 first, u16 num);
extern f32 D_800CA02C_CAC2C;
void func_8002C5D8_2D1D8(void);
void func_8002CA48_2D648(s32, s32, s32);
void func_8002CD78_2D978(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void func_8002CDB4_2D9B4(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void *func_8003CF84_3DB84(HmfData *, char *);
f32 func_8003B628_3C228(HmfModelData_Unk64_Unk8C_Struct *arg0, u16 flags, f32 cur, f32 start, f32 speed);
void func_8003E4F4_3F0F4(s16, u8, u8);
void func_8003F57C_4017C(s16, s16);
void func_8002F960_30560(void *arg0, void *arg1, u16 arg2, u16 arg3, u16 arg4, u8 arg5);
void func_80038DD0_399D0(void);
extern s32 D_800FD848_FE448;
extern u16 D_8010106C_101C6C;
extern s16 D_800FA1AA_FADAA;
s32 func_80038F0C_39B0C(void *);
void *func_8001EB18_1F718(void *);
s32 func_8003BA2C_3C62C(void *, void *);
void func_8001D190_1DD90(HmfData *, void *, s32);
s32 func_8002D5B4_2E1B4(s32);
s32 func_80038E38_39A38(void *, HmfData *);
void func_8001D9D4_1E5D4(HmfData *);
extern s32 D_800F64C4_F70C4;
void func_8002FD38_30938(HmfData *);
void func_800B37C0_B43C0(void *);
void func_80025884_26484(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_800B2060_B2C60(f32 mf[4][4], f32 x, f32 y, f32 z);
typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ s16 unk02[5];
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} UnkHmfVtxGroup;
u16 func_8001F4AC_200AC(char *name);
extern HmfData_Unk84_Entry2 *D_800FD89C_FE49C;

extern HmfData D_800F8438_F9038;
void func_8003CDAC_3D9AC(HmfData *hmf);
void func_8002F1D0_2FDD0(s16 arg0);
void func_8003BAD8_3C6D8(s32 arg0);
void func_8003EA44_3F644(void);
void func_8003E984_3F584(void);
void func_8003BAF0_3C6F0(void);
void func_8002F1A4_2FDA4(void);
void func_80039074_39C74(void);
typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[0x42];
    /* 0x44 */ Mtx *unk44;
    /* 0x48 */ HmfData *unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
} HmfSortEntry;
typedef struct {
    /* 0x00 */ s16 next;
    /* 0x02 */ s16 idx;
    /* 0x04 */ f32 dist;
} HmfSortNode;
extern s32 D_800FDBD0_FE7D0;
extern u8 D_800F9914_FA514;
void func_8002FCAC_308AC(void);
extern s16 D_800FFFD6_100BD6;
extern Gfx D_800C9F78_CAB78[];
extern void func_800A40A8_A4CA8(float mf[4][4], Mtx *m);
void func_80025830_26430(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_80025BA4_267A4(f32 *, f32 mf[4][4], Mtx *);
void func_80030CD4_318D4(Mtx *, f32 *);
void func_800B30D0_B3CD0(Mtx *, Mtx *);
extern HmfSortEntry *D_800F8C58_F9858;
extern HmfSortNode *D_800FDC48_FE848[];
void func_80030A78_31678(HmfData *, Mtx *, f32 mf[4][4]);
void func_8003BCBC_3C8BC(HmfModel *, f32);
void func_8003AFF4_3BBF4(HmfData *);
Gfx *func_800322BC_32EBC(s16 camera, Gfx *setup, Gfx *init);
void func_8003E65C_3F25C(u16);
void func_8008EFF8_8FBF8(Gfx **);
Gfx *func_8007CA0C_7D60C(Gfx *);
extern s32 D_800C9E60_CAA60;

void func_800268D0_274D0(void) {
    s16 var_a1;

    if (D_800FA620_FB220 == NULL) {
        D_800FA620_FB220 = func_80027138_27D38(sizeof(UnkLightData));
    }
    for (var_a1 = 0; var_a1 < 8; var_a1++) {
        D_800FA620_FB220->unk02[var_a1].stat = 0;
        D_800FA620_FB220->unk02[var_a1].r =
            D_800FA620_FB220->unk02[var_a1].g =
                D_800FA620_FB220->unk02[var_a1].b = 0x40;
        D_800FA620_FB220->unk02[var_a1].unk04 =
            D_800FA620_FB220->unk02[var_a1].unk05 = 0;
        D_800FA620_FB220->unk02[var_a1].unk06 = 100;
    }
    D_800FA620_FB220->unk00 = 1;
}

void func_80026994_27594(void) {
}

void func_8002699C_2759C(s16 arg0) {
    s16 var_s1;

    D_800F8424_F9024 = D_800FA620_FB220->unk40[D_800FDBE0_FE7E0][arg0];
    for (var_s1 = 0; var_s1 < D_800FA620_FB220->unk00 + 1; var_s1++) {
        Light *temp_s0 = &D_800F8424_F9024[var_s1];

        temp_s0->l.col[0] = temp_s0->l.colc[0] = D_800FA620_FB220->unk02[var_s1].r;
        temp_s0->l.col[1] = temp_s0->l.colc[1] = D_800FA620_FB220->unk02[var_s1].g;
        temp_s0->l.col[2] = temp_s0->l.colc[2] = D_800FA620_FB220->unk02[var_s1].b;
        if (D_800FA620_FB220->unk02[var_s1].stat & 1) {
            f32 sp10[4][4];
            f32 temp_f24 = D_800FA620_FB220->unk02[var_s1].unk04;
            f32 temp_f26 = D_800FA620_FB220->unk02[var_s1].unk05;
            f32 temp_f28 = D_800FA620_FB220->unk02[var_s1].unk06;
            f32 temp_f22;
            f32 temp_f20;
            f32 temp_f24_2;
            f32 temp_f0;

            func_800A40A8_A4CA8(sp10, &D_800FC88C_FD48C->lookAtMtx);
            temp_f22 = temp_f24 * sp10[0][0] + temp_f26 * sp10[1][0] + temp_f28 * sp10[2][0];
            temp_f20 = temp_f24 * sp10[0][1] + temp_f26 * sp10[1][1] + temp_f28 * sp10[2][1];
            temp_f24_2 = temp_f24 * sp10[0][2] + temp_f26 * sp10[1][2] + temp_f28 * sp10[2][2];
            temp_f0 = temp_f22 * temp_f22 + temp_f20 * temp_f20 + temp_f24_2 * temp_f24_2;
            temp_f0 = func_800B1830_B2430(temp_f0);
            temp_s0->l.dir[0] = (temp_f22 / temp_f0) * 120.0f;
            temp_s0->l.dir[1] = (temp_f20 / temp_f0) * 120.0f;
            temp_s0->l.dir[2] = (temp_f24_2 / temp_f0) * 120.0f;
        } else {
            temp_s0->l.dir[0] = D_800FA620_FB220->unk02[var_s1].unk04;
            temp_s0->l.dir[1] = D_800FA620_FB220->unk02[var_s1].unk05;
            temp_s0->l.dir[2] = D_800FA620_FB220->unk02[var_s1].unk06;
        }
    }
}

void func_80026C40_27840(void) {
    s16 var_a3;

    D_800F8424_F9024 = D_800FA620_FB220->unk40[D_800FDBE0_FE7E0][0];
    for (var_a3 = 0; var_a3 < D_800FA620_FB220->unk00 + 1; var_a3++) {
        D_800F8424_F9024[var_a3].l.col[0] = D_800F8424_F9024[var_a3].l.colc[0] = D_800FA620_FB220->unk02[var_a3].r;
        D_800F8424_F9024[var_a3].l.col[1] = D_800F8424_F9024[var_a3].l.colc[1] = D_800FA620_FB220->unk02[var_a3].g;
        D_800F8424_F9024[var_a3].l.col[2] = D_800F8424_F9024[var_a3].l.colc[2] = D_800FA620_FB220->unk02[var_a3].b;
    }
}

void func_80026D28_27928(s16 arg0) {
    if (arg0 >= 8) {
        arg0 = 7;
    }
    D_800FA620_FB220->unk00 = arg0;
}

void func_80026D50_27950(s16 arg0, u8 arg1, u8 arg2) {
    if (D_800FA620_FB220->unk00 >= arg0) {
        D_800FA620_FB220->unk02[arg0].stat &= ~arg1;
        D_800FA620_FB220->unk02[arg0].stat |= arg2;
    }
}

void func_80026DAC_279AC(s16 arg0, u8 arg1, u8 arg2, u8 arg3) {
    if (D_800FA620_FB220->unk00 >= arg0) {
        D_800FA620_FB220->unk02[arg0].r = arg1;
        D_800FA620_FB220->unk02[arg0].g = arg2;
        D_800FA620_FB220->unk02[arg0].b = arg3;
    }
}

void func_80026E00_27A00(s16 arg0, f32 arg1, f32 arg2, f32 arg3) {
    if (D_800FA620_FB220->unk00 >= arg0) {
        f32 temp_f0 = arg1 * arg1 + arg2 * arg2 + arg3 * arg3;

        temp_f0 = func_800B1830_B2430(temp_f0);
        D_800FA620_FB220->unk02[arg0].unk04 = (arg1 / temp_f0) * 120.0f;
        D_800FA620_FB220->unk02[arg0].unk05 = (arg2 / temp_f0) * 120.0f;
        D_800FA620_FB220->unk02[arg0].unk06 = (arg3 / temp_f0) * 120.0f;
    }
}

void func_80026F00_27B00(HmfData_UnkD0 *arg0) {
    Light *temp_s0 = &arg0->unk08[D_800FDBE0_FE7E0];

    temp_s0->l.col[0] = temp_s0->l.colc[0] = arg0->unk00;
    temp_s0->l.col[1] = temp_s0->l.colc[1] = arg0->unk01;
    temp_s0->l.col[2] = temp_s0->l.colc[2] = arg0->unk02;
    if (arg0->unk03 & 1) {
        f32 sp10[4][4];
        f32 temp_f22 = arg0->unk04;
        f32 temp_f26 = arg0->unk05;
        f32 temp_f28 = arg0->unk06;
        f32 temp_f24;
        f32 temp_f20;
        f32 temp_f22_2;
        f32 temp_f0;

        func_800A40A8_A4CA8(sp10, &D_800FC88C_FD48C->lookAtMtx);
        temp_f24 = temp_f22 * sp10[0][0] + temp_f26 * sp10[1][0] + temp_f28 * sp10[2][0];
        temp_f20 = temp_f22 * sp10[0][1] + temp_f26 * sp10[1][1] + temp_f28 * sp10[2][1];
        temp_f22_2 = temp_f22 * sp10[0][2] + temp_f26 * sp10[1][2] + temp_f28 * sp10[2][2];
        temp_f0 = temp_f24 * temp_f24 + temp_f20 * temp_f20 + temp_f22_2 * temp_f22_2;
        temp_f0 = func_800B1830_B2430(temp_f0);
        temp_s0->l.dir[0] = (temp_f24 / temp_f0) * 120.0f;
        temp_s0->l.dir[1] = (temp_f20 / temp_f0) * 120.0f;
        temp_s0->l.dir[2] = (temp_f22_2 / temp_f0) * 120.0f;
    } else {
        temp_s0->l.dir[0] = arg0->unk04;
        temp_s0->l.dir[1] = arg0->unk05;
        temp_s0->l.dir[2] = arg0->unk06;
    }
}

void func_800270C0_27CC0(HuAllocFunc malloc, HuFreeFunc free) {
    HuMallocHeader *newBlock;

    D_8010164C_10224C = malloc;
    D_800FD440_FE040 = free;

    if (D_800C9E50_CAA50) {
        func_8002742C_2802C();
    }

    newBlock = D_8010164C_10224C(sizeof(HuMallocHeader));
    D_800FC830_FD430 = newBlock;
    D_801027FC_1033FC = newBlock;

    newBlock->data = NULL;
    newBlock->tag = TAG_DELAYED_FREE;
    newBlock->prev = newBlock;
    newBlock->next = newBlock;

    D_800F64C0_F70C0 = 0;
}

void *func_80027138_27D38(s32 size) {
    return func_80027154_27D54(size, 0);
}

void *func_80027154_27D54(s32 size, s16 tag) {
    s32 alignedSize;
    void *data;
    HuMallocHeader *firstBlk;
    HuMallocHeader *newBlk;

    alignedSize = (size + 7) & ~7;
    data = D_8010164C_10224C(alignedSize + sizeof(HuMallocHeader));
    newBlk = (HuMallocHeader *)((s32)data + alignedSize);

    firstBlk = D_801027FC_1033FC;

    newBlk->prev = firstBlk;
    newBlk->next = firstBlk->next;
    firstBlk->next->prev = newBlk;
    firstBlk->next = newBlk;

    newBlk->tag = tag;
    newBlk->size = alignedSize;
    newBlk->data = data;
    newBlk->creationFrame = D_800FDC98_FE898;

    return newBlk->data;
}

void func_800271D8_27DD8(void *data) {
    HuMallocHeader *block = D_801027FC_1033FC->next;
    while (data != block->data) {
        block = block->next;
        if (block == D_800FC830_FD430) {
            return;
        }
    }
    func_80027230_27E30(block);
}

void func_80027230_27E30(HuMallocHeader *block) {
    D_800FD3E0_FDFE0 = block;

    block->next->prev = block->prev;
    block->prev->next = block->next;

    D_800FD440_FE040(block->data);
}

void func_80027274_27E74(s16 tag) {
    HuMallocHeader *prevBlk;
    HuMallocHeader *block;

    for (block = D_801027FC_1033FC->next; block != D_800FC830_FD430; block = block->next) {
        if (block->tag == tag) {
            if (block->tag != TAG_DELAYED_FREE) {
                prevBlk = block->prev;
                func_80027230_27E30(block);
                block = prevBlk;
            } else {
                if (--block->framesLeft == 0) {
                    prevBlk = block->prev;
                    func_80027230_27E30(block);
                    block = prevBlk;

                    if (--D_800F64C0_F70C0 <= 0) {
                        break;
                    }
                }
            }
        }
    }
}

void func_80027340_27F40(void *data) {
    HuMallocHeader *block;

    block = D_801027FC_1033FC->next;
    while (data != block->data) {
        block = block->next;
        if (block == D_800FC830_FD430) {
            return;
        }
    }

    block->tag = TAG_DELAYED_FREE;
    block->framesLeft = D_800FDBCA_FE7CA + 1;

    ++D_800F64C0_F70C0;
}

void func_800273A8_27FA8(s16 arg0) {
    HuMallocHeader *block;

    block = D_801027FC_1033FC->next;
    while (block != D_800FC830_FD430) {
        if (block->tag == arg0) {
            block->tag = TAG_DELAYED_FREE;
            block->framesLeft = D_800FDBCA_FE7CA + 1;
            ++D_800F64C0_F70C0;
        }
        block = block->next;
    }
}

void func_8002741C_2801C(void) {
    D_800C9E50_CAA50 = TRUE;
}

void func_8002742C_2802C(void) {
    HuMallocHeader *prevBlk;
    HuMallocHeader *block;

    block = D_801027FC_1033FC->next;
    while (block != D_800FC830_FD430) {
        prevBlk = block->prev;
        func_80027230_27E30(block);
        block = prevBlk->next;
    }

    D_800FD440_FE040((void *)D_800FC830_FD430);

    D_800F64C0_F70C0 = 0;
    D_800C9E50_CAA50 = FALSE;
}

void func_800274A4_280A4(void) {
    if (D_800C9E50_CAA50) {
        func_8002742C_2802C();
    } else if (D_800F64C0_F70C0 != 0) {
        func_80027274_27E74(TAG_DELAYED_FREE);
    }
}

s32 func_800274F0_280F0(s16 tag) {
    HuMallocHeader *block;
    s32 size;

    block = D_801027FC_1033FC->next;
    size = 0;
    while (block != D_800FC830_FD430) {
        if (block->tag == tag) {
            size += block->size;
        }
        block = block->next;
    }
    return size;
}

s32 func_80027544_28144(void) {
    HuMallocHeader *block;
    s32 size;

    block = D_801027FC_1033FC->next;
    size = 0;
    while (block != D_800FC830_FD430) {
        size += block->size;
        block = block->next;
    }
    return size;
}

void func_80027580_28180(void *data, s16 tag) {
    HuMallocHeader *block;

    block = D_801027FC_1033FC->next;
    while (data != block->data) {
        block = block->next;
        if (block == D_800FC830_FD430) {
            return;
        }
    }
    block->tag = tag;
}

s32 func_800275C4_281C4(void) {
    HuMallocHeader *block;
    s16 i;
    s16 count;
    s16 var_v1;
    s32 size;

    block = D_801027FC_1033FC->next;
    size = 0;
    count = 0;
    while (block != D_800FC830_FD430) {
        D_800F64D0_F70D0[count] = block->data;
        size += block->size;
        block = block->next;
        count++;
    }

    if ((D_800C9E52_CAA52 != 0) && (D_800C9E52_CAA52 != count)) {
        for (i = 0; i < count; i++) {
            for (var_v1 = 0; var_v1 < D_800C9E52_CAA52; var_v1++) {
                if (D_800FDEB0_FEAB0[var_v1] == D_800F64D0_F70D0[i])
                    break;
            }
            if (var_v1 == D_800C9E52_CAA52) {
                osSyncPrintf("%x\n", D_800F64D0_F70D0[i]);
            }
        }
    }

    D_800C9E52_CAA52 = count;
    for (i = 0; i < count; i++) {
        D_800FDEB0_FEAB0[i] = D_800F64D0_F70D0[i];
    }
    return size;
}

void func_800277B0_283B0(void *arg0, void *arg1, u16 arg2, u16 arg3, u16 arg4, u8 arg5) {
    s16 modelId;

    func_8002F960_30560(arg0, arg1, arg2, arg3, arg4, arg5);
    func_80038DD0_399D0();
    D_800FC834_FD434 = func_80027138_27D38(HU3D_MODEL_MAX * sizeof(HmfModel));
    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        D_800FC834_FD434[modelId].hmf = NULL;
    }
    func_8002FB6C_3076C();
    D_800FDC98_FE898 = 0;
    D_800FD848_FE448 = 0;
    D_800FDCD0_FE8D0 = 1;
    D_800FDC9C_FE89C = 0;
    D_800F94A4_FA0A4 = 1;
    D_800F8F80_F9B80[0] = D_800F8F80_F9B80[1] = 0;
}

s16 Hu3DModelCreate(u8 *data, u32 arg1) {
    HmfModel *modelP;
    HmfData *hmf;
    void *var_a1;
    s16 modelId;
    s16 var_a0;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (D_800FC834_FD434[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf("Model Entry Over!\n");
        return -1;
    }
    D_8010106C_101C6C = 10000 + modelId * 2;
    D_800FA1AA_FADAA = 10001 + modelId * 2;
    modelP = &D_800FC834_FD434[modelId];
    modelP->unk08 = 0xFF;
    hmf = modelP->hmf = func_80027138_27D38(sizeof(HmfData));
    hmf->unk0E = D_8010106C_101C6C;
    if (data[0] == 'M' && data[1] == 'T') {
        hmf->unk14 = 0;
        hmf->unk84 = 0;
        hmf->unk38 = 0;
        hmf->unkC8 = 0;
        if (data[2] == 'N' && data[3] == 'X') {
            modelP->unk02 = func_80038F0C_39B0C(data);
            arg1 &= ~(0x10 | 0x1);
        } else {
            var_a1 = data + 8;
            if (data[8] == 'M') {
                if (data[9] == 'T' && data[10] == 'N' && data[11] == 'X') {
                    modelP->unk02 = func_80038F0C_39B0C(var_a1);
                    arg1 &= ~0x11;
                    var_a1 = func_8001EB18_1F718(data + 12);
                } else {
                    modelP->unk02 = 0xFF;
                }
            } else {
                modelP->unk02 = 0xFF;
            }
            modelP->unk08 = func_8003BA2C_3C62C(data, var_a1);
        }
    } else {
        func_8001D190_1DD90(hmf, data, arg1);
        if (hmf->unk38 != 0) {
            func_80027580_28180(hmf->unk50, D_800FA1AA_FADAA);
            modelP->unk10 = func_8002D5B4_2E1B4(modelId);
        } else {
            modelP->unk10 = -1;
        }
        hmf->unk00 = (arg1 >> 10) & 7;
        modelP->unk18 = arg1;
        modelP->unk02 = func_80038E38_39A38(data, hmf);
        if (modelP->unk02 != 0xFF) {
            if (hmf->unk14 == 0) {
                func_8001D9D4_1E5D4(hmf);
            } else {
                goto skip;
            }
        }
    }
    if (hmf->unk14 == 0) {
        arg1 |= 4;
    }
skip:
    modelP->unk18 = arg1;
    if (arg1 & 8) {
        D_800FD440_FE040(data);
    }
    if (arg1 & 1) {
        D_800F64C4_F70C4 = modelP->unk18;
        func_8002FD38_30938(hmf);
    }
    hmf->unk0B = 1;
    if (arg1 & 0x10) {
        for (var_a0 = 0; var_a0 < hmf->unk10; var_a0++) {
            if (hmf->unk60[var_a0].unk50 & 0x06000000) {
                break;
            }
        }
        if (var_a0 == hmf->unk10) {
            func_80027274_27E74(D_8010106C_101C6C);
        }
    }
    modelP->unk40 =
        modelP->unk03 =
            modelP->unk48 =
                modelP->unk4C =
                    modelP->unk05 =
                        modelP->unk54 =
                            modelP->unk58 =
                                modelP->unk07 =
                                    modelP->unk60 = 0;
    modelP->unk5C = 1.0f;
    modelP->unk50 = 1.0f;
    modelP->unk44 = 1.0f;
    modelP->unk06 = -1;
    modelP->unk04 = -1;
    modelP->unk09 = -1;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    modelP->unk01 = -1;
    modelP->unk00 = 0;
    modelP->unkB4 = 0;
    modelP->unkB8 = 0;
    func_800B37C0_B43C0(modelP->mtx);
    return modelId;
}

s32 func_80027D3C_2893C(s16 linkMdlId) {
    HmfModel *modelP;
    s16 modelId;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (D_800FC834_FD434[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf("Model Entry Over!\n");
        return -1;
    }
    modelP = &D_800FC834_FD434[modelId];
    modelP->hmf = D_800FC834_FD434[linkMdlId].hmf;
    modelP->unk18 = D_800FC834_FD434[linkMdlId].unk18;
    modelP->unk00 = D_800FC834_FD434[linkMdlId].unk00;
    modelP->unk10 = D_800FC834_FD434[linkMdlId].unk10;
    modelP->unk02 = D_800FC834_FD434[linkMdlId].unk02;
    modelP->hmf->unk0B++;
    modelP->unk40 =
        modelP->unk03 =
            modelP->unk48 =
                modelP->unk4C =
                    modelP->unk05 =
                        modelP->unk54 =
                            modelP->unk58 =
                                modelP->unk07 =
                                    modelP->unk60 = 0;
    modelP->unk5C = 1.0f;
    modelP->unk50 = 1.0f;
    modelP->unk44 = 1.0f;
    modelP->unk06 = -1;
    modelP->unk04 = -1;
    modelP->unk09 = -1;
    modelP->unk08 = -1;
    modelP->unkB4 = 0;
    modelP->unkB8 = 0;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    modelP->unk01 = -1;
    func_800B37C0_B43C0(modelP->mtx);
    return modelId;
}

s32 func_80027FA4_28BA4(s32 attr, void *dl, s32 mode) {
    HmfModel *modelP;
    HmfData *hmf;
    s16 modelId;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (D_800FC834_FD434[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf("Model Entry Over!\n");
        return -1;
    }
    D_8010106C_101C6C = 10000 + modelId * 2;
    D_800FA1AA_FADAA = 10001 + modelId * 2;
    modelP = &D_800FC834_FD434[modelId];
    hmf = modelP->hmf = func_80027154_27D54(sizeof(HmfData), D_800FA1AA_FADAA);
    hmf->unk0E = D_8010106C_101C6C;
    hmf->unk3C = dl;
    hmf->unk0B = 1;
    hmf->unk00 = ((u32)attr >> 10) & 7;
    modelP->unk70 = 0;
    modelP->hmf->unk98 = NULL;
    modelP->unk08 = 0xFF;
    modelP->unk18 = attr | 1;
    modelP->unk40 =
        modelP->unk03 =
            modelP->unk48 =
                modelP->unk4C =
                    modelP->unk05 =
                        modelP->unk54 = 0;
    modelP->unk50 = 1.0f;
    modelP->unk44 = 1.0f;
    modelP->unk04 = -1;
    modelP->unk02 = -1;
    modelP->unk09 = -1;
    modelP->unkB4 = 0;
    modelP->unkB8 = 0;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    switch (mode & 6) {
        case 4:
            func_800B37C0_B43C0(modelP->mtx);
            hmf->unk3C = func_80027154_27D54(4, D_800FA1AA_FADAA);
            hmf->unk3C->unk00[0] = dl;
            hmf->unk60 = func_80027154_27D54(0x68, D_800FA1AA_FADAA);
            hmf->unk10 = 1;
            hmf->unk14 = 1;
            hmf->unk38 = 0;
            hmf->unkC8 = NULL;
            hmf->unk60->unk50 = 0;
            hmf->unk60->unk20 = -1;
            hmf->unk60->unk5C = -1;
            hmf->unk60->unk60 = 0;
            hmf->unkB4 = 0;
            hmf->unk0A = 0;
            hmf->unkD4 = func_80025884_26484;
            hmf->unkD8 = func_800B2060_B2C60;
            hmf->unk60->unk42 = hmf->unk60->unk44 = hmf->unk60->unk46 = -0x8000;
            hmf->unk60->unk48 = hmf->unk60->unk4A = hmf->unk60->unk4C = -0x8000;
        case 0:
        case 2:
            modelP->unk01 = -1;
            break;
        case 6:
            modelP->unk01 = 0;
            break;
    }
    modelP->unk00 = mode | 1;
    return modelId;
}

s16 func_800282D4_28ED4(s16 arg0, s8 arg1) {
    s16 idx = func_80027D3C_2893C(arg0);

    if (idx < 0) {
        return -1;
    }
    D_800FC834_FD434[idx].unk00 = arg1;
    return idx;
}

void func_80028334_28F34(s16 id, u8 arg1) {
    HmfModel *model = &D_800FC834_FD434[id];

    u8 flags = (model->unk00 & 0xF9) | 1;

    model->unk00 = arg1 | flags;
    if (arg1 == 6) {
        model->unk01 = 0;
    } else {
        model->unk01 = 0xFF;
    }
}

s16 func_8002838C_28F8C(s32 arg0, void (*arg1)(Gfx **, s32, s32), u8 arg2) {
    s16 idx = func_80027FA4_28BA4(arg0, NULL, arg2);
    HmfModel *var_v1 = &D_800FC834_FD434[idx];

    var_v1->unk70 = arg1;
    return idx;
}

void func_800283DC_28FDC(s16 id) {
    HmfData *hmf;
    s16 i;

    if (D_800FC834_FD434[id].hmf == NULL) {
        return;
    }
    if (D_800FC834_FD434[id].unk09 != 0xFF && D_800FC834_FD434[id].unk14 != 0.0f) {
        hmf = D_800FC834_FD434[id].unk6C;
    } else {
        hmf = D_800FC834_FD434[id].hmf;
    }
    D_800FC834_FD434[id].hmf = NULL;
    if (D_800FC834_FD434[id].unk00 & 1) {
        if (--hmf->unk0B == 0) {
            func_800273A8_27FA8(hmf->unk0E);
            func_800273A8_27FA8(hmf->unk0E + 1);
        }
        return;
    }
    if ((u8)D_800FC834_FD434[id].unk00 != 0) {
        return;
    }
    if (--hmf->unk0B != 0) {
        return;
    }
    func_800273A8_27FA8(hmf->unk0E);
    func_800273A8_27FA8(hmf->unk0E + 1);
    func_8003CDAC_3D9AC(hmf);
    if (hmf->unk38 != 0) {
        func_8002F1D0_2FDD0(D_800FC834_FD434[id].unk10);
    }
    if (D_800FC834_FD434[id].unk08 != 0xFF) {
        func_8003BAD8_3C6D8(D_800FC834_FD434[id].unk08);
    }
    if (hmf->unkC8 != NULL) {
        for (i = 0; i < hmf->unk2A; i++) {
            func_8003E888_3F488(hmf->unkC8[i]);
        }
    }
    func_80027340_27F40(hmf);
    if (D_800FC834_FD434[id].unk02 != 0xFF) {
        func_80039018_39C18(D_800FC834_FD434[id].unk02);
    }
}

void func_8002864C_2924C(void) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        if (D_800FC834_FD434[i].hmf != NULL) {
            func_800283DC_28FDC(i);
        }
    }
    func_8003EA44_3F644();
    func_8003E984_3F584();
    func_8003BAF0_3C6F0();
    func_8002F1A4_2FDA4();
    func_80039074_39C74();
    func_8002C5D8_2D1D8();
    D_800F8F80_F9B80[0] = D_800F8F80_F9B80[1] = 0;
}

typedef struct {
    /* 0x00 */ f32 v[8];
} UnkHmfJitterTbl;

extern const UnkHmfJitterTbl D_800D2210_D2E10;

INCLUDE_ASM("asm/nonmatchings/274D0", func_800286FC_292FC);

Gfx *func_80029368_29F68(Gfx *arg0, s16 arg1, u16 arg2) {
    s16 i;

    for (i = 0; i < D_800F8710_F9310[arg1]; i++) {
        HmfModel *temp_s0 = &D_800FC834_FD434[D_800FCA00_FD600[arg1][i]];

        if (!(temp_s0->unk01 & arg2) && arg2 != 0) {
            continue;
        }
        D_800F9564_FA164 = D_800FCA00_FD600[arg1][i];
        if (temp_s0->hmf->unk00 != D_800FA5D8_FB1D8) {
            gDPFullSync(D_800FDBCC_FE7CC++);
            gSPEndDisplayList(D_800FDBCC_FE7CC++);
            func_8001D054_1DC54(arg0, D_800FA5D8_FB1D8, 0, NULL, 0);
            D_800FA5D8_FB1D8 = temp_s0->hmf->unk00;
            arg0 = D_800FDBCC_FE7CC;
        }
        if (temp_s0->unk70 != NULL) {
            temp_s0->unk70(&D_800FDBCC_FE7CC, (s32)D_800FC88C_FD48C, (s32)D_800FD2A8_FDEA8);
        } else if (temp_s0->hmf->unk3C != NULL) {
            gSPDisplayList(D_800FDBCC_FE7CC++, temp_s0->hmf->unk3C);
        }
    }
    return arg0;
}

void func_80029558_2A158(void) {
    s16 i;

    func_8002741C_2801C();
    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        D_800FC834_FD434[i].hmf = NULL;
    }
    D_800C9B80_CA780 = NULL;
    D_800F64B2_F70B2 = 0;
    D_800FDBE0_FE7E0 = 0;
    D_800FDCD0_FE8D0 = 0;
}

void func_800295D4_2A1D4(u32 arg0, u32 arg1) {
    gSPSegment(D_800FDBCC_FE7CC++, 0x00, 0x00000000);
    gSPDisplayList(D_800FDBCC_FE7CC++, D_800C9F60_CAB60);
    gDPSetDepthImage(D_800FDBCC_FE7CC++, arg1);
    gDPSetColorImage(D_800FDBCC_FE7CC++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, arg1);
    gSPDisplayList(D_800FDBCC_FE7CC++, D_800C9FB8_CABB8);
    gDPSetColorImage(D_800FDBCC_FE7CC++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, arg0);
    if (D_800F94A4_FA0A4 != 0) {
        gDPSetFillColor(D_800FDBCC_FE7CC++, PACK_FILL_COLOR(D_800C9B70_CA770, D_800C9B71_CA771, D_800C9B72_CA772, 1));
        gSPDisplayList(D_800FDBCC_FE7CC++, D_800C9FE8_CABE8);
    }
}

void func_80029708_2A308(u8 arg0) {
    D_800F94A4_FA0A4 = arg0;
}

void func_80029714_2A314(s16 idx, f32 x, f32 y, f32 z) {
    if (D_800FC834_FD434[idx].hmf != NULL) {
        D_800FC834_FD434[idx].pos.x = x;
        D_800FC834_FD434[idx].pos.y = y;
        D_800FC834_FD434[idx].pos.z = z;
    }
}

void func_80029760_2A360(s16 idx, Vec *arg1) {
    arg1->x = D_800FC834_FD434[idx].pos.x;
    arg1->y = D_800FC834_FD434[idx].pos.y;
    arg1->z = D_800FC834_FD434[idx].pos.z;
}

void func_8002979C_2A39C(s16 idx, f32 x, f32 y, f32 z) {
    if (D_800FC834_FD434[idx].hmf != NULL) {
        D_800FC834_FD434[idx].rot.x = x;
        D_800FC834_FD434[idx].rot.y = y;
        D_800FC834_FD434[idx].rot.z = z;
    }
}

void func_800297E8_2A3E8(s16 idx, f32 x, f32 y, f32 z) {
    if (D_800FC834_FD434[idx].hmf != NULL) {
        D_800FC834_FD434[idx].scale.x = x;
        D_800FC834_FD434[idx].scale.y = y;
        D_800FC834_FD434[idx].scale.z = z;
    }
}

void func_80029834_2A434(s16 mask, s32 attr) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        HmfModel *model = &D_800FC834_FD434[i];

        if (model->hmf != NULL) {
            model->unk18 = attr | (model->unk18 & ~mask);
        }
    }
}

void func_800298A4_2A4A4(s16 modelId, s32 mask, s32 attr) {
    HmfModel *model = &D_800FC834_FD434[modelId];

    if (model->hmf != NULL) {
        model->unk18 = attr | (model->unk18 & ~mask);
    }
}

void HmfModelObjAttrSet(s16 idx, s32 arg1, s32 arg2) {
    HmfData *temp_a3 = D_800FC834_FD434[idx].hmf;
    s16 var_t0;

    for (var_t0 = 0; var_t0 < temp_a3->unk10; var_t0++) {
        temp_a3->unk60[var_t0].unk50 &= ~arg1;
        temp_a3->unk60[var_t0].unk50 |= arg2;
    }
}

void func_80029988_2A588(s16 idx, s32 arg1, s32 arg2, s32 arg3) {
    HmfData *temp_s0 = D_800FC834_FD434[idx].hmf;
    s16 temp_v0 = func_80038398_38F98(temp_s0, arg1);

    if (temp_v0 >= 0) {
        temp_s0->unk60[temp_v0].unk50 &= ~arg2;
        temp_s0->unk60[temp_v0].unk50 |= arg3;
    }
}

void func_80029A34_2A634(s16 modelId, const char *name, s16 modelId2) {
    func_8003847C_3907C(D_800FC834_FD434[modelId].hmf, name, D_800FC834_FD434[modelId2].hmf);
}

void func_80029A8C_2A68C(s16 modelId) {
    func_800298A4_2A4A4(modelId, 1, 1);
    D_800F64C4_F70C4 = D_800FC834_FD434[modelId].unk18;
    if (func_800308D8_314D8(D_800FC834_FD434[modelId].hmf) != 0) {
        func_8002A00C_2AC0C(modelId);
    }
}

s32 func_80029AFC_2A6FC(s16 arg0) {
    if (D_800FC834_FD434[arg0].hmf->unk0A != 0) {
        func_800273A8_27FA8(D_800FC834_FD434[arg0].hmf->unk0E);
    } else {
        func_80027274_27E74(D_800FC834_FD434[arg0].hmf->unk0E);
    }
}

void func_80029B80_2A780(s16 arg0, s16 arg1) {
    HmfModel *model = &D_800FC834_FD434[arg0];

    model->unk02 = D_800FC834_FD434[arg1].unk02;
    model->unk03 = 0;
    model->unk48 = model->unk40 = 0.0f;
    model->unk44 = 1.0f;
    model->unk04 = 0xFF;
}

void func_80029BF0_2A7F0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    HmfModel *temp_a0;

    temp_a0 = &D_800FC834_FD434[arg0];
    if (temp_a0->unk04 != 0xFF) {
        temp_a0->unk02 = temp_a0->unk04;
        temp_a0->unk40 = temp_a0->unk4C;
        temp_a0->unk03 = temp_a0->unk05;
        temp_a0->unk48 = temp_a0->unk54;
    }
    temp_a0->unk04 = (u8)arg1;
    temp_a0->unk4C = arg2;
    temp_a0->unk0E = (u16)0;
    temp_a0->unk0C = arg3;
    temp_a0->unk05 = (u8)arg4;
    temp_a0->unk54 = 0.0f;
}

void func_80029C74_2A874(s16 arg0, f32 arg1) {
    HmfModel *model = &D_800FC834_FD434[arg0];
    f32 max = D_800F92B4_F9EB4[model->unk02].unk02;

    if (max < arg1) {
        model->unk40 = max;
    } else {
        model->unk40 = arg1;
    }
}

f32 func_80029CE4_2A8E4(s16 modelId) {
    return D_800FC834_FD434[modelId].unk40;
}

f32 func_80029D0C_2A90C(s16 modelId) {
    return D_800F92B4_F9EB4[D_800FC834_FD434[modelId].unk02].unk02;
}

f32 func_80029D5C_2A95C(s16 model) {
    if (D_800FC834_FD434[model].unk58 < 0.0f) {
        return 0.0f;
    }
    return D_800FC834_FD434[model].unk58;
}

f32 func_80029DA4_2A9A4(s16 arg0) {
    if (D_800FC834_FD434[arg0].unk58 < 0.0f) {
        return 0.0f;
    }
    return D_800F92B4_F9EB4[D_800FC834_FD434[arg0].unk06].unk02;
}

s16 func_80029E14_2AA14(s16 modelId) {
    return D_800FC834_FD434[modelId].unk02;
}

f32 func_80029E3C_2AA3C(s16 idx) {
    if (D_800FC834_FD434[idx].unk04 == 0xFF) {
        return -1.0f;
    }
    return D_800FC834_FD434[idx].unk4C;
}

void func_80029E80_2AA80(s16 modelId, s16 mask, s16 attr) {
    HmfModel *model = &D_800FC834_FD434[modelId];

    model->unk03 = (model->unk03 & ~mask) | attr;
    if (model->unk04 != 0xFF) {
        model->unk05 = (model->unk05 & ~mask) | attr;
    }
}

void func_80029EDC_2AADC(s16 modelId, s16 layer) {
    D_800FC834_FD434[modelId].unk01 = layer;
}

s16 func_80029F04_2AB04(s16 modelId) {
    return D_800FC834_FD434[modelId].unk01;
}

void func_80029F2C_2AB2C(s16 modelId, u32 attr) {
    func_800298A4_2A4A4(modelId, 0x1C00, attr);
    D_800FC834_FD434[modelId].hmf->unk00 = (attr >> 10) & 7;
}

void func_80029F94_2AB94(s16 modelId, f32 speed) {
    D_800FC834_FD434[modelId].unk48 = speed;
}

void func_80029FBC_2ABBC(s16 modelId, f32 speed) {
    D_800FC834_FD434[modelId].unk54 = speed;
}

void func_80029FE4_2ABE4(s16 model, f32 arg1) {
    HmfModel *temp = &D_800FC834_FD434[model];

    temp->unk44 = arg1;
}

// officially named "DynamicFree"
void func_8002A00C_2AC0C(s16 arg0) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 count;
    s16 i;
    s16 j;

    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        src = hmf->unk40;
        if ((Vtx_t *)hmf->unk44[i] == src) {
            count = hmf->unk18;
            hmf->unk44[i] = func_80027154_27D54(count * sizeof(Vtx_t), hmf->unk0E + 1);
            dst = (Vtx_t *)hmf->unk44[i];
            for (j = 0; j < count; j++) {
                *dst++ = *src++;
            }
        }
    }
}

void func_8002A15C_2AD5C(s16 idx, s16 other, f32 t) {
    HmfData *hmf = D_800FC834_FD434[idx].hmf;
    Vtx_tn *src = hmf->unk40;
    Vtx_tn *src2 = D_800FC834_FD434[other].hmf->unk40;
    Vtx_tn *dst = (Vtx_tn *)hmf->unk44[D_800FDBE0_FE7E0];
    s16 count;
    s16 i;

    count = hmf->unk18;
    for (i = 0; i < count; i++, dst++) {
        *dst = *src;
        if (src->ob[0] != src2->ob[0] || src->ob[1] != src2->ob[1] || src->ob[2] != src2->ob[2]) {
            dst->ob[0] = src->ob[0] * t + src2->ob[0] * (1.0f - t);
            dst->ob[1] = src->ob[1] * t + src2->ob[1] * (1.0f - t);
            dst->ob[2] = src->ob[2] * t + src2->ob[2] * (1.0f - t);
            dst->n[0] = src->n[0] * t + src2->n[0] * (1.0f - t);
            dst->n[1] = src->n[1] * t + src2->n[1] * (1.0f - t);
            dst->n[2] = src->n[2] * t + src2->n[2] * (1.0f - t);
        }
        src++;
        src2++;
    }
}

void func_8002A3EC_2AFEC(s16 arg0, s16 arg1, f32 arg2, const char *name, s32 arg4) {
    HmfData *hmf0 = D_800FC834_FD434[arg0].hmf;
    HmfData *hmf1 = D_800FC834_FD434[arg1].hmf;
    s16 idx0 = func_80038398_38F98(hmf0, name);
    s16 idx1 = func_80038398_38F98(hmf1, name);

    if (idx0 == -1 || idx1 == -1) {
        return;
    }
    func_8002A5D4_2B1D4(hmf0, hmf1, arg2, idx0, idx1, arg4);
}

void func_8002A4E0_2B0E0(s16 arg0, s16 arg1, f32 arg2, const char *name0, const char *name1, s32 arg5) {
    HmfData *hmf0 = D_800FC834_FD434[arg0].hmf;
    HmfData *hmf1 = D_800FC834_FD434[arg1].hmf;
    s16 idx0 = func_80038398_38F98(hmf0, name0);
    s16 idx1 = func_80038398_38F98(hmf1, name1);

    if (idx0 == -1 || idx1 == -1) {
        return;
    }
    func_8002A5D4_2B1D4(hmf0, hmf1, arg2, idx0, idx1, arg5);
}

void func_8002A5D4_2B1D4(HmfData *arg0, HmfData *arg1, f32 t, s16 idx0, s16 idx1, s32 all) {
    Vtx_tn *src;
    Vtx_tn *src2;
    Vtx_tn *dst;
    s16 start;
    s16 count;
    s16 i;

    start = 0;
    if (all) {
        src = arg0->unk40;
        dst = (Vtx_tn *)arg0->unk44[D_800FDBE0_FE7E0];
        start = arg0->unk60[idx0].unk28;
        for (i = 0; i < start; i++) {
            *dst++ = *src++;
        }
    }
    src = (Vtx_tn *)arg0->unk40 + arg0->unk60[idx0].unk28;
    src2 = (Vtx_tn *)arg1->unk40 + arg1->unk60[idx1].unk28;
    dst = (Vtx_tn *)arg0->unk44[D_800FDBE0_FE7E0] + arg0->unk60[idx0].unk28;
    count = arg0->unk60[idx0].unk2A;
    for (i = 0; i < count; i++, dst++) {
        *dst = *src;
        if (src->ob[0] != src2->ob[0] || src->ob[1] != src2->ob[1] || src->ob[2] != src2->ob[2]) {
            dst->ob[0] = src->ob[0] * t + src2->ob[0] * (1.0f - t);
            dst->ob[1] = src->ob[1] * t + src2->ob[1] * (1.0f - t);
            dst->ob[2] = src->ob[2] * t + src2->ob[2] * (1.0f - t);
            dst->n[0] = src->n[0] * t + src2->n[0] * (1.0f - t);
            dst->n[1] = src->n[1] * t + src2->n[1] * (1.0f - t);
            dst->n[2] = src->n[2] * t + src2->n[2] * (1.0f - t);
        }
        src++;
        src2++;
    }
    if (all) {
        start += count;
        count = arg0->unk18;
        for (i = start; i < count; i++) {
            *dst++ = *src++;
        }
    }
}

void func_8002A9E8_2B5E8(s16 arg0) {
    D_800CA028_CAC28 = arg0;
}

void *func_8002A9F4_2B5F4(s16 model, s32 name) {
    HmfData *hmf = D_800FC834_FD434[model].hmf;
    s16 obj = func_80038398_38F98(hmf, name);
    s16 i;
    s16 j;
    s16 cnt;

    if ((s32)hmf->unk80 != -1) {
        for (i = 0; i < hmf->unk16; i++) {
            cnt = hmf->unk80[i].unk00;
            for (j = 0; j < cnt; j++) {
                if (hmf->unk80[i].unk50[j] == obj) {
                    break;
                }
            }
            if (j != cnt) {
                break;
            }
        }
        if (i == hmf->unk16) {
            return (void *)-1;
        }
        return &hmf->unk80[i];
    }
    for (i = 0; i < hmf->unk64; i++) {
        if (hmf->unk68[i].unk00 == obj) {
            break;
        }
    }
    if (i == hmf->unk64) {
        return (void *)-1;
    }
    return &hmf->unk68[i];
}

void func_8002AC10_2B810(s16 arg0, f32 arg1, f32 arg2, s32 arg3) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;

    if (hmf != NULL) {
        switch (arg3 & 0xF) {
            case 0:
                func_8002AF2C_2BB2C(hmf, arg1, arg2, 0, hmf->unk1A);
                break;
            case 1:
                func_8002B184_2BD84(hmf, arg1, arg2, 0, hmf->unk1A);
                break;
            case 2:
                func_8002B4C4_2C0C4(hmf, arg1, arg2, 0, hmf->unk1A);
                break;
        }
    }
}

void func_8002ACF0_2B8F0(s16 arg0, f32 arg1, f32 arg2, s32 name, s32 flags) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 idx;
    s16 i;
    s16 n;
    u8 mode = flags;

    if (hmf == NULL) {
        return;
    }
    idx = func_80038398_38F98(hmf, name);
    if (idx == -1) {
        return;
    }
    if (flags & 0x80) {
        src = hmf->unk40;
        dst = &hmf->unk44[D_800FDBE0_FE7E0]->v;
        n = (u16)hmf->unk18;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    switch (mode & 0xF) {
        case 0:
            func_8002AF2C_2BB2C(hmf, arg1, arg2, hmf->unk60[idx].unk2C, hmf->unk60[idx].unk2E);
            break;
        case 1:
            func_8002B184_2BD84(hmf, arg1, arg2, hmf->unk60[idx].unk2C, hmf->unk60[idx].unk2E);
            break;
        case 2:
            func_8002B4C4_2C0C4(hmf, arg1, arg2, hmf->unk60[idx].unk2C, hmf->unk60[idx].unk2E);
            break;
    }
}

void func_8002AF2C_2BB2C(HmfData *hmf, f32 arg1, f32 arg2, s32 arg3, u16 arg4) {
    UnkHmfVtxGroup *grp = (UnkHmfVtxGroup *)hmf->unkB0 + (u16)arg3;
    Vtx_t *src;
    Vtx_t *dst;
    f32 scale = 1.0f - arg1;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 ox;
    s16 oy;
    s16 oz;
    s16 n;
    s16 idx;
    s16 *p;
    s16 i;
    s16 j;

    for (i = 0; i < arg4; i++) {
        cx = grp->unk0C;
        cy = grp->unk10;
        cz = grp->unk14;
        ox = cx * arg2;
        oy = cy * arg2;
        oz = cz * arg2;
        n = grp->unk00 & 0x7F;
        p = grp->unk02;
        for (j = 0; j < n; j++) {
            idx = *p;
            src = (Vtx_t *)hmf->unk40 + idx;
            dst = &hmf->unk44[D_800FDBE0_FE7E0][idx].v;
            dst->ob[0] = (src->ob[0] - cx) * scale + ox;
            dst->ob[1] = (src->ob[1] - cy) * scale + oy;
            dst->ob[2] = (src->ob[2] - cz) * scale + oz;
            p++;
        }
        grp++;
    }
}

INCLUDE_RODATA("asm/nonmatchings/274D0", D_800D2210_D2E10);

void func_8002B184_2BD84(HmfData *hmf, f32 arg1, f32 arg2, s32 arg3, u16 arg4) {
    UnkHmfJitterTbl tbl = D_800D2210_D2E10;
    UnkHmfVtxGroup *grp = (UnkHmfVtxGroup *)hmf->unkB0 + (u16)arg3;
    Vtx_t *src;
    Vtx_t *dst;
    f32 scale = 1.0f - arg1;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 ox;
    s16 oy;
    s16 oz;
    s16 n;
    s16 idx;
    s16 *p;
    s16 i;
    s16 j;

    for (i = 0; i < arg4; i++) {
        cx = grp->unk0C;
        cy = grp->unk10;
        cz = grp->unk14;
        if (arg2 == 1.0f) {
            ox = cx * arg2;
            oy = cy * arg2;
            oz = cz * arg2;
        } else {
            ox = cx * arg2 * tbl.v[i & 7];
            oy = cy * arg2 * tbl.v[i & 7];
            oz = cz * arg2 * tbl.v[i & 7];
        }
        n = grp->unk00 & 0x7F;
        p = grp->unk02;
        for (j = 0; j < n; j++) {
            idx = *p;
            src = (Vtx_t *)hmf->unk40 + idx;
            dst = &hmf->unk44[D_800FDBE0_FE7E0][idx].v;
            dst->ob[0] = (src->ob[0] - cx) * scale + ox;
            dst->ob[1] = (src->ob[1] - cy) * scale + oy;
            dst->ob[2] = (src->ob[2] - cz) * scale + oz;
            p++;
        }
        grp++;
    }
}

void func_8002B4C4_2C0C4(HmfData *hmf, f32 progress, f32 distance, s32 first, u16 num) {
    UnkHmfJitterTbl tbl = D_800D2210_D2E10;
    UnkHmfVtxGroup *grp = (UnkHmfVtxGroup *)hmf->unkB0 + (u16)first;
    f32 scale = 1.0f - progress;
    f32 sin = func_800B83C0_B8FC0(D_800CA02C_CAC2C);
    f32 cos = func_800B7890_B8490(D_800CA02C_CAC2C);
    Vtx_t *src;
    Vtx_t *dst;
    s16 idx;
    s16 *p;
    f32 vx;
    f32 vy;
    f32 vz;
    s16 x;
    s16 y;
    s16 z;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 count;
    s16 i;
    s16 j;

    for (i = 0; i < num; i++) {
        x = grp->unk0C;
        y = grp->unk10;
        z = grp->unk14;
        if (distance == 1.0f) {
            dx = x * distance;
            dy = y * distance;
            dz = z * distance;
        } else {
            dx = x * distance * tbl.v[i & 7];
            dy = y * distance * tbl.v[i & 7];
            dz = z * distance * tbl.v[i & 7];
        }
        count = grp->unk00 & 0x7F;
        p = grp->unk02;
        switch (i & 3) {
            case 0:
            case 2:
                for (j = 0; j < count; j++) {
                    idx = *p;
                    src = (Vtx_t *)hmf->unk40 + idx;
                    dst = &hmf->unk44[D_800FDBE0_FE7E0][idx].v;
                    vx = src->ob[0] - x;
                    vy = src->ob[1] - y;
                    vz = src->ob[2] - z;
                    dst->ob[0] = vx * scale + dx;
                    dst->ob[1] = (vy * cos + vz * sin) * scale + dy;
                    dst->ob[2] = (-vy * sin + vz * cos) * scale + dz;
                    p++;
                }
                break;
            case 1:
                for (j = 0; j < count; j++) {
                    idx = *p;
                    src = (Vtx_t *)hmf->unk40 + idx;
                    dst = &hmf->unk44[D_800FDBE0_FE7E0][idx].v;
                    vx = src->ob[0] - x;
                    vy = src->ob[1] - y;
                    vz = src->ob[2] - z;
                    dst->ob[0] = (vx * cos - vz * sin) * scale + dx;
                    dst->ob[1] = vy * scale + dy;
                    dst->ob[2] = (vx * sin + vz * cos) * scale + dz;
                    p++;
                }
                break;
            case 3:
                for (j = 0; j < count; j++) {
                    idx = *p;
                    src = (Vtx_t *)hmf->unk40 + idx;
                    dst = &hmf->unk44[D_800FDBE0_FE7E0][idx].v;
                    vx = src->ob[0] - x;
                    vy = src->ob[1] - y;
                    vz = src->ob[2] - z;
                    dst->ob[0] = (vx * cos + vy * sin) * scale + dx;
                    dst->ob[1] = (-vx * sin + vy * cos) * scale + dy;
                    dst->ob[2] = vz * scale + dz;
                    p++;
                }
                break;
        }
        grp++;
    }
}

void func_8002BB4C_2C74C(s16 arg0, char *arg1, char *arg2) {
    HmfData_Unk84_Entry2 *found = NULL;
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    u16 hash;
    s16 i;

    hash = func_8001F4AC_200AC(arg2);
    for (i = 0; i < 128; i++) {
        if (D_800FD89C_FE49C[i].unk_24 != 0 && D_800FD89C_FE49C[i].unk_24 == hash && func_800B0FD0_B1BD0(D_800FD89C_FE49C[i].unk_00, arg2) == 0) {
            found = &D_800FD89C_FE49C[i];
            break;
        }
    }
    hash = func_8001F4AC_200AC(arg1);
    for (i = 0; i < hmf->unk12; i++) {
        if (hmf->unk84[i].unkC->unk_24 == hash) {
            hmf->unk84[i].unkC = found;
        }
    }
}

void func_8002BCA8_2C8A8(s16 arg0, f32 du, f32 dv, s32 w, s32 h) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    u16 u;
    u16 v;
    u16 ws;
    u16 hs;
    s16 i;
    s16 n;

    if (hmf == NULL) {
        return;
    }
    src = hmf->unk40;
    dst = &hmf->unk44[D_800FDBE0_FE7E0]->v;
    n = (u16)hmf->unk18;
    ws = w << 5;
    hs = h << 5;
    u = du * 32.0f;
    v = dv * 32.0f;
    if (du < 0.0f) {
        du = -du;
    }
    if (dv < 0.0f) {
        dv = -dv;
    }
    if (du * 32.0f > ws) {
        u %= ws;
    }
    if (dv * 32.0f > hs) {
        v %= hs;
    }
    for (i = 0; i < n; i++) {
        dst->tc[0] = u + src->tc[0];
        dst->tc[1] = v + src->tc[1];
        src++;
        dst++;
    }
}

void func_8002BED4_2CAD4(s16 arg0, f32 du, f32 dv, u16 w, u16 h, s32 name, u8 reset) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    u16 u;
    u16 v;
    s16 i;
    s16 n;
    s16 idx;

    if (hmf == NULL) {
        return;
    }
    if (reset) {
        src = hmf->unk40;
        dst = &hmf->unk44[D_800FDBE0_FE7E0]->v;
        n = (u16)hmf->unk18;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    idx = func_80038398_38F98(hmf, name);
    n = (u16)hmf->unk60[idx].unk2A;
    src = (Vtx_t *)hmf->unk40 + hmf->unk60[idx].unk28;
    dst = &hmf->unk44[D_800FDBE0_FE7E0][hmf->unk60[idx].unk28].v;
    w <<= 5;
    h <<= 5;
    u = du * 32.0f;
    v = dv * 32.0f;
    if (du < 0.0f) {
        du = -du;
    }
    if (dv < 0.0f) {
        dv = -dv;
    }
    if (du * 32.0f > w) {
        u %= w;
    }
    if (dv * 32.0f > h) {
        v %= h;
    }
    for (i = 0; i < n; i++) {
        dst->tc[0] = u + src->tc[0];
        dst->tc[1] = v + src->tc[1];
        src++;
        dst++;
    }
}

void func_8002C20C_2CE0C(s16 arg0, s32 arg1, u8 r, u8 g, u8 b, u8 reset) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 i;
    s16 n;

    if (hmf == NULL) {
        return;
    }
    if (reset) {
        src = hmf->unk40;
        dst = &hmf->unk44[D_800FDBE0_FE7E0]->v;
        n = (u16)hmf->unk18;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    i = func_80038398_38F98(hmf, arg1);
    n = (u16)hmf->unk60[i].unk2A;
    src = &hmf->unk44[D_800FDBE0_FE7E0][hmf->unk60[i].unk28].v;
    for (i = 0; i < n; i++) {
        src->cn[0] = r;
        src->cn[1] = g;
        src->cn[2] = b;
        src++;
    }
}

void func_8002C3A0_2CFA0(s16 arg0) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    HmfModelData_Unk64_Unk60_Struct *obj;
    HmfModelData_Unk64_Unk60_Unk54_Struct *entry;
    s16 i, j, k;
    s16 n;
    u16 tmp16;
    f32 tmpf;

    for (i = 0; i < hmf->unk10; i++) {
        obj = &hmf->unk60[i];
        for (j = 0; j < obj->unk22; j++) {
            entry = &obj->unk54[j];
            n = entry->unk00 & 0x7F;
            for (k = 0; k < n / 2; k++) {
                tmp16 = entry->unk04[k];
                entry->unk04[k] = entry->unk04[n - k - 1];
                entry->unk04[n - k - 1] = tmp16;
                tmpf = entry->unk0C[k];
                entry->unk0C[k] = entry->unk0C[n - k - 1];
                entry->unk0C[n - k - 1] = tmpf;
                tmpf = entry->unk1C[k];
                entry->unk1C[k] = entry->unk1C[n - k - 1];
                entry->unk1C[n - k - 1] = tmpf;
            }
        }
    }
}

void func_8002C524_2D124(s16 arg0, u8 arg1, s8 arg2) {
    HmfModel *model = &D_800FC834_FD434[arg0];

    model->unk06 = arg1;
    model->unk60 = model->unk58 = 0.0f;
    model->unk07 = arg2;
    model->unk5C = 1.0f;
}

void func_8002C570_2D170(s16 arg0) {
    D_800FC834_FD434[arg0].unk06 = 0xFF;
}

void func_8002C59C_2D19C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    D_800FA60C_FB20C = 1;
    D_801027FA_1033FA = arg0;
    D_800F8C54_F9854 = arg1;
    D_800FC9E9_FD5E9 = arg2;
    D_8010002C_100C2C = arg3;
    D_800F9D2C_FA92C = arg4;
}

void func_8002C5D8_2D1D8(void) {
    D_800FA60C_FB20C = 0;
}

void func_8002C5E4_2D1E4(s16 dst, s16 src) {
    D_800FC834_FD434[dst].hmf = D_800FC834_FD434[src].hmf;
}

void func_8002C628_2D228(s16 arg0, s16 arg1, const char *name) {
    HmfData *hmf = D_800FC834_FD434[arg1].hmf;
    s16 index = func_80038398_38F98(hmf, name);

    D_800FC834_FD434[arg0].unk68 = hmf;
    D_800FC834_FD434[arg0].unk0A = index;
}

void func_8002C6A8_2D2A8(s16 arg0, char *name) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;

    hmf->unk9C = func_8003CF84_3DB84(hmf, name);
}

void func_8002C6F4_2D2F4(HmfModel *model, u16 speed) {
    model->unk40 = func_8003B628_3C228((HmfModelData_Unk64_Unk8C_Struct *)&D_800F92B4_F9EB4[model->unk02], model->unk03, model->unk40, model->unk48, speed * model->unk44);
    if (model->unk04 != 0xFF) {
        model->unk4C = func_8003B628_3C228((HmfModelData_Unk64_Unk8C_Struct *)&D_800F92B4_F9EB4[model->unk04], model->unk05, model->unk4C, model->unk54, speed * model->unk50);
    }
    if (model->unk06 != 0xFF) {
        model->unk58 = func_8003B628_3C228((HmfModelData_Unk64_Unk8C_Struct *)&D_800F92B4_F9EB4[model->unk06], (u8)model->unk07, model->unk58, model->unk60, (f32)speed * model->unk5C);
    }
}

void func_8002C810_2D410(HmfModel *model) {
    HmfData *hmf = model->hmf;
    s16 frame = model->unk40;
    s16 i;

    for (i = 0; i < hmf->unk2A; i++) {
        func_8003E4F4_3F0F4(hmf->unkC8[i], 1, 1);
        func_8003F57C_4017C(hmf->unkC8[i], frame);
    }
}

s32 func_8002C8B8_2D4B8(void *data, s32 flags) {
    s16 ret;

    if (((u8 *)data)[0] != 'M' || ((u8 *)data)[1] != 'T' || ((u8 *)data)[2] != 'N' || ((u8 *)data)[3] != 'X') {
        D_8010106C_101C6C = 0x2810;
        D_800FA1AA_FADAA = 0x2811;
        D_800F8438_F9038.unk0E = 0x2810;
        func_8001D190_1DD90(&D_800F8438_F9038, data, (s16)flags);
        ret = func_80038E38_39A38(data, &D_800F8438_F9038);
        func_80027274_27E74(D_8010106C_101C6C);
        func_80027274_27E74(D_800FA1AA_FADAA);
    } else {
        ret = func_80038F0C_39B0C(data);
    }
    if (flags & 8) {
        D_800FD440_FE040(data);
    }
    return ret;
}

void func_8002C9C0_2D5C0(s16 arg0, s16 arg1) {
    HmfModel *temp_v0;

    temp_v0 = &D_800FC834_FD434[arg0];
    temp_v0->unk02 = arg1;
    temp_v0->unk03 = 0;
    temp_v0->unk48 =
        temp_v0->unk40 = 0.0f;
    temp_v0->unk44 = 1.0f;
    temp_v0->unk04 = 0xFF;
}

f32 func_8002CA14_2D614(s16 arg0) {
    return D_800F92B4_F9EB4[arg0].unk02;
}

void func_8002CA48_2D648(s32 arg0, s32 arg1, s32 arg2) {
    D_800C9B70_CA770 = (u8)arg0;
    D_800C9B71_CA771 = (u8)arg1;
    D_800C9B72_CA772 = (u8)arg2;
}

void func_8002CA64_2D664(s16 arg0, s16 flags, s32 mask, s16 value) {
    HmfModel *model = &D_800FC834_FD434[arg0];

    if ((flags & 1) && model->unk02 != 0xFF) {
        model->unk03 = (model->unk03 & ~mask) | value;
        if ((flags & 2) && model->unk04 != 0xFF) {
            model->unk05 = (model->unk05 & ~mask) | value;
        }
        if ((flags & 4) && model->unk06 != 0xFF) {
            model->unk07 = value | (model->unk07 & ~mask);
        }
    }
}

void func_8002CB0C_2D70C(s16 arg0, s16 arg1, f32 arg2) {
    HmfModel *model = &D_800FC834_FD434[arg0];

    model->unk09 = arg1;
    model->unk6C = model->hmf;
    model->unk14 = arg2;
    model = &D_800FC834_FD434[arg1];
    model->unk09 = arg0;
    model->unk6C = NULL;
    model->unk14 = 0;
    model->unk18 |= 4;
}

void func_8002CB78_2D778(s16 arg0) {
    HmfModel *model = &D_800FC834_FD434[arg0];
    HmfData *hmf;
    s16 i;
    f32 dx, dy, dz;

    dx = D_800FD2A8_FDEA8->pos.x - model->pos.x;
    dy = D_800FD2A8_FDEA8->pos.y - model->pos.y;
    dz = D_800FD2A8_FDEA8->pos.z - model->pos.z;
    if (model->unk14 < func_800B1830_B2430(dx * dx + dy * dy + dz * dz)) {
        hmf = model->unk6C;
    } else {
        hmf = D_800FC834_FD434[model->unk09].hmf;
    }
    if (hmf != model->hmf) {
        model->hmf = hmf;
        for (i = 0; i < 128; i++) {
            if (D_800FC834_FD434[i].hmf == NULL && !(D_800FC834_FD434[i].unk18 & 4)) {
                if (D_800FC834_FD434[i].unk18 & 0x4000) {
                    if (model->hmf == D_800FC834_FD434[i].unk68 || D_800FC834_FD434[model->unk09].hmf == D_800FC834_FD434[i].unk68) {
                        D_800FC834_FD434[i].unk68 = hmf;
                    }
                }
            }
        }
    }
    D_800FC834_FD434[model->unk09].unk18 |= 4;
}

s32 func_8002CD24_2D924(s16 arg0) {
    HmfModel *temp_v0;

    temp_v0 = &D_800FC834_FD434[arg0];
    return (s32)temp_v0->hmf == (s32)D_800FC834_FD434[temp_v0->unk09].hmf;
}

void func_8002CD6C_2D96C(s8 arg0) {
    D_800F8C48_F9848 = arg0;
}

void func_8002CD78_2D978(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    HmfData *temp_v0;

    temp_v0 = D_800FC834_FD434[arg0].hmf;
    temp_v0->unk02[0] = arg1;
    temp_v0->unk02[1] = arg2;
    temp_v0->unk02[2] = arg3;
    temp_v0->unk02[3] = (s8)arg4;
}

void func_8002CDB4_2D9B4(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    HmfData *temp_v0;

    temp_v0 = D_800FC834_FD434[arg0].hmf;
    temp_v0->unk02[4] = arg1;
    temp_v0->unk02[5] = arg2;
    temp_v0->unk02[6] = arg3;
    temp_v0->unk02[7] = (s8)arg4;
}

void func_8002CDF0_2D9F0(s16 arg0, u8 r, u8 g, u8 b, u8 a) {
    func_8002CD78_2D978(arg0, r, g, b, a);
    func_8002CDB4_2D9B4(arg0, (u8)(r * 0.5f), (u8)(g * 0.5f), (u8)(b * 0.5f), (u8)(a * 0.5f));
}

void func_8002D018_2DC18(s16 arg0, void *func) {
    D_800F8F80_F9B80[arg0] = (s32)func;
}

void func_8002D030_2DC30(s16 arg0, s16 arg1) {
    func_80029B80_2A780(arg0, arg1);
    D_800FC834_FD434[arg0].unk08 = D_800FC834_FD434[arg1].unk08;
}

void func_8002D0A0_2DCA0(s16 arg0, u8 arg1) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    s16 i;

    for (i = 0; i < hmf->unk10; i++) {
        hmf->unk60[i].unk20 = arg1;
    }
}

void func_8002D124_2DD24(s16 arg0) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    s16 i;

    HmfModelObjAttrSet(arg0, 0x110000, 0x110000);
    for (i = 0; i < hmf->unk1E; i++) {
        hmf->unk88[i].unk0A = 0xFF;
        hmf->unk88[i].unk09 |= 5;
    }
    func_80029A8C_2A68C(arg0);
}

void func_8002D1EC_2DDEC(s16 arg0, u8 arg1) {
    HmfModel *temp_s0;
    HmfModel *temp_v0;

    temp_s0 = &D_800FC834_FD434[arg0];
    if (temp_s0->unkB4 == NULL) {
        temp_v0 = func_80027154_27D54(0x48, D_800FA1AA_FADAA);
        temp_s0->unkB4 = temp_v0;
        temp_v0->unk03 = arg1;
        temp_v0->unk02 = 0x40;
        temp_v0->unk01 = 0x40;
        temp_v0->unk00 = (s8)0x40U;
        temp_v0->unk06 = 0x64;
        temp_v0->unk05 = 0x64;
        temp_v0->unk04 = 0x64;
    }
}

void func_8002D274_2DE74(s16 arg0, s8 arg1, s8 arg2, s8 arg3) {
    HmfModel *other;

    other = D_800FC834_FD434[arg0].unkB4;
    if (other != NULL) {
        other->unk00 = arg1;
        other->unk01 = arg2;
        other->unk02 = arg3;
    }
}

void func_8002D2B4_2DEB4(s16 arg0, f32 x, f32 y, f32 z) {
    HmfModel *other;
    f32 mag;

    if (D_800FC834_FD434[arg0].unkB4 != NULL) {
        other = D_800FC834_FD434[arg0].unkB4;
        mag = func_800B1830_B2430(x * x + y * y + z * z);
        if (mag != 0.0f) {
            other->unk04 = (s32)(x / mag * 120.0f);
            other->unk05 = (s32)(y / mag * 120.0f);
            other->unk06 = (s32)(z / mag * 120.0f);
        } else {
            other->unk04 = 0;
            other->unk05 = 120;
            other->unk06 = 0;
        }
    }
}

void func_8002D3C0_2DFC0(s16 arg0) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    HmfModelData_Unk64_Unk60_Struct *obj;
    s16 i;
    s16 j;

    for (i = 0; i < hmf->unk10; i++) {
        obj = &hmf->unk60[i];
        for (j = 0; j < obj->unk22; j++) {
            obj->unk54[j].unk00 |= 0x80;
        }
    }
}

void func_8002D4A0_2E0A0(s16 arg0) {
    D_800FC834_FD434[arg0].unk02 = 0xFF;
}
