#include "common.h"
#include "game/camera.h"
#include "game/board.h"

void func_8005E3CC_5EFCC(void);
void func_8005E4A4_5F0A4(void);
void func_8005E6E4_5F2E4(UnkBoard8* arg0);
UnkBoard8 *func_8005E5C4_5F1C4(s16 amount);

extern RectF D_800CC980_CD580;
extern UnkBoard8 *D_800E1D10_E2910;
extern u16 D_800E1D14_E2914;

void func_8005E310_5EF10(void) {
    D_800CC980_CD580.x1 = 16.0f;
    D_800CC980_CD580.y1 = 12.0f;
    D_800CC980_CD580.x2 = 304.0f;
    D_800CC980_CD580.y2 = 228.0f;
    CameraScissorSet(0, &D_800CC980_CD580);
}

void func_8005E374_5EF74(void) {
    D_800CC980_CD580.x1 = 16.0f;
    D_800CC980_CD580.y1 = 120.0f;
    D_800CC980_CD580.x2 = 304.0f;
    D_800CC980_CD580.y2 = 120.0f;
    CameraScissorSet(0, &D_800CC980_CD580);
}

void func_8005E3CC_5EFCC(void) {
    s32 i;

    D_800CC980_CD580.y1 = 12.0f;
    D_800CC980_CD580.y2 = 228.0f;
    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        D_800CC980_CD580.y1 += 12.0f;
        D_800CC980_CD580.y2 -= 12.0f;
        CameraScissorSet(0, &D_800CC980_CD580);
    }
    omDelPrcObj(NULL);
}

void func_8005E478_5F078(void) {
    omAddPrcObj(func_8005E3CC_5EFCC, 0x1002, 0, 0);
}

void func_8005E4A4_5F0A4(void) {
    s32 i;

    D_800CC980_CD580.y1 = 120.0f;
    D_800CC980_CD580.y2 = 120.0f;

    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        D_800CC980_CD580.y1 -= 12.0f;
        D_800CC980_CD580.y2 += 12.0f;
        CameraScissorSet(0, &D_800CC980_CD580);
    }

    omDelPrcObj(NULL);
}

void func_8005E544_5F144(void) {
    omAddPrcObj(func_8005E4A4_5F0A4, 0x1002, 0, 0);
}

void func_8005E570_5F170(void) {
    D_800E1D10_E2910 = NULL;
    D_800E1D14_E2914 = 0;
}

void func_8005E584_5F184(void) {
    while (D_800E1D10_E2910 != NULL) {
        func_8005E6E4_5F2E4(D_800E1D10_E2910);
    }
}

UnkBoard8 *func_8005E5C4_5F1C4(s16 amount) {
    UnkBoard8 *sprites = HuMemMemoryAllocTemp(0x10); // without the arrays for rotation, scale and position
    s32 i;

    if (sprites != NULL) {
        D_800E1D14_E2914++;
        sprites->unk_00 = D_800E1D10_E2910;
        sprites->unk_04 = NULL;
        if (D_800E1D10_E2910 != NULL) {
            D_800E1D10_E2910->unk_04 = sprites;
        }
        D_800E1D10_E2910 = sprites;
        sprites->amount = amount;
        sprites->model = HuMemMemoryAllocTemp(amount * sizeof(s16));
        for (i = 0; i < amount; i++) {
            sprites->model[i] = -1;
        }
    }
    return sprites;
}

UnkBoard8 *func_8005E688_5F288(s16 arg0, s16 arg1) {
    UnkBoard8 *temp_v0;

    temp_v0 = func_8005E5C4_5F1C4(arg0);
    if (temp_v0 != NULL) {
        temp_v0->spriteGroup = SprCreate(arg0, arg1);
    }
    return temp_v0;
}

void func_8005E6E4_5F2E4(UnkBoard8 *arg0) {
    s32 i;

    if (arg0->unk_00 != NULL) {
        arg0->unk_00->unk_04 = arg0->unk_04;
    }
    if (arg0->unk_04 != NULL) {
        arg0->unk_04->unk_00 = arg0->unk_00;
    } else {
        D_800E1D10_E2910 = arg0->unk_00;
    }
    for (i = 0; i < arg0->amount; i++) {
        if (arg0->model[i] >= 0) {
            SprAnimKill(arg0->model[i]);
        }
    }
    SprKill(arg0->spriteGroup);
    HuMemMemoryFreeTemp(arg0->model);
    HuMemMemoryFreeTemp(arg0);
    D_800E1D14_E2914 -= 1;
}
