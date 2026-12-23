#include "common.h"
#include "game/board.h"
#include "game/hmfman.h"

extern s16 D_800DF3A8_DFFA8[128];
extern Object* D_800DF3A0_DFFA0;
extern u16 D_800DF3A4_DFFA4;

void func_80044204_44E04(Object *);
void func_80044288_44E88(Object* arg0);
void func_80044620_45220(omObjData* arg0);
typedef struct NameModelWork {
    /* 0x00 */ Object *unk_00;
    /* 0x04 */ f32 unk_04;
} NameModelWork;
extern u8 D_80102720_103320;
extern s16 D_80101330_101F30;
void func_800537F8_543F8(Vec *, Vec2f *);
f32 func_80051810_52410(void);
typedef struct UnkObj {
    Object *unk_00;
    f32 unk_04;
} UnkObj;
typedef struct NameObjModel {
    /* 0x00 */ s32 modelFile;
    /* 0x04 */ s32 shadowFile;
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 shadowScale;
} NameObjModel;
extern NameObjModel D_800CB160_CBD60[];
void func_80043A60_44660(omObjData *omObj);
void func_80043C64_44864(omObjData *arg0);
s16 func_80029E14_2AA14(s16);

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

void func_800433D8_43FD8(void) {
    D_800DF3A0_DFFA0 = NULL;
    D_800DF3A4_DFFA4 = 0;
    D_80101330_101F30 = 1;
    func_80043290_43E90();
}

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

Object *func_80043510_44110(u8 type, s32 *dataPtr) {
    Object *object;
    omObjData *objData;
    NameModelWork *work;
    s16 mdlIdx;
    u16 motionCnt;
    s16 i;

    motionCnt = 0;

    object = func_8004344C_4404C();
    if (object != NULL) {
        object->unk8 = type;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, func_80043A60_44660);

        mdlIdx = func_80018A98_19698(D_800CB160_CBD60[object->unk8].modelFile, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        func_80029E80_2AA80(mdlIdx, 2, 2);
        func_80029EDC_2AADC(mdlIdx, 1);
        func_800297E8_2A3E8(mdlIdx, 0.0f, 0.0f, 0.0f);
        if (func_80029E14_2AA14(mdlIdx) != 0xFF) {
            object->unk44 = func_800432C0_43EC0(func_80029E14_2AA14(mdlIdx));
        }

        work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
        objData->data = work;
        work->unk_00 = object;
        work->unk_04 = D_800CB160_CBD60[object->unk8].scale;

        for (i = 0; i < (s16)motionCnt; i++) {
            objData->motion[i] = func_800432E8_43EE8(*dataPtr++);
        }

        if (D_800CB160_CBD60[object->unk8].shadowScale > 0.0f) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, func_80043C64_44864);
            if (_CheckFlag(0xD) == 0) {
                mdlIdx = func_80018A98_19698(D_800CB160_CBD60[object->unk8].shadowFile, 0x229);
            } else {
                mdlIdx = func_80018A98_19698(D_800CB160_CBD60[object->unk8].shadowFile, 0x2A9);
            }
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            func_80029EDC_2AADC(mdlIdx, 1);
            func_800297E8_2A3E8(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = D_800CB160_CBD60[object->unk8].shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

Object *MBModelFileCreate(s32 arg0, s32 arg1, f32 arg2, f32 arg3, s32 *arg4) {
    Object *object;
    omObjData *objData;
    UnkObj *work;
    s32 *dataPtr;
    s16 mdlIdx;
    s16 motionCnt;
    s16 i;

    dataPtr = arg4;
    motionCnt = 0;

    object = func_8004344C_4404C();
    if (object != NULL) {
        object->unk8 = 0xFF;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, func_80043A60_44660);

        mdlIdx = func_80018A98_19698(arg0, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        func_80029E80_2AA80(mdlIdx, 2, 2);
        func_80029EDC_2AADC(mdlIdx, 1);
        if (func_80029E14_2AA14(mdlIdx) != 0xFF) {
            object->unk44 = func_800432C0_43EC0(func_80029E14_2AA14(mdlIdx));
        }

        work = HuMemMemoryAllocTemp(sizeof(UnkObj));
        objData->data = work;
        work->unk_00 = object;
        work->unk_04 = arg2;

        for (i = 0; i < motionCnt; i++) {
            objData->motion[i] = func_800432E8_43EE8(*dataPtr++);
        }

        if ((arg1 >= 0) && (arg3 > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, func_80043C64_44864);
            mdlIdx = func_80018A98_19698(arg1, 0x229);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            func_80029EDC_2AADC(mdlIdx, 1);

            work = HuMemMemoryAllocTemp(sizeof(UnkObj));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = arg3;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

void func_80043A60_44660(omObjData *omObj) {
    NameModelWork *work = omObj->data;
    Object *obj = work->unk_00;
    Vec2f pos;

    if (D_80102720_103320 == 0 || (obj->flags & 0x10)) {
        if (obj->velocity.z != 0.0f) {
            obj->velocity.y += obj->velocity.z;
            obj->velocity.x += obj->velocity.y;
            if (obj->velocity.x < 0.0f) {
                obj->velocity.x = 0.0f;
                obj->velocity.y = 0.0f;
                obj->velocity.z = 0.0f;
            }
        }
    }
    if (!(D_80101330_101F30 & 1) || !(obj->flags & 8)) {
        func_80044288_44E88(obj);
        return;
    }
    if (obj->flags & 2) {
        func_800537F8_543F8(&obj->coords, &pos);
        if (pos.x > 370.0f || pos.x < -50.0f || pos.y > 290.0f || pos.y < -20.0f) {
            func_80044288_44E88(obj);
            return;
        }
    }
    func_80044204_44E04(obj);
    if (!(obj->flags & 4)) {
        omObj->rot.y = func_80042BE0_437E0(&obj->rot);
    }
    omObj->trans.x = obj->coords.x;
    omObj->trans.y = obj->coords.y + obj->velocity.x;
    omObj->trans.z = obj->coords.z;
    omObj->scale.x = obj->scale.x * work->unk_04 * func_80051810_52410();
    omObj->scale.y = obj->scale.y * work->unk_04 * func_80051810_52410();
    omObj->scale.z = obj->scale.z * work->unk_04 * func_80051810_52410();
}

void func_80043C64_44864(omObjData* arg0) {
    f32 var_f20;
    Object* temp_s0;
    UnkObj* temp_s2;

    temp_s2 = (UnkObj*)arg0->data;
    temp_s0 = temp_s2->unk_00;
    var_f20 = 1.0f;
    arg0->rot.y = func_80042BE0_437E0(&temp_s0->rot);
    if (temp_s0->flags & 1) {
        var_f20 = 0.0f;
    } else {
        if (temp_s0->velocity.x != 0.0f) {
            var_f20 = 1.0f - (temp_s0->velocity.x / 700.0f);
            if (var_f20 <= 0.0f) {
                var_f20 = 0.0f;
            }
            if (var_f20 >= 1.0f) {
                var_f20 = 1.0f;
            }
        }
    }
    arg0->scale.x = var_f20 * temp_s0->scale.x * temp_s2->unk_04 * func_80051810_52410();
    arg0->scale.y = func_80051810_52410();
    arg0->scale.z = var_f20 * temp_s0->scale.z * temp_s2->unk_04 * func_80051810_52410();
    arg0->trans.x = temp_s0->coords.x;
    arg0->trans.y = temp_s0->coords.y;
    arg0->trans.z = temp_s0->coords.z;
}

void func_80043DAC_449AC(Object* arg0) {
    func_80029AFC_2A6FC(arg0->omObj1->model[0]);
    
    if (arg0->omObj2 != NULL) {
        func_80029AFC_2A6FC(arg0->omObj2->model[0]);
    }
}

void func_80043DF4_449F4(Object *object, u8 type) {
    NameModelWork *work;
    s16 mdlIdx;

    object->unk8 = type;
    func_8002C9C0_2D5C0(object->omObj1->model[0], -1);
    func_800283DC_28FDC(object->omObj1->model[0]);
    if (object->unk44 != -1) {
        func_80043334_43F34(object->unk44);
    }
    mdlIdx = func_80018A98_19698(D_800CB160_CBD60[object->unk8].modelFile, 0x6A9);
    object->omObj1->model[0] = mdlIdx;
    func_80029E80_2AA80(mdlIdx, 2, 2);
    func_80029EDC_2AADC(mdlIdx, 1);
    work = object->omObj1->data;
    work->unk_04 = D_800CB160_CBD60[object->unk8].scale;
    if (func_80029E14_2AA14(mdlIdx) != 0xFF) {
        object->unk44 = func_800432C0_43EC0(func_80029E14_2AA14(mdlIdx));
    } else {
        object->unk44 = -1;
    }
    if (object->omObj2 != NULL) {
        func_800283DC_28FDC(object->omObj2->model[0]);
        mdlIdx = func_80018A98_19698(D_800CB160_CBD60[object->unk8].shadowFile, 0x229);
        object->omObj2->model[0] = mdlIdx;
        func_80029EDC_2AADC(mdlIdx, 1);
        work = object->omObj2->data;
        work->unk_04 = D_800CB160_CBD60[object->unk8].shadowScale;
    }
}

Object *func_80043F7C_44B7C(Object *src) {
    Object *object;
    omObjData *objData;
    UnkObj *work;
    s16 mdlIdx;
    s16 i;

    object = func_8004344C_4404C();
    if (object != NULL) {
        object->unk8 = src->unk8;

        objData = object->omObj1 = omAddObj(0x4000, 1, src->omObj1->mtncnt, -1, func_80043A60_44660);

        mdlIdx = func_80027D3C_2893C(src->omObj1->model[0]);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        func_80029E80_2AA80(mdlIdx, 2, 2);
        func_80029EDC_2AADC(mdlIdx, 1);

        if (func_80029E14_2AA14(mdlIdx) != 0xFF) {
            object->unk44 = func_80043388_43F88(func_80029E14_2AA14(mdlIdx));
        }

        work = HuMemMemoryAllocTemp(sizeof(UnkObj));
        objData->data = work;
        work->unk_00 = object;
        work->unk_04 = D_800CB160_CBD60[object->unk8].scale;

        for (i = 0; i < src->omObj1->mtncnt; i++) {
            objData->motion[i] = func_80043388_43F88(src->omObj1->motion[i]);
        }

        if (D_800CB160_CBD60[object->unk8].shadowScale > 0.0f) {
            objData = object->omObj2= omAddObj(0x4000, 1, 0, -1, func_80043C64_44864);

            mdlIdx = func_80027D3C_2893C(src->omObj2->model[0]);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            func_80029EDC_2AADC(mdlIdx, 1);

            work = HuMemMemoryAllocTemp(sizeof(UnkObj));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = D_800CB160_CBD60[object->unk8].shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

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

void func_8004430C_44F0C(Object* arg0) {
    s32 i;

    if (arg0->prev != NULL) {
        arg0->prev->next = arg0->next;
    }
    if (arg0->next != NULL) {
        arg0->next->prev = arg0->prev;
    } else {
        D_800DF3A0_DFFA0 = arg0->prev;
    }
    func_8002C9C0_2D5C0(arg0->omObj1->model[0], -1);
    func_800283DC_28FDC(arg0->omObj1->model[0]);
    if (arg0->omObj2 != NULL) {
        func_800283DC_28FDC(arg0->omObj2->model[0]);
    }

    for (i = 0; i < arg0->omObj1->mtncnt; i++) {
        func_80043334_43F34(arg0->omObj1->motion[i]);
    }
    
    if (arg0->unk44 != -1) {
        func_80043334_43F34(arg0->unk44);
    }
    
    HuMemMemoryFreeTemp(arg0->omObj1->data);
    
    arg0->omObj1->data = NULL;
    omDelObj(arg0->omObj1);
    
    if (arg0->omObj2 != NULL) {
        HuMemMemoryFreeTemp(arg0->omObj2->data);
        arg0->omObj2->data = NULL;
        omDelObj(arg0->omObj2);
    }
    HuMemMemoryFreeTemp(arg0);
    D_800DF3A4_DFFA4 -= 1;
}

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

u16 func_800445B8_451B8(Object *obj) {
    s32 done = FALSE;
    s16 model = obj->omObj1->model[0];

    if (func_80029CE4_2A8E4(model) == func_80029D0C_2A90C(model)) {
        done = TRUE;
    }
    return done;
}

void func_80044620_45220(omObjData* arg0) {
    Object* temp_s1;

    temp_s1 = arg0->data;
    
    arg0->work[1]--;
    if (arg0->work[1] == 0) {
        temp_s1->rot.x = arg0->rot.x;
        temp_s1->rot.y = arg0->rot.y;
        temp_s1->rot.z = arg0->rot.z;
        arg0->data = NULL;
        omDelObj(arg0);
        return;
    }
    
    arg0->scale.y += arg0->scale.x;
    temp_s1->rot.x = func_800B83C0_B8FC0(arg0->scale.y);
    temp_s1->rot.y = 0.0f;
    temp_s1->rot.z = func_800B7890_B8490(arg0->scale.y);
}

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
