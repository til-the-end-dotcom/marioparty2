#ifndef _GAME_CAMERA_H
#define _GAME_CAMERA_H

#include "ultra64.h"
#include "game/hmfman.h"
#include "common_structs.h"

// Forward declaration to prevent issues with hmfman.h.
struct HmfModel;

// Called for each model with a grid. view is the shape that the camera sees: a HmfGridCone or a HmfGridCircle.
typedef void (*Hu3DCamModelHook)(void *view, struct HmfModel *model);

typedef struct {
    Mtx perspMtx;
    Mtx lookAtMtx;
} HuCamMtxs;

typedef struct HuCamera {
    /* 0x000 */ u16 perspNorm;
    /* 0x002 */ s16 unk2;
    /* 0x004 */ s16 unk4;
    /* 0x008 */ f32 unk8;
    /* 0x00C */ Vec pos;
    /* 0x018 */ Vec at;
    /* 0x024 */ Vec up;
    /* 0x030 */ Vec screenScale;
    /* 0x03C */ Vec screenPos;
    /* 0x048 */ s32 unk48;
    /* 0x04C */ f32 fov;
    /* 0x050 */ f32 near;
    /* 0x054 */ f32 far;
    /* 0x058 */ Vp viewports[4];
    /* 0x098 */ f32 screenLeft;
    /* 0x09C */ f32 screenTop;
    /* 0x0A0 */ f32 screenRight;
    /* 0x0A4 */ f32 screenBottom;
    /* 0x0A8 */ Hu3DCamModelHook modelHook;
    /* 0x0AC */ void *modelHookData;
    /* 0x0B0 */ void (*preDrawHook)(s16);
    /* 0x0B4 */ void (*postDrawHook)(s16);
    /* 0x0B8 */ HuCamMtxs mtxs[4];
} HuCamera; // sizeof 0x2B8 (MP3: 0x230)

typedef struct RectF {
/* 0x00 */ f32 x1;
/* 0x04 */ f32 y1;
/* 0x08 */ f32 x2;
/* 0x0C */ f32 y2;
} RectF; //sizeof 0x10

/* a strip of sprites in the background that follows the camera */
typedef struct HuScrollBg {
    /* 0x00 */ s16 sprite;
    /* 0x04 */ f32 scaleX;
    /* 0x08 */ f32 scaleY;
    /* 0x0C */ f32 baseScaleX;
    /* 0x10 */ f32 baseScaleY;
    /* 0x14 */ f32 zoom;
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ Vec pos;
    /* 0x2C */ void (*draw)(struct HuScrollBg *);
    /* 0x30 */ HuCamera *cam;
} HuScrollBg;

extern HuCamera* gCameraList;
extern HuCamera *Hu3DCameraCur;

// src/7AA60.c
void omOutView(omObjData *object);
void omOutViewMulti(omObjData *object);
void HuScrollBgCreate(s32 arg0, s16 arg1, void (*arg2)(HuScrollBg *), f32 arg3, Vec *arg4, Vec *arg5);
void HuScrollBgCreateOnPlane(s32 arg0, s16 arg1, void (*arg2)(HuScrollBg *), f32 arg3, Vec *arg4, Vec *arg5);
void HuScrollBgDraw(HuScrollBg *bg);
void HuCamOrbitFromEye(Vec *eye, Vec *target, f32 *zoom, Vec *rot, Vec *center);
void omPracticeQuitCreate(void);
void HuAudFadeCreate(void);

// src/20C70.c
void Hu3DCamInit(u32 mode);
void Hu3DCamBufSync(void);
void Hu3DCamSetPositionOrientation(s16 camIndex, Vec *pos, Vec *at, Vec *up);
void Hu3DCamSetPerspective(s16 camIndex, f32 fov, f32 near, f32 far);
void CameraScissorSet(s16 camIndex, RectF *rect);
void CameraViewportSet(s16 camIndex, Vec *scale, Vec *pos);
void Hu3DCamUpdateMtx(s16 camIndex);
void Hu3DCamDisplayListSet(s16 camIndex, Gfx **dispList);
void Hu3DCamScissorApply(s16 camIndex, Gfx **dispList);
void Hu3DCamModelHookSet(s16 camIndex, Hu3DCamModelHook func, void *data);
void Hu3DCam3DToScreen(s16 camIndex, Vec *worldPos, Vec2f *outPos);
void Hu3DCam3DToViewport(s16 camIndex, Vec *worldPos, Vec2f *outPos);

extern s16 HuAudFXChanNum;
extern f32 omOutViewBack;
extern f32 omOutViewDistM[];
extern HmfGridCone omOutViewDataSingle; // area of the camera without split screen
extern HmfGridCone omOutViewData[]; // of each camera in split screen
extern s16 Hu3DCamBufNo;
extern f32 omOutViewBackM[];
extern f32 omOutViewDist;
extern Vec HuScrollBgWork;

#endif
