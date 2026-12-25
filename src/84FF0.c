/*
 * Four parts: drawing of the sprites of 80230.c, the MgModelObj objects of the minigames, the rumble
 * of the controllers, and the text windows (HuWin).
 *
 * Mario Party 3: src/sprput.c, src/vibrator.c and src/window.c.
 */
#include "common.h"
#include "rom.h"
#include "stdarg.h"
#include "game/vibrator.h"
#include "types.h"
#include "game/gamework_data.h"
#include "enums.h"
#include "game/window.h"
#include "game/object.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/hmfman.h"
#include "game/careffect.h"

#define WIN_ICON_MAX 22
#define WIN_COMKEY_MAX 32

#define WIN_PRIO_NONE -1 // listPri of a window that is not in use

// Segment of the picture that is drawn.
#define SPR_SEGMENT 2
#define SPR_SEGMENT_ADDR (SPR_SEGMENT << 24)

#define TMEM_SIZE 0x1000 // of the RDP; half of it if there is a palette

#define INR(x, hi) ((0.0f <= (x)) & ((x) < (hi)))
#define SET_CHOICE(window,no) do { (window)->choiceNo = (window)->choiceStart = (no); } while (0)

// Languages (gLanguageIndex). The game only uses English. 3 and 4 share a font, for other languages.
#define LANGUAGE_JAPANESE 1
#define LANGUAGE_ENGLISH 2

// The macro and its name are inferred: the code only matches if this store is a statement block of its own.
#define LANGUAGE_SET(lang)         \
    do {                           \
        gLanguageIndex = (lang); \
    } while (0)

// How the picture of a sprite gets into texture memory.
enum {
    SPR_LOAD_TILE_4B,
    SPR_LOAD_BLOCK_4B,
    SPR_LOAD_TILE,
    SPR_LOAD_BLOCK
};

// States of a window (HuWinStatGet). HuWinStatGet(-1) combines the states of all windows bit by bit.
enum {
    WIN_STAT_IDLE,
    WIN_STAT_PRINT,
    WIN_STAT_WAIT,      // a 0xFF in the text waits for a button
    WIN_STAT_CHOICE = 5,
    WIN_STAT_PAGE_FULL  // waits for a button, then clears the page
};

// HuWinChoice.stat
enum {
    WIN_CHOICE_TEXT,
    WIN_CHOICE_SPRITE,
    WIN_CHOICE_DISABLED // answers with a sound of its own
};

// Codes in a text. 1 to 8 choose a color, 0x11 to 0x15 insert another string, 0x21 to 0x2F are icons.
enum {
    WIN_CHAR_END = 0,
    WIN_CHAR_NEWLINE = 10,
    WIN_CHAR_PAGE = 11,         // clears the page
    WIN_CHAR_CHOICE_BEGIN = 12,
    WIN_CHAR_CHOICE_END = 13,
    WIN_CHAR_TAB = 14,
    WIN_CHAR_SPACE2 = 0x10,
    WIN_CHAR_INSERT = 0x11,
    WIN_CHAR_BOLD_OFF = 0x16,
    WIN_CHAR_NEWLINE_HALF = 0x17,
    WIN_CHAR_ICON = 0x18,       // the next byte is the number of the icon
    WIN_CHAR_COLOR_RESET = 0x19,
    WIN_CHAR_SPACE_WIDE = 0x1A,
    WIN_CHAR_SPACE = 0x20,
    WIN_CHAR_WAIT = 0xFF
};

// States of the choice cursor (TextWindow.cursorStat).
enum {
    WIN_CURSOR_HIDDEN,
    WIN_CURSOR_APPEAR,
    WIN_CURSOR_IDLE,
    WIN_CURSOR_MOVE,    // to another choice
    WIN_CURSOR_CHOSEN,
    WIN_CURSOR_WAIT
};

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 width;
    /* 0x02 */ char unk02[10];
} MessIcon; // size: 0xC

typedef struct HuWinIcon {
    /* 0x00 */ u32 file;
    /* 0x04 */ u32 fileAlt;
    /* 0x08 */ u8 anim;
    /* 0x09 */ u8 width;
    /* 0x0A */ char unkA[2];
} HuWinIcon;

typedef struct HuWinScriptInput {
    /* 0x00 */ s16 pad[4];
    /* 0x08 */ s16 frames;
} HuWinScriptInput;

typedef struct MgModelObjPart {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 ofsY;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s16 state;
    /* 0x1A */ s16 timer;
} MgModelObjPart;

typedef struct MgModelObjWork {
    /* 0x000 */ s32 unk00;
    /* 0x004 */ void (*init)(omObjData *);
    /* 0x008 */ void (*update)(omObjData *);
    /* 0x00C */ void (*draw)(omObjData *);
    /* 0x010 */ Vec target;
    /* 0x01C */ f32 floorY;
    /* 0x020 */ s32 state;
    /* 0x024 */ MgModelObjPart partsA[10];
    /* 0x13C */ MgModelObjPart partsB[10];
    /* 0x254 */ s16 sprNos[23];
    /* 0x282 */ u16 modelAttr;
    /* 0x284 */ u16 shadowAttr;
    /* 0x286 */ u16 sprAttr;
    /* 0x288 */ u16 shadowType;
    /* 0x28A */ u16 flyTime;
    /* 0x28C */ u16 startHeight;
    /* 0x28E */ u16 startScale;
} MgModelObjWork;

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
    /* 0x14 */ u8 textColor;
} WindowFrame; // Size 0x18

extern MessIcon HuWinSprIconTbl[]; // for the width of the icons in a message
extern u8 HuWinMesMeasureF;
extern s16 HuWinMesMaxWidth;
extern u8 HuWinMesMaxWidthLo;
extern s16 HuWinMesMaxHeight;
extern s8 HuWinInsertMesSizeTbl[WIN_INSERT_MAX];

extern s32 HuSprTexFmt;
extern s32 HuSprTexSiz;
extern s32 HuSprTexLoadType; // SPR_LOAD_*
extern s32 HuSprTlutTmem;
extern s16 MgModelObjModels[4];
extern s16 vibratorActiveF;
extern functionListEntry sVibratorRetraceClient;
extern functionListEntry sVibratorPreNmiClient;
extern s16 HuWinNextArrowSprRes;
extern HuWinIcon HuWinIconTbl[];
extern s16 HuWinIconSprTbl[WIN_ICON_MAX];
extern HuWinScriptInput HuWinComKeyQueue[];
extern u8 HuWinComKeyWriteIdx;
extern u8 HuWinComKeyReadIdx;
extern u8 HuWinCharMarkTbl[];
extern u8 *HuWinCharTbls[];
extern u8 HuWinTabWidth;

extern OSPfs HuVibPfs[4];
extern VibratorState HuVibratorTbl[4];

extern f32 HuSprCornerTbl[8];
extern s32 HuSprLineNum;
extern s32 HuSprStripNum;
extern s32 HuSprStripRemain;
extern s32 HuSprWidthShiftTbl[4];
extern s16 HuSprTmemLineTbl[];
extern s16 HuSprTmemLineExactTbl[];
extern s32 HuSprOtherModeShiftTbl[4]; // filter, color dither, cycle type and alpha compare
extern s32 HuSprAlphaCmpTbl[];
extern s32 HuSprTexDsDx;
extern s32 HuSprTriModeF;
extern s32 HuSprStripLoopNum;
extern u8 HuWinBGColDefault[];
extern void *HuWinBGSprData;
extern void *HuWinTextSprData;
extern u8 HuWinDefaultData[];
extern s16 HuWinPri;
extern u8 HuWinInitF;
extern void *HuWinFontData;
extern Process *HuWinUpdateProc;
extern u8 gLanguageIndex;
extern u8 HuWinCharWidthTbl[];
extern u8 HuWinCharWidthTbl2[];
extern s32 HuWinCursorAdvanceLast;
extern s32 HuWinPortraitTbl[];

extern u8 HuWinCornerMaskTbl[4 * 2];
extern WindowFrame HuWinFrameTbl[];

extern s32 HuWinPortraitMode;

void HuWinMesSizeCalc(u32 mess);

void SprTexLoad(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms, u16 cmt, u16 masks, u16 maskt);
void HuSprTexLoad2(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms, u16 cmt, u16 masks, u16 maskt);
void _StopVibrator(s16 *contId);
void RetraceCallbackVibrator(void);
void StartVibrator(s16);
void _StartVibrator(s16 *contId);
void StopVibrator(s16);
s16 HuWinMesWidthGet(s32 mess);
s32 HuWinCursorAdvance(TextWindow *window);
s32 HuWinCursorMove(TextWindow *, s32);
s32 HuWinNewLine(TextWindow *window);
s32 HuWinNewLineHalf(TextWindow *window);
void HuWinPageClear(TextWindow *window);
void HuWinCursorReset(TextWindow *window);
void *HuWinBufferGet(s16);
void HuWinBufferCopy(TextWindow *window);
void HuWinArrowDispOn(s16);
void HuWinArrowDispOff(s16 win);
s32 HuWinIconAdd(s16, s16);
void HuWinCharErase(s16 id, s16 x, s16 y, s16 w, s16 h);
void HuWinBufferSync(s16 winId);
void HuWinComKeyAdd(s16, s16, s16, s16, s16);
void HuWinComKeyRead(u16 *buf);
s16 HuWinPadButtonGet(TextWindow *window);
u8 HuWinCharIndexGet(u8 *ch);
void HuWinStrStripBreaks(u8 *src, u8 *dst);

void _RepeatVibrator(VibratorSetting *setting);

s32 DispCheck(f32 *quad);
void HuWinCursorProc(TextWindow *window, HuWinChoice *choice);
void MgModelObjMain(omObjData *obj);

void MgModelObjInit(omObjData *obj);
void MgModelObjUpdate(omObjData *obj);
void MgModelObjShadowUpdate(omObjData *obj);
Gfx *PutSprite(Gfx *gfx, HuSprite *sprite, Vtx *vtx, Mtx *mtx, s32 unused);
void HuWinFrameRound(u8 *buf, s32 w, s32 h);
void HuWinCharDraw(s16, u8, u8, s16, s16);
s32 HuWinChoiceProc(s16);

// Work out the sprite's four screen corners (scale and rotation applied) and test if any of it is visible. Mario Party 3: HuSprOnScreenCheck
s32 SprDispCheck(HuSprite *sprite) {
    HuSprBitmap *cel;
    f32 sinVal;
    f32 cosVal;
    f32 x0, y0, x1, y1;

    cel = &sprite->res->images[sprite->imageNo];
    sinVal = sindf(sprite->rot);
    cosVal = cosdf(sprite->rot);
    if (!(sprite->drawAttr & HUSPR_ATTR_RECT)) {
        x0 = -cel->centerX * sprite->scaleX;
        y0 = -cel->centerY * sprite->scaleY;
        x1 = (cel->width - cel->centerX) * sprite->scaleX;
        y1 = (cel->height - cel->centerY) * sprite->scaleY;
    } else {
        x0 = sprite->rectX0;
        y0 = sprite->rectY0;
        x1 = sprite->rectX1;
        y1 = sprite->rectY1;
    }
    HuSprCornerTbl[0] = cosVal * x0 + sinVal * y0 + sprite->x;
    HuSprCornerTbl[1] = -sinVal * x0 + cosVal * y0 + sprite->y;
    HuSprCornerTbl[2] = cosVal * x1 + sinVal * y0 + sprite->x;
    HuSprCornerTbl[3] = -sinVal * x1 + cosVal * y0 + sprite->y;
    HuSprCornerTbl[4] = cosVal * x1 + sinVal * y1 + sprite->x;
    HuSprCornerTbl[5] = -sinVal * x1 + cosVal * y1 + sprite->y;
    HuSprCornerTbl[6] = cosVal * x0 + sinVal * y1 + sprite->x;
    HuSprCornerTbl[7] = -sinVal * x0 + cosVal * y1 + sprite->y;
    return DispCheck(HuSprCornerTbl);
}

// True if the four corner quad overlaps the 320x240 screen: a corner on screen, an edge crossing a screen edge, or the quad covering the whole screen. Mario Party 3: HuSprQuadOnScreen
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

// Add one sprite to the display list: pick the texture format from the sprite's data, then draw its cell. Mario Party 3: HuSprDisp
void SprDisp(Gfx **gdl, HuSprite *sprite, s32 unused) {
    HuSprBitmap *cel;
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
    sx = sprite->scaleX;
    sy = sprite->scaleY;
    if (sprite->res == NULL) {
        return;
    }
    cel = &sprite->res->images[sprite->imageNo];
    if ((sx <= 0.0f) | (sy <= 0.0f)) {
        return;
    }
    if (SprDispCheck(sprite) == 0) {
        return;
    }
    switch (sprite->res->pixelBits) {
        case 4:
            HuSprTexSiz = G_IM_SIZ_4b;
            if (sprite->res->palColorNum == 1) {
                HuSprTexFmt = G_IM_FMT_IA;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                HuSprTexFmt = G_IM_FMT_CI;
                if (sprite->palAnm != NULL) {
                    gDPLoadTLUT_pal16(gfx++, 0, sprite->palCur);
                } else {
                    gDPLoadTLUT_pal16(gfx++, 0, sprite->res->palette);
                }
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
                HuSprTlutTmem = 0x80;
            }
            HuSprTexLoadType = SPR_LOAD_TILE_4B;
            break;
        case 8:
            HuSprTexSiz = G_IM_SIZ_8b;
            if (sprite->res->palColorNum == 1) {
                HuSprTexFmt = G_IM_FMT_IA;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                HuSprTexFmt = G_IM_FMT_CI;
                if (sprite->palAnm != NULL) {
                    gDPLoadTLUT_pal256(gfx++, sprite->palCur);
                } else {
                    gDPLoadTLUT_pal256(gfx++, sprite->res->palette);
                }
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
                HuSprTlutTmem = 0x80;
            }
            HuSprTexLoadType = SPR_LOAD_TILE;
            break;
        case 16:
            HuSprTexSiz = G_IM_SIZ_16b;
            if (sprite->res->palColorNum == 1) {
                HuSprTexFmt = G_IM_FMT_IA;
            } else {
                HuSprTexFmt = G_IM_FMT_RGBA;
            }
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            HuSprTlutTmem = 0x100;
            HuSprTexLoadType = SPR_LOAD_TILE;
            break;
        case 32:
            HuSprTexSiz = G_IM_SIZ_32b;
            HuSprTexFmt = G_IM_FMT_RGBA;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            HuSprTlutTmem = 0x100;
            HuSprTexLoadType = SPR_LOAD_TILE;
            break;
        case HUSPR_PIX_I | 4:
            HuSprTexSiz = G_IM_SIZ_4b;
            HuSprTexFmt = G_IM_FMT_I;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            HuSprTlutTmem = 0x100;
            HuSprTexLoadType = SPR_LOAD_TILE_4B;
            break;
        case HUSPR_PIX_I | 8:
            HuSprTexSiz = G_IM_SIZ_8b;
            HuSprTexFmt = G_IM_FMT_I;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            HuSprTlutTmem = 0x100;
            HuSprTexLoadType = SPR_LOAD_TILE;
            break;
    }
    // The width in texture memory, rounded up to whole 8-byte words.
    w = (((cel->width << HuSprTexSiz) >> 4) << 4) >> HuSprTexSiz;
    if (w < cel->width) {
        w += 16 >> HuSprTexSiz;
    }
    // How many lines fit into texture memory. A palette takes half of it.
    switch (HuSprTexFmt) {
        case G_IM_FMT_CI:
            if ((TMEM_SIZE >> HuSprTexSiz) >= cel->height * w) {
                HuSprLineNum = cel->height;
            } else {
                HuSprLineNum = (TMEM_SIZE >> HuSprTexSiz) / w;
            }
            break;
        case G_IM_FMT_I:
            if (cel->height * w <= TMEM_SIZE) {
                HuSprLineNum = cel->height;
            } else {
                HuSprLineNum = TMEM_SIZE / w;
            }
            break;
        default:
            if ((TMEM_SIZE * 2 >> HuSprTexSiz) >= cel->height * w) {
                HuSprLineNum = cel->height;
            } else {
                HuSprLineNum = (TMEM_SIZE * 2 >> HuSprTexSiz) / w;
            }
            break;
    }
    HuSprStripNum = cel->height / HuSprLineNum;
    HuSprStripRemain = cel->height - HuSprStripNum * HuSprLineNum;
    // Load as one block if the length of a line allows it, which is faster.
    if (cel->width % (16 >> HuSprTexSiz) == 0 && ((cel->width * HuSprLineNum) << HuSprTexSiz) <= TMEM_SIZE) {
        idx = cel->width >> HuSprWidthShiftTbl[HuSprTexSiz];
        if (HuSprTmemLineTbl[idx] >= HuSprLineNum || HuSprLineNum == HuSprTmemLineExactTbl[idx]) {
            HuSprTexLoadType++; // TILE to BLOCK
        }
    }
    gDPPipeSync(gfx++);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_H, HuSprOtherModeShiftTbl[0], 2,
                    (((u32)sprite->drawAttr >> 2) & 3) << HuSprOtherModeShiftTbl[0]);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_H, HuSprOtherModeShiftTbl[1], 2,
                    ((((u32)sprite->drawAttr >> 4) ^ 3) & 3) << HuSprOtherModeShiftTbl[1]);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_H, HuSprOtherModeShiftTbl[2], 2,
                    (((u32)sprite->drawAttr >> 6) & 3) << HuSprOtherModeShiftTbl[2]);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, HuSprOtherModeShiftTbl[3], 2, HuSprAlphaCmpTbl[((u32)sprite->drawAttr >> 22) & 3]);
    // Copy mode: no alpha and no scaling, four pixels at a time.
    if (((u32)sprite->drawAttr >> 6) & 2) {
        gDPSetRenderMode(gfx++, 0, 0);
        gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        HuSprTexDsDx = 4;
    } else {
        isI = (u16)sprite->res->pixelBits >> 15;
        rm = (sprite->drawAttr & HUSPR_ATTR_ZBUF) ? Z_CMP | Z_UPD : 0;
        switch (((u32)sprite->drawAttr >> 10) & 3) {
            case 0:
                if (sprite->drawAttr & HUSPR_ATTR_XLU) {
                    if ((sprite->alpha == 0x100) & (isI == 0)) {
                        rm |= G_RM_TEX_EDGE;
                    } else {
                        rm |= G_RM_XLU_SURF;
                    }
                } else {
                    rm |= G_RM_OPA_SURF;
                }
                break;
            case 1:
                if (sprite->drawAttr & HUSPR_ATTR_XLU) {
                    if ((sprite->alpha == 0x100) & (isI == 0)) {
                        rm |= G_RM_AA_TEX_EDGE;
                    } else {
                        rm |= G_RM_AA_XLU_SURF;
                    }
                } else {
                    rm |= G_RM_RA_OPA_SURF;
                }
                break;
            case 2:
                if (sprite->drawAttr & HUSPR_ATTR_XLU) {
                    if ((sprite->alpha == 0x100) & (isI == 0)) {
                        rm |= G_RM_AA_TEX_EDGE;
                    } else {
                        rm |= G_RM_AA_XLU_SURF;
                    }
                } else {
                    rm |= G_RM_AA_OPA_SURF;
                }
                break;
        }
        gDPSetRenderMode(gfx++, rm, 0);
        if (isI) {
            if (sprite->alpha == 0x100) {
                gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
            } else {
                gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
            }
        } else if (sprite->alpha == 0x100) {
            if (sprite->drawAttr & HUSPR_ATTR_ADDCOL) {
                gDPSetCombineLERP(gfx++, 1, PRIMITIVE, TEXEL0, PRIMITIVE, 0, 0, 0, TEXEL0, 1, PRIMITIVE, TEXEL0, PRIMITIVE, 0, 0, 0, TEXEL0);
            } else {
                gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
            }
        } else if (sprite->drawAttr & HUSPR_ATTR_ADDCOL) {
            gDPSetCombineLERP(gfx++, 1, PRIMITIVE, TEXEL0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 1, PRIMITIVE, TEXEL0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        }
        gDPSetPrimColor(gfx++, 0, 0, sprite->color[0], sprite->color[1], sprite->color[2], sprite->alpha);
        HuSprTexDsDx = 1;
    }
    // Drawn as triangles with a matrix, which can turn; otherwise as texture rectangles.
    HuSprTriModeF = ((u32)sprite->drawAttr >> 30) & 1;
    gSPSegment(gfx++, SPR_SEGMENT, osVirtualToPhysical(cel->pixels));
    if (HuSprTriModeF != 0) {
        if (sprite->drawAttr & HUSPR_ATTR_RECT) {
            ox = (sprite->rectX0 - sprite->rectX1) * cel->centerX / cel->width;
            oy = (sprite->rectY1 - sprite->rectY0) * cel->centerY / cel->height;
            sprite->x = sprite->rectX0 + (sprite->rectX1 - sprite->rectX0) * cel->centerX / cel->width;
            sprite->y = sprite->rectY0 + (sprite->rectY1 - sprite->rectY0) * cel->centerY / cel->height;
        } else {
            ox = -cel->centerX;
            oy = cel->centerY;
        }
        mf[0][2] = mf[0][3] = mf[1][2] = mf[1][3] = mf[2][0] = mf[2][1] = mf[2][3] = mf[3][2] = 0.0f;
        mf[2][2] = mf[3][3] = 1.0f;
        HuMtx2DSet(mf, sprite->x - 160.0f, 120.0f - sprite->y, sprite->rot);
        Hu3DMtxScaleApply(mf, sx, sy, 1.0f);
        Hu3DMtxTransApply(mf, ox, oy, 0.0f);
        HuMtxF2L(mf, &sprite->mtx[Hu3DBufNo]);
        gSPMatrix(gfx++, osVirtualToPhysical(&sprite->mtx[Hu3DBufNo]), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    }
    // Keeps its display list and only builds it again when it was changed.
    if (sprite->drawAttr & HUSPR_ATTR_CACHE) {
        if (sprite->drawAttr & HUSPR_ATTR_REMAKE) {
            if (HuSprTriModeF != 0) {
                dl = PutSprite(HuSprDispListBuf, sprite, sprite->vtxBuf[sprite->dlNo],
                                        &sprite->mtx[Hu3DBufNo], unused);
            } else {
                dl = PutSprite(HuSprDispListBuf, sprite, NULL, NULL, unused);
            }
            gSPEndDisplayList(dl++);
            size = (u32)dl - (u32)HuSprDispListBuf;
            sprite->dlBuf[sprite->dlNo] = HuMemAlloc(size);
            bcopy(HuSprDispListBuf, sprite->dlBuf[sprite->dlNo], size);
            sprite->dlCur = sprite->dlBuf[sprite->dlNo];
            if (++sprite->dlNo >= 3) {
                sprite->dlNo = 0;
            }
            sprite->drawAttr &= ~HUSPR_ATTR_REMAKE;
        }
        gSPDisplayList(gfx++, sprite->dlCur);
    } else if (HuSprTriModeF != 0) {
        vtx = HuSprVtxBufPtr;
        gfx = PutSprite(gfx, sprite, vtx, &sprite->mtx[Hu3DBufNo], unused);
        if (!(sprite->drawAttr & HUSPR_ATTR_BLEND)) {
            HuSprVtxBufPtr = vtx + (HuSprStripNum + 2) * 2;
        } else {
            HuSprVtxBufPtr = vtx + (HuSprStripNum + 2) * 4;
        }
        *gdl = gfx;
        return;
    } else {
        gfx = PutSprite(gfx, sprite, NULL, NULL, unused);
    }
    *gdl = gfx;
}

// Draw a sprite's cell in strips, building vertices or rectangles for each texture load. Mario Party 3: HuSprDispTiled
Gfx *PutSprite(Gfx *gfx, HuSprite *sprite, Vtx *vtx, Mtx *mtx, s32 unused) {
    HuSprBitmap *cel;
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
    cel = &sprite->res->images[sprite->imageNo];
    sx = sprite->scaleX;
    sy = sprite->scaleY;
    y = 0.0f;
    vtxBase = NULL;
    yStep = 0.0f;
    // Two cycle mode with half as many lines in each strip.
    if (sprite->drawAttr & HUSPR_ATTR_BLEND) {
        gDPSetCycleType(gfx++, G_CYC_2CYCLE);
        gDPPipeSync(gfx++);
        gDPSetCombineLERP(gfx++, TEXEL1, TEXEL0, PRIMITIVE_ALPHA, TEXEL0, TEXEL1, TEXEL0, PRIMITIVE, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_AA_XLU_SURF2);
        gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, sprite->alpha);
        HuSprStripNum *= 2;
        HuSprLineNum >>= 1;
    }
    // Repeat the picture to fill the rectangle.
    if ((sprite->drawAttr & HUSPR_ATTR_TILE) == HUSPR_ATTR_TILE) {
        sprite->texScaleX.f = (f32)(sprite->rectX1 - sprite->rectX0) / (cel->width * sx);
        sprite->texScaleY.f = (f32)(sprite->rectY1 - sprite->rectY0) / (cel->height * sy);
    }
    if (sprite->drawAttr & HUSPR_ATTR_ZBUF) {
        gDPSetDepthSource(gfx++, G_ZS_PRIM);
        gDPSetPrimDepth(gfx++, sprite->depth, 0);
    }
    if (HuSprStripRemain != 0) {
        HuSprStripLoopNum = HuSprStripNum + 1;
    } else {
        HuSprStripLoopNum = HuSprStripNum;
    }
    if (HuSprTriModeF != 0) {
        vtxBase = vtx;
        // Mirrored left to right.
        dirS = 0;
        if (sprite->drawAttr & HUSPR_ATTR_FLIP_X) {
            x0 = cel->width * 63.999;
            x1 = 0.0f;
        } else {
            x0 = 0.0f;
            x1 = cel->width * 63.999;
            dirS = 1;
        }
        if (sprite->drawAttr & HUSPR_ATTR_FLIP_Y) {
            if (sprite->drawAttr & HUSPR_ATTR_RECT) {
                y0 = (f32)(sprite->rectY0 - sprite->rectY1) / sprite->texScaleY.f;
            } else {
                y0 = -cel->height;
            }
            dirT = -1;
        } else {
            y0 = 0.0f;
            dirT = 1;
        }
        t = 0.0f;
        rest = cel->height;
        for (i = 0; i < HuSprStripNum + 2; i++) {
            if (rest < HuSprLineNum) {
                h = rest;
            } else {
                h = HuSprLineNum;
            }
            rest -= HuSprLineNum;
            if (sprite->drawAttr & HUSPR_ATTR_RECT) {
                vtx[0].v.ob[0] = 0;
                vtx[1].v.ob[0] = (f32)(sprite->rectX1 - sprite->rectX0) / sprite->texScaleX.f;
            } else {
                vtx[0].v.ob[0] = -cel->width * (sprite->texScaleX.f - 1.0f) * (dirS ^ 1);
                vtx[1].v.ob[0] = cel->width;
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
            if ((sprite->drawAttr & HUSPR_ATTR_WRAP_S) && sprite->maskS != 0) {
                vtx[1].v.ob[0] = vtx[1].v.ob[0] * sprite->texScaleX.f;
                vtx[0].v.tc[0] = vtx[0].v.tc[0] * sprite->texScaleX.f;
                vtx[1].v.tc[0] = vtx[1].v.tc[0] * sprite->texScaleX.f;
            }
            if ((sprite->drawAttr & HUSPR_ATTR_WRAP_T) && sprite->maskT != 0) {
                vtx[0].v.ob[1] = vtx[0].v.ob[1] * sprite->texScaleY.f;
                vtx[1].v.ob[1] = vtx[1].v.ob[1] * sprite->texScaleY.f;
                vtx[0].v.tc[1] = vtx[0].v.tc[1] * sprite->texScaleY.f;
                vtx[1].v.tc[1] = vtx[1].v.tc[1] * sprite->texScaleY.f;
            }
            if (sprite->drawAttr & HUSPR_ATTR_RECT) {
                if (dirT < 0) {
                    y0 += (f32)((sprite->rectY1 - sprite->rectY0) * h / HuSprLineNum) / sprite->texScaleY.f;
                } else {
                    y0 += (f32)((sprite->rectY0 - sprite->rectY1) * h / HuSprLineNum) / sprite->texScaleY.f;
                }
            } else {
                y0 += -dirT * h;
            }
            vtx += 2;
            t += h;
        }
    } else {
        if (sprite->drawAttr & HUSPR_ATTR_RECT) {
            x0 = sprite->rectX0;
            x1 = sprite->rectX1;
            y0 = sprite->rectY0;
            sx = (f32)(sprite->rectX1 - sprite->rectX0) / cel->width;
            sy = (f32)(sprite->rectY1 - sprite->rectY0) / cel->height;
            step = (sprite->rectY1 - sprite->rectY0) / HuSprStripNum;
        } else {
            x0 = sprite->x - cel->centerX * sx;
            x1 = x0 + cel->width * sx;
            y0 = sprite->y - cel->centerY * sy;
            step = HuSprLineNum * sy;
        }
        dirS = -1;
        if (sprite->drawAttr & HUSPR_ATTR_FLIP_X) {
            texS = cel->width;
        } else {
            texS = 0.0f;
            dirS = 1;
        }
        dirT = -1;
        if (sprite->drawAttr & HUSPR_ATTR_FLIP_Y) {
            y = y0 + step * (HuSprStripNum - 1) + HuSprStripRemain * sy;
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
    if (sprite->drawAttr & HUSPR_ATTR_WRAP_S) {
        masks = sprite->maskS;
        cms = (u32)sprite->drawAttr >> 18;
        cms--;
    } else {
        masks = 0;
        cms = 0;
    }
    if (sprite->drawAttr & HUSPR_ATTR_WRAP_T) {
        maskt = sprite->maskT;
        cmt = (u32)sprite->drawAttr >> 20;
        cmt--;
    } else {
        maskt = 0;
        cmt = 0;
    }
    rest = cel->height;
    // One strip for each part that fits into texture memory.
    for (i = 0; i < HuSprStripLoopNum; i++) {
        if (rest < HuSprLineNum) {
            h = rest;
        } else {
            h = HuSprLineNum;
        }
        rest -= HuSprLineNum;
        SprTexLoad(&gfx, sprite, h, 0, i * HuSprLineNum, cel->width - 1, i * HuSprLineNum + h - 1, cms,
                           cmt, masks, maskt);
        if (HuSprTriModeF != 0) {
            gSPVertex(gfx++, &vtxBase[i * 2], 4, 0);
            gSP2Triangles(gfx++, 0, 2, 3, 0, 0, 3, 1, 0);
        } else {
            gSPScisTextureRectangle(gfx++, (s16)x0 << 2, (s16)y << 2, (s16)x1 << 2, (s16)(y + h * sy) << 2,
                                    G_TX_RENDERTILE, (s16)texS << 5, (s16)t << 5,
                                    (s32)(HuSprTexDsDx / sx * 1024.0f * dirS), (s32)(1.0f / sy * 1024.0f * dirT));
            // Upside down, the last strip is the first on the screen and may be lower.
            if (dirT < 0 && rest < HuSprLineNum) {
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

// Load one piece of the cell's image, with the load command that fits its texel size. Mario Party 3: HuSprTexLoad
void SprTexLoad(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt) {
    HuSprBitmap *tex = &sprite->res->images[sprite->imageNo];
    Gfx *gfx = *gdl;

    switch (HuSprTexLoadType) {
        case SPR_LOAD_TILE_4B:
            gDPLoadTextureTile_4b(gfx++, SPR_SEGMENT_ADDR, HuSprTexFmt, tex->width, height, uls, ult, lrs, lrt, 0, cms,
                                  cmt, masks, maskt, 0, 0);
            break;
        case SPR_LOAD_BLOCK_4B:
            HuGfxLoadBlock4b(&gfx, (u8 *)SPR_SEGMENT_ADDR, HuSprTexFmt, tex->width, height, uls, ult, lrs, lrt, 0,
                               cms, cmt, masks, maskt, 0, 0);
            break;
        case SPR_LOAD_TILE:
            HuGfxLoadTile(&gfx, (void *)SPR_SEGMENT_ADDR, HuSprTexFmt, HuSprTexSiz, tex->width, tex->height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case SPR_LOAD_BLOCK:
            HuGfxLoadBlock(&gfx, (void *)SPR_SEGMENT_ADDR, HuSprTexFmt, HuSprTexSiz, tex->width, height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
    }
    if (sprite->drawAttr & HUSPR_ATTR_BLEND) {
        HuSprTexLoad2(&gfx, sprite, height, uls, ult, lrs, lrt, cms, cmt, masks, maskt);
    }
    *gdl = gfx;
}

// Loads the second tile used by two-cycle sprites (attribute BLEND).
void HuSprTexLoad2(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt) {
    HuSprBitmap *tex = &sprite->res->images[sprite->imageNo];
    Gfx *gfx = *gdl;

    switch (HuSprTexLoadType) {
        case SPR_LOAD_TILE_4B:
            gDPLoadMultiTile_4b(gfx++, SPR_SEGMENT_ADDR, HuSprTlutTmem, 1, HuSprTexFmt, tex->width, height, uls, ult,
                                lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case SPR_LOAD_BLOCK_4B:
            HuGfxLoadBlock4bEx(&gfx, (u8 *)SPR_SEGMENT_ADDR, HuSprTexFmt, tex->width, height, uls, ult, lrs, lrt, 0,
                               cms, cmt, masks, maskt, 0, 0, 1, HuSprTlutTmem);
            break;
        case SPR_LOAD_TILE:
            HuGfxLoadTileEx(&gfx, (void *)SPR_SEGMENT_ADDR, HuSprTexFmt, HuSprTexSiz, tex->width, tex->height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0, 1, HuSprTlutTmem);
            break;
        case SPR_LOAD_BLOCK:
            HuGfxLoadBlockEx(&gfx, (void *)SPR_SEGMENT_ADDR, HuSprTexFmt, HuSprTexSiz, tex->width, height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0, 1, HuSprTlutTmem);
            break;
    }
    *gdl = gfx;
}

// Forgets the shared models.
void MgModelObjDataInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MgModelObjModels[i] = -1;
    }
}

// Creates one model object.
omObjData *MgModelObjCreate(s16 prio, s16 modelAttr, s16 shadowAttr, s16 sprAttr, u16 shadowType) {
    omObjData *obj;
    MgModelObjWork *work;
    s32 i;
    s16 *model;

    obj = omAddObj(prio, 23, 0, -1, MgModelObjInit);
    model = obj->model;
    for (i = 0; i < 23; i++) {
        *model++ = -1;
    }
    work = HuMemAllocTag(sizeof(MgModelObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgModelObjWork));
    work->modelAttr = modelAttr;
    work->shadowAttr = shadowAttr;
    work->sprAttr = sprAttr;
    work->shadowType = shadowType;
    work->flyTime = 24;
    work->startHeight = 120;
    work->startScale = 1;
    work->state = 0;
    work->init = NULL;
    work->update = MgModelObjUpdate;
    work->draw = MgModelObjShadowUpdate;
    return obj;
}

// Sets position.
void MgModelObjPosSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

// Sets rotation.
void MgModelObjRotSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
}

// Sets scale and the values that depend on it.
void MgModelObjScaleSet(omObjData *obj, f32 x, f32 y, f32 z) {
    MgModelObjWork *work = obj->data;
    s16 model;

    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
    work->startHeight = y * 120.0f;
    work->startScale = y;
    model = obj->model[2];
    if (model >= 0) {
        Hu3DModelPosSet(model, y * 3.0f, y * 3.0f, y * 3.0f);
    }
}

// Sets the floor height, where the shadow goes.
void MgModelObjFloorSet(omObjData *obj, f32 value) {
    MgModelObjWork *work = obj->data;

    work->floorY = value;
}

// Sets the point the pieces fly to.
void MgModelObjTargetSet(omObjData *obj, f32 x, f32 y, f32 z) {
    MgModelObjWork *work = obj->data;

    work->target.x = x;
    work->target.y = y;
    work->target.z = z;
}

// Sets the state.
void MgModelObjStateSet(omObjData *obj, s32 value) {
    MgModelObjWork *work = obj->data;

    work->state = value;
}

// Reads the state.
s32 MgModelObjStateGet(omObjData *obj) {
    MgModelObjWork *work = obj->data;

    return work->state;
}

// Shows the model and restarts its motion (mode 0), or hides it and its pieces (mode HU3D_ATTR_DISPOFF).
void MgModelObjModeSet(omObjData *obj, u16 mode) {
    s16 model;
    s16 i;
    MgModelObjPart *part;

    model = obj->model[0];
    if (model >= 0) {
        switch (mode) {
            case 0:
                Hu3DMotionTimeSet(model, 0.0f);
                break;
            case HU3D_ATTR_DISPOFF:
                part = ((MgModelObjWork *)obj->data)->partsA;
                for (i = 10; i != 0; i--) {
                    part->state = 0;
                    part++;
                }
                part = ((MgModelObjWork *)obj->data)->partsB;
                for (i = 10; i != 0; i--) {
                    part->state = 0;
                    part++;
                }
                break;
        }
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, mode);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, mode);
        for (i = 2; i < 23; i++) {
            Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// First update: loads or links the shared models.
void MgModelObjInit(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s16 model;
    s16 spr;
    s16 front;
    s16 back;
    s32 i;

    if (MgModelObjModels[0] < 0) {
        MgModelObjModels[0] = model = ModelRead3(0x23, work->modelAttr);
    } else {
        model = Hu3DModelLink(MgModelObjModels[0]);
    }
    obj->model[0] = model;
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    if (MgModelObjModels[1] < 0) {
        MgModelObjModels[1] = model = ModelRead2((work->shadowType != 0 ? 13 : 0) | 4, work->shadowAttr);
    } else {
        model = Hu3DModelLink(MgModelObjModels[1]);
    }
    obj->model[1] = model;
    if (MgModelObjModels[2] < 0) {
        MgModelObjModels[2] = spr = SprModelRead(0x14, work->sprAttr | 4, 8);
    } else {
        spr = HmfSprModelLink(MgModelObjModels[2], 8);
    }
    work->sprNos[2] = spr;
    model = HmfSprData[spr].model;
    obj->model[2] = model;
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HmfSprAlphaSet(spr, 0xC0);
    HmfSprColorSet(spr, 0xFF, 0xFF, 0xBE);
    HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
    HmfSprAttrChange(spr, HMFSPR_ATTR_HIDE_END, 0);
    Hu3DModelScaleSet(model, work->startScale * 3.0f, work->startScale * 3.0f, work->startScale * 3.0f);
    front = 3;
    back = 13;
    for (i = 0; i < 10; i++, front++, back++) {
        if (MgModelObjModels[3] < 0) {
            MgModelObjModels[3] = spr = SprModelRead(0xE, work->sprAttr, 8);
        } else {
            spr = HmfSprModelLink(MgModelObjModels[3], 8);
        }
        work->sprNos[front] = spr;
        model = HmfSprData[spr].model;
        obj->model[front] = model;
        HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
        Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        spr = HmfSprModelLink(MgModelObjModels[3], 8);
        work->sprNos[back] = spr;
        model = HmfSprData[spr].model;
        obj->model[back] = model;
        HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
        Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        HmfSprAlphaSet(spr, i * 15 + 0x60);
    }
    obj->func = MgModelObjMain;
}

// Runs the three functions of the object.
void MgModelObjMain(omObjData *obj) {
    MgModelObjWork *work = obj->data;

    if (work->init != NULL) {
        work->init(obj);
    }
    if (work->update != NULL) {
        work->update(obj);
    }
    if (work->draw != NULL) {
        work->draw(obj);
    }
}

// GOTO-REVIEW: case 2 jumps into the middle of case 3. Tried: the update behind the switch (moves the end of case 3 in front of it), and the
// update written out in both cases (the compiler does not merge them).
s32 MgModelObjPartUpdate(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s32 count = 0;
    f32 grow = 4.0f / work->flyTime;
    f32 shrink = -1.6f / work->flyTime;
    f32 max = work->startScale * 2.0f;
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

    angle = CRot.y + 90.0f;
    part = work->partsA;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    sn = sindf(angle);
    cs = cosdf(angle);
    // Models 3 to 12 are the pieces of partsA, 13 to 22 those of partsB.
    for (i = 3; i < 23; part++, i++) {
        if (i == 13) {
            part = work->partsB;
        }
        if (part->state == 0) {
            continue;
        }
        model = obj->model[i];
        count++;
        switch (part->state) {
            case 1:
                if (part->timer != 0) {
                    part->timer = part->timer - 1;
                    continue;
                }
                part->state = 2;
                part->timer = work->flyTime;
                Hu3DModelScaleSet(model, part->scale, part->scale, part->scale);
                y = sindf(part->angle) * part->ofsY;
                x = y * sn;
                z = y * cs;
                y = cosdf(part->angle) * part->ofsY;
                x += part->pos.x;
                y += part->pos.y;
                z += part->pos.z;
                Hu3DModelPosSet(model, x, y, z);
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
                if (i == 3) {
                    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
                    dx = sn * 10.0f;
                    dz = cs * 10.0f;
                    Hu3DModelPosSet(obj->model[2], x + dx, y - 10.0f, z + dz);
                    HmfSprAttrChange(work->sprNos[2], HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
                }
                continue;
            case 2:
                if (part->timer != 0 && part->scale < max) {
                    rate = grow;
                    goto update;
                }
                part->state = 3;
                break;
            case 3:
                if (part->timer != 0) {
                    rate = shrink;
                update:
                    scale = rate + part->scale;
                    part->scale = scale;
                    Hu3DModelScaleSet(model, scale, scale, scale);
                    x = work->target.x - part->pos.x;
                    y = work->target.y - part->pos.y;
                    z = work->target.z - part->pos.z;
                    t = part->timer;
                    // Cover the rest of the way in the frames that are left.
                    x /= t;
                    y /= t;
                    z /= t;
                    part->pos.x = x + part->pos.x;
                    part->pos.y = y + part->pos.y;
                    part->pos.z = z + part->pos.z;
                    y = sindf(part->angle) * part->ofsY;
                    x = y * sn;
                    z = y * cs;
                    y = cosdf(part->angle) * part->ofsY;
                    x += part->pos.x;
                    y += part->pos.y;
                    z += part->pos.z;
                    Hu3DModelPosSet(model, x, y, z);
                    if (i == 3) {
                        dx = sn * 10.0f;
                        dz = cs * 10.0f;
                        Hu3DModelPosSet(obj->model[2], x + dx, y - 10.0f, z + dz);
                        HmfSprFrameSet(work->sprNos[2], part->timer % 8);
                    }
                    part->ofsY -= part->ofsY / part->timer;
                    part->angle = 450.0f / work->flyTime + part->angle;
                    if (part->angle > 360.0f) {
                        part->angle -= 360.0f;
                    } else if (part->angle < 0.0f) {
                        part->angle += 360.0f;
                    }
                    part->timer--;
                } else {
                    part->state = 0;
                    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    if (i < 13) {
                        HuAudFXPlay(9);
                    }
                }
                break;
        }
    }
    return count;
}

// Per-frame state handling: 1 start the motion, 2 wait for its end, 3 move the pieces.
void MgModelObjUpdate(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    MgModelObjPart *part;
    f32 time;
    s16 model;
    s32 state;
    s32 delay;
    s32 i;

    state = work->state;
    if (state > 0) {
        model = obj->model[0];
        switch (state) {
            case 1:
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
                work->state = 2;
                HuAudFXPlay(189);
                break;
            case 2:
                time = Hu3DMotionTimeGet(model);
                if (Hu3DModelMotionMaxTimeGet(model) <= time) {
                    work->state = 3;
                    part = work->partsA;
                    delay = 0;
                    for (i = 0; i < 10; i++, part++) {
                        part->timer = delay;
                        delay += 2;
                        part->ofsY = work->startHeight;
                        part->angle = 180.0f;
                        part->scale = work->startScale;
                        part->state = 1;
                        part->pos.x = obj->trans.x;
                        part->pos.y = obj->trans.y + part->ofsY;
                        part->pos.z = obj->trans.z;
                    }
                    part = work->partsB;
                    delay--;
                    for (i = 0; i < 10; i++, part++) {
                        part->timer = delay;
                        delay++;
                        part->ofsY = work->startHeight;
                        part->angle = 180.0f;
                        part->scale = work->startScale;
                        part->state = 1;
                        part->pos.x = obj->trans.x;
                        part->pos.y = obj->trans.y + part->ofsY;
                        part->pos.z = obj->trans.z;
                    }
                }
                break;
            case 3:
                if (MgModelObjPartUpdate(obj) == 0) {
                    work->state = 0;
                }
                break;
        }
    }
}

// Places the shadow under the object.
void MgModelObjShadowUpdate(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s16 model = obj->model[1];
    f32 base;
    f32 scale;

    Hu3DModelPosSet(model, obj->trans.x, work->floorY, obj->trans.z);
    scale = obj->trans.y - work->floorY - obj->scale.y * 50.0f;
    if (work->shadowType == 0) {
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
    Hu3DModelScaleSet(model, scale, scale, scale);
    Hu3DModelRotSet(model, obj->rot.x, obj->rot.y, obj->rot.z);
}

// Per retrace update of the four motors.
void RetraceCallbackVibrator(void) {
    s16 i;
    VibratorState *state;
    OSPfs *pfs;

    if (vibratorActiveF == 0) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            state = &HuVibratorTbl[i];
            pfs = &HuVibPfs[i];

            if (state->stat != VIB_STAT_NONE) {
                if (state->duration != 0) {
                    state->duration--;
                    osMotorStop(pfs);
                }
            }
        }
    } else {
        for (i = 0; i < MAX_PLAYERS; i++) {
            state = &HuVibratorTbl[i];
            pfs = &HuVibPfs[i];

            switch (state->mode) {
                case VIB_MODE_STOP:
                    state->duration--;
                    if (state->duration == 0) {
                        state->stat = VIB_STAT_OFF;
                        state->mode = VIB_MODE_NONE;
                    }
                    osMotorStop(pfs);
                    break;

                case VIB_MODE_START:
                    osMotorStart(pfs);
                    state->stat = VIB_STAT_ON;
                    state->mode = VIB_MODE_NONE;
                    break;

                case VIB_MODE_REPEAT:
                    if (state->timer <= 0) {
                        switch (state->stat) {
                            case VIB_STAT_OFF:
                                if (state->onTime != 0) {
                                    osMotorStart(pfs);
                                    state->stat = VIB_STAT_ON;
                                    state->timer = state->onTime;
                                }
                                break;
                            case VIB_STAT_ON:
                                if (state->offTime != 0) {
                                    osMotorStop(pfs);
                                    state->stat = VIB_STAT_OFF;
                                    state->timer = state->offTime;
                                }
                                break;
                        }
                    }
                    state->timer--;

                    // Stop at the end of the time.
                    if (state->duration != 0) {
                        state->duration--;
                        if (state->duration == 0) {
                            state->mode = VIB_MODE_STOP;
                            state->duration = 3;
                        }
                    }
                    break;
            }
        }
    }
}

// Stop all motors when the reset button is pressed.
void PRENMICallbackVibrator(void) {
    s16 i;
    s16 id;

    vibratorActiveF = 0;

    for (i = 0; i < MAX_PLAYERS; ++i) {
        id = i;
        _StopVibrator(&id);
    }
}

// Detect a Rumble Pak on each controller.
s32 _InitVibrator(void) {
    s16 i;

    for (i = 0; i < MAX_PLAYERS; ++i) {
        _ResetVibrator(&i);
    }

    return 0;
}

// Initialize the motors and register the retrace and reset callbacks.
void InitVibrator(void) {
    HuSiMessage siMesg;

    vibratorActiveF = 1;
    RequestSIFunction(&siMesg, &_InitVibrator, NULL, SI_WAIT_BLOCK);
    AddSIClient(&sVibratorRetraceClient, SI_CLIENT_RETRACE, &RetraceCallbackVibrator);
    AddSIClient(&sVibratorPreNmiClient, SI_CLIENT_RESET, &PRENMICallbackVibrator);
}

// Set up one controller's motor and stop it.
s32 _ResetVibrator(s16 *contId) {
    s16 id;
    s32 result;

    id = *contId;
    result = osMotorInit(&siEventMesgQ, &HuVibPfs[id], (s32)id);
    if (result == 0) {
        HuVibratorTbl[*contId].stat = VIB_STAT_OFF;
        osMotorStop(&HuVibPfs[*contId]);
    } else {
        HuVibratorTbl[*contId].stat = VIB_STAT_NONE;
    }
    HuVibratorTbl[*contId].mode = VIB_MODE_NONE;
    return result;
}

// Ask the SI thread to reset one controller's rumble.
void ResetVibrator(s16 contId) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, _ResetVibrator, &contId, SI_WAIT_BLOCK);
}

// SI thread part of StartVibrator: the motor goes on at the next retrace.
void _StartVibrator(s16 *contId) {
    VibratorState *state;

    state = &HuVibratorTbl[*contId];
    if (state->stat != VIB_STAT_NONE) {
        state->mode = VIB_MODE_START;
    }
}

// Asks the SI thread to start the rumble of a controller.
void StartVibrator(s16 contId) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, _StartVibrator, &contId, SI_WAIT_BLOCK);
}

// SI thread part of StopVibrator: the motor is told to stop for three frames.
void _StopVibrator(s16 *contId) {
    VibratorState *state;

    state = &HuVibratorTbl[*contId];
    if (state->stat != VIB_STAT_NONE) {
        state->mode = VIB_MODE_STOP;
        state->duration = 3;
    }
}

// Asks the SI thread to stop the rumble of a controller.
void StopVibrator(s16 contId) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, _StopVibrator, &contId, SI_WAIT_BLOCK);
}

// Start pulsing: onTime frames on, offTime frames off, for duration frames (0 = until stopped).
void _RepeatVibrator(VibratorSetting *setting) {
    VibratorState *state;

    state = &HuVibratorTbl[setting->stateIdx];
    if (state->stat != VIB_STAT_NONE) {
        state->stat = VIB_STAT_OFF;
        state->mode = VIB_MODE_REPEAT;
        state->onTime = setting->onTime;
        state->offTime = setting->offTime;
        state->duration = setting->duration;
        state->timer = 0;
    }
}

// Rumble a controller in an on and off pattern for the given duration.
void RepeatVibrator(s16 contId, s16 onTime, s16 offTime, s16 duration) {
    HuSiMessage siMesg;
    VibratorSetting setting;

    setting.stateIdx = contId;
    setting.onTime = onTime;
    setting.offTime = offTime;
    setting.duration = duration;
    RequestSIFunction(&siMesg, _RepeatVibrator, &setting, SI_WAIT_BLOCK);
}

// Start the window system: slot table, language strings, fonts and the update process.
void HuWinInit(void) {
    Process *process;
    void *data;
    s16 i;

    if (HuWinInitF == 0) {
        HuWinData = HuMemMemoryAllocTemp(sizeof(TextWindow) * WIN_MAX);

        for (i = 0; i < WIN_MAX; i++) {
            HuWinData[i].listPri = WIN_PRIO_NONE;
        }

        HuWinData[0].prev = -1;
        HuWinData[0].next = 1;
        HuWinData[0].listPri = 0;
        HuWinData[1].prev = 0;
        HuWinData[1].next = -1;
        HuWinData[1].listPri = -0x218;
        HuWinComKeyReadIdx = 0;
        HuWinComKeyWriteIdx = 0;
        HuWinPri = 0x2710;
        LANGUAGE_SET(LANGUAGE_ENGLISH);

        switch (gLanguageIndex) {
            case LANGUAGE_JAPANESE:
                HuStrReload(strings_ROM_START);
                HuWinFontData = DataReadTemp(53);
                break;
            case LANGUAGE_ENGLISH:
                HuStrReload(strings_ROM_START);
                HuWinFontData = DataReadTemp(52);
                break;
            case 3:
                HuWinFontData = DataReadTemp(54);
                break;
            case 4:
                HuWinFontData = DataReadTemp(54);
                break;
        }

        process = omAddPrcObj(HuWinProc, 0x1001, 0x800, 0);
        HuWinUpdateProc = process;
        omPrcSetStatBit(process, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);

        HuWinInitF = 1;
        HuWinSizeBreakIgnoreF = 0;
        HuWinPauseF = 0;
        HuWinBGSprData = DataReadTemp(49);
        HuWinTextSprData = DataReadTemp(50);

        for (i = 0; i < WIN_ICON_MAX; i++) {
            HuWinIconSprTbl[i] = -1;
        }

        data = DataRead(90);
        HuWinNextArrowSprRes = SprAnimRead(data);
        DataClose(data);

        for (i = 0; i < WIN_INSERT_MAX; i++) {
            HuWinInsertMesSizeTbl[i] = 0;
        }

        HuWinTabWidth = 0xC;
    }
}

// Open a window and return its id, or -1 if all slots are in use. flags: WIN_CREATE_*.
s16 HuWinCreate(s16 x, s16 y, s16 w, s16 h, s32 unused, s16 flags) {
    TextWindow *window;
    HuSprite *spr;
    s16 id;
    s16 i;
    s16 grp;
    s32 size;
    s32 ww;
    s32 hh;

    for (id = 2; id < WIN_MAX; id++) {
        if (HuWinData[id].listPri == WIN_PRIO_NONE) {
            break;
        }
    }
    if (id == WIN_MAX) {
        return -1;
    }
    if (w & 1) {
        w++;
    }
    window = &HuWinData[id];
    // Put it at the end of the list, before the end marker in slot 1.
    window->next = 1;
    window->prev = HuWinData[1].prev;
    window->listPri = 0x7D00;
    HuWinData[HuWinData[1].prev].next = id;
    HuWinData[1].prev = id;
    window->w = w;
    window->h = h;
    if (flags & WIN_CREATE_CENTER) {
        window->x = (320 - w) / 2;
        window->y = (240 - h) / 2;
    } else if (!(flags & WIN_CREATE_FREE)) {
        // Keep it inside the visible part of the screen.
        if (x + w > 296) {
            window->x = 296 - w;
        } else {
            window->x = x;
        }
        if (y + h > 224) {
            window->y = 224 - h;
        } else {
            window->y = y;
        }
    } else {
        window->x = x;
        window->y = y;
    }
    window->bufW = (w + 15) & 0xFFF0;
    window->bufH = h + 16;
    window->scaleX = window->scaleY = 1.0f;
    window->textX = window->textY = window->cursorX = window->cursorY = 4;
    window->textW = w - 8;
    window->textH = h - 8;
    window->stat = WIN_STAT_IDLE;
    window->color = 7;
    window->outlineColor = 7;
    window->defaultColor = 7;
    window->speed = window->charTime = 1;
    window->charW = 10;
    window->charH = 12;
    window->spaceX = 0;
    window->spaceY = 2;
    window->arrowX = window->w - window->charW;
    window->arrowY = window->h - window->charH;
    window->centerX = window->centerY = 0;
    window->bgR = HuWinBGColDefault[0];
    window->bgG = HuWinBGColDefault[1];
    window->bgB = HuWinBGColDefault[2];
    window->padMask = 15;
    window->choiceNo = window->choiceStart = 0;
    window->attr = 0;
    window->mesBuf = NULL;
    window->advanceBtn = 0;
    window->insertNo = -1;
    window->tabWidth = 12;
    for (i = 0; i < WIN_INSERT_MAX; i++) {
        window->insertMes[i] = NULL;
        window->insertColors[i] = -1;
    }
    window->textPixels[0] = NULL;
    window->cursorSprRes = -1;
    window->bufNo = 0;
    for (i = 0; i < WIN_SPR_MAX; i++) {
        window->sprSlots[i] = (i < 3) ? 0 : -1;
    }
    window->cursorStat = WIN_CURSOR_HIDDEN;
    window->bgSprRes = SprAnimRead(HuWinBGSprData);
    window->textSprRes = SprAnimRead(HuWinTextSprData);
    window->sprGrp = grp = SprCreate(WIN_SPR_MAX, 5);
    HuSprAlphaSet(grp, WIN_SPR_BG, 0x100);
    SprAttrReset(grp, WIN_SPR_BG, 0xFFFF);
    SprAttrSet(grp, WIN_SPR_BG, HUSPR_ATTR_NOPAUSE | HUSPR_ATTR_DISPOFF | HUSPR_ATTR_XLU);
    SprAnimSet(grp, WIN_SPR_BG, window->bgSprRes, 0);
    HuSprAnmModeSet(grp, WIN_SPR_BG, HUSPR_ANM_STOP);
    HuSprParentSet(grp, WIN_SPR_BG, -1);
    SprPosSet(grp, WIN_SPR_BG, window->x, window->y);
    HuSprColorSet(window->sprGrp, WIN_SPR_BG, 0x40, 0x40, 0x80);
    spr = HuSprGet(grp, WIN_SPR_BG);
    if (!(flags & WIN_CREATE_NO_BG)) {
        spr->res->images[0].width = w;
        spr->res->images[0].height = h;
        HuMemFree(spr->res->images[0].pixels);
        ww = w;
        hh = h;
        size = ww * hh / 2;
        spr->res->images[0].pixels = window->bgPixels = HuMemAlloc(size);
        memset(window->bgPixels, 0xFF, size);
        if (!(flags & WIN_CREATE_SQUARE)) {
            HuWinFrameRound(window->bgPixels, ww, hh);
        }
        HuSprAlphaSet(grp, WIN_SPR_BG, 100);
        SprAttrReset(grp, WIN_SPR_BG, HUSPR_ATTR_DISPOFF);
        HuSprAnmModeSet(grp, WIN_SPR_BG, HUSPR_ANM_STOP);
    } else {
        HuSprAlphaSet(grp, WIN_SPR_BG, 0);
        SprAttrSet(grp, WIN_SPR_BG, HUSPR_ATTR_DISPOFF);
        HuSprAnmModeSet(grp, WIN_SPR_BG, HUSPR_ANM_STOP);
    }
    HuSprAlphaSet(grp, WIN_SPR_TEXT, 0x100);
    SprAttrReset(grp, WIN_SPR_TEXT, 0xFFFF);
    SprAttrSet(grp, WIN_SPR_TEXT, HUSPR_ATTR_NOPAUSE | HUSPR_ATTR_DISPOFF | HUSPR_ATTR_XLU);
    SprAnimSet(grp, WIN_SPR_TEXT, window->textSprRes, 0);
    HuSprAnmModeSet(grp, WIN_SPR_TEXT, HUSPR_ANM_STOP);
    SprPosSet(grp, WIN_SPR_TEXT, 0, 0);
    HuSprParentSet(grp, WIN_SPR_TEXT, 0);
    bcopy(HuWinDefaultData, window, sizeof(window->palette));
    for (i = 0; i < WIN_SPR_MAX; i++) {
        SprPrioSet(grp, i, HuWinPri);
    }
    SprPrioSet(grp, WIN_SPR_CURSOR, HuWinPri - 1);
    window->prio = HuWinPri;
    HuWinPri -= 0x20;
    window->sfxId = 0x32D;
    return id;
}

// Round off the corners of a 4 bit per pixel picture; two bytes of mask per line.
void HuWinFrameRound(u8 *buf, s32 w, s32 h) {
    u8 left;
    u8 right;
    s16 i;

    for (i = 0; i < 4; i++) {
        buf[i * (s16)w / 2] &= HuWinCornerMaskTbl[i * 2];
        buf[i * (s16)w / 2 + 1] &= HuWinCornerMaskTbl[i * 2 + 1];
        buf[((s16)h - i - 1) * (s16)w / 2] &= HuWinCornerMaskTbl[i * 2];
        buf[((s16)h - i - 1) * (s16)w / 2 + 1] &= HuWinCornerMaskTbl[i * 2 + 1];
        right = (HuWinCornerMaskTbl[i * 2] >> 4) | (HuWinCornerMaskTbl[i * 2] << 4);
        left = (HuWinCornerMaskTbl[i * 2 + 1] >> 4) | (HuWinCornerMaskTbl[i * 2 + 1] << 4);
        *(buf + ((s16)w - 4) / 2 + i * (s16)w / 2) &= left;
        *(buf + (((s16)w - 4) / 2 + 1) + i * (s16)w / 2) &= right;
        *(buf + ((s16)w - 4) / 2 + ((s16)h - i - 1) * (s16)w / 2) &= left;
        *(buf + (((s16)w - 4) / 2 + 1) + ((s16)h - i - 1) * (s16)w / 2) &= right;
    }
}

// Start printing a message (an id or a pointer) in a window. x or y of -2 centers the text on that axis, other negative values keep the current start.
void HuWinMesSet(s16 win, s32 mess, s16 x, s16 y) {
    TextWindow *window = &HuWinData[win];
    s16 width;

    if (window->mesBuf != NULL && window->mesFreeF != 0) {
        HuStrFree(window->mesBuf);
    }
    window->timer = 1;
    if ((u32)mess > K0BASE) {
        window->mesFreeF = 0;
        window->mesPtr = (u8 *)mess;
    } else {
        window->mesFreeF = 1;
        window->mesPtr = window->mesBuf = HuStrRead(mess);
    }
    if (x >= 0) {
        window->cursorX = x;
    } else if (x == -2) {
        width = HuWinMesWidthGet((s32)window->mesPtr);
        window->cursorX = (window->w - width) / 2;
        window->attr |= WIN_ATTR_CENTER_X;
    }
    if (y >= 0) {
        window->cursorY = y;
    } else if (y == -2) {
        window->cursorY = (window->h - 0xC) / 2;
        window->attr |= WIN_ATTR_CENTER_Y;
    }
    window->stat = WIN_STAT_PRINT;
    window->choiceNum = 0;
}

// Length of a string.
s16 HuWinStrLen(u8 *str) {
    s32 len;

    for (len = 0; *str != 0; len++) {
        str++;
    }
    return len;
}

// Pixel width of a message.
s16 HuWinMesWidthGet(s32 mess) {
    s16 size[4];

    HuWinMesMaxSizeGet(1, size, mess);
    return size[0];
}

// Clear then set window flags. The other set of sounds also has its own sound for going on.
void HuWinAttrChange(s16 id, s32 mask, s32 flags) {
    TextWindow *window = &HuWinData[id];

    window->attr = flags | (window->attr & ~mask);
    if (flags & WIN_ATTR_ALT_SOUND) {
        window->sfxId = 300;
    }
}

// Read the window flags.
s32 HuWinAttrGet(s16 winId) {
    return (s32)HuWinData[winId].attr;
}

// Set one of the five strings that codes 0x11 to 0x15 insert.
void HuWinInsertMesSet(s16 win_id, u32 mess, s8 slot) {
    TextWindow *textWindow = &HuWinData[win_id];

    if (textWindow->insertMes[slot] != 0) {
        if (textWindow->insertFreeF[slot] != 0) {
            HuStrFree(textWindow->insertMes[slot]);
        }
    }
    // An address, or the number of a message.
    if (mess > K0BASE) {
        textWindow->insertFreeF[slot] = 0;
        textWindow->insertMes[slot] = (char *)mess;
    } else {
        textWindow->insertFreeF[slot] = 1;
        textWindow->insertMes[slot] = HuStrRead(mess);
    }
    textWindow->insertColors[slot] = -1;
}

// Add an image to a window at x, y. Returns its sprite slot (4 to 11), or -1.
s16 HuWinSprAdd(s16 win_id, u32 spriteMainFsPair, s16 x, s16 y, s16 bank) {
    TextWindow *window = &HuWinData[win_id];
    s16 spriteId;
    void *spriteBytes;
    s16 i;

    for (i = WIN_SPR_IMAGE; i < WIN_SPR_ICON; i++) {
        if (window->sprSlots[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= WIN_SPR_ICON) {
        return -1;
    }

    spriteBytes = DataRead(spriteMainFsPair);
    spriteId = SprAnimRead(spriteBytes);
    window->sprSlots[i] = spriteId;
    HuMemMemoryFreePerm(spriteBytes);
    SprAnimSet(window->sprGrp, i, spriteId, bank);
    SprPosSet(window->sprGrp, i, x, y);
    HuSprParentSet(window->sprGrp, i, 0);
    return i;
}

// Remove an added image.
void HuWinSprKill(s16 winId, s16 slot) {
    SprAnimKill(HuWinSprIdGet(winId, slot));
    HuWinData[winId].sprSlots[slot] = -1;
}

// Add an image that is also a choice.
s16 HuWinChoiceSprAdd(s16 win_id, u32 spriteMainFsPair, s16 x, s16 y, s16 bank) {
    TextWindow *window = &HuWinData[win_id];
    s16 ret = HuWinSprAdd(win_id, spriteMainFsPair, x, y, bank);
    HuWinChoice *entry = &window->choices[window->choiceNum];

    entry->x = x;
    entry->y = y;
    entry->w = 0;
    entry->h = 0;
    entry->stat = WIN_CHOICE_SPRITE;
    window->choiceNum++;
    return ret;
}

// Get the window structure for an id.
TextWindow *HuWinGet(s16 winId) {
    return &HuWinData[winId];
}

// Sprite file id held in a slot of the window.
s16 HuWinSprIdGet(s16 winId, s16 slot) {
    TextWindow *window = &HuWinData[winId];

    return window->sprSlots[slot];
}

// Move a window.
void HuWinPosSet(s16 winId, s16 x, s16 y) {
    TextWindow *window;

    window = &HuWinData[winId];

    SprPosSet(window->sprGrp, WIN_SPR_BG, x, y);
    window->x = x;
    window->y = y;
}

// Scale the whole window.
void HuWinScaleSet(s16 winId, f32 x, f32 y) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    window->scaleX = x;
    window->scaleY = y;
    for (i = 0; i < WIN_SPR_MAX; i++) {
        SprScaleSet(window->sprGrp, i, x, y);
    }
}

// Scale the window but not the added images (slots 4 to 11).
void HuWinFrameScaleSet(s16 id, f32 x, f32 y) {
    TextWindow *window = &HuWinData[id];
    s16 i;

    window->scaleX = x;
    window->scaleY = y;
    for (i = 0; i < WIN_SPR_IMAGE; i++) {
        SprScaleSet(window->sprGrp, i, x, y);
    }
    for (i = WIN_SPR_ICON; i < WIN_SPR_MAX; i++) {
        SprScaleSet(window->sprGrp, i, x, y);
    }
}

// Set the center point that the window scales and turns around.
void HuWinCenterPointSet(s16 id, s16 x, s16 y) {
    TextWindow *win = &HuWinData[id];
    HuSprite *sprite;
    s16 i;

    win->centerX = x;
    win->centerY = y;
    sprite = HuSprGet(win->sprGrp, WIN_SPR_BG);
    sprite->res->images->centerX = x;
    sprite->res->images->centerY = y;
    sprite = HuSprGet(win->sprGrp, WIN_SPR_TEXT);
    for (i = 0; i < sprite->res->animNum; i++) {
        sprite->res->images[i].centerX = x;
        sprite->res->images[i].centerY = y;
    }
}

// Rotate the window background.
void HuWinZRotSet(s16 winId, f32 degrees) {
    TextWindow *window;

    window = &HuWinData[winId];
    SprRotSet(window->sprGrp, WIN_SPR_BG, degrees);
}

// Set the text speed: frames per character. 0 prints at once.
void HuWinMesSpeedSet(s16 winId, s32 speed) {
    TextWindow *window = &HuWinData[winId];

    window->speed = speed;
    window->charTime = speed;
}

// Set the draw priority of the window.
void HuWinPriSet(s16 winId, s32 priority) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    window->prio = priority;
    for (i = 0; i < WIN_SPR_MAX; i++) {
        SprPrioSet(window->sprGrp, i, priority);
    }
    if (window->cursorSprRes != -1) {
        SprPrioSet(window->sprGrp, WIN_SPR_CURSOR, priority - 1);
    }
}

// Set the background opacity. 0 hides it.
void HuWinBGTPLvlSet(s16 winId, s16 alpha) {
    TextWindow *window;

    window = &HuWinData[winId];

    if (alpha == 0) {
        SprAttrSet(window->sprGrp, WIN_SPR_BG, HUSPR_ATTR_DISPOFF);
    } else {
        SprAttrReset(window->sprGrp, WIN_SPR_BG, HUSPR_ATTR_DISPOFF);
    }
    HuSprAlphaSet(window->sprGrp, WIN_SPR_BG, alpha & 0xFFFF);
}

// Set the opacity of the text and its icons.
void HuWinMesTPLvlSet(s16 win_id, s32 alpha) {
    TextWindow *window = &HuWinData[win_id];
    s16 i;

    HuSprAlphaSet(window->sprGrp, WIN_SPR_TEXT, alpha);
    for (i = WIN_SPR_ICON; i < WIN_SPR_MAX; i++) {
        if (window->sprSlots[i] != -1) {
            HuSprAlphaSet(window->sprGrp, i, alpha);
        }
    }
}

// Set the text color, current and default.
void HuWinMesColSet(s16 winId, s32 color) {
    TextWindow *window = &HuWinData[winId];

    window->color = color;
    window->defaultColor = color;
}

// Change one text palette color (palette entry color + 1).
void HuWinMesPalSet(s16 id, u8 idx, u8 r, u8 g, u8 b) {
    TextWindow *win = &HuWinData[id];
    HuSprite *sprite = HuSprGet(win->sprGrp, WIN_SPR_TEXT);
    void *buf;

    win->palette[idx + 1] = ((r << 8) & 0xF800) | ((g << 3) & 0x7C0) | ((b >> 2) & 0x3E) | 1;
    buf = HuMemAlloc(sizeof(win->palette));
    bcopy(win->palette, buf, sizeof(win->palette));
    HuMemDelayedFree(sprite->res->palette);
    sprite->res->palette = buf;
}

// Change the first text palette color.
void HuWinMesPalFirstSet(s16 winId, s32 r, s32 g, s32 b) {
    HuWinMesPalSet(winId, 0, r & 0xFF, g & 0xFF, b & 0xFF);
}

// Print as much of the message as the text speed allows this frame. Returns 0 once the message has ended.
s32 HuWinMesProc(s16 id) {
    TextWindow *window = &HuWinData[id];
    HuWinChoice *sel;
    u8 *p;
    s16 x;
    s32 width;
    s16 w;
    u8 c;

    while (window->timer >= (u8)window->charTime) {
        while (*window->mesPtr < 0x21) {
            if (*window->mesPtr == WIN_CHAR_END) {
                // The end of an inserted string goes back to the text around it.
                if (window->insertNo >= 0) {
                    if (window->insertColors[window->insertNo] != -1) {
                        window->color = window->insertColors[WIN_INSERT_MAX];
                    }
                    window->insertNo = -1;
                    window->mesPtr = window->mesReturnPtr;
                    continue;
                }
                if (window->mesFreeF != 0) {
                    HuStrFree(window->mesBuf);
                }
                window->mesBuf = NULL;
                window->stat = WIN_STAT_IDLE;
                return 0;
            }
            if (*window->mesPtr < 9) {
                window->color = *window->mesPtr - 1;
            }
            if (*window->mesPtr >= WIN_CHAR_INSERT && *window->mesPtr < WIN_CHAR_INSERT + WIN_INSERT_MAX) {
                // Go on in the inserted string, and in its own color if it has one.
                window->insertNo = *window->mesPtr - WIN_CHAR_INSERT;
                if (window->insertMes[window->insertNo] != NULL) {
                    window->mesPtr++;
                    window->mesReturnPtr = window->mesPtr;
                    window->mesPtr = window->insertMes[window->insertNo];
                    if (window->insertColors[window->insertNo] != -1) {
                        window->insertColors[WIN_INSERT_MAX] = window->color;
                        window->color = window->insertColors[window->insertNo];
                    }
                    continue;
                }
                window->insertNo = -1;
            }
            if (window->attr & WIN_ATTR_OVERWRITE) {
                // In this mode a space is drawn as a character (0x40 or 0x60), so that it erases what was there.
                p = window->mesPtr;
                if (*p == WIN_CHAR_SPACE2 || *p == WIN_CHAR_SPACE || *p == WIN_CHAR_SPACE_WIDE) {
                    if (*window->mesPtr == WIN_CHAR_SPACE_WIDE) {
                        *window->mesPtr = 0x60;
                    } else {
                        *window->mesPtr = 0x40;
                    }
                    break;
                }
            }
            switch (*window->mesPtr) {
            case WIN_CHAR_SPACE2:
            case WIN_CHAR_SPACE_WIDE:
            case WIN_CHAR_SPACE:
                if (gLanguageIndex == LANGUAGE_JAPANESE || *window->mesPtr == WIN_CHAR_SPACE_WIDE) {
                    window->lastCharW = 10;
                } else {
                    window->lastCharW = 4;
                }
                window->mesPtr++;
                if (HuWinCursorAdvance(window) == 0) {
                    window->stat = WIN_STAT_PAGE_FULL;
                    HuWinArrowDispOn(id);
                    return 1;
                }
                continue;
            case WIN_CHAR_NEWLINE:
                if (HuWinSizeBreakIgnoreF == 0 && HuWinNewLine(window) == 0) {
                    window->stat = WIN_STAT_PAGE_FULL;
                    HuWinArrowDispOn(id);
                    window->mesPtr++;
                    return 1;
                }
                break;
            case WIN_CHAR_NEWLINE_HALF:
                if (HuWinSizeBreakIgnoreF == 0 && HuWinNewLineHalf(window) == 0) {
                    window->mesPtr++;
                    return 1;
                }
                break;
            case WIN_CHAR_PAGE:
                if (window->attr & WIN_ATTR_OVERWRITE) {
                    HuWinCursorReset(window);
                } else if (window->insertNo < 0 && !(window->attr & (WIN_ATTR_CENTER_X | WIN_ATTR_CENTER_Y))) {
                    HuWinPageClear(window);
                }
                break;
            case WIN_CHAR_CHOICE_BEGIN:
                sel = &window->choices[window->choiceNum];
                sel->x = window->cursorX - window->centerX;
                sel->y = window->cursorY - window->centerY;
                // A choice is printed at once.
                window->charTime = 0;
                window->timer = 0;
                break;
            case WIN_CHAR_CHOICE_END:
                sel = &window->choices[window->choiceNum];
                sel->w = window->cursorX - sel->x;
                sel->h = window->cursorY - sel->y + window->charH;
                sel->stat = WIN_CHOICE_TEXT;
                window->charTime = window->speed;
                window->choiceNum++;
                if (window->choiceNum >= WIN_CHOICE_MAX) {
                    osSyncPrintf("Select Max Over!\n");
                    window->choiceNum--;
                }
                break;
            case WIN_CHAR_TAB:
                x = window->cursorX - window->textX;
                w = (x + window->tabWidth) / window->tabWidth * window->tabWidth;
                if (w < window->textW) {
                    window->cursorX = w + window->textX;
                }
                break;
            case WIN_CHAR_BOLD_OFF:
                window->attr &= ~WIN_ATTR_BOLD;
                break;
            case WIN_CHAR_ICON:
                window->mesPtr++;
                c = *window->mesPtr & 0xF;
                width = window->spaceX + HuWinIconAdd(id, c);
                if (HuWinCursorMove(window, (s16)width) == 0) {
                    window->stat = WIN_STAT_PAGE_FULL;
                    HuWinArrowDispOn(id);
                    return 1;
                }
                break;
            case WIN_CHAR_COLOR_RESET:
                window->color = window->defaultColor;
                break;
            }
            window->mesPtr++;
        }
        if (*window->mesPtr >= 0x21 && *window->mesPtr < 0x30) {
            width = window->spaceX + HuWinIconAdd(id, *window->mesPtr + 0xFFE9);
            window->mesPtr++;
            if (HuWinCursorMove(window, (s16)width) == 0) {
                window->stat = WIN_STAT_PAGE_FULL;
                HuWinArrowDispOn(id);
                return 1;
            }
            continue;
        }
        if (*window->mesPtr == WIN_CHAR_WAIT) {
            window->stat = WIN_STAT_WAIT;
            HuWinArrowDispOn(id);
            window->mesPtr++;
            return 1;
        }
        window->timer -= (u8)window->charTime;
        if (window->cursorY + window->charH > window->textY + window->textH) {
            window->stat = WIN_STAT_PAGE_FULL;
            HuWinArrowDispOn(id);
            return 1;
        }
        if (*window->mesPtr >= 0x30) {
            if ((window->attr & WIN_ATTR_ALT_DIGITS) && *window->mesPtr >= 0x30 && *window->mesPtr <= 0x39) {
                *window->mesPtr += 0x70;
            }
            if (window->attr & WIN_ATTR_BOLD) {
                if ((u8)window->color != 0) {
                    // Color 0 draws the shadow.
                    HuWinCharDraw(id, *window->mesPtr, 0, window->cursorX + 2, window->cursorY + 1);
                }
                HuWinCharDraw(id, *window->mesPtr, window->color, window->cursorX, window->cursorY);
                HuWinCharDraw(id, *window->mesPtr, window->color, window->cursorX + 1, window->cursorY);
            } else if (window->attr & WIN_ATTR_OUTLINE) {
                HuWinCharDraw(id, *window->mesPtr, 0, window->cursorX, window->cursorY - 1);
                HuWinCharDraw(id, *window->mesPtr, 0, window->cursorX, window->cursorY + 1);
                HuWinCharDraw(id, *window->mesPtr, 0, window->cursorX + 1, window->cursorY);
                HuWinCharDraw(id, *window->mesPtr, 0, window->cursorX - 1, window->cursorY);
                HuWinCharDraw(id, *window->mesPtr, window->color, window->cursorX, window->cursorY);
            } else {
                if ((u8)window->color != 0) {
                    HuWinCharDraw(id, *window->mesPtr, 0, window->cursorX + 1, window->cursorY + 1);
                }
                HuWinCharDraw(id, *window->mesPtr, window->color, window->cursorX, window->cursorY);
            }
        }
        window->mesPtr++;
        // 0x80 and 0x81 are marks that are drawn onto the character before them.
        if (*window->mesPtr >= 0x80 && *window->mesPtr <= 0x81) {
            if ((u8)window->color != 0) {
                HuWinCharDraw(id, *window->mesPtr, 0, window->charW + window->cursorX - 2, window->cursorY);
            }
            HuWinCharDraw(id, *window->mesPtr, window->color, window->charW + window->cursorX - 3, window->cursorY - 1);
            window->mesPtr++;
        }
        if (HuWinCursorAdvance(window) == 0) {
            return 1;
        }
    }
    window->timer++;
    return 1;
}

// Move the cursor past the last character, wrapping if needed.
s32 HuWinCursorAdvance(TextWindow *window) {
    return HuWinCursorMove(window, window->lastCharW + window->spaceX);
}

// Move the cursor right, then start a new line if the next character does not fit.
s32 HuWinCursorMove(TextWindow *window, s32 advance) {
    s32 w;

    HuWinCursorAdvanceLast = (s16)advance;
    window->cursorX = advance + window->cursorX;
    if (gLanguageIndex == LANGUAGE_JAPANESE) {
        w = window->charW;
    } else {
        w = HuWinCharWidthTbl[*window->mesPtr];
    }
    if (w + window->cursorX > window->textX + window->textW && *window->mesPtr >= 0x20) {
        return HuWinNewLine(window);
    }
    return 1;
}

// Start a new line. Returns false if the page is full.
s32 HuWinNewLine(TextWindow *window) {
    window->cursorX = window->textX;
    window->cursorY += window->charH + window->spaceY;
    return window->cursorY + window->charH <= window->textY + window->textH;
}

// Start a new short line. Returns false if the page is full.
s32 HuWinNewLineHalf(TextWindow *window) {
    window->cursorX = window->textX;
    window->cursorY += (window->charH >> 2) + window->spaceY;
    return window->cursorY + window->charH <= window->textY + window->textH;
}

// Clear the text of the current page.
void HuWinPageClear(TextWindow *window) {
    void *buf;

    HuWinBufferCopy(window);
    buf = HuWinBufferGet(((u32)window - (u32)HuWinData) / sizeof(TextWindow));
    if (window->textPixels[0] != NULL) {
        memset(buf, 0, window->bufW * window->bufH / 2);
    }
    HuWinCursorReset(window);
}

// Put the cursor back at the top and remove choices and icons.
void HuWinCursorReset(TextWindow *window) {
    s16 i;

    window->cursorX = window->textX;
    window->cursorY = window->textY;
    window->choiceNum = 0;
    window->cursorStat = WIN_CURSOR_HIDDEN;
    for (i = WIN_SPR_ICON; i < WIN_SPR_MAX; i++) {
        if (window->sprSlots[i] != -1) {
            SprAttrSet(window->sprGrp, i, HUSPR_ATTR_DISPOFF);
            window->sprSlots[i] = -1;
        }
    }
}

// Show the "next" arrow.
void HuWinArrowDispOn(s16 id) {
    TextWindow *window = &HuWinData[id];

    SprAnimSet(window->sprGrp, WIN_SPR_ARROW, HuWinNextArrowSprRes, 0);
    SprAttrReset(window->sprGrp, WIN_SPR_ARROW, 0xFFFF);
    SprAttrSet(window->sprGrp, WIN_SPR_ARROW, HUSPR_ATTR_NOPAUSE);
    SprPrioSet(window->sprGrp, WIN_SPR_ARROW, window->prio - 1);
    SprPosSet(window->sprGrp, WIN_SPR_ARROW, window->arrowX - window->centerX, window->arrowY - window->centerY);
    if (window->attr & WIN_ATTR_HIDDEN) {
        SprAttrSet(window->sprGrp, WIN_SPR_ARROW, HUSPR_ATTR_DISPOFF);
    }
}

// Hide the "next" arrow.
void HuWinArrowDispOff(s16 win) {
    TextWindow *window = &HuWinData[win];

    SprAttrSet(window->sprGrp, WIN_SPR_ARROW, HUSPR_ATTR_DISPOFF);
}

// Place an icon in the text at the cursor. Returns its width.
s32 HuWinIconAdd(s16 win_id, s16 icon) {
    TextWindow *window = &HuWinData[win_id];
    s16 spriteId;
    void *spriteBytes;
    s16 i;

    spriteId = HuWinIconSprTbl[icon];
    if (spriteId == -1) {
        if (window->attr & WIN_ATTR_STYLED) {
            spriteBytes = DataRead(HuWinIconTbl[icon].file);
        } else {
            spriteBytes = DataRead(HuWinIconTbl[icon].fileAlt);
        }
        HuWinIconSprTbl[icon] = spriteId = SprAnimRead(spriteBytes);
        HuMemMemoryFreePerm(spriteBytes);
    }
    for (i = WIN_SPR_ICON; i < WIN_SPR_MAX; i++) {
        if (window->sprSlots[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= WIN_SPR_MAX) {
        return 0;
    }
    window->sprSlots[i] = spriteId;
    SprAttrSet(window->sprGrp, i, HUSPR_ATTR_XLU);
    SprAnimSet(window->sprGrp, i, spriteId, HuWinIconTbl[icon].anim);
    SprPosSet(window->sprGrp, i, window->cursorX - window->centerX, window->cursorY - window->centerY);
    HuSprParentSet(window->sprGrp, i, 0);
    if ((u8)window->color == 0) {
        HuSprColorSet(window->sprGrp, i, 0, 0, 0);
    } else if (window->attr & WIN_ATTR_STYLED) {
        HuSprColorSet(window->sprGrp, i, 0x61, 0x61, 0xF8);
    } else {
        HuSprColorSet(window->sprGrp, i, 0x38, 0xF8, 0x25);
    }
    if (window->attr & WIN_ATTR_HIDDEN) {
        SprAttrSet(window->sprGrp, i, HUSPR_ATTR_DISPOFF);
    } else {
        SprAttrReset(window->sprGrp, i, HUSPR_ATTR_DISPOFF);
    }
    return HuWinIconTbl[icon].width;
}

// Clear the text of a window.
void HuWinMesClear(s16 winId) {
    HuWinPageClear(&HuWinData[winId]);
}

// Ignore line breaks in the next message measurement.
void HuWinSizeIgnoreBreaks(void) {
    HuWinSizeBreakIgnoreF = 1;
}

// Draw one character into the text buffer at x, y.
void HuWinCharDraw(s16 id, u8 c, u8 color, s16 x, s16 y) {
    TextWindow *window = &HuWinData[id];
    u8 *buf;
    u8 *src;
    u8 *dst;
    s16 pitch;
    s16 width;
    s16 i;
    s16 j;
    u8 height;
    s32 n;
    s16 rowLen;

    HuWinBufferSync(id);
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    buf = HuWinBufferGet(id);
    src = (u8 *)HuWinFontData + ((s32 *)HuWinFontData)[2] + ((n = c) - 0x30) * 60;
    width = 10;
    if (gLanguageIndex != LANGUAGE_JAPANESE) {
        width = HuWinCharWidthTbl[n];
    }
    window->lastCharW = width;
    height = 12;
    rowLen = 5;
    if ((window->attr & WIN_ATTR_OVERWRITE) && c != 0x80 && c != 0x81 && color == 0) {
        HuWinCharErase(id, x - 1, y - 2, width + (n = window->spaceX + 3), 14);
    }
    dst = buf + (x + y * window->bufW) / 2;
    pitch = window->bufW / 2;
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

// Erase a rectangle of the text buffer.
void HuWinCharErase(s16 id, s16 x, s16 y, s16 w, s16 h) {
    TextWindow *window = &HuWinData[id];
    u8 *p;
    s16 i, j;

    HuWinBufferSync(id);
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    if (window->textPixels[0] != NULL) {
        p = (u8 *)HuWinBufferGet(id) + (x + y * window->bufW) / 2;
        if (x & 1) {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] &= 0xF0;
                    p[j + 1] &= 0xF;
                }
                p += window->bufW / 2;
            }
        } else {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] = 0;
                }
                p += window->bufW / 2;
            }
        }
    }
}

// Get the text buffer being drawn. The three buffers are allocated on first use.
void *HuWinBufferGet(s16 win_id) {
    TextWindow *window = &HuWinData[win_id];
    s16 sprId = window->sprGrp;
    HuSprite *spr;
    s16 w;
    s16 h;
    s16 i;

    if (window->textPixels[0] != NULL) {
        return HuSprGet(sprId, WIN_SPR_TEXT)->res->images[window->bufNo].pixels;
    } else {
        w = window->bufW;
        h = window->bufH;
        spr = HuSprGet(sprId, WIN_SPR_TEXT);
        for (i = 0; i < 3; i++) {
            HuMemFree(spr->res->images[i].pixels);
            spr->res->images[i].width = w;
            spr->res->images[i].height = window->h;
            spr->res->images[i].pixels = window->textPixels[i] = HuMemAlloc(w * h / 2);
            memset(window->textPixels[i], 0, w * h / 2);
        }
        HuMemFree(spr->res->palette);
        spr->res->palette = HuMemAlloc(sizeof(window->palette));
        bcopy(window, spr->res->palette, sizeof(window->palette));
        if (!(window->attr & WIN_ATTR_HIDDEN)) {
            SprAttrReset(sprId, WIN_SPR_TEXT, HUSPR_ATTR_DISPOFF);
        }
    }
    return spr->res->images[window->bufNo].pixels;
}

// Show the buffer just drawn and move on to the next one.
void HuWinBufferFlip(s16 id) {
    TextWindow *window = &HuWinData[id];

    SprBankSet(window->sprGrp, WIN_SPR_TEXT, window->bufNo);
    window->bufNo++;
    if (window->bufNo >= 3) {
        window->bufNo = 0;
    }
    window->attr &= ~WIN_ATTR_DRAWN;
}

// Carry the previous text into the current buffer before drawing.
void HuWinBufferSync(s16 winId) {
    HuWinBufferCopy(&HuWinData[winId]);
}

// Copy the previous buffer to the current one, once per frame.
void HuWinBufferCopy(TextWindow *window) {
    u8 prev;

    if (window->bufNo != 0) {
        prev = window->bufNo - 1;
    } else {
        prev = 2;
    }
    if (!(window->attr & WIN_ATTR_DRAWN)) {
        window->attr |= WIN_ATTR_DRAWN;
        if (window->textPixels[0] != NULL) {
            bcopy(window->textPixels[prev], window->textPixels[window->bufNo], window->bufW * window->bufH / 2);
        }
    }
}

// Window process: every frame, print, take input and animate each open window.
void HuWinProc(void) {
    TextWindow *window;
    s16 id;
    s16 btn;
    s16 idle;
    s16 total;

    while (TRUE) {
        HuPrcVSleep();
        idle = 0;
        total = 0;
        id = HuWinData[0].next;
        while (HuWinData[id].next != -1) {
            window = &HuWinData[id];
            total++;
            if ((window->attr & WIN_ATTR_STOP) || ((HuWinPauseF == 0 || (window->attr & WIN_ATTR_PAUSE_IGNORE)) && omPauseChk() + omAllPauseF != 0)) {
                if (window->attr & WIN_ATTR_DRAWN) {
                    HuWinBufferFlip(id);
                }
                id = HuWinData[id].next;
                continue;
            }
            window->attr &= ~WIN_ATTR_ANSWERED;
            switch (window->stat) {
                case WIN_STAT_PRINT:
                    HuWinMesProc(id);
                    break;
                case WIN_STAT_WAIT:
                case WIN_STAT_PAGE_FULL:
                    if (!(window->attr & WIN_ATTR_INPUT_LOCK) || window->stat == WIN_STAT_PAGE_FULL) {
                        btn = HuWinPadButtonGet(window);
                        if ((btn & (A_BUTTON | B_BUTTON)) || (btn & window->advanceBtn)) {
                            if (window->sfxId != -1) {
                                HuAudFXPlay(window->sfxId);
                                if (window->attr & WIN_ATTR_ALT_SOUND) {
                                    HuAudFXPlay(300);
                                } else {
                                    HuAudFXPlay(813);
                                }
                            }
                            if (window->stat == WIN_STAT_PAGE_FULL) {
                                HuWinMesClear(id);
                            }
                            window->stat = WIN_STAT_PRINT;
                            window->attr |= WIN_ATTR_ANSWERED;
                            window->btn = btn;
                            HuWinArrowDispOff(id);
                        }
                    }
                    break;
                case WIN_STAT_CHOICE:
                    if (HuWinChoiceProc(id) == 0) {
                        window->stat = WIN_STAT_IDLE;
                    }
                    break;
                default:
                    idle++;
                    break;
            }
            if (window->attr & WIN_ATTR_DRAWN) {
                HuWinBufferFlip(id);
            }
            HuWinCursorProc(window, &window->choices[window->choiceNo]);
            id = HuWinData[id].next;
        }
        if (HuWinSizeBreakIgnoreF != 0 && idle == total) {
            HuWinSizeBreakIgnoreF = 0;
        }
    }
}

// State of one window, or all states combined when winId is -1.
s16 HuWinStatGet(s16 id) {
    s16 cur;
    s16 flags = 0;

    if (id != -1) {
        return HuWinData[id].stat;
    }
    cur = HuWinData[0].next;
    while (HuWinData[cur].next != -1) {
        flags |= HuWinData[cur].stat;
        cur = HuWinData[cur].next;
    }
    return flags;
}

// Set the tab width of a window.
void HuWinTabSet(s16 winId, s16 width) {
    HuWinData[winId].tabWidth = width;
}

// Let the player pick a choice and wait. Returns its number, -1 if canceled or if there are none. noCancel stops B from canceling.
s32 HuWinChoiceWait(s16 id, s16 initial, s32 noCancel) {
    TextWindow *window = &HuWinData[id];
    void *data;

    if (window->choiceNum == 0) {
        return -1;
    }
    if (window->cursorSprRes == -1) {
        data = DataRead(0x42);
        window->cursorSprRes = SprAnimRead(data);
        HuMemMemoryFreePerm(data);
        SprAnimSet(window->sprGrp, WIN_SPR_CURSOR, window->cursorSprRes, 0);
        HuSprAlphaSet(window->sprGrp, WIN_SPR_CURSOR, 0x100);
        SprAttrReset(window->sprGrp, WIN_SPR_CURSOR, 0xFFFF);
        SprAttrSet(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_NOPAUSE | HUSPR_ATTR_DISPOFF | HUSPR_ATTR_XLU);
        SprPrioSet(window->sprGrp, WIN_SPR_CURSOR, window->prio - 1);
    }
    if (noCancel != 0) {
        window->attr |= WIN_ATTR_NO_CANCEL;
    }
    window->choiceNo = initial;
    window->stat = WIN_STAT_CHOICE;
    window->cursorStat = WIN_CURSOR_APPEAR;
    window->cursorTimer = 0;
    while (HuWinStatGet(id) == WIN_STAT_CHOICE) {
        HuPrcVSleep();
    }
    return window->choiceNo;
}

// Moves the choice with the control stick or buttons. temp is used for several things, as in the same function of Mario
// Party 3. Returns 0 when a choice was made or canceled.
s32 HuWinChoiceProc(s16 id) {
    TextWindow *window;
    s16 cur;
    s16 sel;
    s16 dir;
    s16 btn;
    s16 cx;
    s16 cy;
    s16 count;
    s16 i;
    s16 best;
    s16 d;
    s16 d2;
    f32 dist;
    f32 dist2;
    f32 f;
    s32 temp; // window number, then entry address, then flags

    temp = id;
    window = &HuWinData[temp];
    cur = window->choiceNo;
    sel = cur;
    dir = -1;
    if (window->cursorStat != WIN_CURSOR_MOVE) {
        btn = HuWinPadButtonGet(window);
    } else {
        btn = 0;
    }
    if (btn & L_JPAD) {
        dir = 0;
    }
    if (btn & R_JPAD) {
        dir = 2;
    }
    if (btn & U_JPAD) {
        dir = 1;
    }
    if (btn & D_JPAD) {
        dir = 3;
    }
    cx = window->choices[cur].x;
    cy = window->choices[cur].y;
    dist2 = dist = 100000.0f;
    count = window->choiceNum;
    switch (dir) {
    case 0:
        for (i = 0; i < count; i++) {
            if (i != cur && window->choices[i].y == cy && window->choices[i].x < cx) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && window->choices[i].x < cx) {
                    f = cx - window->choices[i].x;
                    if (f < dist) {
                        dist = f;
                        sel = i;
                    }
                }
            }
        } else {
            best = -1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && window->choices[i].x > best) {
                    best = window->choices[i].x;
                    sel = i;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < count; i++) {
            if (i != cur && window->choices[i].y < cy) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y < cy) {
                    d = cy - window->choices[i].y;
                    f = d;
                    if (f <= dist) {
                        if (f < dist) {
                            dist2 = 100000.0f;
                        }
                        d2 = cx - window->choices[i].x;
                        f = (s16)(d2 * d2);
                        if (f < dist2) {
                            dist = d;
                            dist2 = f;
                            sel = i;
                        }
                    }
                }
            }
        } else {
            best = -1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y > best) {
                    best = window->choices[i].y;
                }
            }
            dist2 = 100000.0f;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == best) {
                    d2 = cx - window->choices[i].x;
                    f = (s16)(d2 * d2);
                    if (f < dist2) {
                        dist2 = f;
                        sel = i;
                    }
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < count; i++) {
            if (i != cur && window->choices[i].y == cy && cx < window->choices[i].x) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && cx < window->choices[i].x) {
                    f = window->choices[i].x - cx;
                    if (f < dist) {
                        dist = f;
                        sel = i;
                    }
                }
            }
        } else {
            best = 1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && window->choices[i].x < best) {
                    best = window->choices[i].x;
                    sel = i;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < count; i++) {
            if (i != cur && cy < window->choices[i].y) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && cy < window->choices[i].y) {
                    d = window->choices[i].y - cy;
                    f = d;
                    if (f <= dist) {
                        if (f < dist) {
                            dist2 = 100000.0f;
                        }
                        d2 = cx - window->choices[i].x;
                        f = (s16)(d2 * d2);
                        if (f < dist2) {
                            dist = d;
                            dist2 = f;
                            sel = i;
                        }
                    }
                }
            }
        } else {
            best = 1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y < best) {
                    best = window->choices[i].y;
                }
            }
            dist2 = 100000.0f;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == best) {
                    d2 = cx - window->choices[i].x;
                    f = (s16)(d2 * d2);
                    if (f < dist2) {
                        dist2 = f;
                        sel = i;
                    }
                }
            }
        }
        break;
    }
    if (window->choiceNo != sel) {
        temp = (s32)&window->choices[window->choiceNo];
        SET_CHOICE(window, sel);
        window->cursorStat = WIN_CURSOR_MOVE;
        window->cursorFromX = ((HuWinChoice *)temp)->x - 12;
        window->cursorFromY = ((HuWinChoice *)temp)->y + 8;
        temp = (s32)&window->choices[sel];
        window->cursorToX = ((HuWinChoice *)temp)->x - 12;
        window->cursorToY = ((HuWinChoice *)temp)->y + 8;
        window->cursorTimer = 0;
        HuAudFXPlay(1);
    }
    temp = window->attr;
    // The B button, unless canceling is not allowed.
    i = !(temp & WIN_ATTR_NO_CANCEL) << 14;
    if (btn & A_BUTTON) {
        if (window->choices[window->choiceNo].stat == WIN_CHOICE_DISABLED) {
            if (window->sfxId != -1) {
                HuAudFXPlay(5);
            }
            return 1;
        } else {
            window->cursorStat = WIN_CURSOR_CHOSEN;
            window->cursorTimer = 0;
            if (window->sfxId != -1) {
                if (window->attr & WIN_ATTR_ALT_SOUND) {
                    HuAudFXPlay(2);
                } else {
                    HuAudFXPlay(3);
                }
            }
            window->attr |= WIN_ATTR_ANSWERED;
            window->btn = btn;
            return 0;
        }
    } else if ((btn & i) || (btn & window->advanceBtn)) {
        window->cursorStat = WIN_CURSOR_HIDDEN;
        window->cursorTimer = 0;
        window->choiceNo = -1;
        if (btn & i) {
            if (window->sfxId != -1) {
                HuAudFXPlay(4);
            }
        }
        window->attr |= WIN_ATTR_ANSWERED;
        window->btn = btn;
        return 0;
    }
    return 1;
}

// Animate the choice cursor.
void HuWinCursorProc(TextWindow *window, HuWinChoice *choice) {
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
    x = choice->x - 12;
    y = choice->y + 8;
    sx = sy;
    switch (window->cursorStat) {
        case WIN_CURSOR_HIDDEN:
            if (window->cursorSprRes == -1) {
                return;
            }
            SprAttrSet(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
            return;
        case WIN_CURSOR_APPEAR:
            if (window->attr & WIN_ATTR_CURSOR_STILL) {
                window->cursorTimer = 0;
                window->cursorStat = WIN_CURSOR_IDLE;
            } else {
                sy = window->cursorTimer / 8.0f;
                window->cursorTimer++;
                sx = sy;
                if (window->cursorTimer >= 8) {
                    window->cursorTimer = 0;
                    window->cursorStat = WIN_CURSOR_IDLE;
                }
            }
            break;
        case WIN_CURSOR_MOVE:
            window->cursorTimer++;
            dx = window->cursorToX - window->cursorFromX;
            dy = window->cursorToY - window->cursorFromY;
            len = kmc_sqrtf(dx * dx + dy * dy);
            // Ten pixels a frame along the line between the two choices.
            ox = dx / len * 10.0f * window->cursorTimer;
            oy = dy / len * 10.0f * window->cursorTimer;
            dx = window->cursorFromX + ox - window->cursorToX;
            dy = window->cursorFromY + oy - window->cursorToY;
            if (dx * dx + dy * dy < 100.0f) {
                x = window->cursorToX;
                y = window->cursorToY;
                window->cursorTimer = 0;
                window->cursorStat = WIN_CURSOR_IDLE;
            } else {
                x = window->cursorFromX + ox;
                y = window->cursorFromY + oy;
            }
            break;
        case WIN_CURSOR_IDLE:
            window->cursorTimer = window->cursorTimer + 10.0f;
            if (window->cursorTimer >= 181) {
                window->cursorTimer = 0;
            }
            x += sindf(window->cursorTimer) * 4.0f;
            break;
        case WIN_CURSOR_CHOSEN:
            if (window->attr & WIN_ATTR_CURSOR_STILL) {
                sy = 0.0f;
            } else if (window->cursorTimer >= 11) {
                sy = 1.3333334f;
            } else {
                sy = ++window->cursorTimer / 30.0f + 1.0f;
            }
            sx = sy;
            break;
        case WIN_CURSOR_WAIT:
            if (--window->cursorTimer == 0) {
                window->cursorTimer = 0;
                window->cursorStat = WIN_CURSOR_IDLE;
            }
            break;
    }
    if (sx == 0.0f || sy == 0.0f) {
        SprAttrSet(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
        return;
    }
    dy = 0.8f;
    dx = sx * dy;
    SprScaleSet(window->sprGrp, WIN_SPR_CURSOR, dx * window->scaleX, (dy = sy * dy) * window->scaleY);
    SprPosSet(window->sprGrp, WIN_SPR_CURSOR, dx = x / dx * window->scaleX, dy = y / dy * window->scaleY);
    if (!(window->attr & WIN_ATTR_HIDDEN)) {
        SprAttrReset(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    }
}

// Close a window and free everything it holds.
void HuWinKill(s16 win) {
    TextWindow *window = &HuWinData[win];
    s16 i;

    if (window->mesBuf != NULL && window->mesFreeF != 0) {
        HuStrFree(window->mesBuf);
    }
    for (i = 0; i < WIN_INSERT_MAX; i++) {
        if (window->insertMes[i] != NULL && window->insertFreeF[i] != 0) {
            HuStrFree(window->insertMes[i]);
        }
    }
    SprKill(window->sprGrp);
    SprAnimKill(window->bgSprRes);
    SprAnimKill(window->textSprRes);
    for (i = WIN_SPR_IMAGE; i < WIN_SPR_ICON; i++) {
        if (window->sprSlots[i] != -1) {
            SprAnimKill(HuWinSprIdGet(win, i));
        }
    }
    if (window->cursorSprRes != -1) {
        SprAnimKill(window->cursorSprRes);
    }
    window->listPri = WIN_PRIO_NONE;
    HuWinData[window->next].prev = window->prev;
    HuWinData[window->prev].next = window->next;
    HuWinSizeBreakIgnoreF = 0;
}

// Close all windows and shut the window system down.
void HuWinAllKill(void) {
    s16 i;

    if (HuWinInitF != 0) {
        for (i = HuWinData[0].next; HuWinData[i].next != -1; i = HuWinData[i].next) {
            HuWinKill(i);
        }
        DataCloseTemp(HuWinFontData);
        DataCloseTemp(HuWinBGSprData);
        DataCloseTemp(HuWinTextSprData);
        HuMemMemoryFreeTemp(HuWinData);
        omDelPrcObj(HuWinUpdateProc);
        HuWinInitF = 0;
        for (i = 0; i < WIN_ICON_MAX; i++) {
            if (HuWinIconSprTbl[i] != -1) {
                SprAnimKill(HuWinIconSprTbl[i]);
            }
        }
        SprAnimKill(HuWinNextArrowSprRes);
    }
}

// Queue scripted input: nothing for delay frames, then the buttons for one frame. A value of -1 means that controller is read normally.
void HuWinComKeyWait(s16 pad0, s16 pad1, s16 pad2, s16 pad3, u8 delay) {
    HuWinComKeyAdd(-(pad0 == -1), -(pad1 == -1), -(pad2 == -1), -(pad3 == -1), delay);
    HuWinComKeyAdd(pad0, pad1, pad2, pad3, 1);
}

// Queue scripted input for one frame.
void HuWinComKeyGet(s16 pad0, s16 pad1, s16 pad2, s16 pad3) {
    HuWinComKeyAdd(pad0, pad1, pad2, pad3, 1);
}

// Add one entry to the scripted input queue.
void HuWinComKeyAdd(s16 pad0, s16 pad1, s16 pad2, s16 pad3, s16 frames) {
    HuWinComKeyQueue[HuWinComKeyWriteIdx].pad[0] = pad0;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].pad[1] = pad1;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].pad[2] = pad2;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].pad[3] = pad3;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].frames = frames;
    HuWinComKeyWriteIdx = (HuWinComKeyWriteIdx + 1) & (WIN_COMKEY_MAX - 1);
}

// Read the buttons at the front of the scripted input queue.
void HuWinComKeyRead(u16 *buf) {
    HuWinScriptInput *queue;
    HuWinScriptInput *entry;
    s32 no;
    s16 i;

    if (HuWinComKeyReadIdx == HuWinComKeyWriteIdx) {
        buf[0] = buf[1] = buf[2] = buf[3] = 0;
    } else {
        i = 0;
        no = HuWinComKeyReadIdx;
        queue = HuWinComKeyQueue;
        entry = &queue[no];
        for (; i < 4; i++) {
            buf[i] = entry->pad[i];
            if ((s16)buf[i] == -1) {
                buf[i] = ContBtnRep[i];
            }
        }
        HuWinComKeyQueue[HuWinComKeyReadIdx].frames--;
        if (HuWinComKeyQueue[HuWinComKeyReadIdx].frames == 0) {
            HuWinComKeyReadIdx = (HuWinComKeyReadIdx + 1) & (WIN_COMKEY_MAX - 1);
        }
    }
}

// Empty the scripted input queue.
void HuWinComKeyReset(void) {
    HuWinComKeyWriteIdx = 0;
    HuWinComKeyReadIdx = 0;
}

// Buttons pressed by the controllers that this window listens to.
s16 HuWinPadButtonGet(TextWindow *window) {
    u16 buf[4];
    s16 btns = 0;

    if (window->attr & WIN_ATTR_COM_KEY) {
        HuWinComKeyRead(buf);
    }
    if (window->padMask & 1) {
        if (window->attr & WIN_ATTR_COM_KEY) {
            btns |= buf[0];
        } else {
            btns |= (ContBtnRep[0] & 0x3FFF) | (ContBtnDown[0] & (A_BUTTON | B_BUTTON));
        }
    }
    if (window->padMask & 2) {
        if (window->attr & WIN_ATTR_COM_KEY) {
            btns |= buf[1];
        } else {
            btns |= (ContBtnRep[1] & 0x3FFF) | (ContBtnDown[1] & (A_BUTTON | B_BUTTON));
        }
    }
    if (window->padMask & 4) {
        if (window->attr & WIN_ATTR_COM_KEY) {
            btns |= buf[2];
        } else {
            btns |= (ContBtnRep[2] & 0x3FFF) | (ContBtnDown[2] & (A_BUTTON | B_BUTTON));
        }
    }
    if (window->padMask & 8) {
        if (window->attr & WIN_ATTR_COM_KEY) {
            btns |= buf[3];
        } else {
            btns |= (ContBtnRep[3] & 0x3FFF) | (ContBtnDown[3] & (A_BUTTON | B_BUTTON));
        }
    }
    return btns;
}

// Turn a two-byte character into its index in the character tables, or 16 if unknown.
u8 HuWinCharIndexGet(u8 *ch) {
    s16 i, j;

    for (i = 0; i < 10; i += 2) {
        if (HuWinCharMarkTbl[i] == ch[0] && HuWinCharMarkTbl[i + 1] == ch[1]) {
            return i / 2;
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 32; j += 2) {
            if (HuWinCharTbls[i][j] == ch[0] && HuWinCharTbls[i][j + 1] == ch[1]) {
                return i * 16 + j / 2;
            }
        }
    }
    return 16;
}

// Convert a two-byte string into character indices.
void HuWinStrConvert(void *dst, const void *str) {
    u8 *p = dst;
    u8 *src = (u8 *)str;

    while (*src != 0) {
        *p = HuWinCharIndexGet(src);
        src += 2;
        p++;
    }
    *p = 0;
}

// Set the background color.
void HuWinBGColSet(s16 win, u8 r, u8 g, u8 b) {
    TextWindow *window = &HuWinData[win];

    window->bgR = r;
    window->bgG = g;
    window->bgB = b;
    HuSprColorSet(window->sprGrp, WIN_SPR_BG, r, g, b);
}

// Choose which controllers can answer a window (bit per port).
void HuWinPadMaskSet(s16 winId, s16 padMask) {
    TextWindow *window = &HuWinData[winId];

    window->padMask = (window->padMask & 0xF0) | padMask;
}

// Hide a window.
void HuWinDispOff(s16 id) {
    TextWindow *window = &HuWinData[id];
    s16 i;

    SprAttrSet(window->sprGrp, WIN_SPR_BG, HUSPR_ATTR_DISPOFF);
    SprAttrSet(window->sprGrp, WIN_SPR_TEXT, HUSPR_ATTR_DISPOFF);
    for (i = WIN_SPR_IMAGE; i < WIN_SPR_MAX; i++) {
        if (window->sprSlots[i] != -1) {
            SprAttrSet(window->sprGrp, i, HUSPR_ATTR_DISPOFF);
        }
    }
    if (window->cursorSprRes != -1) {
        SprAttrSet(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    }
    if (window->stat & WIN_STAT_WAIT) {
        SprAttrSet(window->sprGrp, WIN_SPR_ARROW, HUSPR_ATTR_DISPOFF);
    }
    HuWinAttrChange(id, WIN_ATTR_STYLED_OPEN | WIN_ATTR_HIDDEN, WIN_ATTR_HIDDEN);
}

// Show a hidden window.
void HuWinDispOn(s16 id) {
    TextWindow *window = &HuWinData[id];
    s16 i;

    SprAttrReset(window->sprGrp, WIN_SPR_BG, HUSPR_ATTR_DISPOFF);
    SprAttrReset(window->sprGrp, WIN_SPR_TEXT, HUSPR_ATTR_DISPOFF);
    for (i = WIN_SPR_IMAGE; i < WIN_SPR_MAX; i++) {
        if (window->sprSlots[i] != -1) {
            SprAttrReset(window->sprGrp, i, HUSPR_ATTR_DISPOFF);
        }
    }
    if (window->cursorSprRes != -1) {
        SprAttrReset(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    }
    if (window->stat & WIN_STAT_WAIT) {
        SprAttrReset(window->sprGrp, WIN_SPR_ARROW, HUSPR_ATTR_DISPOFF);
    }
    HuWinAttrChange(id, WIN_ATTR_STYLED_OPEN | WIN_ATTR_HIDDEN, WIN_ATTR_STYLED_OPEN);
}

// Stop or allow the window taking a button in state 2 (a 0xFF code). Full pages and choices still read buttons.
void HuWinInputLockSet(s16 winId, s32 lock) {
    TextWindow *window;

    window = &HuWinData[winId];
    if (lock != 0) {
        window->attr |= WIN_ATTR_INPUT_LOCK;
    } else {
        window->attr &= ~WIN_ATTR_INPUT_LOCK;
    }
}

// Take a choice away: it can still be pointed at, but not chosen.
void HuWinChoiceDisable(s32 winId, s16 choice) {
    TextWindow *window = &HuWinData[winId];

    window->choices[choice].stat = WIN_CHOICE_DISABLED;
}

// Does nothing.
void HuWinStub(s16 winId) {
}

// Number of the selected choice.
s16 HuWinChoiceNoGet(s32 winId) {
    return HuWinData[winId].choiceNo;
}

// Copy a string without its line breaks.
void HuWinStrStripBreaks(u8 *src, u8 *dst) {
    while (*src != 0) {
        if (*src == '\n') {
            src++;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = *src;
}

// Set an insert string and remove its line breaks.
void HuWinInsertMesSetStrip(s16 winId, u32 mess, s8 slot) {
    TextWindow *window = &HuWinData[winId];

    HuWinInsertMesSet(winId, mess, slot);
    HuWinStrStripBreaks(window->insertMes[slot], window->insertMes[slot]);
}

// Record the width of an insert string for later measuring.
void HuWinInsertMesSizeSet(u32 mess, s16 index) {
    HuWinMesMeasureF = 1;
    HuWinMesMaxHeight = 0;
    HuWinMesMaxWidth = 0;
    HuWinMesSizeCalc(mess);
    HuWinInsertMesSizeTbl[index] = HuWinMesMaxWidthLo;
}

// As HuWinInsertMesSizeSet, with line breaks removed first.
void HuWinInsertMesSizeSetStrip(u8 *mess, s16 slot) {
    u8 *str;
    u8 allocated;

    HuWinMesMeasureF = 1;
    HuWinMesMaxHeight = 0;
    HuWinMesMaxWidth = 0;
    if ((u32)mess > K0BASE) {
        allocated = FALSE;
        str = mess;
    } else {
        allocated = TRUE;
        str = HuStrRead((s32)mess);
    }
    HuWinStrStripBreaks(str, str);
    HuWinMesSizeCalc((u32)str);
    if (allocated) {
        HuStrFree(str);
    }
    HuWinInsertMesSizeTbl[slot] = HuWinMesMaxWidthLo;
}

// Give an insert string its own text color.
void HuWinInsertMesColSet(s16 winId, s16 slot, s8 color) {
    HuWinData[winId].insertColors[slot] = color;
}

// Set the tab width used when measuring.
void HuWinSizeTabSet(s8 width) {
    HuWinTabWidth = width;
}

// Size of a window that fits the given messages. out[0] is width, out[1] height.
void HuWinMesMaxSizeGet(s16 count, s16 *out, ...) {
    va_list ap;
    s16 i;

    HuWinMesMeasureF = 0;
    va_start(ap, out);
    HuWinMesMaxHeight = 0;
    HuWinMesMaxWidth = 0;
    for (i = 0; i < count; i++) {
        HuWinMesSizeCalc(va_arg(ap, u32));
    }
    for (i = 0; i < WIN_INSERT_MAX; i++) {
        HuWinInsertMesSizeTbl[i] = 0;
    }
    HuWinTabWidth = 0xC;
    out[0] = HuWinMesMaxWidth + 10;
    out[1] = HuWinMesMaxHeight + 6;
    va_end(ap);
}

// Window size that fits every message id from first to last.
void HuWinMesRangeSizeGet(s16 *out, s16 first, s16 last) {
    u32 i;

    if (last < first) {
        out[1] = 0x64;
        out[0] = 0x64;
        return;
    }

    HuWinMesMeasureF = 0;
    HuWinMesMaxHeight = 0;
    HuWinMesMaxWidth = 0;

    for (i = first; last >= i; i++) {
        HuWinMesSizeCalc(i);
    }

    for (i = 0; i < WIN_INSERT_MAX; i++) {
        HuWinInsertMesSizeTbl[i] = 0;
    }
    HuWinTabWidth = 0xC;
    out[0] = HuWinMesMaxWidth + 10;
    out[1] = HuWinMesMaxHeight + 6;
}

const char HuWinCharStrKataMi[] = "\x83\x7E\x83\x80\x83\x81\x83\x82\x83\x84\x83\x86\x83\x88\x83\x89\x83\x8A\x83\x8B\x83\x8C\x83\x8D\x83\x8F\x83\x93\x81\x63\x81\xA5"; // ミムメモヤユヨラリルレロワン…▼
const char HuWinCharStrKataTa[] = "\x83\x5E\x83\x60\x83\x63\x83\x65\x83\x67\x83\x69\x83\x6A\x83\x6B\x83\x6C\x83\x6D\x83\x6E\x83\x71\x83\x74\x83\x77\x83\x7A\x83\x7D"; // タチツテトナニヌネノハヒフヘホマ
const char HuWinCharStrKataA[] = "\x81\xA6\x83\x41\x83\x43\x83\x45\x83\x47\x83\x49\x83\x4A\x83\x4C\x83\x4E\x83\x50\x83\x52\x83\x54\x83\x56\x83\x58\x83\x5A\x83\x5C"; // ※アイウエオカキクケコサシスセソ
const char HuWinCharStrKataPunct[] = "\x81\x75\x81\x76\x81\x49\x81\x48\x81\xF2\x81\xF3\x83\x92\x83\x40\x83\x42\x83\x44\x83\x46\x83\x48\x83\x83\x83\x85\x83\x87\x83\x62"; // 「」！？♯♭ヲァィゥェォャュョッ
const char HuWinCharStrHiraMi[] = "\x82\xDD\x82\xDE\x82\xDF\x82\xE0\x82\xE2\x82\xE4\x82\xE6\x82\xE7\x82\xE8\x82\xE9\x82\xEA\x82\xEB\x82\xED\x82\xF1\x81\xA6\x81\xA6"; // みむめもやゆよらりるれろわん※※
const char HuWinCharStrHiraTa[] = "\x82\xBD\x82\xBF\x82\xC2\x82\xC4\x82\xC6\x82\xC8\x82\xC9\x82\xCA\x82\xCB\x82\xCC\x82\xCD\x82\xD0\x82\xD3\x82\xD6\x82\xD9\x82\xDC"; // たちつてとなにぬねのはひふへほま
const char HuWinCharStrHiraA[] = "\x81\xA6\x82\xA0\x82\xA2\x82\xA4\x82\xA6\x82\xA8\x82\xA9\x82\xAB\x82\xAD\x82\xAF\x82\xB1\x82\xB3\x82\xB5\x82\xB7\x82\xB9\x82\xBB"; // ※あいうえおかきくけこさしすせそ
const char HuWinCharStrHiraPunct[] = "\x81\x4A\x81\x4B\x81\x41\x81\x42\x81\x5B\x81\x44\x82\xF0\x82\x9F\x82\xA1\x82\xA3\x82\xA5\x82\xA7\x82\xE1\x82\xE3\x82\xE5\x82\xC1"; // ゛゜、。ー．をぁぃぅぇぉゃゅょっ
const char HuWinCharStrLowerP[] = "\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9A\x81\x46\x81\x93\x81\x45\x81\xA6\x81\xA6"; // ｐｑｒｓｔｕｖｗｘｙｚ：％・※※
const char HuWinCharStrLowerA[] = "\x81\xA6\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8A\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F"; // ※ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏ
const char HuWinCharStrUpperP[] = "\x82\x6F\x82\x70\x82\x71\x82\x72\x82\x73\x82\x74\x82\x75\x82\x76\x82\x77\x82\x78\x82\x79\x81\x68\x81\x66\x81\x69\x81\x6A\x81\x5E"; // ＰＱＲＳＴＵＶＷＸＹＺ”’（）／
const char HuWinCharStrUpperA[] = "\x81\xA6\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82\x67\x82\x68\x82\x69\x82\x6A\x82\x6B\x82\x6C\x82\x6D\x82\x6E"; // ※ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯ
const char HuWinCharStrDigits[] = "\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58\x81\x9B\x81\x99\x81\x7B\x81\x7C\x81\x7E\x81\xA8"; // ０１２３４５６７８９○☆＋－×→
const char HuWinCharStrButtons[] = "\x81\xA6\x83\xBF\x83\xC0\x87\x85\x87\x89\x87\x88\x87\x87\x83\xA4\x81\xA7\x81\x9C\x81\x9A\x8E\x6E\x89\x45\x81\xA6\x81\xA6\x81\xA6"; // ※αβ㊤㊨㊧㊦Ζ〒●★始右※※※
const char HuWinCharStrNumbers[] = "\x81\x40\x87\x40\x87\x41\x87\x42\x87\x43\x87\x44\x81\x6E\x94\xBC\x93\xC1\x8A\xEE\x81\xA6\x81\xA6\x81\xA6\x81\xA6\x81\xA6\x81\xA6"; // 　①②③④⑤］半特基※※※※※※
const char HuWinCharStrControl[] = "\x8F\x49\x8D\x95\x90\xC2\x90\xD4\x8E\x87\x97\xCE\x90\x85\x89\xA9\x94\x92\x81\xA6\x8D\x73\x95\xC5\x81\x83\x81\x84\x8A\xD4\x81\x6D"; // 終黒青赤紫緑水黄白※行頁＜＞間［

// Measure one message, keeping the widest width and tallest height seen.
void HuWinMesSizeCalc(u32 mess) {
    void *buf = NULL;
    u8 alloc;
    u8 *str;
    s16 height;
    s16 width;
    s16 cw;
    s16 lh;
    u8 tab;

    if (mess > K0BASE) {
        alloc = FALSE;
    } else {
        alloc = TRUE;
        buf = HuStrRead(mess);
        mess = (u32)buf;
    }
    str = (u8 *)mess;
    height = 14;
    width = 0;
    if (*str != 0) {
        // Follows the same codes as HuWinMesProc, but only adds up sizes.
        tab = HuWinTabWidth;
        do {
            lh = 0;
            if (gLanguageIndex == LANGUAGE_JAPANESE) {
                cw = ((u8)(*str + 0x80) < 2) ? 0 : 10;
            } else {
                cw = HuWinCharWidthTbl[*str];
            }
            if (*str != 0 && *str < 9) {
                cw = 0;
            }
            switch (*str) {
                case WIN_CHAR_SPACE2:
                case WIN_CHAR_SPACE_WIDE:
                case WIN_CHAR_SPACE:
                    if (gLanguageIndex == LANGUAGE_JAPANESE || *str == WIN_CHAR_SPACE_WIDE) {
                        cw = 10;
                    } else {
                        cw = 4;
                    }
                    break;
                case WIN_CHAR_NEWLINE:
                    if (HuWinSizeBreakIgnoreF != 0) {
                        cw = 0;
                        break;
                    }
                    if ((s16)HuWinMesMaxWidth < width) {
                        HuWinMesMaxWidth = width;
                    }
                    cw = 0;
                    width = 0;
                    if (str[1] != 0) {
                        lh = 14;
                    }
                    break;
                case WIN_CHAR_NEWLINE_HALF:
                    lh = 5;
                case WIN_CHAR_CHOICE_BEGIN:
                case WIN_CHAR_CHOICE_END:
                case 15:
                case WIN_CHAR_BOLD_OFF:
                case WIN_CHAR_COLOR_RESET:
                    cw = 0;
                    break;
                case WIN_CHAR_PAGE:
                    if (HuWinMesMeasureF != 0) {
                        break;
                    }
                    if ((s16)HuWinMesMaxWidth < width) {
                        HuWinMesMaxWidth = width;
                    }
                    if ((s16)HuWinMesMaxHeight < height) {
                        HuWinMesMaxHeight = height;
                    }
                    height = 14;
                    lh = 0;
                    cw = 0;
                    width = 0;
                    break;
                case WIN_CHAR_TAB:
                    cw = (width + tab) / tab * tab - width;
                    break;
                case WIN_CHAR_ICON:
                    str++;
                    cw = HuWinSprIconTbl[*str].width;
                    break;
                case WIN_CHAR_INSERT:
                case WIN_CHAR_INSERT + 1:
                case WIN_CHAR_INSERT + 2:
                case WIN_CHAR_INSERT + 3:
                case WIN_CHAR_INSERT + 4:
                    cw = HuWinCharWidthTbl2[*str];
                    break;
            }
            width += cw;
            str++;
            height += lh;
        } while (*str != 0);
    }
    if ((s16)HuWinMesMaxWidth < width) {
        HuWinMesMaxWidth = width;
    }
    if ((s16)HuWinMesMaxHeight < height) {
        HuWinMesMaxHeight = height;
    }
    if (alloc) {
        HuStrFree(buf);
    }
}

// Set extra buttons that advance the window.
void HuWinAdvanceButtonSet(s32 winId, s16 buttons) {
    TextWindow *window = &HuWinData[winId];

    window->advanceBtn = buttons;
}

// Create a hidden window in one of the preset styles (background image and layout).
s32 HuWinStyledCreate(s32 x, s32 y, s32 type) {
    WindowFrame *frame = &HuWinFrameTbl[type];
    TextWindow *window;
    HuSprite *sprite;
    s32 win;
    s32 member;
    s32 i;

    win = HuWinCreate(x, y, frame->width, frame->height, 0, WIN_CREATE_FREE | WIN_CREATE_NO_BG);
    HuWinMesSpeedSet(win, 0);
    HuWinMesPalSet(win, 2, 0xFF, 0, 0);
    HuWinMesPalSet(win, 4, 0, 0x90, 0);
    HuWinMesPalSet(win, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(win, 6, 0xFF, 0xAD, 0);
    window = &HuWinData[win];
    window->cursorX = window->textX = frame->textX;
    window->cursorY = window->textY = frame->textY;
    window->textW = frame->textWidth;
    window->textH = frame->textHeight;
    HuWinCenterPointSet(win, frame->centerX, frame->centerY);
    window->arrowX = window->cursorX + frame->textWidth - window->charW;
    window->arrowY = window->cursorY + frame->textHeight - window->charH;
    if (type == 5) {
        window->spaceX = 0;
    }
    member = HuWinSprAdd(win, frame->file, 0, 0, 0);
    window->imageSlot = member;
    SprPrioSet(window->sprGrp, member, 15000);
    SprPosSet(window->sprGrp, member, 0, 0);
    SprScaleSet(window->sprGrp, member, 0.0f, 0.0f);
    sprite = HuSprGet(window->sprGrp, member);
    for (i = 0; i < sprite->res->animNum; i++) {
        sprite->res->images[i].centerX = frame->centerX;
        sprite->res->images[i].centerY = frame->centerY;
    }
    sprite = HuSprGet(window->sprGrp, member);
    for (i = 0; i < sprite->res->animNum; i++) {
        sprite->res->images[i].centerX = frame->centerX;
        sprite->res->images[i].centerY = frame->centerY;
    }
    window->attr |= WIN_ATTR_STYLED;
    HuWinBGTPLvlSet(win, 0);
    HuWinMesPalFirstSet(win, 0xC0, 0xC0, 0xC0);
    HuWinMesColSet(win, frame->textColor);
    HuWinScaleSet(win, 0.0f, 0.0f);
    return win;
}

// Open a styled window by growing it from nothing. Does nothing if it is already shown.
void HuWinStyledOpen(s32 winId, s32 playSe) {
    TextWindow *window = &HuWinData[winId];
    f32 scale;

    if (!(window->attr & WIN_ATTR_STYLED_OPEN)) {
        HuWinInputLockSet(winId, 1);
        if (playSe) {
            if (window->attr & WIN_ATTR_ALT_SOUND) {
                HuAudFXPlay(298);
            } else {
                HuAudFXPlay(801);
            }
        }
        for (scale = 0.0f; scale <= 1.0f; scale += 0.1f) {
            SprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
            HuWinScaleSet(winId, scale, scale);
            HuPrcVSleep();
        }
        SprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
        HuWinScaleSet(winId, 1.0f, 1.0f);
        HuWinInputLockSet(winId, 0);
        HuWinAttrChange(winId, WIN_ATTR_STYLED_OPEN, WIN_ATTR_STYLED_OPEN);
    }
}

// Open a styled window at once.
void HuWinStyledDispOn(s32 winId) {
    TextWindow *window = &HuWinData[winId];

    HuWinInputLockSet(winId, 1);
    SprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
    HuWinScaleSet(winId, 1.0f, 1.0f);
    HuWinInputLockSet(winId, 0);
    HuWinAttrChange(winId, WIN_ATTR_STYLED_OPEN, WIN_ATTR_STYLED_OPEN);
}

// Close a styled window by shrinking it. Does nothing unless it is shown.
void HuWinStyledClose(s32 winId, s32 playSe) {
    TextWindow *window = &HuWinData[winId];
    f32 scale = 1.0f;

    if (window->attr & WIN_ATTR_STYLED_OPEN) {
        HuWinInputLockSet(winId, 1);
        if (playSe) {
            if (window->attr & WIN_ATTR_ALT_SOUND) {
                HuAudFXPlay(299);
            } else {
                HuAudFXPlay(802);
            }
        }
        while (scale > 0.0f) {
            SprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
            HuWinScaleSet(winId, scale, scale);
            scale -= 0.1f;
            HuPrcVSleep();
        }
        SprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
        HuWinScaleSet(winId, scale, scale);
        HuWinInputLockSet(winId, 0);
        HuWinAttrChange(winId, WIN_ATTR_STYLED_OPEN, 0);
    }
}

// Set the opacity of a styled window's background images.
void HuWinStyledTPLvlSet(s32 win, s32 alpha) {
    TextWindow *window = &HuWinData[win];

    SprAttrSet(window->sprGrp, window->imageSlot, HUSPR_ATTR_XLU);
    HuSprAlphaSet(window->sprGrp, window->imageSlot, (u8)alpha);
}

// Delete a styled window.
void HuWinStyledKill(s16 winId) {
    HuWinKill(winId);
}

// Set the draw priority of a styled window.
void HuWinStyledPriSet(s16 winId, s32 priority) {
    TextWindow *window = &HuWinData[winId];

    HuWinPriSet(winId, (s16)priority);
    SprPrioSet(window->sprGrp, window->imageSlot, priority + 1);
}

// Create a hidden message window with an optional portrait (-1 for none).
s32 HuWinPortraitCreate(s16 portrait, s32 x, s32 y, s32 width, s32 height, u16 flags) {
    TextWindow *window;
    s32 winId;
    s32 fullWidth = width + 2;

    if ((portrait != -1) & (height < 0x30)) {
        height = 0x30;
    }

    winId = HuWinCreate(x, y, fullWidth, height, 0, flags);
    HuWinMesSpeedSet(winId, 0);
    window = &HuWinData[winId];
    HuWinCenterPointSet(winId, fullWidth / 2, height / 2);
    HuWinPosSet(winId, (window->x + fullWidth / 2), (window->y + height / 2));
    window->imageSlot2 = portrait;

    if (portrait != -1) {
        window->imageSlot = HuWinSprAdd(winId, HuWinPortraitTbl[portrait], (0x18 - window->centerX), (0x18 - window->centerY), 0);
    }

    window->cursorX = 6;
    window->textX = 6;
    HuWinBGTPLvlSet(winId, 0xD0);
    if (HuWinPortraitMode == 1) {
        HuWinBGColSet(winId, 0x60, 0x20, 0x80);
    } else if (HuWinPortraitMode == 2) {
        HuWinBGColSet(winId, 0x20, 0x50, 0x80);
    } else if (HuWinPortraitMode == 3) {
        HuWinBGColSet(winId, 0x80, 0x70, 0x40);
    }
    HuWinMesClear(winId);
    HuWinDispOff(winId);
    HuWinComKeyReset();
    return winId;
}

// Open a message window: widen it, then stretch it, then reveal the portrait if it has one.
void HuWinPortraitOpen(s16 win) {
    TextWindow *window = &HuWinData[win];
    f32 scale;
    f32 inv;
    s16 i;

    HuWinInputLockSet(win, 1);
    if (window->imageSlot2 != -1) {
        SprScaleSet(window->sprGrp, window->imageSlot, 0.0f, 0.0f);
    }
    HuWinDispOn(win);
    for (i = 1; i < 5; i++) {
        HuWinFrameScaleSet(win, 1.0f, sindf(i * 18.0f));
        HuPrcVSleep();
    }
    HuWinFrameScaleSet(win, 1.0f, 1.0f);
    if (window->imageSlot2 != -1) {
        for (i = 1; i < 5; i++) {
            scale = sindf(i * 18.0f) * 1.2f;
            inv = -(1.0f / scale);
            SprPosSet(window->sprGrp, window->imageSlot, inv * ((s16)window->centerX - 24), inv * ((s16)window->centerY - 24));
            SprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
            HuPrcVSleep();
        }
        SprPosSet(window->sprGrp, window->imageSlot, 24 - window->centerX, 24 - window->centerY);
        SprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
    }
    HuWinInputLockSet(win, 0);
}

// Change the portrait, wiping the old one out and the new one in.
void HuWinPortraitChange(s16 win, s16 picture) {
    TextWindow *window = &HuWinData[win];
    f32 scale;
    s16 i;

    HuWinInputLockSet(win, 1);
    if (window->imageSlot != -1) {
        for (i = 1; i < 6; i++) {
            scale = sindf(i * 18.0f + 90.0f);
            if (scale != 0.0f) {
                SprPosSet(window->sprGrp, window->imageSlot, 24 - window->centerX, -(1.0f / scale) * ((s16)window->centerY - 24));
            }
            SprScaleSet(window->sprGrp, window->imageSlot, 1.0f, scale);
            HuPrcVSleep();
        }
        HuWinSprKill(win, window->imageSlot);
    }
    window->imageSlot = HuWinSprAdd(win, HuWinPortraitTbl[picture], 24 - window->centerX, 24 - window->centerY, 0);
    for (i = 1; i < 5; i++) {
        scale = sindf(i * 18.0f);
        SprPosSet(window->sprGrp, window->imageSlot, 24 - window->centerX, -(1.0f / scale) * ((s16)window->centerY - 24));
        SprScaleSet(window->sprGrp, window->imageSlot, 1.0f, scale);
        HuPrcVSleep();
    }
    SprPosSet(window->sprGrp, window->imageSlot, 24 - window->centerX, 24 - window->centerY);
    SprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
    HuWinInputLockSet(win, 0);
}

// Close a message window. A non-zero second argument hides it without animation.
void HuWinPortraitClose(s16 winId, s16 instant) {
    s16 i;

    if (instant == 0) {
        HuWinMesClear(winId);

        for (i = 0; i < 5; i++) {
            HuWinScaleSet(winId, 1.0f, 1.0f - sindf(i * 18.0f));
            HuPrcVSleep();
        }
    }
    HuWinDispOff(winId);
}
