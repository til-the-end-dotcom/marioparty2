#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "overlays/ovl_29.h"
#include "game/gamemes.h"
#include "game/mgobj.h"
#include "game/pause.h"

#define MODEL(id) D_800FC834_FD434[id]

#define PLAYER_WORK(obj) (&D_80108108_212058_TotemPolePound[(obj)->work[1]])

#define POLE_WORK(obj) (&D_80108300_212250_TotemPolePound[(obj)->work[1]])

#define PLAYER_POLE(work) D_80108300_212250_TotemPolePound[(work)->obj->work[1]]

#define PAD_PRESS(player) D_8010163C_10223C[gPlayers[player].port]

#define PAD_HOLD(player) D_800F9D24_FA924[gPlayers[player].port]

typedef struct PoleWork {
    /* 0x00 */ u32 state;
    /* 0x04 */ u32 level;
    /* 0x08 */ u32 hit;
    /* 0x0C */ f32 goalY;
    /* 0x10 */ f32 speedY;
    /* 0x14 */ f32 accelY;
    /* 0x18 */ u32 power;
    /* 0x1C */ u32 timer;
    /* 0x20 */ f32 angle;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 angleAccel;
    /* 0x2C */ s16 anim;
    /* 0x30 */ omObjData *obj;
} PoleWork; // sizeof 0x34

typedef struct TotemPlayerWork {
    /* 0x00 */ u32 state;
    /* 0x04 */ s32 character;
    /* 0x08 */ u32 winner;
    /* 0x0C */ f32 height;
    /* 0x10 */ f32 maxHeight;
    /* 0x14 */ f32 speed;
    /* 0x18 */ f32 accel;
    /* 0x1C */ f32 fallAccel;
    /* 0x20 */ u32 released;
    /* 0x24 */ u32 power;
    /* 0x28 */ u32 step;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ f32 motionTime;
    /* 0x34 */ f32 motionSpeed;
    /* 0x38 */ u32 isCom;
    /* 0x3C */ u32 comLevel;
    /* 0x40 */ u32 comHitRate[3];
    /* 0x4C */ u32 comReleaseRate;
    /* 0x50 */ u32 comHoldRate;
    /* 0x54 */ u32 comRelease;
    /* 0x58 */ u32 comTimer;
    /* 0x5C */ omObjData *obj;
} TotemPlayerWork; // sizeof 0x60

typedef struct TotemGame {
    /* 0x00 */ s32 fps;
    /* 0x04 */ s32 time;
    /* 0x08 */ u32 timer;
    /* 0x0C */ u32 done;
    /* 0x10 */ u32 winnerNum;
    /* 0x14 */ u32 winner[4];
} TotemGame; // sizeof 0x24

typedef struct TotemEffect {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 alpha;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ s16 id;
} TotemEffect; // sizeof 0x14

typedef struct TotemEffectWork {
    /* 0x000 */ TotemEffect effect[16];
    /* 0x140 */ u8 active[16];
} TotemEffectWork; // sizeof 0x150

typedef struct JumpParam {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 accel;
    /* 0x08 */ f32 fallAccel;
} JumpParam;

typedef struct SpeedParam {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 accel;
} SpeedParam;

typedef struct PlayerFace {
    /* 0x00 */ u8 no;
    /* 0x01 */ u8 unk01;
} PlayerFace;

#define MODEL_ROT(obj, no, x, y, z) \
    func_800B1F50_B2B50((f32 (*)[4])MODEL((obj)->model[no]).mtx, x, y, z)

#define ABS_OVER(value, limit) (((value) < 0.0) ? (-(value) > (limit)) : ((value) > (limit)))

extern omObjData *D_80108100_212050_TotemPolePound;
extern UnkActor D_801072F0_211240_TotemPolePound[];

void func_801069A0_2108F0_TotemPolePound(void);
void func_801066EC_21063C_TotemPolePound(void);
void func_80106710_210660_TotemPolePound(omObjData *obj);
void func_80102CB4_20CC04_TotemPolePound(omObjData *obj);
void func_8010289C_20C7EC_TotemPolePound(omObjData *obj, u32 motion);
void func_80105558_20F4A8_TotemPolePound(omObjData *obj);
void func_801034A4_20D3F4_TotemPolePound(omObjData *obj);
void func_801068B0_210800_TotemPolePound(omObjData *obj);

extern s32 D_80106C70_210BC0_TotemPolePound[];
extern u16 D_80106C88_210BD8_TotemPolePound[];
extern s32 D_80106C90_210BE0_TotemPolePound[];
extern Vec D_80106CA0_210BF0_TotemPolePound[];
extern SpeedParam D_80106CD0_210C20_TotemPolePound[];
extern SpeedParam D_80106CF0_210C40_TotemPolePound[];
extern f32 D_80106D10_210C60_TotemPolePound[];
extern u32 D_80106D1C_210C6C_TotemPolePound[];
extern s32 D_80106D28_210C78_TotemPolePound[];
extern s32 D_80106D38_210C88_TotemPolePound[][8];
extern Vec D_80106DF8_210D48_TotemPolePound[];
extern JumpParam D_80106E28_210D78_TotemPolePound[];
extern f32 D_80106E70_210DC0_TotemPolePound[][3];
extern f32 D_80106EB8_210E08_TotemPolePound[];
extern SpeedParam D_80106EC4_210E14_TotemPolePound[];
extern SpeedParam D_80106EF4_210E44_TotemPolePound[];
extern SpeedParam D_80106F24_210E74_TotemPolePound[];
extern f32 D_80106F54_210EA4_TotemPolePound[][3];
extern u32 D_80106F9C_210EEC_TotemPolePound[][3];
extern u32 D_80106FC0_210F10_TotemPolePound[][3];
extern u32 D_80106FE4_210F34_TotemPolePound[][3];
extern u32 D_80107008_210F58_TotemPolePound[];
extern u32 D_80107014_210F64_TotemPolePound[];
extern f32 D_80107020_210F70_TotemPolePound;
extern f32 D_80107024_210F74_TotemPolePound;
extern u32 D_80107028_210F78_TotemPolePound;
extern u32 D_8010702C_210F7C_TotemPolePound;
extern s16 D_80107030_210F80_TotemPolePound;
extern u8 D_80107032_210F82_TotemPolePound;
extern PlayerFace D_80107250_2111A0_TotemPolePound[];
extern s16 D_80107260_2111B0_TotemPolePound[];
extern TotemGame D_801072C8_211218_TotemPolePound;
extern TotemPlayerWork D_80108108_212058_TotemPolePound[];
extern u16 D_80108288_2121D8_TotemPolePound;
extern s16 D_80108290_2121E0_TotemPolePound[][14];
extern PoleWork D_80108300_212250_TotemPolePound[];
extern f32 D_800BF7D4_C03D4;
extern u16 D_8010163C_10223C[];
extern UnkStruct_800CBB60 *D_800F86D8_F92D8;
void func_8003E4F4_3F0F4(s16 anim, s32 arg1, s32 arg2);
void func_80018CCC_198CC(omObjData *obj, u16 no, s32 file);
void func_800B1F50_B2B50(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_80079868_7A468(void);
void func_80106BC0_210B10_TotemPolePound(void);
void func_80106C44_210B94_TotemPolePound(void);
void func_80102E10_20CD60_TotemPolePound(void);
void func_801052C8_20F218_TotemPolePound(void);

void func_80105368_20F2B8_TotemPolePound(omObjData *obj);

u32 func_801064CC_21041C_TotemPolePound(TotemGame *game);

void func_80102800_20C750_TotemPolePound(void) {
    func_801069A0_2108F0_TotemPolePound();
}

void func_8010281C_20C76C_TotemPolePound(s32 arg0) {
    D_800F9D24_FA924[gPlayers[arg0].port] = 0;
    D_8010163C_10223C[gPlayers[arg0].port] = 0;
    D_800F870C_F930C[gPlayers[arg0].port] = 0;
    D_800FDC94_FE894[gPlayers[arg0].port] = 0;
}

void func_8010289C_20C7EC_TotemPolePound(omObjData *obj, u32 motion) {
    if (motion < 8) {
        func_80029B80_2A780(obj->model[0], obj->motion[motion]);
    }
}

void func_801028D8_20C828_TotemPolePound(omObjData *obj, u16 motion, s16 start, s16 time) {
    if (motion < 8) {
        func_80029BF0_2A7F0(obj->model[0], func_80029E14_2AA14(obj->motion[motion]), start, time, 1);
    }
}

f32 func_8010295C_20C8AC_TotemPolePound(omObjData *obj) {
    u8 model = obj->model[0];
    f32 time = func_80029E3C_2AA3C(model);

    if (time == -1.0) {
        time = func_80029CE4_2A8E4(model);
    }
    return time;
}

void func_801029BC_20C90C_TotemPolePound(omObjData *obj, u8 no) {
    HmfModelData_Unk64_Unk98_Struct *anim;
    u8 model = obj->model[no];

    if (model != 0 && no < obj->mdlcnt) {
        if (func_80029CE4_2A8E4(model) >= func_80029D0C_2A90C(model)) {
            anim = MODEL(model).hmf->unk98;
            if (anim != NULL) {
                anim->unk08 = 0.0f;
            }
            func_80029C74_2A874(model, 0.0f);
        }
        func_800298A4_2A4A4(model, 4, 0);
        func_80029714_2A314(model, obj->trans.x, obj->trans.y, obj->trans.z);
        func_8002979C_2A39C(model, obj->rot.x, obj->rot.y, 0.0f);
    }
}

void func_80102AC0_20CA10_TotemPolePound(s16 player, s16 no) {
    func_80079798_7A398(D_80108290_2121E0_TotemPolePound[player][no], player);
}

void func_80102B0C_20CA5C_TotemPolePound(s16 player, s32 power) {
    switch (power) {
        case 0:
            func_80079D10_7A910(player, 2, 3, 10);
            break;
        case 1:
            func_80079D10_7A910(player, 2, 2, 20);
            break;
        default:
            func_80079D10_7A910(player, 30, 0, 30);
            break;
    }
}

f32 func_80102B78_20CAC8_TotemPolePound(f32 angle, f32 speed) {
    angle += speed;
    if (angle < 0.0) {
        angle += 360.0;
    }
    if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

void func_80102BDC_20CB2C_TotemPolePound(void) {
}

void func_80102BE4_20CB34_TotemPolePound(void) {
}

void func_80102BEC_20CB3C_TotemPolePound(void) {
}

void func_80102BF4_20CB44_TotemPolePound(omObjData *obj) {
    TotemEffectWork *work = obj->data;
    TotemEffect *effect;
    s16 model;
    u32 i;

    for (i = 0; i < 16; i++) {
        if (work->active[i] != 0) {
            effect = &work->effect[i];
            model = D_800F86D8_F92D8[effect->id].unk00;
            func_800211E8_21DE8(effect->id, effect->alpha);
            if (MODEL(model).unk18 & 4) {
                work->active[i] = 0;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80102CB4_20CC04_TotemPolePound);

void func_80102E10_20CD60_TotemPolePound(void) {
    D_80108100_212050_TotemPolePound = omAddObj(300, 0, 0, -1, func_80102CB4_20CC04_TotemPolePound);
}

void func_80102E4C_20CD9C_TotemPolePound(omObjData *obj, s16 type, s16 pos) {
    TotemEffectWork *work = D_80108100_212050_TotemPolePound->data;
    TotemEffect *effect;
    u32 no = type * 4 + obj->work[1];
    s16 model;
    f32 x;
    f32 y;
    f32 z;

    if (no < 16) {
        x = obj->trans.x;
        y = 30.0f;
        if (pos == 0) {
            z = obj->trans.z + 130.0;
        } else {
            z = obj->trans.z + 100.0;
        }
        effect = &work->effect[no];
        model = D_800F86D8_F92D8[effect->id].unk00;
        effect->x = x;
        effect->y = y;
        effect->z = z;
        effect->alpha = 255;
        work->active[no] = 2;
        func_800211E8_21DE8(effect->id, 0);
        func_800298A4_2A4A4(model, 4, 0);
        D_800F86D8_F92D8[effect->id].unk04 = 0;
        func_80029714_2A314(model, x, y, z);
        func_800297E8_2A3E8(model, 6.0f, 6.0f, 4.5f);
        func_80029EDC_2AADC(model, 2);
    }
}

void func_80102FBC_20CF0C_TotemPolePound(PoleWork *pole) {
    omObjData *obj = pole->obj;

    if (D_80106D1C_210C6C_TotemPolePound[pole->power] < ++pole->timer) {
        pole->timer = 0;
        if (obj->trans.x < D_80106CA0_210BF0_TotemPolePound[obj->work[1]].x) {
            obj->trans.x = D_80106CA0_210BF0_TotemPolePound[obj->work[1]].x + D_80106D10_210C60_TotemPolePound[pole->power];
        } else {
            obj->trans.x = D_80106CA0_210BF0_TotemPolePound[obj->work[1]].x - D_80106D10_210C60_TotemPolePound[pole->power];
        }
    }
}

u32 func_80103078_20CFC8_TotemPolePound(omObjData *obj) {
    PoleWork *pole;
    u32 result = 0;
    u32 no = obj->work[1];

    pole = &D_80108300_212250_TotemPolePound[no];
    if (obj->trans.y == D_80106CA0_210BF0_TotemPolePound[no].y) {
        pole->speedY = D_80106CD0_210C20_TotemPolePound[no].speed;
        pole->accelY = D_80106CD0_210C20_TotemPolePound[no].accel;
        pole->power = 2;
        pole->angle = 0.0f;
        pole->angleSpeed = D_80106CF0_210C40_TotemPolePound[no].speed;
        pole->angleAccel = D_80106CF0_210C40_TotemPolePound[no].accel;
        func_80102E4C_20CD9C_TotemPolePound(obj, 0, 0);
    }
    obj->trans.y += pole->speedY;
    pole->speedY += pole->accelY;
    if (obj->trans.y >= 0.0) {
        obj->trans.y = 0.0f;
    }
    obj->rot.y = func_80102B78_20CAC8_TotemPolePound(obj->rot.y, pole->angleSpeed);
    pole->angle += pole->angleSpeed;
    pole->angleSpeed += pole->angleAccel;
    if (pole->angle >= 1080.0) {
        obj->rot.y = 0.0f;
    }
    func_80102FBC_20CF0C_TotemPolePound(pole);
    if (obj->trans.y >= 0.0 && pole->angle >= 1080.0) {
        obj->trans.x = D_80106CA0_210BF0_TotemPolePound[no].x;
        result = 2;
    }
    return result;
}

u32 func_8010326C_20D1BC_TotemPolePound(omObjData *obj) {
    PoleWork *pole = POLE_WORK(obj);
    u32 result = 0;
    f32 top;

    obj->trans.y += pole->speedY;
    pole->speedY += pole->accelY;
    if (obj->trans.y <= pole->goalY) {
        func_8003E560_3F160(pole->anim, 0);
        obj->trans.y = pole->goalY;
        obj->trans.x = D_80106CA0_210BF0_TotemPolePound[obj->work[1]].x;
        obj->rot.y = 0.0f;
        pole->level = pole->level + pole->hit;
        result = 2;
    } else if (obj->trans.y <= -600.0) {
        func_8003E560_3F160(pole->anim, 0);
        obj->trans.y = -600.0f;
        obj->trans.x = D_80106CA0_210BF0_TotemPolePound[obj->work[1]].x;
        obj->rot.y = 0.0f;
        pole->level = 15;
        result = 2;
    } else {
        func_80102FBC_20CF0C_TotemPolePound(pole);
        top = pole->hit;
        if ((f32)(top * 20.0) + pole->goalY < obj->trans.y) {
            func_80102B0C_20CA5C_TotemPolePound(obj->work[1], pole->power);
        }
    }
    return result;
}

void func_80103424_20D374_TotemPolePound(omObjData *obj) {
    PoleWork *pole = POLE_WORK(obj);
    u32 state;

    switch (pole->state) {
        case 1:
            state = func_80103078_20CFC8_TotemPolePound(obj);
            break;
        case 3:
            state = func_8010326C_20D1BC_TotemPolePound(obj);
            break;
        default:
            state = 0;
            break;
    }
    if (state != 0) {
        pole->state = state;
    }
}

void func_801034A4_20D3F4_TotemPolePound(omObjData *obj) {
    PoleWork *pole = POLE_WORK(obj);
    void *data;

    obj->model[0] = func_80018A98_19698(0x390007, 0x6A9);
    data = DataRead(0x390002);
    pole->anim = func_8003D8F0_3E4F0(MODEL(obj->model[0]).hmf, data, 0, "c171t000_DEF");
    func_80029A8C_2A68C(obj->model[0]);
    func_8003E4F4_3F0F4(pole->anim, 1, 1);
    func_8003E560_3F160(pole->anim, 0);
    func_80029AFC_2A6FC(obj->model[0]);
    HuMemMemoryFreePerm(data);
    pole->state = 0;
    pole->level = 0;
    pole->speedY = 0.0f;
    pole->accelY = 0.0f;
    pole->power = 0;
    pole->timer = 0;
    pole->angle = 0.0f;
    pole->angleSpeed = 0.0f;
    pole->angleAccel = 0.0f;
    pole->obj = obj;
    obj->trans.x = D_80106CA0_210BF0_TotemPolePound[obj->work[1]].x;
    obj->trans.y = D_80106CA0_210BF0_TotemPolePound[obj->work[1]].y;
    obj->trans.z = D_80106CA0_210BF0_TotemPolePound[obj->work[1]].z;
    func_80029EDC_2AADC(obj->model[0], 1);
    obj->func = func_80103424_20D374_TotemPolePound;
}

void func_8010363C_20D58C_TotemPolePound(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        UnkActor *actor = &D_801072F0_211240_TotemPolePound[(u16)(i + 5)];
        omObjData *obj = omAddObj(100, 1, 0, -1, func_801034A4_20D3F4_TotemPolePound);

        obj->work[0] = i + 5;
        obj->work[1] = i;
        actor->unk2E = i + 5;
        actor->obj = obj;
    }
}

void func_801036DC_20D62C_TotemPolePound(TotemPlayerWork *work) {
    TotemGame *game = &D_801072C8_211218_TotemPolePound;

    if (game->winnerNum < 4 && game->done == 0) {
        game->winner[game->winnerNum] = work->obj->work[1];
        game->winnerNum++;
    }
}

void func_80103734_20D684_TotemPolePound(TotemPlayerWork *work) {
    s32 type = rand8() * 3 >> 8;

    switch (work->comLevel) {
        case 0:
            work->comHitRate[0] = D_80106F9C_210EEC_TotemPolePound[type][0];
            work->comHitRate[1] = D_80106F9C_210EEC_TotemPolePound[type][1];
            work->comHitRate[2] = D_80106F9C_210EEC_TotemPolePound[type][2];
            break;
        case 1:
            work->comHitRate[0] = D_80106FC0_210F10_TotemPolePound[type][0];
            work->comHitRate[1] = D_80106FC0_210F10_TotemPolePound[type][1];
            work->comHitRate[2] = D_80106FC0_210F10_TotemPolePound[type][2];
            break;
        default:
            work->comLevel = 2;
            work->comHitRate[0] = D_80106FE4_210F34_TotemPolePound[type][0];
            work->comHitRate[1] = D_80106FE4_210F34_TotemPolePound[type][1];
            work->comHitRate[2] = D_80106FE4_210F34_TotemPolePound[type][2];
            break;
    }
    work->comReleaseRate = D_80107008_210F58_TotemPolePound[work->comLevel];
    work->comHoldRate = D_80107014_210F64_TotemPolePound[work->comLevel];
}

void func_80103870_20D7C0_TotemPolePound(TotemPlayerWork *work) {
    work->height = 0.0f;
    work->speed = D_80106E28_210D78_TotemPolePound[work->character].speed;
    work->accel = D_80106E28_210D78_TotemPolePound[work->character].accel;
    work->fallAccel = D_80106E28_210D78_TotemPolePound[work->character].fallAccel;
    work->released = 0;
    work->comTimer = 0;
    work->comRelease = 0;
}

f32 func_801038E4_20D834_TotemPolePound(TotemPlayerWork *work) {
    f32 speed = work->speed;
    f32 rate;

    if (speed > 1.7f) {
        speed = D_800BF7D4_C03D4;
    }
    rate = (speed >= 0.0) ? -35.0f : 35.0f;
    return speed * speed * rate;
}

void func_80103950_20D8A0_TotemPolePound(TotemPlayerWork *work, f32 accel) {
    omObjData *obj = work->obj;
    f32 move = func_801038E4_20D834_TotemPolePound(work);

    obj->trans.y = move + obj->trans.y;
    work->height = move + work->height;
    work->speed = accel + work->speed;
}

f32 func_801039B0_20D900_TotemPolePound(TotemPlayerWork *work) {
    f32 height;
    u32 i;

    func_80103870_20D7C0_TotemPolePound(work);
    height = 0.0f;
    i = 0;
    while (TRUE) {
        height += func_801038E4_20D834_TotemPolePound(work);
        work->speed += work->accel;
        if (work->speed > 0.0) {
            break;
        }
        if (i >= 101) {
            height = 1.0f;
            break;
        } else {
            i++;
        }
    }
    return height;
}

f32 func_80103A4C_20D99C_TotemPolePound(TotemPlayerWork *work) {
    f32 y = PLAYER_POLE(work).obj->trans.y + 600.0;

    if (y < 0.0) {
        y = 0.0f;
    }
    return y;
}

f32 func_80103ABC_20DA0C_TotemPolePound(TotemPlayerWork *work) {
    return PLAYER_POLE(work).obj->rot.y;
}

s32 func_80103AEC_20DA3C_TotemPolePound(TotemPlayerWork *work) {
    f32 y = work->obj->trans.y;

    if (y <= func_80103A4C_20D99C_TotemPolePound(work)) {
        return TRUE;
    }
    return FALSE;
}

s32 func_80103B2C_20DA7C_TotemPolePound(TotemPlayerWork *work) {
    s32 result = FALSE;

    if (work->released == 0 && !(PAD_HOLD(work->obj->work[1]) & 0x8000) && work->speed < 0.0) {
        work->released = 1;
        result = TRUE;
    }
    return result;
}

s32 func_80103BB4_20DB04_TotemPolePound(TotemPlayerWork *work) {
    f32 rate = work->height * 100.0 / work->maxHeight;

    s32 result;

    if (D_80106E70_210DC0_TotemPolePound[work->character][2] < rate) {
        result = 2;
    } else if (D_80106E70_210DC0_TotemPolePound[work->character][1] < rate) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

void func_80103C48_20DB98_TotemPolePound(TotemPlayerWork *work) {
    omObjData *obj = work->obj;
    f32 x;
    f32 y;
    f32 z;
    f32 rate;
    f32 scale;

    x = obj->trans.x;
    y = func_80103A4C_20D99C_TotemPolePound(work);
    z = obj->trans.z;
    if (obj->trans.y - y > 0.0) {
        rate = (obj->trans.y - y) / (work->maxHeight * 2.0);
        if (rate > 0.5) {
            rate = 0.5f;
        }
        scale = 1.0 - rate;
    } else {
        y -= 9.0;
        scale = 1.0f;
    }
    func_80029714_2A314(obj->model[1], x, y, z);
    func_800297E8_2A3E8(obj->model[1], scale, scale, scale);
}

void func_80103D64_20DCB4_TotemPolePound(TotemPlayerWork *work) {
    omObjData *obj = work->obj;
    f32 y = func_80103A4C_20D99C_TotemPolePound(work);
    u8 model;

    model = obj->model[7];
    if (func_80029CE4_2A8E4(model) < func_80029D0C_2A90C(model)) {
        func_80029714_2A314(model, obj->trans.x, y, obj->trans.z);
    }
    model = obj->model[8];
    if (func_80029CE4_2A8E4(model) < func_80029D0C_2A90C(model)) {
        func_80029714_2A314(model, obj->trans.x, y, obj->trans.z);
    }
}

void func_80103E24_20DD74_TotemPolePound(TotemPlayerWork *work) {
    PoleWork *pole = &PLAYER_POLE(work);
    s32 se;
    s32 alpha;
    s32 effect;

    pole->hit = work->power + 1;
    pole->goalY = pole->obj->trans.y - D_80106EB8_210E08_TotemPolePound[work->power];
    switch (work->power) {
        case 0:
            pole->speedY = D_80106EC4_210E14_TotemPolePound[work->character].speed;
            pole->accelY = D_80106EC4_210E14_TotemPolePound[work->character].accel;
            se = 0x284;
            alpha = 16;
            effect = 1;
            break;
        case 1:
            pole->speedY = D_80106EF4_210E44_TotemPolePound[work->character].speed;
            pole->accelY = D_80106EF4_210E44_TotemPolePound[work->character].accel;
            se = 0x284;
            alpha = 32;
            effect = 2;
            break;
        default:
            pole->speedY = D_80106F24_210E74_TotemPolePound[work->character].speed;
            pole->accelY = D_80106F24_210E74_TotemPolePound[work->character].accel;
            se = 0x284;
            alpha = 48;
            effect = 3;
            break;
    }
    pole->power = work->power;
    pole->timer = 0;
    pole->state = 3;
    func_8007959C_7A19C(se);
    func_8003E560_3F160(pole->anim, alpha);
    func_80102E4C_20CD9C_TotemPolePound(pole->obj, effect, 2);
}

void func_80103FAC_20DEFC_TotemPolePound(TotemPlayerWork *work) {
    work->motionTime = 0.0f;
    work->motionSpeed = D_80106F54_210EA4_TotemPolePound[work->character][work->power];
}

s32 func_80103FE4_20DF34_TotemPolePound(TotemPlayerWork *work) {
    return PLAYER_POLE(work).state == 2;
}

s32 func_80104018_20DF68_TotemPolePound(TotemPlayerWork *work) {
    return PLAYER_POLE(work).level >= 15;
}

s32 func_8010404C_20DF9C_TotemPolePound(TotemPlayerWork *work) {
    s32 power = func_80103BB4_20DB04_TotemPolePound(work);

    return rand8() < work->comHitRate[power];
}

u16 func_80104094_20DFE4_TotemPolePound(TotemPlayerWork *work) {
    u16 key = 0;

    if (D_801072C8_211218_TotemPolePound.fps * 2 < ++work->comTimer || rand8() % 5 == 0) {
        work->comTimer = 0;
        key = 0x8000;
    }
    return key;
}

u16 func_80104124_20E074_TotemPolePound(TotemPlayerWork *work) {
    u16 key = 0x8000;

    if (work->comRelease != 0) {
        if (work->speed >= 0.0) {
            work->comRelease = 0;
        }
    } else if (func_8010404C_20DF9C_TotemPolePound(work)) {
        key = 0x2000;
    } else {
        if (rand8() < work->comReleaseRate && work->speed < 0.0) {
            work->comRelease = 1;
        }
        if (rand8() < work->comHoldRate) {
            if (work->comRelease == 0) {
                key = 0;
            }
        }
    }
    return key;
}

void func_80104218_20E168_TotemPolePound(omObjData *obj) {
    TotemPlayerWork *work;
    u16 key;

    func_8010281C_20C76C_TotemPolePound(obj->work[1]);
    work = PLAYER_WORK(obj);
    key = 0;
    switch (work->state) {
        case 9:
            if (work->step != 3) {
                break;
            }
        case 5:
            key = func_80104094_20DFE4_TotemPolePound(work);
            break;
        case 6:
            key = func_80104124_20E074_TotemPolePound(work);
            break;
    }
    if (key != 0) {
        PAD_HOLD(obj->work[1]) = key;
        PAD_PRESS(obj->work[1]) = key;
    }
}

void func_80104334_20E284_TotemPolePound(omObjData *obj) {
    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);

    switch (work->state) {
        case 9:
            if (work->step != 3) {
                break;
            }
        case 5:
            if (PAD_PRESS(obj->work[1]) & 0x8000) {
                func_80103870_20D7C0_TotemPolePound(work);
                func_80102AC0_20CA10_TotemPolePound(obj->work[1], 3);
                func_8010289C_20C7EC_TotemPolePound(obj, 1);
                state = 6;
            }
            break;
        case 6:
            if (PAD_PRESS(obj->work[1]) & 0x2000) {
                work->power = func_80103BB4_20DB04_TotemPolePound(work);
                work->speed = D_80106E28_210D78_TotemPolePound[work->character].speed * 0.1f;
                func_80102AC0_20CA10_TotemPolePound(obj->work[1], 10);
                func_8010289C_20C7EC_TotemPolePound(obj, 2);
                state = 7;
            } else if (func_80103B2C_20DA7C_TotemPolePound(work)) {
                work->speed = D_80106E28_210D78_TotemPolePound[work->character].speed * 0.2f;
            }
            break;
    }
    if (state != 0) {
        work->state = state;
    }
}

u32 func_80104518_20E468_TotemPolePound(omObjData *obj) {
    func_8010289C_20C7EC_TotemPolePound(obj, 7);
    func_80029E80_2AA80(obj->model[0], 2, 2);
    return 2;
}

u32 func_80104558_20E4A8_TotemPolePound(omObjData *obj) {
    func_80102B0C_20CA5C_TotemPolePound(obj->work[1], 2);
    return 0;
}

u32 func_8010457C_20E4CC_TotemPolePound(omObjData *obj) {
    TotemPlayerWork *work = PLAYER_WORK(obj);

    obj->trans.y = func_80103A4C_20D99C_TotemPolePound(work);
    obj->rot.y = func_80103ABC_20DA0C_TotemPolePound(work);
    return 0;
}

u32 func_801045DC_20E52C_TotemPolePound(omObjData *obj) {
    TotemPlayerWork *work = PLAYER_WORK(obj);

    func_801028D8_20C828_TotemPolePound(obj, 0, 0, 30);
    work->step = 1;
    return 9;
}

u32 func_80104630_20E580_TotemPolePound(omObjData *obj) {
    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);

    func_80103950_20D8A0_TotemPolePound(work, work->accel);
    if (func_80103AEC_20DA3C_TotemPolePound(work)) {
        obj->trans.y = func_80103A4C_20D99C_TotemPolePound(work);
        func_80102AC0_20CA10_TotemPolePound(obj->work[1], 4);
        func_8010289C_20C7EC_TotemPolePound(obj, 4);
        work->step = 2;
        state = 9;
    }
    return state;
}

u32 func_801046D0_20E620_TotemPolePound(omObjData *obj) {

    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);

    if (func_8010295C_20C8AC_TotemPolePound(obj) > 26.0) {
        func_80103950_20D8A0_TotemPolePound(work, work->fallAccel);
        if (func_80103AEC_20DA3C_TotemPolePound(work)) {
            obj->trans.y = func_80103A4C_20D99C_TotemPolePound(work);
            func_80103E24_20DD74_TotemPolePound(work);
            func_801029BC_20C90C_TotemPolePound(obj, 7);
            func_801029BC_20C90C_TotemPolePound(obj, 8);
            func_80102AC0_20CA10_TotemPolePound(obj->work[1], 11);
            work->speed = D_80106E28_210D78_TotemPolePound[work->character].speed * 0.6f;
            state = 8;
        }
    }
    return state;
}

u32 func_801047D4_20E724_TotemPolePound(omObjData *obj) {

    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);

    func_80103D64_20DCB4_TotemPolePound(work);
    func_80103950_20D8A0_TotemPolePound(work, work->fallAccel);
    if (func_80103AEC_20DA3C_TotemPolePound(work)) {
        obj->trans.y = func_80103A4C_20D99C_TotemPolePound(work);
        if (func_80103FE4_20DF34_TotemPolePound(work)) {
            if (func_80104018_20DF68_TotemPolePound(work)) {
                func_801036DC_20D62C_TotemPolePound(work);
                func_8007959C_7A19C(0x285);
            }
            func_80103FAC_20DEFC_TotemPolePound(work);
            func_8010289C_20C7EC_TotemPolePound(obj, 3);
            work->step = 5;
            state = 9;
        }
    }
    return state;
}

u32 func_801048A8_20E7F8_TotemPolePound(omObjData *obj) {
    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);
    f32 time;
    f32 end;

    switch (work->step) {
        case 1:
            if (func_80029E3C_2AA3C(obj->model[0]) == -1.0) {
                func_8010289C_20C7EC_TotemPolePound(obj, 0);
                func_80029E80_2AA80(obj->model[0], 2, 2);
                work->step = 0;
                state = 11;
            }
            break;
        case 2:
            if (func_8010295C_20C8AC_TotemPolePound(obj) >= func_80029D0C_2A90C(obj->model[0])) {
                func_801028D8_20C828_TotemPolePound(obj, 0, 0, 20);
                work->step = 3;
            }
            break;
        case 3:
            if (func_80029E3C_2AA3C(obj->model[0]) == -1.0) {
                func_8010289C_20C7EC_TotemPolePound(obj, 0);
                func_80029E80_2AA80(obj->model[0], 2, 2);
                work->step = 0;
                state = 5;
            }
            break;
        case 5:
            time = func_8010295C_20C8AC_TotemPolePound(obj);
            end = func_80029D0C_2A90C(obj->model[0]);
            if (time >= end) {
                work->motionTime = 0.0f;
                work->motionSpeed = 0.0f;
                func_8010289C_20C7EC_TotemPolePound(obj, 0);
                func_80029E80_2AA80(obj->model[0], 2, 2);
                work->step = 0;
                state = 5;
            } else {
                work->motionTime += work->motionSpeed;
                if (work->motionTime > end) {
                    work->motionTime = end;
                }
                func_80029C74_2A874(obj->model[0], work->motionTime);
            }
            break;
        default:
            state = 5;
            break;
    }
    return state;
}

u32 func_80104AB0_20EA00_TotemPolePound(omObjData *obj) {
    u32 motion;

    if (PLAYER_WORK(obj)->winner != 0) {
        func_800298A4_2A4A4(obj->model[0], 4, 4);
        func_800298A4_2A4A4(obj->model[9], 4, 0);
        obj->model[0] = obj->model[9];
        func_800732B0_73EB0(D_80106C70_210BC0_TotemPolePound[gPlayers[obj->work[1]].character] | D_80106C88_210BD8_TotemPolePound[D_80107250_2111A0_TotemPolePound[obj->work[1]].no]);
        motion = 5;
    } else {
        motion = 6;
    }
    func_8010289C_20C7EC_TotemPolePound(obj, motion);
    return 11;
}

void func_80104B98_20EAE8_TotemPolePound(omObjData *obj) {
    TotemPlayerWork *work = PLAYER_WORK(obj);
    u32 state;

    switch (work->state) {
        case 1:
            state = func_80104518_20E468_TotemPolePound(obj);
            break;
        case 2:
            state = func_80104558_20E4A8_TotemPolePound(obj);
            break;
        case 3:
            state = func_8010457C_20E4CC_TotemPolePound(obj);
            break;
        case 4:
            state = func_801045DC_20E52C_TotemPolePound(obj);
            break;
        case 6:
            state = func_80104630_20E580_TotemPolePound(obj);
            break;
        case 7:
            state = func_801046D0_20E620_TotemPolePound(obj);
            break;
        case 8:
            state = func_801047D4_20E724_TotemPolePound(obj);
            break;
        case 9:
            state = func_801048A8_20E7F8_TotemPolePound(obj);
            break;
        case 10:
            state = func_80104AB0_20EA00_TotemPolePound(obj);
            break;
        default:
            state = 0;
            break;
    }
    if (state != 0) {
        work->state = state;
    }
    func_80103C48_20DB98_TotemPolePound(work);
}

void func_80104C9C_20EBEC_TotemPolePound(omObjData *obj) {
    if (D_801072C8_211218_TotemPolePound.done != 0) {
        func_8010281C_20C76C_TotemPolePound(obj->work[1]);
    } else if (PLAYER_WORK(obj)->isCom != 0) {
        func_80104218_20E168_TotemPolePound(obj);
    }
    func_80104334_20E284_TotemPolePound(obj);
    func_80104B98_20EAE8_TotemPolePound(obj);
}

void func_80104D18_20EC68_TotemPolePound(omObjData *obj) {
    u32 no = obj->work[1];
    TotemPlayerWork *work = &D_80108108_212058_TotemPolePound[no];
    u32 character = gPlayers[no].character;
    s32 dir = D_800CD438_CE038[character][1];
    s32 file = D_800CD438_CE038[character][2];

    obj->model[0] = func_80018A98_19698(dir | file, 0x6A9);
    func_80029A8C_2A68C(obj->model[0]);
    func_80029AFC_2A6FC(obj->model[0]);
    func_80018CCC_198CC(obj, 0, dir | D_80106D38_210C88_TotemPolePound[character][0]);
    func_80018CCC_198CC(obj, 1, dir | D_80106D38_210C88_TotemPolePound[character][1]);
    func_80018CCC_198CC(obj, 2, dir | D_80106D38_210C88_TotemPolePound[character][2]);
    func_80018CCC_198CC(obj, 3, dir | D_80106D38_210C88_TotemPolePound[character][3]);
    func_80018CCC_198CC(obj, 4, dir | D_80106D38_210C88_TotemPolePound[character][4]);
    func_80018CCC_198CC(obj, 5, dir | D_80106D38_210C88_TotemPolePound[character][5]);
    func_80018CCC_198CC(obj, 6, dir | D_80106D38_210C88_TotemPolePound[character][6]);
    func_80018CCC_198CC(obj, 7, dir | D_80106D38_210C88_TotemPolePound[character][7]);
    D_80107250_2111A0_TotemPolePound[obj->work[1]].no = 1;
    dir = D_800CD438_CE038[character][1];
    file = D_800CD438_CE038[character][3];
    obj->model[9] = func_80018A98_19698(dir | file, 0x6A9);
    func_80029A8C_2A68C(obj->model[9]);
    func_80029AFC_2A6FC(obj->model[9]);
    func_800298A4_2A4A4(obj->model[9], 4, 4);
    obj->model[1] = func_80018A30_19630(1, 0x4A9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    func_80029A8C_2A68C(obj->model[1]);
    func_80029AFC_2A6FC(obj->model[1]);
    MODEL_ROT(obj, 1, 0.0f, 15.0f, 0.0f);
    obj->model[7] = func_80018A98_19698(12, 0x8AD);
    HmfModelObjAttrSet(obj->model[7], 0x80000000, 0);
    func_80029A8C_2A68C(obj->model[7]);
    func_80029AFC_2A6FC(obj->model[7]);
    MODEL_ROT(obj, 7, 0.0f, 15.0f, 0.0f);
    obj->model[8] = func_80018A98_19698(11, 0x8AD);
    HmfModelObjAttrSet(obj->model[8], 0x80000000, 0);
    func_80029A8C_2A68C(obj->model[8]);
    func_80029AFC_2A6FC(obj->model[8]);
    MODEL_ROT(obj, 8, 0.0f, 15.0f, 0.0f);
    work->state = 0;
    work->character = character;
    work->winner = 0;
    work->maxHeight = func_801039B0_20D900_TotemPolePound(work);
    work->step = 0;
    work->unk2C = 0;
    work->motionTime = 0.0f;
    work->motionSpeed = 0.0f;
    work->obj = obj;
    if (gPlayers[no].flags & 1) {
        work->isCom = 1;
        work->comLevel = gPlayers[no].cpu_difficulty;
        func_80103734_20D684_TotemPolePound(work);
        work->comRelease = 0;
        work->comTimer = 0;
    } else {
        work->isCom = 0;
    }
    obj->trans.x = D_80106DF8_210D48_TotemPolePound[no].x;
    obj->trans.y = D_80106DF8_210D48_TotemPolePound[no].y;
    obj->trans.z = D_80106DF8_210D48_TotemPolePound[no].z;
    func_8010289C_20C7EC_TotemPolePound(obj, 0);
    func_80029E80_2AA80(obj->model[0], 2, 2);
    D_80108290_2121E0_TotemPolePound[no][3] = character + 0x42;
    D_80108290_2121E0_TotemPolePound[no][4] = character + 0x50;
    D_80108290_2121E0_TotemPolePound[no][10] = character + 0x65;
    D_80108290_2121E0_TotemPolePound[no][11] = character + 0x6C;
    func_8010281C_20C76C_TotemPolePound(no);
    func_80029EDC_2AADC(obj->model[0], 1);
    func_80029EDC_2AADC(obj->model[1], 1);
    func_80029EDC_2AADC(obj->model[7], 1);
    func_80029EDC_2AADC(obj->model[8], 1);
    obj->func = func_80104C9C_20EBEC_TotemPolePound;
}

void func_80105210_20F160_TotemPolePound(void) {
    UnkActor *actor;
    omObjData *obj;
    u16 no;
    u32 i;

    for (i = 0; i < 4; i++) {
        no = D_80106D28_210C78_TotemPolePound[i];
        actor = &D_801072F0_211240_TotemPolePound[no];
        obj = omAddObj(200, 10, 60, -1, func_80104D18_20EC68_TotemPolePound);
        obj->work[0] = no;
        obj->work[1] = i;
        actor->unk2E = no;
        actor->obj = obj;
    }
}

void func_801052C8_20F218_TotemPolePound(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        D_800F94A8_FA0A8[i] = 2100.0f;
        D_80102770_103370[i].x = 350.0f;
        D_80102770_103370[i].y = 0.0f;
        D_80102770_103370[i].z = 0.0f;
        D_801013B0_101FB0[i].x = 0.0f;
        D_801013B0_101FB0[i].y = 280.0f;
        D_801013B0_101FB0[i].z = 0.0f;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105368_20F2B8_TotemPolePound);

void func_80105558_20F4A8_TotemPolePound(omObjData *obj) {
    UnkActor *back = &D_801072F0_211240_TotemPolePound[4];
    MgObjWork *work;

    D_80107260_2111B0_TotemPolePound[0] = func_8001A2F8_1AEF8(0x390000);
    back->unk04 = SprCreate(1, 0);
    SprAttrReset(back->unk04, 0, -1);
    SprScaleSet(back->unk04, 0, 1.0f, 1.0f);
    SprAnimSet(back->unk04, 0, D_80107260_2111B0_TotemPolePound[0], 0);
    SprBankSet(back->unk04, 0, 0);
    SprAttrSet(back->unk04, 0, 0x500C);
    SprPosSet(back->unk04, 0, 160, 120);
    func_8008225C_82E5C(back->unk04, 0, 0);
    SprPrioSet(back->unk04, 0, 0xFFF0);
    D_800FC7B0_FD3B0[D_800F8FE0_F9BE0++] = obj;
    work = obj->data = func_80027154_27D54(sizeof(MgObjWork), 0x7918);
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    work->unk03 = 1;
    work->unk04 = 0;
    func_8000BEA4_CAA4(obj, 20.0f);
    func_8000BE8C_CA8C(obj, 1.0f);
    func_8000BF24_CB24(D_800FC7B0_FD3B0[0], 0.0f, -550.0f, -500.0f, 550.0f, 500.0f);
    obj->model[1] = func_80018A98_19698(0x390001, 0x6A9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    func_80029A8C_2A68C(obj->model[1]);
    func_80029AFC_2A6FC(obj->model[1]);
    MODEL_ROT(obj, 1, 0.0f, 0.0f, 0.0f);
    func_80029EDC_2AADC(obj->model[1], 1);
    obj->func = func_80105368_20F2B8_TotemPolePound;
}

void func_80105794_20F6E4_TotemPolePound(void) {
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_801072F0_211240_TotemPolePound[4].obj = omAddObj(10, 4, 0, -1, func_80105558_20F4A8_TotemPolePound);
}

void func_801057DC_20F72C_TotemPolePound(TotemGame *game) {
    if (game->timer % D_80107028_210F78_TotemPolePound == 0) {
        if (D_801013B0_101FB0[0].x < 0.0f) {
            D_801013B0_101FB0[0].x = D_80107020_210F70_TotemPolePound + 0.0f;
        } else {
            D_801013B0_101FB0[0].x = 0.0f - D_80107020_210F70_TotemPolePound;
        }
    }
    if (game->timer % D_8010702C_210F7C_TotemPolePound == 0) {
        if (D_801013B0_101FB0[0].y < 280.0f) {
            D_801013B0_101FB0[0].y = D_80107024_210F74_TotemPolePound + 280.0f;
        } else {
            D_801013B0_101FB0[0].y = 280.0f - D_80107024_210F74_TotemPolePound;
        }
    }
}

void func_801058DC_20F82C_TotemPolePound(void) {
    f32 diffY = D_801013B0_101FB0[0].y - 500.0f;
    f32 diffZ = D_800F94A8_FA0A8[0] - 3300.0f;

    if (ABS_OVER(diffY, 1.0f)) {
        D_801013B0_101FB0[0].y -= diffY * 0.15;
    } else {
        D_801013B0_101FB0[0].y = 500.0f;
    }
    if (ABS_OVER(diffZ, 1.0f)) {
        D_800F94A8_FA0A8[0] -= diffZ * 0.15;
    } else {
        D_800F94A8_FA0A8[0] = 3300.0f;
    }
}

void func_80105A64_20F9B4_TotemPolePound(TotemGame *game) {
    f32 top = 0.0f;
    PoleWork *pole = D_80108300_212250_TotemPolePound;
    f32 diffY;
    f32 diffZ;
    u32 i;

    for (i = 0; i < 4; i++, pole++) {
        if (top < pole->obj->trans.y - 0.0 + 600.0) {
            top = pole->obj->trans.y - 0.0 + 600.0;
        }
    }
    top = 600.0 - top;
    diffY = D_801013B0_101FB0[0].y - (500.0 - top * 200.0 / 600.0);
    diffZ = D_800F94A8_FA0A8[0] - (3300.0 - top * 1200.0 / 600.0);
    if (ABS_OVER(diffY, 20.0f)) {
        D_801013B0_101FB0[0].y -= diffY * 0.07;
    }
    if (ABS_OVER(diffZ, 20.0f)) {
        D_800F94A8_FA0A8[0] -= diffZ * 0.07;
    }
}

void func_80105C64_20FBB4_TotemPolePound(TotemGame *game) {
    TotemPlayerWork *work;
    f32 diffX;
    f32 diffY;
    f32 diffZ;

    if (game->winnerNum != 0) {
        work = &D_80108108_212058_TotemPolePound[game->winner[0]];
        diffX = D_801013B0_101FB0[0].x - work->obj->trans.x;
        diffY = D_801013B0_101FB0[0].y - work->obj->trans.y - 30.0;
        diffZ = D_800F94A8_FA0A8[0] - 700.0f;
        if (ABS_OVER(diffX, 20.0f)) {
            D_801013B0_101FB0[0].x -= diffX * 0.07;
        }
        if (ABS_OVER(diffY, 50.0f)) {
            D_801013B0_101FB0[0].y -= diffY * 0.07;
        }
        if (ABS_OVER(diffZ, 100.0f)) {
            D_800F94A8_FA0A8[0] -= diffZ * 0.07;
        }
    }
}

void func_80105E98_20FDE8_TotemPolePound(void) {
    D_800F94A8_FA0A8[1] = D_800F94A8_FA0A8[0];
    D_801013B0_101FB0[1].x = D_801013B0_101FB0[0].x;
    D_801013B0_101FB0[1].y = D_801013B0_101FB0[0].y;
    D_801013B0_101FB0[1].z = D_801013B0_101FB0[0].z;
    D_80102770_103370[1].x = D_80102770_103370[0].x;
    D_80102770_103370[1].y = D_80102770_103370[0].y;
    D_80102770_103370[1].z = D_80102770_103370[0].z;
}

void func_80105EEC_20FE3C_TotemPolePound(u32 state) {
    PoleWork *pole;
    u32 i;

    if (state < 4) {
        pole = D_80108300_212250_TotemPolePound;
        for (i = 0; i < 4; i++, pole++) {
            pole->state = state;
        }
    }
}

void func_80105F20_20FE70_TotemPolePound(u32 state) {
    TotemPlayerWork *work;
    u32 i;

    if (state < 12) {
        work = D_80108108_212058_TotemPolePound;
        for (i = 0; i < 4; i++, work++) {
            work->state = state;
        }
    }
}

s32 func_80105F54_20FEA4_TotemPolePound(void) {
    s32 result = TRUE;
    PoleWork *pole = D_80108300_212250_TotemPolePound;
    u32 i;

    for (i = 0; i < 4; i++, pole++) {
        if (pole->state != 2) {
            result = FALSE;
            break;
        }
    }
    return result;
}

s32 func_80105F90_20FEE0_TotemPolePound(u32 state) {
    s32 result = TRUE;
    TotemPlayerWork *work = D_80108108_212058_TotemPolePound;
    u32 i;

    for (i = 0; i < 4; i++, work++) {
        if (work->state != state) {
            result = FALSE;
            break;
        }
    }
    return result;
}

void func_80105FC8_20FF18_TotemPolePound(TotemGame *game) {
    u32 a;
    u32 b;
    u32 temp;
    u32 i;

    for (i = 0; i < 30; i++) {
        a = rand8() * game->winnerNum >> 8;
        b = rand8() * game->winnerNum >> 8;
        temp = game->winner[a];
        game->winner[a] = game->winner[b];
        game->winner[b] = temp;
    }
}

u32 func_80106064_20FFB4_TotemPolePound(TotemGame *game) {
    u32 state;

    if (D_80107030_210F80_TotemPolePound == 0) {
        func_8007959C_7A19C(0x4B0);
        PlayMusic(0x1D);
        D_80107030_210F80_TotemPolePound = 1;
    }
    if (game->fps * 1.5 < ++game->timer) {
        game->timer = 0;
        func_8007959C_7A19C(0x283);
        state = 2;
    } else {
        state = 0;
    }
    return state;
}

u32 func_8010610C_21005C_TotemPolePound(TotemGame *game) {
    if (game->fps * 2.5 < ++game->timer) {
        game->timer = 0;
        func_80105EEC_20FE3C_TotemPolePound(1);
        func_80105F20_20FE70_TotemPolePound(3);
        func_801052C8_20F218_TotemPolePound();
        func_8007959C_7A19C(0x286);
        return 3;
    }
    if (game->timer == game->fps * 0.5) {
        func_80105F20_20FE70_TotemPolePound(1);
    }
    func_801057DC_20F72C_TotemPolePound(game);
    return 0;
}

u32 func_801061FC_21014C_TotemPolePound(TotemGame *game) {
    u32 state;

    func_801058DC_20F82C_TotemPolePound();
    state = 0;
    if (D_800F94A8_FA0A8[0] == 3300.0f && D_801013B0_101FB0[0].y == 500.0f && func_80105F54_20FEA4_TotemPolePound()) {
        func_80079868_7A468();
        state = 4;
        func_8007959C_7A19C(0x287);
    }
    return state;
}

u32 func_80106294_2101E4_TotemPolePound(TotemGame *game) {
    u32 state = 0;

    if (game->fps * 0.5 < ++game->timer) {
        if (func_80105F90_20FEE0_TotemPolePound(11)) {
            game->timer = 0;
            func_800691FC_69DFC(0);
            state = 5;
        }
    } else if (game->timer == game->fps * 0.2) {
        func_80105F20_20FE70_TotemPolePound(4);
    }
    return state;
}

u32 func_80106384_2102D4_TotemPolePound(TotemGame *game) {
    if (func_80069538_6A138() == 0) {
        func_800691FC_69DFC(10, game->time, 160, 28);
        func_80105F20_20FE70_TotemPolePound(5);
        return 6;
    }
    return 0;
}

u32 func_801063D0_210320_TotemPolePound(TotemGame *game) {
    u32 state = 0;

    if (game->winnerNum != 0) {
        game->timer = 0;
        if (game->winnerNum != 1) {
            func_80105FC8_20FF18_TotemPolePound(game);
        }
        D_80108108_212058_TotemPolePound[game->winner[0]].winner = 1;
        func_8006D518_6E118();
        func_800691FC_69DFC(3);
        func_800794A8_7A0A8(40);
        game->done = 1;
        state = 7;
    } else if (++game->timer > game->fps) {
        game->timer = 0;
        game->time--;
        func_8006D4D0_6E0D0(game->time);
        if (game->time == 0) {
            game->done = 1;
            func_8006D518_6E118();
            _CheckFlag(12);
            func_800691FC_69DFC(3);
            func_800794A8_7A0A8(40);
            state = 7;
        }
    }
    func_80105A64_20F9B4_TotemPolePound(game);
    return state;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801064CC_21041C_TotemPolePound);

u32 func_8010661C_21056C_TotemPolePound(TotemGame *game) {
    u32 state;

    if (_CheckFlag(12)) {
        if (++game->timer > game->fps) {
            state = 9;
            game->timer = 0;
        } else {
            state = 0;
        }
    } else {
        if (D_80107032_210F82_TotemPolePound == 0) {
            if (game->fps * 4 < ++game->timer) {
                game->timer = 0;
                state = 9;
            } else {
                state = 0;
            }
        } else {
            if (game->fps * 4 < ++game->timer) {
                game->timer = 0;
                state = 9;
            } else {
                state = 0;
            }
        }
        func_80105C64_20FBB4_TotemPolePound(game);
    }
    return state;
}

void func_801066EC_21063C_TotemPolePound(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80106710_210660_TotemPolePound(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_801066EC_21063C_TotemPolePound;
    }
}

void func_80106748_210698_TotemPolePound(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        obj->func = func_80106710_210660_TotemPolePound;
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
    }
}

void func_801067A0_2106F0_TotemPolePound(omObjData *obj) {
    TotemGame *game = &D_801072C8_211218_TotemPolePound;
    u32 state;

    switch (D_80108288_2121D8_TotemPolePound) {
        case 1:
            state = func_80106064_20FFB4_TotemPolePound(game);
            break;
        case 2:
            state = func_8010610C_21005C_TotemPolePound(game);
            break;
        case 3:
            state = func_801061FC_21014C_TotemPolePound(game);
            break;
        case 4:
            state = func_80106294_2101E4_TotemPolePound(game);
            break;
        case 5:
            state = func_80106384_2102D4_TotemPolePound(game);
            break;
        case 6:
            state = func_801063D0_210320_TotemPolePound(game);
            break;
        case 7:
            state = func_801064CC_21041C_TotemPolePound(game);
            break;
        case 8:
            state = func_8010661C_21056C_TotemPolePound(game);
            break;
        case 9:
            InitFadeOut(0, 20);
            obj->func = func_80106710_210660_TotemPolePound;
            state = 10;
            break;
        default:
            state = 0;
            break;
    }
    if (state != 0) {
        D_80108288_2121D8_TotemPolePound = state;
    }
    func_80105E98_20FDE8_TotemPolePound();
}

void func_801068B0_210800_TotemPolePound(omObjData *obj) {
    TotemGame *game;

    func_80106BC0_210B10_TotemPolePound();
    func_80106C44_210B94_TotemPolePound();
    func_800B0EF0_B1AF0(&D_801072C8_211218_TotemPolePound, 0, sizeof(TotemGame));
    func_800B0EF0_B1AF0(D_80108300_212250_TotemPolePound, 0, sizeof(PoleWork) * 16);
    func_800B0EF0_B1AF0(D_80108108_212058_TotemPolePound, 0, sizeof(TotemPlayerWork) * 16);
    func_800B0EF0_B1AF0(D_80108290_2121E0_TotemPolePound, 0, sizeof(s16) * 14 * 4);
    func_80105794_20F6E4_TotemPolePound();
    func_80102E10_20CD60_TotemPolePound();
    func_8010363C_20D58C_TotemPolePound();
    func_80105210_20F160_TotemPolePound();
    game = &D_801072C8_211218_TotemPolePound;
    game->fps = 30;
    game->time = 30;
    game->timer = 0;
    game->done = 0;
    game->winnerNum = 0;
    D_80108288_2121D8_TotemPolePound = 1;
    InitFadeIn(0, 16);
    obj->func = func_801067A0_2106F0_TotemPolePound;
    func_801052C8_20F218_TotemPolePound();
}

const s16 D_80107244_211194_TotemPolePound[] = { -0x7DA0, -0x7D9F, -0x7D9E, 0 };

void func_801069A0_2108F0_TotemPolePound(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(50);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, -20.0f, 64.0f, 99.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, func_80079FF4_7ABF4);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    func_80018E30_19A30(2);
    func_80018F58_19B58(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 22.386f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(1, 22.386f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_801068B0_210800_TotemPolePound);
    omAddObj(1000, 0, 0, -1, func_80106748_210698_TotemPolePound);
    func_8007273C_7333C(D_80107244_211194_TotemPolePound, 0);
    func_8007273C_7333C(D_80107244_211194_TotemPolePound, 1);
}
