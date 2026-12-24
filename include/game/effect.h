#ifndef _GAME_EFFECT_H
#define _GAME_EFFECT_H

#include "ultra64.h"
#include "common_structs.h"

typedef struct HuEffParticle {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 camera;
    /* 0x04 */ union {
        u16 h;
        u8 b[2];
    } fade;
    /* 0x06 */ s16 wait;
    /* 0x08 */ Vec pos;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 speed;
    /* 0x1C */ s16 model;
} HuEffParticle; // sizeof 0x20

typedef struct HuEffPool {
    /* 0x00 */ HuEffParticle *particles;
    /* 0x04 */ u8 *modes;
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0C */ Vec scale;
    /* 0x18 */ u16 count;
} HuEffPool; // sizeof 0x1C

// src/21920.c
void HmfSprInit(s32 max);
void HmfSprBufferSet(void);
u16 HmfSprModelCreate(void *data, s32 model, u8 attr);
u16 HmfSprModelLink(s16 spr, u16 flags);
void HmfSprAttrChange(s16 spr, s32 clearBits, s32 setBits);
void HmfSprFrameSet(s16 spr, u16 frame);
u16 HmfSprFrameGet(s16 spr);
void HmfSprAlphaSet(s16 spr, u8 alpha);
void HmfSprColorSet(s16 spr, s32 r, s32 g, s32 b);
void HmfSprRestart(s16 spr);
void HmfSprExec(s32 steps);
void HmfSprKill(s32 spr);
void HmfSprClose(void);
HmfBakedMotion *Hu3DMotionBake(s16 modelId, s16 step);
HmfBakedMotion *Hu3DMotionObjBake(s16 modelId, s16 step, const char *name);
void Hu3DMotionObjMtxGet(s16 modelId, s16 frame, const char *objName, void *out);
void Hu3DNodeMtxWalk(HmfData *hmf, s16 nodeIdx, s16 objIdx);
void Hu3DMotionBakeSet(s16 modelId, HmfBakedMotion *bake, s16 frame);
void Hu3DMotionBakeKill(HmfBakedMotion *bake);
void Hu3DModelObjLink(s16 srcModelId, const char *name1, s16 dstModelId, const char *name2);
HuEffPool *HuEffPoolCreate(s32 dataNum, s16 count);
void HuEffPoolKill(HuEffPool *pool);
void HuEffPoolUpdate(HuEffPool *pool);
s16 HuEffPoolStart(HuEffPool *pool, s16 camera, f32 x, f32 y, f32 z, s16 mode);
void HuEffPoolScaleSet(HuEffPool *pool, f32 x, f32 y, f32 z);
void HuCharTexAnimInit(void);
s16 HuCharTexAnimLoad(s16 model, s16 motion, s16 chr, s32 dataNum);
void HuCharTexAnimStart(s16 modelId, s16 variant, s16 chr, s16 anim);
s16 HuSprAnimDataLoad(s32 id);
void HuCharTexAnimAttrChange(s16 variant, s16 chr, u8 clearBits, u8 setBits);
s32 HuCharFaceDataNo2Get(s16 player, s16 type, s16 index);

extern s16 Hu3DMtxBakeNum;
extern s16 *Hu3DMtxBakeIdx;
extern f32 (*Hu3DMtxBakeBuf)[4][4];
extern u8 HuTexAnimCharSlot[][3];
extern u8 HuCharTexAnimTbl[][3];

#endif
