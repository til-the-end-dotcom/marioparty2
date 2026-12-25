/*
 * Debug text and debug windows drawn over the picture (pf).
 *
 * Mario Party 3: src/printfunc.c.
 */
#include "common.h"
#include "engine/debug.h"

#define MAX_STRINGS 512
#define PF_WIN_MAX 4

#define FILL_COLOR_RGBA5551(r, g, b, a) ((GPACK_RGBA5551(r, g, b, a) << 16) | GPACK_RGBA5551(r, g, b, a))

#define RGBA32_A(color) ((color) & 0xFF)

#define RGBA32_B(color) (((color) >> 8) & 0xFF)

#define RGBA32_G(color) (((color) >> 16) & 0xFF)

#define RGBA32_R(color) ((color) >> 24)

typedef struct strline_data {
    /* 0x00 */ u16 color;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 empstrline_next;
    /* 0x08 */ u8 str[64];
} strline_data;

extern u16 pfBorderF; // screen border enabled
extern u16 pfWinNum;
extern u16 empstrline;
extern strline_data strline[MAX_STRINGS];
extern u16 strlinecnt;
extern u8 pfFontTex[]; // 64x64 CI4 font texture, 8x8 glyphs starting at ' '
extern u16 pfFontTlut[16][16]; // font palettes
extern u16 pfFontColorCur; // palette currently loaded for the font texture

// Reset the debug text: clear all strings, window rectangles and settings.
void pfInit(void) {
    s32 i;

    fontcolor = 15;
    empstrline = 0;

    // null every string by setting the first byte to 0
    for (i = 0; i < MAX_STRINGS; i++) {
        strline[i].str[0] = '\0';
    }

    pfClsScr();

    pfWinNum = 0;
    for (i = 0; i < PF_WIN_MAX; i++) {
        pfWinData[i].openF = 0;
    }
    pfBorderF = 0;
}

// Remove all queued debug strings.
void pfClsScr(void) {
    s32 i;

    empstrline = 0;
    strlinecnt = 0;
    for (i = 0; i < MAX_STRINGS; i++) {
        strline[i].empstrline_next = i + 1;
        if (strline[i].str[0] != 0) {
            strline[i].str[0] = 0;
        }
    }
}

// Remove one string that print8 returned the number of.
void pfKill(s16 strNum) {

    if ((strline[strNum].str[0] != '\0') && (strlinecnt != 0)) {
        strlinecnt -= 1;
        strline[strNum].str[0] = '\0';
        strline[strNum].empstrline_next = empstrline;
        empstrline = strNum;
    }
}

// Puts a string on the debug text layer in the current text color. Returns its number, or -1 if there is no room. Mario Party 3: print8
s32 DrawDebugText(u16 x, u16 y, char *src) {
    u8 *dst;
    strline_data *strLine;
    s16 prevStrIndex;

    strLine = &strline[empstrline];
    if (strlinecnt < MAX_STRINGS) {
        strlinecnt += 1;
        prevStrIndex = empstrline;
        empstrline = strLine->empstrline_next;
        strLine->color = fontcolor;
        strLine->x = x;
        strLine->y = y;
        dst = strLine->str;
        while (*(u8 *)src != '\0') {
            *dst++ = *(u8 *)src++;
        }
        *dst = '\0';
        return prevStrIndex;
    } else {
        return -1;
    }
}

// Open a debug box. Returns its number, or -1 if there are four already.
s16 pfWinOpen(s32 left, s32 top, s32 right, s32 bottom, s32 color) {
    HuDebugBox *temp;
    s32 i;

    if (pfWinNum >= PF_WIN_MAX) {
        return -1;
    }
    for (i = 0; i < PF_WIN_MAX; i++) {
        if (pfWinData[i].openF == 0) {
            break;
        }
    }
    temp = &pfWinData[i];
    temp->openF = 1;
    temp->left = left;
    temp->top = top;
    temp->right = right;
    temp->bottom = bottom;
    temp->color = color;
    pfWinNum++;
    return i;
}

// Close one debug box.
void pfWinClose(s16 winNum) {
    if (pfWinNum != 0) {
        pfWinData[winNum].openF = 0;
        pfWinNum -= 1;
    }
}

// Close all debug boxes.
void pfWinCloseAll(void) {
    s32 i;

    pfWinNum = 0;
    for (i = 0; i < PF_WIN_MAX; i++) {
        pfWinData[i].openF = 0;
    }
}

// Show a border around the screen in a steady color.
void pfBorderOn(u8 r, u8 g, u8 b) {
    pfBorderColor.r = r;
    pfBorderColor.g = g;
    pfBorderColor.b = b;
    pfBorderColor.rSpeed = pfBorderColor.gSpeed = pfBorderColor.bSpeed = 0;
    pfBorderF = 1;
}

// Make the border color pulse: speed, upper and lower limit for each of red, green and blue.
void pfBorderBlinkSet(s8 rSpeed, s8 gSpeed, s8 bSpeed, s8 rMax, u8 gMax, u8 bMax, u8 rMin, u8 gMin, u8 bMin) {
    pfBorderColor.rSpeed = rSpeed;
    pfBorderColor.gSpeed = gSpeed;
    pfBorderColor.bSpeed = bSpeed;
    pfBorderColor.rMax = rMax;
    pfBorderColor.gMax = gMax;
    pfBorderColor.bMax = bMax;
    pfBorderColor.rMin = rMin;
    pfBorderColor.gMin = gMin;
    pfBorderColor.bMin = bMin;
}

// Stop the border color pulsing.
void pfBorderBlinkOff(void) {
    pfBorderColor.rSpeed = pfBorderColor.gSpeed = pfBorderColor.bSpeed = 0;
}

// Hide the border.
void pfBorderOff(void) {
    pfBorderF = 0;
}

// Replace the text of an already printed string.
void pfStrReplace(s16 strNum, u8 *src) {
    u8 *dst;

    if ((u32)strline[strNum].str != 0) {
        dst = strline[strNum].str;
        while (*src != '\0') {
            *dst++ = *src++;
        }
        *dst = '\0';
    }
}

// Add the display list for the debug text layer: the window rectangles, the color-cycling frame and every queued string. Returns the new end of the list.
Gfx *pfDrawFonts(Gfx *gfx) {
    u16 count;
    s32 i;
    u16 pal;
    u16 color;
    u16 x;
    u16 y;
    u8 *str;
    u8 c;
    s8 speed;

    count = strlinecnt;

    if (pfWinNum != 0) {
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 339);
        gDPPipeSync(gfx++);
        gDPSetTextureLOD(gfx++, G_TL_LOD);
        gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gDPSetTexturePersp(gfx++, G_TP_NONE);
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        for (i = 0; i < PF_WIN_MAX; i++) {
            if (pfWinData[i].openF != 0) {
                if (RGBA32_A(pfWinData[i].color) == 0xFF) {
                    gDPPipeSync(gfx++);
                    gDPSetCycleType(gfx++, G_CYC_FILL);
                    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
                    gDPSetFillColor(gfx++, FILL_COLOR_RGBA5551(RGBA32_R(pfWinData[i].color),
                                                               RGBA32_G(pfWinData[i].color),
                                                               RGBA32_B(pfWinData[i].color),
                                                               RGBA32_A(pfWinData[i].color)));
                } else {
                    gDPPipeSync(gfx++);
                    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
                    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
                    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
                    gDPSetPrimColor(gfx++, 0, 0, RGBA32_R(pfWinData[i].color),
                                    RGBA32_G(pfWinData[i].color), RGBA32_B(pfWinData[i].color),
                                    RGBA32_A(pfWinData[i].color));
                }
                gDPFillRectangle(gfx++, pfWinData[i].left, pfWinData[i].top,
                                 pfWinData[i].right, pfWinData[i].bottom);
            }
        }
    }

    if (pfBorderF != 0) {
        if (pfBorderColor.rSpeed != 0) {
            speed = pfBorderColor.rSpeed;
            if (speed < 0) {
                if (pfBorderColor.r + speed >= pfBorderColor.rMin) {
                    pfBorderColor.r += speed;
                } else {
                    pfBorderColor.r = pfBorderColor.rMin;
                    pfBorderColor.rSpeed = -pfBorderColor.rSpeed;
                }
            } else {
                if (pfBorderColor.r + speed <= pfBorderColor.rMax) {
                    pfBorderColor.r += speed;
                } else {
                    pfBorderColor.r = pfBorderColor.rMax;
                    pfBorderColor.rSpeed = -pfBorderColor.rSpeed;
                }
            }
        }
        if (pfBorderColor.gSpeed != 0) {
            speed = pfBorderColor.gSpeed;
            if (speed < 0) {
                if (pfBorderColor.g + speed >= pfBorderColor.gMin) {
                    pfBorderColor.g += speed;
                } else {
                    pfBorderColor.g = pfBorderColor.gMin;
                    pfBorderColor.gSpeed = -pfBorderColor.gSpeed;
                }
            } else {
                if (pfBorderColor.g + speed <= pfBorderColor.gMax) {
                    pfBorderColor.g += speed;
                } else {
                    pfBorderColor.g = pfBorderColor.gMax;
                    pfBorderColor.gSpeed = -pfBorderColor.gSpeed;
                }
            }
        }
        if (pfBorderColor.bSpeed != 0) {
            speed = pfBorderColor.bSpeed;
            if (speed < 0) {
                if (pfBorderColor.b + speed >= pfBorderColor.bMin) {
                    pfBorderColor.b += speed;
                } else {
                    pfBorderColor.b = pfBorderColor.bMin;
                    pfBorderColor.bSpeed = -pfBorderColor.bSpeed;
                }
            } else {
                if (pfBorderColor.b + speed <= pfBorderColor.bMax) {
                    pfBorderColor.b += speed;
                } else {
                    pfBorderColor.b = pfBorderColor.bMax;
                    pfBorderColor.bSpeed = -pfBorderColor.bSpeed;
                }
            }
        }
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_FILL);
        gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
        gDPSetFillColor(gfx++, FILL_COLOR_RGBA5551(pfBorderColor.r, pfBorderColor.g,
                                                   pfBorderColor.b, 1));
        gDPFillRectangle(gfx++, 24, 16, 296, 16);
        gDPFillRectangle(gfx++, 24, 224, 296, 224);
        gDPFillRectangle(gfx++, 24, 16, 24, 224);
        gDPFillRectangle(gfx++, 296, 16, 296, 224);
    }

    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 339);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_COPY);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gDPSetTextureLOD(gfx++, G_TL_LOD);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPSetBlendColor(gfx++, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPLoadTextureBlock_4b(gfx++, pfFontTex, G_IM_FMT_CI, 64, 64, pfFontColorCur,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                           G_TX_NOLOD, G_TX_NOLOD);
    gDPSetBlendColor(gfx++, 0, 0, 0, 1);
    for (pal = 0; pal < 16; pal++) {
        gDPLoadTLUT_pal16(gfx++, pal, pfFontTlut[pal]);
    }

    for (i = 0; i < MAX_STRINGS; i++) {
        if (strline[i].str[0] != '\0') {
            str = strline[i].str;
            color = strline[i].color;
            x = strline[i].x;
            y = strline[i].y;
            if (color != pfFontColorCur) {
                pfFontColorCur = color;
                gDPTileSync(gfx++);
                gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_4b, 4, 0, G_TX_RENDERTILE, color, 0, 0, 0, 0, 0, 0);
            }
            for (; *str != '\0'; str++) {
                if (*str >= ' ') {
                    c = *str - ' ';
                    gSPTextureRectangle(gfx++, x << 2, y << 2, (x + 7) << 2, (y + 7) << 2, G_TX_RENDERTILE,
                                        ((c % 8) * 8) << 5, ((c / 8) * 8) << 5, 4 << 10, 1 << 10);
                    x += 8;
                    if (x >= 320) {
                        x = 0;
                        y += 8;
                    }
                }
            }
            if (--count == 0) {
                break;
            }
        }
    }

    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
    gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
    gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    return gfx;
}
