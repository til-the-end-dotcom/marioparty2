/*
 * Creates and removes objects that draw their own polygons, for the endings of overlay 50. The same as in overlay 4F.
 */
#include "common.h"
#include "types.h"
#include "PR/gbi.h"
#include "game/malloc.h"

extern Vtx *boardEnding2_DrawVtx[4][8]; /* [effect][frame buffer] */
extern Gfx *boardEnding2_DrawGfx[4][8]; // drawing lists, by effect and frame

void boardEnding2_DrawInit(void);
omObjData *boardEnding2_DrawCreate(omObjFunc init, omObjFunc update, s32 vtxCount, s32 gfxCount);
void boardEnding2_DrawKill(omObjData *obj);

// Clears the lists of drawn objects.
void boardEnding2_DrawInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        boardEnding2_DrawVtx[i][0] = NULL;
        boardEnding2_DrawGfx[i][0] = NULL;
    }
}

// Creates an object that draws its own polygons.
omObjData *boardEnding2_DrawCreate(omObjFunc init, omObjFunc update, s32 vtxCount, s32 gfxCount) {
    omObjData *obj = omAddObj(500, 1, 0, -1, update);
    s16 slot;
    s32 i;

    for (slot = 0; slot < 4; slot++) {
        if (boardEnding2_DrawGfx[slot][0] == NULL) {
            break;
        }
    }
    if (slot == 4) {
        return NULL;
    }
    obj->work[0] = 0;
    obj->work[1] = slot;
    for (i = 0; i < Hu3DBufNum; i++) {
        boardEnding2_DrawVtx[slot][i] = HuMemAllocTag(vtxCount * sizeof(Vtx), OM_OBJ_TAG);
        boardEnding2_DrawGfx[slot][i] = HuMemAllocTag(gfxCount * sizeof(Gfx), OM_OBJ_TAG);
    }
    if (init != NULL) {
        init(obj);
    }
    *obj->model = Hu3DDisplayListModelCreate(0x684, boardEnding2_DrawGfx[slot][Hu3DBufNo], 4);
    return obj;
}

// Removes such an object.
void boardEnding2_DrawKill(omObjData *obj) {
    s32 slot = obj->work[1];
    s16 i;

    Hu3DModelKill(*obj->model);
    for (i = 0; i < Hu3DBufNum; i++) {
        if (boardEnding2_DrawVtx[slot][i] != NULL) {
            HuMemFree(boardEnding2_DrawVtx[slot][i]);
            boardEnding2_DrawVtx[slot][i] = NULL;
        }
        if (boardEnding2_DrawGfx[slot][i] != NULL) {
            HuMemFree(boardEnding2_DrawGfx[slot][i]);
            boardEnding2_DrawGfx[slot][i] = NULL;
        }
    }
    omDelObj(obj);
}
