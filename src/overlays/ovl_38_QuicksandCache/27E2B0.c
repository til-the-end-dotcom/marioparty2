/*
 * Quicksand Cache: camera, end by the pause menu and the shadow below coins and bag.
 */
#include "common.h"
#include "game/object.h"
#include "game/hmfman.h"

extern s8 quicksandCache_QuitF; // is the minigame about to end
void quicksandCache_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void quicksandCache_QuitCheck(omObjData *obj);
void quicksandCache_ItemShadowDraw(omObjData *obj);

// Sets zoom, rotation and centre of the camera.
void quicksandCache_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
}

// Leaves when the minigame is stopped.
void quicksandCache_QuitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        if (quicksandCache_QuitF == 0) {
            InitFadeOut(0, 20);
            quicksandCache_QuitF = 1;
        } else if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(40);
            GMesGlyphKill();
            omOvlReturnEx(1);
        }
    }
}

/* the shadow shrinks the higher the object is */
void quicksandCache_ItemShadowDraw(omObjData *obj) {
    f32 scale = 0.4f - obj->trans.y * 0.0015f;

    Hu3DModelScaleSet(obj->model[1], scale, 0.0f, scale);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.4f, obj->trans.z);
}
