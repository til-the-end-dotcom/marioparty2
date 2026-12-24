#ifndef _ENGINE_DEBUG_H
#define _ENGINE_DEBUG_H

#include "ultra64.h"
#include "common_structs.h"

typedef struct HuDebugBorder {
    u8 r; // red
    u8 g; // green
    u8 b; // blue
    s8 rSpeed; // red speed
    s8 gSpeed; // green speed
    s8 bSpeed; // blue speed
    u8 rMax; // red max
    u8 gMax; // green max
    u8 bMax; // blue max
    u8 rMin; // red min
    u8 gMin; // green min
    u8 bMin; // blue min
} HuDebugBorder;

typedef struct HuDebugBox {
    u16 openF; // active
    s32 left; // left
    s32 top; // top
    s32 right; // right
    s32 bottom; // bottom
    u32 color; // color
} HuDebugBox;

// src/7C9A0.c
void HuProfInit(s16 ucodeNo, s16 gfxX, s16 gfxY, s16 intX, u16 intY);
void HuProfRecordAwaitRsp(void);
s16 HuProfGfxSampleStart(u8 red, u8 green, u8 blue);
void HuProfGfxSampleEnd(s16 sampleIdx);
s16 HuProfIntSampleStart(u8 red, u8 green, u8 blue);
void HuProfIntSampleEnd(s16 sampleIdx);
void HuProfGfxReset(void);
void HuProfGfxCopy(void);
void HuProfIntReset(void);
void HuProfStub(void);
void HuProfDraw(void);

// src/7D1D0.c
void pfInit(void);
void pfClsScr(void);
s32 DrawDebugText(u16 x, u16 y, char *src);
s16 pfWinOpen(s32 left, s32 top, s32 right, s32 bottom, s32 color);
void pfWinClose(s16 winNum);
void pfWinCloseAll(void);
void pfBorderOn(u8 r, u8 g, u8 b);
void pfBorderBlinkSet(s8 rSpeed, s8 gSpeed, s8 bSpeed, s8 rMax, u8 gMax, u8 bMax, u8 rMin, u8 gMin, u8 bMin);
void pfBorderBlinkOff(void);
void pfBorderOff(void);
Gfx *pfDrawFonts(Gfx *gfx);

extern HuDebugBorder pfBorderColor;
extern HuDebugBox pfWinData[4];

#endif
