#include "common.h"
#include "game/board.h"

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

typedef struct UnkStruct_800D1714 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ char unk8[2];
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
} UnkStruct_800D1714;

extern UnkStruct_800CBB60 *D_800F86D8_F92D8;
extern u8 D_800C9C50_CA850;
extern void *D_800F8C20_F9820[];
extern u16 D_800FA18C_FAD8C;
extern UnkOvl81 D_800FD448_FE048;
extern Vtx *D_800FA194_FAD94;
extern Gfx *D_800FD804_FE404;
extern u8 D_800FDBE0_FE7E0;
extern UnkStruct_800D1714 *D_800FD7F8_FE3F8;
extern u8 D_800FDCA0_FE8A0[][3];

void func_80021160_21D60(s16, s32, s32);
void func_80025830_26430(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_80025884_26484(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_800A3D80_A4980(f32 (*)[4], s32, f32 (*)[4]);
void func_800B37C0_B43C0(Mtx *);
void func_80024D58_25958(void);
void func_8003EE44_3FA44(HmfData *);
void func_8003EEA4_3FAA4(HmfData *);
s16 func_8003DF08_3EB08(void *);
void func_8003E4F4_3F0F4(s16, u8, u8);
s32 func_80027FA4_28BA4(s32, void *, s32);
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

typedef struct UnkParticle {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ union {
        u16 h;
        u8 b[2];
    } fade;
    /* 0x06 */ s16 wait;
    /* 0x08 */ Vec pos;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 speed;
    /* 0x1C */ s16 model;
} UnkParticle; // sizeof 0x20

typedef struct UnkParticlePool {
    /* 0x00 */ UnkParticle *particles;
    /* 0x04 */ u8 *modes;
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0C */ Vec scale;
    /* 0x18 */ u16 count;
} UnkParticlePool; // sizeof 0x1C

extern s16 D_800C9C5C_CA85C[];
extern char *D_800C9C68_CA868[];
extern s16 D_800C9CB0_CA8B0[];
extern s16 D_800C9E00_CAA00[];
extern u8 D_800C9D00_CA900[];
extern u8 D_800C9D14_CA914[];
extern u8 D_800C9D28_CA928[];
extern u8 D_800C9D3C_CA93C[];
extern u8 D_800C9D50_CA950[];
extern UnkParticlePool *D_800F904C_F9C4C;
UnkParticlePool *func_800240C8_24CC8(s32, s16);
void func_800242BC_24EBC(UnkParticlePool *);
s16 func_800244F4_250F4(UnkParticlePool *, s16, f32, f32, f32, u16);
void func_800246F8_252F8(UnkParticlePool *, s16, s16);
void func_800247EC_253EC(UnkParticlePool *pool, f32 x, f32 y, f32 z);
s32 func_80024AB4_256B4(s16, s16, s16);
s32 func_80025718_26318(s16, s16, s16);
void func_80029F2C_2AB2C(s16, s32);
void func_80029EDC_2AADC(s16, s16);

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

UnkParticlePool *func_800240C8_24CC8(s32 dataNum, s16 count) {
    UnkParticlePool *pool;
    void *data;
    s16 anim;
    s16 model;
    s16 i;

    pool = func_80027154_27D54(sizeof(UnkParticlePool), 31000);
    pool->count = count;
    pool->particles = func_80027154_27D54(count * sizeof(UnkParticle), 31000);
    pool->modes = func_80027154_27D54(count, 31000);
    data = DataReadTemp(dataNum);
    anim = func_8003DF08_3EB08(data);
    DataCloseTemp(data);
    for (i = 0; i < count; i++) {
        model = func_80020EBC_21ABC((void *)-1, 0x284, 8);
        pool->particles[i].model = model;
        D_800F86D8_F92D8[model].unk02 = anim;
        func_80021160_21D60(model, 4, 4);
        pool->modes[i] = 0;
    }
    pool->scale.x = pool->scale.y = pool->scale.z = 1.0f;
    pool->r = pool->g = pool->b = 0xFF;
    return pool;
}

void func_80024234_24E34(UnkParticlePool *pool) {
    s16 i;

    for (i = 0; i < pool->count; i++) {
        func_8002308C_23C8C(pool->particles[i].model);
    }
    func_800271D8_27DD8(pool->modes);
    func_800271D8_27DD8(pool->particles);
    func_800271D8_27DD8(pool);
}

void func_800242BC_24EBC(UnkParticlePool *pool) {
    UnkParticle *particle;
    s16 model;
    s16 i;

    for (i = 0; i < pool->count; i++) {
        if (pool->modes[i] != 0) {
            particle = &pool->particles[i];
            model = D_800F86D8_F92D8[particle->model].unk00;
            if (particle->wait != 0) {
                particle->wait--;
                if (particle->wait != 0) {
                    continue;
                }
                func_800298A4_2A4A4(model, 4, 0);
                D_800F86D8_F92D8[pool->particles[i].model].unk04 = 0;
            }
            switch (pool->modes[i]) {
                case 2:
                    particle->pos.y += particle->speed;
                    particle->speed -= 0.3f;
                    func_80029714_2A314(model, particle->pos.x, particle->pos.y, particle->pos.z);
                case 1:
                    func_800211E8_21DE8(particle->model, ~particle->fade.b[1]);
                    break;
                case 3:
                    particle->pos.y += particle->speed;
                    particle->speed -= 0.3f;
                    func_80029714_2A314(model, particle->pos.x, particle->pos.y, particle->pos.z);
                    break;
            }
            particle->fade.h += 15;
            if (D_800FC834_FD434[model].unk18 & 4) {
                pool->modes[i] = 0;
            }
        }
    }
}

s16 func_800244F4_250F4(UnkParticlePool *pool, s16 arg1, f32 x, f32 y, f32 z, u16 mode) {
    UnkStruct_800CBB60 *entry;
    s16 i;
    s16 model;

    for (i = 0; i < pool->count; i++) {
        if (pool->modes[i] == 0) {
            break;
        }
    }
    if (i == pool->count) {
        return -1;
    }
    model = D_800F86D8_F92D8[pool->particles[i].model].unk00;
    pool->particles[i].pos.x = x;
    pool->particles[i].pos.y = y;
    pool->particles[i].pos.z = z;
    pool->particles[i].speed = 0.0f;
    pool->particles[i].fade.h = 0;
    pool->modes[i] = mode;
    pool->particles[i].unk02 = arg1;
    pool->particles[i].wait = 0;
    func_800211E8_21DE8(pool->particles[i].model, 0xFF);
    func_800298A4_2A4A4(model, 4, 0);
    entry = &D_800F86D8_F92D8[pool->particles[i].model];
    entry->unk04 = entry->unk0A = 0;
    func_80021250_21E50(pool->particles[i].model, pool->r, pool->g, pool->b);
    func_80029714_2A314(model, x, y, z);
    func_800297E8_2A3E8(model, pool->scale.x, pool->scale.y, pool->scale.z);
    func_80029EDC_2AADC(model, 1 << arg1);
    return i;
}

void func_800246F8_252F8(UnkParticlePool *pool, s16 index, s16 wait) {
    s16 model;

    if (index != -1) {
        model = D_800F86D8_F92D8[pool->particles[index].model].unk00;
        if (wait == 0) {
            func_800298A4_2A4A4(model, 4, 0);
            D_800F86D8_F92D8[pool->particles[index].model].unk04 = 0;
            pool->particles[index].wait = 0;
        } else {
            func_800298A4_2A4A4(model, 4, 4);
            pool->particles[index].wait = wait;
        }
    }
}

void func_800247EC_253EC(UnkParticlePool *pool, f32 x, f32 y, f32 z) {
    pool->scale.x = x;
    pool->scale.y = y;
    pool->scale.z = z;
}

void func_800247FC_253FC(UnkParticlePool *pool, u8 r, u8 g, u8 b) {
    pool->r = r;
    pool->g = g;
    pool->b = b;
}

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

void func_80024938_25538(s16 model, s16 player, s16 motion) {
    void *data;
    s32 dataNum;
    u8 type = 0;

    D_801026FC_1032FC[player] = 1;
    switch (motion & 0xC0) {
        case 0:
            type = 2;
            break;
        case 0x40:
            type = 1;
            break;
        case 0x80:
            type = 0;
            break;
    }
    dataNum = func_80024AB4_256B4(player, type, motion & 0xF);
    if (dataNum != -1) {
        data = DataRead(dataNum);
        D_800FFE00_100A00[player][type][motion & 0xF] = func_8003D8F0_3E4F0(D_800FC834_FD434[model].hmf, data, 0, D_800C9C68_CA868[type * 6 + player]);
        DataClose(data);
        func_80029A8C_2A68C(model);
    }
}

s32 func_80024AB4_256B4(s16 player, s16 type, s16 index) {
    return (D_800C9C5C_CA85C[player] << 16) | D_800C9CB0_CA8B0[index * 3 + type];
}

void func_80024B00_25700(s16 model, s16 player, s16 motion) {
    void *data;
    s32 dataNum;
    s16 index;
    s16 old;
    u8 type = 0;

    switch (motion & 0xC0) {
        case 0:
            type = 2;
            break;
        case 0x40:
            type = 1;
            break;
        case 0x80:
            type = 0;
            break;
    }
    index = motion & 0xF;
    if (D_800FFE00_100A00[player][type][index] == -1) {
        dataNum = func_80025718_26318(player, type, index);
        if (dataNum != -1) {
            data = DataRead(dataNum);
            D_800FFE00_100A00[player][type][index] = func_8003D8F0_3E4F0(D_800FC834_FD434[model].hmf, data, 0, D_800C9C68_CA868[type * 6 + player]);
            DataClose(data);
        }
    } else {
        old = D_800FFE00_100A00[player][type][index];
        D_800FFE00_100A00[player][type][index] = func_8003DBE8_3E7E8(D_800FC834_FD434[model].hmf, (u16)old, 0, D_800C9C68_CA868[type * 6 + player]);
        func_8003E888_3F488(old);
    }
}

void func_80024D10_25910(void) {
    omAddObj(0x7F76, 0, 0, -1, (omObjFunc)func_80024D58_25958);
    D_800F904C_F9C4C = func_800240C8_24CC8(0x13, 10);
}

void func_80024D58_25958(void) {
    func_800242BC_24EBC(D_800F904C_F9C4C);
}

void func_80024D78_25978(s16 type, f32 x, f32 y, f32 z) {
    UnkStruct_800CBB60 *entry;
    f32 posX;
    f32 posY;
    f32 posZ;
    s16 index;
    s16 slot;
    s16 model;
    s16 size;
    s16 i;

    if (type == 0) {
        func_800247EC_253EC(D_800F904C_F9C4C, 12.0f, 12.0f, 12.0f);
        index = func_800244F4_250F4(D_800F904C_F9C4C, 0, x, y, z, 4);
        model = D_800F904C_F9C4C->particles[index].model;
        HmfModelObjAttrSet(D_800F86D8_F92D8[model].unk00, 0x70000000, 0x70000000);
        func_80029F2C_2AB2C(D_800F86D8_F92D8[model].unk00, 0x1400);
        func_80021424_22024(model, (s32)D_800C9D14_CA914);
        D_800F86D8_F92D8[model].unk10 |= 0x100;
    } else if (type == 1) {
        func_800247EC_253EC(D_800F904C_F9C4C, 12.0f, 12.0f, 12.0f);
        index = func_800244F4_250F4(D_800F904C_F9C4C, 0, x, y, z, 4);
        model = D_800F904C_F9C4C->particles[index].model;
        HmfModelObjAttrSet(D_800F86D8_F92D8[model].unk00, 0x70000000, 0x70000000);
        func_80029F2C_2AB2C(D_800F86D8_F92D8[model].unk00, 0x1400);
        func_80021424_22024(model, (s32)D_800C9D50_CA950);
        D_800F86D8_F92D8[model].unk10 |= 0x100;
    } else {
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                posX = x;
                posY = y;
                posZ = z;
            } else {
                posX = x + ((rand8() & 0x1F) - 16) * 12.0f;
                posY = y + ((rand8() & 0x1F) - 16) * 12.0f;
                posZ = z + ((rand8() & 0x1F) - 16) * 1.2f;
            }
            size = i * 2.4f + 12.0f;
            func_800247EC_253EC(D_800F904C_F9C4C, size, size, size);
            slot = func_800244F4_250F4(D_800F904C_F9C4C, 0, posX, posY, posZ, 4);
            if (slot == -1) {
                break;
            }
            model = D_800F904C_F9C4C->particles[slot].model;
            HmfModelObjAttrSet(D_800F86D8_F92D8[model].unk00, 0x70000000, 0x70000000);
            func_80029F2C_2AB2C(D_800F86D8_F92D8[model].unk00, 0x1400);
            switch (i) {
                case 0:
                    func_80021424_22024(model, (s32)D_800C9D00_CA900);
                    break;
                case 1:
                    func_80021424_22024(model, (s32)D_800C9D14_CA914);
                    break;
                case 2:
                    func_80021424_22024(model, (s32)D_800C9D28_CA928);
                    break;
                case 3:
                    func_80021424_22024(model, (s32)D_800C9D3C_CA93C);
                    break;
            }
            func_800246F8_252F8(D_800F904C_F9C4C, slot, i * 4);
            D_800F86D8_F92D8[model].unk10 |= 0x100;
        }
    }
}

void func_8002523C_25E3C(s16 model, void *arg1) {
    HmfModel *entry = &D_800FC834_FD434[model];

    entry->unkB8 = arg1;
    if (entry->hmf != NULL) {
        entry->hmf->unkDC = (s32)arg1;
    }
    if (entry->unk02 != 0xFF) {
        D_800F92B4_F9EB4[entry->unk02].unk18 = (s32)arg1;
    }
}

void func_8002529C_25E9C(s16 arg0, s32 arg1) {
    D_800F92B4_F9EB4[arg0].unk18 = arg1;
}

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

s16 func_800252C4_25EC4(s32 dataNum) {
    s16 ret = -1;
    s16 index;

    switch ((s16)(dataNum >> 16)) {
        case 6:
            ret = 0x500;
            break;
        case 5:
            ret = 0x400;
            break;
        case 4:
            ret = 0x300;
            break;
        case 7:
            ret = 0x200;
            break;
        case 3:
            ret = 0x100;
            break;
        case 2:
            ret = 0;
            break;
    }
    if (ret == -1) {
        return -1;
    }
    index = dataNum;
    if (index != 0xD3) {
        if (index == 0xD2) {
            ret |= 1;
        } else if (index == 0xD1) {
            ret |= 2;
        }
    }
    return ret;
}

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

s32 func_80025718_26318(s16 player, s16 type, s16 index) {
    return (D_800C9C5C_CA85C[player] << 16) | D_800C9E00_CAA00[index * 3 + type];
}

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21B8_D2DB8);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21C4_D2DC4);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21D0_D2DD0);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21DC_D2DDC);

INCLUDE_RODATA("asm/nonmatchings/21920", D_800D21E8_D2DE8);
