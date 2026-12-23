#include "common.h"

typedef struct DuelObjWork {
    /* 0x000 */ Vec pos[16];
    /* 0x0C0 */ Vec vel[16];
    /* 0x180 */ s16 unk_180[16];
    /* 0x1A0 */ s16 unk_1A0[16];
    /* 0x1C0 */ s16 unk_1C0[16];
    /* 0x1E0 */ s16 unk_1E0;
    /* 0x1E2 */ s16 unk_1E2;
    /* 0x1E4 */ f32 timer[16];
    /* 0x224 */ f32 scale[16];
} DuelObjWork;

typedef struct UnkSprModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[0x20];
} UnkSprModel;

extern omObjData *D_80112638_352E98_name_50;
extern UnkSprModel *D_800F86D8_F92D8;
extern Object *D_8011275C_352FBC_name_50;

void func_80021160_21D60(s16, s32, s32);
void func_800211E8_21DE8(s16, u8);
void func_80021250_21E50(s16, s32, s32, s32);
s16 func_8003DF08_3EB08(void *);
void func_80110B1C_35137C_name_50(omObjData *);
void func_80042D38_43938(Vec *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010D360_34DBC0_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010D3F4_34DC54_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010D614_34DE74_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010E164_34E9C4_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010E478_34ECD8_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010F1A8_34FA08_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8010F79C_34FFFC_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_801100EC_35094C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_8011039C_350BFC_name_50);

void func_8011099C_3511FC_name_50(void) {
    DuelObjWork *work;
    void *data;
    s32 i;

    D_80112638_352E98_name_50 = omAddObj(500, 0, 0, -1, func_80110B1C_35137C_name_50);
    work = D_80112638_352E98_name_50->data = func_80027154_27D54(sizeof(DuelObjWork), 0x7918);
    data = DataRead(0xA0226);
    work->unk_1E0 = func_8003DF08_3EB08(data);
    HuMemMemoryFreePerm(data);
    for (i = 0; i < 16; i++) {
        work->unk_1A0[i] = func_80020EBC_21ABC((void *)-1, 0x68D, 8);
        D_800F86D8_F92D8[work->unk_1A0[i]].unk02 = work->unk_1E0;
        func_80021160_21D60(work->unk_1A0[i], 6, 0);
        work->unk_1C0[i] = D_800F86D8_F92D8[work->unk_1A0[i]].model;
        func_80021250_21E50(work->unk_1A0[i], 0xFF, 0x40, 8);
        func_800211E8_21DE8(work->unk_1A0[i], 200);
        HmfModelObjAttrSet(work->unk_1C0[i], 0x70000000, 0x70000000);
    }
    for (i = 0; i < 16; i++) {
        work->unk_180[i] = 0;
    }
    D_80112638_352E98_name_50->work[0] = 0;
    work->unk_1E2 = 0;
}

void func_80110B1C_35137C_name_50(omObjData *obj) {
    DuelObjWork *work = obj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->unk_180[i] != 0) {
            work->pos[i].x += work->vel[i].x;
            work->pos[i].y += work->vel[i].y;
            work->pos[i].z += work->vel[i].z;
            if (work->pos[i].y < 30.0f) {
                work->pos[i].y = 30.0f;
            }
            func_80029714_2A314(work->unk_1C0[i], work->pos[i].x, work->pos[i].y, work->pos[i].z);
            work->timer[i] -= 25.0f;
            if (work->timer[i] <= 0.0f) {
                work->unk_180[i] = 0;
                func_800298A4_2A4A4(work->unk_1C0[i], 4, 4);
            }
            work->scale[i] += 0.12f;
            if (work->scale[i] >= 3.0f) {
                work->scale[i] = 3.0f;
            }
            func_800297E8_2A3E8(work->unk_1C0[i], work->scale[i], work->scale[i], work->scale[i]);
        }
    }
    if (obj->work[0] == 1) {
        if (work->unk_1E2 == 0) {
            for (i = 0; i < 16; i++) {
                if (work->unk_180[i] == 0) {
                    break;
                }
            }
            if (i != 16) {
                work->unk_180[i] = 1;
                work->unk_1E2 = 1;
                work->vel[i].x = D_8011275C_352FBC_name_50->rot.x;
                work->vel[i].y = -0.8f;
                work->vel[i].z = D_8011275C_352FBC_name_50->rot.z;
                func_80042D38_43938(&work->vel[i]);
                work->vel[i].x *= 25.0f;
                work->vel[i].y *= 25.0f;
                work->vel[i].z *= 25.0f;
                work->pos[i].x = D_8011275C_352FBC_name_50->rot.x * 200.0f + D_8011275C_352FBC_name_50->coords.x;
                work->pos[i].z = D_8011275C_352FBC_name_50->rot.z * 200.0f + D_8011275C_352FBC_name_50->coords.z;
                work->pos[i].y = D_8011275C_352FBC_name_50->coords.y + 150.0f;
                work->timer[i] = 400.0f;
                work->scale[i] = 1.2f;
                func_800298A4_2A4A4(work->unk_1C0[i], 4, 0);
                func_80029714_2A314(work->unk_1C0[i], work->pos[i].x, work->pos[i].y, work->pos[i].z);
                func_800297E8_2A3E8(work->unk_1C0[i], work->scale[i], work->scale[i], work->scale[i]);
            }
        } else {
            work->unk_1E2--;
        }
    }
}

s32 func_80110E5C_3516BC_name_50(void) {
    DuelObjWork *work = D_80112638_352E98_name_50->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->unk_180[i] != 0) {
            return 1;
        }
    }
    return 0;
}

void func_80110E9C_3516FC_name_50(void) {
    DuelObjWork *work = D_80112638_352E98_name_50->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        func_8002308C_23C8C(work->unk_1A0[i]);
    }
    omDelObj(D_80112638_352E98_name_50);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_80110EFC_35175C_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_80110F10_351770_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_80110F20_351780_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/34DBC0", func_801112EC_351B4C_name_50);
