#ifndef _GAME_SPRITE_H
#define _GAME_SPRITE_H

#include "ultra64.h"

#define HUSPR_GRP_MAX 256

#define HUSPR_RES_MAX 256
#define HUSPR_PALANM_MAX 256

#define HUSPR_NONE -1

// Attributes of a sprite, for SprAttrSet and SprAttrReset.
#define HUSPR_ATTR_FLIP_X 0x1
#define HUSPR_ATTR_FLIP_Y 0x2
#define HUSPR_ATTR_BILERP 0x8 // smooth texture; bits 2 and 3 are the texture filter
#define HUSPR_ATTR_DITHER_MASK 0x30 // color dither, 0 for none
#define HUSPR_ATTR_COPY 0x80 // copy mode: no alpha and no scaling; bits 6 and 7 are the cycle type
#define HUSPR_ATTR_AA_FAST 0x400 // antialiasing that does not read the picture behind
#define HUSPR_ATTR_AA 0x800
#define HUSPR_ATTR_XLU 0x1000 // uses the alpha of the picture and of the sprite
#define HUSPR_ATTR_BLEND 0x2000 // mixes the picture with a copy of itself, as strong as the alpha
#define HUSPR_ATTR_BACK 0x4000 // only drawn in the first pass, SprExec; the others are drawn over the front models again
#define HUSPR_ATTR_DISPOFF 0x8000 // not drawn
#define HUSPR_ATTR_RECT 0x10000 // fills the rectangle of HuSprRectSet
#define HUSPR_ATTR_TILE 0x30000 // the same, repeating the picture
#define HUSPR_ATTR_WRAP_S 0xC0000 // the picture repeats, HuSprTexMaskSet
#define HUSPR_ATTR_WRAP_T 0x300000
#define HUSPR_ATTR_ALPHACMP_MASK 0xC00000 // 0 leaves out what is transparent, 0x400000 does not
#define HUSPR_ATTR_NOPAUSE 0x1000000 // the animation goes on while the game is paused
#define HUSPR_ATTR_ADDCOL 0x2000000 // the color of the sprite lightens the picture
#define HUSPR_ATTR_ZBUF 0x4000000 // hidden by models that are nearer than the depth of the sprite
#define HUSPR_ATTR_CACHE 0x8000000 // keeps its display list, which is only built again when the sprite changes
#define HUSPR_ATTR_REMAKE 0x10000000 // the kept display list has to be built again
#define HUSPR_ATTR_TRI 0x20000000 // always drawn as triangles
#define HUSPR_ATTR_TRI_MODE 0x40000000 // is drawn as triangles; set by the manager

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

// HuSprAnm.flags
#define HUSPR_ANMFLAG_UPDATE 0x1
#define HUSPR_ANMFLAG_END 0x2
#define HUSPR_ANMFLAG_FRAME 0x4 // the frame changed
#define HUSPR_ANMFLAG_LOOP 0x8
#define HUSPR_ANMFLAG_READY 0x80 // the first frame has been set

// HuSprRes.pixelBits
#define HUSPR_PIX_I 0x8000 // the picture is all alpha, in the color of the sprite
#define HUSPR_PIX_BITS(pixelBits) ((pixelBits) & 0x7FFF)

typedef struct {
    /* 0x00 */ void *pixels;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u16 centerX;
    /* 0x0A */ u16 centerY;
} HuSprBitmap; // Size 0xC

// One frame of a cel animation (built by the cel-anm loader).
typedef struct HuSprCelFrame {
    /* 0x00 */ u16 imageNo;
    /* 0x02 */ u16 time;
    /* 0x04 */ u8 ofsX;
    /* 0x05 */ u8 ofsY;
    /* 0x06 */ u8 flip;
    /* 0x07 */ u8 unk07;
} HuSprCelFrame; // Size 0x8

// A cel within a cel animation: a count plus its frame table.
typedef struct HuSprCelAnm {
    /* 0x00 */ u16 frameNum;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ HuSprCelFrame *frames;
} HuSprCelAnm; // Size 0x8

typedef struct {
    /* 0x00 */ HuSprBitmap *images;
    /* 0x04 */ HuSprCelAnm **anims;
    /* 0x08 */ void *firstPixels;
    /* 0x0C */ void *palette;
    /* 0x10 */ u16 imageNum;
    /* 0x12 */ u16 animNum;
    /* 0x14 */ s16 width;
    /* 0x16 */ s16 height;
    /* 0x18 */ u16 pixelBits;
    /* 0x1A */ u16 palColorNum;
} HuSprRes; // Size 0x1C

// Cel-animation playback state. Embedded in HuSprite at offset 0x68 (anm);
// the animation functions get a pointer to it.
typedef struct HuSprAnm {
    /* 0x00 */ HuSprRes *res;
    /* 0x04 */ u8 flags;
    /* 0x06 */ s16 mode;
    /* 0x08 */ s16 animNo;
    /* 0x0A */ s16 frame;
    /* 0x0C */ f32 time; // that the frame has been shown
    /* 0x10 */ f32 speed;
    /* 0x14 */ s16 imageNo; // image to show
    /* 0x16 */ u8 flip;
    /* 0x17 */ u8 ofsX;
    /* 0x18 */ u8 ofsY;
} HuSprAnm; // Size 0x1C

typedef struct HuSprite {
    /* 0x00 */ s16 memberNo;
    /* 0x02 */ s16 memberNum;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ s16 animNo;
    /* 0x0E */ s16 animMode;
    /* 0x10 */ f32 animSpeed;
    /* 0x14 */ u16 prio;
    /* 0x18 */ f32 scaleX;
    /* 0x1C */ f32 scaleY;
    /* 0x20 */ f32 rot;
    /* 0x24 */ s32 drawAttr;
    /* 0x28 */ u8 color[4];
    /* 0x2C */ u16 alpha;
    /* 0x2E */ s16 parent;
    /* 0x30 */ union {
        f32 f;
        s32 i;
    } texScaleX;
    /* 0x34 */ union {
        f32 f;
        s32 i;
    } texScaleY;
    /* 0x38 */ u16 maskS;
    /* 0x3A */ u16 maskT;
    /* 0x3C */ s16 rectX0;
    /* 0x3E */ s16 rectY0;
    /* 0x40 */ s16 rectX1;
    /* 0x42 */ s16 rectY1;
    /* 0x44 */ s32 depth;
    /* 0x48 */ f32 posX;
    /* 0x4C */ f32 posY;
    /* 0x50 */ f32 baseScaleX;
    /* 0x54 */ f32 baseScaleY;
    /* 0x58 */ f32 baseRot;
    /* 0x5C */ s32 attr;
    /* 0x60 */ f32 depthScaleX;
    /* 0x64 */ f32 depthScaleY;
    /* 0x68 */ HuSprAnm anm;
    /* 0x84 */ HuSprRes *res;
    /* 0x88 */ s8 animFlags;
    /* 0x8A */ s16 animFrame;
    /* 0x8C */ f32 animTime;
    /* 0x90 */ s16 imageNo;
    /* 0x92 */ s8 frameFlip;
    /* 0x93 */ u8 frameOfsX;
    /* 0x94 */ u8 frameOfsY;
    /* 0x95 */ char unk_95_pad[0x3];
    /* 0x98 */ struct SprPalDesc *palAnm;
    /* 0x9C */ u16 palCel[0x10];
    /* 0xBC */ s32 palTime[0x10];
    /* 0xFC */ union {
        f32 f;
        s32 i;
    } palSpeed;
    /* 0x100 */ s16 palBufNo;
    /* 0x102 */ char unk_102_pad[0x2];
    /* 0x104 */ s32 palCur;
    /* 0x108 */ void *palBuf[3];
    /* 0x114 */ s16 nextSibling;
    /* 0x116 */ s16 firstChild;
    /* 0x118 */ struct HuSprite *drawNext; // next sprite in the priority-sorted draw list
    /* 0x11C */ struct HuSprite *drawPrev; // previous sprite in the priority-sorted draw list
    /* 0x120 */ s32 dlNo; // buffer that is used next
    /* 0x124 */ void *dlCur;
    /* 0x128 */ void *dlBuf[3];
    /* 0x134 */ void *vtxBuf[3];
    /* 0x140 */ Mtx mtx[3];
    /* 0x200 */ s32 prevDrawAttr; // drawAttr of the frame before
} HuSprite; // Size 0x208

typedef struct HuSprGrp {
    struct HuSprGrp *next;
    struct HuSprGrp *prev;
    s16 type; // how members follow their parent, SprBegin
    u16 memberNum;
    HuSprite *members[4]; // memberNum entries, see SprAlloc
} HuSprGrp;

extern HuSprGrp *HuSprGrpData[HUSPR_GRP_MAX];

// src/80230.c
void HuSprInit(void);
void SprKill(s16 groupNo);
s16 SprCreate(u16 memberNum, u16 type);
void SprExec(Gfx **gfx, s32 mtx, s32 cam);
void SprPosSet(s16 group, s16 member, s16 x, s16 y);
void HuSprDepthSet(s16 group, s16 member, s16 depth);
void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);
void SprPosPerspectiveSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);
void SprBankSet(s16 group, s16 member, s32 imageNo);
void SprAnimSet(s16 group, s16 member, s16 resNo, u16 animNo);
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed);
void HuSprAnmModeSet(s16 group, s16 member, s32 mode);
void HuSprAnmSet(s16 group, s16 member, u16 animNo, s32 frame);
HuSprRes *SprAnimGet(s16 resNo);
u8 HuSprAnmFlagsGet(s16 group, s16 member);
void SprScaleSet(s16 group, s16 member, f32 x, f32 y);
void SprPrioSet(s16 group, s16 member, u16 prio);
void SprRotSet(s16 group, s16 member, f32 angle);
void SprAttrReset(s16 group, s16 member, s32 attr);
void SprAttrSet(s16 group, s16 member, s32 attr);
void HuSprColorSet(s16 group, s16 member, u8 r, u8 g, u8 b);
void HuSprAlphaSet(s16 group, s16 member, u16 alpha);
void HuSprColorAlphaSet(s16 group, s16 member, u8 r, u8 g, u8 b, u16 alpha);
void HuSprParentSet(s16 group, s16 member, s16 parent);
HuSprite *HuSprGet(s16 group, s16 member);
void SprAnimKill(s16 resNo);
s16 SprAnimRead(void *data);
void HuSprClose(void);
extern HuSprRes *HuSprResTbl[];

#endif
