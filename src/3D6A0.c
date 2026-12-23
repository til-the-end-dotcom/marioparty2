#include "common.h"
#include "types.h"

typedef struct {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ char unk1D;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u16 *unk28;
} UnkStruct_800CD2F8;

typedef struct {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ char unk1E;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ void *unk28;
    /* 0x2C */ void *unk2C;
    /* 0x30 */ UnkStruct_800CD2F8 *unk30;
} UnkStruct_800D1FCC;

typedef struct {
    /* 0x00 */ char unk00[0x30];
    /* 0x30 */ u8 *unk30;
    /* 0x34 */ u8 *unk34;
} UnkTexLoad32160;

typedef struct UnkStruct_800D1714 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ char unk8[2];
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
} UnkStruct_800D1714;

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

typedef struct UnkStruct_800D408C_Tex {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0C */ void *unkC;
    /* 0x10 */ void *unk10;
} UnkStruct_800D408C_Tex;

typedef struct UnkStruct_800D408C {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ UnkStruct_800D408C_Tex *unk0C;
    /* 0x10 */ UnkStruct_800D408C_Entry *unk10;
    /* 0x14 */ void *unk14;
} UnkStruct_800D408C;

typedef struct {
    f32 x;
    f32 y;
} UnkVec2_34DD0;

extern u8 D_800F92DD_F9EDD;
extern UnkStruct_800CD2F8 *D_800F9568_FA168;
extern UnkStruct_800D1714 *D_800FD7F8_FE3F8;
extern UnkStruct_800D408C *D_800FFDFC_1009FC;
extern u32 D_800CB000_CBC00[4];
extern u32 D_800CAFF0_CBBF0[4];
extern u32 D_800CB010_CBC10[4];
extern u32 D_800CB020_CBC20[4];
extern u32 D_800CB030_CBC30[4];

s32 func_8001F380_1FF80(char *arg0, char *arg1, s16 arg2);
UnkStruct_800D1FCC *func_8003CFA0_3DBA0(s32 arg0, char *name);
u8 *func_8001EA88_1F688(s32, void *, void *);
u8 *func_8001EB18_1F718(void *);
void func_8003D318_3DF18(UnkTexLoad32160 *load);
void func_8003D6DC_3E2DC(u8 *p, s32 arg1, UnkStruct_800CD2F8 *out);
UnkStruct_800CD2F8 *func_8003D55C_3E15C(char *arg0, s16 arg1);
void func_8003D6B8_3E2B8(UnkStruct_800CD2F8 *);
void func_8003D880_3E480(void);
void func_8003DEA4_3EAA4(void);
s16 func_8003F4C0_400C0(void);
s16 func_8003F520_40120(void);
extern HmfData_Unk84_Entry2 D_800CAD50_CB950;

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003CAA0_3D6A0);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003CB70_3D770);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003CDAC_3D9AC);

UnkStruct_800D1FCC *func_8003CF48_3DB48(s32 arg0, s16 arg1) {
    char name[0x20];

    func_8001F380_1FF80((char *)arg0, name, arg1);
    return func_8003CFA0_3DBA0(arg0, name);
}

void func_8003CF84_3DB84(s32 arg0, char *name) {
    func_8003CFA0_3DBA0(arg0, name);
}

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003CFA0_3DBA0);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003D070_3DC70);

void func_8003D318_3DF18(UnkTexLoad32160 *load) {
    char name[32];
    u8 *chunk;
    s16 id;
    s16 i;
    UnkStruct_800CD2F8 *entry;

    for (chunk = load->unk34; chunk < load->unk30; chunk = func_8001EB18_1F718(chunk + 4)) {
        chunk = func_8001EA88_1F688(0x50414C31, chunk, load->unk30);
        if (chunk == NULL) {
            break;
        }
        id = func_8001F380_1FF80((char *)load, name, (chunk[8] << 8) + chunk[9]);
        for (i = 0; i < 128; i++) {
            if (D_800F9568_FA168[i].unk20 == id && func_800B0FD0_B1BD0(D_800F9568_FA168[i].unk00, name) == 0) {
                break;
            }
        }
        if (i == 128) {
            for (i = 0; i < 128; i++) {
                if (D_800F9568_FA168[i].unk20 == 0) {
                    break;
                }
            }
            if (i == 128) {
                return;
            }
            entry = &D_800F9568_FA168[i];
            entry->unk20 = id;
            func_800B10E0_B1CE0(entry->unk00, name);
            entry->unk24 = (s32)load;
            entry->unk1C = 1;
            func_8003D6DC_3E2DC(chunk, (s32)load, entry);
        } else {
            entry = &D_800F9568_FA168[i];
            if (D_800F92DD_F9EDD & 2) {
                func_80027340_27F40(entry->unk28);
                entry->unk24 = (s32)load;
                func_8003D6DC_3E2DC(chunk, (s32)load, entry);
            }
            entry->unk1C++;
        }
    }
}

UnkStruct_800CD2F8 *func_8003D55C_3E15C(char *arg0, s16 arg1) {
    char name[0x20];
    u16 id;
    u16 i;

    id = func_8001F380_1FF80(arg0, name, arg1);
    for (i = 0; i < 128; i++) {
        if ((u16)D_800F9568_FA168[i].unk20 != 0 && (u16)D_800F9568_FA168[i].unk20 == id && func_800B0FD0_B1BD0(D_800F9568_FA168[i].unk00, name) == 0) {
            break;
        }
    }
    if (i == 128) {
        return NULL;
    }
    return &D_800F9568_FA168[i];
}

void func_8003D628_3E228(s32 arg0) {
    s16 i;

    for (i = 0; i < 128; i++) {
        if (D_800F9568_FA168[i].unk20 != 0 && D_800F9568_FA168[i].unk24 == arg0) {
            func_8003D6B8_3E2B8(&D_800F9568_FA168[i]);
        }
    }
}

void func_8003D6B8_3E2B8(UnkStruct_800CD2F8 *arg0) {
    arg0->unk20 = 0;
    arg0->unk24 = 0;
    func_80027340_27F40(arg0->unk28);
}

void func_8003D6DC_3E2DC(u8 *p, s32 arg1, UnkStruct_800CD2F8 *out) {
    s16 count;
    u16 *pal;
    s16 i;

    p += 0xA;
    count = (p[0] << 8) + p[1];
    out->unk28 = func_80027154_27D54(count * 2, 0x3A98);
    out->unk1E = count;
    p += 2;
    pal = out->unk28;
    for (i = 0; i < count; i++) {
        pal[i] = ((p[i * 4] & 0xF8) << 8) + ((p[i * 4 + 1] & 0xF8) << 3) + ((p[i * 4 + 2] & 0xF8) >> 2) + (p[i * 4 + 3] >= 0x80 ? 1 : 0);
    }
}

void func_8003D7D0_3E3D0(HmfData_Unk84_Entry2 *arg0) {
    HmfData *hmf;
    s16 i;
    s16 j;

    for (i = 0; i < 128; i++) {
        if (D_800FC834_FD434[i].hmf != NULL) {
            hmf = D_800FC834_FD434[i].hmf;
            for (j = 0; j < hmf->unk12; j++) {
                if (hmf->unk84[j].unkC == arg0) {
                    hmf->unk84[j].unkC = &D_800CAD50_CB950;
                }
            }
        }
    }
}

void func_8003D880_3E480(void) {
    s16 i;

    D_800FD7F8_FE3F8 = func_80027138_27D38(0x600);
    for (i = 0; i < 0x80; i++) {
        D_800FD7F8_FE3F8[i].unk0 = -1;
    }
    func_8003DEA4_3EAA4();
}

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003D8F0_3E4F0);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003DBE8_3E7E8);

void func_8003DEA4_3EAA4(void) {
    s16 i;

    D_800FFDFC_1009FC = func_80027138_27D38(0x300);
    for (i = 0; i < 0x20; i++) {
        D_800FFDFC_1009FC[i].unk0C = NULL;
    }
}

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003DF08_3EB08);

void func_8003E4F4_3F0F4(s16 arg0, s32 arg1, s32 arg2) {
    UnkStruct_800D1714 *p = &D_800FD7F8_FE3F8[arg0];

    p->unkA = arg2 | (p->unkA & ~arg1);
}

void func_8003E52C_3F12C(s32 arg0, u8 arg1) {
    UnkStruct_800D1714 *p = &D_800FD7F8_FE3F8[(s16)arg0];

    p->unk4 = arg1;
    p->unk2 = 0;
    p->unk6 = 0;
}

void func_8003E560_3F160(s32 arg0, u8 arg1) {
    UnkStruct_800D1714 *p = &D_800FD7F8_FE3F8[(s16)arg0];
    UnkStruct_800D408C_Entry *e;

    p->unk2 = arg1;
    e = &D_800FFDFC_1009FC[p->unk0].unk10[p->unk4];
    if (e->unk0 <= arg1) {
        p->unk2 = arg1 % e->unk0;
    }
    p->unk6 = 0;
    p->unkB = 16;
}

u8 func_8003E608_3F208(s16 arg0) {
    UnkStruct_800D1714 *p = &D_800FD7F8_FE3F8[arg0];
    UnkStruct_800D408C_Entry *e = &D_800FFDFC_1009FC[p->unk0].unk10[p->unk4];

    return e->unk0;
}

void func_8003E65C_3F25C(u16 arg0) {
    s16 i;
    s16 j;
    UnkStruct_800D1714 *p;
    UnkStruct_800D1714 *q;
    UnkStruct_800D408C_Entry *e;

    for (i = 0; i < 0x80; i++) {
        if (D_800FD7F8_FE3F8[i].unk0 == -1 || (D_800FD7F8_FE3F8[i].unkA & 4)) {
            continue;
        }
        p = &D_800FD7F8_FE3F8[i];
        if (p->unkA & 1) {
            continue;
        }
        e = &D_800FFDFC_1009FC[p->unk0].unk10[p->unk4];
        for (j = 0; j < arg0; j++) {
            p->unk6 += p->unkB;
            while (p->unk6 >= e->unk4[p->unk2].unk2 * 16) {
                p->unk6 -= e->unk4[p->unk2].unk2 * 16;
                p->unk2++;
                if (e->unk0 <= p->unk2) {
                    if ((p->unkA & 2) || e->unk4[p->unk2 - 1].unk2 != -1) {
                        p->unk2--;
                    } else {
                        p->unk2 = 0;
                        p->unk6 = 0;
                    }
                }
            }
        }
    }
}

void func_8003E808_3F408(s16 arg0, f32 arg1) {
    D_800FD7F8_FE3F8[arg0].unkB = arg1 * 16.0f;
}

void func_8003E888_3F488(s16 arg0) {
    UnkStruct_800D1714 *p = &D_800FD7F8_FE3F8[arg0];

    if (p->unk0 != -1) {
        func_8003E8E4_3F4E4(p->unk0);
        p->unk0 = -1;
    }
}

void func_8003E8E4_3F4E4(s16 arg0) {
    if (D_800FFDFC_1009FC[arg0].unk0C != NULL) {
        D_800FFDFC_1009FC[arg0].unk08--;
        if (D_800FFDFC_1009FC[arg0].unk08 == 0) {
            func_800273A8_27FA8(arg0 + 20000);
            D_800FFDFC_1009FC[arg0].unk0C = NULL;
        }
    }
}

void func_8003E964_3F564(s16 arg0) {
    func_8003E888_3F488(arg0);
}

void func_8003E984_3F584(void) {
    s16 i;

    for (i = 0; i < 32; i++) {
        if (D_800FFDFC_1009FC[i].unk0C != NULL) {
            D_800FFDFC_1009FC[i].unk0C = NULL;
            func_800273A8_27FA8(i + 20000);
        }
    }
    for (i = 0; i < 128; i++) {
        D_800FD7F8_FE3F8[i].unk0 = -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003EA44_3F644);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003EAF0_3F6F0);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003EBC8_3F7C8);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003EE44_3FA44);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003EEA4_3FAA4);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003EF04_3FB04);

INCLUDE_ASM("asm/nonmatchings/3D6A0", func_8003F240_3FE40);

s16 func_8003F4C0_400C0(void) {
    s16 i;

    for (i = 0; i < 0x80; i++) {
        if (D_800FD7F8_FE3F8[i].unk0 == -1) {
            return i;
        }
    }
    return -1;
}

s16 func_8003F520_40120(void) {
    s16 i;

    for (i = 0; i < 0x20; i++) {
        if (D_800FFDFC_1009FC[i].unk0C == NULL) {
            return i;
        }
    }
    return -1;
}

void func_8003F57C_4017C(s16 idx, s16 count) {
    UnkStruct_800D1714 *p;
    UnkStruct_800D408C_Entry *e;
    s16 j;

    if (D_800FD7F8_FE3F8[idx].unk0 == -1) {
        return;
    }
    p = &D_800FD7F8_FE3F8[idx];
    e = &D_800FFDFC_1009FC[p->unk0].unk10[p->unk4];
    p->unk2 = 0;
    p->unk6 = 0;
    for (j = 0; j < count; j++) {
        p->unk6++;
        while (p->unk6 >= e->unk4[p->unk2].unk2) {
            p->unk6 -= e->unk4[p->unk2].unk2;
            p->unk2++;
            if (e->unk0 <= p->unk2) {
                if ((p->unkA & 2) || e->unk4[p->unk2 - 1].unk2 != -1) {
                    p->unk2--;
                } else {
                    p->unk2 = 0;
                    p->unk6 = 0;
                }
            }
        }
    }
}

s32 func_8003F6F0_402F0(s16 overlayID) {
    s32 explanationOverlayID;

    if (overlayID < 30) {
        explanationOverlayID = 0x5F;
    } else {
        explanationOverlayID = 0x60;
    }
    return explanationOverlayID;
}

// = { 2, 1, 0, 0 }; //sSizShift

void func_8003F710_40310(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx *gfx = *gdl;

    gDPSetTextureImage(gfx++, fmt, siz, width, timg);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * D_800CB000_CBC00[siz]) + 7) >> 3, 0,
               G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadTile(gfx++, G_TX_LOADTILE, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * D_800CB000_CBC00[siz]) + 7) >> 3, 0,
               G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                   lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    *gdl = gfx;
}

void func_8003F93C_4053C(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt,
                        s32 rtile, s32 tmem) {
    Gfx *gfx = *gdl;

    gDPSetTextureImage(gfx++, fmt, siz, width, timg);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * D_800CB000_CBC00[siz]) + 7) >> 3, tmem,
               G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadTile(gfx++, G_TX_LOADTILE, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * D_800CB000_CBC00[siz]) + 7) >> 3, tmem,
               rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                   lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    *gdl = gfx;
}

// isn't this just gDPLoadTextureBlock?
void func_8003FB9C_4079C(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx *gfx = *gdl;
    timg = (u8 *)timg + ((width * ult) << (siz - 1));

    gDPSetTextureImage(gfx++, fmt, D_800CB010_CBC10[siz], 1,
                       timg);
    gDPSetTile(gfx++, fmt, D_800CB010_CBC10[siz], 0, 0, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0,
                 (((width * height) + D_800CB020_CBC20[siz]) >> D_800CB030_CBC30[siz]) - 1,
                 CALC_DXT(width, D_800CAFF0_CBBF0[siz]));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, ((width * D_800CB000_CBC00[siz]) + 7) >> 3, 0,
               G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls << 2, ult << 2, lrs << 2, lrt << 2);

    *gdl = gfx;
}

void func_8003FED8_40AD8(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx *gfx = *gdl;
    timg += (width * ult) >> 1;

    gDPSetTextureImage(gfx++, fmt, G_IM_SIZ_16b, 1, timg);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, (((width * height) + 3) >> 2) - 1, CALC_DXT_4b(width));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_4b, (((width >> 1) + 7) >> 3), 0,
               G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls << 2, ult << 2, lrs << 2, lrt << 2);
    *gdl = gfx;
}

void func_80040148_40D48(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt,
                        s32 rtile, s32 tmem) {
    Gfx *gfx = *gdl;
    timg = (u8 *)timg + ((width * ult) << (siz - 1));

    gDPSetTextureImage(gfx++, fmt, D_800CB010_CBC10[siz], 1, timg);
    gDPSetTile(gfx++, fmt, D_800CB010_CBC10[siz], 0, tmem, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0,
                 (((width * height) + D_800CB020_CBC20[siz]) >> D_800CB030_CBC30[siz]) - 1,
                 CALC_DXT(width, D_800CAFF0_CBBF0[siz]));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, ((width * D_800CB000_CBC00[siz]) + 7) >> 3, tmem,
               rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls << 2, ult << 2, lrs << 2, lrt << 2);

    *gdl = gfx;
}

void func_800404B0_410B0(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt,
                        s32 rtile, s32 tmem) {
    Gfx *gfx = *gdl;
    timg += (width * ult) >> 1;

    gDPSetTextureImage(gfx++, fmt, G_IM_SIZ_16b, 1, timg);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, (((width * height) + 3) >> 2) - 1, CALC_DXT_4b(width));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_4b, (((width >> 1) + 7) >> 3), tmem,
               rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls << 2, ult << 2, lrs << 2, lrt << 2);
    *gdl = gfx;
}

void func_8004075C_4135C(f32 (*m)[4], f64 x, f64 y, f64 angle) {
    f32 rad;

    angle -= (s32)(angle / 360.0) * 360;
    rad = angle * 3.14159 / 180.0;
    m[0][0] = cosf(rad);
    m[0][1] = sinf(rad);
    m[1][0] = -sinf(rad);
    m[1][1] = cosf(rad);
    m[3][0] = x;
    m[3][1] = y;
}

void func_80040840_41440(UnkVec2_34DD0 *v, f32 (*m)[4], s16 *out) {
    m[3][0] = v->x * m[0][0] + m[3][0] + v->y * m[1][0];
    m[3][1] = v->x * m[0][1] + m[3][1] + v->y * m[1][1];
    out[0] = (s32)(m[0][0] * 65536.0f) >> 16;
    out[1] = (s32)(m[0][1] * 65536.0f) >> 16;
    out[4] = (s32)(m[1][0] * 65536.0f) >> 16;
    out[5] = (s32)(m[1][1] * 65536.0f) >> 16;
    out[12] = (s32)(m[3][0] * 65536.0f) >> 16;
    out[13] = (s32)(m[3][1] * 65536.0f) >> 16;
    out[16] = (s32)(m[0][0] * 65536.0f);
    out[17] = (s32)(m[0][1] * 65536.0f);
    out[20] = (s32)(m[1][0] * 65536.0f);
    out[21] = (s32)(m[1][1] * 65536.0f);
    out[28] = (s32)(m[3][0] * 65536.0f);
    out[29] = (s32)(m[3][1] * 65536.0f);
}
