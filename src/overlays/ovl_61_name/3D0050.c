#include "common.h"
#include "types.h"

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

extern omObjData *D_80107508_3D4D58_name_61;
extern omObjData *D_801074D8_3D4D28_name_61[];
extern UnkSprModel *D_800F86D8_F92D8;
extern omObjData *D_801074F4_3D4D44_name_61;

void func_8010622C_3D3A7C_name_61(s16);
void func_80021160_21D60(s16, s32, s32);
void func_800211E8_21DE8(s16, u8);
void func_80021250_21E50(s16, s32, s32, s32);
s16 func_8003DF08_3EB08(void *);
void func_80105DEC_3D363C_name_61(omObjData *);
f32 func_80042BE0_437E0(Vec *);
void func_80056658_57258(Vec *, Vec *, Vec *);
void func_801058B0_3D3100_name_61(s32);
void func_80042D38_43938(Vec *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102800_3D0050_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102A10_3D0260_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102AC8_3D0318_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102B50_3D03A0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102BC0_3D0410_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_80107440_3D4C90_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_80107458_3D4CA8_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_80107470_3D4CC0_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_80107488_3D4CD8_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80102F74_3D07C4_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80103EA0_3D16F0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801046E0_3D1F30_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010492C_3D217C_name_61);

void func_80104A88_3D22D8_name_61(void) {
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_801074A0_3D4CF0_name_61);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_61_name/3D0050", D_801074B4_3D4D04_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80104A90_3D22E0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80104C14_3D2464_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80104DA8_3D25F8_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80104F24_3D2774_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010509C_3D28EC_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80105160_3D29B0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80105398_3D2BE8_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801053AC_3D2BFC_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010544C_3D2C9C_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801054A0_3D2CF0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010568C_3D2EDC_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80105744_3D2F94_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801057D4_3D3024_name_61);

void func_80105858_3D30A8_name_61(s32 index, s32 motion, s16 arg2, s16 arg3, s16 arg4) {
    omObjData *obj = D_801074D8_3D4D28_name_61[index];

    func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], arg2, arg3, arg4);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801058B0_3D3100_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801058F0_3D3140_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801059B0_3D3200_name_61);

s32 func_80105ABC_3D330C_name_61(s32 index, Vec *target, f32 speed) {
    Vec dir;
    Vec pos;
    Vec *rot = D_801074D8_3D4D28_name_61[index]->data;
    f32 goal;
    f32 angle;
    f32 diff;

    pos.x = D_801074D8_3D4D28_name_61[index]->trans.x;
    pos.y = D_801074D8_3D4D28_name_61[index]->trans.y;
    pos.z = D_801074D8_3D4D28_name_61[index]->trans.z;
    func_80056658_57258(&pos, target, &dir);
    goal = func_80042BE0_437E0(&dir);
    angle = func_80042BE0_437E0(rot);
    diff = goal - angle;
    if (fabs(diff) > speed) {
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff < 180.0f) {
            if (speed < diff) {
                angle += speed;
            } else {
                angle += diff;
            }
        } else {
            if (speed < 360.0f - diff) {
                angle -= speed;
            } else {
                angle -= 360.0f - diff;
            }
        }
    } else {
        angle = goal;
    }
    dir.x = func_800B83C0_B8FC0(angle);
    dir.z = func_800B7890_B8490(angle);
    *rot = dir;
    func_801058B0_3D3100_name_61(index);
    return angle == goal;
}

void func_80105C6C_3D34BC_name_61(void) {
    DuelObjWork *work;
    void *data;
    s32 i;

    D_80107508_3D4D58_name_61 = omAddObj(500, 0, 0, -1, func_80105DEC_3D363C_name_61);
    work = D_80107508_3D4D58_name_61->data = func_80027154_27D54(sizeof(DuelObjWork), 0x7918);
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
    D_80107508_3D4D58_name_61->work[0] = 0;
    work->unk_1E2 = 0;
}

void func_80105DEC_3D363C_name_61(omObjData *obj) {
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
                Vec dir;

                work->unk_180[i] = 1;
                work->unk_1E2 = 1;
                dir.x = func_800B83C0_B8FC0(D_801074D8_3D4D28_name_61[7]->rot.y);
                dir.y = 0.0f;
                dir.z = func_800B7890_B8490(D_801074D8_3D4D28_name_61[7]->rot.y);
                work->vel[i].x = dir.x;
                work->vel[i].y = -0.8f;
                work->vel[i].z = dir.z;
                func_80042D38_43938(&work->vel[i]);
                work->vel[i].x *= 25.0f;
                work->vel[i].y *= 25.0f;
                work->vel[i].z *= 25.0f;
                work->pos[i].x = D_801074D8_3D4D28_name_61[7]->trans.x + dir.x * 200.0f;
                work->pos[i].z = D_801074D8_3D4D28_name_61[7]->trans.z + dir.z * 200.0f;
                work->pos[i].y = D_801074D8_3D4D28_name_61[7]->trans.y + 150.0f;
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

s32 func_80106168_3D39B8_name_61(void) {
    DuelObjWork *work = D_80107508_3D4D58_name_61->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->unk_180[i] != 0) {
            return 1;
        }
    }
    return 0;
}

void func_801061A8_3D39F8_name_61(void) {
    DuelObjWork *work = D_80107508_3D4D58_name_61->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        func_8002308C_23C8C(work->unk_1A0[i]);
    }
    omDelObj(D_80107508_3D4D58_name_61);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106208_3D3A58_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010621C_3D3A6C_name_61);

void func_8010622C_3D3A7C_name_61(s16 arg0) {
    func_8008D5D8_8E1D8(arg0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010624C_3D3A9C_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801062B8_3D3B08_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801064A0_3D3CF0_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_8010652C_3D3D7C_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_801066B8_3D3F08_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106A04_3D4254_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106D18_3D4568_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106D54_3D45A4_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106E88_3D46D8_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106EAC_3D46FC_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106EE0_3D4730_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106F44_3D4794_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106F64_3D47B4_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80106F84_3D47D4_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80107030_3D4880_name_61);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_61_name/3D0050", func_80107054_3D48A4_name_61);
