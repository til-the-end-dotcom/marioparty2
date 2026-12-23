#include "common.h"
#include "game/board.h"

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
s32 func_80027FA4_28BA4(s32, void *, s32);
HeapNode *func_800240C8_24CC8(s32, s32);
typedef struct UnkStruct_800D408C_Tex {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0C */ void *unkC;
    /* 0x10 */ void *unk10;
} UnkStruct_800D408C_Tex;
typedef struct UnkStruct_800D408C_Frame {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ char unk7;
} UnkStruct_800D408C_Frame;
typedef struct UnkStruct_800D408C_Entry {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ UnkStruct_800D408C_Frame *unk4;
} UnkStruct_800D408C_Entry;
typedef struct UnkStruct_800D408C {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ UnkStruct_800D408C_Tex *unk0C;
    /* 0x10 */ UnkStruct_800D408C_Entry *unk10;
    /* 0x14 */ void *unk14;
} UnkStruct_800D408C;
extern UnkStruct_800D408C *D_800FFDFC_1009FC;
#define HMFSPR_TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 : (n) < 9 ? 3 : (n) < 17 ? 4 : (n) < 33 ? 5 : (n) < 65 ? 6 : (n) < 129 ? 7 : (n) < 257 ? 8 : 9)
extern s16 D_800C9C54_CA854[];
typedef struct UnkStruct_80016784 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
} UnkStruct_80016784;
void func_80023434_24034(s16, s16, UnkStruct_80016784 *, s16);
s32 func_80038398_38F98(HmfData *, s32);
extern void *D_800FD43C_FE03C;
extern void *D_800FC8F0_FD4F0;
extern s16 D_800F93D0_F9FD0;
extern void func_800A4150_A4D50(float mf[4][4]);
extern f32 D_801016D0_1022D0[][4][4];
void func_80039B54_3A754(HmfData *, f32, D_800CCF58_main_Struct *, s32);
extern s16 D_800FD470_FE070;
void func_80023680_24280(HmfData *, s16, s16);
void func_80025BA4_267A4(const f32 a[4][4], const f32 b[4][4], f32 dst[4][4]);
void func_80030CD4_318D4(f32 (*dst)[4], f32 (*src)[4]);
extern u8 D_801026FC_1032FC[];
extern s16 D_800FFE00_100A00[][3][13];
extern u8 D_80101658_102258[][3];
extern char *D_800C9D64_CA964[];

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

s32 func_80020EBC_21ABC(void *data, s32 model, u8 attr) {
    s16 i;
    s16 id;

    for (i = 0; i < D_800FA18C_FAD8C; i++) {
        if (D_800F86D8_F92D8[i].unk00 == -1) {
            break;
        }
    }
    if (i == D_800FA18C_FAD8C) {
        return 0xFFFF;
    }
    id = func_80027FA4_28BA4(model, NULL, 4);
    if (id == -1) {
        return 0xFFFF;
    }
    D_800F86D8_F92D8[i].unk00 = id;
    if (data != (void *)-1) {
        id = func_8003DF08_3EB08(data);
        D_800FFDFC_1009FC[id].unk08 = 1;
        if (id == -1) {
            func_800283DC_28FDC(D_800F86D8_F92D8[i].unk00);
            D_800F86D8_F92D8[i].unk00 = -1;
        }
    } else {
        id = -1;
    }
    D_800F86D8_F92D8[i].unk02 = id;
    D_800F86D8_F92D8[i].unk10 = attr;
    D_800F86D8_F92D8[i].unk12 = D_800F86D8_F92D8[i].unk13 = D_800F86D8_F92D8[i].unk14 = D_800F86D8_F92D8[i].unk15 = 0xFF;
    D_800F86D8_F92D8[i].unk08 = D_800F86D8_F92D8[i].unk0A = 0;
    D_800F86D8_F92D8[i].unk06 = D_800F86D8_F92D8[i].unk04 = 0;
    D_800F86D8_F92D8[i].unk20 = 0;
    return (u16)i;
}

u16 func_8002109C_21C9C(s16 arg0, u16 arg1) {
    s16 id = func_80020EBC_21ABC((void *)-1, D_800FC834_FD434[D_800F86D8_F92D8[arg0].unk00].unk18, arg1);

    D_800F86D8_F92D8[id].unk02 = D_800F86D8_F92D8[arg0].unk02;
    D_800FFDFC_1009FC[(s16)D_800F86D8_F92D8[id].unk02].unk08++;
    return id;
}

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

void func_80021490_22090(s32 steps) {
    s16 i;
    s16 j;
    UnkStruct_800CBB60 *p;
    HmfData *hmf;
    UnkStruct_800D408C *anim;
    UnkStruct_800D408C_Entry *entry;
    UnkStruct_800D408C_Tex *tex;
    u8 *key;
    u16 end;
    u8 *prev;
    s16 num;
    s16 den;
    f32 t;
    s16 w;
    s16 h;
    s16 x;
    s16 y;
    s16 nh;

    if (D_800C9C50_CA850 == 0) {
        return;
    }
    for (i = 0; i < D_800FA18C_FAD8C; i++) {
        if (D_800F86D8_F92D8[i].unk00 == -1) {
            continue;
        }
        p = &D_800F86D8_F92D8[i];
        if (D_800FC834_FD434[p->unk00].unk18 & 4) {
            continue;
        }
        if (p->unk02 == 0xFFFF) {
            continue;
        }
        if (p->unk10 & 0x80) {
            func_800298A4_2A4A4(p->unk00, 4, 4);
            p->unk10 &= 0xFF7F;
            continue;
        }
        hmf = D_800FC834_FD434[p->unk00].hmf;
        *hmf->unk3C->unk00 = D_800FD804_FE404;
        anim = &D_800FFDFC_1009FC[p->unk02];
        entry = &anim->unk10[p->unk06];
        gDPSetCycleType(D_800FD804_FE404++, G_CYC_1CYCLE);
        if (p->unk10 & 0x40) {
            if (p->unk20 != 0) {
                key = (u8 *)p->unk20;
                for (; *key != 0xFF; key += 5) {
                    if (p->unk0A < *key) {
                        break;
                    }
                }
                if (*key == 0xFF) {
                    end = entry->unk2;
                } else {
                    end = *key;
                }
                prev = key - 5;
                num = p->unk0A - prev[0];
                den = end - prev[0];
                t = (f32)num / (f32)den;
                p->unk13 = prev[1] + (key[1] - prev[1]) * t;
                p->unk14 = prev[2] + (key[2] - prev[2]) * t;
                p->unk15 = prev[3] + (key[3] - prev[3]) * t;
                p->unk12 = prev[4] + (key[4] - prev[4]) * t;
            } else {
                t = (f32)p->unk0A / (f32)entry->unk2;
                p->unk13 = p->unk16 + (p->unk1A - p->unk16) * t;
                p->unk14 = p->unk17 + (p->unk1B - p->unk17) * t;
                p->unk15 = p->unk18 + (p->unk1C - p->unk18) * t;
                p->unk12 = p->unk19 + (p->unk1D - p->unk19) * t;
            }
        }
        if (anim->unk04 == 0) {
            if (anim->unk06 & 0x8000) {
                gDPSetCombine(D_800FD804_FE404++, 0xFF97FF, 0xFF2DFEFF);
            } else {
                gDPSetCombine(D_800FD804_FE404++, 0x119623, 0xFF2FFFFF);
            }
            hmf->unk60->unk50 |= 0x10000;
            if (p->unk10 & 0x100) {
                gDPSetRenderMode(D_800FD804_FE404++, 0x5041C8, 0);
            } else {
                gDPSetRenderMode(D_800FD804_FE404++, 0x5049D8, 0);
            }
            gDPSetAlphaCompare(D_800FD804_FE404++, G_AC_THRESHOLD);
            gDPSetBlendColor(D_800FD804_FE404++, 0, 0, 0, 1);
            gDPSetPrimColor(D_800FD804_FE404++, 0, 0, p->unk13, p->unk14, p->unk15, p->unk12);
        } else if (p->unk12 == 0xFF) {
            if (p->unk10 & 0x100) {
                gDPSetRenderMode(D_800FD804_FE404++, 0x553048, 0);
            } else {
                gDPSetRenderMode(D_800FD804_FE404++, 0x553078, 0);
            }
            gDPSetCombine(D_800FD804_FE404++, 0xFFFFFF, 0xFFFCF279);
        } else {
            hmf->unk60->unk50 |= 0x10000;
            gDPSetAlphaCompare(D_800FD804_FE404++, G_AC_THRESHOLD);
            gDPSetBlendColor(D_800FD804_FE404++, 0, 0, 0, 1);
            gDPSetPrimColor(D_800FD804_FE404++, 0, 0, 0, 0, 0, p->unk12);
            if (p->unk10 & 0x100) {
                gDPSetRenderMode(D_800FD804_FE404++, 0x5041C8, 0);
            } else {
                gDPSetRenderMode(D_800FD804_FE404++, 0x5049D8, 0);
            }
            gDPSetCombine(D_800FD804_FE404++, 0x121624, 0xFF2FFFFF);
        }
        gDPSetTextureFilter(D_800FD804_FE404++, D_800C9C54_CA854[(p->unk10 & 0x18) >> 3]);
        gSPClearGeometryMode(D_800FD804_FE404++, G_LIGHTING | G_CULL_BACK);
        gSPSetGeometryMode(D_800FD804_FE404++, G_ZBUFFER);
        tex = &anim->unk0C[entry->unk4[p->unk04].unk0];
        w = tex->unk0;
        h = tex->unk2;
        if (anim->unk04 == 0) {
            gDPSetTextureLUT(D_800FD804_FE404++, G_TT_NONE);
            if (anim->unk06 & 0x8000) {
                gDPLoadTextureBlock_4b(D_800FD804_FE404++, tex->unk10, G_IM_FMT_I, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->unk0),
                                       HMFSPR_TEX_MASK((s16)tex->unk2), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureBlock(D_800FD804_FE404++, tex->unk10, G_IM_FMT_IA, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->unk0), HMFSPR_TEX_MASK((s16)tex->unk2), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        } else {
            gDPSetTextureLUT(D_800FD804_FE404++, G_TT_RGBA16);
            if (anim->unk04 < 17) {
                gDPLoadTLUT_pal16(D_800FD804_FE404++, 0, anim->unk14);
                gDPLoadTextureBlock_4b(D_800FD804_FE404++, tex->unk10, G_IM_FMT_CI, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->unk0),
                                       HMFSPR_TEX_MASK((s16)tex->unk2), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTLUT_pal256(D_800FD804_FE404++, anim->unk14);
                gDPLoadTextureBlock(D_800FD804_FE404++, tex->unk10, G_IM_FMT_CI, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->unk0), HMFSPR_TEX_MASK((s16)tex->unk2), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        }
        gSPVertex(D_800FD804_FE404++, osVirtualToPhysical(D_800FA194_FAD94), 4, 0);
        gSP1Quadrangle(D_800FD804_FE404++, 0, 1, 2, 3, 0);
        nh = -h;
        x = -tex->unk4;
        y = tex->unk6;
        D_800FA194_FAD94->v.ob[0] = x;
        D_800FA194_FAD94->v.ob[1] = y;
        D_800FA194_FAD94->v.ob[2] = 0;
        D_800FA194_FAD94->n.n[0] = D_800FA194_FAD94->n.n[1] = D_800FA194_FAD94->n.n[2] = -1;
        D_800FA194_FAD94->v.tc[0] = 0;
        D_800FA194_FAD94->v.tc[1] = 0;
        D_800FA194_FAD94->n.a = 255;
        D_800FA194_FAD94++;
        D_800FA194_FAD94->v.ob[0] = x;
        D_800FA194_FAD94->v.ob[1] = nh + y;
        D_800FA194_FAD94->v.ob[2] = 0;
        D_800FA194_FAD94->n.n[0] = D_800FA194_FAD94->n.n[1] = D_800FA194_FAD94->n.n[2] = -1;
        D_800FA194_FAD94->v.tc[0] = 0;
        D_800FA194_FAD94->v.tc[1] = (-nh - 1) << 5;
        D_800FA194_FAD94->n.a = 255;
        D_800FA194_FAD94++;
        D_800FA194_FAD94->v.ob[0] = w + x;
        D_800FA194_FAD94->v.ob[1] = nh + y;
        D_800FA194_FAD94->v.ob[2] = 0;
        D_800FA194_FAD94->n.n[0] = D_800FA194_FAD94->n.n[1] = D_800FA194_FAD94->n.n[2] = -1;
        D_800FA194_FAD94->v.tc[0] = (w - 1) << 5;
        D_800FA194_FAD94->v.tc[1] = (-nh - 1) << 5;
        D_800FA194_FAD94->n.a = 255;
        D_800FA194_FAD94++;
        D_800FA194_FAD94->v.ob[0] = w + x;
        D_800FA194_FAD94->v.ob[1] = y;
        D_800FA194_FAD94->v.ob[2] = 0;
        D_800FA194_FAD94->n.n[0] = D_800FA194_FAD94->n.n[1] = D_800FA194_FAD94->n.n[2] = -1;
        D_800FA194_FAD94->v.tc[0] = (w - 1) << 5;
        D_800FA194_FAD94->v.tc[1] = 0;
        D_800FA194_FAD94->n.a = 255;
        D_800FA194_FAD94++;
        gSPEndDisplayList(D_800FD804_FE404++);
        if (!(p->unk10 & 1) && (D_800FDC9C_FE89C == 0 || (D_800FC834_FD434[p->unk00].unk18 & 0x8000))) {
            for (j = 0; j < steps; j++) {
                p->unk08++;
                p->unk0A++;
                if (p->unk08 >= entry->unk4[p->unk04].unk2) {
                    p->unk04++;
                    p->unk08 = 0;
                    if (entry->unk0 <= p->unk04) {
                        if (p->unk10 & 4) {
                            p->unk10 |= 0x80;
                        }
                        if ((p->unk10 & 2) || entry->unk4[p->unk04 - 1].unk2 != -1) {
                            p->unk04--;
                            p->unk0A--;
                            break;
                        }
                        p->unk04 = 0;
                        p->unk0A = 0;
                    }
                }
            }
        }
    }
}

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

UnkStruct_80016784 *func_800231D8_23DD8(s16 arg0, s16 arg1) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    D_800CCF58_main_Struct *s = &D_800F92B4_F9EB4[D_800FC834_FD434[arg0].unk02];
    UnkStruct_80016784 *p = HuMemMemoryAllocPerm(sizeof(UnkStruct_80016784));

    p->unk08 = HuMemMemoryAllocPerm(((s->unk02 + arg1) / arg1) * (s32)sizeof(Mtx) * hmf->unk16);
    p->unk04 = HuMemMemoryAllocPerm(hmf->unk16 * sizeof(s16));
    p->unk00 = s->unk02;
    p->unk02 = arg1;
    func_80023434_24034(arg0, arg1, p, -1);
    return p;
}

UnkStruct_80016784 *func_800232FC_23EFC(s16 arg0, s16 arg1, s32 arg2) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    D_800CCF58_main_Struct *s = &D_800F92B4_F9EB4[D_800FC834_FD434[arg0].unk02];
    s32 idx = func_80038398_38F98(hmf, arg2);
    UnkStruct_80016784 *p = HuMemMemoryAllocPerm(sizeof(UnkStruct_80016784));

    p->unk08 = HuMemMemoryAllocPerm((s->unk02 + arg1) / arg1 * sizeof(Mtx));
    p->unk04 = HuMemMemoryAllocPerm(hmf->unk16 * sizeof(s16));
    p->unk00 = s->unk02;
    p->unk02 = arg1;
    func_80023434_24034(arg0, arg1, p, idx);
    return p;
}

void func_80023434_24034(s16 arg0, s16 arg1, UnkStruct_80016784 *arg2, s16 arg3) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    D_800CCF58_main_Struct *s = &D_800F92B4_F9EB4[D_800FC834_FD434[arg0].unk02];
    s16 i;

    D_800FD43C_FE03C = arg2->unk08;
    D_800FC8F0_FD4F0 = arg2->unk04;
    D_800F93D0_F9FD0 = 0;
    func_800A4150_A4D50(D_801016D0_1022D0[0]);
    for (i = 0; i < s->unk02; i += arg1) {
        func_80039B54_3A754(hmf, i, s, 1);
        D_800FD470_FE070 = 0;
        func_80023680_24280(hmf, 0, arg3);
    }
}

void func_80023554_24154(s16 arg0, s16 arg1, s32 arg2, void *arg3) {
    HmfData *hmf = D_800FC834_FD434[arg0].hmf;
    s32 idx = func_80038398_38F98(hmf, arg2);
    D_800CCF58_main_Struct *s = &D_800F92B4_F9EB4[D_800FC834_FD434[arg0].unk02];
    s16 buf[4];

    D_800FD43C_FE03C = arg3;
    D_800FC8F0_FD4F0 = buf;
    D_800F93D0_F9FD0 = 0;
    func_800A4150_A4D50(D_801016D0_1022D0[0]);
    func_80039B54_3A754(hmf, arg1, s, 1);
    D_800FD470_FE070 = 0;
    func_80023680_24280(hmf, 0, idx);
    if (D_800F93D0_F9FD0 >= 2) {
        osSyncPrintf("Mtx Made Over\n");
    }
}

void func_80023680_24280(HmfData *hmf, s16 arg1, s16 arg2) {
    HmfData_Unk80_Entry *node = &hmf->unk80[arg1];
    f32 mtx[4][4];
    s8 changed;
    s16 i;

    changed = 0;
    func_800B37C0_B43C0((Mtx *)mtx);
    if (node->unk28.x != 0.0f || node->unk28.y != 0.0f || node->unk28.z != 0.0f) {
        func_80025770_26370((Mtx *)mtx, node->unk28.x, node->unk28.y, node->unk28.z);
        changed = 1;
    }
    if (node->unk34.x != 0.0f || node->unk34.y != 0.0f || node->unk34.z != 0.0f) {
        func_80025884_26484(mtx, node->unk34.x, node->unk34.y, node->unk34.z);
        changed = 1;
    }
    if (node->unk40.x != 1.0f || node->unk40.y != 1.0f || node->unk40.z != 1.0f) {
        func_80025830_26430(mtx, node->unk40.x, node->unk40.y, node->unk40.z);
        changed = 1;
    }
    if (changed) {
        D_800FD470_FE070++;
        func_80025BA4_267A4(mtx, D_801016D0_1022D0[D_800FD470_FE070 - 1], D_801016D0_1022D0[D_800FD470_FE070]);
    }
    for (i = 0; i < node->unk00; i++) {
        if (node->unk50[i] & 0x8000) {
            if (node->unk50[i] == -1) {
                if (D_800F93D0_F9FD0 < hmf->unk16 & arg2 == -1) {
                    ((s16 *)D_800FC8F0_FD4F0)[D_800F93D0_F9FD0] = arg1;
                    func_80030CD4_318D4((f32(*)[4])((Mtx *)D_800FD43C_FE03C + D_800F93D0_F9FD0++), D_801016D0_1022D0[D_800FD470_FE070]);
                }
            } else {
                func_80023680_24280(hmf, node->unk50[i] & 0x7FFF, arg2);
            }
        } else if (arg2 == -1 || arg2 == (node->unk50[i] & 0x7FFF)) {
            if (D_800F93D0_F9FD0 < hmf->unk16) {
                ((s16 *)D_800FC8F0_FD4F0)[D_800F93D0_F9FD0] = arg1;
            }
            func_80030CD4_318D4((f32(*)[4])((Mtx *)D_800FD43C_FE03C + D_800F93D0_F9FD0++), D_801016D0_1022D0[D_800FD470_FE070]);
        }
    }
    if (changed) {
        D_800FD470_FE070--;
    }
}

void func_80023A08_24608(s16 arg0, UnkStruct_80016784 *arg1, s16 arg2) {
    HmfData *hmf;
    s16 i;
    s16 idx;

    if (arg2 >= arg1->unk00) {
        arg2 = arg1->unk00 - 1;
    }
    if (arg2 < 0) {
        arg2 = 0;
    }
    hmf = D_800FC834_FD434[arg0].hmf;
    D_800FC834_FD434[arg0].unk02 = 0xFF;
    idx = hmf->unk16 * (arg2 / arg1->unk02);
    D_800F93D0_F9FD0 = 0;
    D_800FD43C_FE03C = (Mtx *)arg1->unk08 + idx;
    for (i = 0; i < hmf->unk16; i++) {
        func_80030CD4_318D4(hmf->unk80[i].unk58, (f32(*)[4])((Mtx *)D_800FD43C_FE03C + ((s16 *)arg1->unk04)[i]));
    }
}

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

void func_80023DAC_249AC(s16 arg0, char *name1, s16 arg2, char *name2) {
    HmfData *src;
    HmfData *dst;
    s16 key;
    s16 key2;
    s16 i;
    s16 j;
    s16 k;
    s16 m;
    HmfData_Unk68_Entry *entry;
    HmfData_Unk80_Entry *node;

    src = D_800FC834_FD434[arg0].hmf;
    dst = D_800FC834_FD434[arg2].hmf;
    key = func_8001F4AC_200AC(name1);
    for (i = 0; i < src->unk10; i++) {
        if (src->unk60[i].unk26 == key && func_800B0FD0_B1BD0(dst->unk60[i].unk00, (char *)&name1) != 0) {
            break;
        }
    }
    if (i == src->unk10) {
        osSyncPrintf("Can't find ObjName %s\n", name1);
        return;
    }
    key2 = func_8001F4AC_200AC(name2);
    for (j = 0; j < dst->unk10; j++) {
        if (dst->unk60[j].unk26 == key2 && func_800B0FD0_B1BD0(dst->unk60[j].unk00, (char *)&name2) != 0) {
            break;
        }
    }
    if (j == dst->unk10) {
        osSyncPrintf("Can't find ObjName %s\n", name2);
        return;
    }
    if (dst->unk80 == (HmfData_Unk80_Entry *)-1) {
        for (k = 0; k < dst->unk64; k++) {
            entry = &dst->unk68[k];
            if (entry->unk00 == j) {
                entry->unk48 = src;
                entry->unk00 = i;
                return;
            }
        }
    } else {
        for (k = 0; k < dst->unk16; k++) {
            node = &dst->unk80[k];
            for (m = 0; m < node->unk00; m++) {
                if (node->unk50[m] == j) {
                    node->unk54 = src;
                    node->unk50[m] = i;
                    break;
                }
            }
        }
    }
}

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

void func_8002480C_2540C(void) {
    s16 i, j, k;

    for (i = 0; i < 6; i++) {
        D_801026FC_1032FC[i] = 0;
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 13; k++) {
                D_800FFE00_100A00[i][j][k] = -1;
            }
        }
    }
    for (k = 0; k < 13; k++) {
        D_800FDCA0_FE8A0[k][0] = D_800FDCA0_FE8A0[k][1] = D_800FDCA0_FE8A0[k][2] = 0xFF;
    }
}

INCLUDE_ASM("asm/nonmatchings/21920", func_80024938_25538);

INCLUDE_ASM("asm/nonmatchings/21920", func_80024AB4_256B4);

INCLUDE_ASM("asm/nonmatchings/21920", func_80024B00_25700);

void func_80024D10_25910(void) {
    omAddObj(0x7F76, 0, 0, -1, (omObjFunc)func_80024D58_25958);
    D_800F904C_F9C4C = func_800240C8_24CC8(0x13, 10);
}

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

s16 func_80025384_25F84(s16 model, s16 motion, s16 chr, s32 dataNum) {
    void *data;
    s32 anim;
    u16 frame;

    if (D_800FDCA0_FE8A0[chr][motion] != 0xFF) {
        func_8003E888_3F488(D_800FDCA0_FE8A0[chr][motion]);
        func_8003E888_3F488(D_80101658_102258[chr][motion]);
    }
    data = DataRead(dataNum);
    anim = func_8003D8F0_3E4F0(D_800FC834_FD434[model].hmf, data, 0, D_800C9D64_CA964[chr + motion * 13]);
    D_80101658_102258[chr][motion] = anim;
    func_8003E4F4_3F0F4((s16)anim, 1, 1);
    DataClose(data);
    frame = D_800FD7F8_FE3F8[(s16)anim].unk0;
    D_800FDCA0_FE8A0[chr][motion] = func_8003DBE8_3E7E8(D_800FC834_FD434[model].hmf, anim, 0, D_800C9D64_CA964[chr + motion * 13]);
    func_80029A8C_2A68C(model);
    return frame;
}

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
