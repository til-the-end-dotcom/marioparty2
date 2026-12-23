#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "engine/input.h"
#include "engine/mallocblock.h"

typedef struct HorseWork {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 type;
    /* 0x04 */ s8 player;
    /* 0x05 */ s8 pace;
    /* 0x06 */ s8 unk06;
    /* 0x07 */ s8 rank;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 accel;
    /* 0x14 */ f32 maxSpeed;
    /* 0x18 */ f32 cursorY;
    /* 0x1C */ f32 noseX;
    /* 0x20 */ s16 alpha;
    /* 0x22 */ s16 motion;
    /* 0x24 */ s32 value;
    /* 0x28 */ s32 landTimer;
    /* 0x2C */ s32 unk2C[2];
    /* 0x34 */ f32 base;
    /* 0x38 */ f32 angle;
    /* 0x3C */ f32 baseRot;
    /* 0x40 */ f32 oldZ;
    /* 0x44 */ s8 stop;
    /* 0x45 */ s8 lock;
    /* 0x46 */ s16 motionStep;
    /* 0x48 */ s32 step;
    /* 0x4C */ s32 timer;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 startStep;
    /* 0x58 */ s32 unk58[4];
} HorseWork; // sizeof 0x68

typedef struct CursorWork {
    /* 0x00 */ omObjData *horse;
    /* 0x04 */ s16 player;
    /* 0x06 */ s16 port;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 select;
    /* 0x0C */ s16 comLevel;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s32 step;
    /* 0x14 */ s32 alpha;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk1C[5];
} CursorWork; // sizeof 0x30

typedef void (*HorseFunc)(omObjData *, HorseWork *);

typedef void (*CursorFunc)(omObjData *, CursorWork *);

typedef struct HorseSetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ Vec shadowScale;
    /* 0x1C */ f32 cursorY;
    /* 0x20 */ s32 file;
    /* 0x24 */ s32 shadowFile;
    /* 0x28 */ s32 attr;
} HorseSetup; // sizeof 0x2C

typedef struct HorseMotion {
    /* 0x00 */ s32 file;
    /* 0x04 */ HorseFunc func;
    /* 0x08 */ s16 length;
    /* 0x0A */ s16 loop;
    /* 0x0C */ s16 unused;
    /* 0x10 */ f32 speed;
} HorseMotion; // sizeof 0x14

typedef struct RaceWork {
    /* 0x00 */ omObjData **horse;
    /* 0x04 */ omObjData **cursor;
    /* 0x08 */ omObjData *main;
    /* 0x0C */ s8 order[4];
    /* 0x10 */ s8 pick[4];
    /* 0x14 */ s8 turn;
    /* 0x15 */ s8 goalNum;
    /* 0x16 */ s16 time;
    /* 0x18 */ s16 photo;
    /* 0x1A */ s16 paused;
    /* 0x1C */ s8 zone[4];
    /* 0x20 */ s8 oldZone[4];
    /* 0x24 */ s32 step;
    /* 0x28 */ s32 timer;
    /* 0x2C */ f32 cameraX;
} RaceWork;

typedef struct RaceSave {
    /* 0x000 */ u16 saved;
    /* 0x002 */ u16 frame;
    /* 0x004 */ u16 photoFrame[4];
    /* 0x00C */ u16 photoNum;
    /* 0x00E */ s16 seed;
    /* 0x010 */ s16 cursorUnk0E[4];
    /* 0x018 */ s8 zone[4];
    /* 0x01C */ HorseWork work[4];
    /* 0x1BC */ f32 motionTime[4];
    /* 0x1CC */ f32 y[4];
    /* 0x1DC */ s32 unk1DC;
    /* 0x1E0 */ s16 zoneDone[9];
} RaceSave;

#define ABS(x) (((x) < 0.0f) ? -(x) : (x))

#define MODEL(id) D_800FC834_FD434[id]

#define HORSE_WORK(no) ((HorseWork *)D_8010AC20_12E400_DayAtTheRaces.horse[no]->data)

#define CURSOR_WORK(no) ((CursorWork *)D_8010AC20_12E400_DayAtTheRaces.cursor[no]->data)

#define ADD_ANGLE(value, speed) \
    (value) += (speed); \
    if ((value) > 360.0f) { \
        (value) -= 360.0f; \
    }

#define UPDATE_SHADOW(obj, work, scale) \
    func_800B3240_B3E40(&scale, 0.85f - (obj)->trans.y / 50.0f * 0.15f, &D_8010A538_12DD18_DayAtTheRaces[(work)->type].shadowScale); \
    func_800297E8_2A3E8((obj)->model[1], scale.x, scale.y, scale.z)

#define SET_CURSOR_POS(obj, horse, offsetX, offsetZ) \
    omSetTra(obj, (horse)->trans.x + (offsetX), (horse)->trans.y + ((HorseWork *)(horse)->data)->cursorY, (horse)->trans.z - (offsetZ))

#define SET_MODE(obj, value) ((HorseWork *)(obj)->data)->mode = (value)

#define GET_MODE(obj) (((HorseWork *)(obj)->data)->mode)

void func_801058B4_129094_DayAtTheRaces(void);

extern s32 D_8010A4C0_12DCA0_DayAtTheRaces[];
extern s16 D_8010A4D8_12DCB8_DayAtTheRaces[];
extern u8 D_8010A4E0_12DCC0_DayAtTheRaces[][8];
extern f32 D_8010A500_12DCE0_DayAtTheRaces[];
extern s16 D_8010A524_12DD04_DayAtTheRaces[];
extern HorseSetup D_8010A538_12DD18_DayAtTheRaces[];
extern f32 D_8010A5E8_12DDC8_DayAtTheRaces[][5];
extern HorseMotion D_8010A638_12DE18_DayAtTheRaces[][9];
extern HorseFunc D_8010A908_12E0E8_DayAtTheRaces[];
extern HorseFunc D_8010A918_12E0F8_DayAtTheRaces[];
extern CursorFunc D_8010A930_12E110_DayAtTheRaces[];
extern s32 D_8010A948_12E128_DayAtTheRaces[];
extern void (*D_8010A958_12E138_DayAtTheRaces[])(void);
extern char D_8010A9FC_12E1DC_DayAtTheRaces[];
extern Vec D_8010AA08_12E1E8_DayAtTheRaces;
extern Vec D_8010AA14_12E1F4_DayAtTheRaces;
extern s32 D_8010AA20_12E200_DayAtTheRaces;
extern s16 D_8010AA24_12E204_DayAtTheRaces;
extern s16 D_8010AA28_12E208_DayAtTheRaces[];
extern s16 D_8010AA2A_12E20A_DayAtTheRaces[];
extern Vec D_8010AA2C_12E20C_DayAtTheRaces;
extern Vec D_8010AA38_12E218_DayAtTheRaces;
extern omObjFunc D_8010AA44_12E224_DayAtTheRaces[];
extern RaceWork D_8010AC20_12E400_DayAtTheRaces;
extern RaceSave D_8010AC50_12E430_DayAtTheRaces;
extern s32 D_8010AE48_12E628_DayAtTheRaces[];
extern s32 D_8010AE58_12E638_DayAtTheRaces[];
void func_80076BD0_777D0(u16 group, u16 num);
omObjData **func_80076D80_77980(s16 group);
omObjData *func_80076D98_77998(s16 group, u16 no);
u16 func_80018A64_19664(s32 file, s32 attr);
f32 func_8002CA14_2D614(s16 motion);
s16 func_800797DC_7A3DC(s16 seNo, s16 player);
s32 func_80059FD0_5ABD0(s32 player);
void func_80103728_126F08_DayAtTheRaces(void);
void func_80103748_126F28_DayAtTheRaces(void);
void func_80103768_126F48_DayAtTheRaces(void);
void func_80103788_126F68_DayAtTheRaces(void);
void func_80103D5C_12753C_DayAtTheRaces(void);
void func_80103EC4_1276A4_DayAtTheRaces(s32 stop);
void func_80107894_12B074_DayAtTheRaces(void);
void func_80109AFC_12D2DC_DayAtTheRaces(s32 seed);
s32 func_80109B20_12D300_DayAtTheRaces(void);
s32 func_80109B2C_12D30C_DayAtTheRaces(s32 range);
u16 func_80109BE0_12D3C0_DayAtTheRaces(s32 no);
void func_80109C5C_12D43C_DayAtTheRaces(s32 no, Vec *center);
void func_80109C98_12D478_DayAtTheRaces(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect);
void func_80109D40_12D520_DayAtTheRaces(s32 no, void *anim);
s32 func_80109D7C_12D55C_DayAtTheRaces(s32 no);
u8 func_80109DA0_12D580_DayAtTheRaces(void);
void func_80109DAC_12D58C_DayAtTheRaces(u8 mode);
u16 func_80109DD8_12D5B8_DayAtTheRaces(void);
void func_80109DFC_12D5DC_DayAtTheRaces(s16 no, s16 result);

void func_80103FF0_1277D0_DayAtTheRaces(omObjData *obj, s32 no, f32 y, f32 rotY, f32 scale, f32 time) {
    s16 model = obj->model[no];
    HmfModelData_Unk64_Unk98_Struct *anim;

    if (func_80029CE4_2A8E4(model) >= func_80029D0C_2A90C(model)) {
        anim = MODEL(model).hmf->unk98;
        if (anim != NULL) {
            anim->unk08 = time;
        }
        func_80029C74_2A874(model, time);
    }
    func_800298A4_2A4A4(model, 4, 0);
    func_80029714_2A314(model, obj->trans.x, y, obj->trans.z);
    func_8002979C_2A39C(model, 0.0f, rotY, 0.0f);
    func_800297E8_2A3E8(model, scale, scale, scale);
}

void func_80104128_127908_DayAtTheRaces(omObjData *obj) {
    s16 model;
    s32 i;

    for (i = 2; i < 4; i++) {
        model = obj->model[i];
        if (func_80029CE4_2A8E4(model) >= func_80029D0C_2A90C(model)) {
            func_800298A4_2A4A4(model, 4, 4);
        }
    }
}

void func_801041B8_127998_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    switch (work->motionStep) {
        case 0:
            work->base = obj->trans.z;
            work->angle = 0.0f;
            work->baseRot = obj->rot.y;
            work->value = (func_80109DA0_12D580_DayAtTheRaces() == 2) ? func_8007959C_7A19C(0x168) : -1;
            work->motionStep++;
            break;
        case 1:
            ADD_ANGLE(work->angle, 15.0f);
            work->oldZ = obj->trans.z;
            obj->trans.z = func_800B83C0_B8FC0(work->angle) * 10.0f + work->base;
            obj->rot.y = func_800B75A8_B81A8(work->speed, obj->trans.z - work->oldZ);
            break;
        case 200:
            if (work->value != -1) {
                func_80079848_7A448((s16)work->value);
            }
            obj->trans.z = work->base;
            obj->rot.y = work->baseRot;
            break;
    }
}

void func_8010430C_127AEC_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    if (work->motionStep == 0 && func_80109DA0_12D580_DayAtTheRaces() == 2) {
        func_8007959C_7A19C(0x167);
        work->motionStep++;
    }
}

void func_80104364_127B44_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    if (work->alpha < 255) {
        work->alpha += 16;
    }
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    func_8002D0A0_2DCA0(obj->model[0], work->alpha);
}

void func_801043B4_127B94_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    if (work->alpha < 0x84) {
        work->value = 2;
    } else if (work->alpha >= 0xFB) {
        work->value = -2;
    }
    work->alpha += work->value;
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    func_8002D0A0_2DCA0(obj->model[0], work->alpha);
}

void func_80104424_127C04_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    if (work->alpha < 0x84) {
        work->value = 16;
    } else if (work->alpha >= 0xFB) {
        work->value = -16;
    }
    work->alpha += work->value;
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    func_8002D0A0_2DCA0(obj->model[0], work->alpha);
}

void func_80104494_127C74_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    func_80104364_127B44_DayAtTheRaces(obj, work);
    switch (work->motionStep) {
        case 0:
            work->base = obj->trans.y;
            work->angle = 0.0f;
            work->motionStep++;
            break;
        case 1:
            ADD_ANGLE(work->angle, 10.0f);
            obj->trans.y = func_800B83C0_B8FC0(work->angle) * 15.0f + work->base;
            obj->rot.z = func_800B83C0_B8FC0(work->angle) * 10.0f - 5.0f;
            break;
        case 200:
            obj->trans.y = work->base;
            obj->rot.z = 0.0f;
            break;
    }
}

void func_801045B4_127D94_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    switch (work->motionStep) {
        case 0:
            work->value = 0;
            work->base = 0.0f;
            work->stop = 1;
            work->lock = 1;
            work->motionStep++;
            obj->rot.z = 0.0f;
            break;
        case 1:
            work->alpha -= 15;
            if (work->alpha < 0) {
                work->alpha = 0;
                work->motionStep++;
            }
            work->base += 8.0f;
            func_8002D0A0_2DCA0(obj->model[0], work->alpha);
            break;
        case 2:
            work->x += work->base;
            obj->trans.x = work->x;
            if (func_80109DA0_12D580_DayAtTheRaces() == 2) {
                func_8007959C_7A19C(0x169);
            }
            work->motionStep++;
            break;
        case 3:
            work->alpha += 15;
            if (work->alpha >= 256) {
                work->alpha = 255;
                work->stop = 0;
                work->lock = 0;
                work->motionStep++;
            }
            func_8002D0A0_2DCA0(obj->model[0], work->alpha);
            break;
        case 4:
            if (work->value++ >= 16) {
                work->motionStep = 0;
            }
            break;
        case 200:
            work->alpha = 255;
            work->stop = 0;
            work->lock = 0;
            func_8002D0A0_2DCA0(obj->model[0], work->alpha);
            break;
    }
}

void func_80104744_127F24_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    work->stop = 1;
}

void func_80104750_127F30_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    Vec scale;

    switch (work->motionStep) {
        case 0:
            work->landTimer = 0;
            work->value = 0;
            work->base = 0.0f;
            work->angle = -90.0f;
            work->lock = 1;
            work->stop = 1;
            work->motionStep++;
            obj->rot.z = 0.0f;
            break;
        case 1:
            obj->trans.y += 1.8f;
            if (obj->trans.y > 50.0f) {
                work->motionStep++;
            }
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 2:
            if (work->value++ > 15) {
                work->motionStep++;
            }
            break;
        case 3:
            obj->trans.y -= work->base;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                work->lock = 0;
                func_80103FF0_1277D0_DayAtTheRaces(obj, 3, 0.05f, 0.0f, 0.5f, 4.0f);
                if (func_80109DA0_12D580_DayAtTheRaces() == 2) {
                    func_8007959C_7A19C(0x16A);
                }
                work->motionStep++;
            }
            work->base += 4.2f;
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 4:
            work->angle += 90.0f;
            if (work->angle > 270.0f) {
                work->motionStep++;
            }
            obj->trans.y = func_800B83C0_B8FC0(work->angle) * 2.5f + 2.5f;
            break;
        case 5:
            if (work->landTimer++ > 15) {
                work->motionStep = 0;
            }
            break;
        case 200:
            work->lock = 0;
            work->stop = 0;
            break;
    }
}

void func_80104A40_128220_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    Vec scale;

    switch (work->motionStep) {
        case 0:
            work->landTimer = 0;
            work->value = 0;
            work->base = 0.0f;
            work->angle = -90.0f;
            work->lock = 1;
            work->stop = 1;
            work->motionStep++;
            break;
        case 1:
            obj->trans.y += 12.0f;
            if (obj->trans.y > 50.0f) {
                work->motionStep++;
            }
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 2:
            if (work->value++ > 5) {
                work->motionStep++;
            }
            break;
        case 3:
            obj->trans.y -= work->base;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                work->lock = 0;
                func_80103FF0_1277D0_DayAtTheRaces(obj, 3, 0.05f, 0.0f, 0.5f, 4.0f);
                if (func_80109DA0_12D580_DayAtTheRaces() == 2) {
                    func_8007959C_7A19C(0x16A);
                }
                work->motionStep++;
            }
            work->base += 4.2f;
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 4:
            work->angle += 60.0f;
            if (work->angle > 270.0f) {
                work->motionStep++;
            }
            obj->trans.y = func_800B83C0_B8FC0(work->angle) * 5.0f + 5.0f;
            break;
        case 5:
            if (work->landTimer++ > 15) {
                work->motionStep = 0;
            }
            break;
        case 200:
            work->lock = 0;
            work->stop = 0;
            break;
    }
}

void func_80104D1C_1284FC_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    Vec scale;

    switch (work->motionStep) {
        case 0:
            work->landTimer = 0;
            work->value = 0;
            work->base = 0.0f;
            work->angle = -90.0f;
            work->lock = 1;
            work->stop = 1;
            work->motionStep++;
            break;
        case 1:
            obj->trans.y += 8.0f;
            if (obj->trans.y > 50.0f) {
                work->motionStep++;
            }
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 2:
            if (work->value++ > 30) {
                work->motionStep++;
            }
            work->x += work->maxSpeed * 1.8f + 0.4f;
            obj->trans.x = work->x;
            break;
        case 3:
            obj->trans.y -= work->base;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                work->lock = 0;
                func_80103FF0_1277D0_DayAtTheRaces(obj, 3, 0.05f, 0.0f, 0.5f, 4.0f);
                if (func_80109DA0_12D580_DayAtTheRaces() == 2) {
                    func_8007959C_7A19C(0x16A);
                }
                work->motionStep++;
            }
            work->base += 4.2f;
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 4:
            work->angle += 90.0f;
            if (work->angle > 270.0f) {
                work->motionStep++;
            }
            obj->trans.y = func_800B83C0_B8FC0(work->angle) * 2.5f + 2.5f;
            break;
        case 5:
            if (work->landTimer++ > 15) {
                work->motionStep = 0;
            }
            break;
        case 200:
            work->lock = 0;
            work->stop = 0;
            break;
    }
}

void func_80105040_128820_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    Vec scale;

    switch (work->motionStep) {
        case 0:
            work->landTimer = 0;
            work->value = 0;
            work->base = 0.0f;
            work->angle = -90.0f;
            work->lock = 1;
            work->stop = 1;
            work->motionStep++;
            break;
        case 1:
            obj->trans.y += 12.0f;
            if (obj->trans.y > 50.0f) {
                work->motionStep++;
            }
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 2:
            if (work->value++ > 30) {
                work->base = 0.0f;
                work->motionStep++;
            }
            work->base += 6.0f;
            obj->rot.z = func_800B83C0_B8FC0(work->base) * -20.0f;
            work->x += 6.8f;
            obj->trans.x = work->x;
            break;
        case 3:
            obj->trans.y -= work->base;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                work->lock = 0;
                func_80103FF0_1277D0_DayAtTheRaces(obj, 3, 0.05f, 0.0f, 0.5f, 4.0f);
                if (func_80109DA0_12D580_DayAtTheRaces() == 2) {
                    func_8007959C_7A19C(0x16A);
                }
                work->motionStep++;
            }
            work->base += 4.2f;
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 4:
            work->angle += 60.0f;
            if (work->angle > 270.0f) {
                work->motionStep++;
            }
            obj->trans.y = func_800B83C0_B8FC0(work->angle) * 5.0f + 5.0f;
            break;
        case 5:
            if (work->landTimer++ > 15) {
                work->motionStep = 0;
            }
            break;
        case 200:
            work->lock = 0;
            work->stop = 0;
            break;
    }
}

void func_8010537C_128B5C_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    if (++work->motionStep == 6 && func_80109DA0_12D580_DayAtTheRaces() == 2) {
        func_8007959C_7A19C(0x16B);
    }
}

s32 func_801053D0_128BB0_DayAtTheRaces(omObjData *obj, s32 motion) {
    HorseWork *work = obj->data;

    if (work->motion == motion) {
        return FALSE;
    }
    if (work->lock) {
        return FALSE;
    }
    work->motionStep = 200;
    if (work->motion >= 0 && D_8010A638_12DE18_DayAtTheRaces[work->type][work->motion].func != NULL) {
        D_8010A638_12DE18_DayAtTheRaces[work->type][work->motion].func(obj, work);
    }
    work->motion = motion;
    work->motionStep = 0;
    motion = (D_8010A638_12DE18_DayAtTheRaces[work->type][motion].unused != 1) ? motion : 0;
    func_80029FE4_2ABE4(obj->model[0], 1.0f);
    if (D_8010A638_12DE18_DayAtTheRaces[work->type][motion].loop < 0) {
        func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 5, 0);
    } else {
        func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 5, 2);
        func_80029FBC_2ABBC(obj->model[0], D_8010A638_12DE18_DayAtTheRaces[work->type][motion].loop);
    }
    func_80029FE4_2ABE4(obj->model[0], D_8010A638_12DE18_DayAtTheRaces[work->type][motion].speed);
    return TRUE;
}

void func_801055E4_128DC4_DayAtTheRaces(omObjData *obj, s32 motion, f32 time) {
    HorseWork *work = obj->data;

    if (motion >= 0 && D_8010A638_12DE18_DayAtTheRaces[work->type][motion].unused != 1) {
        work->motionStep = 0;
        func_80029FE4_2ABE4(obj->model[0], 1.0f);
        if (D_8010A638_12DE18_DayAtTheRaces[work->type][motion].loop < 0) {
            func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 1, 0);
        } else {
            func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 5, 2);
            func_80029FBC_2ABBC(obj->model[0], D_8010A638_12DE18_DayAtTheRaces[work->type][motion].loop);
        }
        func_80029FE4_2ABE4(obj->model[0], D_8010A638_12DE18_DayAtTheRaces[work->type][motion].speed);
        func_80029C74_2A874(obj->model[0], time);
    }
}

s32 func_801057AC_128F8C_DayAtTheRaces(omObjData *obj) {
    HorseWork *work = obj->data;
    s32 time;

    if (D_8010A638_12DE18_DayAtTheRaces[work->type][work->motion].loop < 0) {
        time = func_80029E3C_2AA3C(obj->model[0]);
        if (time == -1) {
            time = func_80029CE4_2A8E4(obj->model[0]);
        }
        if (time >= D_8010A638_12DE18_DayAtTheRaces[work->type][work->motion].length) {
            work->motion = -1;
            return TRUE;
        }
    }
    return FALSE;
}

void func_80105894_129074_DayAtTheRaces(omObjData *obj, f32 speed) {
    func_80029FE4_2ABE4(obj->model[0], speed);
}

void func_801058B4_129094_DayAtTheRaces(void) {
    s32 i;

    if (D_8010AC50_12E430_DayAtTheRaces.saved != 1) {
        D_8010AC50_12E430_DayAtTheRaces.frame = func_80109DD8_12D5B8_DayAtTheRaces();
        D_8010AC50_12E430_DayAtTheRaces.seed = func_80109B20_12D300_DayAtTheRaces();
        for (i = 0; i < 4; i++) {
            D_8010AC50_12E430_DayAtTheRaces.zone[i] = D_8010AC20_12E400_DayAtTheRaces.zone[i];
            D_8010AC50_12E430_DayAtTheRaces.work[i] = *HORSE_WORK(i);
            D_8010AC50_12E430_DayAtTheRaces.y[i] = D_8010AC20_12E400_DayAtTheRaces.horse[i]->trans.y;
            D_8010AC50_12E430_DayAtTheRaces.motionTime[i] = func_80029CE4_2A8E4(D_8010AC20_12E400_DayAtTheRaces.horse[i]->model[0]);
        }
        for (i = 0; i < 4; i++) {
            D_8010AC50_12E430_DayAtTheRaces.cursorUnk0E[i] = CURSOR_WORK(i)->unk0E;
        }
        D_8010AC50_12E430_DayAtTheRaces.saved = 1;
        for (i = 0; i < 9; i++) {
            D_8010AC50_12E430_DayAtTheRaces.zoneDone[i] = D_8010A524_12DD04_DayAtTheRaces[i];
        }
    }
}

void func_80105A94_129274_DayAtTheRaces(void) {
    omObjData *obj;
    s32 motion;
    s32 i;

    func_80109AFC_12D2DC_DayAtTheRaces(D_8010AC50_12E430_DayAtTheRaces.seed);
    for (i = 0; i < 4; i++) {
        obj = D_8010AC20_12E400_DayAtTheRaces.horse[i];
        D_8010AC20_12E400_DayAtTheRaces.zone[i] = D_8010AC50_12E430_DayAtTheRaces.zone[i];
        D_8010AC20_12E400_DayAtTheRaces.oldZone[i] = D_8010AC50_12E430_DayAtTheRaces.zone[i];
        motion = ((HorseWork *)obj->data)->motion;
        *(HorseWork *)obj->data = D_8010AC50_12E430_DayAtTheRaces.work[i];
        obj->trans.x = ((HorseWork *)obj->data)->x;
        obj->trans.y = D_8010AC50_12E430_DayAtTheRaces.y[i];
        if (((HorseWork *)obj->data)->motion != motion) {
            func_801055E4_128DC4_DayAtTheRaces(obj, ((HorseWork *)obj->data)->motion, D_8010AC50_12E430_DayAtTheRaces.motionTime[i]);
        }
        if (((HorseWork *)obj->data)->type == 1) {
            func_8002D0A0_2DCA0(obj->model[0], ((HorseWork *)obj->data)->alpha);
        }
    }
    for (i = 0; i < 4; i++) {
        CURSOR_WORK(i)->unk0E = D_8010AC50_12E430_DayAtTheRaces.cursorUnk0E[i];
    }
    for (i = 0; i < 9; i++) {
        D_8010A524_12DD04_DayAtTheRaces[i] = D_8010AC50_12E430_DayAtTheRaces.zoneDone[i];
    }
}

void func_80105C84_129464_DayAtTheRaces(void) {
    HorseWork *workA;
    HorseWork *workB;
    s32 temp;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        D_8010AE48_12E628_DayAtTheRaces[i] = i;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            workA = HORSE_WORK(D_8010AE48_12E628_DayAtTheRaces[j]);
            workB = HORSE_WORK(D_8010AE48_12E628_DayAtTheRaces[j + 1]);
            if (workA->pace < workB->pace || (workA->pace == workB->pace && (rand8() & 1))) {
                temp = D_8010AE48_12E628_DayAtTheRaces[j];
                D_8010AE48_12E628_DayAtTheRaces[j] = D_8010AE48_12E628_DayAtTheRaces[j + 1];
                D_8010AE48_12E628_DayAtTheRaces[j + 1] = temp;
            }
        }
    }
}

omObjData *func_80105D9C_12957C_DayAtTheRaces(s32 no) {
    return D_8010AC20_12E400_DayAtTheRaces.horse[D_8010AE48_12E628_DayAtTheRaces[no]];
}

void func_80105DC4_1295A4_DayAtTheRaces(void) {
    s32 temp;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        D_8010AE58_12E638_DayAtTheRaces[i] = i;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (D_8010AC20_12E400_DayAtTheRaces.horse[D_8010AE58_12E638_DayAtTheRaces[j]]->trans.x < D_8010AC20_12E400_DayAtTheRaces.horse[D_8010AE58_12E638_DayAtTheRaces[j + 1]]->trans.x) {
                temp = D_8010AE58_12E638_DayAtTheRaces[j];
                D_8010AE58_12E638_DayAtTheRaces[j] = D_8010AE58_12E638_DayAtTheRaces[j + 1];
                D_8010AE58_12E638_DayAtTheRaces[j + 1] = temp;
            }
        }
    }
}

omObjData *func_80105E80_129660_DayAtTheRaces(s32 no) {
    return D_8010AC20_12E400_DayAtTheRaces.horse[D_8010AE58_12E638_DayAtTheRaces[no]];
}

s32 func_80105EA8_129688_DayAtTheRaces(f32 x) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (x < D_8010A500_12DCE0_DayAtTheRaces[i]) {
            return i - 1;
        }
    }
    return 0;
}

f32 func_80105EF0_1296D0_DayAtTheRaces(HorseWork *work) {
    HorseWork *other;
    f32 min;
    f32 dist;
    s32 i;

    for (i = 0, min = 10000.0f; i < 4; i++) {
        other = HORSE_WORK(i);
        if (work != other) {
            dist = other->x - work->x;
            if (dist < 0.0f) {
                dist = -dist;
            }
            if (dist < min) {
                min = dist;
            }
        }
    }
    return min;
}

void func_80105F70_129750_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    switch (work->startStep) {
        case 0:
            work->step = 0;
            work->startStep++;
            break;
        case 1:
            if (work->step++ > 85) {
                work->startStep++;
            }
            break;
        case 2:
            work->mode = 1;
            work->startStep = 0;
            work->unk50 = 0;
            work->timer = 0;
            work->step = 0;
            break;
    }
}

void func_80105FE8_1297C8_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    func_801053D0_128BB0_DayAtTheRaces(obj, 3);
    if (work->speed < work->maxSpeed) {
        work->accel = 0.8f;
    }
}

void func_8010603C_12981C_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    func_801053D0_128BB0_DayAtTheRaces(obj, 4);
    if (work->speed < 3.2f) {
        work->accel = 0.8f;
        if (work->type == 0) {
            func_80103FF0_1277D0_DayAtTheRaces(obj, 2, 0.05f, obj->rot.y - 90.0f, 0.36f, 0.0f);
        } else if (work->type == 3) {
            func_80103FF0_1277D0_DayAtTheRaces(obj, 2, 0.05f, obj->rot.y - 90.0f, 0.22f, 0.0f);
        }
    }
}

void func_80106128_129908_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    work->speed *= 0.92f;
    switch (work->step) {
        case 0:
            if (func_801053D0_128BB0_DayAtTheRaces(obj, 5) == TRUE) {
                if (work->type == 3) {
                    func_80103FF0_1277D0_DayAtTheRaces(obj, 3, 0.05f, 0.0f, 1.5f, 0.0f);
                    func_80029714_2A314(obj->model[3], obj->trans.x + 30.0f, 0.05f, obj->trans.z);
                }
                func_80079D10_7A910(work->player, 10, 0, 10);
                work->step++;
            }
            break;
        case 1:
            if (func_801057AC_128F8C_DayAtTheRaces(obj)) {
                work->timer = 45;
                work->step++;
            }
            break;
        case 2:
            func_801053D0_128BB0_DayAtTheRaces(obj, 6);
            if (work->timer-- < 0) {
                work->step++;
            }
            break;
        case 3:
            func_801053D0_128BB0_DayAtTheRaces(obj, 7);
            work->step++;
            break;
        case 4:
            if (func_801057AC_128F8C_DayAtTheRaces(obj)) {
                work->step++;
            }
            break;
        case 5:
            work->mode = 2;
            work->timer = 0;
            work->step = 0;
            break;
    }
}

void func_801062A8_129A88_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    if (work->pace < 0) {
        work->pace = D_8010A4E0_12DCC0_DayAtTheRaces[work->type][rand8() & 7];
        switch (work->pace) {
            case 0:
                func_801053D0_128BB0_DayAtTheRaces(obj, 1);
                work->maxSpeed = 2.4f - 0.2f;
                break;
            case 1:
                func_801053D0_128BB0_DayAtTheRaces(obj, 0);
                work->maxSpeed = 2.4f;
                break;
            case 2:
                func_801053D0_128BB0_DayAtTheRaces(obj, 2);
                work->maxSpeed = 2.4f + 0.2f;
                break;
            default:
                HANG_IF(TRUE);
                break;
        }
        work->maxSpeed += rand8() % 300 * 0.001f - 0.1f;
        if (work->type == 0) {
            work->maxSpeed += 0.2f;
        }
    }
}

void func_80106454_129C34_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    switch (work->step) {
        case 0:
            break;
        case 1:
            if (func_801053D0_128BB0_DayAtTheRaces(obj, 8) == TRUE) {
                work->step++;
            }
            break;
        case 2:
            if (func_801057AC_128F8C_DayAtTheRaces(obj)) {
                work->step++;
            }
            break;
        case 3:
            if (ABS(obj->rot.y - 90.0f) < 5.0f) {
                obj->rot.y = 90.0f;
                work->step++;
            } else {
                obj->rot.y += 15.0f;
            }
            break;
        case 4:
            if (obj->trans.x > D_8010A500_12DCE0_DayAtTheRaces[0]) {
                if (work->type == 2 && work->motionStep == 2) {
                    work->motionStep = 3;
                }
                work->speed = 0.0f;
                work->x = D_8010A500_12DCE0_DayAtTheRaces[0];
                work->step++;
            } else {
                work->accel = 0.8f;
                if (work->speed > 2.4f) {
                    work->speed = 2.4f;
                }
                func_801053D0_128BB0_DayAtTheRaces(obj, 3);
            }
            break;
        case 5:
            switch (work->pace) {
                case 0:
                    if (func_801053D0_128BB0_DayAtTheRaces(obj, 1) == TRUE) {
                        work->step++;
                    }
                    break;
                case 1:
                    if (func_801053D0_128BB0_DayAtTheRaces(obj, 0) == TRUE) {
                        work->step++;
                    }
                    break;
                case 2:
                    if (func_801053D0_128BB0_DayAtTheRaces(obj, 2) == TRUE) {
                        work->step++;
                    }
                    break;
            }
            break;
        case 6:
            D_8010AC20_12E400_DayAtTheRaces.goalNum++;
            work->step++;
            break;
        case 7:
            break;
    }
}

void func_801066CC_129EAC_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    if (D_8010A908_12E0E8_DayAtTheRaces[work->mode] != NULL) {
        D_8010A908_12E0E8_DayAtTheRaces[work->mode](obj, work);
    }
}

void func_80106704_129EE4_DayAtTheRaces(omObjData *obj, HorseWork *work) {
    func_801053D0_128BB0_DayAtTheRaces(obj, 3);
    if (work->speed < 2.4f) {
        work->accel = 0.8f;
    }
}

void func_80106764_129F44_DayAtTheRaces(omObjData *obj) {
    HorseWork *work = obj->data;

    if (D_8010A918_12E0F8_DayAtTheRaces[func_80109DA0_12D580_DayAtTheRaces()] != NULL) {
        D_8010A918_12E0F8_DayAtTheRaces[func_80109DA0_12D580_DayAtTheRaces()](obj, work);
    }
    if (D_8010AC20_12E400_DayAtTheRaces.paused == 1) {
        func_80105894_129074_DayAtTheRaces(obj, 0.0f);
        func_80029FE4_2ABE4(obj->model[2], 0.0f);
        func_80029FE4_2ABE4(obj->model[3], 0.0f);
        func_80103EC4_1276A4_DayAtTheRaces(TRUE);
        return;
    }
    func_80105894_129074_DayAtTheRaces(obj, 1.0f);
    func_80029FE4_2ABE4(obj->model[2], 1.0f);
    func_80029FE4_2ABE4(obj->model[3], 1.0f);
    func_80103EC4_1276A4_DayAtTheRaces(FALSE);
    if (work->motion >= 0 && D_8010A638_12DE18_DayAtTheRaces[work->type][work->motion].func != NULL) {
        D_8010A638_12DE18_DayAtTheRaces[work->type][work->motion].func(obj, work);
    }
    func_80104128_127908_DayAtTheRaces(obj);
    if (work->motion >= 3 && work->motion <= 7) {
        work->noseX = D_8010A5E8_12DDC8_DayAtTheRaces[work->type][work->motion - 3] * D_8010A538_12DD18_DayAtTheRaces[work->type].scale;
    } else {
        work->noseX = 0.0f;
    }
    if (!work->stop) {
        work->speed *= 0.98f;
        work->speed += work->accel;
        work->accel = 0.0f;
        work->x += work->speed;
        obj->trans.x = work->x;
    }
    if (obj->model[1] >= 0) {
        func_80029714_2A314(obj->model[1], obj->trans.x, 0.05f, obj->trans.z);
    }
}

void func_80106990_12A170_DayAtTheRaces(omObjData *obj, s32 type) {
    HorseWork *work;
    s32 i;

    obj->model[0] = func_80018A98_19698(D_8010A538_12DD18_DayAtTheRaces[type].file, D_8010A538_12DD18_DayAtTheRaces[type].attr);
    if (D_8010A538_12DD18_DayAtTheRaces[type].shadowFile != 0) {
        if (D_8010A538_12DD18_DayAtTheRaces[type].attr == 0xAC9) {
            obj->model[1] = func_80018A98_19698(D_8010A538_12DD18_DayAtTheRaces[type].shadowFile, 0x649);
        } else {
            obj->model[1] = func_80018A98_19698(D_8010A538_12DD18_DayAtTheRaces[type].shadowFile, 0x659);
        }
    } else {
        obj->model[1] = -1;
    }
    if (type < 2) {
        obj->model[2] = func_80018A98_19698(0x1B0018, 0xA8D);
    } else {
        obj->model[2] = func_80018A98_19698(0x1B0019, 0xA8D);
    }
    obj->model[3] = func_80018A98_19698(0x1B001A, 0xA8D);
    if (D_8010A538_12DD18_DayAtTheRaces[type].attr == 0xAC9) {
        func_8002D124_2DD24(obj->model[0]);
        func_8002D124_2DD24(obj->model[1]);
        func_8002D0A0_2DCA0(obj->model[0], 255);
        func_8002D0A0_2DCA0(obj->model[1], 255);
    }
    work = func_80027154_27D54(sizeof(HorseWork), 0x7918);
    HANG_IF(work == NULL);
    func_800B0EF0_B1AF0(work, 0, sizeof(HorseWork));
    obj->data = work;
    for (i = 0; i < 9; i++) {
        if (D_8010A638_12DE18_DayAtTheRaces[type][i].unused != 1) {
            obj->motion[i] = func_8002C8B8_2D4B8(DataRead(D_8010A638_12DE18_DayAtTheRaces[type][i].file), 0x18);
            HANG_IF(obj->motion[i] < 0);
            D_8010A638_12DE18_DayAtTheRaces[type][i].length = func_8002CA14_2D614(obj->motion[i]);
        }
    }
    func_80029FE4_2ABE4(obj->model[0], 0.0f);
    work->type = type;
    omSetTra(obj, D_8010A538_12DD18_DayAtTheRaces[type].pos.x, D_8010A538_12DD18_DayAtTheRaces[type].pos.y, D_8010A538_12DD18_DayAtTheRaces[type].pos.z);
    omSetSca(obj, D_8010A538_12DD18_DayAtTheRaces[type].scale, D_8010A538_12DD18_DayAtTheRaces[type].scale, D_8010A538_12DD18_DayAtTheRaces[type].scale);
    omSetRot(obj, 0.0f, -90.0f, 0.0f);
    if (obj->model[1] >= 0) {
        func_80029714_2A314(obj->model[1], D_8010A538_12DD18_DayAtTheRaces[type].pos.x, 0.05f, D_8010A538_12DD18_DayAtTheRaces[type].pos.z);
        func_800297E8_2A3E8(obj->model[1], D_8010A538_12DD18_DayAtTheRaces[type].shadowScale.x, D_8010A538_12DD18_DayAtTheRaces[type].shadowScale.y, D_8010A538_12DD18_DayAtTheRaces[type].shadowScale.z);
    }
    work->x = D_8010A538_12DD18_DayAtTheRaces[type].pos.x;
    work->alpha = 255;
    work->cursorY = D_8010A538_12DD18_DayAtTheRaces[type].cursorY;
    work->motion = -1;
    work->pace = work->rank = -1;
}

s16 func_80106D5C_12A53C_DayAtTheRaces(CursorWork *work, s32 dir) {
    s16 no = work->select + dir;

    if (dir == 0) {
        dir = 1;
    }
    while (D_8010AC20_12E400_DayAtTheRaces.pick[no] != -1) {
        no += dir;
        if (no < 0) {
            no = 3;
        }
        no = (no < 4) ? no : 0;
    }
    return no;
}

void func_80106DE4_12A5C4_DayAtTheRaces(omObjData *obj, CursorWork *work) {
    HorseWork *horseWork;
    u16 press = 0;

    switch (work->step) {
        case 0:
            if (D_8010AC20_12E400_DayAtTheRaces.order[D_8010AC20_12E400_DayAtTheRaces.turn] == work->player) {
                work->select = func_80106D5C_12A53C_DayAtTheRaces(work, 0);
                SET_CURSOR_POS(obj, D_8010AC20_12E400_DayAtTheRaces.horse[work->select], 60.0f, 15.0f);
                if (D_8010AC20_12E400_DayAtTheRaces.turn == 3) {
                    D_8010AC20_12E400_DayAtTheRaces.pick[work->select] = D_8010AC20_12E400_DayAtTheRaces.turn;
                    work->horse = D_8010AC20_12E400_DayAtTheRaces.horse[work->select];
                    horseWork = work->horse->data;
                    func_800797DC_7A3DC(0x103, work->player);
                    horseWork->step++;
                    work->step = 4;
                } else {
                    work->step++;
                }
            }
            break;
        case 1:
            D_8010AC20_12E400_DayAtTheRaces.time = 300;
            func_800691FC_69DFC(10, 10, 160, 32);
            work->step++;
            break;
        case 2:
            if (work->alpha < 255) {
                work->alpha += 16;
                if (work->alpha >= 256) {
                    work->alpha = 255;
                }
            } else {
                work->alpha = 255;
                work->timer = 0;
                work->step++;
            }
            func_8002D0A0_2DCA0(obj->model[0], work->alpha);
            break;
        case 3:
            if (gPlayers[work->player].flags & 1) {
                switch (rand8() & 0x1F) {
                    case 0:
                        press |= 0x8000;
                        break;
                    case 1:
                        press |= 0x100;
                        break;
                    case 2:
                        press |= 0x200;
                        break;
                    default:
                        press = 0;
                        break;
                }
            } else {
                press = D_8010163C_10223C[work->port] | func_80109BE0_12D3C0_DayAtTheRaces(work->port);
            }
            D_8010AC20_12E400_DayAtTheRaces.time--;
            if (D_8010AC20_12E400_DayAtTheRaces.time < 0) {
                func_8006D4D0_6E0D0(0);
                press |= 0x8000;
            } else {
                func_8006D4D0_6E0D0(D_8010AC20_12E400_DayAtTheRaces.time / 30 + 1);
            }
            if (press & 0x100) {
                work->select = func_80106D5C_12A53C_DayAtTheRaces(work, -1);
            } else if (press & 0x200) {
                work->select = func_80106D5C_12A53C_DayAtTheRaces(work, 1);
            }
            HANG_IF(work->select < 0);
            HANG_IF(work->select >= 4);
            SET_CURSOR_POS(obj, D_8010AC20_12E400_DayAtTheRaces.horse[work->select], 60.0f, 15.0f);
            if (press & 0x8000) {
                D_8010AC20_12E400_DayAtTheRaces.pick[work->select] = D_8010AC20_12E400_DayAtTheRaces.turn;
                work->horse = D_8010AC20_12E400_DayAtTheRaces.horse[work->select];
                horseWork = work->horse->data;
                func_800797DC_7A3DC(0x103, work->player);
                horseWork->step++;
                work->step++;
            }
            break;
        case 4:
            func_8006D518_6E118();
            ((HorseWork *)work->horse->data)->player = work->player;
            work->step++;
            break;
        case 5:
            if (work->timer++ > 30) {
                work->timer = 0;
                work->alpha = 0;
                work->step++;
            } else {
                HorseWork *horse = work->horse->data;

                work->alpha -= 5;
                func_8002D0A0_2DCA0(obj->model[0], work->alpha);
                omSetTra(obj, work->horse->trans.x + 60.0f, work->horse->trans.y + horse->cursorY, work->horse->trans.z - 15.0f);
            }
            break;
        case 6:
            if (((HorseWork *)work->horse->data)->step >= 3) {
                D_8010AC20_12E400_DayAtTheRaces.turn++;
                if (D_8010AC20_12E400_DayAtTheRaces.turn >= 4) {
                    func_800794A8_7A0A8(60);
                }
                work->step++;
            }
            break;
        case 7:
            if (D_8010AC20_12E400_DayAtTheRaces.turn >= 4) {
                func_8002D0A0_2DCA0(obj->model[0], ((HorseWork *)work->horse->data)->alpha);
                omSetTra(obj, work->horse->trans.x - 60.0f, work->horse->trans.y + ((HorseWork *)work->horse->data)->cursorY, work->horse->trans.z - 5.0f);
            } else {
                SET_CURSOR_POS(obj, work->horse, 60.0f, 15.0f);
            }
            break;
    }
}

void func_80107368_12AB48_DayAtTheRaces(omObjData *obj, CursorWork *work) {
    HorseWork *horseWork = work->horse->data;

    horseWork->unk06 = 0;
    func_8002D0A0_2DCA0(obj->model[0], horseWork->alpha);
    omSetTra(obj, work->horse->trans.x - 60.0f, work->horse->trans.y + horseWork->cursorY, work->horse->trans.z - 5.0f);
}

void func_80107400_12ABE0_DayAtTheRaces(omObjData *obj, CursorWork *work) {
    HorseWork *horseWork = work->horse->data;

    func_80109DFC_12D5DC_DayAtTheRaces(work->player, horseWork->rank);
    func_8002D0A0_2DCA0(obj->model[0], horseWork->alpha);
    omSetTra(obj, work->horse->trans.x - 50.0f, work->horse->trans.y + horseWork->cursorY, work->horse->trans.z - 5.0f);
}

void func_801074A0_12AC80_DayAtTheRaces(omObjData *obj) {
    CursorWork *work = obj->data;

    if (D_8010A930_12E110_DayAtTheRaces[func_80109DA0_12D580_DayAtTheRaces()] != NULL) {
        D_8010A930_12E110_DayAtTheRaces[func_80109DA0_12D580_DayAtTheRaces()](obj, work);
    }
}

void func_80107520_12AD00_DayAtTheRaces(omObjData *obj, s32 player) {
    CursorWork *work;

    obj->model[0] = func_80018A64_19664(D_8010A4C0_12DCA0_DayAtTheRaces[gPlayers[player].character], 0xA09);
    func_8002D124_2DD24(obj->model[0]);
    func_8002D0A0_2DCA0(obj->model[0], 0);
    work = func_80027154_27D54(sizeof(CursorWork), 0x7918);
    HANG_IF(work == NULL);
    func_800B0EF0_B1AF0(work, 0, sizeof(CursorWork));
    obj->data = work;
    omSetSca(obj, 0.5f, 0.5f, 0.5f);
    work->player = player;
    work->port = gPlayers[player].port;
    switch (gPlayers[player].cpu_difficulty) {
        case 0:
            work->comLevel = D_8010A4D8_12DCB8_DayAtTheRaces[0];
            break;
        case 1:
            work->comLevel = D_8010A4D8_12DCB8_DayAtTheRaces[1];
            break;
        case 2:
            work->comLevel = D_8010A4D8_12DCB8_DayAtTheRaces[2];
            break;
        case 3:
            work->comLevel = D_8010A4D8_12DCB8_DayAtTheRaces[3];
            break;
        default:
            HANG_IF(TRUE);
            break;
    }
}

void func_801076AC_12AE8C_DayAtTheRaces(void) {
    switch (func_80109B2C_12D30C_DayAtTheRaces(10)) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (GET_MODE(func_80105D9C_12957C_DayAtTheRaces(0)) != 3) {
                SET_MODE(func_80105D9C_12957C_DayAtTheRaces(0), 2);
            }
            break;
        case 4:
            SET_MODE(func_80105D9C_12957C_DayAtTheRaces(1), 3);
            SET_MODE(func_80105D9C_12957C_DayAtTheRaces(2), 3);
            SET_MODE(func_80105D9C_12957C_DayAtTheRaces(3), 3);
            break;
        case 5:
        case 6:
            SET_MODE(func_80105D9C_12957C_DayAtTheRaces(2), 3);
            SET_MODE(func_80105D9C_12957C_DayAtTheRaces(3), 3);
            break;
        case 7:
        case 8:
        case 9:
            SET_MODE(func_80105D9C_12957C_DayAtTheRaces(3), 3);
            break;
    }
}

void func_80107788_12AF68_DayAtTheRaces(void) {
    switch (func_80109B2C_12D30C_DayAtTheRaces(20)) {
        case 0:
        case 1:
        case 2:
        case 3:
            SET_MODE(func_80105E80_129660_DayAtTheRaces(0), 3);
            break;
        case 4:
        case 5:
            SET_MODE(func_80105E80_129660_DayAtTheRaces(1), 3);
            break;
        case 6:
            SET_MODE(func_80105E80_129660_DayAtTheRaces(2), 3);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            SET_MODE(func_80105E80_129660_DayAtTheRaces(0), 3);
            SET_MODE(func_80105E80_129660_DayAtTheRaces(1), 3);
            break;
        case 16:
        case 17:
        case 18:
        case 19:
            if (GET_MODE(func_80105D9C_12957C_DayAtTheRaces(2)) != 3) {
                SET_MODE(func_80105E80_129660_DayAtTheRaces(2), 2);
            }
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (GET_MODE(func_80105D9C_12957C_DayAtTheRaces(3)) != 3) {
                SET_MODE(func_80105E80_129660_DayAtTheRaces(3), 2);
            }
            break;
    }
}

void func_80107894_12B074_DayAtTheRaces(void) {
    func_801058B4_129094_DayAtTheRaces();
}

void func_801078B0_12B090_DayAtTheRaces(void) {
    HorseWork *work;
    s32 rate;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = HORSE_WORK(i);
        rate = D_8010A948_12E128_DayAtTheRaces[i];
        switch (work->pace) {
            case 0:
                rate--;
                break;
            case 2:
                rate++;
                break;
        }
        if (func_80109B2C_12D30C_DayAtTheRaces(10) < rate && work->mode != 3) {
            work->mode = 2;
        }
    }
}

void func_8010796C_12B14C_DayAtTheRaces(omObjData *obj) {
    switch (D_8010AC20_12E400_DayAtTheRaces.step) {
        case 0:
            if (D_8010AC20_12E400_DayAtTheRaces.timer++ > 21) {
                func_80109D40_12D520_DayAtTheRaces(0, D_8010A9FC_12E1DC_DayAtTheRaces);
                D_8010AC20_12E400_DayAtTheRaces.step++;
            }
            break;
        case 1:
            if (func_80109D7C_12D55C_DayAtTheRaces(0) == TRUE) {
                D_8010AC20_12E400_DayAtTheRaces.step++;
            }
            break;
        case 2:
            D_8010AC20_12E400_DayAtTheRaces.timer = D_8010AC20_12E400_DayAtTheRaces.step = 0;
            func_80109DAC_12D58C_DayAtTheRaces(1);
            break;
    }
}

void func_80107A44_12B224_DayAtTheRaces(omObjData *obj) {
    if (++D_8010AA20_12E200_DayAtTheRaces == 16) {
        PlayMusic(0x39);
    }
    if (D_8010AC20_12E400_DayAtTheRaces.turn == 4) {
        func_80109C98_12D478_DayAtTheRaces(0, &D_8010AA08_12E1E8_DayAtTheRaces, &D_8010AA14_12E1F4_DayAtTheRaces, 0.0f, 0.0f);
        if (D_8010AA24_12E204_DayAtTheRaces == -1) {
            D_8010AA24_12E204_DayAtTheRaces = func_8007959C_7A19C(0x4A9);
        }
    }
    if (D_8010AC20_12E400_DayAtTheRaces.goalNum >= 4) {
        D_8010AC20_12E400_DayAtTheRaces.goalNum = 0;
        D_8010AC20_12E400_DayAtTheRaces.step = 0;
        D_8010AC20_12E400_DayAtTheRaces.timer = 0;
        D_8010AC20_12E400_DayAtTheRaces.cameraX = 110.0f;
        D_8010AC50_12E430_DayAtTheRaces.saved = 0;
        func_80105C84_129464_DayAtTheRaces();
        func_80109DAC_12D58C_DayAtTheRaces(2);
    }
}

void func_80107B20_12B300_DayAtTheRaces(s32 no) {
    HorseWork *work = HORSE_WORK(no);
    s32 i;

    work->rank = D_8010AC20_12E400_DayAtTheRaces.goalNum++;
    if (func_80105EF0_1296D0_DayAtTheRaces(work) < 64.0f) {
        D_8010AC50_12E430_DayAtTheRaces.photoFrame[D_8010AC50_12E430_DayAtTheRaces.photoNum++] = func_80109DD8_12D5B8_DayAtTheRaces();
        D_8010AC20_12E400_DayAtTheRaces.photo = 1;
    }
    if (D_8010AC20_12E400_DayAtTheRaces.goalNum == 1) {
        func_8007959C_7A19C(0xF);
        func_8007959C_7A19C(0x4A9);
        func_80103788_126F68_DayAtTheRaces();
    }
    if (D_8010AC20_12E400_DayAtTheRaces.goalNum == 3) {
        for (i = 0; i < 4; i++) {
            if (HORSE_WORK(i)->rank == -1) {
                break;
            }
        }
        work = HORSE_WORK(i);
        work->rank = D_8010AC20_12E400_DayAtTheRaces.goalNum;
    }
}

void func_80107C5C_12B43C_DayAtTheRaces(omObjData *obj) {
    switch (++D_8010AC20_12E400_DayAtTheRaces.timer) {
        case 10:
            func_80103748_126F28_DayAtTheRaces();
            break;
        case 70:
            func_80103728_126F08_DayAtTheRaces();
            break;
        case 85:
            PlayMusic(0x22);
            func_800799A4_7A5A4(D_8010AA24_12E204_DayAtTheRaces, 42);
            func_80103768_126F48_DayAtTheRaces();
            D_8010AC20_12E400_DayAtTheRaces.step++;
            break;
    }
}

void func_80107D10_12B4F0_DayAtTheRaces(omObjData *obj) {
    Vec center;
    omObjData *lead;
    f32 dist;
    f32 max;
    s32 i;

    func_80105DC4_1295A4_DayAtTheRaces();
    lead = func_80105E80_129660_DayAtTheRaces(0);
    func_80109C5C_12D43C_DayAtTheRaces(0, &center);
    dist = lead->trans.x - center.x + D_8010AC20_12E400_DayAtTheRaces.cameraX;
    if (dist < 4.8f) {
        center.x = dist + center.x;
    } else {
        center.x = center.x + 4.8f;
    }
    max = D_8010A500_12DCE0_DayAtTheRaces[7] + D_8010AC20_12E400_DayAtTheRaces.cameraX;
    if (center.x > max) {
        center.x = max;
    }
    func_80109C98_12D478_DayAtTheRaces(0, &center, NULL, 0.0f, 0.0f);
    if (lead->trans.x >= D_8010A500_12DCE0_DayAtTheRaces[5]) {
        func_80107894_12B074_DayAtTheRaces();
    }
    for (i = 0; i < 4; i++) {
        HorseWork *work = HORSE_WORK(i);

        D_8010AC20_12E400_DayAtTheRaces.oldZone[i] = D_8010AC20_12E400_DayAtTheRaces.zone[i];
        D_8010AC20_12E400_DayAtTheRaces.zone[i] = func_80105EA8_129688_DayAtTheRaces(D_8010AC20_12E400_DayAtTheRaces.horse[i]->trans.x + work->noseX);
        if (D_8010AC20_12E400_DayAtTheRaces.zone[i] < D_8010AC20_12E400_DayAtTheRaces.oldZone[i]) {
            D_8010AC20_12E400_DayAtTheRaces.zone[i] = D_8010AC20_12E400_DayAtTheRaces.oldZone[i];
        }
        if (D_8010AC20_12E400_DayAtTheRaces.zone[i] != D_8010AC20_12E400_DayAtTheRaces.oldZone[i]) {
            if (D_8010AC20_12E400_DayAtTheRaces.zone[i] == 7) {
                func_80107B20_12B300_DayAtTheRaces(i);
            }
            if (D_8010AC20_12E400_DayAtTheRaces.horse[i] == lead && D_8010A958_12E138_DayAtTheRaces[D_8010AC20_12E400_DayAtTheRaces.zone[i]] != NULL && D_8010A524_12DD04_DayAtTheRaces[D_8010AC20_12E400_DayAtTheRaces.zone[i]] == 0) {
                D_8010A958_12E138_DayAtTheRaces[D_8010AC20_12E400_DayAtTheRaces.zone[i]]();
                D_8010A524_12DD04_DayAtTheRaces[D_8010AC20_12E400_DayAtTheRaces.zone[i]] = 1;
            }
        }
    }
    if (D_8010AC20_12E400_DayAtTheRaces.goalNum != 0 && D_8010AA28_12E208_DayAtTheRaces[0] == 0) {
        func_800691FC_69DFC(0x14);
        D_8010AA28_12E208_DayAtTheRaces[0] = 1;
    }
    if (D_8010AC20_12E400_DayAtTheRaces.goalNum >= 3 && D_8010AA2A_12E20A_DayAtTheRaces[0] == 0) {
        D_8010AA2A_12E20A_DayAtTheRaces[0] = 1;
        if (D_8010AC20_12E400_DayAtTheRaces.photo == 1) {
            D_8010AC20_12E400_DayAtTheRaces.timer = 0;
            D_8010AC20_12E400_DayAtTheRaces.step = 0;
            func_80109DAC_12D58C_DayAtTheRaces(3);
        } else {
            func_80109DAC_12D58C_DayAtTheRaces(4);
        }
    }
}

void func_80107FF8_12B7D8_DayAtTheRaces(omObjData *obj) {
    if (D_8010AC20_12E400_DayAtTheRaces.step == 0) {
        func_80107C5C_12B43C_DayAtTheRaces(obj);
    } else {
        func_80107D10_12B4F0_DayAtTheRaces(obj);
    }
}

void func_80108034_12B814_DayAtTheRaces(omObjData *obj) {
    s32 i;
    s32 j;
    s32 photo;

    if (D_8010AC20_12E400_DayAtTheRaces.step >= 4) {
        D_8010AC20_12E400_DayAtTheRaces.timer++;
        D_8010AC20_12E400_DayAtTheRaces.paused = 0;
        for (i = 0; i < D_8010AC50_12E430_DayAtTheRaces.photoNum; i++) {
            photo = D_8010AC50_12E430_DayAtTheRaces.photoFrame[i];
            if (photo - 30 < D_8010AC50_12E430_DayAtTheRaces.frame) {
                photo += 15;
                if (D_8010AC50_12E430_DayAtTheRaces.frame < photo && D_8010AC20_12E400_DayAtTheRaces.timer % 5 != 0) {
                    D_8010AC20_12E400_DayAtTheRaces.paused = 1;
                }
            }
        }
        if (D_8010AC20_12E400_DayAtTheRaces.paused == 0) {
            D_8010AC50_12E430_DayAtTheRaces.frame++;
        }
    }
    func_80107D10_12B4F0_DayAtTheRaces(obj);
    switch (D_8010AC20_12E400_DayAtTheRaces.step) {
        case 0:
            if (D_8010AC20_12E400_DayAtTheRaces.timer++ > 60) {
                D_8010AC20_12E400_DayAtTheRaces.step++;
            }
            break;
        case 1:
            func_80079614_7A214(20);
            func_800794A8_7A0A8(40);
            InitFadeOut(11, 20);
            D_8010AC20_12E400_DayAtTheRaces.step++;
            break;
        case 3:
            func_80109C98_12D478_DayAtTheRaces(0, &D_8010AA2C_12E20C_DayAtTheRaces, &D_8010AA38_12E218_DayAtTheRaces, 0.0f, 0.0f);
            D_8010AC20_12E400_DayAtTheRaces.goalNum = 0;
            for (j = 0; j < 4; j++) {
                HORSE_WORK(j)->rank = -1;
            }
            D_8010AC20_12E400_DayAtTheRaces.timer = 0;
            func_80103D5C_12753C_DayAtTheRaces();
            func_80105A94_129274_DayAtTheRaces();
            D_8010AC20_12E400_DayAtTheRaces.cameraX = 0.0f;
            PlayMusic(0x48);
            func_800794F0_7A0F0(0x60);
            D_8010AC20_12E400_DayAtTheRaces.step++;
            break;
        case 4:
            InitFadeIn(11, 16);
            D_8010AC20_12E400_DayAtTheRaces.step++;
            break;
        case 2:
        case 5:
            if (func_8008F618_90218() == 0) {
                D_8010AC20_12E400_DayAtTheRaces.step++;
            }
            break;
        case 6:
            if (func_80069538_6A138() == 0) {
                func_800691FC_69DFC(8, "\x82\x71\x82\x64\x82\x6F\x82\x6B\x82\x60\x82\x78" /* "REPLAY" in Shift JIS */, 72, 26, 1.0f, 1.0f, 0);
            }
            if (D_8010AC20_12E400_DayAtTheRaces.goalNum >= 3 && D_8010AC50_12E430_DayAtTheRaces.frame > D_8010AC50_12E430_DayAtTheRaces.photoFrame[0] + 60) {
                D_8010AC20_12E400_DayAtTheRaces.paused = 0;
                func_80109DAC_12D58C_DayAtTheRaces(4);
            }
            break;
    }
}

void func_80108304_12BAE4_DayAtTheRaces(omObjData *obj) {
    if (D_8010AA44_12E224_DayAtTheRaces[func_80109DA0_12D580_DayAtTheRaces()] != NULL) {
        D_8010AA44_12E224_DayAtTheRaces[func_80109DA0_12D580_DayAtTheRaces()](obj);
    }
}

void func_80108374_12BB54_DayAtTheRaces(void) {
    s32 i;

    func_80076BD0_777D0(0, 4);
    D_8010AC20_12E400_DayAtTheRaces.horse = func_80076D80_77980(0);
    for (i = 0; i < 4; i++) {
        D_8010AC20_12E400_DayAtTheRaces.horse[i] = omAddObj(3, 4, 9, 0, func_80106764_129F44_DayAtTheRaces);
        func_80106990_12A170_DayAtTheRaces(D_8010AC20_12E400_DayAtTheRaces.horse[i], i);
    }
}

void func_80108414_12BBF4_DayAtTheRaces(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omDelObj(func_80076D98_77998(0, i));
    }
}

void func_80108458_12BC38_DayAtTheRaces(void) {
    s32 rank[4];
    s32 no;
    s32 i;
    s32 j;

    func_80076BD0_777D0(2, 4);
    D_8010AC20_12E400_DayAtTheRaces.cursor = func_80076D80_77980(2);
    for (i = 0; i < 4; i++) {
        D_8010AC20_12E400_DayAtTheRaces.cursor[i] = omAddObj(4, 1, 0, 2, func_801074A0_12AC80_DayAtTheRaces);
        func_80107520_12AD00_DayAtTheRaces(D_8010AC20_12E400_DayAtTheRaces.cursor[i], i);
        D_8010AC20_12E400_DayAtTheRaces.pick[i] = -1;
    }
    if (_CheckFlag(0x13)) {
        for (i = 0; i < 4; i++) {
            rank[i] = rand8() & 3;
        }
    } else {
        for (i = 0; i < 4; i++) {
            rank[i] = func_80059FD0_5ABD0(i);
        }
    }
    for (i = 0, no = 3; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (rank[j] == i) {
                D_8010AC20_12E400_DayAtTheRaces.order[no--] = j;
            }
        }
    }
    D_8010AC20_12E400_DayAtTheRaces.turn = 0;
    HANG_IF(no < -1);
    D_8010AC20_12E400_DayAtTheRaces.main = omAddObj(5, 0, 0, -1, func_80108304_12BAE4_DayAtTheRaces);
}

void func_80108614_12BDF4_DayAtTheRaces(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omDelObj(func_80076D98_77998(2, i));
    }
    omDelObj(D_8010AC20_12E400_DayAtTheRaces.main);
}
