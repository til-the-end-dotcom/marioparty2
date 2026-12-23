#include "common.h"
#include "game/mgmode.h"
#include "types.h"

typedef struct ItemSlotEntry {
    /* 0x00 */ s16 obj;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
} ItemSlotEntry;

s32 func_80109840_331200_name_4E(u32 seed);
s16 func_8010AB58_332518_name_4E(void);
void func_8010C5F4_333FB4_name_4E(s32*);
void func_80025830_26430(f32 (*)[4], f32, f32, f32);
void func_80025884_26484(f32 (*)[4], f32, f32, f32);
void func_80025BA4_267A4(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);

extern s32 D_8010D79C_33515C_name_4E;
extern s16 D_8010DC78_335638_name_4E;
extern u16 D_8010DC84_335644_name_4E;
extern u16 D_8010DC86_335646_name_4E;
extern s16 D_8010DC8A_33564A_name_4E;
extern MgmodePair *D_8010DC80_335640_name_4E;
extern s16 D_8010DC88_335648_name_4E;
extern u32 D_800FDC6C_FE86C;
extern u32 D_8010D7A0_335160_name_4E;
extern ItemSlotEntry D_8010DC30_3355F0_name_4E[6];
extern omObjData *D_8010DC6C_33562C_name_4E;
extern s16 D_8010DC7A_33563A_name_4E;
extern s16 D_8010DC7E_33563E_name_4E;
extern s16 D_8010DC7C_33563C_name_4E;
extern u8 D_8010DC77_335637_name_4E;
extern u8 D_8010D77C_33513C_name_4E[];
extern s16 D_8010D784_335144_name_4E[];
void func_8010C708_3340C8_name_4E(ModelPose *, s16, s16);
extern s16 D_8010E154_335B14_name_4E;
extern s16 D_8010E5F0_335FB0_name_4E;
void func_8010C4AC_333E6C_name_4E(void);
extern s16 D_8010DC92_335652_name_4E[];
extern s16 D_8010DCB0_335670_name_4E[];
extern s8 D_800FD3E8_FDFE8[8][5]; // last five minigames of each type
extern s8 D_800F950A_FA10A[8];

s32 func_80109840_331200_name_4E(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= osGetCount();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

void func_80109914_3312D4_name_4E(void) {
    D_8010D79C_33515C_name_4E = func_80109840_331200_name_4E(D_8010D79C_33515C_name_4E);
}

u32 func_8010993C_3312FC_name_4E(u32 arg0) {
    s32 temp_v0;

    temp_v0 = func_80109840_331200_name_4E(D_8010D79C_33515C_name_4E);
    D_8010D79C_33515C_name_4E = temp_v0;
    return (u32)temp_v0 % arg0;
}

void func_80109988_331348_name_4E(void) {
    if (D_800FDC6C_FE86C >= (D_8010D7A0_335160_name_4E + 4)) {
        func_8007959C_7A19C(0x324);
        D_8010D7A0_335160_name_4E = D_800FDC6C_FE86C;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_801099D4_331394_name_4E);

void func_8010A244_331C04_name_4E(void) {
    s32 type;
    s32 i;

    for (type = 0; type < 8; type++) {
        for (i = 0; i < 5; i++) {
            D_800FD3E8_FDFE8[type][i] = -1;
        }
        D_800F950A_FA10A[type] = 0;
    }
}

void func_8010A2A0_331C60_name_4E(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_8010DC30_3355F0_name_4E); i++) {
        D_8010DC30_3355F0_name_4E[i].obj = -1;
    }

    D_8010DC6C_33562C_name_4E = NULL;
    D_8010DC7A_33563A_name_4E = -1;
    D_8010DC78_335638_name_4E = -1;
    D_8010DC7E_33563E_name_4E = -1;
    D_8010DC7C_33563C_name_4E = -1;
}

void func_8010A300_331CC0_name_4E(void) {
    ItemSlotEntry *entry;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_8010DC30_3355F0_name_4E); i++) {
        entry = &D_8010DC30_3355F0_name_4E[i];
        if (entry->obj != -1) {
            func_8008CCA8_8D8A8(entry->obj);
            entry->obj = -1;
        }
    }

    if (D_8010DC6C_33562C_name_4E != NULL) {
        omDelObj(D_8010DC6C_33562C_name_4E);
        D_8010DC6C_33562C_name_4E = NULL;
    }

    if (D_8010DC78_335638_name_4E != -1) {
        SprKill(D_8010DC78_335638_name_4E);
        D_8010DC78_335638_name_4E = -1;
    }

    if (D_8010DC7A_33563A_name_4E != -1) {
        SprAnimKill(D_8010DC7A_33563A_name_4E);
        D_8010DC7A_33563A_name_4E = -1;
    }

    if (D_8010DC7C_33563C_name_4E != -1) {
        SprKill(D_8010DC7C_33563C_name_4E);
        D_8010DC7C_33563C_name_4E = -1;
    }

    if (D_8010DC7E_33563E_name_4E != -1) {
        SprAnimKill(D_8010DC7E_33563E_name_4E);
        D_8010DC7E_33563E_name_4E = -1;
    }
}

void func_8010A438_331DF8_name_4E(s32 arg0) {
    void *data;

    if (D_8010DC78_335638_name_4E == -1) {
        D_8010DC78_335638_name_4E = SprCreate(1, 5);
        data = DataRead(0xA0165);
        D_8010DC7A_33563A_name_4E = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(D_8010DC78_335638_name_4E, 0, D_8010DC7A_33563A_name_4E, 0);
        SprPrioSet(D_8010DC78_335638_name_4E, 0, 0x3000);
        SprAttrSet(D_8010DC78_335638_name_4E, 0, 0x1000);
        SprPosSet(D_8010DC78_335638_name_4E, 0, 160, D_8010D77C_33513C_name_4E[D_8010DC77_335637_name_4E] + D_8010DC30_3355F0_name_4E[0].y);
        if (arg0 != 0 && !(rand8() & 1)) {
            func_80082450_83050(D_8010DC78_335638_name_4E, 0, 0xAD, 0x71, 0xFE);
        } else {
            func_80082450_83050(D_8010DC78_335638_name_4E, 0, 0x35, 0x9D, 0xE6);
        }
    }
}

void func_8010A588_331F48_name_4E(void) {
    void *data;

    if (D_8010DC7C_33563C_name_4E == -1) {
        D_8010DC7C_33563C_name_4E = SprCreate(1, 5);
        data = DataRead(0xA001B);
        D_8010DC7E_33563E_name_4E = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(D_8010DC7C_33563C_name_4E, 0, D_8010DC7E_33563E_name_4E, 0);
        SprPrioSet(D_8010DC7C_33563C_name_4E, 0, 1);
        SprAttrSet(D_8010DC7C_33563C_name_4E, 0, 0x1000);
        SprPosSet(D_8010DC7C_33563C_name_4E, 0, 50, D_8010D784_335144_name_4E[D_8010DC77_335637_name_4E]);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010A660_332020_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010AB48_332508_name_4E);

s16 func_8010AB58_332518_name_4E(void) {
    return D_8010DC78_335638_name_4E;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010AB64_332524_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010ADE0_3327A0_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010B480_332E40_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010B528_332EE8_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010BCB8_333678_name_4E);

void func_8010C218_333BD8_name_4E(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    D_8010E154_335B14_name_4E = 0;
    D_8010E5F0_335FB0_name_4E = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(0x900F8), 0, 1);
    func_8001A788_1B388(D_8010E5F0_335FB0_name_4E, 0x4800);
    espPosSet(D_8010E5F0_335FB0_name_4E, 160, 120);
    espDispOff(D_8010E5F0_335FB0_name_4E);
    D_8010DC84_335644_name_4E = 160;
    D_8010DC86_335646_name_4E = 120;
    D_8010DC88_335648_name_4E = 10;
    omAddPrcObj(func_8010C4AC_333E6C_name_4E, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (D_8010E154_335B14_name_4E != 0) {
            if (prev != D_8010DC8A_33564A_name_4E && D_8010DC8A_33564A_name_4E != -1) {
                x0 = D_8010DC84_335644_name_4E;
                y0 = D_8010DC86_335646_name_4E;
                dx = D_8010DC80_335640_name_4E[D_8010DC8A_33564A_name_4E].unk00 - D_8010DC84_335644_name_4E;
                dy = D_8010DC80_335640_name_4E[D_8010DC8A_33564A_name_4E].unk02 - D_8010DC86_335646_name_4E;
                for (i = 1; i <= D_8010DC88_335648_name_4E; i++) {
                    s = func_800B83C0_B8FC0(90.0f / D_8010DC88_335648_name_4E * i);
                    D_8010DC84_335644_name_4E = (s16)(x0 + dx * s);
                    D_8010DC86_335646_name_4E = (s16)(y0 + dy * s);
                    espPosSet(D_8010E5F0_335FB0_name_4E, D_8010DC84_335644_name_4E, D_8010DC86_335646_name_4E);
                    HuPrcVSleep();
                }
                prev = D_8010DC8A_33564A_name_4E;
            }
        } else {
            prev = D_8010DC8A_33564A_name_4E;
        }
        espPosSet(D_8010E5F0_335FB0_name_4E, D_8010DC84_335644_name_4E, D_8010DC86_335646_name_4E);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C4AC_333E6C_name_4E);

void func_8010C5BC_333F7C_name_4E(s16 index) {
    D_8010DC84_335644_name_4E = D_8010DC80_335640_name_4E[index].unk00;
    D_8010DC86_335646_name_4E = D_8010DC80_335640_name_4E[index].unk02;
    D_8010DC8A_33564A_name_4E = index;
}

/* Set pointer to swapchain task's ucode addresses */
void func_8010C5F4_333FB4_name_4E(s32 *uCodeAdresses) {
    D_8010DC80_335640_name_4E = uCodeAdresses;
}

void func_8010C600_333FC0_name_4E(s16 arg0) {
    D_8010DC88_335648_name_4E = arg0;
}

void func_8010C60C_333FCC_name_4E(s16 arg0) {
    D_8010DC8A_33564A_name_4E = arg0;
}

void func_8010C618_333FD8_name_4E(ModelPose *poses) {
    ModelPose *pose = poses;
    s16 model;
    s16 i;

    for (i = 0; pose->file != -1; pose++, i++) {
        model = func_80018A98_19698(pose->file, pose->attr);
        D_8010DC92_335652_name_4E[i] = model;
        func_8010C708_3340C8_name_4E(poses, i, model);
        D_8010DCB0_335670_name_4E[i] = func_80029E14_2AA14(model);
        if (D_8010DCB0_335670_name_4E[i] != -1) {
            func_80029E80_2AA80(model, -1, pose->motAttr);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C708_3340C8_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C7AC_33416C_name_4E);

void func_8010C86C_33422C_name_4E(s16 mdl, Vec *out, f32 (*hook)[4]) {
    f32 mtx[4][4];
    f32 res[4][4];
    HmfModel *m;

    m = &D_800FC834_FD434[mdl];
    func_800B1F50_B2B50(mtx, m->pos.x, m->pos.y, m->pos.z);
    func_80025884_26484(mtx, m->rot.x, m->rot.y, m->rot.z);
    func_80025830_26430(mtx, m->scale.x, m->scale.y, m->scale.z);
    func_80025BA4_267A4(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C96C_33432C_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010C9AC_33436C_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010CCB4_334674_name_4E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4E_name/331200", func_8010CF6C_33492C_name_4E);
