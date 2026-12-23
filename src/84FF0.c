#include "common.h"
#include "stdarg.h"
#include "game/vibrator.h"
#include "types.h"
#include "game/gamework_data.h"
#include "enums.h"
#include "game/window.h"
#include "game/object.h"

void func_8008DCDC_8E8DC(u32 mesId);
typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01; // width
    /* 0x02 */ char unk02[10];
} MessIcon; // size: 0xC

extern MessIcon D_800CD990_CE590[];
extern u8 D_800ED8E6_EE4E6;
extern s16 D_800ED8E8_EE4E8;
extern u8 D_800ED8E9_EE4E9;
extern s16 D_800ED8EA_EE4EA;
extern s8 D_8010106E_101C6E[5];

typedef struct UnkWinIconTbl {
    /* 0x00 */ u32 file;
    /* 0x04 */ u32 fileAlt;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ char unkA[2];
} UnkWinIconTbl;

typedef struct UnkStruct_800CDA88 {
    /* 0x00 */ s16 unk0[4];
    /* 0x08 */ s16 unk8;
} UnkStruct_800CDA88;

extern s32 D_800ED680_EE280;
extern s32 D_800ED684_EE284;
extern s32 D_800ED688_EE288;
extern s32 D_800CD5B0_CE1B0;
extern s16 D_800ED6B0_EE2B0[4];
extern s16 D_800ED8A8_EE4A8;
extern functionListEntry D_800ED890_EE490;
extern functionListEntry D_800ED89C_EE49C;
extern s16 D_800ED8E4_EE4E4;
extern UnkWinIconTbl D_800CD988_CE588[];
extern s16 D_800ED8B8_EE4B8[12];
extern u8 D_800F9512_FA112;
u16 func_80078EA8_79AA8(void);
extern UnkStruct_800CDA88 D_800FA048_FAC48[];
extern u8 D_800FD808_FE408;
extern u8 D_801026D4_1032D4;
extern u8 D_800CDA98_CE698[];
extern u8 *D_800CDAB0_CE6B0[];
extern u8 D_801013FA_101FFA;

void func_8003F710_40310(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs,
                        s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void func_8003FED8_40AD8(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height, s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void SprTexLoad(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt);
void func_80086C08_87808(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt);
void func_8003F93C_4053C(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs,
                        s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile,
                        s32 tmem);
void func_80040148_40D48(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs,
                        s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile,
                        s32 tmem);
void func_800404B0_410B0(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height, s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem);
void func_80088540_89140(s16 *contId);
void func_80088080_88C80(void);
void func_80088510_89110(s16);
void func_800884DC_890DC(s16 *contId);
void func_8008857C_8917C(s16);
s16 func_8008925C_89E5C(s32 arg0);
s16 func_800896A0_8A2A0(s16, s16);
s32 func_8008A6DC_8B2DC(TextWindow *);
s32 func_8008A700_8B300(TextWindow *, s32);
s32 func_8008A7A0_8B3A0(TextWindow *window);
s32 func_8008A7E8_8B3E8(TextWindow *);
void func_8008A834_8B434(TextWindow *);
void func_8008A8C0_8B4C0(TextWindow *);
void *func_8008B3BC_8BFBC(s16);
void func_8008B66C_8C26C(TextWindow *);
void func_8008A960_8B560(s16);
void func_8008AA44_8B644(s16 win);
s32 func_8008AA90_8B690(s16, s16);
void func_8008B154_8BD54(s16 id, s16 x, s16 y, s16 w, s16 h);
void func_8008B62C_8C22C(s16 arg0);
void func_8008D0BC_8DCBC(s16, s16, s16, s16, s16);
void func_8008D12C_8DD2C(u16 *buf);
s16 func_8008D250_8DE50(TextWindow *);
u8 func_8008D3C8_8DFC8(u8 *arg0);
void func_8008D8BC_8E4BC(u8 *src, u8 *dst);
void func_8008DAC0_8E6C0(s8);

extern OSPfs D_800ED6C0_EE2C0[4];
extern VibratorState D_800ED860_EE460[4];

void func_800885AC_891AC(VibratorSetting *setting);

#define INR(x, hi) ((0.0f <= (x)) & ((x) < (hi)))

extern f32 D_800ED660_EE260[8];

s32 DispCheck(f32 *quad);
void func_8008C828_8D428(TextWindow *, TextWindowUnkF4 *);
typedef struct MgModelObjPart {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 ofsY;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
} MgModelObjPart;
typedef struct MgModelObjWork {
    /* 0x000 */ s32 unk00;
    /* 0x004 */ void (*init)(omObjData *);
    /* 0x008 */ void (*update)(omObjData *);
    /* 0x00C */ void (*draw)(omObjData *);
    /* 0x010 */ Vec unk10;
    /* 0x01C */ f32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ MgModelObjPart partsA[10];
    /* 0x13C */ MgModelObjPart partsB[10];
    /* 0x254 */ s16 unk254[23];
    /* 0x282 */ u16 unk282;
    /* 0x284 */ u16 unk284;
    /* 0x286 */ u16 unk286;
    /* 0x288 */ u16 unk288;
    /* 0x28A */ u16 unk28A;
    /* 0x28C */ u16 unk28C;
    /* 0x28E */ u16 unk28E;
} MgModelObjWork;
void func_80087794_88394(omObjData *obj);

void func_800873D8_87FD8(omObjData *);
void func_80087D4C_8894C(omObjData *);
void func_80087F48_88B48(omObjData *);
typedef struct MgObjCallbacks {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ void (*init)(omObjData *);
    /* 0x08 */ void (*update)(omObjData *);
    /* 0x0C */ void (*draw)(omObjData *);
} MgObjCallbacks;
extern s32 D_800ED694_EE294;
extern s32 D_800ED690_EE290;
extern s32 D_800ED698_EE298;
extern s32 D_800CD5D0_CE1D0[4];
extern s16 D_800CD5E0_CE1E0[];
extern s16 D_800CD718_CE318[];
extern s32 D_800CD5B4_CE1B4[4];
extern s32 D_800CD5C4_CE1C4[];
extern s32 D_800ED68C_EE28C;
extern s32 D_800ED6A0_EE2A0;
void func_8004075C_4135C(f32 (*m)[4], f64 x, f64 y, f64 angle);
void func_80025830_26430(Mtx *, f32, f32, f32);
extern u8 D_800FDBE0_FE7E0;
Gfx *PutSprite(Gfx *gfx, HuSprite *sprite, Vtx *vtx, Mtx *mtx, s32 arg4);
extern Gfx *D_800F9294_F9E94;
extern Vtx *D_801016C0_1022C0;
extern s32 D_800ED69C_EE29C;
void func_80021160_21D60(s16, s32, s32);
void func_80021198_21D98(s16, u16);
extern u8 D_800CD854_CE454[];
extern void *D_800FFDF4_1009F4;
extern void *D_800FA6F4_FB2F4;
void func_80088F44_89B44(u8 *buf, s32 w, s32 h);
extern u8 D_800CD874_CE474[];
extern s16 D_800ED8B0_EE4B0;
#define SET_CHOICE(window,no) do { (window)->unk_31 = (window)->unk_32 = (no); } while (0)
extern u8 D_800CD850_CE450;
extern void *D_800FD8C4_FE4C4;
extern Process *D_800FC87C_FD47C;
extern u8 D_800CD851_CE451;
extern u8 D_800CD888_CE488[];
extern u8 D_8010105D_101C5D[];
typedef struct SprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} SprModelEntry;
s16 func_80018A64_19664(s32, s32);
u16 func_80018D64_19964(s32, s32, u8);
u16 func_8002109C_21C9C(s16, u16);
extern SprModelEntry *D_800F86D8_F92D8;
void func_800211E8_21DE8(s16, u8);
void func_80021250_21E50(s16, s32, s32, s32);
void func_8008AD94_8B994(s16, u8, u8, s16, s16);
extern s32 D_800FDC80_FE880;
extern u8 D_80102720_103320;
s32 func_8008BCB8_8C8B8(s16);
extern s32 D_800CDB98_CE798[];

// A window with a sprite as its background.
typedef struct WindowFrame {
    /* 0x00 */ u32 file;
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 height;
    /* 0x08 */ s16 textX;
    /* 0x0A */ s16 textY;
    /* 0x0C */ s16 textWidth;
    /* 0x0E */ s16 textHeight;
    /* 0x10 */ s16 centerX;
    /* 0x12 */ s16 centerY;
    /* 0x14 */ u8 unk14;
} WindowFrame; // Size 0x18

typedef struct WindowDither {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
} WindowDither; // Size 0x2

extern WindowDither D_800CDA90_CE690[4];
extern WindowFrame D_800CDAC0_CE6C0[];
HuSprite *func_80082550_83150(s16 group, s16 member);

s32 SprDispCheck(HuSprite *sprite) {
    HuSprite_Unk84_Unk00_Struct *cel;
    f32 sinVal;
    f32 cosVal;
    f32 x0, y0, x1, y1;

    cel = &sprite->unk_84->unk00[sprite->unk_90];
    sinVal = func_800B83C0_B8FC0(sprite->unk_20);
    cosVal = func_800B7890_B8490(sprite->unk_20);
    if (!(sprite->unk_24 & 0x10000)) {
        x0 = -cel->unk08 * sprite->unk_18;
        y0 = -cel->unk0A * sprite->unk_1C;
        x1 = (cel->unk04 - cel->unk08) * sprite->unk_18;
        y1 = (cel->unk06 - cel->unk0A) * sprite->unk_1C;
    } else {
        x0 = sprite->unk_3C;
        y0 = sprite->unk_3E;
        x1 = sprite->unk_40;
        y1 = sprite->unk_42;
    }
    D_800ED660_EE260[0] = cosVal * x0 + sinVal * y0 + sprite->unk_04;
    D_800ED660_EE260[1] = -sinVal * x0 + cosVal * y0 + sprite->unk_08;
    D_800ED660_EE260[2] = cosVal * x1 + sinVal * y0 + sprite->unk_04;
    D_800ED660_EE260[3] = -sinVal * x1 + cosVal * y0 + sprite->unk_08;
    D_800ED660_EE260[4] = cosVal * x1 + sinVal * y1 + sprite->unk_04;
    D_800ED660_EE260[5] = -sinVal * x1 + cosVal * y1 + sprite->unk_08;
    D_800ED660_EE260[6] = cosVal * x0 + sinVal * y1 + sprite->unk_04;
    D_800ED660_EE260[7] = -sinVal * x0 + cosVal * y1 + sprite->unk_08;
    return DispCheck(D_800ED660_EE260);
}

s32 DispCheck(f32 *quad) {
    s32 i;
    s32 j;
    f32 dx;
    f32 dy;
    f32 t;
    f32 p;
    f32 cx;
    f32 cy;

    for (i = 0; i < 4; i++) {
        if (0.0f <= quad[i * 2] && quad[i * 2] < 320.0f && 0.0f <= quad[i * 2 + 1] && quad[i * 2 + 1] < 240.0f) {
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        j = i + 1;
        if (j >= 4) {
            j = 0;
        }
        dx = quad[j * 2] - quad[i * 2];
        dy = quad[j * 2 + 1] - quad[i * 2 + 1];
        if (dy != 0.0f) {
            t = (0.0f - quad[i * 2 + 1]) / dy;
            if (INR(t, 1.0f)) {
                p = quad[i * 2] + t * dx;
                if (INR(p, 320.0f)) {
                    return 1;
                }
            }
            t = (240.0f - quad[i * 2 + 1]) / dy;
            if (INR(t, 1.0f)) {
                p = quad[i * 2] + t * dx;
                if (INR(p, 320.0f)) {
                    return 1;
                }
            }
        }
        if (dx != 0.0f) {
            t = (0.0f - quad[i * 2]) / dx;
            if (INR(t, 1.0f)) {
                p = quad[i * 2 + 1] + t * dy;
                if (INR(p, 240.0f)) {
                    return 1;
                }
            }
            t = (320.0f - quad[i * 2]) / dx;
            if (INR(t, 1.0f)) {
                p = quad[i * 2 + 1] + t * dy;
                if (INR(p, 240.0f)) {
                    return 1;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        j = i + 1;
        if (j >= 4) {
            j = 0;
        }
        dx = quad[j * 2] - quad[i * 2];
        dy = quad[j * 2 + 1] - quad[i * 2 + 1];
        cx = 160.0f - quad[j * 2];
        cy = 120.0f - quad[j * 2 + 1];
        if (dx * cy - dy * cx < 0.0f) {
            return 0;
        }
    }
    return 1;
}

void SprDisp(Gfx **gdl, HuSprite *sprite, s32 arg2) {
    HuSprite_Unk84_Unk00_Struct *cel;
    Gfx *gfx;
    Gfx *dl;
    f32 sx;
    f32 sy;
    f32 ox;
    f32 oy;
    f32 mf[4][4];
    s32 w;
    s32 idx;
    s32 rm;
    s32 isI;
    s32 size;
    Vtx *vtx;

    gfx = *gdl;
    sx = sprite->unk_18;
    sy = sprite->unk_1C;
    if (sprite->unk_84 == NULL) {
        return;
    }
    cel = &sprite->unk_84->unk00[sprite->unk_90];
    if ((sx <= 0.0f) | (sy <= 0.0f)) {
        return;
    }
    if (SprDispCheck(sprite) == 0) {
        return;
    }
    switch (sprite->unk_84->unk18) {
        case 4:
            D_800ED684_EE284 = G_IM_SIZ_4b;
            if (sprite->unk_84->unk1A == 1) {
                D_800ED680_EE280 = G_IM_FMT_IA;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                D_800ED680_EE280 = G_IM_FMT_CI;
                if (sprite->unk_98 != NULL) {
                    gDPLoadTLUT_pal16(gfx++, 0, sprite->unk_104);
                } else {
                    gDPLoadTLUT_pal16(gfx++, 0, sprite->unk_84->unk0C);
                }
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
                D_800CD5B0_CE1B0 = 0x80;
            }
            D_800ED688_EE288 = 0;
            break;
        case 8:
            D_800ED684_EE284 = G_IM_SIZ_8b;
            if (sprite->unk_84->unk1A == 1) {
                D_800ED680_EE280 = G_IM_FMT_IA;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                D_800ED680_EE280 = G_IM_FMT_CI;
                if (sprite->unk_98 != NULL) {
                    gDPLoadTLUT_pal256(gfx++, sprite->unk_104);
                } else {
                    gDPLoadTLUT_pal256(gfx++, sprite->unk_84->unk0C);
                }
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
                D_800CD5B0_CE1B0 = 0x80;
            }
            D_800ED688_EE288 = 2;
            break;
        case 16:
            D_800ED684_EE284 = G_IM_SIZ_16b;
            if (sprite->unk_84->unk1A == 1) {
                D_800ED680_EE280 = G_IM_FMT_IA;
            } else {
                D_800ED680_EE280 = G_IM_FMT_RGBA;
            }
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            D_800CD5B0_CE1B0 = 0x100;
            D_800ED688_EE288 = 2;
            break;
        case 32:
            D_800ED684_EE284 = G_IM_SIZ_32b;
            D_800ED680_EE280 = G_IM_FMT_RGBA;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            D_800CD5B0_CE1B0 = 0x100;
            D_800ED688_EE288 = 2;
            break;
        case 0x8004:
            D_800ED684_EE284 = G_IM_SIZ_4b;
            D_800ED680_EE280 = G_IM_FMT_I;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            D_800CD5B0_CE1B0 = 0x100;
            D_800ED688_EE288 = 0;
            break;
        case 0x8008:
            D_800ED684_EE284 = G_IM_SIZ_8b;
            D_800ED680_EE280 = G_IM_FMT_I;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            D_800CD5B0_CE1B0 = 0x100;
            D_800ED688_EE288 = 2;
            break;
    }
    w = (((cel->unk04 << D_800ED684_EE284) >> 4) << 4) >> D_800ED684_EE284;
    if (w < cel->unk04) {
        w += 16 >> D_800ED684_EE284;
    }
    switch (D_800ED680_EE280) {
        case G_IM_FMT_CI:
            if ((0x1000 >> D_800ED684_EE284) >= cel->unk06 * w) {
                D_800ED694_EE294 = cel->unk06;
            } else {
                D_800ED694_EE294 = (0x1000 >> D_800ED684_EE284) / w;
            }
            break;
        case G_IM_FMT_I:
            if (cel->unk06 * w <= 0x1000) {
                D_800ED694_EE294 = cel->unk06;
            } else {
                D_800ED694_EE294 = 0x1000 / w;
            }
            break;
        default:
            if ((0x2000 >> D_800ED684_EE284) >= cel->unk06 * w) {
                D_800ED694_EE294 = cel->unk06;
            } else {
                D_800ED694_EE294 = (0x2000 >> D_800ED684_EE284) / w;
            }
            break;
    }
    D_800ED690_EE290 = cel->unk06 / D_800ED694_EE294;
    D_800ED698_EE298 = cel->unk06 - D_800ED690_EE290 * D_800ED694_EE294;
    if (cel->unk04 % (16 >> D_800ED684_EE284) == 0 && ((cel->unk04 * D_800ED694_EE294) << D_800ED684_EE284) <= 0x1000) {
        idx = cel->unk04 >> D_800CD5D0_CE1D0[D_800ED684_EE284];
        if (D_800CD5E0_CE1E0[idx] >= D_800ED694_EE294 || D_800ED694_EE294 == D_800CD718_CE318[idx]) {
            D_800ED688_EE288++;
        }
    }
    gDPPipeSync(gfx++);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_H, D_800CD5B4_CE1B4[0], 2,
                    (((u32)sprite->unk_24 >> 2) & 3) << D_800CD5B4_CE1B4[0]);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_H, D_800CD5B4_CE1B4[1], 2,
                    ((((u32)sprite->unk_24 >> 4) ^ 3) & 3) << D_800CD5B4_CE1B4[1]);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_H, D_800CD5B4_CE1B4[2], 2,
                    (((u32)sprite->unk_24 >> 6) & 3) << D_800CD5B4_CE1B4[2]);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, D_800CD5B4_CE1B4[3], 2, D_800CD5C4_CE1C4[((u32)sprite->unk_24 >> 22) & 3]);
    if (((u32)sprite->unk_24 >> 6) & 2) {
        gDPSetRenderMode(gfx++, 0, 0);
        gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
        D_800ED68C_EE28C = 4;
    } else {
        isI = (u16)sprite->unk_84->unk18 >> 15;
        rm = (sprite->unk_24 & 0x4000000) ? Z_CMP | Z_UPD : 0;
        switch (((u32)sprite->unk_24 >> 10) & 3) {
            case 0:
                if (sprite->unk_24 & 0x1000) {
                    if ((sprite->unk_2C == 0x100) & (isI == 0)) {
                        rm |= 0x0C087008;
                    } else {
                        rm |= 0x404240;
                    }
                } else {
                    rm |= 0x0C084000;
                }
                break;
            case 1:
                if (sprite->unk_24 & 0x1000) {
                    if ((sprite->unk_2C == 0x100) & (isI == 0)) {
                        rm |= 0x443048;
                    } else {
                        rm |= 0x4041C8;
                    }
                } else {
                    rm |= 0x442008;
                }
                break;
            case 2:
                if (sprite->unk_24 & 0x1000) {
                    if ((sprite->unk_2C == 0x100) & (isI == 0)) {
                        rm |= 0x443048;
                    } else {
                        rm |= 0x4041C8;
                    }
                } else {
                    rm |= 0x442048;
                }
                break;
        }
        gDPSetRenderMode(gfx++, rm, 0);
        if (isI) {
            if (sprite->unk_2C == 0x100) {
                gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFDF2F9);
            } else {
                gDPSetCombine(gfx++, 0xFF97FF, 0xFF2DFEFF);
            }
        } else if (sprite->unk_2C == 0x100) {
            if (sprite->unk_24 & 0x2000000) {
                gDPSetCombine(gfx++, 0x60FEC1, 0x33FDF2F9);
            } else {
                gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
            }
        } else if (sprite->unk_24 & 0x2000000) {
            gDPSetCombine(gfx++, 0x6096C1, 0x332DFEFF);
        } else {
            gDPSetCombine(gfx++, 0xFF97FF, 0xFF2CFE7F);
        }
        gDPSetPrimColor(gfx++, 0, 0, sprite->unk_28[0], sprite->unk_28[1], sprite->unk_28[2], sprite->unk_2C);
        D_800ED68C_EE28C = 1;
    }
    D_800ED6A0_EE2A0 = ((u32)sprite->unk_24 >> 30) & 1;
    gSPSegment(gfx++, 2, osVirtualToPhysical(cel->unk00));
    if (D_800ED6A0_EE2A0 != 0) {
        if (sprite->unk_24 & 0x10000) {
            ox = (sprite->unk_3C - sprite->unk_40) * cel->unk08 / cel->unk04;
            oy = (sprite->unk_42 - sprite->unk_3E) * cel->unk0A / cel->unk06;
            sprite->unk_04 = sprite->unk_3C + (sprite->unk_40 - sprite->unk_3C) * cel->unk08 / cel->unk04;
            sprite->unk_08 = sprite->unk_3E + (sprite->unk_42 - sprite->unk_3E) * cel->unk0A / cel->unk06;
        } else {
            ox = -cel->unk08;
            oy = cel->unk0A;
        }
        mf[0][2] = mf[0][3] = mf[1][2] = mf[1][3] = mf[2][0] = mf[2][1] = mf[2][3] = mf[3][2] = 0.0f;
        mf[2][2] = mf[3][3] = 1.0f;
        func_8004075C_4135C(mf, sprite->unk_04 - 160.0f, 120.0f - sprite->unk_08, sprite->unk_20);
        func_80025830_26430((Mtx *)mf, sx, sy, 1.0f);
        func_80025770_26370((Mtx *)mf, ox, oy, 0.0f);
        func_800B3040_B3C40((Mtx *)mf, &sprite->unk_140[D_800FDBE0_FE7E0]);
        gSPMatrix(gfx++, osVirtualToPhysical(&sprite->unk_140[D_800FDBE0_FE7E0]), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    }
    if (sprite->unk_24 & 0x8000000) {
        if (sprite->unk_24 & 0x10000000) {
            if (D_800ED6A0_EE2A0 != 0) {
                dl = PutSprite(D_800F9294_F9E94, sprite, sprite->unk_134[sprite->unk_120],
                                        &sprite->unk_140[D_800FDBE0_FE7E0], arg2);
            } else {
                dl = PutSprite(D_800F9294_F9E94, sprite, NULL, NULL, arg2);
            }
            gSPEndDisplayList(dl++);
            size = (u32)dl - (u32)D_800F9294_F9E94;
            sprite->unk_128[sprite->unk_120] = func_80027138_27D38(size);
            bcopy(D_800F9294_F9E94, sprite->unk_128[sprite->unk_120], size);
            sprite->unk_124 = sprite->unk_128[sprite->unk_120];
            if (++sprite->unk_120 >= 3) {
                sprite->unk_120 = 0;
            }
            sprite->unk_24 &= ~0x10000000;
        }
        gSPDisplayList(gfx++, sprite->unk_124);
    } else if (D_800ED6A0_EE2A0 != 0) {
        vtx = D_801016C0_1022C0;
        gfx = PutSprite(gfx, sprite, vtx, &sprite->unk_140[D_800FDBE0_FE7E0], arg2);
        if (!(sprite->unk_24 & 0x2000)) {
            D_801016C0_1022C0 = vtx + (D_800ED690_EE290 + 2) * 2;
        } else {
            D_801016C0_1022C0 = vtx + (D_800ED690_EE290 + 2) * 4;
        }
        *gdl = gfx;
        return;
    } else {
        gfx = PutSprite(gfx, sprite, NULL, NULL, arg2);
    }
    *gdl = gfx;
}

Gfx *PutSprite(Gfx *gfx, HuSprite *sprite, Vtx *vtx, Mtx *mtx, s32 arg4) {
    HuSprite_Unk84_Unk00_Struct *cel;
    f32 texS;
    f32 tStep;
    f32 sx;
    f32 sy;
    f32 y;
    f32 yStep;
    f32 t;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 step;
    s32 cms;
    s32 cmt;
    s32 masks;
    s32 maskt;
    Vtx *vtxBase;
    s32 i;
    s32 j;
    s32 rest;
    s32 h;
    s32 dirS;
    s32 dirT;

    t = 0.0f;
    texS = 0.0f;
    tStep = 0.0f;
    cel = &sprite->unk_84->unk00[sprite->unk_90];
    sx = sprite->unk_18;
    sy = sprite->unk_1C;
    y = 0.0f;
    vtxBase = NULL;
    yStep = 0.0f;
    if (sprite->unk_24 & 0x2000) {
        gDPSetCycleType(gfx++, G_CYC_2CYCLE);
        gDPPipeSync(gfx++);
        gDPSetCombine(gfx++, 0x2527FF, 0x1FFC9238);
        gDPSetRenderMode(gfx++, 0x0C1841C8, 0);
        gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, sprite->unk_2C);
        D_800ED690_EE290 *= 2;
        D_800ED694_EE294 >>= 1;
    }
    if ((sprite->unk_24 & 0x30000) == 0x30000) {
        sprite->unk_30.f = (f32)(sprite->unk_40 - sprite->unk_3C) / (cel->unk04 * sx);
        sprite->unk_34.f = (f32)(sprite->unk_42 - sprite->unk_3E) / (cel->unk06 * sy);
    }
    if (sprite->unk_24 & 0x4000000) {
        gDPSetDepthSource(gfx++, G_ZS_PRIM);
        gDPSetPrimDepth(gfx++, sprite->unk_44, 0);
    }
    if (D_800ED698_EE298 != 0) {
        D_800ED69C_EE29C = D_800ED690_EE290 + 1;
    } else {
        D_800ED69C_EE29C = D_800ED690_EE290;
    }
    if (D_800ED6A0_EE2A0 != 0) {
        vtxBase = vtx;
        dirS = 0;
        if (sprite->unk_24 & 1) {
            x0 = cel->unk04 * 63.999;
            x1 = 0.0f;
        } else {
            x0 = 0.0f;
            x1 = cel->unk04 * 63.999;
            dirS = 1;
        }
        if (sprite->unk_24 & 2) {
            if (sprite->unk_24 & 0x10000) {
                y0 = (f32)(sprite->unk_3E - sprite->unk_42) / sprite->unk_34.f;
            } else {
                y0 = -cel->unk06;
            }
            dirT = -1;
        } else {
            y0 = 0.0f;
            dirT = 1;
        }
        t = 0.0f;
        rest = cel->unk06;
        for (i = 0; i < D_800ED690_EE290 + 2; i++) {
            if (rest < D_800ED694_EE294) {
                h = rest;
            } else {
                h = D_800ED694_EE294;
            }
            rest -= D_800ED694_EE294;
            if (sprite->unk_24 & 0x10000) {
                vtx[0].v.ob[0] = 0;
                vtx[1].v.ob[0] = (f32)(sprite->unk_40 - sprite->unk_3C) / sprite->unk_30.f;
            } else {
                vtx[0].v.ob[0] = -cel->unk04 * (sprite->unk_30.f - 1.0f) * (dirS ^ 1);
                vtx[1].v.ob[0] = cel->unk04;
            }
            vtx[0].v.ob[1] = vtx[1].v.ob[1] = y0;
            vtx[0].v.tc[0] = x0;
            vtx[1].v.tc[0] = x1;
            vtx[0].v.tc[1] = vtx[1].v.tc[1] = t * 128.0f;
            for (j = 0; j < 2; j++) {
                vtx[j].v.ob[2] = -1;
                vtx[j].v.cn[0] = 0;
                vtx[j].v.cn[1] = 0;
                vtx[j].v.cn[2] = 0;
                vtx[j].v.cn[3] = 0xFF;
            }
            if ((sprite->unk_24 & 0xC0000) && sprite->unk_38 != 0) {
                vtx[1].v.ob[0] = vtx[1].v.ob[0] * sprite->unk_30.f;
                vtx[0].v.tc[0] = vtx[0].v.tc[0] * sprite->unk_30.f;
                vtx[1].v.tc[0] = vtx[1].v.tc[0] * sprite->unk_30.f;
            }
            if ((sprite->unk_24 & 0x300000) && sprite->unk_3A != 0) {
                vtx[0].v.ob[1] = vtx[0].v.ob[1] * sprite->unk_34.f;
                vtx[1].v.ob[1] = vtx[1].v.ob[1] * sprite->unk_34.f;
                vtx[0].v.tc[1] = vtx[0].v.tc[1] * sprite->unk_34.f;
                vtx[1].v.tc[1] = vtx[1].v.tc[1] * sprite->unk_34.f;
            }
            if (sprite->unk_24 & 0x10000) {
                if (dirT < 0) {
                    y0 += (f32)((sprite->unk_42 - sprite->unk_3E) * h / D_800ED694_EE294) / sprite->unk_34.f;
                } else {
                    y0 += (f32)((sprite->unk_3E - sprite->unk_42) * h / D_800ED694_EE294) / sprite->unk_34.f;
                }
            } else {
                y0 += -dirT * h;
            }
            vtx += 2;
            t += h;
        }
    } else {
        if (sprite->unk_24 & 0x10000) {
            x0 = sprite->unk_3C;
            x1 = sprite->unk_40;
            y0 = sprite->unk_3E;
            sx = (f32)(sprite->unk_40 - sprite->unk_3C) / cel->unk04;
            sy = (f32)(sprite->unk_42 - sprite->unk_3E) / cel->unk06;
            step = (sprite->unk_42 - sprite->unk_3E) / D_800ED690_EE290;
        } else {
            x0 = sprite->unk_04 - cel->unk08 * sx;
            x1 = x0 + cel->unk04 * sx;
            y0 = sprite->unk_08 - cel->unk0A * sy;
            step = D_800ED694_EE294 * sy;
        }
        dirS = -1;
        if (sprite->unk_24 & 1) {
            texS = cel->unk04;
        } else {
            texS = 0.0f;
            dirS = 1;
        }
        dirT = -1;
        if (sprite->unk_24 & 2) {
            y = y0 + step * (D_800ED690_EE290 - 1) + D_800ED698_EE298 * sy;
            yStep = -step;
            t = step / sy - 1.0f;
        } else {
            y = y0;
            yStep = step;
            dirT = 1;
            t = 0.0f;
        }
        tStep = step / sy;
    }
    if (sprite->unk_24 & 0xC0000) {
        masks = sprite->unk_38;
        cms = (u32)sprite->unk_24 >> 18;
        cms--;
    } else {
        masks = 0;
        cms = 0;
    }
    if (sprite->unk_24 & 0x300000) {
        maskt = sprite->unk_3A;
        cmt = (u32)sprite->unk_24 >> 20;
        cmt--;
    } else {
        maskt = 0;
        cmt = 0;
    }
    rest = cel->unk06;
    for (i = 0; i < D_800ED69C_EE29C; i++) {
        if (rest < D_800ED694_EE294) {
            h = rest;
        } else {
            h = D_800ED694_EE294;
        }
        rest -= D_800ED694_EE294;
        SprTexLoad(&gfx, sprite, h, 0, i * D_800ED694_EE294, cel->unk04 - 1, i * D_800ED694_EE294 + h - 1, cms,
                           cmt, masks, maskt);
        if (D_800ED6A0_EE2A0 != 0) {
            gSPVertex(gfx++, &vtxBase[i * 2], 4, 0);
            gSP2Triangles(gfx++, 0, 2, 3, 0, 0, 3, 1, 0);
        } else {
            gSPScisTextureRectangle(gfx++, (s16)x0 << 2, (s16)y << 2, (s16)x1 << 2, (s16)(y + h * sy) << 2,
                                    G_TX_RENDERTILE, (s16)texS << 5, (s16)t << 5,
                                    (s32)(D_800ED68C_EE28C / sx * 1024.0f * dirS), (s32)(1.0f / sy * 1024.0f * dirT));
            if (dirT < 0 && rest < D_800ED694_EE294) {
                yStep = -(f32)rest * sy;
                tStep = (f32)rest / sy;
            }
            t += tStep;
            y += yStep;
        }
    }
    gDPPipeSync(gfx++);
    return gfx;
}

void SprTexLoad(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt) {
    HuSprite_Unk84_Unk00_Struct *tex = &sprite->unk_84->unk00[sprite->unk_90];
    Gfx *gfx = *gdl;

    switch (D_800ED688_EE288) {
        case 0:
            gDPLoadTextureTile_4b(gfx++, 0x02000000, D_800ED680_EE280, tex->unk04, height, uls, ult, lrs, lrt, 0, cms,
                                  cmt, masks, maskt, 0, 0);
            break;
        case 1:
            func_8003FED8_40AD8(&gfx, (u8 *)0x02000000, D_800ED680_EE280, tex->unk04, height, uls, ult, lrs, lrt, 0,
                               cms, cmt, masks, maskt, 0, 0);
            break;
        case 2:
            func_8003F710_40310(&gfx, (void *)0x02000000, D_800ED680_EE280, D_800ED684_EE284, tex->unk04, tex->unk06, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case 3:
            func_8003FB9C_4079C(&gfx, (void *)0x02000000, D_800ED680_EE280, D_800ED684_EE284, tex->unk04, height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
    }
    if (sprite->unk_24 & 0x2000) {
        func_80086C08_87808(&gfx, sprite, height, uls, ult, lrs, lrt, cms, cmt, masks, maskt);
    }
    *gdl = gfx;
}

void func_80086C08_87808(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt) {
    HuSprite_Unk84_Unk00_Struct *tex = &sprite->unk_84->unk00[sprite->unk_90];
    Gfx *gfx = *gdl;

    switch (D_800ED688_EE288) {
        case 0:
            gDPLoadMultiTile_4b(gfx++, 0x02000000, D_800CD5B0_CE1B0, 1, D_800ED680_EE280, tex->unk04, height, uls, ult,
                                lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case 1:
            func_800404B0_410B0(&gfx, (u8 *)0x02000000, D_800ED680_EE280, tex->unk04, height, uls, ult, lrs, lrt, 0,
                               cms, cmt, masks, maskt, 0, 0, 1, D_800CD5B0_CE1B0);
            break;
        case 2:
            func_8003F93C_4053C(&gfx, (void *)0x02000000, D_800ED680_EE280, D_800ED684_EE284, tex->unk04, tex->unk06, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0, 1, D_800CD5B0_CE1B0);
            break;
        case 3:
            func_80040148_40D48(&gfx, (void *)0x02000000, D_800ED680_EE280, D_800ED684_EE284, tex->unk04, height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0, 1, D_800CD5B0_CE1B0);
            break;
    }
    *gdl = gfx;
}

void func_80087010_87C10(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800ED6B0_EE2B0[i] = -1;
    }
}

omObjData *func_80087044_87C44(s16 prio, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    omObjData *obj;
    MgModelObjWork *work;
    s32 i;
    s16 *model;

    obj = omAddObj(prio, 23, 0, -1, func_800873D8_87FD8);
    model = obj->model;
    for (i = 0; i < 23; i++) {
        *model++ = -1;
    }
    work = func_80027154_27D54(sizeof(MgModelObjWork), 0x7918);
    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgModelObjWork));
    work->unk282 = arg1;
    work->unk284 = arg2;
    work->unk286 = arg3;
    work->unk288 = arg4;
    work->unk28A = 24;
    work->unk28C = 120;
    work->unk28E = 1;
    work->unk20 = 0;
    work->init = NULL;
    work->update = func_80087D4C_8894C;
    work->draw = func_80087F48_88B48;
    return obj;
}

void func_80087150_87D50(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->trans.x = x;
    arg0->trans.y = y;
    arg0->trans.z = z;
}

void func_80087160_87D60(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->rot.x = x;
    arg0->rot.y = y;
    arg0->rot.z = z;
}

void func_80087170_87D70(omObjData *obj, f32 x, f32 y, f32 z) {
    MgModelObjWork *work = obj->data;
    s16 model;

    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
    work->unk28C = y * 120.0f;
    work->unk28E = y;
    model = obj->model[2];
    if (model >= 0) {
        func_80029714_2A314(model, y * 3.0f, y * 3.0f, y * 3.0f);
    }
}

void func_80087270_87E70(omObjData *obj, f32 value) {
    MgModelObjWork *work = obj->data;

    work->unk1C = value;
}

void func_8008727C_87E7C(omObjData *obj, f32 x, f32 y, f32 z) {
    MgModelObjWork *work = obj->data;

    work->unk10.x = x;
    work->unk10.y = y;
    work->unk10.z = z;
}

void func_80087290_87E90(omObjData *obj, s32 value) {
    MgModelObjWork *work = obj->data;

    work->unk20 = value;
}

s32 func_8008729C_87E9C(omObjData *obj) {
    MgModelObjWork *work = obj->data;

    return work->unk20;
}

void func_800872A8_87EA8(omObjData *obj, u16 mode) {
    MgModelObjWork *work;
    s16 model;
    s16 i;
    MgModelObjPart *part;

    model = obj->model[0];
    if (model >= 0) {
        switch (mode) {
            case 0:
                func_80029C74_2A874(model, 0.0f);
                break;
            case 4:
                part = ((MgModelObjWork *)obj->data)->partsA;
                for (i = 10; i != 0; i--) {
                    part->unk18 = 0;
                    part++;
                }
                part = ((MgModelObjWork *)obj->data)->partsB;
                for (i = 10; i != 0; i--) {
                    part->unk18 = 0;
                    part++;
                }
                break;
        }
        func_800298A4_2A4A4(model, 4, mode);
        func_800298A4_2A4A4(obj->model[1], 4, mode);
        for (i = 2; i < 23; i++) {
            func_800298A4_2A4A4(obj->model[i], 4, 4);
        }
    }
}

void func_800873D8_87FD8(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s16 model;
    s16 spr;
    s16 front;
    s16 back;
    s32 i;

    if (D_800ED6B0_EE2B0[0] < 0) {
        D_800ED6B0_EE2B0[0] = model = func_80018A98_19698(0x23, work->unk282);
    } else {
        model = func_80027D3C_2893C(D_800ED6B0_EE2B0[0]);
    }
    obj->model[0] = model;
    func_80029E80_2AA80(model, 1, 1);
    if (D_800ED6B0_EE2B0[1] < 0) {
        D_800ED6B0_EE2B0[1] = model = func_80018A64_19664((work->unk288 != 0 ? 13 : 0) | 4, work->unk284);
    } else {
        model = func_80027D3C_2893C(D_800ED6B0_EE2B0[1]);
    }
    obj->model[1] = model;
    if (D_800ED6B0_EE2B0[2] < 0) {
        D_800ED6B0_EE2B0[2] = spr = func_80018D64_19964(0x14, work->unk286 | 4, 8);
    } else {
        spr = func_8002109C_21C9C(D_800ED6B0_EE2B0[2], 8);
    }
    work->unk254[2] = spr;
    model = D_800F86D8_F92D8[spr].model;
    obj->model[2] = model;
    func_800298A4_2A4A4(model, 4, 4);
    func_800211E8_21DE8(spr, 0xC0);
    func_80021250_21E50(spr, 0xFF, 0xFF, 0xBE);
    HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
    func_80021160_21D60(spr, 4, 0);
    func_800297E8_2A3E8(model, work->unk28E * 3.0f, work->unk28E * 3.0f, work->unk28E * 3.0f);
    front = 3;
    back = 13;
    for (i = 0; i < 10; i++, front++, back++) {
        if (D_800ED6B0_EE2B0[3] < 0) {
            D_800ED6B0_EE2B0[3] = spr = func_80018D64_19964(0xE, work->unk286, 8);
        } else {
            spr = func_8002109C_21C9C(D_800ED6B0_EE2B0[3], 8);
        }
        work->unk254[front] = spr;
        model = D_800F86D8_F92D8[spr].model;
        obj->model[front] = model;
        HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
        func_800297E8_2A3E8(model, 2.0f, 2.0f, 2.0f);
        func_800298A4_2A4A4(model, 4, 4);
        spr = func_8002109C_21C9C(D_800ED6B0_EE2B0[3], 8);
        work->unk254[back] = spr;
        model = D_800F86D8_F92D8[spr].model;
        obj->model[back] = model;
        HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
        func_800297E8_2A3E8(model, 2.0f, 2.0f, 2.0f);
        func_800298A4_2A4A4(model, 4, 4);
        func_800211E8_21DE8(spr, i * 15 + 0x60);
    }
    obj->func = func_80087794_88394;
}

void func_80087794_88394(omObjData *obj) {
    MgObjCallbacks *callbacks = obj->data;

    if (callbacks->init != NULL) {
        callbacks->init(obj);
    }
    if (callbacks->update != NULL) {
        callbacks->update(obj);
    }
    if (callbacks->draw != NULL) {
        callbacks->draw(obj);
    }
}

s32 func_800877FC_883FC(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s32 count = 0;
    f32 grow = 4.0f / work->unk28A;
    f32 shrink = -1.6f / work->unk28A;
    f32 max = work->unk28E * 2.0f;
    MgModelObjPart *part;
    f32 angle;
    f32 sn;
    f32 cs;
    f32 x;
    f32 y;
    f32 z;
    f32 t;
    f32 scale;
    f32 rate;
    f32 dx;
    f32 dz;
    s16 model;
    s32 i;

    angle = D_800FD474_FE074.y + 90.0f;
    part = work->partsA;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    sn = func_800B83C0_B8FC0(angle);
    cs = func_800B7890_B8490(angle);
    for (i = 3; i < 23; part++, i++) {
        if (i == 13) {
            part = work->partsB;
        }
        if (part->unk18 == 0) {
            continue;
        }
        model = obj->model[i];
        count++;
        switch (part->unk18) {
            case 1:
                if (part->unk1A != 0) {
                    part->unk1A = part->unk1A - 1;
                    continue;
                }
                part->unk18 = 2;
                part->unk1A = work->unk28A;
                func_800297E8_2A3E8(model, part->unk14, part->unk14, part->unk14);
                y = func_800B83C0_B8FC0(part->angle) * part->ofsY;
                x = y * sn;
                z = y * cs;
                y = func_800B7890_B8490(part->angle) * part->ofsY;
                x += part->pos.x;
                y += part->pos.y;
                z += part->pos.z;
                func_80029714_2A314(model, x, y, z);
                func_800298A4_2A4A4(model, 4, 0);
                if (i == 3) {
                    func_800298A4_2A4A4(obj->model[2], 4, 0);
                    dx = sn * 10.0f;
                    dz = cs * 10.0f;
                    func_80029714_2A314(obj->model[2], x + dx, y - 10.0f, z + dz);
                    func_80021160_21D60(work->unk254[2], 4, 4);
                }
                continue;
            case 2:
                if (part->unk1A != 0 && part->unk14 < max) {
                    rate = grow;
                    goto update;
                }
                part->unk18 = 3;
                break;
            case 3:
                if (part->unk1A != 0) {
                    rate = shrink;
                update:
                    scale = rate + part->unk14;
                    part->unk14 = scale;
                    func_800297E8_2A3E8(model, scale, scale, scale);
                    x = work->unk10.x - part->pos.x;
                    y = work->unk10.y - part->pos.y;
                    z = work->unk10.z - part->pos.z;
                    t = part->unk1A;
                    x /= t;
                    y /= t;
                    z /= t;
                    part->pos.x = x + part->pos.x;
                    part->pos.y = y + part->pos.y;
                    part->pos.z = z + part->pos.z;
                    y = func_800B83C0_B8FC0(part->angle) * part->ofsY;
                    x = y * sn;
                    z = y * cs;
                    y = func_800B7890_B8490(part->angle) * part->ofsY;
                    x += part->pos.x;
                    y += part->pos.y;
                    z += part->pos.z;
                    func_80029714_2A314(model, x, y, z);
                    if (i == 3) {
                        dx = sn * 10.0f;
                        dz = cs * 10.0f;
                        func_80029714_2A314(obj->model[2], x + dx, y - 10.0f, z + dz);
                        func_80021198_21D98(work->unk254[2], part->unk1A % 8);
                    }
                    part->ofsY -= part->ofsY / part->unk1A;
                    part->angle = 450.0f / work->unk28A + part->angle;
                    if (part->angle > 360.0f) {
                        part->angle -= 360.0f;
                    } else if (part->angle < 0.0f) {
                        part->angle += 360.0f;
                    }
                    part->unk1A--;
                } else {
                    part->unk18 = 0;
                    func_800298A4_2A4A4(model, 4, 4);
                    if (i < 13) {
                        func_8007959C_7A19C(9);
                    }
                }
                break;
        }
    }
    return count;
}

void func_80087D4C_8894C(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    MgModelObjPart *part;
    f32 time;
    s16 model;
    s32 state;
    s32 delay;
    s32 i;

    state = work->unk20;
    if (state > 0) {
        model = obj->model[0];
        switch (state) {
            case 1:
                func_80029E80_2AA80(model, 1, 0);
                work->unk20 = 2;
                func_8007959C_7A19C(189);
                break;
            case 2:
                time = func_80029CE4_2A8E4(model);
                if (func_80029D0C_2A90C(model) <= time) {
                    work->unk20 = 3;
                    part = work->partsA;
                    delay = 0;
                    for (i = 0; i < 10; i++, part++) {
                        part->unk1A = delay;
                        delay += 2;
                        part->ofsY = work->unk28C;
                        part->angle = 180.0f;
                        part->unk14 = work->unk28E;
                        part->unk18 = 1;
                        part->pos.x = obj->trans.x;
                        part->pos.y = obj->trans.y + part->ofsY;
                        part->pos.z = obj->trans.z;
                    }
                    part = work->partsB;
                    delay--;
                    for (i = 0; i < 10; i++, part++) {
                        part->unk1A = delay;
                        delay++;
                        part->ofsY = work->unk28C;
                        part->angle = 180.0f;
                        part->unk14 = work->unk28E;
                        part->unk18 = 1;
                        part->pos.x = obj->trans.x;
                        part->pos.y = obj->trans.y + part->ofsY;
                        part->pos.z = obj->trans.z;
                    }
                }
                break;
            case 3:
                if (func_800877FC_883FC(obj) == 0) {
                    work->unk20 = 0;
                }
                break;
        }
    }
}

void func_80087F48_88B48(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s16 model = obj->model[1];
    f32 base;
    f32 scale;

    func_80029714_2A314(model, obj->trans.x, work->unk1C, obj->trans.z);
    scale = obj->trans.y - work->unk1C - obj->scale.y * 50.0f;
    if (work->unk288 == 0) {
        base = obj->scale.y * 0.58f;
    } else {
        base = obj->scale.y * 1.2f;
    }
    if (scale < 0.0f) {
        scale = base;
    } else {
        scale = base - scale * 0.002f;
        if (scale < 0.00001f) {
            scale = 0.00001f;
        }
    }
    func_800297E8_2A3E8(model, scale, scale, scale);
    func_8002979C_2A39C(model, obj->rot.x, obj->rot.y, obj->rot.z);
}

void func_80088080_88C80(void) {
    s16 i;
    VibratorState *state;
    OSPfs *pfs;

    if (D_800ED8A8_EE4A8 == 0) {
        for (i = 0; i < 4; i++) {
            state = &D_800ED860_EE460[i];
            pfs = &D_800ED6C0_EE2C0[i];

            if (state->stat != 0) {
                if (state->duration != 0) {
                    state->duration--;
                    osMotorStop(pfs);
                }
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            state = &D_800ED860_EE460[i];
            pfs = &D_800ED6C0_EE2C0[i];

            switch (state->mode) {
                case 1:
                    // stopping mode
                    state->duration--;
                    if (state->duration == 0) {
                        state->stat = 1;
                        state->mode = 0;
                    }
                    osMotorStop(pfs);
                    break;

                case 2:
                    // starting mode
                    osMotorStart(pfs);
                    state->stat = 2;
                    state->mode = 0;
                    break;

                case 3:
                    // oscillating mode
                    if (state->timer <= 0) {
                        switch (state->stat) {
                            case 1:
                                if (state->onTime != 0) {
                                    osMotorStart(pfs);
                                    state->stat = 2;
                                    state->timer = state->onTime;
                                }
                                break;
                            case 2:
                                if (state->offTime != 0) {
                                    osMotorStop(pfs);
                                    state->stat = 1;
                                    state->timer = state->offTime;
                                }
                                break;
                        }
                    }
                    state->timer--;

                    // check if oscillation should end
                    if (state->duration != 0) {
                        state->duration--;
                        if (state->duration == 0) {
                            state->mode = 1;
                            state->duration = 3;
                        }
                    }
                    break;
            }
        }
    }
}

void func_800882BC_88EBC(void) {
    s16 i;
    s16 id;

    D_800ED8A8_EE4A8 = 0;

    for (i = 0; i < 4; ++i) {
        id = i;
        func_80088540_89140(&id);
    }
}

s32 func_8008830C_88F0C(void) {
    s16 i;

    for (i = 0; i < 4; ++i) {
        func_800883B8_88FB8(&i);
    }

    return 0;
}

void func_80088350_88F50(void) {
    unkMesg siMesg;

    D_800ED8A8_EE4A8 = 1;
    func_8007EE0C_7FA0C(&siMesg, &func_8008830C_88F0C, NULL, 1);
    func_8007EB8C_7F78C(&D_800ED890_EE490, 0, &func_80088080_88C80);
    func_8007EB8C_7F78C(&D_800ED89C_EE49C, 1, &func_800882BC_88EBC);
}

s32 func_800883B8_88FB8(s16 *contId) {
    s16 id;
    s32 result;

    id = *contId;
    result = osMotorInit(&D_800FA5E0_FB1E0, &D_800ED6C0_EE2C0[id], (s32)id);
    if (result == 0) {
        D_800ED860_EE460[*contId].stat = 1; // motor initialized and off
        osMotorStop(&D_800ED6C0_EE2C0[*contId]);
    } else {
        D_800ED860_EE460[*contId].stat = 0; // no rumble pak
    }
    D_800ED860_EE460[*contId].mode = 0; // set to idle mode
    return result;
}

void func_800884AC_890AC(s16 contId) {
    unkMesg siMesg;
    func_8007EE0C_7FA0C(&siMesg, func_800883B8_88FB8, &contId, 1);
}

void func_800884DC_890DC(s16 *contId) {
    VibratorState *state;

    state = &D_800ED860_EE460[*contId];
    if (state->stat != 0) {
        state->mode = 2; // set to starting mode
    }
}

void func_80088510_89110(s16 contId) {
    unkMesg siMesg;
    func_8007EE0C_7FA0C(&siMesg, func_800884DC_890DC, &contId, 1);
}

void func_80088540_89140(s16 *contId) {
    VibratorState *state;

    state = &D_800ED860_EE460[*contId];
    if (state->stat != 0) {
        state->mode = 1;     // set to stopping mode
        state->duration = 3; // 3-frame wind-down
    }
}

void func_8008857C_8917C(s16 contId) {
    unkMesg siMesg;
    func_8007EE0C_7FA0C(&siMesg, func_80088540_89140, &contId, 1);
}

void func_800885AC_891AC(VibratorSetting *setting) {
    VibratorState *state;

    state = &D_800ED860_EE460[setting->stateIdx];
    if (state->stat != 0) {
        state->stat = 1; // start with motor off
        state->mode = 3; // oscillating mode
        state->onTime = setting->onTime;
        state->offTime = setting->offTime;
        state->duration = setting->duration;
        state->timer = 0;
    }
}

void func_80088604_89204(s16 contId, s16 onTime, s16 offTime, s16 duration) {
    unkMesg siMesg;
    VibratorSetting setting;

    setting.stateIdx = contId;
    setting.onTime = onTime;
    setting.offTime = offTime;
    setting.duration = duration;
    func_8007EE0C_7FA0C(&siMesg, func_800885AC_891AC, &setting, 1);
}

extern u8 D_01142DD0[]; // ROM address of the message data
extern u8 D_800F851A_F911A;

// 1: Japanese, 2: English, 3 and 4: other languages (inferred from the message files).
// The macro and its name are inferred: the code only matches if this store is a statement block of its own.
#define LANGUAGE_SET(lang)         \
    do {                           \
        D_800CD851_CE451 = (lang); \
    } while (0)

void func_80088640_89240(void) {
    Process *temp_v0_4;
    void *temp_v0_6;
    s16 i;

    if (D_800CD850_CE450 == 0) {
        D_800F920C_F9E0C = HuMemMemoryAllocTemp(sizeof(TextWindow) * 14);

        for (i = 0; i < 14; i++) {
            D_800F920C_F9E0C[i].unk5E = -1;
        }

        D_800F920C_F9E0C[0].unk62 = -1;
        D_800F920C_F9E0C[0].unk64 = 1;
        D_800F920C_F9E0C[0].unk5E = 0;
        D_800F920C_F9E0C[1].unk62 = 0;
        D_800F920C_F9E0C[1].unk64 = -1;
        D_800F920C_F9E0C[1].unk5E = -0x218;
        D_801026D4_1032D4 = 0;
        D_800FD808_FE408 = 0;
        D_800ED8B0_EE4B0 = 0x2710;
        LANGUAGE_SET(2);

        switch (D_800CD851_CE451) {
            case 1:
                func_80068C14_69814((u32)D_01142DD0);
                D_800FD8C4_FE4C4 = DataReadTemp(53);
                break;
            case 2:
                func_80068C14_69814((u32)D_01142DD0);
                D_800FD8C4_FE4C4 = DataReadTemp(52);
                break;
            case 3:
                D_800FD8C4_FE4C4 = DataReadTemp(54);
                break;
            case 4:
                D_800FD8C4_FE4C4 = DataReadTemp(54);
                break;
        }

        temp_v0_4 = omAddPrcObj(func_8008B6F4_8C2F4, 0x1001, 0x800, 0);
        D_800FC87C_FD47C = temp_v0_4;
        omPrcSetStatBit(temp_v0_4, 0xA0);

        D_800CD850_CE450 = 1;
        D_800F9512_FA112 = 0;
        D_800F851A_F911A = 0;
        D_800FFDF4_1009F4 = DataReadTemp(49);
        D_800FA6F4_FB2F4 = DataReadTemp(50);

        for (i = 0; i < 22; i++) {
            D_800ED8B8_EE4B8[i] = -1;
        }

        temp_v0_6 = DataRead(90);
        D_800ED8E4_EE4E4 = SprAnimRead(temp_v0_6);
        DataClose(temp_v0_6);

        for (i = 0; i < 5; i++) {
            D_8010106E_101C6E[i] = 0;
        }

        D_801013FA_101FFA = 0xC;
    }
}

s16 func_800888A8_894A8(s16 x, s16 y, s16 w, s16 h, s32 arg4, s16 flags) {
    TextWindow *window;
    HuSprite *spr;
    s16 id;
    s16 i;
    s16 grp;
    s32 size;
    s32 ww;
    s32 hh;

    for (id = 2; id < 14; id++) {
        if (D_800F920C_F9E0C[id].unk5E == -1) {
            break;
        }
    }
    if (id == 14) {
        return -1;
    }
    if (w & 1) {
        w++;
    }
    window = &D_800F920C_F9E0C[id];
    window->unk64 = 1;
    window->unk62 = D_800F920C_F9E0C[1].unk62;
    window->unk5E = 0x7D00;
    D_800F920C_F9E0C[D_800F920C_F9E0C[1].unk62].unk64 = id;
    D_800F920C_F9E0C[1].unk62 = id;
    window->unk40 = w;
    window->unk42 = h;
    if (flags & 2) {
        window->unk3C = (320 - w) / 2;
        window->unk3E = (240 - h) / 2;
    } else if (!(flags & 4)) {
        if (x + w > 0x128) {
            window->unk3C = 0x128 - w;
        } else {
            window->unk3C = x;
        }
        if (y + h > 0xE0) {
            window->unk3E = 0xE0 - h;
        } else {
            window->unk3E = y;
        }
    } else {
        window->unk3C = x;
        window->unk3E = y;
    }
    window->unk44 = (w + 15) & 0xFFF0;
    window->unk46 = h + 16;
    window->unkEC = window->unkF0 = 1.0f;
    window->unk4C = window->unk4E = window->unk54 = window->unk56 = 4;
    window->unk50 = w - 8;
    window->unk52 = h - 8;
    window->unk20 = 0;
    window->unk22 = 7;
    window->unk_33 = 7;
    window->unk23 = 7;
    window->unk25 = window->unk26 = 1;
    window->unk27 = 10;
    window->unk28 = 12;
    window->unk_29 = 0;
    window->unk_2A = 2;
    window->unk58 = window->unk40 - window->unk27;
    window->unk5A = window->unk42 - window->unk28;
    window->unk48 = window->unk4A = 0;
    window->unk2D = D_800CD854_CE454[0];
    window->unk2E = D_800CD854_CE454[1];
    window->unk2F = D_800CD854_CE454[2];
    window->unk21 = 15;
    window->unk_31 = window->unk_32 = 0;
    window->unk_38 = 0;
    window->unkD0 = NULL;
    window->unkA6 = 0;
    window->unkAC = -1;
    window->unk_35 = 12;
    for (i = 0; i < 5; i++) {
        window->unk_B8[i] = NULL;
        window->unk_B2[i] = -1;
    }
    window->unkE0[0] = NULL;
    window->unk6A = -1;
    window->unk24 = 0;
    for (i = 0; i < 0x16; i++) {
        window->unk_6E[i] = (i < 3) ? 0 : -1;
    }
    window->unk_6E[0x16] = 0;
    window->unk66 = SprAnimRead(D_800FFDF4_1009F4);
    window->unk68 = SprAnimRead(D_800FA6F4_FB2F4);
    window->unk_6C = grp = SprCreate(0x16, 5);
    func_80082488_83088(grp, 0, 0x100);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, 0x1009000);
    SprAnimSet(grp, 0, window->unk66, 0);
    func_8008225C_82E5C(grp, 0, 0);
    func_800824F4_830F4(grp, 0, -1);
    SprPosSet(grp, 0, window->unk3C, window->unk3E);
    func_80082450_83050(window->unk_6C, 0, 0x40, 0x40, 0x80);
    spr = func_80082550_83150(grp, 0);
    if (!(flags & 8)) {
        spr->unk_84->unk00[0].unk04 = w;
        spr->unk_84->unk00[0].unk06 = h;
        func_800271D8_27DD8(spr->unk_84->unk00[0].unk00);
        ww = w;
        hh = h;
        size = ww * hh / 2;
        spr->unk_84->unk00[0].unk00 = window->unkDC = func_80027138_27D38(size);
        func_800B0EF0_B1AF0(window->unkDC, 0xFF, size);
        if (!(flags & 1)) {
            func_80088F44_89B44(window->unkDC, ww, hh);
        }
        func_80082488_83088(grp, 0, 100);
        SprAttrReset(grp, 0, 0x8000);
        func_8008225C_82E5C(grp, 0, 0);
    } else {
        func_80082488_83088(grp, 0, 0);
        SprAttrSet(grp, 0, 0x8000);
        func_8008225C_82E5C(grp, 0, 0);
    }
    func_80082488_83088(grp, 1, 0x100);
    SprAttrReset(grp, 1, 0xFFFF);
    SprAttrSet(grp, 1, 0x1009000);
    SprAnimSet(grp, 1, window->unk68, 0);
    func_8008225C_82E5C(grp, 1, 0);
    SprPosSet(grp, 1, 0, 0);
    func_800824F4_830F4(grp, 1, 0);
    bcopy(D_800CD874_CE474, window, 0x20);
    for (i = 0; i < 0x16; i++) {
        SprPrioSet(grp, i, D_800ED8B0_EE4B0);
    }
    SprPrioSet(grp, 2, D_800ED8B0_EE4B0 - 1);
    window->unk60 = D_800ED8B0_EE4B0;
    D_800ED8B0_EE4B0 -= 0x20;
    window->unkAA = 0x32D;
    return id;
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_80088F44_89B44);

void func_800890CC_89CCC(s16 win, s32 mess, s16 x, s16 y) {
    TextWindow *window = &D_800F920C_F9E0C[win];
    s16 width;

    if (window->unkD0 != NULL && window->unkD4 != 0) {
        func_80068D24_69924(window->unkD0);
    }
    window->unk5C = 1;
    if ((u32)mess > 0x80000000) {
        window->unkD4 = 0;
        window->unkCC = (u8 *)mess;
    } else {
        window->unkD4 = 1;
        window->unkCC = window->unkD0 = func_80068CD4_698D4(mess);
    }
    if (x >= 0) {
        window->unk54 = x;
    } else if (x == -2) {
        width = func_8008925C_89E5C((s32)window->unkCC);
        window->unk54 = (window->unk40 - width) / 2;
        window->unk_38 |= 0x800;
    }
    if (y >= 0) {
        window->unk56 = y;
    } else if (y == -2) {
        window->unk56 = (window->unk42 - 0xC) / 2;
        window->unk_38 |= 0x1000;
    }
    window->unk20 = 1;
    window->unk_30 = 0;
}

s16 func_80089234_89E34(u8 *str) {
    s32 len;

    for (len = 0; *str != 0; len++) {
        str++;
    }
    return len;
}

s16 func_8008925C_89E5C(s32 arg0) {
    s16 sp10[4];

    func_8008DACC_8E6CC(1, sp10, arg0);
    return sp10[0];
}

void func_80089284_89E84(s16 id, s32 mask, s32 flags) {
    TextWindow *window = &D_800F920C_F9E0C[id];

    window->unk_38 = flags | (window->unk_38 & ~mask);
    if (flags & 0x20) {
        window->unkAA = 300;
    }
}

s32 func_800892D8_89ED8(s16 arg0) {
    return (s32)D_800F920C_F9E0C[arg0].unk_38;
}

void func_80089308_89F08(s16 win_id, u32 arg1, s8 arg2) {
    TextWindow *textWindow = &D_800F920C_F9E0C[win_id];

    if (textWindow->unk_B8[arg2] != 0) {
        if (textWindow->usingStringIDBool[arg2] != 0) {
            func_80068D24_69924(textWindow->unk_B8[arg2]);
        }
    }
    // pointer check
    if (0x80000000 < arg1) {
        textWindow->usingStringIDBool[arg2] = 0;
        textWindow->unk_B8[arg2] = (char *)arg1;
    } else {
        textWindow->usingStringIDBool[arg2] = 1;
        textWindow->unk_B8[arg2] = func_80068CD4_698D4(arg1);
    }
    textWindow->unk_B2[arg2] = -1;
}

s16 func_80089404_8A004(s16 win_id, u32 spriteMainFsPair, s16 arg2, s16 arg3, s16 arg4) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 spriteId;
    void *spriteBytes;
    s16 i;

    for (i = 4; i < 0xC; i++) {
        if (window->unk_6E[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= 0xC) {
        return -1;
    }

    spriteBytes = DataRead(spriteMainFsPair);
    spriteId = SprAnimRead(spriteBytes);
    window->unk_6E[i] = spriteId;
    HuMemMemoryFreePerm(spriteBytes);
    SprAnimSet(window->unk_6C, i, spriteId, arg4);
    SprPosSet(window->unk_6C, i, arg2, arg3);
    func_800824F4_830F4(window->unk_6C, i, 0);
    return i;
}

void func_80089544_8A144(s16 arg0, s16 arg1) {
    SprAnimKill(func_800896A0_8A2A0(arg0, arg1));
    D_800F920C_F9E0C[arg0].unk_6E[arg1] = -1;
}

s16 func_800895C0_8A1C0(s16 win_id, u32 spriteMainFsPair, s16 x, s16 y, s16 arg4) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 ret = func_80089404_8A004(win_id, spriteMainFsPair, x, y, arg4);
    TextWindowUnkF4 *entry = &window->unkF4[window->unk_30];

    entry->unk02 = x;
    entry->unk04 = y;
    entry->unk06 = 0;
    entry->unk08 = 0;
    entry->unk00 = 1;
    window->unk_30++;
    return ret;
}

TextWindow *func_80089674_8A274(s16 arg0) {
    return &D_800F920C_F9E0C[arg0];
}

s16 func_800896A0_8A2A0(s16 arg0, s16 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    return window->unk_6E[arg1];
}

void func_800896DC_8A2DC(s16 winId, s16 arg1, s16 arg2) {
    TextWindow *window;

    window = &D_800F920C_F9E0C[winId];

    SprPosSet(window->unk_6C, 0, arg1, arg2);
    window->unk3C = arg1;
    window->unk3E = arg2;
}

void func_80089764_8A364(s16 arg0, f32 x, f32 y) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];
    s16 i;

    window->unkEC = x;
    window->unkF0 = y;
    for (i = 0; i < 22; i++) {
        SprScaleSet(window->unk_6C, i, x, y);
    }
}

void func_8008980C_8A40C(s16 id, f32 x, f32 y) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    s16 i;

    window->unkEC = x;
    window->unkF0 = y;
    for (i = 0; i < 4; i++) {
        SprScaleSet(window->unk_6C, i, x, y);
    }
    for (i = 12; i < 22; i++) {
        SprScaleSet(window->unk_6C, i, x, y);
    }
}

void func_800898F0_8A4F0(s16 id, s16 x, s16 y) {
    TextWindow *win = &D_800F920C_F9E0C[id];
    HuSprite *sprite;
    s16 i;

    win->unk48 = x;
    win->unk4A = y;
    sprite = func_80082550_83150(win->unk_6C, 0);
    sprite->unk_84->unk00->unk08 = x;
    sprite->unk_84->unk00->unk0A = y;
    sprite = func_80082550_83150(win->unk_6C, 1);
    for (i = 0; i < sprite->unk_84->unk12; i++) {
        sprite->unk_84->unk00[i].unk08 = x;
        sprite->unk_84->unk00[i].unk0A = y;
    }
}

void func_800899F4_8A5F4(s16 winId, f32 arg1) {
    TextWindow *window;

    window = &D_800F920C_F9E0C[winId];
    SprRotSet(window->unk_6C, 0, arg1);
}

void func_80089A48_8A648(s16 arg0, s32 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    window->unk25 = arg1;
    window->unk26 = arg1;
}

void func_80089A7C_8A67C(s16 arg0, s32 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];
    s16 i;

    window->unk60 = arg1;
    for (i = 0; i < 22; i++) {
        SprPrioSet(window->unk_6C, i, arg1);
    }
    if (window->unk6A != -1) {
        SprPrioSet(window->unk_6C, 2, arg1 - 1);
    }
}

void func_80089B2C_8A72C(s16 winId, s16 arg1) {
    TextWindow *window;

    window = &D_800F920C_F9E0C[winId];

    if (arg1 == 0) {
        SprAttrSet(window->unk_6C, 0, 0x8000);
    } else {
        SprAttrReset(window->unk_6C, 0, 0x8000);
    }
    func_80082488_83088(window->unk_6C, 0, arg1 & 0xFFFF);
}

void func_80089BBC_8A7BC(s16 win_id, s32 alpha) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 i;

    func_80082488_83088(window->unk_6C, 1, alpha);
    for (i = 12; i < 22; i++) {
        if (window->unk_6E[i] != -1) {
            func_80082488_83088(window->unk_6C, i, alpha);
        }
    }
}

void func_80089C78_8A878(s16 arg0, s32 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    window->unk22 = arg1;
    window->unk23 = arg1;
}

void func_80089CAC_8A8AC(s16 id, u8 idx, u8 r, u8 g, u8 b) {
    TextWindow *win = &D_800F920C_F9E0C[id];
    HuSprite *sprite = func_80082550_83150(win->unk_6C, 1);
    void *buf;

    win->unk_00[idx + 1] = ((r << 8) & 0xF800) | ((g << 3) & 0x7C0) | ((b >> 2) & 0x3E) | 1;
    buf = func_80027138_27D38(0x20);
    bcopy(win->unk_00, buf, 0x20);
    func_80027340_27F40(sprite->unk_84->unk0C);
    sprite->unk_84->unk0C = buf;
}

void func_80089DA0_8A9A0(s16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_80089CAC_8A8AC(arg0, 0, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF);
}

s32 func_80089DDC_8A9DC(s16 id) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    TextWindowUnkF4 *sel;
    u8 *p;
    s16 x;
    s32 width;
    s16 w;
    u8 c;

    while (window->unk5C >= (u8)window->unk26) {
        while (*window->unkCC < 0x21) {
            if (*window->unkCC == 0) {
                if (window->unkAC >= 0) {
                    if (window->unk_B2[window->unkAC] != -1) {
                        window->unk22 = window->unk_B2[5];
                    }
                    window->unkAC = -1;
                    window->unkCC = window->unkD8;
                    continue;
                }
                if (window->unkD4 != 0) {
                    func_80068D24_69924(window->unkD0);
                }
                window->unkD0 = NULL;
                window->unk20 = 0;
                return 0;
            }
            if (*window->unkCC < 9) {
                window->unk22 = *window->unkCC - 1;
            }
            if (*window->unkCC >= 0x11 && *window->unkCC <= 0x15) {
                window->unkAC = *window->unkCC - 0x11;
                if (window->unk_B8[window->unkAC] != NULL) {
                    window->unkCC++;
                    window->unkD8 = window->unkCC;
                    window->unkCC = window->unk_B8[window->unkAC];
                    if (window->unk_B2[window->unkAC] != -1) {
                        window->unk_B2[5] = window->unk22;
                        window->unk22 = window->unk_B2[window->unkAC];
                    }
                    continue;
                }
                window->unkAC = -1;
            }
            if (window->unk_38 & 4) {
                p = window->unkCC;
                if (*p == 0x10 || *p == 0x20 || *p == 0x1A) {
                    if (*window->unkCC == 0x1A) {
                        *window->unkCC = 0x60;
                    } else {
                        *window->unkCC = 0x40;
                    }
                    break;
                }
            }
            switch (*window->unkCC) {
            case 0x10:
            case 0x1A:
            case 0x20:
                if (D_800CD851_CE451 == 1 || *window->unkCC == 0x1A) {
                    window->unk_34 = 10;
                } else {
                    window->unk_34 = 4;
                }
                window->unkCC++;
                if (func_8008A6DC_8B2DC(window) == 0) {
                    window->unk20 = 6;
                    func_8008A960_8B560(id);
                    return 1;
                }
                continue;
            case 10:
                if (D_800F9512_FA112 == 0 && func_8008A7A0_8B3A0(window) == 0) {
                    window->unk20 = 6;
                    func_8008A960_8B560(id);
                    window->unkCC++;
                    return 1;
                }
                break;
            case 0x17:
                if (D_800F9512_FA112 == 0 && func_8008A7E8_8B3E8(window) == 0) {
                    window->unkCC++;
                    return 1;
                }
                break;
            case 11:
                if (window->unk_38 & 4) {
                    func_8008A8C0_8B4C0(window);
                } else if (window->unkAC < 0 && !(window->unk_38 & 0x1800)) {
                    func_8008A834_8B434(window);
                }
                break;
            case 12:
                sel = &window->unkF4[window->unk_30];
                sel->unk02 = window->unk54 - window->unk48;
                sel->unk04 = window->unk56 - window->unk4A;
                window->unk26 = 0;
                window->unk5C = 0;
                break;
            case 13:
                sel = &window->unkF4[window->unk_30];
                sel->unk06 = window->unk54 - sel->unk02;
                sel->unk08 = window->unk56 - sel->unk04 + window->unk28;
                sel->unk00 = 0;
                window->unk26 = window->unk25;
                window->unk_30++;
                if (window->unk_30 >= 0x18) {
                    osSyncPrintf("Select Max Over!\n");
                    window->unk_30--;
                }
                break;
            case 14:
                x = window->unk54 - window->unk4C;
                w = (x + window->unk_35) / window->unk_35 * window->unk_35;
                if (w < window->unk50) {
                    window->unk54 = w + window->unk4C;
                }
                break;
            case 0x16:
                window->unk_38 &= ~0x80;
                break;
            case 0x18:
                window->unkCC++;
                c = *window->unkCC & 0xF;
                width = window->unk_29 + func_8008AA90_8B690(id, c);
                if (func_8008A700_8B300(window, (s16)width) == 0) {
                    window->unk20 = 6;
                    func_8008A960_8B560(id);
                    return 1;
                }
                break;
            case 0x19:
                window->unk22 = window->unk23;
                break;
            }
            window->unkCC++;
        }
        if (*window->unkCC >= 0x21 && *window->unkCC < 0x30) {
            width = window->unk_29 + func_8008AA90_8B690(id, *window->unkCC + 0xFFE9);
            window->unkCC++;
            if (func_8008A700_8B300(window, (s16)width) == 0) {
                window->unk20 = 6;
                func_8008A960_8B560(id);
                return 1;
            }
            continue;
        }
        if (*window->unkCC == 0xFF) {
            window->unk20 = 2;
            func_8008A960_8B560(id);
            window->unkCC++;
            return 1;
        }
        window->unk5C -= (u8)window->unk26;
        if (window->unk56 + window->unk28 > window->unk4E + window->unk52) {
            window->unk20 = 6;
            func_8008A960_8B560(id);
            return 1;
        }
        if (*window->unkCC >= 0x30) {
            if ((window->unk_38 & 0x10000) && *window->unkCC >= 0x30 && *window->unkCC <= 0x39) {
                *window->unkCC += 0x70;
            }
            if (window->unk_38 & 0x80) {
                if ((u8)window->unk22 != 0) {
                    func_8008AD94_8B994(id, *window->unkCC, 0, window->unk54 + 2, window->unk56 + 1);
                }
                func_8008AD94_8B994(id, *window->unkCC, window->unk22, window->unk54, window->unk56);
                func_8008AD94_8B994(id, *window->unkCC, window->unk22, window->unk54 + 1, window->unk56);
            } else if (window->unk_38 & 0x20000) {
                func_8008AD94_8B994(id, *window->unkCC, 0, window->unk54, window->unk56 - 1);
                func_8008AD94_8B994(id, *window->unkCC, 0, window->unk54, window->unk56 + 1);
                func_8008AD94_8B994(id, *window->unkCC, 0, window->unk54 + 1, window->unk56);
                func_8008AD94_8B994(id, *window->unkCC, 0, window->unk54 - 1, window->unk56);
                func_8008AD94_8B994(id, *window->unkCC, window->unk22, window->unk54, window->unk56);
            } else {
                if ((u8)window->unk22 != 0) {
                    func_8008AD94_8B994(id, *window->unkCC, 0, window->unk54 + 1, window->unk56 + 1);
                }
                func_8008AD94_8B994(id, *window->unkCC, window->unk22, window->unk54, window->unk56);
            }
        }
        window->unkCC++;
        if (*window->unkCC >= 0x80 && *window->unkCC <= 0x81) {
            if ((u8)window->unk22 != 0) {
                func_8008AD94_8B994(id, *window->unkCC, 0, window->unk27 + window->unk54 - 2, window->unk56);
            }
            func_8008AD94_8B994(id, *window->unkCC, window->unk22, window->unk27 + window->unk54 - 3, window->unk56 - 1);
            window->unkCC++;
        }
        if (func_8008A6DC_8B2DC(window) == 0) {
            return 1;
        }
    }
    window->unk5C++;
    return 1;
}

s32 func_8008A6DC_8B2DC(TextWindow *arg0) {
    return func_8008A700_8B300(arg0, arg0->unk_34 + arg0->unk_29);
}

s32 func_8008A700_8B300(TextWindow *window, s32 arg1) {
    s32 w;

    D_800FDC80_FE880 = (s16)arg1;
    window->unk54 = arg1 + window->unk54;
    if (D_800CD851_CE451 == 1) {
        w = window->unk27;
    } else {
        w = D_800CD888_CE488[*window->unkCC];
    }
    if (w + window->unk54 > window->unk4C + window->unk50 && *window->unkCC >= 0x20) {
        return func_8008A7A0_8B3A0(window);
    }
    return 1;
}

s32 func_8008A7A0_8B3A0(TextWindow *window) {
    window->unk54 = window->unk4C;
    window->unk56 += window->unk28 + window->unk_2A;
    return window->unk56 + window->unk28 <= window->unk4E + window->unk52;
}

s32 func_8008A7E8_8B3E8(TextWindow *window) {
    window->unk54 = window->unk4C;
    window->unk56 += (window->unk28 >> 2) + window->unk_2A;
    return window->unk56 + window->unk28 <= window->unk4E + window->unk52;
}

void func_8008A834_8B434(TextWindow *window) {
    void *buf;

    func_8008B66C_8C26C(window);
    buf = func_8008B3BC_8BFBC(((u32)window - (u32)D_800F920C_F9E0C) / sizeof(TextWindow));
    if (window->unkE0[0] != NULL) {
        func_800B0EF0_B1AF0(buf, 0, window->unk44 * window->unk46 / 2);
    }
    func_8008A8C0_8B4C0(window);
}

void func_8008A8C0_8B4C0(TextWindow *window) {
    s16 i;

    window->unk54 = window->unk4C;
    window->unk56 = window->unk4E;
    window->unk_30 = 0;
    window->unk_6E[22] = 0;
    for (i = 12; i < 22; i++) {
        if (window->unk_6E[i] != -1) {
            SprAttrSet(window->unk_6C, i, 0x8000);
            window->unk_6E[i] = -1;
        }
    }
}

void func_8008A960_8B560(s16 id) {
    TextWindow *window = &D_800F920C_F9E0C[id];

    SprAnimSet(window->unk_6C, 3, D_800ED8E4_EE4E4, 0);
    SprAttrReset(window->unk_6C, 3, 0xFFFF);
    SprAttrSet(window->unk_6C, 3, 0x1000000);
    SprPrioSet(window->unk_6C, 3, window->unk60 - 1);
    SprPosSet(window->unk_6C, 3, window->unk58 - window->unk48, window->unk5A - window->unk4A);
    if (window->unk_38 & 8) {
        SprAttrSet(window->unk_6C, 3, 0x8000);
    }
}

void func_8008AA44_8B644(s16 win) {
    TextWindow *window = &D_800F920C_F9E0C[win];

    SprAttrSet(window->unk_6C, 3, 0x8000);
}

s32 func_8008AA90_8B690(s16 win_id, s16 icon) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 spriteId;
    void *spriteBytes;
    s16 i;
    u8 r, g, b;

    spriteId = D_800ED8B8_EE4B8[icon];
    if (spriteId == -1) {
        if (window->unk_38 & 0x2000) {
            spriteBytes = DataRead(D_800CD988_CE588[icon].file);
        } else {
            spriteBytes = DataRead(D_800CD988_CE588[icon].fileAlt);
        }
        D_800ED8B8_EE4B8[icon] = spriteId = SprAnimRead(spriteBytes);
        HuMemMemoryFreePerm(spriteBytes);
    }
    for (i = 0xC; i < 0x16; i++) {
        if (window->unk_6E[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= 0x16) {
        return 0;
    }
    window->unk_6E[i] = spriteId;
    SprAttrSet(window->unk_6C, i, 0x1000);
    SprAnimSet(window->unk_6C, i, spriteId, D_800CD988_CE588[icon].unk8);
    SprPosSet(window->unk_6C, i, window->unk54 - window->unk48, window->unk56 - window->unk4A);
    func_800824F4_830F4(window->unk_6C, i, 0);
    if ((u8)window->unk22 == 0) {
        func_80082450_83050(window->unk_6C, i, 0, 0, 0);
    } else if (window->unk_38 & 0x2000) {
        func_80082450_83050(window->unk_6C, i, 0x61, 0x61, 0xF8);
    } else {
        func_80082450_83050(window->unk_6C, i, 0x38, 0xF8, 0x25);
    }
    if (window->unk_38 & 8) {
        SprAttrSet(window->unk_6C, i, 0x8000);
    } else {
        SprAttrReset(window->unk_6C, i, 0x8000);
    }
    return D_800CD988_CE588[icon].unk9;
}

void func_8008AD44_8B944(s16 arg0) {
    func_8008A834_8B434(&D_800F920C_F9E0C[arg0]);
}

void func_8008AD84_8B984(void) {
    D_800F9512_FA112 = 1;
}

void func_8008AD94_8B994(s16 id, u8 c, u8 color, s16 x, s16 y) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    u8 *buf;
    u8 *src;
    u8 *dst;
    s16 pitch;
    s16 width;
    s16 i;
    s16 j;
    u8 height;
    s32 skip;
    s32 n;
    s16 rowLen;

    func_8008B62C_8C22C(id);
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    buf = func_8008B3BC_8BFBC(id);
    src = (u8 *)D_800FD8C4_FE4C4 + ((s32 *)D_800FD8C4_FE4C4)[2] + ((n = c) - 0x30) * 60;
    width = 10;
    if (D_800CD851_CE451 != 1) {
        width = D_800CD888_CE488[n];
    }
    window->unk_34 = width;
    height = 12;
    rowLen = 5;
    if ((window->unk_38 & 4) && c != 0x80 && c != 0x81 && color == 0) {
        func_8008B154_8BD54(id, x - 1, y - 2, width + (n = window->unk_29 + 3), 14);
    }
    dst = buf + (x + y * window->unk44) / 2;
    pitch = window->unk44 / 2;
    color++;
    if (x & 1) {
        for (i = 0; i < height; i++) {
            for (j = 0; j < width / 2; j++) {
                if ((*src & 0xF0) == 0xF0) {
                    *(dst + j) = (*(dst + j) & 0xF0) | color;
                }
                if ((*src & 0xF) == 0xF) {
                    *(dst + j + 1) = (*(dst + j + 1) & 0xF) | (color << 4);
                }
                src++;
            }
            src += rowLen - j;
            dst += pitch;
        }
    } else {
        width >>= 1;
        for (i = 0; i < height; i++) {
            for (j = 0; j < width; j++) {
                if ((*src & 0xF0) == 0xF0) {
                    *dst = (*dst & 0xF) | (color << 4);
                }
                if ((*src & 0xF) == 0xF) {
                    *dst = (*dst & 0xF0) | color;
                }
                src++;
                dst++;
            }
            src += rowLen - j;
            dst += pitch - j;
        }
    }
}

void func_8008B154_8BD54(s16 id, s16 x, s16 y, s16 w, s16 h) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    u8 *p;
    s16 i, j;

    func_8008B62C_8C22C(id);
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    if (window->unkE0[0] != NULL) {
        p = (u8 *)func_8008B3BC_8BFBC(id) + (x + y * window->unk44) / 2;
        if (x & 1) {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] &= 0xF0;
                    p[j + 1] &= 0xF;
                }
                p += window->unk44 / 2;
            }
        } else {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] = 0;
                }
                p += window->unk44 / 2;
            }
        }
    }
}

void *func_8008B3BC_8BFBC(s16 win_id) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 sprId = window->unk_6C;
    HuSprite *spr;
    s16 w;
    s16 h;
    s16 i;

    if (window->unkE0[0] != NULL) {
        return func_80082550_83150(sprId, 1)->unk_84->unk00[window->unk24].unk00;
    } else {
        w = window->unk44;
        h = window->unk46;
        spr = func_80082550_83150(sprId, 1);
        for (i = 0; i < 3; i++) {
            func_800271D8_27DD8(spr->unk_84->unk00[i].unk00);
            spr->unk_84->unk00[i].unk04 = w;
            spr->unk_84->unk00[i].unk06 = window->unk42;
            spr->unk_84->unk00[i].unk00 = window->unkE0[i] = func_80027138_27D38(w * h / 2);
            func_800B0EF0_B1AF0(window->unkE0[i], 0, w * h / 2);
        }
        func_800271D8_27DD8(spr->unk_84->unk0C);
        spr->unk_84->unk0C = func_80027138_27D38(0x20);
        bcopy(window, spr->unk_84->unk0C, 0x20);
        if (!(window->unk_38 & 8)) {
            SprAttrReset(sprId, 1, 0x8000);
        }
    }
    return spr->unk_84->unk00[window->unk24].unk00;
}

void func_8008B5AC_8C1AC(s16 id) {
    TextWindow *window = &D_800F920C_F9E0C[id];

    SprBankSet(window->unk_6C, 1, window->unk24);
    window->unk24++;
    if (window->unk24 >= 3) {
        window->unk24 = 0;
    }
    window->unk_38 &= ~0x100;
}

void func_8008B62C_8C22C(s16 arg0) {
    func_8008B66C_8C26C(&D_800F920C_F9E0C[arg0]);
}

void func_8008B66C_8C26C(TextWindow *window) {
    u8 prev;

    if (window->unk24 != 0) {
        prev = window->unk24 - 1;
    } else {
        prev = 2;
    }
    if (!(window->unk_38 & 0x100)) {
        window->unk_38 |= 0x100;
        if (window->unkE0[0] != NULL) {
            bcopy(window->unkE0[prev], window->unkE0[window->unk24], window->unk44 * window->unk46 / 2);
        }
    }
}

void func_8008B6F4_8C2F4(void) {
    TextWindow *window;
    s16 id;
    s16 btn;
    s16 idle;
    s16 total;

    while (TRUE) {
        HuPrcVSleep();
        idle = 0;
        total = 0;
        id = D_800F920C_F9E0C[0].unk64;
        while (D_800F920C_F9E0C[id].unk64 != -1) {
            window = &D_800F920C_F9E0C[id];
            total++;
            if ((window->unk_38 & 0x400) || ((D_800F851A_F911A == 0 || (window->unk_38 & 0x40)) && func_80078EA8_79AA8() + D_80102720_103320 != 0)) {
                if (window->unk_38 & 0x100) {
                    func_8008B5AC_8C1AC(id);
                }
                id = D_800F920C_F9E0C[id].unk64;
                continue;
            }
            window->unk_38 &= ~0x200;
            switch (window->unk20) {
                case 1:
                    func_80089DDC_8A9DC(id);
                    break;
                case 2:
                case 6:
                    if (!(window->unk_38 & 0x10) || window->unk20 == 6) {
                        btn = func_8008D250_8DE50(window);
                        if ((btn & 0xC000) || (btn & window->unkA6)) {
                            if (window->unkAA != -1) {
                                func_8007959C_7A19C(window->unkAA);
                                if (window->unk_38 & 0x20) {
                                    func_8007959C_7A19C(300);
                                } else {
                                    func_8007959C_7A19C(813);
                                }
                            }
                            if (window->unk20 == 6) {
                                func_8008AD44_8B944(id);
                            }
                            window->unk20 = 1;
                            window->unk_38 |= 0x200;
                            window->unkA8 = btn;
                            func_8008AA44_8B644(id);
                        }
                    }
                    break;
                case 5:
                    if (func_8008BCB8_8C8B8(id) == 0) {
                        window->unk20 = 0;
                    }
                    break;
                default:
                    idle++;
                    break;
            }
            if (window->unk_38 & 0x100) {
                func_8008B5AC_8C1AC(id);
            }
            func_8008C828_8D428(window, &window->unkF4[window->unk_31]);
            id = D_800F920C_F9E0C[id].unk64;
        }
        if (D_800F9512_FA112 != 0 && idle == total) {
            D_800F9512_FA112 = 0;
        }
    }
}

s16 func_8008BA30_8C630(s16 id) {
    s16 cur;
    s16 flags = 0;

    if (id != -1) {
        return D_800F920C_F9E0C[id].unk20;
    }
    cur = D_800F920C_F9E0C[0].unk64;
    while (D_800F920C_F9E0C[cur].unk64 != -1) {
        flags |= D_800F920C_F9E0C[cur].unk20;
        cur = D_800F920C_F9E0C[cur].unk64;
    }
    return flags;
}

void func_8008BB18_8C718(s16 arg0, s16 arg1) {
    D_800F920C_F9E0C[arg0].unk_35 = arg1;
}

s32 func_8008BB48_8C748(s16 id, s16 arg1, s32 arg2) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    void *data;

    if (window->unk_30 == 0) {
        return -1;
    }
    if (window->unk6A == -1) {
        data = DataRead(0x42);
        window->unk6A = SprAnimRead(data);
        HuMemMemoryFreePerm(data);
        SprAnimSet(window->unk_6C, 2, window->unk6A, 0);
        func_80082488_83088(window->unk_6C, 2, 0x100);
        SprAttrReset(window->unk_6C, 2, 0xFFFF);
        SprAttrSet(window->unk_6C, 2, 0x1009000);
        SprPrioSet(window->unk_6C, 2, window->unk60 - 1);
    }
    if (arg2 != 0) {
        window->unk_38 |= 1;
    }
    window->unk_31 = arg1;
    window->unk20 = 5;
    window->unk_6E[22] = 1;
    window->unk_6E[27] = 0;
    while (func_8008BA30_8C630(id) == 5) {
        HuPrcVSleep();
    }
    return window->unk_31;
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008BCB8_8C8B8);

void func_8008C828_8D428(TextWindow *window, TextWindowUnkF4 *arg1) {
    f32 dx;
    f32 dy;
    f32 len;
    f32 ox;
    f32 oy;
    f32 sx;
    f32 sy;
    f32 x;
    f32 y;

    sy = 1.0f;
    x = arg1->unk02 - 12;
    y = arg1->unk04 + 8;
    sx = sy;
    switch (window->unk_6E[22]) {
        case 0:
            if (window->unk6A == -1) {
                return;
            }
            SprAttrSet(window->unk_6C, 2, 0x8000);
            return;
        case 1:
            if (window->unk_38 & 0x8000) {
                window->unk_6E[27] = 0;
                window->unk_6E[22] = 2;
            } else {
                sy = window->unk_6E[27] / 8.0f;
                window->unk_6E[27]++;
                sx = sy;
                if (window->unk_6E[27] >= 8) {
                    window->unk_6E[27] = 0;
                    window->unk_6E[22] = 2;
                }
            }
            break;
        case 3:
            window->unk_6E[27]++;
            dx = window->unk_6E[25] - window->unk_6E[23];
            dy = window->unk_6E[26] - window->unk_6E[24];
            len = func_800B1830_B2430(dx * dx + dy * dy);
            ox = dx / len * 10.0f * window->unk_6E[27];
            oy = dy / len * 10.0f * window->unk_6E[27];
            dx = window->unk_6E[23] + ox - window->unk_6E[25];
            dy = window->unk_6E[24] + oy - window->unk_6E[26];
            if (dx * dx + dy * dy < 100.0f) {
                x = window->unk_6E[25];
                y = window->unk_6E[26];
                window->unk_6E[27] = 0;
                window->unk_6E[22] = 2;
            } else {
                x = window->unk_6E[23] + ox;
                y = window->unk_6E[24] + oy;
            }
            break;
        case 2:
            window->unk_6E[27] = window->unk_6E[27] + 10.0f;
            if (window->unk_6E[27] >= 181) {
                window->unk_6E[27] = 0;
            }
            x += func_800B83C0_B8FC0(window->unk_6E[27]) * 4.0f;
            break;
        case 4:
            if (window->unk_38 & 0x8000) {
                sy = 0.0f;
            } else if (window->unk_6E[27] >= 11) {
                sy = 1.3333334f;
            } else {
                sy = ++window->unk_6E[27] / 30.0f + 1.0f;
            }
            sx = sy;
            break;
        case 5:
            if (--window->unk_6E[27] == 0) {
                window->unk_6E[27] = 0;
                window->unk_6E[22] = 2;
            }
            break;
    }
    if (sx == 0.0f || sy == 0.0f) {
        SprAttrSet(window->unk_6C, 2, 0x8000);
        return;
    }
    dy = 0.8f;
    dx = sx * dy;
    SprScaleSet(window->unk_6C, 2, dx * window->unkEC, (dy = sy * dy) * window->unkF0);
    SprPosSet(window->unk_6C, 2, dx = x / dx * window->unkEC, dy = y / dy * window->unkF0);
    if (!(window->unk_38 & 8)) {
        SprAttrReset(window->unk_6C, 2, 0x8000);
    }
}

void func_8008CCA8_8D8A8(s16 win) {
    TextWindow *window = &D_800F920C_F9E0C[win];
    s16 i;

    if (window->unkD0 != NULL && window->unkD4 != 0) {
        func_80068D24_69924(window->unkD0);
    }
    for (i = 0; i < 5; i++) {
        if (window->unk_B8[i] != NULL && window->usingStringIDBool[i] != 0) {
            func_80068D24_69924(window->unk_B8[i]);
        }
    }
    SprKill(window->unk_6C);
    SprAnimKill(window->unk66);
    SprAnimKill(window->unk68);
    for (i = 4; i < 12; i++) {
        if (window->unk_6E[i] != -1) {
            SprAnimKill(func_800896A0_8A2A0(win, i));
        }
    }
    if (window->unk6A != -1) {
        SprAnimKill(window->unk6A);
    }
    window->unk5E = -1;
    D_800F920C_F9E0C[window->unk64].unk62 = window->unk62;
    D_800F920C_F9E0C[window->unk62].unk64 = window->unk64;
    D_800F9512_FA112 = 0;
}

void func_8008CE5C_8DA5C(void) {
    s16 i;

    if (D_800CD850_CE450 != 0) {
        for (i = D_800F920C_F9E0C[0].unk64; D_800F920C_F9E0C[i].unk64 != -1; i = D_800F920C_F9E0C[i].unk64) {
            func_8008CCA8_8D8A8(i);
        }
        DataCloseTemp(D_800FD8C4_FE4C4);
        DataCloseTemp(D_800FFDF4_1009F4);
        DataCloseTemp(D_800FA6F4_FB2F4);
        HuMemMemoryFreeTemp(D_800F920C_F9E0C);
        omDelPrcObj(D_800FC87C_FD47C);
        D_800CD850_CE450 = 0;
        for (i = 0; i < 22; i++) {
            if (D_800ED8B8_EE4B8[i] != -1) {
                SprAnimKill(D_800ED8B8_EE4B8[i]);
            }
        }
        SprAnimKill(D_800ED8E4_EE4E4);
    }
}

void func_8008CFD0_8DBD0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4) {
    func_8008D0BC_8DCBC(-(arg0 == -1), -(arg1 == -1), -(arg2 == -1), -(arg3 == -1), arg4);
    func_8008D0BC_8DCBC(arg0, arg1, arg2, arg3, 1);
}

void func_8008D07C_8DC7C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    func_8008D0BC_8DCBC(arg0, arg1, arg2, arg3, 1);
}

void func_8008D0BC_8DCBC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    D_800FA048_FAC48[D_800FD808_FE408].unk0[0] = arg0;
    D_800FA048_FAC48[D_800FD808_FE408].unk0[1] = arg1;
    D_800FA048_FAC48[D_800FD808_FE408].unk0[2] = arg2;
    D_800FA048_FAC48[D_800FD808_FE408].unk0[3] = arg3;
    D_800FA048_FAC48[D_800FD808_FE408].unk8 = arg4;
    D_800FD808_FE408 = (D_800FD808_FE408 + 1) & 0x1F;
}

void func_8008D12C_8DD2C(u16 *buf) {
    UnkStruct_800CDA88 *queue;
    UnkStruct_800CDA88 *entry;
    s32 no;
    s16 i;

    if (D_801026D4_1032D4 == D_800FD808_FE408) {
        buf[0] = buf[1] = buf[2] = buf[3] = 0;
    } else {
        i = 0;
        no = D_801026D4_1032D4;
        queue = D_800FA048_FAC48;
        entry = &queue[no];
        for (; i < 4; i++) {
            buf[i] = entry->unk0[i];
            if ((s16)buf[i] == -1) {
                buf[i] = D_800FC9E0_FD5E0[i];
            }
        }
        D_800FA048_FAC48[D_801026D4_1032D4].unk8--;
        if (D_800FA048_FAC48[D_801026D4_1032D4].unk8 == 0) {
            D_801026D4_1032D4 = (D_801026D4_1032D4 + 1) & 0x1F;
        }
    }
}

void func_8008D23C_8DE3C(void) {
    D_800FD808_FE408 = 0;
    D_801026D4_1032D4 = 0;
}

s16 func_8008D250_8DE50(TextWindow *window) {
    u16 buf[4];
    s16 btns = 0;

    if (window->unk_38 & 2) {
        func_8008D12C_8DD2C(buf);
    }
    if (window->unk21 & 1) {
        if (window->unk_38 & 2) {
            btns |= buf[0];
        } else {
            btns |= (D_800FC9E0_FD5E0[0] & 0x3FFF) | (D_800F6098_F6C98[0] & 0xC000);
        }
    }
    if (window->unk21 & 2) {
        if (window->unk_38 & 2) {
            btns |= buf[1];
        } else {
            btns |= (D_800FC9E0_FD5E0[1] & 0x3FFF) | (D_800F6098_F6C98[1] & 0xC000);
        }
    }
    if (window->unk21 & 4) {
        if (window->unk_38 & 2) {
            btns |= buf[2];
        } else {
            btns |= (D_800FC9E0_FD5E0[2] & 0x3FFF) | (D_800F6098_F6C98[2] & 0xC000);
        }
    }
    if (window->unk21 & 8) {
        if (window->unk_38 & 2) {
            btns |= buf[3];
        } else {
            btns |= (D_800FC9E0_FD5E0[3] & 0x3FFF) | (D_800F6098_F6C98[3] & 0xC000);
        }
    }
    return btns;
}

u8 func_8008D3C8_8DFC8(u8 *arg0) {
    s16 i, j;

    for (i = 0; i < 10; i += 2) {
        if (D_800CDA98_CE698[i] == arg0[0] && D_800CDA98_CE698[i + 1] == arg0[1]) {
            return i / 2;
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 32; j += 2) {
            if (D_800CDAB0_CE6B0[i][j] == arg0[0] && D_800CDAB0_CE6B0[i][j + 1] == arg0[1]) {
                return i * 16 + j / 2;
            }
        }
    }
    return 16;
}

void func_8008D4DC_8E0DC(u8 *dst, s32 arg1) {
    u8 *src = (u8 *)arg1;

    while (*src != 0) {
        *dst = func_8008D3C8_8DFC8(src);
        src += 2;
        dst++;
    }
    *dst = 0;
}

void func_8008D530_8E130(s16 win, u8 r, u8 g, u8 b) {
    TextWindow *window = &D_800F920C_F9E0C[win];

    window->unk2D = r;
    window->unk2E = g;
    window->unk2F = b;
    func_80082450_83050(window->unk_6C, 0, r, g, b);
}

void func_8008D59C_8E19C(s16 arg0, s16 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    window->unk21 = (window->unk21 & 0xF0) | arg1;
}

void func_8008D5D8_8E1D8(s16 id) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    s16 i;

    SprAttrSet(window->unk_6C, 0, 0x8000);
    SprAttrSet(window->unk_6C, 1, 0x8000);
    for (i = 4; i < 0x16; i++) {
        if (window->unk_6E[i] != -1) {
            SprAttrSet(window->unk_6C, i, 0x8000);
        }
    }
    if (window->unk6A != -1) {
        SprAttrSet(window->unk_6C, 2, 0x8000);
    }
    if (window->unk20 & 2) {
        SprAttrSet(window->unk_6C, 3, 0x8000);
    }
    func_80089284_89E84(id, 0x4008, 8);
}

void func_8008D6F0_8E2F0(s16 id) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    s16 i;

    SprAttrReset(window->unk_6C, 0, 0x8000);
    SprAttrReset(window->unk_6C, 1, 0x8000);
    for (i = 4; i < 0x16; i++) {
        if (window->unk_6E[i] != -1) {
            SprAttrReset(window->unk_6C, i, 0x8000);
        }
    }
    if (window->unk6A != -1) {
        SprAttrReset(window->unk_6C, 2, 0x8000);
    }
    if (window->unk20 & 2) {
        SprAttrReset(window->unk_6C, 3, 0x8000);
    }
    func_80089284_89E84(id, 0x4008, 0x4000);
}

void func_8008D808_8E408(s16 winId, s32 arg1) {
    TextWindow *window;

    window = &D_800F920C_F9E0C[winId];
    if (arg1 != 0) {
        window->unk_38 |= 0x10;
    } else {
        window->unk_38 &= ~0x10;
    }
}

// Sets an option disabled.
void func_8008D854_8E454(s32 winId, s16 choice) {
    TextWindow *window = &D_800F920C_F9E0C[winId];

    window->unkF4[choice].unk00 = 2;
}

void func_8008D88C_8E48C(s16 winId) {
}

s16 func_8008D894_8E494(s32 winId) {
    return D_800F920C_F9E0C[winId].unk_31;
}

void func_8008D8BC_8E4BC(u8 *src, u8 *dst) {
    while (*src != 0) {
        if (*src == '\n') {
            src++;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = *src;
}

void func_8008D904_8E504(s16 arg0, u32 arg1, s8 arg2) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    func_80089308_89F08(arg0, arg1, arg2);
    func_8008D8BC_8E4BC(window->unk_B8[arg2], window->unk_B8[arg2]);
}

void func_8008D974_8E574(u32 arg0, s16 arg1) {
    D_800ED8E6_EE4E6 = 1;
    D_800ED8EA_EE4EA = 0;
    D_800ED8E8_EE4E8 = 0;
    func_8008DCDC_8E8DC(arg0);
    D_8010106E_101C6E[arg1] = D_800ED8E9_EE4E9;
}

void func_8008D9D0_8E5D0(u8 *arg0, s16 arg1) {
    u8 *str;
    u8 allocated;

    D_800ED8E6_EE4E6 = 1;
    D_800ED8EA_EE4EA = 0;
    D_800ED8E8_EE4E8 = 0;
    if ((u32)arg0 > 0x80000000) {
        allocated = FALSE;
        str = arg0;
    } else {
        allocated = TRUE;
        str = func_80068CD4_698D4((s32)arg0);
    }
    func_8008D8BC_8E4BC(str, str);
    func_8008DCDC_8E8DC((u32)str);
    if (allocated) {
        func_80068D24_69924(str);
    }
    D_8010106E_101C6E[arg1] = D_800ED8E9_EE4E9;
}

void func_8008DA84_8E684(s16 arg0, s16 arg1, s8 arg2) {
    D_800F920C_F9E0C[arg0].unk_B2[arg1] = arg2;
}

void func_8008DAC0_8E6C0(s8 arg0) {
    D_801013FA_101FFA = arg0;
}

void func_8008DACC_8E6CC(s16 count, s16 *out, ...) {
    va_list ap;
    s16 i;

    D_800ED8E6_EE4E6 = 0;
    va_start(ap, out);
    D_800ED8EA_EE4EA = 0;
    D_800ED8E8_EE4E8 = 0;
    for (i = 0; i < count; i++) {
        func_8008DCDC_8E8DC(va_arg(ap, u32));
    }
    for (i = 0; i < 5; i++) {
        D_8010106E_101C6E[i] = 0;
    }
    D_801013FA_101FFA = 0xC;
    out[0] = D_800ED8E8_EE4E8 + 10;
    out[1] = D_800ED8EA_EE4EA + 6;
    va_end(ap);
}

void func_8008DBE0_8E7E0(s16 *arg0, s16 arg1, s16 arg2) {
    u32 i;

    if (arg2 < arg1) {
        arg0[1] = 0x64;
        arg0[0] = 0x64;
        return;
    }

    D_800ED8E6_EE4E6 = 0;
    D_800ED8EA_EE4EA = 0;
    D_800ED8E8_EE4E8 = 0;

    for (i = arg1; arg2 >= i; i++) {
        func_8008DCDC_8E8DC(i);
    }

    for (i = 0; i < ARRAY_COUNT(D_8010106E_101C6E); i++) {
        D_8010106E_101C6E[i] = 0;
    }

    D_801013FA_101FFA = 0xC;
    arg0[0] = D_800ED8E8_EE4E8 + 10;
    arg0[1] = D_800ED8EA_EE4EA + 6;
}

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3740_D4340);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3764_D4364);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3788_D4388);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D37AC_D43AC);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D37D0_D43D0);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D37F4_D43F4);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3818_D4418);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D383C_D443C);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3860_D4460);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3884_D4484);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D38A8_D44A8);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D38CC_D44CC);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D38F0_D44F0);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3914_D4514);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3938_D4538);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D395C_D455C);

void func_8008DCDC_8E8DC(u32 mess) {
    void *buf = NULL;
    u8 alloc;
    u8 *str;
    s16 height;
    s16 width;
    s16 cw;
    s16 lh;
    u8 tab;

    if (mess > 0x80000000) {
        alloc = FALSE;
    } else {
        alloc = TRUE;
        buf = func_80068CD4_698D4(mess);
        mess = (u32)buf;
    }
    str = (u8 *)mess;
    height = 14;
    width = 0;
    if (*str != 0) {
        tab = D_801013FA_101FFA;
        do {
            lh = 0;
            if (D_800CD851_CE451 == 1) {
                cw = ((u8)(*str + 0x80) < 2) ? 0 : 10;
            } else {
                cw = D_800CD888_CE488[*str];
            }
            if (*str != 0 && *str < 9) {
                cw = 0;
            }
            switch (*str) {
                case 16:
                case 26:
                case 32:
                    if (D_800CD851_CE451 == 1 || *str == 26) {
                        cw = 10;
                    } else {
                        cw = 4;
                    }
                    break;
                case 10:
                    if (D_800F9512_FA112 != 0) {
                        cw = 0;
                        break;
                    }
                    if ((s16)D_800ED8E8_EE4E8 < width) {
                        D_800ED8E8_EE4E8 = width;
                    }
                    cw = 0;
                    width = 0;
                    if (str[1] != 0) {
                        lh = 14;
                    }
                    break;
                case 23:
                    lh = 5;
                case 12:
                case 13:
                case 15:
                case 22:
                case 25:
                    cw = 0;
                    break;
                case 11:
                    if (D_800ED8E6_EE4E6 != 0) {
                        width += cw;
                        goto next;
                    }
                    if ((s16)D_800ED8E8_EE4E8 < width) {
                        D_800ED8E8_EE4E8 = width;
                    }
                    if ((s16)D_800ED8EA_EE4EA < height) {
                        D_800ED8EA_EE4EA = height;
                    }
                    height = 14;
                    lh = 0;
                    cw = 0;
                    width = 0;
                    break;
                case 14:
                    cw = (width + tab) / tab * tab - width;
                    break;
                case 24:
                    str++;
                    cw = D_800CD990_CE590[*str].unk01;
                    break;
                case 17:
                case 18:
                case 19:
                case 20:
                case 21:
                    cw = D_8010105D_101C5D[*str];
                    break;
            }
            width += cw;
        next:
            str++;
            height += lh;
        } while (*str != 0);
    }
    if ((s16)D_800ED8E8_EE4E8 < width) {
        D_800ED8E8_EE4E8 = width;
    }
    if ((s16)D_800ED8EA_EE4EA < height) {
        D_800ED8EA_EE4EA = height;
    }
    if (alloc) {
        func_80068D24_69924(buf);
    }
}

void func_8008DF9C_8EB9C(s32 arg0, s16 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    window->unkA6 = arg1;
}

s32 func_8008DFC4_8EBC4(s16 x, s16 y, s32 type) {
    WindowFrame *frame = &D_800CDAC0_CE6C0[type];
    TextWindow *window;
    HuSprite *sprite;
    s32 win;
    s32 member;
    s32 i;

    win = func_800888A8_894A8(x, y, frame->width, frame->height, 0, 12);
    func_80089A48_8A648(win, 0);
    func_80089CAC_8A8AC(win, 2, 0xFF, 0, 0);
    func_80089CAC_8A8AC(win, 4, 0, 0x90, 0);
    func_80089CAC_8A8AC(win, 5, 0, 0xB0, 0xC0);
    func_80089CAC_8A8AC(win, 6, 0xFF, 0xAD, 0);
    window = &D_800F920C_F9E0C[win];
    window->unk54 = window->unk4C = frame->textX;
    window->unk56 = window->unk4E = frame->textY;
    window->unk50 = frame->textWidth;
    window->unk52 = frame->textHeight;
    func_800898F0_8A4F0(win, frame->centerX, frame->centerY);
    window->unk58 = window->unk54 + frame->textWidth - window->unk27;
    window->unk5A = window->unk56 + frame->textHeight - window->unk28;
    if (type == 5) {
        window->unk_29 = 0;
    }
    member = func_80089404_8A004(win, frame->file, 0, 0, 0);
    window->unk274 = member;
    SprPrioSet(window->unk_6C, member, 15000);
    SprPosSet(window->unk_6C, member, 0, 0);
    SprScaleSet(window->unk_6C, member, 0.0f, 0.0f);
    sprite = func_80082550_83150(window->unk_6C, member);
    for (i = 0; i < sprite->unk_84->unk12; i++) {
        sprite->unk_84->unk00[i].unk08 = frame->centerX;
        sprite->unk_84->unk00[i].unk0A = frame->centerY;
    }
    sprite = func_80082550_83150(window->unk_6C, member);
    for (i = 0; i < sprite->unk_84->unk12; i++) {
        sprite->unk_84->unk00[i].unk08 = frame->centerX;
        sprite->unk_84->unk00[i].unk0A = frame->centerY;
    }
    window->unk_38 |= 0x2000;
    func_80089B2C_8A72C(win, 0);
    func_80089DA0_8A9A0(win, 0xC0, 0xC0, 0xC0);
    func_80089C78_8A878(win, frame->unk14);
    func_80089764_8A364(win, 0.0f, 0.0f);
    return win;
}

void func_8008E2DC_8EEDC(s32 arg0, s32 playSe) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];
    f32 scale;

    if (!(window->unk_38 & 0x4000)) {
        func_8008D808_8E408(arg0, 1);
        if (playSe) {
            if (window->unk_38 & 0x20) {
                func_8007959C_7A19C(298);
            } else {
                func_8007959C_7A19C(801);
            }
        }
        for (scale = 0.0f; scale <= 1.0f; scale += 0.1f) {
            SprScaleSet(window->unk_6C, window->unk274, scale, scale);
            func_80089764_8A364(arg0, scale, scale);
            HuPrcVSleep();
        }
        SprScaleSet(window->unk_6C, window->unk274, 1.0f, 1.0f);
        func_80089764_8A364(arg0, 1.0f, 1.0f);
        func_8008D808_8E408(arg0, 0);
        func_80089284_89E84(arg0, 0x4000, 0x4000);
    }
}

void func_8008E434_8F034(s32 arg0) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    func_8008D808_8E408(arg0, 1);
    SprScaleSet(window->unk_6C, window->unk274, 1.0f, 1.0f);
    func_80089764_8A364(arg0, 1.0f, 1.0f);
    func_8008D808_8E408(arg0, 0);
    func_80089284_89E84(arg0, 0x4000, 0x4000);
}

void func_8008E4D0_8F0D0(s32 arg0, s32 playSe) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];
    f32 scale = 1.0f;

    if (window->unk_38 & 0x4000) {
        func_8008D808_8E408(arg0, 1);
        if (playSe) {
            if (window->unk_38 & 0x20) {
                func_8007959C_7A19C(299);
            } else {
                func_8007959C_7A19C(802);
            }
        }
        while (scale > 0.0f) {
            SprScaleSet(window->unk_6C, window->unk274, scale, scale);
            func_80089764_8A364(arg0, scale, scale);
            scale -= 0.1f;
            HuPrcVSleep();
        }
        SprScaleSet(window->unk_6C, window->unk274, scale, scale);
        func_80089764_8A364(arg0, scale, scale);
        func_8008D808_8E408(arg0, 0);
        func_80089284_89E84(arg0, 0x4000, 0);
    }
}

void func_8008E644_8F244(s32 win, s32 alpha) {
    TextWindow *window = &D_800F920C_F9E0C[win];

    SprAttrSet(window->unk_6C, window->unk274, 0x1000);
    func_80082488_83088(window->unk_6C, window->unk274, (u8)alpha);
}

void func_8008E6AC_8F2AC(s16 arg0) {
    func_8008CCA8_8D8A8(arg0);
}

void func_8008E6CC_8F2CC(s16 arg0, s32 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    func_80089A7C_8A67C(arg0, (s16)arg1);
    SprPrioSet(window->unk_6C, window->unk274, arg1 + 1);
}

extern s32 D_800CDC40_CE840;

s32 func_8008E73C_8F33C(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5) {
    TextWindow *temp_s2;
    s32 temp_v0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s0 = arg3 + 2;

    if ((arg0 != -1) & (arg4 < 0x30)) {
        arg4 = 0x30;
    }

    temp_v0 = func_800888A8_894A8(arg1, arg2, temp_s0, arg4, 0, arg5);
    func_80089A48_8A648(temp_v0, 0);
    temp_s2 = &D_800F920C_F9E0C[temp_v0];
    func_800898F0_8A4F0(temp_v0, temp_s0 / 2, arg4 / 2);
    func_800896DC_8A2DC(temp_v0, (temp_s2->unk3C + temp_s0 / 2), (temp_s2->unk3E + arg4 / 2));
    temp_s2->unk276 = arg0;

    if (arg0 != -1) {
        temp_s2->unk274 = func_80089404_8A004(temp_v0, D_800CDB98_CE798[arg0], (0x18 - temp_s2->unk48), (0x18 - temp_s2->unk4A), 0);
    }

    temp_s2->unk54 = 6;
    temp_s2->unk4C = 6;
    func_80089B2C_8A72C(temp_v0, 0xD0);
    if (D_800CDC40_CE840 == 1) {
        func_8008D530_8E130(temp_v0, 0x60, 0x20, 0x80);
    } else if (D_800CDC40_CE840 == 2) {
        func_8008D530_8E130(temp_v0, 0x20, 0x50, 0x80);
    } else if (D_800CDC40_CE840 == 3) {
        func_8008D530_8E130(temp_v0, 0x80, 0x70, 0x40);
    }
    func_8008AD44_8B944(temp_v0);
    func_8008D5D8_8E1D8(temp_v0);
    func_8008D23C_8DE3C();
    return temp_v0;
}

void func_8008E978_8F578(s16 win) {
    TextWindow *window = &D_800F920C_F9E0C[win];
    f32 scale;
    f32 inv;
    s16 i;

    func_8008D808_8E408(win, 1);
    if (window->unk276 != -1) {
        SprScaleSet(window->unk_6C, window->unk274, 0.0f, 0.0f);
    }
    func_8008D6F0_8E2F0(win);
    for (i = 1; i < 5; i++) {
        func_8008980C_8A40C(win, 1.0f, func_800B83C0_B8FC0(i * 18.0f));
        HuPrcVSleep();
    }
    func_8008980C_8A40C(win, 1.0f, 1.0f);
    if (window->unk276 != -1) {
        for (i = 1; i < 5; i++) {
            scale = func_800B83C0_B8FC0(i * 18.0f) * 1.2f;
            inv = -(1.0f / scale);
            SprPosSet(window->unk_6C, window->unk274, inv * ((s16)window->unk48 - 24), inv * ((s16)window->unk4A - 24));
            SprScaleSet(window->unk_6C, window->unk274, scale, scale);
            HuPrcVSleep();
        }
        SprPosSet(window->unk_6C, window->unk274, 24 - window->unk48, 24 - window->unk4A);
        SprScaleSet(window->unk_6C, window->unk274, 1.0f, 1.0f);
    }
    func_8008D808_8E408(win, 0);
}

void func_8008EBE4_8F7E4(s16 win, s16 picture) {
    TextWindow *window = &D_800F920C_F9E0C[win];
    f32 scale;
    s16 i;

    func_8008D808_8E408(win, 1);
    if (window->unk274 != -1) {
        for (i = 1; i < 6; i++) {
            scale = func_800B83C0_B8FC0(i * 18.0f + 90.0f);
            if (scale != 0.0f) {
                SprPosSet(window->unk_6C, window->unk274, 24 - window->unk48, -(1.0f / scale) * ((s16)window->unk4A - 24));
            }
            SprScaleSet(window->unk_6C, window->unk274, 1.0f, scale);
            HuPrcVSleep();
        }
        func_80089544_8A144(win, window->unk274);
    }
    window->unk274 = func_80089404_8A004(win, D_800CDB98_CE798[picture], 24 - window->unk48, 24 - window->unk4A, 0);
    for (i = 1; i < 5; i++) {
        scale = func_800B83C0_B8FC0(i * 18.0f);
        SprPosSet(window->unk_6C, window->unk274, 24 - window->unk48, -(1.0f / scale) * ((s16)window->unk4A - 24));
        SprScaleSet(window->unk_6C, window->unk274, 1.0f, scale);
        HuPrcVSleep();
    }
    SprPosSet(window->unk_6C, window->unk274, 24 - window->unk48, 24 - window->unk4A);
    SprScaleSet(window->unk_6C, window->unk274, 1.0f, 1.0f);
    func_8008D808_8E408(win, 0);
}

void func_8008EED8_8FAD8(s16 arg0, s16 arg1) {
    s16 i;

    if (arg1 == 0) {
        func_8008AD44_8B944(arg0);

        for (i = 0; i < 5; i++) {
            func_80089764_8A364(arg0, 1.0f, 1.0f - func_800B83C0_B8FC0(i * 18.0f));
            HuPrcVSleep();
        }
    }
    func_8008D5D8_8E1D8(arg0);
}
