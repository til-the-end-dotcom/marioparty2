#include "common.h"
#include "types.h"
#include "overlays/ovl_16.h"
#include "game/audio.h"
#include "game/mgobj.h"
#include "game/data.h"
#include "game/esprite.h"
#include "engine/input.h"
#include "engine/mallocblock.h"

typedef struct FishWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec speed;
    /* 0x18 */ Vec rot;
    /* 0x24 */ Vec rotSpeed;
    /* 0x30 */ s32 moving;
    /* 0x34 */ s32 unk34[7];
} FishWork; // sizeof 0x50

typedef struct RelayMotion {
    /* 0x00 */ f32 length;
    /* 0x04 */ s16 time;
} RelayMotion;

typedef struct RelayPlayerWork {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 player;
    /* 0x04 */ s8 port;
    /* 0x05 */ s8 pan;
    /* 0x06 */ s8 team;
    /* 0x07 */ s8 order;
    /* 0x08 */ s8 camera;
    /* 0x09 */ s8 character;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec nextPos;
    /* 0x24 */ Vec speed;
    /* 0x30 */ Vec accel;
    /* 0x3C */ Vec normal;
    /* 0x48 */ Vec hitPos;
    /* 0x54 */ f32 move;
    /* 0x58 */ f32 goalZ;
    /* 0x5C */ f32 radius;
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 mode;
    /* 0x64 */ s32 motion;
    /* 0x68 */ f32 walkDist;
    /* 0x6C */ RelayMotion motions[12];
    /* 0xCC */ s16 unkCC;
    /* 0xCE */ s16 comLevel;
    /* 0xD0 */ s16 comTimer;
    /* 0xD2 */ s8 unkD2;
    /* 0xD3 */ s8 comStick;
    /* 0xD4 */ f32 comGoalX;
    /* 0xD8 */ f32 comSpeed;
    /* 0xDC */ s32 step;
    /* 0xE0 */ s32 timer;
    /* 0xE4 */ s32 timer2;
    /* 0xE8 */ s32 slideTimer;
    /* 0xEC */ f32 angle;
    /* 0xF0 */ f32 size;
    /* 0xF4 */ f32 angleSpeed;
    /* 0xF8 */ f32 sizeSpeed;
    /* 0xFC */ s16 endStep;
} RelayPlayerWork; // sizeof 0x100

typedef struct RelayCom {
    /* 0x00 */ s8 wait;
    /* 0x01 */ s8 stick;
    /* 0x02 */ s8 unk02;
    /* 0x03 */ s8 rate;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 range;
} RelayCom; // sizeof 0xC

typedef struct RelayComRoute {
    /* 0x00 */ f32 startZ;
    /* 0x04 */ f32 endZ;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 offsetX;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s32 valid;
} RelayComRoute; // sizeof 0x18

typedef struct RelayMotionSetup {
    /* 0x00 */ s32 file;
    /* 0x04 */ s16 time;
} RelayMotionSetup;

typedef struct RelayCharacter {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 spriteFile;
    /* 0x0C */ f32 radius;
} RelayCharacter; // sizeof 0x10

typedef void (*RelayPlayerFunc)(omObjData *, RelayPlayerWork *);

#define ABS(x) (((x) < 0.0f) ? -(x) : (x))

#define PLAYER_WORK(no) ((RelayPlayerWork *)D_80109680_181430_FiletRelay[0][no]->data)

extern Vec D_80109160_180F10_FiletRelay[];
extern RelayCom D_80109190_180F40_FiletRelay[];
extern RelayComRoute D_801091C0_180F70_FiletRelay[];
extern u8 D_80109250_181000_FiletRelay[][3];
extern f32 D_80109268_181018_FiletRelay[];
extern RelayCharacter D_80109274_181024_FiletRelay[];
extern RelayMotionSetup D_801092D4_181084_FiletRelay[];
extern Vec D_80109334_1810E4_FiletRelay;
extern Vec D_80109340_1810F0_FiletRelay;
extern Vec D_8010934C_1810FC_FiletRelay;
extern Vec D_80109358_181108_FiletRelay;
extern RelayPlayerFunc D_80109364_181114_FiletRelay[];
extern Vec D_80109380_181130_FiletRelay;
extern Vec D_8010938C_18113C_FiletRelay;
extern RelayPlayerFunc D_80109398_181148_FiletRelay[];
extern s32 D_801093AC_18115C_FiletRelay[];
extern omObjData **D_80109680_181430_FiletRelay[];
extern s16 D_80109684_181434_FiletRelay[];
extern omObjData **D_8010968C_18143C_FiletRelay[];
extern s32 D_80109690_181440_FiletRelay;
extern s32 D_80109694_181444_FiletRelay;
void func_80076BD0_777D0(u16 group, u16 num);
omObjData **func_80076D80_77980(s16 group);
omObjData *func_80076D98_77998(s16 group, u16 no);
void func_8001A91C_1B51C(u16 spriteId, f32 x, f32 y);
u16 func_80018A64_19664(s32 file, s32 attr);
void func_8003C8E0_3D4E0(s16 model);
f32 func_8002CA14_2D614(s16 motion);
void func_800798F8_7A4F8(s32 seNo, s32 pan);
s32 func_80103EE0_17BC90_FiletRelay(Vec *pos, f32 radius, Vec *hitPos);
void func_80103FF8_17BDA8_FiletRelay(void);
void func_8002C628_2D228(s16 model, s16 childModel, char *name);
s32 func_80104074_17BE24_FiletRelay(Vec *pos, Vec *nextPos, Vec *speed, Vec *normal, f32 *move);
void func_801080E0_17FE90_FiletRelay(Vec *vec);
void func_80108678_180428_FiletRelay(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold);
void func_801086B4_180464_FiletRelay(s32 no, Vec *rot);
void func_80108714_1804C4_FiletRelay(s32 no, Vec *center);
void func_80108770_180520_FiletRelay(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect);
void func_801088A4_180654_FiletRelay(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect);
u8 func_80108990_180740_FiletRelay(void);
void func_8010899C_18074C_FiletRelay(u8 mode);
void func_801089C8_180778_FiletRelay(s16 side);
s16 func_801089D4_180784_FiletRelay(void);
void func_801089E0_180790_FiletRelay(s16 player);

void func_80104350_17C100_FiletRelay(omObjData *obj) {
    FishWork *work = obj->data;

    if (work->moving == 1) {
        func_800B3240_B3E40(&work->speed, 0.984f, &work->speed);
        work->speed.y += -0.64f;
        func_800B31C0_B3DC0(&work->pos, &work->pos, &work->speed);
        if (work->pos.y < -108.0f) {
            work->speed.x *= 0.95f;
            work->speed.y *= -0.5f;
            work->speed.z *= 0.95f;
            work->pos.y = -108.0f;
        }
        func_800B3240_B3E40(&work->rotSpeed, 0.984f, &work->rotSpeed);
        func_800B31C0_B3DC0(&work->rot, &work->rot, &work->rotSpeed);
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
    }
}

void func_80104488_17C238_FiletRelay(s32 no, Vec *pos, Vec *speed, Vec *rotSpeed) {
    FishWork *work = D_8010968C_18143C_FiletRelay[0][no]->data;

    func_800B3170_B3D70(&work->pos, pos);
    func_800B3160_B3D60(&work->rot, -90.0f, 180.0f, 0.0f);
    func_800B3170_B3D70(&work->speed, speed);
    func_800B3170_B3D70(&work->rotSpeed, rotSpeed);
}

void func_80104508_17C2B8_FiletRelay(s32 no, s16 model) {
    omObjData *obj = D_8010968C_18143C_FiletRelay[0][no];
    FishWork *work = obj->data;

    func_8002C628_2D228(obj->model[0], model, "pengin-item_fook");
    func_800298A4_2A4A4(obj->model[0], 0x4000, 0x4000);
    work->moving = 0;
}

void func_80104578_17C328_FiletRelay(s32 no) {
    omObjData *obj = D_8010968C_18143C_FiletRelay[0][no];
    FishWork *work = obj->data;

    func_800298A4_2A4A4(obj->model[0], 0x4000, 0);
    work->moving = 1;
}

void func_801045C8_17C378_FiletRelay(omObjData *obj) {
    RelayPlayerWork *work = obj->data;
    f32 scale;
    s32 x;
    s32 y;

    x = obj->trans.x * 16.0f / 240.0f + 160.0f;
    y = obj->trans.z * 90.0f / 1260.0f + 130.0f;
    espPosSet(D_80109684_181434_FiletRelay[work->player], x, y);
    if (work->mode == 1) {
        work->angle += 10.0f;
        if (work->angle > 360.0f) {
            work->angle -= 360.0f;
        }
        scale = func_800B83C0_B8FC0(work->angle) * 0.2f + 1.0f;
        func_8001A91C_1B51C(D_80109684_181434_FiletRelay[work->player], scale, scale);
    } else {
        func_8001A91C_1B51C(D_80109684_181434_FiletRelay[work->player], 1.0f, 1.0f);
    }
}

s32 func_8010474C_17C4FC_FiletRelay(omObjData *obj, s32 motion) {
    RelayPlayerWork *work = obj->data;

    if (work->motion == motion) {
        return FALSE;
    }
    func_80029FE4_2ABE4(obj->model[0], 1.0f);
    if (work->motions[motion].time < 0) {
        func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 5, 0);
        work->motion = motion;
    } else {
        func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 5, 2);
        func_80029FBC_2ABBC(obj->model[0], work->motions[motion].time);
        work->motion = motion;
    }
    return TRUE;
}

s32 func_8010483C_17C5EC_FiletRelay(omObjData *obj) {
    RelayPlayerWork *work = obj->data;
    s32 time;

    if (work->motions[work->motion].time < 0) {
        time = func_80029E3C_2AA3C(obj->model[0]);
        if (time == -1) {
            time = func_80029CE4_2A8E4(obj->model[0]);
        }
        if (time >= work->motions[work->motion].length) {
            work->motion = -1;
            return TRUE;
        }
    }
    return FALSE;
}

void func_801048F8_17C6A8_FiletRelay(omObjData *obj, f32 speed) {
    RelayPlayerWork *work = obj->data;

    if (work->motion == 1) {
        func_80029FE4_2ABE4(obj->model[0], speed);
    }
}

RelayPlayerWork *func_80104930_17C6E0_FiletRelay(s16 player) {
    RelayPlayerWork *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = PLAYER_WORK(i);
        if (work->player != player && (work->mode == 1 || work->mode == 5 || work->mode == 6)) {
            return work;
        }
    }
    return NULL;
}

RelayPlayerWork *func_801049AC_17C75C_FiletRelay(s8 order) {
    RelayPlayerWork *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = PLAYER_WORK(i);
        if (work->order == order) {
            return work;
        }
    }
    return NULL;
}

RelayPlayerWork *func_801049FC_17C7AC_FiletRelay(RelayPlayerWork *work) {
    RelayPlayerWork *other;
    f32 min = 10000.0f;
    f32 dist;
    s32 best = -1;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = PLAYER_WORK(i);
        if (other != work) {
            dist = work->pos.z - other->pos.z;
            if (dist > 10.0f && dist < 125.0f && dist < min) {
                min = dist;
                best = i;
            }
        }
    }
    return (best >= 0) ? PLAYER_WORK(best) : NULL;
}

void func_80104AE0_17C890_FiletRelay(RelayPlayerWork *work) {
    RelayPlayerWork *other;
    Vec dir;
    f32 total;
    f32 move;
    f32 otherMove;
    s32 i;

    for (i = 0; i < 3; i++) {
        other = func_801049AC_17C75C_FiletRelay(i);
        if (other != NULL && func_800B34B0_B40B0(&other->pos, &work->pos) < (total = other->radius + work->radius)) {
            total = work->move + other->move;
            move = work->move / total * work->move;
            otherMove = other->move / total * other->move;
            if (move < 2.4f) {
                move = work->move / total * (2.4f * 1.5f);
            }
            if (otherMove < 2.4f) {
                otherMove = other->move / total * (2.4f * 1.5f);
            }
            func_800B3200_B3E00(&dir, &other->pos, &work->pos);
            if (other->mode != 1 && other->mode != 5 && other->mode != 6) {
                func_800B3160_B3D60(&dir, 0.0f, 0.0f, -1.0f);
            }
            func_801080E0_17FE90_FiletRelay(&dir);
            func_800B3240_B3E40(&work->speed, -move, &dir);
            func_800B3240_B3E40(&other->speed, otherMove, &dir);
            func_80079D10_7A910(work->player, 10, 0, 10);
            func_80079D10_7A910(other->player, 10, 0, 10);
        }
    }
}

s32 func_80104CA0_17CA50_FiletRelay(RelayCom *com, RelayPlayerWork *work) {
    s32 i;

    work->comSpeed = com->speed;
    for (i = 0; D_801091C0_180F70_FiletRelay[i].valid != 0; i++) {
        if (D_801091C0_180F70_FiletRelay[i].startZ < work->pos.z && work->pos.z < D_801091C0_180F70_FiletRelay[i].endZ) {
            work->comGoalX = D_801091C0_180F70_FiletRelay[i].x;
            if (rand8() & 1) {
                work->comGoalX -= D_801091C0_180F70_FiletRelay[i].offsetX;
            } else {
                work->comGoalX += D_801091C0_180F70_FiletRelay[i].offsetX;
            }
            if (i == 0 && work->order == -1) {
                work->comGoalX *= -0.91f;
            }
            if (ABS(work->pos.x - work->comGoalX) < com->range) {
                work->comStick = 0;
            } else if (work->pos.x < work->comGoalX) {
                work->comStick = com->stick;
            } else {
                work->comStick = -com->stick;
            }
            if (D_801091C0_180F70_FiletRelay[i].speed > 0.0f) {
                work->comSpeed = D_801091C0_180F70_FiletRelay[i].speed;
            }
            return TRUE;
        }
    }
    return FALSE;
}

void func_80104EC8_17CC78_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    s32 press = 0;
    RelayCom *com = &D_80109190_180F40_FiletRelay[work->comLevel];
    RelayPlayerWork *other;

    if (!func_80104CA0_17CA50_FiletRelay(com, work)) {
        other = func_80104930_17C6E0_FiletRelay(work->player);
        if (other != NULL) {
            if (other->pos.z - work->pos.z > 80.0f) {
                if (ABS(other->pos.x - work->pos.x) < 23.0f || rand8() % 10 < com->rate) {
                    work->comStick = 0;
                } else if (other->pos.x < work->pos.x) {
                    work->comStick = -com->stick;
                } else {
                    work->comStick = com->stick;
                }
            } else if (ABS(other->pos.z - work->pos.z) < 50.0f && ABS(other->pos.x - work->pos.x) < 20.0f) {
                if (other->pos.x < work->pos.x) {
                    work->comStick = com->stick / 2;
                } else {
                    work->comStick = -com->stick / 2;
                }
            } else {
                work->comStick = 0;
            }
        } else {
            work->comStick = 0;
        }
        if (work->order == -1) {
            other = func_801049FC_17C7AC_FiletRelay(work);
            if (other != NULL && ABS(other->pos.x - work->pos.x) < 30.0f) {
                work->comStick = -com->stick;
            }
        }
    }
    if (work->move < work->comSpeed || rand8() % 25 < com->rate) {
        press = 0x8000;
    }
    if (work->comTimer++ > com->wait) {
        press = 0;
        work->comTimer = 0;
    }
    func_80108678_180428_FiletRelay(work->port, work->comStick, 0, press, 0);
}

void func_801052DC_17D08C_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    RelayPlayerWork *other;
    f32 dist;
    s32 order = work->order - 1;

    if (order >= 0) {
        other = func_801049AC_17C75C_FiletRelay(order);
        HANG_IF(other == NULL);
        if (other->mode == 1) {
            dist = other->pos.z - work->pos.z;
            if (dist < 200.0f) {
                obj->rot.y = func_800B75A8_B81A8(other->pos.x - work->pos.x, dist);
            }
        }
        work->move = 0.0f;
    }
}

void func_80105384_17D134_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    RelayPlayerWork *other;
    Vec accel;
    f32 accelX;
    f32 push;
    f32 maxMove;
    f32 runMove;
    f32 oldDist;
    f32 newDist;

    if (work->goalZ > obj->trans.z) {
        if (work->order == 0 || work->order == 1) {
            work->step = 0;
            work->mode = 2;
            other = func_801049AC_17C75C_FiletRelay(work->order + 1);
            HANG_IF(other == NULL);
            other->step = 0;
            other->mode = 3;
        } else {
            func_801089C8_180778_FiletRelay(work->team);
            func_8010899C_18074C_FiletRelay(3);
        }
        return;
    }
    if (gPlayers[work->player].flags & 1) {
        func_80104EC8_17CC78_FiletRelay(obj, work);
    }
    func_800B3240_B3E40(&work->speed, 0.98f, &work->speed);
    push = 0.0f;
    if (D_8010163C_10223C[work->port] & 0x8000) {
        push = 0.4f;
    }
    accelX = D_800F870C_F930C[work->port] * 0.001f;
    push -= work->normal.z * 0.17f;
    func_800B3160_B3D60(&accel, accelX, 0.0f, -push);
    func_800B31C0_B3DC0(&accel, &work->accel, &accel);
    func_800B3160_B3D60(&work->accel, 0.0f, 0.0f, 0.0f);
    func_800B31C0_B3DC0(&work->speed, &work->speed, &accel);
    work->speed.y = 0.0f;
    if (work->order != -1) {
        func_800B3240_B3E40(&work->speed, 1.016f, &work->speed);
        maxMove = 5.15f;
        runMove = 4.45f;
    } else {
        maxMove = 4.2f;
        runMove = 3.6f;
    }
    func_800B31C0_B3DC0(&work->nextPos, &work->pos, &work->speed);
    work->move = func_800B33B0_B3FB0(&work->speed);
    other = func_80104930_17C6E0_FiletRelay(work->player);
    if (other != NULL && other->pos.z < work->pos.z) {
        maxMove += 0.5f;
        runMove += 0.5f;
    }
    if (work->move > maxMove && work->slideTimer > 30) {
        work->slideTimer = 0;
        work->step = 0;
        work->mode = 6;
    } else if (work->move > runMove) {
        if (func_8010474C_17C4FC_FiletRelay(obj, 6)) {
            func_800798F8_7A4F8(func_80079798_7A398(0x1D1, work->player), work->pan);
        }
        if (push == 0.0f) {
            func_800B3240_B3E40(&work->speed, 0.98f, &work->speed);
        }
        work->slideTimer++;
    } else if (work->move > 0.001f) {
        if (func_8010474C_17C4FC_FiletRelay(obj, 1)) {
            work->walkDist = 0.0f;
        }
        func_801048F8_17C6A8_FiletRelay(obj, work->move);
        oldDist = work->walkDist - 12.5f;
        while (oldDist > 25.0f) {
            oldDist -= 25.0f;
        }
        work->walkDist += work->move;
        newDist = work->walkDist - 12.5f;
        while (newDist > 25.0f) {
            newDist -= 25.0f;
        }
        if (newDist < oldDist) {
            func_800798F8_7A4F8(func_80079798_7A398(0x1D0, work->player), work->pan);
        }
        work->slideTimer = 0;
    } else {
        func_8010474C_17C4FC_FiletRelay(obj, 0);
        work->slideTimer = 0;
    }
}

void func_80105800_17D5B0_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    RelayPlayerWork *other;
    Vec speed;
    Vec rotSpeed;
    Vec offset;

    switch (work->step) {
        case 0:
            other = func_801049AC_17C75C_FiletRelay(work->order + 1);
            HANG_IF(other == NULL);
            obj->rot.y = func_800B75A8_B81A8(other->pos.x - work->pos.x, other->pos.z - work->pos.z);
            func_8010474C_17C4FC_FiletRelay(obj, 3);
            if (work->order == 1) {
                func_801088A4_180654_FiletRelay(work->camera, &D_80109340_1810F0_FiletRelay, &D_80109358_181108_FiletRelay, 70.0f, 0.0f);
            } else {
                func_801088A4_180654_FiletRelay(work->camera, &D_80109334_1810E4_FiletRelay, &D_8010934C_1810FC_FiletRelay, 59.0f, 0.0f);
            }
            work->step++;
            break;
        case 1:
            if (func_8010483C_17C5EC_FiletRelay(obj)) {
                work->step++;
            }
            if (++work->timer == 11) {
                other = func_801049AC_17C75C_FiletRelay(work->order + 1);
                HANG_IF(other == NULL);
                func_800B3200_B3E00(&offset, &other->pos, &work->pos);
                func_800B3160_B3D60(&speed, offset.x * 0.05f, 7.0f, offset.z * 0.05f);
                func_800B3160_B3D60(&rotSpeed, -18.0f, 0.0f, -18.0f);
                func_80104488_17C238_FiletRelay(work->team, &work->pos, &speed, &rotSpeed);
                func_80104578_17C328_FiletRelay(work->team);
                func_800798F8_7A4F8(func_80079798_7A398(0x1D4, work->player), work->pan);
            }
            break;
        case 2:
            if (work->timer2++ > 30) {
                work->step++;
            }
            break;
        case 3:
            work->timer2 = 0;
            work->timer = 0;
            work->step = 0;
            work->mode = 4;
            break;
    }
    work->move = 0.0f;
}

void func_80105A4C_17D7FC_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    switch (work->step) {
        case 0:
            if (work->timer++ > 20) {
                work->step++;
            }
            break;
        case 1:
            func_8010474C_17C4FC_FiletRelay(obj, 4);
            work->step++;
            break;
        case 2:
            if (func_8010483C_17C5EC_FiletRelay(obj)) {
                work->step++;
            }
            if (++work->timer2 == 11) {
                func_800798F8_7A4F8(func_80079798_7A398(0x1D3, work->player), work->pan);
                func_80079D10_7A910(work->player, 10, 0, 10);
                func_80104508_17C2B8_FiletRelay(work->team, obj->model[0]);
            }
            break;
        case 3:
            obj->rot.y = 180.0f;
            work->timer2 = 0;
            work->timer = 0;
            work->step = 0;
            func_800B3160_B3D60(&work->accel, 0.0f, 0.0f, -2.0f);
            work->mode = 1;
            break;
    }
    work->move = 0.0f;
}

void func_80105BA0_17D950_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    switch (work->step) {
        case 0:
            if (work->flags & 1) {
                work->flags |= 4;
                work->nextPos.x += 2.0f;
                work->step++;
            } else {
                obj->rot.y = 180.0f;
                work->nextPos.x += 2.0f;
                work->nextPos.z -= 0.2f;
                func_8010474C_17C4FC_FiletRelay(obj, 5);
            }
            break;
        default:
            work->nextPos.x += 2.0f;
            work->step++;
            break;
        case 5:
            obj->rot.y = 0.0f;
            work->step++;
            break;
        case 6:
            break;
    }
    work->move = 0.0f;
}

void func_80105CAC_17DA5C_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    Vec dir;
    f32 scale = 1.0f;
    f32 move;

    switch (work->step) {
        case 0:
            func_80079D10_7A910(work->player, 10, 0, 10);
            func_800B3200_B3E00(&dir, &work->pos, &work->hitPos);
            func_801080E0_17FE90_FiletRelay(&dir);
            move = work->move;
            if (move < 2.4f) {
                move = 6.0f;
            }
            func_800B3240_B3E40(&work->speed, move * 0.8f, &dir);
            func_800B3160_B3D60(&work->accel, 0.0f, 0.0f, 0.0f);
            scale = 0.7f;
            work->angle = work->size = 0.0f;
            work->sizeSpeed = 0.3f / 30.0f;
            work->step++;
            break;
        case 1:
            if (work->timer++ > 30) {
                work->step++;
            }
            scale = func_800B83C0_B8FC0(work->angle) * work->size + 0.7f;
            work->angle += work->angleSpeed;
            work->size += work->sizeSpeed;
            break;
        case 2:
            scale = 1.0f;
            work->timer = 0;
            work->step = 0;
            work->angle = work->size = work->angleSpeed = work->sizeSpeed = 0.0f;
            work->mode = 1;
            break;
    }
    func_800B3240_B3E40(&work->speed, 0.98f, &work->speed);
    work->speed.y = 0.0f;
    func_800B31C0_B3DC0(&work->nextPos, &work->pos, &work->speed);
    work->move = func_800B33B0_B3FB0(&work->speed);
    omSetSca(obj, 0.25f, scale * 0.25f, 0.25f);
}

void func_80105EEC_17DC9C_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    if (work->goalZ > obj->trans.z && (work->order == -1 || work->order == 2)) {
        func_8010474C_17C4FC_FiletRelay(obj, 9);
        func_801089C8_180778_FiletRelay(work->team);
        func_8010899C_18074C_FiletRelay(3);
    }
    switch (work->step) {
        case 0:
            func_800798F8_7A4F8(func_80079798_7A398(0x1D2, work->player), work->pan);
            func_80079D10_7A910(work->player, 2, 2, 20);
            func_8010474C_17C4FC_FiletRelay(obj, 8);
            work->step++;
            break;
        case 2:
            if (work->timer++ > 30) {
                work->step++;
            }
            break;
        case 3:
            func_8010474C_17C4FC_FiletRelay(obj, 9);
            work->step++;
            break;
        case 1:
        case 4:
            if (func_8010483C_17C5EC_FiletRelay(obj)) {
                work->step++;
            }
            break;
        case 5:
            work->timer = 0;
            work->step = 0;
            work->mode = 1;
            break;
    }
    func_800B3240_B3E40(&work->speed, 0.88f, &work->speed);
    func_800B3160_B3D60(&work->accel, 0.0f, 0.0f, 0.0f);
    work->speed.y = 0.0f;
    work->speed.z = work->normal.z * 0.17f + work->speed.z;
    func_800B31C0_B3DC0(&work->nextPos, &work->pos, &work->speed);
    work->move = func_800B33B0_B3FB0(&work->speed);
}

void func_801060A4_17DE54_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    if (work->order <= 0) {
        func_80104508_17C2B8_FiletRelay(work->team, obj->model[0]);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_16_FiletRelay/17C100", func_801060D4_17DE84_FiletRelay);

void func_80106314_17E0C4_FiletRelay(omObjData *obj, RelayPlayerWork *work) {
    Vec speed;
    Vec rotSpeed;
    Vec offset;
    Vec center;
    Vec rot;

    switch (work->endStep) {
        case 0:
            if (func_801089D4_180784_FiletRelay() == work->team) {
                func_801089E0_180790_FiletRelay(work->player);
            }
            func_8010474C_17C4FC_FiletRelay(obj, 1);
            if (_CheckFlag(12)) {
                work->endStep++;
            } else {
                work->endStep = 2;
            }
            break;
        case 1:
            if (work->move < 0.4f) {
                work->endStep = 100;
            }
            func_800B3240_B3E40(&work->speed, 0.91f, &work->speed);
            work->move = func_800B33B0_B3FB0(&work->speed);
            func_800B31C0_B3DC0(&work->nextPos, &work->pos, &work->speed);
            func_80104074_17BE24_FiletRelay(&work->pos, &work->nextPos, &work->speed, &work->normal, &work->move);
            func_800B3170_B3D70(&work->pos, &work->nextPos);
            omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            func_801048F8_17C6A8_FiletRelay(obj, work->move);
            break;
        case 2:
            func_800B3240_B3E40(&work->speed, 0.91f, &work->speed);
            if (func_801089D4_180784_FiletRelay() == work->team) {
                work->accel.y = work->accel.z = 0.0f;
                if (work->pos.z > D_80109268_181018_FiletRelay[2] - 60.0f) {
                    work->accel.z = -0.1f;
                }
                if (work->pos.x < -5.0f) {
                    work->accel.x = 0.1f;
                } else if (work->pos.x > 5.0f) {
                    work->accel.x = -0.1f;
                } else {
                    work->endStep++;
                }
                func_800B31C0_B3DC0(&work->speed, &work->accel, &work->speed);
            } else if (work->move < 0.4f) {
                work->endStep++;
            }
            work->move = func_800B33B0_B3FB0(&work->speed);
            func_800B31C0_B3DC0(&work->nextPos, &work->pos, &work->speed);
            func_80104074_17BE24_FiletRelay(&work->pos, &work->nextPos, &work->speed, &work->normal, &work->move);
            func_800B3170_B3D70(&work->pos, &work->nextPos);
            omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            func_801048F8_17C6A8_FiletRelay(obj, work->move);
            break;
        case 3:
            if (func_801089D4_180784_FiletRelay() < 0) {
                work->endStep = 10;
            } else if (func_801089D4_180784_FiletRelay() == work->team) {
                work->endStep = 20;
            } else {
                work->endStep = 50;
            }
            break;
        case 10:
            if (work->step++ > 50) {
                work->endStep = 50;
            }
            break;
        case 20:
            if (work->order == -1 || work->order == 2) {
                work->endStep++;
            } else {
                work->endStep = 25;
            }
            break;
        case 21:
            obj->rot.y = func_800B75A8_B81A8(work->pos.x, -1300.0f - work->pos.z);
            func_8010474C_17C4FC_FiletRelay(obj, 3);
            func_801088A4_180654_FiletRelay(work->camera, &D_80109380_181130_FiletRelay, &D_8010938C_18113C_FiletRelay, 60.0f, 0.0f);
            work->endStep++;
            break;
        case 22:
            if (func_8010483C_17C5EC_FiletRelay(obj)) {
                work->endStep++;
            }
            if (++work->step == 11) {
                offset.x = 0.0f - work->pos.x;
                offset.z = -1250.0f - work->pos.z;
                func_800B3160_B3D60(&speed, offset.x * 0.028f, 7.0f, offset.z * 0.028f);
                func_800B3160_B3D60(&rotSpeed, 0.0f, 0.0f, 0.0f);
                func_80104488_17C238_FiletRelay(work->team, &work->pos, &speed, &rotSpeed);
                func_80104578_17C328_FiletRelay(work->team);
                func_80103FF8_17BDA8_FiletRelay();
            }
            break;
        case 23:
            func_80108714_1804C4_FiletRelay(work->camera, &offset);
            work->angle = func_800B75A8_B81A8(offset.x - work->pos.x, offset.z - work->pos.z) - 360.0f;
            work->endStep++;
            break;
        case 24:
            work->size = work->angle - obj->rot.y;
            if (ABS(work->size) > 1.0f) {
                work->angleSpeed = work->size / 30.0f;
                if (work->angleSpeed < 0.0f) {
                    work->angleSpeed = -work->angleSpeed;
                }
                if (work->angleSpeed > 1.0f) {
                    work->angleSpeed = 1.0f;
                }
                if (work->size <= 0.0f) {
                    work->angleSpeed = -work->angleSpeed;
                }
                obj->rot.y = work->angleSpeed * 30.0f + obj->rot.y;
            } else {
                obj->rot.y = work->angle;
                func_80079718_7A318(0x103, work->character);
                work->endStep++;
            }
            break;
        case 25:
            func_8010474C_17C4FC_FiletRelay(obj, 10);
            work->endStep = 100;
            break;
        case 50:
            if (work->timer++ > 30) {
                work->endStep++;
            }
            break;
        case 51:
            func_8010474C_17C4FC_FiletRelay(obj, 11);
            if (work->order == -1 || work->order == 2) {
                work->endStep++;
            } else {
                work->endStep = 100;
            }
            break;
        case 52:
            func_80108714_1804C4_FiletRelay(work->camera, &center);
            func_801086B4_180464_FiletRelay(work->camera, &rot);
            rot.x -= 0.12f;
            center.y += 0.8f;
            center.z += 0.8f;
            func_80108770_180520_FiletRelay(work->camera, &center, &rot, 0.0f, 0.0f);
            break;
        case 100:
            break;
    }
}

void func_80106A2C_17E7DC_FiletRelay(omObjData *obj) {
    RelayPlayerWork *work = obj->data;

    if (D_80109398_181148_FiletRelay[func_80108990_180740_FiletRelay()] != NULL) {
        D_80109398_181148_FiletRelay[func_80108990_180740_FiletRelay()](obj, work);
    }
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    func_80029714_2A314(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
}

void func_80106AD8_17E888_FiletRelay(omObjData *obj, s32 player) {
    RelayPlayerWork *work;
    s8 character = gPlayers[player].character;
    s16 id;
    s32 i;

    obj->model[0] = func_80018A98_19698(D_80109274_181024_FiletRelay[character].file, 0xAD9);
    obj->model[1] = func_80018A64_19664(13, 0xAD9);
    func_8003C8E0_3D4E0(obj->model[1]);
    work = func_80027154_27D54(sizeof(RelayPlayerWork), 0x7918);
    HANG_IF(work == NULL);
    func_800B0EF0_B1AF0(work, 0, sizeof(RelayPlayerWork));
    obj->data = work;
    for (i = 0; i < 12; i++) {
        obj->motion[i] = func_8002C8B8_2D4B8(DataRead(D_801092D4_181084_FiletRelay[i].file), 0x18);
        HANG_IF(obj->motion[i] < 0);
        work->motions[i].length = func_8002CA14_2D614(obj->motion[i]);
        work->motions[i].time = D_801092D4_181084_FiletRelay[i].time;
    }
    work->player = player;
    work->port = gPlayers[player].port;
    work->team = gPlayers[player].group;
    if (work->team == 0) {
        work->order = -1;
        work->camera = 0;
        work->pan = 0x20;
    } else {
        work->order = D_80109250_181000_FiletRelay[D_80109690_181440_FiletRelay][D_80109694_181444_FiletRelay++];
        work->camera = 1;
        work->pan = 0x60;
    }
    if (work->order <= 0) {
        work->mode = 1;
    } else {
        work->mode = 0;
    }
    switch (gPlayers[player].cpu_difficulty) {
        case 0:
            work->comLevel = 0;
            break;
        case 1:
            work->comLevel = 1;
            break;
        case 2:
            work->comLevel = 2;
            break;
        case 3:
            work->comLevel = 3;
            break;
        default:
            HANG_IF(TRUE);
            break;
    }
    work->character = character;
    work->radius = D_80109274_181024_FiletRelay[character].radius;
    work->goalZ = D_80109268_181018_FiletRelay[work->order];
    i = work->order + 1;
    omSetTra(obj, D_80109160_180F10_FiletRelay[i].x, D_80109160_180F10_FiletRelay[i].y, D_80109160_180F10_FiletRelay[i].z);
    if (work->mode == 1) {
        obj->rot.y = 180.0f;
        func_8010474C_17C4FC_FiletRelay(obj, 0);
    } else {
        func_8010474C_17C4FC_FiletRelay(obj, 2);
    }
    omSetSca(obj, 0.25f, 0.25f, 0.25f);
    func_80029714_2A314(obj->model[1], D_80109160_180F10_FiletRelay[i].x, D_80109160_180F10_FiletRelay[i].y, D_80109160_180F10_FiletRelay[i].z);
    func_800297E8_2A3E8(obj->model[1], 0.25f, 0.25f, 0.25f);
    func_800B3170_B3D70(&work->pos, &D_80109160_180F10_FiletRelay[i]);
    func_800B3170_B3D70(&work->nextPos, &D_80109160_180F10_FiletRelay[i]);
    func_800B3160_B3D60(&work->speed, 0.0f, 0.0f, 0.0f);
    func_800B3160_B3D60(&work->accel, 0.0f, 0.0f, 0.0f);
    work->unk60 = -1;
    id = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(D_80109274_181024_FiletRelay[character].spriteFile), 0, 0);
    HANG_IF(id == -1);
    D_80109684_181434_FiletRelay[player] = id;
    func_801045C8_17C378_FiletRelay(obj);
}

void func_80106F38_17ECE8_FiletRelay(void) {
    s32 i;

    func_80076BD0_777D0(0, 4);
    D_80109680_181430_FiletRelay[0] = func_80076D80_77980(0);
    D_80109690_181440_FiletRelay = rand8() % 6;
    D_80109694_181444_FiletRelay = 0;
    for (i = 0; i < 4; i++) {
        D_80109680_181430_FiletRelay[0][i] = omAddObj(3, 2, 12, 0, func_80106A2C_17E7DC_FiletRelay);
        func_80106AD8_17E888_FiletRelay(D_80109680_181430_FiletRelay[0][i], i);
    }
}

void func_80107018_17EDC8_FiletRelay(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omDelObj(func_80076D98_77998(0, i));
        func_8001AC44_1B844(D_80109684_181434_FiletRelay[i]);
    }
}

void func_8010707C_17EE2C_FiletRelay(void) {
    omObjData *obj;
    FishWork *work;
    s32 i;

    func_80076BD0_777D0(2, 2);
    D_8010968C_18143C_FiletRelay[0] = func_80076D80_77980(2);
    for (i = 0; i < 2; i++) {
        obj = omAddObj(4, 1, 0, 2, func_80104350_17C100_FiletRelay);
        obj->model[0] = func_80018A30_19630(D_801093AC_18115C_FiletRelay[i], 0xAD9);
        omSetSca(obj, 0.25f, 0.25f, 0.25f);
        work = func_80027154_27D54(sizeof(FishWork), 0x7918);
        HANG_IF(work == NULL);
        func_800B0EF0_B1AF0(work, 0, sizeof(FishWork));
        D_8010968C_18143C_FiletRelay[0][i]->data = work;
        D_8010968C_18143C_FiletRelay[0][i] = obj;
    }
}

void func_801071A8_17EF58_FiletRelay(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omDelObj(func_80076D98_77998(2, i));
    }
}
