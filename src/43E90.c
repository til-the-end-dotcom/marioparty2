#include "common.h"
#include "game/board.h"

extern s16 D_800DF3A8_DFFA8[128];
extern Object* D_800DF3A0_DFFA0;
extern u16 D_800DF3A4_DFFA4;

void func_80044204_44E04(Object *);
void func_80044288_44E88(Object* arg0);
void func_80044620_45220(omObjData* arg0);

static void func_80043290_43E90(void) {
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(D_800DF3A8_DFFA8); i++) {
        D_800DF3A8_DFFA8[i] = 0;
    }
}

static s16 func_800432C0_43EC0(s16 arg0) {
    D_800DF3A8_DFFA8[arg0]++;
    return arg0;
}

s16 func_800432E8_43EE8(s32 arg0) {
    s16 res = func_8002C8B8_2D4B8(DataRead(arg0), 8);
    D_800DF3A8_DFFA8[res]++;
    return res;
}

void func_80043334_43F34(s16 index) {
    if (D_800DF3A8_DFFA8[index] != 0) {
        if (--D_800DF3A8_DFFA8[index] == 0) {
            func_80039018_39C18(index);
        }
    }
}

static s16 func_80043388_43F88(s16 arg0) {
    if (D_800DF3A8_DFFA8[arg0] != 0){
        D_800DF3A8_DFFA8[arg0]++;
        return arg0;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/43E90", func_800433D8_43FD8);

void func_8004340C_4400C(void) {
    while (D_800DF3A0_DFFA0 != NULL) {
        func_8004430C_44F0C(D_800DF3A0_DFFA0);
    }
}

static Object *func_8004344C_4404C(void) {
    Object *temp_v0;

    temp_v0 = HuMemMemoryAllocTemp(sizeof(Object));
    if (temp_v0 != NULL) {
        D_800DF3A4_DFFA4++;
        temp_v0->prev = D_800DF3A0_DFFA0;
        temp_v0->next = NULL;
        if (D_800DF3A0_DFFA0 != NULL) {
            D_800DF3A0_DFFA0->next = temp_v0;
        }
        D_800DF3A0_DFFA0 = temp_v0;
        temp_v0->flags = 8;
        func_800B3160_B3D60(&temp_v0->coords, 0.0f, 0.0f, 0.0f);
        func_800B3160_B3D60(&temp_v0->rot, 0.0f, 0.0f, 1.0f);
        func_800B3160_B3D60(&temp_v0->scale, 1.0f, 1.0f, 1.0f);
        temp_v0->velocity.x = 0.0f;
        temp_v0->velocity.y = 0.0f;
        temp_v0->velocity.z = 0.0f;
        temp_v0->unk44 = -1;
        temp_v0->unk46 = -1;
    }
    return temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/43E90", func_80043510_44110);

INCLUDE_ASM("asm/nonmatchings/43E90", MBModelFileCreate);

INCLUDE_ASM("asm/nonmatchings/43E90", func_80043A60_44660);

INCLUDE_ASM("asm/nonmatchings/43E90", func_80043C64_44864);

void func_80043DAC_449AC(Object* arg0) {
    func_80029AFC_2A6FC(arg0->omObj1->model[0]);
    
    if (arg0->omObj2 != NULL) {
        func_80029AFC_2A6FC(arg0->omObj2->model[0]);
    }
}

INCLUDE_ASM("asm/nonmatchings/43E90", func_80043DF4_449F4);

INCLUDE_ASM("asm/nonmatchings/43E90", func_80043F7C_44B7C);

void func_80044204_44E04(Object* arg0) {
    func_800298A4_2A4A4(arg0->omObj1->model[0], 4, 0);
    if (arg0->omObj2 != NULL) {
        func_800298A4_2A4A4(arg0->omObj2->model[0], 4, 0);
    }
}

void func_80044258_44E58(Object *arg0) {
    func_80044204_44E04(arg0);
    arg0->flags |= 8;
}

void func_80044288_44E88(Object* arg0) {
    func_800298A4_2A4A4(arg0->omObj1->model[0], 4, 4);
    if (arg0->omObj2 != NULL) {
        func_800298A4_2A4A4(arg0->omObj2->model[0], 4, 4);
    }
}

void func_800442DC_44EDC(Object* arg0) {
    func_80044288_44E88(arg0);
    arg0->flags &= ~8;
}

INCLUDE_ASM("asm/nonmatchings/43E90", func_8004430C_44F0C);

//return 1 if object is found in linked list, 0 if we step the whole linked list and never find it
//unused
s32 func_8004445C_4505C(Object* arg0) {
    Object* var_v0;

    var_v0 = D_800DF3A0_DFFA0;
    
    while (var_v0 != NULL) {
        if (var_v0 == arg0) {
            return 1;
        }
        var_v0 = var_v0->prev;       
    }
    
    return 0;
}

void func_80044494_45094(Object *arg0, s16 arg1, u16 arg2) {
    u16 var_v1;

    if (arg1 == -1) {
        var_v1 = arg0->unk44;
        arg0->unk46 = arg1;
    } else {
        var_v1 = arg0->omObj1->motion[arg1];
        arg0->unk46 = arg1;
    }
    func_8002C9C0_2D5C0(arg0->omObj1->model[0], var_v1);
    func_80029E80_2AA80(arg0->omObj1->model[0], -1, arg2);
}

void func_80044530_45130(Object* arg0, s16 arg1, s32 arg2, s32 arg3, u16 arg4) {
    s16 var;
    
    if (arg1 == -1) {
        var = arg0->unk44;
        arg0->unk46 = arg1;
    } else {
        var = arg0->omObj1->motion[arg1];
        arg0->unk46 = arg1;
    }
    func_80029BF0_2A7F0(arg0->omObj1->model[0], var, arg2, arg3, arg4);
}

INCLUDE_ASM("asm/nonmatchings/43E90", func_800445B8_451B8);

INCLUDE_ASM("asm/nonmatchings/43E90", func_80044620_45220);

omObjData* func_800446B4_452B4(Object* arg0, Vec* arg1, s32 arg2) {
    Vec sp18;
    f32 var_f20;
    f32 var_f4;
    omObjData* temp_v0;

    func_80056658_57258(&arg0->coords, arg1, &sp18);
    temp_v0 = omAddObj(0x1000, 0, 0, -1, func_80044620_45220);
    temp_v0->work[1] = arg2;
    temp_v0->rot.x = sp18.x;
    temp_v0->rot.y = sp18.y;
    temp_v0->rot.z = sp18.z;
    var_f20 = func_80042BE0_437E0(&arg0->rot);
    var_f4 = func_80042BE0_437E0(&sp18);
    if ((var_f4 < var_f20)) {
        if ((var_f20 - var_f4) >= 180.0f) {
            var_f4 += 360.0f;
        }
    } else if ((var_f4 - var_f20 ) >= 180.0f) {
        var_f20 += 360.0f;
    }
    temp_v0->scale.y = var_f20;
    temp_v0->scale.x = (var_f4 - var_f20) / (f32) arg2;
    temp_v0->data = arg0;
    return temp_v0;
}
