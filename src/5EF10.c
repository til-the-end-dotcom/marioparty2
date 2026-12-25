/*
 * Board: opening and closing the view with the scissor box, and lists of sprite sets that are freed
 * together.
 */
#include "common.h"
#include "game/camera.h"
#include "game/board.h"

extern RectF mbScissorRect;
extern MBSprSet *mbSprSetHead;
extern u16 mbSprSetNum;

void sMBScissorWipeOutProc(void);
void sMBScissorWipeInProc(void);
MBSprSet *sMBSprSetAlloc(s16 amount);

// Show the whole board view.
void MBScissorFullSet(void) {
    mbScissorRect.x1 = 16.0f;
    mbScissorRect.y1 = 12.0f;
    mbScissorRect.x2 = 304.0f;
    mbScissorRect.y2 = 228.0f;
    CameraScissorSet(0, &mbScissorRect);
}

// Shrinks the view to nothing, hiding the board.
void MBScissorClosedSet(void) {
    mbScissorRect.x1 = 16.0f;
    mbScissorRect.y1 = 120.0f;
    mbScissorRect.x2 = 304.0f;
    mbScissorRect.y2 = 120.0f;
    CameraScissorSet(0, &mbScissorRect);
}

// Move the top and bottom edges together over 9 frames until nothing is visible.
void sMBScissorWipeOutProc(void) {
    s32 i;

    mbScissorRect.y1 = 12.0f;
    mbScissorRect.y2 = 228.0f;
    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        mbScissorRect.y1 += 12.0f;
        mbScissorRect.y2 -= 12.0f;
        CameraScissorSet(0, &mbScissorRect);
    }
    omDelPrcObj(NULL);
}

// Start the process that does the scissor wipe out.
Process *MBScissorWipeOut(void) {
    return omAddPrcObj(sMBScissorWipeOutProc, 0x1002, 0, 0);
}

// Move the top and bottom edges apart over 9 frames until the whole view is visible.
void sMBScissorWipeInProc(void) {
    s32 i;

    mbScissorRect.y1 = 120.0f;
    mbScissorRect.y2 = 120.0f;

    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        mbScissorRect.y1 -= 12.0f;
        mbScissorRect.y2 += 12.0f;
        CameraScissorSet(0, &mbScissorRect);
    }
    omDelPrcObj(NULL);
}

// Start the process that does the scissor wipe in.
Process *MBScissorWipeIn(void) {
    return omAddPrcObj(sMBScissorWipeInProc, 0x1002, 0, 0);
}

// Forget all sets.
void MBSprSetInit(void) {
    mbSprSetHead = NULL;
    mbSprSetNum = 0;
}

// Remove every set.
void MBSprSetCloseAll(void) {
    while (mbSprSetHead != NULL) {
        MBSprSetKill(mbSprSetHead);
    }
}

// Allocate a set for this many members and link it into the list.
MBSprSet *sMBSprSetAlloc(s16 amount) {
    MBSprSet *sprites = HuMemMemoryAllocTemp(sizeof(MBSprSet));
    s32 i;

    if (sprites != NULL) {
        mbSprSetNum++;
        sprites->prev = mbSprSetHead;
        sprites->next = NULL;
        if (mbSprSetHead != NULL) {
            mbSprSetHead->next = sprites;
        }
        mbSprSetHead = sprites;
        sprites->amount = amount;
        sprites->model = HuMemMemoryAllocTemp(amount * sizeof(s16));
        for (i = 0; i < amount; i++) {
            sprites->model[i] = -1;
        }
    }
    return sprites;
}

// Make a set with a new sprite group of memberNum members.
MBSprSet *MBSprSetCreate(s16 memberNum, s16 type) {
    MBSprSet *set;

    set = sMBSprSetAlloc(memberNum);
    if (set != NULL) {
        set->spriteGroup = SprCreate(memberNum, type);
    }
    return set;
}

// Unlink a set and free its sprites, group and memory.
void MBSprSetKill(MBSprSet *set) {
    s32 i;

    if (set->prev != NULL) {
        set->prev->next = set->next;
    }
    if (set->next != NULL) {
        set->next->prev = set->prev;
    } else {
        mbSprSetHead = set->prev;
    }
    for (i = 0; i < set->amount; i++) {
        if (set->model[i] >= 0) {
            SprAnimKill(set->model[i]);
        }
    }
    SprKill(set->spriteGroup);
    HuMemMemoryFreeTemp(set->model);
    HuMemMemoryFreeTemp(set);
    mbSprSetNum -= 1;
}
