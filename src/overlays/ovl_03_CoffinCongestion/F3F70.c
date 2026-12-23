#include "common.h"
#include "types.h"
#include "game/board.h"
#include "game/gamemes.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"

#define COFFIN(obj) ((CoffinWork *)((MgObjWork *)(obj)->data)->unkB0)

#define PLAYER_DATA(obj) ((MgPlayerData *)(obj)->data)

#define HANG_IF(cond)      \
    if (cond) {            \
        while (TRUE) {     \
        }                  \
    }

typedef struct CoffinWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s16 id;
    /* 0x0E */ s16 alpha;
    /* 0x10 */ s16 step;
    /* 0x12 */ s16 item;
    /* 0x14 */ omObjData *player;
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 count;
    /* 0x1C */ s16 itemStep;
    /* 0x1E */ s16 opened;
    /* 0x20 */ f32 baseY;
    /* 0x24 */ f32 angle;
    /* 0x28 */ char unk28[8];
} CoffinWork; // sizeof 0x30

typedef void (*CoffinFunc)(omObjData *, CoffinWork *);

typedef struct CoffinState {
    /* 0x00 */ s16 phase;
    /* 0x02 */ s16 prevPhase;
    /* 0x04 */ s32 slot;
    /* 0x08 */ CoffinWork *slots[6];
} CoffinState;

typedef struct CoffinHit {
    /* 0x00 */ f32 stickX;
    /* 0x04 */ s16 objNo;
} CoffinHit;

typedef struct CoffinMotion {
    /* 0x00 */ s32 file;
    /* 0x04 */ s16 frames;
    /* 0x06 */ s16 loopStart;
} CoffinMotion;

typedef struct CoffinObjSetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 file;
    /* 0x14 */ s32 attr;
    /* 0x18 */ u16 type;
    /* 0x1A */ u8 modelNum;
    /* 0x1B */ u8 motionNum;
} CoffinObjSetup; // sizeof 0x1C

typedef struct ComTarget {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 stickY;
    /* 0x10 */ s32 wait;
} ComTarget;

typedef struct ComWork {
    /* 0x00 */ u16 mode;
    /* 0x02 */ u16 flags;
    /* 0x04 */ ComTarget *target;
    /* 0x08 */ s8 wait;
    /* 0x09 */ s8 character;
    /* 0x0A */ s16 level;
    /* 0x0C */ s16 walkStep;
    /* 0x0E */ s16 walkTimer;
    /* 0x10 */ s16 endStep;
    /* 0x12 */ s16 endTimer;
} ComWork; // sizeof 0x14

typedef void (*ComFunc)(omObjData *, MgPlayerData *, ComWork *);

typedef struct PlayerMotionSetup {
    /* 0x00 */ u16 no;
    /* 0x04 */ s32 file;
    /* 0x08 */ u16 attr;
    /* 0x0A */ u16 loopStart;
} PlayerMotionSetup;

typedef struct PlayerModelSetup {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 attr;
} PlayerModelSetup;

typedef struct GameWork {
    /* 0x00 */ u16 mode;
    /* 0x02 */ u16 nextMode;
    /* 0x04 */ s16 step;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 time;
    /* 0x0C */ s16 item;
    /* 0x0E */ s16 winner;
    /* 0x10 */ s32 frame;
} GameWork;

typedef struct PadSave {
    /* 0x00 */ u16 press;
    /* 0x02 */ u16 hold;
    /* 0x04 */ s8 stickX;
    /* 0x05 */ s8 stickY;
} PadSave;

typedef struct CameraSetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 fov;
    /* 0x1C */ s16 viewport[4];
    /* 0x24 */ s16 scissor[4];
    /* 0x2C */ s32 file;
    /* 0x30 */ s16 espId;
} CameraSetup; // sizeof 0x34

typedef struct LightSetup {
    /* 0x00 */ u8 dir[4];
    /* 0x04 */ f32 color[3];
} LightSetup;

extern Process *D_80106E00_F8510_CoffinCongestion;
extern s16 D_80106DF8_F8508_CoffinCongestion;
extern s16 D_80106DFC_F850C_CoffinCongestion;
extern GameWork D_80106DF0_F8500_CoffinCongestion;

void func_80105A98_F71A8_CoffinCongestion(void);
void func_8010657C_F7C8C_CoffinCongestion(u16 mode);
Process* func_801065A8_F7CB8_CoffinCongestion();
s16 func_801065B4_F7CC4_CoffinCongestion(void);
s16 func_801065EC_F7CFC_CoffinCongestion(void);
void func_801057A0_F6EB0_CoffinCongestion(void);
void func_80105600_F6D10_CoffinCongestion(void);

extern CoffinObjSetup D_80106600_F7D10_CoffinCongestion[];
extern s32 D_801068F4_F8004_CoffinCongestion[];
extern CoffinMotion D_8010691C_F802C_CoffinCongestion[];
extern Vec D_80106944_F8054_CoffinCongestion[];
extern CoffinFunc D_8010698C_F809C_CoffinCongestion[];
extern CoffinFunc D_801069AC_F80BC_CoffinCongestion[];
extern CoffinFunc D_801069CC_F80DC_CoffinCongestion[];
extern CoffinFunc D_801069EC_F80FC_CoffinCongestion[];
extern omObjFunc D_80106A0C_F811C_CoffinCongestion[];
extern Vec D_80106A30_F8140_CoffinCongestion;
extern ComTarget D_80106A3C_F814C_CoffinCongestion[];
extern ComTarget D_80106AB4_F81C4_CoffinCongestion;
extern ComTarget D_80106AC8_F81D8_CoffinCongestion;
extern u8 D_80106ADC_F81EC_CoffinCongestion[][4];
extern PlayerMotionSetup D_80106AEC_F81FC_CoffinCongestion[];
extern PlayerModelSetup D_80106BA0_F82B0_CoffinCongestion[];
extern ComFunc D_80106BE8_F82F8_CoffinCongestion[];
extern ComFunc D_80106BF8_F8308_CoffinCongestion[];
extern CameraSetup D_80106C20_F8330_CoffinCongestion[];
extern LightSetup D_80106C54_F8364_CoffinCongestion[];
extern s16 D_80106C74_F8384_CoffinCongestion[];
extern s16 D_80106C80_F8390_CoffinCongestion[];
extern s32 D_80106C8C_F839C_CoffinCongestion;
extern s16 D_80106C90_F83A0_CoffinCongestion[][6];
extern s16 D_80106CCC_F83DC_CoffinCongestion[];
extern omObjFunc D_80106CD8_F83E8_CoffinCongestion[];
extern omObjData **D_80106DB0_F84C0_CoffinCongestion[];
extern omObjData **D_80106DB4_F84C4_CoffinCongestion[];
extern CoffinState D_80106DB8_F84C8_CoffinCongestion;
extern CoffinHit D_80106DD8_F84E8_CoffinCongestion;
extern omObjData **D_80106DE0_F84F0_CoffinCongestion[];
extern PadSave D_80106E04_F8514_CoffinCongestion[];
extern u16 D_8010163C_10223C[];
extern u16 D_800CAFB0[];
extern u16 D_800CAFD8[];
extern u16 D_800CAFE4[];
extern u8 D_80102720_103320;
extern f32 D_80101078_101C78;
extern f32 D_800F8410_F9010;
void func_80076BD0_777D0(u16 group, u16 num);
omObjData **func_80076D80_77980(s16 group);
omObjData *func_80076D98_77998(s16 group, u16 no);
void func_8000C024_CC24(omObjData *obj, u8 index, s8 value);
void func_800191D4_19DD4(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);
void func_80007790_8390(omObjData *obj);
void func_8000C6FC_D2FC(omObjData *obj, u32 dir, s32 file, u16 player, s32 attr1, s32 attr2);
void func_80019F0C_1AB0C(omObjData *obj, u16 no, s32 file, s32 attr, u16 loopStart);
void func_8000E0C0_ECC0(MgPlayerData *data, s32 type, void *func);
void func_8000C3B8_CFB8(void);
void func_8000C3C8_CFC8(void);
void func_80079868_7A468(void);
void func_8002864C_2924C(void);
s32 func_80078EA8_79AA8(void);
void func_800B33E0_B3FE0(Vec *vec);
void func_8007A7FC_7B3FC(void *arg0);
void func_8007A27C_7AE7C(s32 prio, s16 group, void *func, f32 fov, Vec *pos, Vec *rot);
u16 func_80018A64_19664(s32 file, s32 attr);
void func_8002F290_2FE90(void *arg0, u16 arg1);
void func_8002F1A4_2FDA4(void);
u16 func_80106570_F7C80_CoffinCongestion(void);
void func_801065C0_F7CD0_CoffinCongestion(s16 player, s16 item);
void func_80106534_F7C44_CoffinCongestion(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold);
void func_801034F8_F4C08_CoffinCongestion(f32 x, f32 y, f32 z);
void func_8010609C_F77AC_CoffinCongestion(Vec *vec);
f32 func_801055EC_F6CFC_CoffinCongestion(void);
s32 func_801049FC_F610C_CoffinCongestion(omObjData *obj, MgObjWork *hit);
s32 func_8010499C_F60AC_CoffinCongestion(omObjData *obj, MgObjWork *hit);
s32 func_80104A7C_F618C_CoffinCongestion(omObjData *obj);
s32 func_80104AD4_F61E4_CoffinCongestion(omObjData *obj);

f32 func_8002CA14_2D614(s16 motion);

s32 func_80102860_F3F70_CoffinCongestion(omObjData *obj, s32 motion) {
    MgObjWork *data = obj->data;

    if (data->unk1C != motion) {
        data->unk1C = motion;
        if (D_8010691C_F802C_CoffinCongestion[motion].loopStart < 0) {
            func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 5, 0);
        } else {
            func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 5, 2);
            func_80029FBC_2ABBC(obj->model[0], D_8010691C_F802C_CoffinCongestion[motion].loopStart);
        }
        return 1;
    }
    return 0;
}

void func_80102944_F4054_CoffinCongestion(CoffinWork *work, Vec *pos) {
    D_80106DB8_F84C8_CoffinCongestion.slot++;
    if (D_80106DB8_F84C8_CoffinCongestion.slot >= 6) {
        D_80106DB8_F84C8_CoffinCongestion.slot -= 6;
    }
    D_80106DB8_F84C8_CoffinCongestion.slots[D_80106DB8_F84C8_CoffinCongestion.slot] = work;
    func_800B3170_B3D70(pos, &D_80106944_F8054_CoffinCongestion[D_80106DB8_F84C8_CoffinCongestion.slot]);
}

void func_801029C0_F40D0_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (work->timer++ >= 46) {
        if (work->alpha < 6) {
            func_8007959C_7A19C(0x134);
        }
        work->alpha += 6;
    }
}

void func_80102A20_F4130_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (D_80106DB8_F84C8_CoffinCongestion.phase == 2) {
        omSetTra(obj, (u8)(rand8() % 10) - 5 + work->pos.x, work->pos.y, (u8)(rand8() % 10) - 5 + work->pos.z);
    } else {
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    }
}

void func_80102B28_F4238_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (work->step == 0) {
        if (work->count++ >= 61) {
            work->count = 0;
            work->step++;
            func_8007959C_7A19C(0x138);
        }
    } else {
        work->alpha -= 6;
    }
}

void func_80102B90_F42A0_CoffinCongestion(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    if (D_8010698C_F809C_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()] != NULL) {
        D_8010698C_F809C_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()](obj, work);
    }
    if (work->alpha < 0) {
        work->alpha = 0;
    }
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    func_8002D0A0_2DCA0(obj->model[0], work->alpha);
}

void func_80102C44_F4354_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (work->timer++ >= 46) {
        work->alpha += 6;
    }
}

void func_80102C74_F4384_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    f32 x;

    switch (D_80106DB8_F84C8_CoffinCongestion.phase) {
        case 1:
            if (D_80106DB8_F84C8_CoffinCongestion.phase != D_80106DB8_F84C8_CoffinCongestion.prevPhase) {
                func_8007959C_7A19C(0x135);
            }
            obj->trans.x -= 15.0f;
            x = work->pos.x - 150.0f;
            if (obj->trans.x < x) {
                obj->trans.x = x;
            }
            break;
        case 2:
            if (D_80106DB8_F84C8_CoffinCongestion.phase != D_80106DB8_F84C8_CoffinCongestion.prevPhase) {
                func_8007959C_7A19C(0x137);
            }
            omSetTra(obj, (u8)(rand8() % 10) - 5 + work->pos.x, work->pos.y, (u8)(rand8() % 10) - 5 + work->pos.z);
            break;
        case 3:
            if (D_80106DB8_F84C8_CoffinCongestion.phase != D_80106DB8_F84C8_CoffinCongestion.prevPhase) {
                func_8007959C_7A19C(0x136);
            }
            obj->trans.x += 30.0f;
            x = work->pos.x;
            if (obj->trans.x > x) {
                obj->trans.x = x;
            }
            break;
    }
}

void func_80102E64_F4574_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (work->opened == 1) {
        func_8007959C_7A19C(0x135);
        func_80079D10_7A910(PLAYER_DATA(work->player)->unk59, 10, 0, 10);
        func_801065C0_F7CD0_CoffinCongestion(PLAYER_DATA(work->player)->unk59, D_80106DB8_F84C8_CoffinCongestion.slots[work->id - 6]->item);
    }
}

void func_80102EE0_F45F0_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (work->opened == 1) {
        work->alpha -= 6;
        if (work->alpha < 0) {
            work->alpha = 0;
        }
    }
}

void func_80102F10_F4620_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    f32 x;

    if (work->opened == 1) {
        work->alpha -= 6;
        if (work->alpha < 0) {
            work->alpha = 0;
        }
    } else {
        switch (work->step) {
            case 0:
                if (work->count++ >= 31) {
                    work->count = 0;
                    if (func_801065EC_F7CFC_CoffinCongestion() < 0) {
                        work->step = 2;
                    } else {
                        work->step++;
                        func_8007959C_7A19C(0x135);
                    }
                }
                break;
            case 1:
                obj->trans.x -= 15.0f;
                x = work->pos.x - 150.0f;
                if (obj->trans.x < x) {
                    obj->trans.x = x;
                    work->step++;
                }
                work->count++;
                break;
            case 2:
                if (work->count++ >= 31) {
                    work->count = 0;
                    work->step++;
                }
                break;
            default:
                work->alpha -= 6;
                break;
        }
    }
}

void func_80103080_F4790_CoffinCongestion(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    if (D_801069AC_F80BC_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()] != NULL) {
        D_801069AC_F80BC_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()](obj, work);
    }
    if (work->alpha < 0) {
        work->alpha = 0;
    }
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    func_8002D0A0_2DCA0(obj->model[0], work->alpha);
}

void func_80103134_F4844_CoffinCongestion(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);
    omObjData *coffin = D_80106DB0_F84C0_CoffinCongestion[0][work->id - 6];

    work->alpha = COFFIN(coffin)->alpha;
    omSetTra(obj, coffin->trans.x, -3.0f, coffin->trans.z);
    func_8002D0A0_2DCA0(obj->model[0], work->alpha);
}

void func_801031AC_F48BC_CoffinCongestion(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    obj->trans.x = ((u8)(rand8() % 100) - 50) * 0.05f + work->pos.x;
    obj->trans.z = ((u8)(rand8() % 100) - 50) * 0.05f + work->pos.z;
    func_8002D0A0_2DCA0(obj->model[0], rand8() & 0x3F);
}

void func_801032B8_F49C8_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (work->step != 0) {
        work->alpha += 6;
    }
}

void func_801032D8_F49E8_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (D_80106DB8_F84C8_CoffinCongestion.phase != 2) {
        work->count = 1;
    } else if (work->count == 1) {
        func_80102944_F4054_CoffinCongestion(work, &work->pos);
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        work->count = 0;
    }
}

void func_80103350_F4A60_CoffinCongestion(omObjData *obj) {
    CoffinWork *work = obj->data;

    work->alpha -= 6;
    if (work->alpha < 0) {
        work->alpha = 0;
        work->id = 0;
    }
    func_8002D0A0_2DCA0(obj->model[0], work->alpha);
}

void func_80103398_F4AA8_CoffinCongestion(s32 item) {
    omObjData *obj;
    CoffinWork *work;
    s32 i;

    if (D_80106DB4_F84C4_CoffinCongestion[0] == NULL) {
        func_80076BD0_777D0(2, 6);
        D_80106DB4_F84C4_CoffinCongestion[0] = func_80076D80_77980(2);
        for (i = 0; i < 6; i++) {
            obj = omAddObj(4, 1, 0, 2, func_80103350_F4A60_CoffinCongestion);
            D_80106DB4_F84C4_CoffinCongestion[0][i] = obj;
            work = func_80027154_27D54(sizeof(CoffinWork), 0x7918);
            func_800B0EF0_B1AF0(work, 0, sizeof(CoffinWork));
            obj->data = work;
            obj->model[0] = func_80018A30_19630(D_801068F4_F8004_CoffinCongestion[item], 0x2A9);
            func_8002D124_2DD24(obj->model[0]);
            func_8002D0A0_2DCA0(obj->model[0], 0);
        }
    }
}

omObjData *func_801034B0_F4BC0_CoffinCongestion(void) {
    omObjData *obj;
    s32 i;

    for (i = 0; i < 6; i++) {
        obj = D_80106DB4_F84C4_CoffinCongestion[0][i];
        if (((CoffinWork *)obj->data)->id == 0) {
            return obj;
        }
    }
    return NULL;
}

void func_801034F8_F4C08_CoffinCongestion(f32 x, f32 y, f32 z) {
    omObjData *obj = func_801034B0_F4BC0_CoffinCongestion();
    CoffinWork *work;

    if (obj != NULL) {
        omSetTra(obj, x, y, z);
        work = obj->data;
        work->alpha = 192;
        work->id = 1;
    }
}

void func_80103578_F4C88_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    Vec dir;
    CoffinWork *door;

    if (work->timer++ >= 30) {
        if (work->opened == 0) {
            work->alpha -= 6;
            return;
        }
        switch (work->itemStep) {
            case 0:
                door = COFFIN(D_80106DB0_F84C0_CoffinCongestion[0][26]);
                door->player = obj;
                if (door->step == 0) {
                    door->step++;
                }
                func_80103398_F4AA8_CoffinCongestion(work->item);
                work->itemStep++;
                break;
            case 1:
                obj->trans.y += 10.0f;
                if (obj->trans.y > 300.0f) {
                    work->baseY = obj->trans.y;
                    work->itemStep++;
                }
                if (work->count++ % 5 == 0) {
                    func_801034F8_F4C08_CoffinCongestion(obj->trans.x, obj->trans.y, obj->trans.z);
                }
                break;
            case 2:
                obj->trans.y = func_800B83C0_B8FC0(work->angle) * 30.0f + work->baseY;
                work->angle += 12.0f;
                if (work->angle > 360.0f) {
                    work->angle -= 360.0f;
                }
                if (work->timer >= 91) {
                    func_8007959C_7A19C(0x12E);
                    work->itemStep++;
                }
                if (work->count++ % 5 == 0) {
                    func_801034F8_F4C08_CoffinCongestion(obj->trans.x, obj->trans.y, obj->trans.z);
                }
                break;
            case 3:
                func_800B3160_B3D60(&dir, -obj->trans.x, 0.0f, -obj->trans.z);
                if (func_800B33B0_B3FB0(&dir) > 16.0f) {
                    func_8010609C_F77AC_CoffinCongestion(&dir);
                    func_800B3240_B3E40(&dir, 16.0f, &dir);
                    omSetTra(obj, obj->trans.x + dir.x, obj->trans.y + dir.y, obj->trans.z + dir.z);
                } else {
                    work->itemStep++;
                }
                if (work->count++ % 5 == 0) {
                    func_801034F8_F4C08_CoffinCongestion(obj->trans.x, obj->trans.y, obj->trans.z);
                }
                break;
            case 4:
                obj->trans.y = func_800B83C0_B8FC0(work->angle) * 30.0f + work->baseY;
                work->angle += 12.0f;
                if (work->angle > 360.0f) {
                    work->angle -= 360.0f;
                }
                break;
        }
    }
}

void func_80103884_F4F94_CoffinCongestion(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    if (D_801069CC_F80DC_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()] != NULL) {
        D_801069CC_F80DC_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()](obj, work);
    }
    if (work->alpha < 0) {
        work->alpha = 0;
    }
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    func_8002D0A0_2DCA0(obj->model[0], work->alpha);
}

void func_80103938_F5048_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    switch (work->step) {
        case 1:
            func_80102860_F3F70_CoffinCongestion(obj, 1);
            obj->rot.y = 180.0f;
            obj->trans.z -= 25.0f;
            if (obj->trans.z < 210.0f) {
                obj->rot.y = -90.0f;
                work->baseY = -10.0f;
                work->step++;
            }
            break;
        case 2:
            func_80102860_F3F70_CoffinCongestion(obj, 2);
            obj->trans.x -= 8.6f;
            obj->trans.y = 200.0f - work->baseY * work->baseY * 2.2f;
            work->baseY += 1.0f;
            if (work->baseY > 10.0f) {
                obj->rot.y = -45.0f;
                work->step++;
            }
            break;
        case 3:
            obj->rot.y = 0.0f;
            func_80102860_F3F70_CoffinCongestion(obj, 3);
            work->step++;
            break;
        case 0:
        case 4:
            break;
    }
}

void func_80103AB8_F51C8_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (D_80106DB8_F84C8_CoffinCongestion.phase != 2) {
        if (work->timer == 0) {
            D_80106DB8_F84C8_CoffinCongestion.slot += (u8)(rand8() % 3) + 1;
            if (D_80106DB8_F84C8_CoffinCongestion.slot >= 6) {
                D_80106DB8_F84C8_CoffinCongestion.slot -= 6;
            }
            work->timer = 1;
        }
    } else if (work->timer == 1) {
        func_80102944_F4054_CoffinCongestion(work, &work->pos);
        if (work->pos.z < 0.0f) {
            work->pos.z = -290.0f;
        } else {
            work->pos.z = 210.0f;
        }
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        work->timer = 0;
    }
}

void func_80103BD8_F52E8_CoffinCongestion(omObjData *obj, CoffinWork *work) {
    if (work->opened == 1) {
        if (work->step++ >= 120) {
            if (work->step == 121) {
                func_8007959C_7A19C(0x13C);
            }
            func_80102860_F3F70_CoffinCongestion(obj, 4);
        }
    } else if (work->step++ >= 94) {
        switch (work->count) {
            case 0:
                func_80102860_F3F70_CoffinCongestion(obj, 1);
                if (obj->trans.x < func_801055EC_F6CFC_CoffinCongestion()) {
                    work->baseY = -5.0f;
                } else {
                    work->baseY = 5.0f;
                }
                work->count++;
                break;
            case 1:
                obj->trans.x += work->baseY;
                work->baseY *= 0.98f;
                obj->trans.z += 10.0f;
                if (obj->trans.z > 1000.0f) {
                    work->count++;
                }
                break;
        }
    }
}

void func_80103D50_F5460_CoffinCongestion(omObjData *obj) {
    if (D_801069EC_F80FC_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()] != NULL) {
        D_801069EC_F80FC_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()](obj, COFFIN(obj));
    }
    func_80029714_2A314(obj->model[1], obj->trans.x, 3.0f, obj->trans.z);
}

void func_80103DE0_F54F0_CoffinCongestion(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    switch (work->step) {
        case 1:
            omSetTra(obj, work->player->trans.x, work->player->trans.y, work->player->trans.z);
            func_80029714_2A314(obj->model[work->timer], work->player->trans.x, work->player->trans.y + 180.0f, work->player->trans.z);
            func_80029FE4_2ABE4(obj->model[work->timer], (u8)(rand8() % 50) * 0.1f + 1.0f);
            func_800298A4_2A4A4(obj->model[work->timer], 4, 0);
            work->timer++;
            if (work->timer >= 6) {
                work->timer -= 6;
            }
            work->step++;
            break;
        case 2:
        case 3:
            work->step++;
            break;
        case 4:
            work->step = 1;
            break;
    }
}

void func_80103F88_F5698_CoffinCongestion(void) {
    omObjData *obj;
    MgObjWork *data;
    CoffinWork *work;
    s32 i;
    s32 j;

    func_80076BD0_777D0(1, 27);
    D_80106DB0_F84C0_CoffinCongestion[0] = func_80076D80_77980(1);
    D_800F8FE0_F9BE0 = 0;
    for (i = 0; i < 27; i++) {
        obj = omAddObj(3, D_80106600_F7D10_CoffinCongestion[i].modelNum, D_80106600_F7D10_CoffinCongestion[i].motionNum, 1, D_80106A0C_F811C_CoffinCongestion[D_80106600_F7D10_CoffinCongestion[i].type]);
        D_80106DB0_F84C0_CoffinCongestion[0][i] = obj;
        data = func_80027154_27D54(sizeof(MgObjWork), 0x7918);
        func_800B0EF0_B1AF0(data, 0, sizeof(MgObjWork));
        data->unk03 = 1;
        data->unk08 = 0.5f;
        data->unk10 = 20.0f;
        data->unk04 = i;
        obj->data = data;
        D_800FC7B0_FD3B0[D_800F8FE0_F9BE0++] = obj;
        work = func_80027154_27D54(sizeof(CoffinWork), 0x7918);
        func_800B0EF0_B1AF0(work, 0, sizeof(CoffinWork));
        data->unkB0 = work;
        if (i >= 20 && i < 25) {
            work->item = D_800CAFB0[i];
            D_80106600_F7D10_CoffinCongestion[i].file = D_801068F4_F8004_CoffinCongestion[work->item];
        } else {
            work->item = -1;
        }
        obj->model[0] = func_80018A30_19630(D_80106600_F7D10_CoffinCongestion[i].file, D_80106600_F7D10_CoffinCongestion[i].attr);
        if (D_80106600_F7D10_CoffinCongestion[i].attr == 0x2A9 || D_80106600_F7D10_CoffinCongestion[i].attr == 0x6A9 || D_80106600_F7D10_CoffinCongestion[i].attr == 0xAA9) {
            func_8002D124_2DD24(obj->model[0]);
            func_8002D0A0_2DCA0(obj->model[0], 0);
        }
        omSetTra(obj, D_80106600_F7D10_CoffinCongestion[i].pos.x, D_80106600_F7D10_CoffinCongestion[i].pos.y, D_80106600_F7D10_CoffinCongestion[i].pos.z);
        omSetSca(obj, D_80106600_F7D10_CoffinCongestion[i].scale, D_80106600_F7D10_CoffinCongestion[i].scale, D_80106600_F7D10_CoffinCongestion[i].scale);
        func_800B3170_B3D70(&work->pos, &D_80106600_F7D10_CoffinCongestion[i].pos);
        work->id = i;
        if (i == 26) {
            omSetSca(obj, 1.2f, 1.2f, 0.0f);
            for (j = 1; j < 6; j++) {
                obj->model[j] = func_80018A30_19630(D_80106600_F7D10_CoffinCongestion[i].file, D_80106600_F7D10_CoffinCongestion[i].attr);
                func_800297E8_2A3E8(obj->model[j], 1.2f, 1.2f, 0.0f);
            }
            for (j = 0; j < 6; j++) {
                func_80029FE4_2ABE4(obj->model[j], 0.0f);
                func_80029E80_2AA80(obj->model[j], 2, 2);
                func_800298A4_2A4A4(obj->model[j], 4, 4);
            }
        }
        if (i == 25) {
            obj->model[1] = func_80018A64_19664(0xD, 0x2B9);
            func_80029714_2A314(obj->model[1], D_80106600_F7D10_CoffinCongestion[i].pos.x, D_80106600_F7D10_CoffinCongestion[i].pos.y, D_80106600_F7D10_CoffinCongestion[i].pos.z);
            func_800297E8_2A3E8(obj->model[1], D_80106600_F7D10_CoffinCongestion[i].scale, D_80106600_F7D10_CoffinCongestion[i].scale, D_80106600_F7D10_CoffinCongestion[i].scale);
            for (j = 0; j < 5; j++) {
                obj->motion[j] = func_8002C8B8_2D4B8(DataRead(D_8010691C_F802C_CoffinCongestion[j].file), 0x18);
                HANG_IF(obj->motion[j] < 0);
                D_8010691C_F802C_CoffinCongestion[j].frames = func_8002CA14_2D614(obj->motion[j]);
            }
            func_80102860_F3F70_CoffinCongestion(obj, 0);
            work->item = 10;
        }
    }
    func_8000C018_CC18(0);
    func_8000BF24_CB24(D_80106DB0_F84C0_CoffinCongestion[0][0], 3.0f, -650.0f, -450.0f, 650.0f, 450.0f);
}

void func_80104478_F5B88_CoffinCongestion(void) {
    func_8002D4D0_2E0D0(0x25);
    func_8002F290_2FE90(D_800F9D30_FA930, 0xC0);
    func_80103F88_F5698_CoffinCongestion();
    D_80106DB4_F84C4_CoffinCongestion[0] = NULL;
    func_8002CA48_2D648(0, 0, 0);
    func_80029708_2A308(1);
}

void func_801044CC_F5BDC_CoffinCongestion(void) {
    s32 i;

    for (i = 0; i < 27; i++) {
        omDelObj(func_80076D98_77998(1, i));
    }
    if (D_80106DB4_F84C4_CoffinCongestion[0] != NULL) {
        for (i = 0; i < 6; i++) {
            omDelObj(func_80076D98_77998(2, i));
        }
        D_80106DB4_F84C4_CoffinCongestion[0] = NULL;
    }
    func_8002F1A4_2FDA4();
    func_8002CA48_2D648(0, 0, 0);
    func_80029708_2A308(1);
}

void func_80104570_F5C80_CoffinCongestion(omObjData *obj) {
    s32 i;

    for (i = 0; i < 27; i++) {
        func_8000C024_CC24(obj, i, 1);
    }
    for (i = 6; i < 12; i++) {
        func_8000C024_CC24(obj, i, 2);
    }
    func_8000C024_CC24(obj, 0, 2);
}

void func_801045E8_F5CF8_CoffinCongestion(s16 phase) {
    D_80106DB8_F84C8_CoffinCongestion.prevPhase = D_80106DB8_F84C8_CoffinCongestion.phase;
    D_80106DB8_F84C8_CoffinCongestion.phase = phase;
}

void func_80104600_F5D10_CoffinCongestion(void) {
    s32 i;

    for (i = 20; i < 25; i++) {
        CoffinWork *work = COFFIN(D_80106DB0_F84C0_CoffinCongestion[0][i]);
        if (work->step == 0) {
            work->step++;
        }
    }
}

void func_80104650_F5D60_CoffinCongestion(void) {
    CoffinWork *work = COFFIN(D_80106DB0_F84C0_CoffinCongestion[0][25]);

    if (work->step == 0) {
        work->step++;
    }
}

s32 func_80104684_F5D94_CoffinCongestion(s32 item) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (D_80106DB8_F84C8_CoffinCongestion.slots[i]->item == item) {
            return i;
        }
    }
    return -1;
}

s32 func_801046C8_F5DD8_CoffinCongestion(s32 player) {
    s32 value;
    s32 slot;
    s32 total;
    s32 i;

    value = (u8)(rand8() % 100);
    slot = func_80104684_F5D94_CoffinCongestion(10);
    HANG_IF(slot < 0);
    switch (gPlayers[player].cpu_difficulty) {
        case 0:
            if (value < 30) {
                return slot;
            }
            break;
        case 1:
            if (value < 20) {
                return slot;
            }
            break;
        case 2:
            if (value < 10) {
                return slot;
            }
            break;
        case 3:
            if (value < 5) {
                return slot;
            }
            break;
    }
    value = (u8)(rand8() % 100);
    total = 0;
    for (i = 0; i < 5; i++) {
        total += D_800CAFE4[i];
        if (value < total) {
            break;
        }
    }
    slot = func_80104684_F5D94_CoffinCongestion(D_800CAFD8[i]);
    HANG_IF(slot < 0);
    return slot;
}

void func_80104878_F5F88_CoffinCongestion(omObjData *obj, omObjData *coffin) {
    MgPlayerData *data = obj->data;

    func_80019B9C_1A79C(obj, 6);
    if (coffin->trans.x < obj->trans.x) {
        D_80106DD8_F84E8_CoffinCongestion.stickX = 60.0f;
        data->unk3C = 90.0f;
    } else {
        D_80106DD8_F84E8_CoffinCongestion.stickX = -60.0f;
        data->unk3C = -90.0f;
    }
    PLAYER_DATA(obj)->unk38 = -D_800BF7A4_C03A4 * 0.4f;
    func_800191D4_19DD4(obj, 5, obj->trans.x, obj->trans.y + 15.0f, obj->trans.z, 90.0f, 0.0f);
    func_80106534_F7C44_CoffinCongestion(PLAYER_DATA(obj)->unk57, 0, 0, 0, 0);
}

s32 func_8010499C_F60AC_CoffinCongestion(omObjData *obj, MgObjWork *hit) {
    s32 result;

    if (hit->unk04 == 0) {
        D_80106DD8_F84E8_CoffinCongestion.objNo = 0;
        result = 0;
    } else {
        func_80104878_F5F88_CoffinCongestion(obj, D_80106DB0_F84C0_CoffinCongestion[0][hit->unk04]);
        D_80106DD8_F84E8_CoffinCongestion.objNo = hit->unk04;
        result = 1;
    }
    return result;
}

s32 func_801049FC_F610C_CoffinCongestion(omObjData *obj, MgObjWork *hit) {
    CoffinWork *work;
    CoffinWork *coffin;

    func_8010499C_F60AC_CoffinCongestion(obj, hit);
    if (func_80106570_F7C80_CoffinCongestion() == 4 && hit->unk04 != 0) {
        work = hit->unkB0;
        coffin = D_80106DB8_F84C8_CoffinCongestion.slots[work->id - 6];
        work->opened = 1;
        coffin->opened = 1;
        work->player = obj;
    }
    return 0;
}

s32 func_80104A7C_F618C_CoffinCongestion(omObjData *obj) {
    if (D_80106DD8_F84E8_CoffinCongestion.objNo > 0) {
        func_80106534_F7C44_CoffinCongestion(PLAYER_DATA(obj)->unk57, D_80106DD8_F84E8_CoffinCongestion.stickX, 0, 0, 0);
    }
    return 0;
}

s32 func_80104AD4_F61E4_CoffinCongestion(omObjData *obj) {
    MgPlayerData *data = obj->data;
    CoffinWork *work;
    CoffinWork *coffin;

    if (func_80106570_F7C80_CoffinCongestion() == 4 && (s8)data->unk55 > 0) {
        work = COFFIN(D_80106DB0_F84C0_CoffinCongestion[0][(s8)data->unk55]);
        coffin = D_80106DB8_F84C8_CoffinCongestion.slots[work->id - 6];
        work->opened = 1;
        coffin->opened = 1;
        work->player = obj;
    }
    return 0;
}

void func_80104B60_F6270_CoffinCongestion(omObjData *obj, MgPlayerData *data, ComWork *com) {
    if (com->wait-- < 0) {
        com->mode = 1;
    }
    func_80106534_F7C44_CoffinCongestion(data->unk57, 0, 0, 0, 0);
}

void func_80104BA8_F62B8_CoffinCongestion(omObjData *obj, MgPlayerData *data, ComWork *com) {
    if (com->flags & 1) {
        com->mode = 3;
    } else {
        com->target = &D_80106A3C_F814C_CoffinCongestion[func_801046C8_F5DD8_CoffinCongestion(data->unk59)];
        com->mode = 2;
    }
    func_80106534_F7C44_CoffinCongestion(data->unk57, 0, 0, 0, 0);
}

void func_80104C30_F6340_CoffinCongestion(omObjData *obj, MgPlayerData *data, ComWork *com) {
    Vec stick;
    Vec pos;
    Vec dir;
    f32 dist;
    f32 speed;

    func_800B3160_B3D60(&pos, obj->trans.x, com->target->pos.y, obj->trans.z);
    func_800B3200_B3E00(&dir, &com->target->pos, &pos);
    dist = func_800B33B0_B3FB0(&dir);
    if (dist < 55.0f) {
        if (com->wait-- < -com->target->wait) {
            com->flags |= 1;
            com->mode = 0;
            com->wait = D_80106ADC_F81EC_CoffinCongestion[com->level][0];
        }
        func_800B3160_B3D60(&stick, 0.0f, 0.0f, com->target->stickY);
    } else {
        speed = (dist < 110.0f) ? 35.0f : 55.0f;
        dir.z = -dir.z;
        func_8010609C_F77AC_CoffinCongestion(&dir);
        func_800B3240_B3E40(&stick, speed, &dir);
    }
    func_80106534_F7C44_CoffinCongestion(data->unk57, stick.x, stick.z, 0, 0);
}

void func_80104DD8_F64E8_CoffinCongestion(omObjData *obj, MgPlayerData *data, ComWork *com) {
    com->mode = 0;
    com->wait = D_80106ADC_F81EC_CoffinCongestion[com->level][0];
    func_80106534_F7C44_CoffinCongestion(data->unk57, 0, 0, 0x4000, 0);
}

void func_80104E20_F6530_CoffinCongestion(omObjData *obj, MgPlayerData *data, ComWork *com) {
    if (gPlayers[data->unk59].flags & 1) {
        D_80106BE8_F82F8_CoffinCongestion[com->mode](obj, data, com);
    }
}

void func_80104E80_F6590_CoffinCongestion(omObjData *obj, MgPlayerData *data, ComWork *com) {
    switch (com->walkStep) {
        case 0:
            if (data->unk53 == 0) {
                com->walkStep++;
            }
            break;
        case 1:
            if (func_801065EC_F7CFC_CoffinCongestion() >= 0) {
                if (obj->trans.z > -70.0f && obj->trans.z < 70.0f) {
                    com->walkStep = 12;
                } else {
                    com->walkStep = 10;
                }
            } else {
                com->walkStep++;
            }
            break;
        case 2:
            if (com->walkTimer++ >= 6) {
                func_8010657C_F7C8C_CoffinCongestion(6);
            }
            func_80106534_F7C44_CoffinCongestion(data->unk57, 0, -50, 0, 0);
            break;
        case 10:
            com->mode = 2;
            com->wait = 0;
            com->target = &D_80106AC8_F81D8_CoffinCongestion;
            if (obj->trans.z < 0.0f) {
                func_800B3160_B3D60(&com->target->pos, obj->trans.x, 0.0f, -70.0f);
            } else {
                func_800B3160_B3D60(&com->target->pos, obj->trans.x, 0.0f, 70.0f);
            }
            com->walkStep++;
            break;
        case 11:
            func_80104C30_F6340_CoffinCongestion(obj, data, com);
            if (com->mode == 0) {
                com->walkStep++;
            }
            break;
        case 12:
            com->mode = 2;
            com->wait = 0;
            com->target = &D_80106AB4_F81C4_CoffinCongestion;
            com->walkStep++;
            break;
        case 13:
            func_80104C30_F6340_CoffinCongestion(obj, data, com);
            if (com->mode == 0) {
                func_8010657C_F7C8C_CoffinCongestion(6);
            }
            break;
    }
}

void func_80105074_F6784_CoffinCongestion(omObjData *obj, MgPlayerData *data, ComWork *com) {
    switch (com->endStep) {
        case 0:
            if (com->endTimer++ >= 121) {
                com->endStep++;
            }
            break;
        case 1:
            if (func_801065EC_F7CFC_CoffinCongestion() == 3) {
                func_80019B9C_1A79C(obj, 15);
                func_800732B0_73EB0(D_800CD438_CE038[com->character][1] | 0x57);
            } else if (func_801065EC_F7CFC_CoffinCongestion() < 0 || func_801065EC_F7CFC_CoffinCongestion() == 10) {
                func_80019B9C_1A79C(obj, 14);
                func_800732B0_73EB0(D_800CD438_CE038[com->character][1] | 0x55);
            } else {
                func_80019B9C_1A79C(obj, 13);
                func_800732B0_73EB0(D_800CD438_CE038[com->character][1] | 0x54);
            }
            com->endStep++;
            break;
    }
}

void func_801051C0_F68D0_CoffinCongestion(omObjData *obj) {
    MgPlayerData *data = obj->data;

    if (D_80106BF8_F8308_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()] != NULL) {
        D_80106BF8_F8308_CoffinCongestion[func_80106570_F7C80_CoffinCongestion()](obj, data, (ComWork *)data->unk158);
    }
    func_80007790_8390(obj);
}

void func_8010524C_F695C_CoffinCongestion(omObjData *obj, s32 player) {
    MgPlayerData *data;
    ComWork *com;
    s32 dir;
    s32 file;
    s32 i;
    s8 character;

    character = gPlayers[player].character;
    dir = D_800CD438_CE038[character][1];
    file = D_800CD438_CE038[character][2];
    func_8000C578_D178(1);
    func_8000C6FC_D2FC(obj, dir, file, player, 0x299, 0x299);
    for (i = 2; i < 9; i++) {
        if (D_80106BA0_F82B0_CoffinCongestion[i].file != 0) {
            obj->model[i] = func_80018A98_19698(D_80106BA0_F82B0_CoffinCongestion[i].file, D_80106BA0_F82B0_CoffinCongestion[i].attr);
        }
    }
    for (i = 0; i < 15; i++) {
        func_80019F0C_1AB0C(obj, D_80106AEC_F81FC_CoffinCongestion[i].no, dir | D_80106AEC_F81FC_CoffinCongestion[i].file, D_80106AEC_F81FC_CoffinCongestion[i].attr, D_80106AEC_F81FC_CoffinCongestion[i].loopStart);
    }
    func_80104570_F5C80_CoffinCongestion(obj);
    omSetTra(obj, D_80106A30_F8140_CoffinCongestion.x, D_80106A30_F8140_CoffinCongestion.y, D_80106A30_F8140_CoffinCongestion.z);
    data = obj->data;
    func_8000E0C0_ECC0(data, 6, func_801049FC_F610C_CoffinCongestion);
    func_8000E0C0_ECC0(data, 1, func_80104AD4_F61E4_CoffinCongestion);
    func_8000E0C0_ECC0(data, 3, func_8010499C_F60AC_CoffinCongestion);
    func_8000E0C0_ECC0(data, 0, func_80104A7C_F618C_CoffinCongestion);
    com = func_80027154_27D54(sizeof(ComWork), 0x7918);
    HANG_IF(com == NULL);
    func_800B0EF0_B1AF0(com, 0, sizeof(ComWork));
    data->unk158 = (s32)com;
    switch (gPlayers[player].cpu_difficulty) {
        case 0:
            com->level = 0;
            break;
        case 1:
            com->level = 1;
            break;
        case 2:
            com->level = 2;
            break;
        case 3:
            com->level = 3;
            break;
    }
    com->character = character;
}

void func_801054C4_F6BD4_CoffinCongestion(void) {
    s32 i;

    func_8000C460_D060();
    func_80076BD0_777D0(0, 1);
    D_80106DE0_F84F0_CoffinCongestion[0] = func_80076D80_77980(0);
    D_800FC87A_FD47A = 0;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    D_80106DE0_F84F0_CoffinCongestion[0][0] = omAddObj(2, 9, 38, 0, NULL);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = D_80106DE0_F84F0_CoffinCongestion[0][0];
    func_8010524C_F695C_CoffinCongestion(D_80106DE0_F84F0_CoffinCongestion[0][0], i);
    D_80106DE0_F84F0_CoffinCongestion[0][0]->func = func_801051C0_F68D0_CoffinCongestion;
}

void func_801055C4_F6CD4_CoffinCongestion(void) {
    omDelObj(func_80076D98_77998(0, 0));
}

f32 func_801055EC_F6CFC_CoffinCongestion(void) {
    return D_80106DE0_F84F0_CoffinCongestion[0][0]->trans.x;
}

void func_80105600_F6D10_CoffinCongestion(void) {
    D_80106DF0_F8500_CoffinCongestion.mode = 0;
    D_80106DF0_F8500_CoffinCongestion.nextMode = 0;
    D_80106DF0_F8500_CoffinCongestion.step = 0;
    D_80106DF0_F8500_CoffinCongestion.timer = 0;
    func_8000C3B8_CFB8();
    func_8000C3C8_CFC8();
}

u16 func_80105638_F6D48_CoffinCongestion(s32 file, u32 no) {
    s16 id;

    HANG_IF(no >= 2);
    id = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(file), 0, 0);
    D_80106C20_F8330_CoffinCongestion[no].espId = id;
    HANG_IF(id == -1);
    espDispOff(D_80106C20_F8330_CoffinCongestion[no].espId);
    return D_800F93FC_F9FFC[D_80106C20_F8330_CoffinCongestion[no].espId].unk04;
}

void func_80105710_F6E20_CoffinCongestion(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_80106E04_F8514_CoffinCongestion[i].stickX = D_800F870C_F930C[i];
        D_80106E04_F8514_CoffinCongestion[i].stickY = D_800FDC94_FE894[i];
        D_80106E04_F8514_CoffinCongestion[i].hold = D_800F9D24_FA924[i];
        D_80106E04_F8514_CoffinCongestion[i].press = D_8010163C_10223C[i];
    }
}

void func_801057A0_F6EB0_CoffinCongestion(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F870C_F930C[i] = D_80106E04_F8514_CoffinCongestion[i].stickX;
        D_800FDC94_FE894[i] = D_80106E04_F8514_CoffinCongestion[i].stickY;
        D_800F9D24_FA924[i] = D_80106E04_F8514_CoffinCongestion[i].hold;
        D_8010163C_10223C[i] = D_80106E04_F8514_CoffinCongestion[i].press;
    }
}

void func_80105830_F6F40_CoffinCongestion(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F870C_F930C[i] = D_800FDC94_FE894[i] = 0;
        D_8010163C_10223C[i] = D_800F9D24_FA924[i] = 0;
    }
}

void func_80105884_F6F94_CoffinCongestion(omObjData *obj) {
    switch (D_80106DF0_F8500_CoffinCongestion.step) {
        case 0:
            D_80106DF0_F8500_CoffinCongestion.unk08 = 0;
            D_80106DF0_F8500_CoffinCongestion.time = 300;
            D_80106DF0_F8500_CoffinCongestion.frame = 0;
            D_80106DF0_F8500_CoffinCongestion.step = 1;
            D_80106DF0_F8500_CoffinCongestion.item = -1;
            D_80106DF0_F8500_CoffinCongestion.winner = -1;
            gPlayers[0].coins_mg_bonus = -1;
            gPlayers[1].coins_mg_bonus = -1;
            gPlayers[2].coins_mg_bonus = -1;
            gPlayers[3].coins_mg_bonus = -1;
            InitFadeIn(0, 16);
            PlayMusic(0x28);
            break;
        case 1:
            if (func_8008F618_90218() == 0) {
                D_80106DF0_F8500_CoffinCongestion.timer = 76;
                D_80106DF0_F8500_CoffinCongestion.step++;
            }
            break;
        case 2:
            if (D_80106DF0_F8500_CoffinCongestion.timer-- < 0) {
                D_80106DF0_F8500_CoffinCongestion.step++;
            }
            break;
        case 3:
            func_8000C38C_CF8C();
            func_8010657C_F7C8C_CoffinCongestion(1);
            D_80106DF0_F8500_CoffinCongestion.timer = 0;
            break;
    }
}

void func_801059A8_F70B8_CoffinCongestion(omObjData *obj) {
    switch (D_80106DF0_F8500_CoffinCongestion.step) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            func_801045E8_F5CF8_CoffinCongestion(D_80106C80_F8390_CoffinCongestion[D_80106DF0_F8500_CoffinCongestion.step]);
            if (D_80106DF0_F8500_CoffinCongestion.step == 2) {
                func_80104600_F5D10_CoffinCongestion();
            } else if (D_80106DF0_F8500_CoffinCongestion.step == 3) {
                func_80104650_F5D60_CoffinCongestion();
            }
            if (D_80106DF0_F8500_CoffinCongestion.timer++ > D_80106C74_F8384_CoffinCongestion[D_80106DF0_F8500_CoffinCongestion.step]) {
                D_80106DF0_F8500_CoffinCongestion.timer = 0;
                D_80106DF0_F8500_CoffinCongestion.step++;
            }
            break;
        case 7:
            func_8010657C_F7C8C_CoffinCongestion(2);
            break;
    }
}

void func_80105A98_F71A8_CoffinCongestion(void) {
    func_8010657C_F7C8C_CoffinCongestion(3);
}

void func_80105AB4_F71C4_CoffinCongestion(omObjData *obj) {
    switch (D_80106DF0_F8500_CoffinCongestion.step) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            func_801045E8_F5CF8_CoffinCongestion(D_80106CCC_F83DC_CoffinCongestion[D_80106DF0_F8500_CoffinCongestion.step]);
            if (D_80106DF0_F8500_CoffinCongestion.timer++ > D_80106C90_F83A0_CoffinCongestion[D_80106C8C_F839C_CoffinCongestion][D_80106DF0_F8500_CoffinCongestion.step]) {
                D_80106DF0_F8500_CoffinCongestion.timer = 0;
                D_80106DF0_F8500_CoffinCongestion.step++;
            }
            break;
        case 5:
            func_801045E8_F5CF8_CoffinCongestion(D_80106CCC_F83DC_CoffinCongestion[D_80106DF0_F8500_CoffinCongestion.step]);
            if (D_80106DF0_F8500_CoffinCongestion.timer++ > D_80106C90_F83A0_CoffinCongestion[D_80106C8C_F839C_CoffinCongestion][D_80106DF0_F8500_CoffinCongestion.step]) {
                D_80106DF0_F8500_CoffinCongestion.timer = 0;
                D_80106C8C_F839C_CoffinCongestion++;
                if (D_80106C8C_F839C_CoffinCongestion < 5) {
                    D_80106DF0_F8500_CoffinCongestion.step = 0;
                } else {
                    func_80079868_7A468();
                    D_80106DF0_F8500_CoffinCongestion.step++;
                }
            }
            break;
        case 6:
            func_800691FC_69DFC(0);
            D_80106DF0_F8500_CoffinCongestion.step++;
            break;
        case 7:
            if (func_80069538_6A138() == 0) {
                D_80106DF0_F8500_CoffinCongestion.step++;
            }
            break;
        case 8:
            func_800691FC_69DFC(10, 10, 160, 32);
            func_8010657C_F7C8C_CoffinCongestion(4);
            break;
    }
}

void func_80105C6C_F737C_CoffinCongestion(omObjData *obj) {
    D_80106DF0_F8500_CoffinCongestion.time--;
    func_8006D4D0_6E0D0(D_80106DF0_F8500_CoffinCongestion.time / 30 + 1);
    if (D_80106DF0_F8500_CoffinCongestion.time < 0) {
        func_8006D4D0_6E0D0(0);
        func_8010657C_F7C8C_CoffinCongestion(5);
    }
}

void func_80105CF0_F7400_CoffinCongestion(omObjData *obj) {
    if (D_80106DF0_F8500_CoffinCongestion.step == 0) {
        func_800691FC_69DFC(3);
        func_8006D518_6E118();
        D_80106DF0_F8500_CoffinCongestion.step++;
        func_800794A8_7A0A8(60);
    }
}

void func_80105D44_F7454_CoffinCongestion(omObjData *obj) {
    switch (D_80106DF0_F8500_CoffinCongestion.step) {
        case 0:
            D_80106DF0_F8500_CoffinCongestion.timer = 120;
            D_80106DF0_F8500_CoffinCongestion.step++;
            break;
        case 2:
            if (D_80106DF0_F8500_CoffinCongestion.item < 0 || D_80106DF0_F8500_CoffinCongestion.item == 10) {
                PlayMusic(0x56);
                func_800691FC_69DFC(0x10);
                D_80106DF0_F8500_CoffinCongestion.timer = 132;
            } else if (D_80106DF0_F8500_CoffinCongestion.item != 3) {
                PlayMusic(0x53);
                func_800691FC_69DFC(0x17, D_80106DF0_F8500_CoffinCongestion.item);
                D_80106DF0_F8500_CoffinCongestion.timer = 135;
            } else {
                PlayMusic(0x54);
                func_800691FC_69DFC(0x18, D_80106DF0_F8500_CoffinCongestion.item);
                D_80106DF0_F8500_CoffinCongestion.timer = 144;
            }
            D_80106DF0_F8500_CoffinCongestion.step++;
            break;
        case 1:
        case 3:
            if (--D_80106DF0_F8500_CoffinCongestion.timer == -1) {
                D_80106DF0_F8500_CoffinCongestion.step++;
            }
            break;
        case 4:
            if (D_80106DF0_F8500_CoffinCongestion.item >= 0) {
                if (D_80106DF0_F8500_CoffinCongestion.item == 10) {
                    D_80106DF0_F8500_CoffinCongestion.item = -1;
                }
                gPlayers[D_80106DF0_F8500_CoffinCongestion.winner].coins_mg_bonus = D_80106DF0_F8500_CoffinCongestion.item;
            }
            func_8010657C_F7C8C_CoffinCongestion(7);
            D_80106DF0_F8500_CoffinCongestion.step = 0;
            break;
    }
}

void func_80105EE0_F75F0_CoffinCongestion(omObjData *obj) {
    switch (D_80106DF0_F8500_CoffinCongestion.step) {
        case 0:
            func_800794A8_7A0A8(40);
            InitFadeOut(0, 20);
            D_80106DF0_F8500_CoffinCongestion.step++;
            break;
        case 1:
            if (func_8008F618_90218() == 0) {
                D_80106DF0_F8500_CoffinCongestion.step++;
            }
            break;
        case 2:
            func_801055C4_F6CD4_CoffinCongestion();
            func_801044CC_F5BDC_CoffinCongestion();
            func_8002864C_2924C();
            func_80023124_23D24();
            omOvlReturnEx(1);
            break;
    }
}

void func_80105F9C_F76AC_CoffinCongestion(omObjData *obj) {
    if (D_801011FC_101DFC == 1 && D_80106DF0_F8500_CoffinCongestion.mode != 7) {
        func_8010657C_F7C8C_CoffinCongestion(7);
    }
    D_80106DF0_F8500_CoffinCongestion.mode = D_80106DF0_F8500_CoffinCongestion.nextMode;
    if (D_80106DF0_F8500_CoffinCongestion.mode != 4) {
        func_80105710_F6E20_CoffinCongestion();
        func_80105830_F6F40_CoffinCongestion();
    }
    if ((u16)func_80078EA8_79AA8() + D_80102720_103320 == 0) {
        D_80106CD8_F83E8_CoffinCongestion[D_80106DF0_F8500_CoffinCongestion.mode](obj);
    }
    D_80106DF0_F8500_CoffinCongestion.frame++;
}

void func_8010606C_F777C_CoffinCongestion(omObjData *obj) {
    if (D_80106DF0_F8500_CoffinCongestion.mode != 4) {
        func_801057A0_F6EB0_CoffinCongestion();
    }
}

void func_8010609C_F77AC_CoffinCongestion(Vec *vec) {
    if (!(func_800B33B0_B3FB0(vec) < 0.1f)) {
        func_800B33E0_B3FE0(vec);
    }
}

void func_801060E8_F77F8_CoffinCongestion(void) {
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80105600_F6D10_CoffinCongestion();
}

void func_80106118_F7828_CoffinCongestion(void) {
    s32 i;
    u8 camera;
    s32 pad[2]; /* unused stack space in the original */

    func_80018E30_19A30(1);
    for (i = 0; i < 1; i++) {
        camera = func_80018E78_19A78();
        ScissorSet(camera, D_80106C20_F8330_CoffinCongestion[i].scissor[0], D_80106C20_F8330_CoffinCongestion[i].scissor[1], D_80106C20_F8330_CoffinCongestion[i].scissor[2], D_80106C20_F8330_CoffinCongestion[i].scissor[3]);
        ViewportSet(camera, D_80106C20_F8330_CoffinCongestion[i].viewport[0], D_80106C20_F8330_CoffinCongestion[i].viewport[1], 511.0f, D_80106C20_F8330_CoffinCongestion[i].viewport[2], D_80106C20_F8330_CoffinCongestion[i].viewport[3], 511.0f);
    }
    D_80101078_101C78 = 6000.0f;
    D_800F8410_F9010 = 1500.0f;
    func_8007A27C_7AE7C(0x7FDA, func_80105638_F6D48_CoffinCongestion(D_80106C20_F8330_CoffinCongestion[0].file, 0), func_8007A7FC_7B3FC, D_80106C20_F8330_CoffinCongestion[0].fov, &D_80106C20_F8330_CoffinCongestion[0].pos, &D_80106C20_F8330_CoffinCongestion[0].rot);
    func_800202DC_20EDC(0, D_80106C20_F8330_CoffinCongestion[0].fov, 3500.0f, 5000.0f);
}

void func_80106314_F7A24_CoffinCongestion(void) {
    s32 i;

    func_80026D28_27928(2);
    for (i = 0; i < 2; i++) {
        func_80026E00_27A00(i, D_80106C54_F8364_CoffinCongestion[i].dir[0], D_80106C54_F8364_CoffinCongestion[i].dir[1], D_80106C54_F8364_CoffinCongestion[i].dir[2]);
        func_80026DAC_279AC(i, D_80106C54_F8364_CoffinCongestion[i].color[0], D_80106C54_F8364_CoffinCongestion[i].color[1], D_80106C54_F8364_CoffinCongestion[i].color[2]);
    }
}

void func_801064C8_F7BD8_CoffinCongestion(void) {
    omSetStatBit(omAddObj(0, 0, 0, -1, func_80105F9C_F76AC_CoffinCongestion), 0xA0);
    omSetStatBit(omAddObj(5, 0, 0, -1, func_8010606C_F777C_CoffinCongestion), 0xA0);
}

void func_80106534_F7C44_CoffinCongestion(s32 port, s8 stickX, s8 stickY, u16 arg3, u16 arg4) {
    D_800F870C_F930C[port] = stickX;
    D_800FDC94_FE894[port] = stickY;
    D_800F9D24_FA924[port] = arg4;
    D_8010163C_10223C[port] = arg3;
}

u16 func_80106570_F7C80_CoffinCongestion(void) {
    return D_80106DF0_F8500_CoffinCongestion.mode;
}

void func_8010657C_F7C8C_CoffinCongestion(u16 mode) {
    HANG_IF(mode >= 8);
    D_80106DF0_F8500_CoffinCongestion.nextMode = mode;
    D_80106DF0_F8500_CoffinCongestion.step = 0;
}

Process *func_801065A8_F7CB8_CoffinCongestion() {
    return D_80106E00_F8510_CoffinCongestion;
}

s16 func_801065B4_F7CC4_CoffinCongestion(void) {
    return D_80106DF0_F8500_CoffinCongestion.unk08;
}

void func_801065C0_F7CD0_CoffinCongestion(s16 player, s16 item) {
    D_80106DF0_F8500_CoffinCongestion.item = item;
    D_80106DF0_F8500_CoffinCongestion.winner = player;
    func_8010657C_F7C8C_CoffinCongestion(5);
}

s16 func_801065EC_F7CFC_CoffinCongestion(void) {
    return D_80106DF0_F8500_CoffinCongestion.item;
}
