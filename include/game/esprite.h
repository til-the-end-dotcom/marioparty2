#ifndef _GAME_ESPRITE_H
#define _GAME_ESPRITE_H

#include "ultra64.h"

typedef struct {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 next;
    /* 0x04 */ s16 sprGrp; // gid?
    /* 0x06 */ s16 fileNo;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 x; // x center
    /* 0x0C */ s16 y; // y center
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 scaleX;
    /* 0x14 */ f32 scaleY;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s16 targetAlpha;
    /* 0x1E */ s16 alpha;
    /* 0x20 */ s16 alphaSpeed;
    /* 0x22 */ char unk22[2];
} EspData; // sizeof 0x24, one entry per esp sprite

extern EspData *espData;

// src/1AE60.c
void espInit(void);
s16 espFileLoad(s32 dataId);
void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b);
void espClose(void);
void espMain(void);
void espDispOn(u16 spriteId);
void espDispOff(u16 spriteId);
void espPosSet(u16 spriteId, s16 x, s16 y);
void espTPLvlSet(u16 spriteId, s16 alpha);
void espAttrSet(u16 spriteId, u16 attr);
void espAttrReset(u16 spriteId, u16 attr);
void espPriSet(u16 spriteId, u16 prio);
void espSpeedSet(u16 spriteId, f32 speed);
void espImageSet(u16 spriteId, s16 image);
void espAnimFrameSet(u16 spriteId, u16 anim, s32 frame);
void espAnimTypeSet(u16 spriteId, u16 animType);
u8 espAttrGet(u16 spriteId);
void espScaleSet(u16 spriteId, f32 x, f32 y);
void espColorSet(u16 spriteId, s32 r, s32 g, s32 b);
void espZRotSet(u16 spriteId, f32 rot);
void espTPLvlFadeSet(u16 spriteId, s16 target, s16 start, s16 step);
s16 InitEspriteSlot(s16 fileId, s16 anim, u16 animType);
void espKill(u16 spriteId);

#endif
