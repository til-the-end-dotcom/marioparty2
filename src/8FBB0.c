/*
 * Transitions between screens (wipes): fades, cross fades, circles and the shapes of pictures. The end
 * of the file keeps a picture of the screen and shows it over the scene.
 *
 * Mario Party 3: src/wipe.c.
 */
#include "common.h"
#include "libfuncs.h"
#include "game/wipe.h"
#include "game/wipe_defs.h"

#define WIPE_TAG 28000

#define FRAME_SEGMENT ((void *)0x02000000) // the frame buffer that is being drawn
#define SPARE_BUFFER 0x003D0800 // holds the smaller picture in WipeShrinkScreen: the depth buffer

// A picture of the screen, and room to move it to a multiple of 64 bytes.
#define CAPTURE_SIZE (320 * 240 * sizeof(u16) + 0x40)
#define CAPTURE_DL_SIZE (800 * sizeof(Gfx))

enum WIPE_STATES {
    WIPE_STATE_NONE,
    WIPE_STATE_IN,
    WIPE_STATE_OUT,
    WIPE_STATE_CLOSED // the screen stays covered
};

typedef struct {
    /* 0x00 */ s16 width;
    /* 0x02 */ s16 height;
    /* 0x04 */ void *data;
} WipeMask;

typedef struct {
    /* 0x00 */ Vtx *vtx;
    /* 0x04 */ Gfx *dl;
} WipeQuadWork;

extern u8 WipeColorR;
extern u8 WipeColorG;
extern u8 WipeColorB;
extern Gfx wipeFillGfx[];
extern f32 WipeDuration;
extern f32 WipeTime;
extern Gfx HuWipeFillDL[];
extern void *WipeCaptureBuf;
extern u8 WipeCaptureKeepF;
extern void *WipeCaptureImg;

extern WipeMask wipeMask;
extern void *ScreenCaptureBuf;
extern void *ScreenCaptureImg;
extern u8 ScreenCaptureFrames;
extern void *ScreenCaptureDl;
extern s16 ScreenCaptureHookNo;
extern s16 ScreenCaptureDrawHookNo;

extern Gfx WipeShrinkDL[];
extern u8 WipeActiveF;

extern u8 WipeType;

extern WipeQuadWork *wipeQuadWork;
extern Mtx wipeQuadProjMtx[];
extern Mtx wipeQuadViewMtx[];
extern Vp WipeQuadViewport;

s32 WipeFadeIn(Gfx **dl);
void WipeFillDraw(Gfx **dl, u8 alpha, Gfx *unused);
s32 WipeFadeOut(Gfx **dl);
s32 WipeCrossFadeIn(Gfx **dl);
void WipeImageDraw(Gfx **dl, void *img);
s32 WipeCrossFadeOut(Gfx **dl);
void WipeScreenCapture(Gfx **dl, void *img);
void WipeCaptureDraw(Gfx **dl);
s32 WipeQuadsOut(Gfx **dl);
void WipeMaskDraw(Gfx **dlPtr, f32 progress, f32 alpha);
void *WipeMaskRead(s32 fileNo);
s32 WipeMask24In(Gfx **dl);
s32 WipeMask24Out(Gfx **dl);
void ScreenCaptureDrawOnce(Gfx **gfx, s32 mtx, s32 cam);
void ScreenCaptureDraw(Gfx **gfx, s32 mtx, s32 cam);

s32 WipeQuadsIn(Gfx **dl);
Gfx *WipeQuadsDraw(Gfx *dl, Vtx *vtx);
s32 WipeShrinkScreen(Gfx **dl);
s32 WipeCircleIn(Gfx **dl);
s32 WipeCircleOut(Gfx **dl);
s32 WipeMask22In(Gfx **dl);
s32 WipeMask22Out(Gfx **dl);
s32 WipeMask23In(Gfx **dl);
s32 WipeMask23Out(Gfx **dl);
s32 WipeMask25In(Gfx **dl);
s32 WipeMask25Out(Gfx **dl);
s32 WipeMask26In(Gfx **dl);
s32 WipeMask26Out(Gfx **dl);
s32 WipeMask27In(Gfx **dl);
s32 WipeMask27Out(Gfx **dl);
s32 WipeShapeIn(Gfx **dl, s32 dataNum);
s32 WipeShapeOut(Gfx **dl, s32 dataNum);

// Resets the screen transition state and buffers.
void WipeInit(void) {
    WipeActiveF = FALSE;
    WipeState = WIPE_STATE_NONE;
    WipeColorB = 0;
    WipeColorG = 0;
    WipeColorR = 0;
    WipeCaptureKeepF = FALSE;
    GMesInit();
}

// Draws the current transition each frame.
void WipeExecAlways(Gfx **dl) {
    if (WipeState == WIPE_STATE_CLOSED) {
        if (WipeType == WIPE_CROSS_FADE) {
            WipeCaptureDraw(dl);
        } else {
            WipeFillDraw(dl, 0xFF, wipeFillGfx);
        }
        return;
    }
    GMesExec(dl);
    if (WipeState == WIPE_STATE_NONE) {
        return;
    }
    switch (WipeState) {
        case WIPE_STATE_IN:
            switch (WipeType) {
                case WIPE_FADE:
                    WipeActiveF = WipeFadeIn(dl);
                    break;
                case WIPE_CROSS_FADE:
                    WipeActiveF = WipeCrossFadeIn(dl);
                    break;
                case WIPE_SQUARES:
                    WipeActiveF = WipeQuadsIn(dl);
                    break;
                case WIPE_SHRINK:
                    WipeActiveF = FALSE;
                    break;
                case WIPE_CIRCLE:
                    WipeActiveF = WipeCircleIn(dl);
                    break;
                case WIPE_MASK22:
                    WipeActiveF = WipeMask22In(dl);
                    break;
                case WIPE_MASK23:
                    WipeActiveF = WipeMask23In(dl);
                    break;
                case WIPE_MASK24:
                    WipeActiveF = WipeMask24In(dl);
                    break;
                case WIPE_MASK25:
                    WipeActiveF = WipeMask25In(dl);
                    break;
                case WIPE_MASK26:
                    WipeActiveF = WipeMask26In(dl);
                    break;
                case WIPE_MASK27:
                    WipeActiveF = WipeMask27In(dl);
                    break;
                case WIPE_SHAPE1C:
                    WipeActiveF = WipeShapeIn(dl, 0x1C);
                    break;
                case WIPE_SHAPE20:
                    WipeActiveF = WipeShapeIn(dl, 0x20);
                    break;
                case WIPE_SHAPE21:
                    WipeActiveF = WipeShapeIn(dl, 0x21);
                    break;
                case WIPE_SHAPE22:
                    WipeActiveF = WipeShapeIn(dl, 0x22);
                    break;
                case WIPE_SHAPE1D:
                    WipeActiveF = WipeShapeIn(dl, 0x1D);
                    break;
                case WIPE_SHAPE1E:
                    WipeActiveF = WipeShapeIn(dl, 0x1E);
                    break;
                case WIPE_SHAPE1F:
                    WipeActiveF = WipeShapeIn(dl, 0x1F);
                    break;
            }
            WipeTime += 1.0f;
            if (WipeActiveF == FALSE) {
                WipeColorSet(0, 0, 0);
                if (WipeCaptureBuf != NULL) {
                    if (WipeCaptureKeepF == FALSE) {
                        HuMemMemoryFreePerm(WipeCaptureBuf);
                    }
                    WipeCaptureBuf = NULL;
                }
                HuMemDelayedFreeAllWithTag(WIPE_TAG);
            }
            break;
        case WIPE_STATE_OUT:
            switch (WipeType) {
                case WIPE_FADE:
                    WipeActiveF = WipeFadeOut(dl);
                    break;
                case WIPE_CROSS_FADE:
                    WipeActiveF = WipeCrossFadeOut(dl);
                    break;
                case WIPE_SQUARES:
                    WipeActiveF = WipeQuadsOut(dl);
                    break;
                case WIPE_SHRINK:
                    WipeActiveF = WipeShrinkScreen(dl);
                    break;
                case WIPE_CIRCLE:
                    WipeActiveF = WipeCircleOut(dl);
                    break;
                case WIPE_MASK22:
                    WipeActiveF = WipeMask22Out(dl);
                    break;
                case WIPE_MASK23:
                    WipeActiveF = WipeMask23Out(dl);
                    break;
                case WIPE_MASK24:
                    WipeActiveF = WipeMask24Out(dl);
                    break;
                case WIPE_MASK25:
                    WipeActiveF = WipeMask25Out(dl);
                    break;
                case WIPE_MASK26:
                    WipeActiveF = WipeMask26Out(dl);
                    break;
                case WIPE_MASK27:
                    WipeActiveF = WipeMask27Out(dl);
                    break;
                case WIPE_SHAPE1C:
                    WipeActiveF = WipeShapeOut(dl, 0x1C);
                    break;
                case WIPE_SHAPE20:
                    WipeActiveF = WipeShapeOut(dl, 0x20);
                    break;
                case WIPE_SHAPE21:
                    WipeActiveF = WipeShapeOut(dl, 0x21);
                    break;
                case WIPE_SHAPE22:
                    WipeActiveF = WipeShapeOut(dl, 0x22);
                    break;
                case WIPE_SHAPE1D:
                    WipeActiveF = WipeShapeOut(dl, 0x1D);
                    break;
                case WIPE_SHAPE1E:
                    WipeActiveF = WipeShapeOut(dl, 0x1E);
                    break;
                case WIPE_SHAPE1F:
                    WipeActiveF = WipeShapeOut(dl, 0x1F);
                    break;
            }
            WipeTime += 1.0f;
            break;
    }
    if (WipeActiveF == FALSE) {
        if (WipeState == WIPE_STATE_OUT) {
            WipeState = WIPE_STATE_CLOSED;
        } else {
            WipeState = WIPE_STATE_NONE;
        }
        WipeTime = 0.0f;
    }
}

// Starts uncovering the screen over `duration` frames. Type 0xFF reuses the last type. Mario Party 3: WipeCreateIn
void InitFadeIn(s16 type, s16 duration) {
    if (WipeActiveF == FALSE) {
        WipeState = WIPE_STATE_IN;
        WipeActiveF = TRUE;
        if (type != WIPE_LAST) {
            WipeType = type;
        }
        WipeDuration = duration;
        WipeTime = 0;
    }
}

// Starts covering the screen over `duration` frames. Type 0xFF reuses the last type. Mario Party 3: WipeCreateOut
void InitFadeOut(s16 type, s16 duration) {
    if (WipeActiveF == FALSE) {
        WipeState = WIPE_STATE_OUT;
        WipeActiveF = TRUE;
        if (type != WIPE_LAST) {
            WipeType = type;
        }
        WipeDuration = duration;
        WipeTime = 0;
    }
}

// Non-zero while a transition is running.
s32 WipeStatGet(void) {
    return WipeActiveF;
}

// Sets the transition color. It goes back to black after a wipe in.
void WipeColorSet(u8 r, u8 g, u8 b) {
    WipeColorR = r;
    WipeColorG = g;
    WipeColorB = b;
}

// Color fade from covered to clear.
s32 WipeFadeIn(Gfx **dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    WipeFillDraw(dl, 255.0f - WipeTime / WipeDuration * 255.0f, wipeFillGfx);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Color fade from clear to covered.
s32 WipeFadeOut(Gfx **dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    WipeFillDraw(dl, WipeTime / WipeDuration * 255.0f, wipeFillGfx);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Fills the screen with the transition color at the given alpha.
void WipeFillDraw(Gfx **dl, u8 alpha, Gfx *unused) {
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, alpha);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
}

// Fades out the saved picture of the old screen over the new one, then frees it.
s32 WipeCrossFadeIn(Gfx **dl) {
    u8 alpha;

    if (WipeCaptureBuf == NULL) {
        return 0;
    }
    if (WipeDuration == 0.0f) {
        if (WipeCaptureKeepF == FALSE) {
            HuMemMemoryFreePerm(WipeCaptureBuf);
        }
        WipeCaptureBuf = NULL;
        return 0;
    }
    alpha = 255.0f - WipeTime / WipeDuration * 255.0f;
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetCombineMode((*dl)++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 255, 255, 255, alpha);
    WipeImageDraw(dl, WipeCaptureImg);
    if (WipeTime >= WipeDuration) {
        if (WipeCaptureKeepF == FALSE) {
            HuMemMemoryFreePerm(WipeCaptureBuf);
        }
        WipeCaptureBuf = NULL;
        return 0;
    }
    return 1;
}

// Saves a picture of the current screen (first frame) and keeps showing it.
s32 WipeCrossFadeOut(Gfx **dl) {
    gSPDisplayList((*dl)++, HuWipeFillDL);
    if (WipeTime == 0.0f) {
        WipeCaptureBuf = HuMemMemoryAllocPerm(CAPTURE_SIZE);
        WipeCaptureImg = (void *)(((u32)WipeCaptureBuf + 0x3F) & ~0x3F);
        WipeScreenCapture(dl, WipeCaptureImg);
        return 1;
    }
    WipeImageDraw(dl, WipeCaptureImg);
    if (WipeTime > 1.0f) {
        return 0;
    }
    return 1;
}

// Draws the current frame into the image at `img`, in 64x16 tiles.
void WipeScreenCapture(Gfx **dl, void *img) {
    s16 y;
    s16 x;

    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, img);
    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            HuGfxLoadTile(dl, (void *)((x + y * 320) * 2 + (u32)FRAME_SEGMENT), G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 240, 0, 0, 64, 16, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x << 2, y << 2, (x + 64) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
    }
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, FRAME_SEGMENT);
}

// Draws the saved screen picture while the screen is held covered.
void WipeCaptureDraw(Gfx **dl) {
    gSPDisplayList((*dl)++, HuWipeFillDL);
    WipeImageDraw(dl, WipeCaptureImg);
}

// Draws a 320x240 16-bit image to the screen in 64x16 tiles.
void WipeImageDraw(Gfx **dl, void *img) {
    s16 y;
    s16 x;

    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            HuGfxLoadTile(dl, (u8 *)img + (x + y * 320) * 2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 240, 0, 0, 64, 16, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x << 2, y << 2, (x + 64) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
    }
}

// Shows the old picture as many small squares for 60 frames, then the new one.
s32 WipeQuadsIn(Gfx **dl) {
    WipeQuadWork *work;

    if (WipeTime == 0.0f) {
        wipeQuadWork = HuMemAllocTag(sizeof(WipeQuadWork), WIPE_TAG);
        work = wipeQuadWork;
        work->vtx = HuMemAllocTag(100 * 4 * sizeof(Vtx), WIPE_TAG);
        work->dl = HuMemAllocTag(1000 * sizeof(Gfx), WIPE_TAG);
        WipeQuadsDraw(work->dl, work->vtx);
    }
    work = wipeQuadWork;
    gSPDisplayList((*dl)++, work->dl);
    if (WipeTime >= 60.0f) {
        return 0;
    }
    return 1;
}

// Covering for the transition of squares: saves the picture that WipeQuadsIn cuts up.
s32 WipeQuadsOut(Gfx **dl) {
    return WipeCrossFadeOut(dl);
}

// Draws the picture cut into small squares in 3D.
Gfx *WipeQuadsDraw(Gfx *dl, Vtx *vtx) {
    u16 norm;
    Gfx *gfx = dl;
    s32 ofs;
    s16 x;
    s16 y;

    gSPDisplayList(gfx++, HuWipeFillDL);
    gDPSetCombineMode(gfx++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    guPerspective(&wipeQuadProjMtx[Hu3DCamBufNo], &norm, 20.0f, 320.0f / 240.0f, 80.0f, 8000.0f, 1.0f);
    guLookAt(&wipeQuadViewMtx[Hu3DCamBufNo], 0.0f, 0.0f, 3000.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    gSPPerspNormalize(gfx++, &norm);
    gSPViewport(gfx++, &WipeQuadViewport);
    gSPMatrix(gfx++, osVirtualToPhysical(&wipeQuadProjMtx[Hu3DCamBufNo]), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(&wipeQuadViewMtx[Hu3DCamBufNo]), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    for (y = 96; y >= -120; y -= 24) {
        for (x = -160; x < 160; x += 32) {
            ofs = (96 - y) * 320 + 160;
            HuGfxLoadTile(&gfx, (u8 *)WipeCaptureImg + (x + ofs) * 2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 240, 0, 0, 32, 24, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, 0, 0);
            gSPVertex(gfx++, osVirtualToPhysical(vtx), 4, 0);
            gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
            vtx->n.ob[0] = x * 10;
            vtx->n.ob[1] = y * 10;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 0x300;
            vtx->n.a = 255;
            vtx++;
            vtx->n.ob[0] = x * 10;
            vtx->n.ob[1] = y * 10 + 240;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 0;
            vtx->n.a = 255;
            vtx++;
            vtx->n.ob[0] = x * 10 + 320;
            vtx->n.ob[1] = y * 10 + 240;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0x400;
            vtx->n.tc[1] = 0;
            vtx->n.a = 255;
            vtx++;
            vtx->n.ob[0] = x * 10 + 320;
            vtx->n.ob[1] = y * 10;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0x400;
            vtx->n.tc[1] = 0x300;
            vtx->n.a = 255;
            vtx++;
        }
    }
    gSPEndDisplayList(gfx++);
    return gfx;
}

// Shrinks the frame into a spare buffer and stretches it back over the screen, so it loses detail as the wipe goes on, and darkens it a little.
s32 WipeShrinkScreen(Gfx **dl) {
    f32 scale;
    f32 inv;
    void *img;
    s16 y;
    s16 x;

    if (WipeDuration - 1.0f <= WipeTime) {
        WipeFillDraw(dl, 255, wipeFillGfx);
        return 0;
    }
    scale = 1.0f - WipeTime / WipeDuration;
    inv = 1.0f / scale;
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 0);
    gDPSetTextureFilter((*dl)++, G_TF_BILERP);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    img = currFrameBuffer;
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, SPARE_BUFFER);
    gSPDisplayList((*dl)++, WipeShrinkDL);
    gDPSetCombineMode((*dl)++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetRenderMode((*dl)++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            HuGfxLoadTile(dl, (u8 *)img + (x + y * 320) * 2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 240, 0, 0, 64, 16, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x * scale * 4.0f, y * scale * 4.0f, (x * scale + scale * 64.0f) * 4.0f,
                                (y * scale + scale * 16.0f) * 4.0f, G_TX_RENDERTILE, 0, 0, inv * 1024.0f, inv * 1024.0f);
        }
    }
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, FRAME_SEGMENT);
    img = (void *)PHYS_TO_K0(SPARE_BUFFER);
    for (y = 0; y < scale * 240.0f + 15.0f; y += 16) {
        for (x = 0; x < scale * 320.0f + 31.0f; x += 32) {
            HuGfxLoadTile(dl, (u8 *)img + (x + y * 320) * 2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 240, 0, 0, 32, 16, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x * inv * 4.0f, y * inv * 4.0f, (x + 32) * inv * 4.0f, (y + 16) * inv * 4.0f,
                                G_TX_RENDERTILE, 0, 0, scale * 1024.0f, scale * 1024.0f);
        }
    }
    gDPPipeSync((*dl)++);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 0, 0, 0, 8);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
    return 1;
}

// Opens the screen from a growing circle.
s32 WipeCircleIn(Gfx **dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(21);
    }
    WipeMaskDraw(dl, WipeTime / WipeDuration, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Closes the screen to a shrinking circle.
s32 WipeCircleOut(Gfx **dl) {
    f32 t;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(21);
    }
    t = (1.0f - WipeTime / WipeDuration) * 1.1f;
    WipeMaskDraw(dl, t, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Loads a mask picture from data file fileNo and records its size.
void *WipeMaskRead(s32 fileNo) {
    u8 *data = DataRead(fileNo);
    u8 *p = data + (data[2] << 8) + data[3];

    wipeMask.width = (p[4] << 8) + p[5];
    wipeMask.height = (p[6] << 8) + p[7];
    p = data + (p[2] << 8) + p[3];
    wipeMask.data = HuMemAllocTag(wipeMask.width * wipeMask.height, WIPE_TAG);
    bcopy(p, wipeMask.data, wipeMask.width * wipeMask.height);
    DataClose(data);
    return data;
}

// Draws the mask centered at the size given by progress (1.0 = 320 wide) and fills the area outside it.
void WipeMaskDraw(Gfx **dlPtr, f32 progress, f32 alpha) {
    Gfx **dl = dlPtr;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    f32 size;
    f32 scale;

    if (progress == 0.0f) {
        WipeFillDraw(dl, 255, wipeFillGfx);
        return;
    }
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 1);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPSetTextureFilter((*dl)++, G_TF_BILERP);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineLERP((*dl)++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
    gDPLoadTextureBlock((*dl)++, wipeMask.data, G_IM_FMT_I, G_IM_SIZ_8b, wipeMask.width,
                        wipeMask.height, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK,
                        G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, alpha * 255.0f);
    size = progress * 160.0f;
    x0 = 160.0f - size;
    y0 = 120.0f - size;
    x1 = size + 160.0f;
    y1 = size + 120.0f;
    scale = ((f32)x1 - (f32)x0) / wipeMask.width;
    gSPScisTextureRectangle((*dl)++, x0 * 4, y0 * 4, x1 * 4, y1 * 4, G_TX_RENDERTILE, 0, 0, 1.0f / scale * 1024.0f,
                            1.0f / scale * 1024.0f);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, alpha * 255.0f);
    if (y0 > 0) {
        gDPScisFillRectangle((*dl)++, 0, 0, 320, y0);
    } else {
        y0 = 0;
    }
    if (y1 < 240) {
        gDPScisFillRectangle((*dl)++, 0, y1, 320, 240);
    } else {
        y1 = 240;
    }
    if (x0 > 0) {
        gDPScisFillRectangle((*dl)++, 0, y0, x0, y1);
    }
    if (x1 < 320) {
        gDPScisFillRectangle((*dl)++, x1, y0, 320, y1);
    }
}

// Uncovers the screen through the growing shape of picture 22.
s32 WipeMask22In(Gfx **dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(22);
    }
    WipeMaskDraw(dl, (WipeTime / WipeDuration) * 2, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Covers the screen through the shrinking shape of picture 22.
s32 WipeMask22Out(Gfx **dl) {
    f32 t;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(22);
    }
    t = (1.0f - WipeTime / WipeDuration) * 2;
    WipeMaskDraw(dl, t, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Uncovers the screen through the growing shape of picture 23. In the second half, the color around it fades away.
s32 WipeMask23In(Gfx **dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(23);
    }
    scale = WipeTime / WipeDuration * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime > half) {
        alpha = 1.0f - (WipeTime - half) / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Covers the screen through the shrinking shape of picture 23. In the first half, the color around it fades in.
s32 WipeMask23Out(Gfx **dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(23);
    }
    scale = (1.0f - WipeTime / WipeDuration) * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime < half) {
        alpha = WipeTime / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Uncovers the screen through the growing shape of picture 24. In the second half, the color around it fades away.
s32 WipeMask24In(Gfx **dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(24);
    }
    scale = WipeTime / WipeDuration * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime > half) {
        alpha = 1.0f - (WipeTime - half) / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Covers the screen through the shrinking shape of picture 24. In the first half, the color around it fades in.
s32 WipeMask24Out(Gfx **dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(24);
    }
    scale = (1.0f - WipeTime / WipeDuration) * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime < half) {
        alpha = WipeTime / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Uncovers the screen through the growing shape of picture 25. In the second half, the color around it fades away.
s32 WipeMask25In(Gfx **dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(25);
    }
    scale = WipeTime / WipeDuration * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime > half) {
        alpha = 1.0f - (WipeTime - half) / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Covers the screen through the shrinking shape of picture 25. In the first half, the color around it fades in.
s32 WipeMask25Out(Gfx **dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(25);
    }
    scale = (1.0f - WipeTime / WipeDuration) * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime < half) {
        alpha = WipeTime / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Uncovers the screen through the growing shape of picture 26.
s32 WipeMask26In(Gfx **dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(26);
    }
    WipeMaskDraw(dl, (WipeTime / WipeDuration) * 2, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Covers the screen through the shrinking shape of picture 26.
s32 WipeMask26Out(Gfx **dl) {
    f32 t;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(26);
    }
    t = (1.0f - WipeTime / WipeDuration) * 2;
    WipeMaskDraw(dl, t, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Uncovers the screen through the growing shape of picture 27.
s32 WipeMask27In(Gfx **dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(27);
    }
    WipeMaskDraw(dl, (WipeTime / WipeDuration) * 2, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Covers the screen through the shrinking shape of picture 27.
s32 WipeMask27Out(Gfx **dl) {
    f32 t;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(27);
    }
    t = (1.0f - WipeTime / WipeDuration) * 2;
    WipeMaskDraw(dl, t, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Uncovers the screen through the growing shape of a picture. In the second half, the color around it fades away.
s32 WipeShapeIn(Gfx **dl, s32 dataNum) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(dataNum);
    }
    scale = WipeTime / WipeDuration * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime > half) {
        alpha = 1.0f - (WipeTime - half) / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Covers the screen through the shrinking shape of a picture. In the first half, the color around it fades in.
s32 WipeShapeOut(Gfx **dl, s32 dataNum) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(dataNum);
    }
    scale = (1.0f - WipeTime / WipeDuration) * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime < half) {
        alpha = WipeTime / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Allocates a picture buffer and adds a draw callback that copies the screen into it.
void ScreenCaptureStart(void) {
    Gfx *gfx;

    ScreenCaptureBuf = HuMemAlloc(CAPTURE_SIZE);
    gfx = ScreenCaptureDl = HuMemAlloc(CAPTURE_DL_SIZE);
    ScreenCaptureImg = (void *)(((u32)ScreenCaptureBuf + 0x3F) & ~0x3F);
    ScreenCaptureHookNo = Hu3DHookFuncCreate(0, ScreenCaptureDrawOnce, HU3D_LAYER_SCREEN);
    gSPDisplayList(gfx++, HuWipeFillDL);
    WipeScreenCapture(&gfx, ScreenCaptureImg);
    gSPEndDisplayList(gfx);
    ScreenCaptureFrames = 0;
}

// Returns 1 once the capture has run for 3 frames, and removes the capture callback.
s32 ScreenCaptureCheck(void) {
    if (ScreenCaptureFrames < 3) {
        return 0;
    }
    HuMemDelayedFree(ScreenCaptureDl);
    Hu3DModelKill(ScreenCaptureHookNo);
    return 1;
}

// Draws the saved picture half transparent behind the scene every frame.
void ScreenCaptureShow(void) {
    Gfx *gfx;

    gfx = ScreenCaptureDl = HuMemAlloc(CAPTURE_DL_SIZE);
    ScreenCaptureDrawHookNo = Hu3DHookFuncCreate(0, ScreenCaptureDraw, HU3D_LAYER_BACK);
    gSPDisplayList(gfx++, HuWipeFillDL);
    gDPSetCombineMode(gfx++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 128);
    WipeImageDraw(&gfx, ScreenCaptureImg);
    gSPEndDisplayList(gfx);
}

// Frees the saved picture and its callback.
void ScreenCaptureKill(void) {
    HuMemDelayedFree(ScreenCaptureDl);
    HuMemDelayedFree(ScreenCaptureBuf);
    Hu3DModelKill(ScreenCaptureDrawHookNo);
}

// Capture callback. Counts the frames it has run.
void ScreenCaptureDrawOnce(Gfx **gfx, s32 mtx, s32 cam) {
    gSPDisplayList((*gfx)++, ScreenCaptureDl);
    ScreenCaptureFrames++;
}

// Draw callback for the saved picture.
void ScreenCaptureDraw(Gfx **gfx, s32 mtx, s32 cam) {
    gSPDisplayList((*gfx)++, ScreenCaptureDl);
}

// Takes over the cross fade's saved picture, and stops the wipe from freeing it.
void ScreenCaptureFromWipe(void) {
    ScreenCaptureBuf = WipeCaptureBuf;
    ScreenCaptureImg = WipeCaptureImg;
    WipeCaptureKeepF = TRUE;
}

// Frees a picture taken over by ScreenCaptureFromWipe.
void ScreenCaptureFromWipeKill(void) {
    HuMemDelayedFree(ScreenCaptureDl);
    HuMemMemoryFreePerm(ScreenCaptureBuf);
    Hu3DModelKill(ScreenCaptureDrawHookNo);
    WipeCaptureKeepF = FALSE;
}
