#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "engine/input.h"

typedef struct PaddleMotion {
    /* 0x00 */ s16 length;
    /* 0x02 */ s16 time;
} PaddleMotion;

typedef struct PaddlePlayerWork {
    /* 0x00 */ s16 player;
    /* 0x02 */ s16 port;
    /* 0x04 */ s16 team;
    /* 0x06 */ s16 endStep;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ u16 comMode;
    /* 0x0C */ s16 comTimer;
    /* 0x0E */ s16 comLevel;
    /* 0x10 */ f32 goalZ;
    /* 0x14 */ f32 goalRange;
    /* 0x18 */ s32 motion;
    /* 0x1C */ PaddleMotion motions[3];
    /* 0x28 */ s32 endTimer;
    /* 0x2C */ s32 unk2C;
} PaddlePlayerWork; // sizeof 0x30

typedef struct ComLevel {
    /* 0x00 */ s8 wait;
    /* 0x01 */ s8 stick;
    /* 0x02 */ s8 stickNear;
    /* 0x03 */ s8 missRate;
} ComLevel;

typedef struct MotionSetup {
    /* 0x00 */ s32 file;
    /* 0x04 */ s16 time;
} MotionSetup;

typedef void (*PaddleComFunc)(omObjData *, PaddlePlayerWork *);

/* half of the field minus half of the paddle minus a margin */
#define GOAL_LIMIT_Z (54.65f - 20.35f - 0.5f)
#define ABS(x) (((x) < 0) ? -(x) : (x))

#define SIGN(x) (((x) < 0.0f) ? -1.0f : (((x) > 0.0f) ? 1.0f : 0.0f))

extern f32 D_80106AC0_1B8C10_SpeedHockey[];
extern f32 D_80106AD0_1B8C20_SpeedHockey[];
extern ComLevel D_80106AE0_1B8C30_SpeedHockey[];
extern s32 D_80106AF0_1B8C40_SpeedHockey[];
extern MotionSetup D_80106B08_1B8C58_SpeedHockey[][3];
extern PaddleComFunc D_80106B98_1B8CE8_SpeedHockey[];
extern omObjFunc D_80106BA4_1B8CF4_SpeedHockey[];
extern omObjFunc D_80106BB8_1B8D08_SpeedHockey[];
extern omObjData **D_80106EA0_1B8FF0_SpeedHockey[];
void func_80076BD0_777D0(u16 group, u16 num);
omObjData **func_80076D80_77980(s16 group);
omObjData *func_80076D98_77998(s16 group, u16 no);
u16 func_80018A64_19664(s32 file, s32 attr);
void func_8003C8E0_3D4E0(s16 model);
f32 func_8002CA14_2D614(s16 motion);
s16 func_800797DC_7A3DC(s16 seNo, s16 player);
void func_8010461C_1B676C_SpeedHockey(s32 no, omObjData *obj);
void func_8010463C_1B678C_SpeedHockey(Vec *dir, Vec *pos, Vec *prevPos);
s32 func_801046A0_1B67F0_SpeedHockey(omObjData *obj);
u8 func_80106548_1B8698_SpeedHockey(void);
s16 func_8010658C_1B86DC_SpeedHockey(void);
void func_80106598_1B86E8_SpeedHockey(s16 player);
void func_8010650C_1B865C_SpeedHockey(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold);

void func_80104D4C_1B6E9C_SpeedHockey(omObjData *obj);

void func_801047A0_1B68F0_SpeedHockey(omObjData *obj, s32 motion) {
    PaddlePlayerWork *work = obj->data;

    if (work->motions[motion].time < 0) {
        func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, work->motions[motion].length / 5, 0);
        work->motion = motion;
    } else {
        func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, work->motions[motion].length / 5, 2);
        func_80029FBC_2ABBC(obj->model[0], work->motions[motion].time);
        work->motion = motion;
    }
}

void func_801048D4_1B6A24_SpeedHockey(omObjData *obj, PaddlePlayerWork *work) {
    work->comTimer--;
    if (work->comTimer < 0) {
        work->comMode = 1;
    }
    func_8010650C_1B865C_SpeedHockey(work->port, 0, 0, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B68F0", func_8010491C_1B6A6C_SpeedHockey);

void func_80104A90_1B6BE0_SpeedHockey(omObjData *obj, PaddlePlayerWork *work) {
    f32 dist = obj->trans.z - work->goalZ;
    f32 absDist = ABS(dist);

    if (absDist < work->goalRange) {
        work->comMode = 0;
        work->comTimer = D_80106AE0_1B8C30_SpeedHockey[work->comLevel].wait;
        func_8010650C_1B865C_SpeedHockey(work->port, 0, 0, 0, 0);
    } else {
        if (absDist < work->goalRange * 2.0f) {
            dist = D_80106AE0_1B8C30_SpeedHockey[work->comLevel].stickNear * SIGN(dist);
        } else {
            dist = D_80106AE0_1B8C30_SpeedHockey[work->comLevel].stick * SIGN(dist);
        }
        func_8010650C_1B865C_SpeedHockey(work->port, 0, dist, 0, 0);
    }
}

void func_80104C00_1B6D50_SpeedHockey(omObjData *obj) {
    PaddlePlayerWork *work = obj->data;

    if (gPlayers[work->player].flags & 1) {
        D_80106B98_1B8CE8_SpeedHockey[work->comMode](obj, work);
    }
}

void func_80104C64_1B6DB4_SpeedHockey(omObjData *obj) {
    PaddlePlayerWork *work = obj->data;

    switch (work->endStep) {
        case 0:
            if (work->endTimer++ > 30) {
                if (func_8010658C_1B86DC_SpeedHockey() == work->team) {
                    func_80106598_1B86E8_SpeedHockey(work->player);
                }
                if (_CheckFlag(12)) {
                    work->endStep += 2;
                } else {
                    work->endStep++;
                }
            }
            break;
        case 1:
            if (func_8010658C_1B86DC_SpeedHockey() == work->team) {
                func_800797DC_7A3DC(0x103, work->player);
                func_801047A0_1B68F0_SpeedHockey(obj, 1);
            } else {
                func_801047A0_1B68F0_SpeedHockey(obj, 2);
            }
            work->endStep++;
            break;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B68F0", func_80104D4C_1B6E9C_SpeedHockey);

void func_801050F0_1B7240_SpeedHockey(omObjData *obj, s32 player, s32 team, s32 side) {
    PaddlePlayerWork *work;
    s8 character = gPlayers[player].character;
    s32 i;

    obj->model[0] = func_80018A98_19698(D_80106AF0_1B8C40_SpeedHockey[character], 0x6D9);
    obj->model[1] = func_80018A64_19664(13, 0x6D9);
    func_8003C8E0_3D4E0(obj->model[1]);
    work = func_80027154_27D54(sizeof(PaddlePlayerWork), 0x7918);
    HANG_IF(work == NULL);
    func_800B0EF0_B1AF0(work, 0, sizeof(PaddlePlayerWork));
    obj->data = work;
    for (i = 0; i < 3; i++) {
        obj->motion[i] = func_8002C8B8_2D4B8(DataRead(D_80106B08_1B8C58_SpeedHockey[character][i].file), 0x18);
        HANG_IF(obj->motion[i] < 0);
        work->motions[i].length = func_8002CA14_2D614(obj->motion[i]);
        work->motions[i].time = D_80106B08_1B8C58_SpeedHockey[character][i].time;
    }
    func_801047A0_1B68F0_SpeedHockey(obj, 0);
    work->player = player;
    work->port = gPlayers[player].port;
    if (team == 0) {
        work->team = 0;
    } else {
        work->team = 1;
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
    omSetTra(obj, D_80106AC0_1B8C10_SpeedHockey[side], 10.5f, 0.0f);
    omSetRot(obj, 0.0f, D_80106AD0_1B8C20_SpeedHockey[side], 0.0f);
    omSetSca(obj, 0.15f, 0.15f, 0.15f);
    func_80029714_2A314(obj->model[1], D_80106AC0_1B8C10_SpeedHockey[side], 10.5f, 0.0f);
    func_800297E8_2A3E8(obj->model[1], 0.15f, 0.15f, 0.15f);
}

void func_801053F0_1B7540_SpeedHockey(omObjData *obj) {
    s32 team;
    s32 side;

    switch (gPlayers[0].group) {
        case 0:
            team = 0;
            side = 1;
            break;
        case 1:
            team = 0;
            side = 0;
            break;
        case 2:
            team = 1;
            side = 2;
            break;
        case 3:
            team = 1;
            side = 3;
            break;
    }
    func_801050F0_1B7240_SpeedHockey(obj, 0, team, side);
    func_8010461C_1B676C_SpeedHockey(side, obj);
    obj->func = func_80104D4C_1B6E9C_SpeedHockey;
}

void func_801054A8_1B75F8_SpeedHockey(omObjData *obj) {
    s32 team;
    s32 side;

    switch (gPlayers[1].group) {
        case 0:
            team = 0;
            side = 1;
            break;
        case 1:
            team = 0;
            side = 0;
            break;
        case 2:
            team = 1;
            side = 2;
            break;
        case 3:
            team = 1;
            side = 3;
            break;
    }
    func_801050F0_1B7240_SpeedHockey(obj, 1, team, side);
    func_8010461C_1B676C_SpeedHockey(side, obj);
    obj->func = func_80104D4C_1B6E9C_SpeedHockey;
}

void func_80105560_1B76B0_SpeedHockey(omObjData *obj) {
    s32 team;
    s32 side;

    switch (gPlayers[2].group) {
        case 0:
            team = 0;
            side = 1;
            break;
        case 1:
            team = 0;
            side = 0;
            break;
        case 2:
            team = 1;
            side = 2;
            break;
        case 3:
            team = 1;
            side = 3;
            break;
    }
    func_801050F0_1B7240_SpeedHockey(obj, 2, team, side);
    func_8010461C_1B676C_SpeedHockey(side, obj);
    obj->func = func_80104D4C_1B6E9C_SpeedHockey;
}

void func_80105618_1B7768_SpeedHockey(omObjData *obj) {
    s32 team;
    s32 side;

    switch (gPlayers[3].group) {
        case 0:
            team = 0;
            side = 1;
            break;
        case 1:
            team = 0;
            side = 0;
            break;
        case 2:
            team = 1;
            side = 2;
            break;
        case 3:
            team = 1;
            side = 3;
            break;
    }
    func_801050F0_1B7240_SpeedHockey(obj, 3, team, side);
    func_8010461C_1B676C_SpeedHockey(side, obj);
    obj->func = func_80104D4C_1B6E9C_SpeedHockey;
}

void func_801056D0_1B7820_SpeedHockey(void) {
    s32 i;

    func_80076BD0_777D0(0, 4);
    D_80106EA0_1B8FF0_SpeedHockey[0] = func_80076D80_77980(0);
    for (i = 0; i < 4; i++) {
        D_80106EA0_1B8FF0_SpeedHockey[0][i] = omAddObj(2, 2, 3, 0, D_80106BB8_1B8D08_SpeedHockey[i]);
    }
}

void func_80105768_1B78B8_SpeedHockey(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omDelObj(func_80076D98_77998(0, i));
    }
}
