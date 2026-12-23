#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/camera.h"
#include "game/hmflight.h"
#include "game/util.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/audio.h"
#include "engine/input.h"
#include "engine/mallocblock.h"

typedef struct RaceGame {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 nextMode;
    /* 0x02 */ u8 step;
    /* 0x03 */ u8 timer;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 startTimer;
    /* 0x08 */ u16 frame;
    /* 0x0A */ s16 resultNum;
    /* 0x0C */ s16 result[4];
} RaceGame;

typedef struct RacePad {
    /* 0x00 */ u16 press;
    /* 0x02 */ u16 hold;
    /* 0x04 */ s8 stickX;
    /* 0x05 */ s8 stickY;
    /* 0x06 */ u16 dirPress;
    /* 0x08 */ u16 dir;
    /* 0x0A */ u16 oldDir;
} RacePad; // sizeof 0xC

typedef struct RaceCameraSetup {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ s16 viewport[4];
    /* 0x20 */ s16 scissor[4];
} RaceCameraSetup; // sizeof 0x28

typedef struct RaceCameraKey {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 fov;
    /* 0x1C */ s32 time;
} RaceCameraKey; // sizeof 0x20

typedef struct RaceCameraAnim {
    /* 0x00 */ s16 time;
    /* 0x02 */ s16 lastKey;
    /* 0x04 */ s16 key;
    /* 0x08 */ RaceCameraKey *keys;
} RaceCameraAnim;

typedef struct RaceCamera {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 no;
    /* 0x04 */ Vec center;
    /* 0x10 */ Vec rot;
    /* 0x1C */ f32 fov;
    /* 0x20 */ f32 near;
    /* 0x24 */ f32 far;
    /* 0x28 */ f32 aspect;
    /* 0x2C */ f32 inverse[4][4];
    /* 0x6C */ f32 matrix[4][4];
    /* 0xAC */ RaceCameraAnim *anim;
} RaceCamera; // sizeof 0xB0

#define ABS(x) (((x) < 0) ? -(x) : (x))

extern omObjData *D_8010AEBC_12E69C_DayAtTheRaces;

s32 func_80109B20_12D300_DayAtTheRaces(void);
u8 func_80109DA0_12D580_DayAtTheRaces(void);
s16 func_8010A018_12D7F8_DayAtTheRaces(s32 arg0);
void func_80109FC4_12D7A4_DayAtTheRaces(void);
void func_8010909C_12C87C_DayAtTheRaces(s32 num);
void func_80108670_12BE50_DayAtTheRaces(void);

extern u16 D_801011FC_101DFC;
extern u8 D_80102720_103320;
extern s16 D_800FFFD6_100BD6;
extern f32 D_800FC8F8_FD4F8[][6];
extern RaceCameraSetup D_8010AA60_12E240_DayAtTheRaces[];
extern LightSetup D_8010AAB0_12E290_DayAtTheRaces[];
extern void (*D_8010AAD0_12E2B0_DayAtTheRaces[])(RaceCamera *);
extern omObjFunc D_8010AADC_12E2BC_DayAtTheRaces[];
extern RaceGame D_8010AE70_12E650_DayAtTheRaces;
extern RacePad D_8010AE84_12E664_DayAtTheRaces[];
extern omObjData *D_8010AEB4_12E694_DayAtTheRaces[];
extern s32 D_8010AEC0_12E6A0_DayAtTheRaces;
extern MgSprite D_8010AEC8_12E6A8_DayAtTheRaces;
extern MgSprite *D_8010AF04_12E6E4_DayAtTheRaces;
extern UnkStruct_800CBB60 *D_800F86D8_F92D8;
void func_8002864C_2924C(void);
u16 func_80078EA8_79AA8(void);
void func_800B33E0_B3FE0(Vec *vec);
void func_80108414_12BBF4_DayAtTheRaces(void);
void func_801036C4_126EA4_DayAtTheRaces(void);
void func_80109AFC_12D2DC_DayAtTheRaces(s32 seed);
void func_80109C98_12D478_DayAtTheRaces(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect);
void func_80109DAC_12D58C_DayAtTheRaces(u8 mode);
s16 func_80109DE4_12D5C4_DayAtTheRaces(s16 no);
void func_80109F64_12D744_DayAtTheRaces(MgSprite *sprite);
void func_8002EDA8_2F9A8(void *arg0, struct HmfModel *model);
void func_800B1C70_B2870(Mtx *m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale);
void func_800B2400_B3000(f32 mf[4][4], f32 rx, f32 ry, f32 rz, f32 scale, f32 tx, f32 ty, f32 tz);
void func_800212A4_21EA4(s16 id);

void func_80108670_12BE50_DayAtTheRaces(void) {
    D_8010AE70_12E650_DayAtTheRaces.mode = 0;
    D_8010AE70_12E650_DayAtTheRaces.nextMode = 0;
    D_8010AE70_12E650_DayAtTheRaces.step = 0;
    D_8010AE70_12E650_DayAtTheRaces.timer = 0;
}

u16 func_8010868C_12BE6C_DayAtTheRaces(s8 stickX, s8 stickY) {
    u16 dir = 0;

    if (ABS(stickX) >= 31) {
        dir |= (stickX < 0) ? 0x200 : 0x100;
    }
    if (ABS(stickY) >= 31) {
        dir |= (stickY < 0) ? 0x400 : 0x800;
    }
    return dir;
}

void func_8010873C_12BF1C_DayAtTheRaces(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_8010AE84_12E664_DayAtTheRaces[i].oldDir = D_8010AE84_12E664_DayAtTheRaces[i].dir;
        D_8010AE84_12E664_DayAtTheRaces[i].dir = func_8010868C_12BE6C_DayAtTheRaces(D_800F870C_F930C[i], D_800FDC94_FE894[i]);
        D_8010AE84_12E664_DayAtTheRaces[i].dirPress = D_8010AE84_12E664_DayAtTheRaces[i].dir & (D_8010AE84_12E664_DayAtTheRaces[i].oldDir ^ D_8010AE84_12E664_DayAtTheRaces[i].dir);
    }
}

void func_801087E0_12BFC0_DayAtTheRaces(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_8010AE84_12E664_DayAtTheRaces[i].stickX = D_800F870C_F930C[i];
        D_8010AE84_12E664_DayAtTheRaces[i].stickY = D_800FDC94_FE894[i];
        D_8010AE84_12E664_DayAtTheRaces[i].hold = D_800F9D24_FA924[i];
        D_8010AE84_12E664_DayAtTheRaces[i].press = D_8010163C_10223C[i];
    }
}

void func_80108870_12C050_DayAtTheRaces(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F870C_F930C[i] = D_8010AE84_12E664_DayAtTheRaces[i].stickX;
        D_800FDC94_FE894[i] = D_8010AE84_12E664_DayAtTheRaces[i].stickY;
        D_800F9D24_FA924[i] = D_8010AE84_12E664_DayAtTheRaces[i].hold;
        D_8010163C_10223C[i] = D_8010AE84_12E664_DayAtTheRaces[i].press;
    }
}

void func_80108900_12C0E0_DayAtTheRaces(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F870C_F930C[i] = D_800FDC94_FE894[i] = 0;
        D_8010163C_10223C[i] = D_800F9D24_FA924[i] = 0;
    }
}

void func_80108954_12C134_DayAtTheRaces(RaceCamera *camera) {
    func_800B3170_B3D70(&camera->rot, &D_8010AA60_12E240_DayAtTheRaces[camera->no].rot);
    camera->fov = 26.0f;
    camera->aspect = 4.0f / 3.0f;
}

void func_801089BC_12C19C_DayAtTheRaces(RaceCameraAnim *anim, RaceCameraKey *out) {
    RaceCameraKey *key = &anim->keys[anim->key];
    RaceCameraKey *oldKey;
    f32 rate;

    if (anim->key - 1 < 0) {
        oldKey = key;
    } else {
        oldKey = &anim->keys[anim->key - 1];
    }
    rate = (f32)(anim->time - oldKey->time) / (f32)(key->time - oldKey->time);
    func_800B3200_B3E00(&out->center, &key->center, &oldKey->center);
    func_800B3240_B3E40(&out->center, rate, &out->center);
    func_800B31C0_B3DC0(&out->center, &out->center, &oldKey->center);
    func_800B3200_B3E00(&out->rot, &key->rot, &oldKey->rot);
    func_800B3240_B3E40(&out->rot, rate, &out->rot);
    func_800B31C0_B3DC0(&out->rot, &out->rot, &oldKey->rot);
    out->fov = (key->fov - oldKey->fov) * rate + oldKey->fov;
}

void func_80108AF4_12C2D4_DayAtTheRaces(RaceCamera *camera) {
    RaceCameraAnim *anim = camera->anim;
    RaceCameraKey key;

    HANG_IF(anim == NULL);
    func_801089BC_12C19C_DayAtTheRaces(anim, &key);
    func_80109C98_12D478_DayAtTheRaces(camera->no, &key.center, &key.rot, key.fov, 0.0f);
    anim->time++;
    if (anim->time >= anim->keys[anim->key].time) {
        anim->key++;
    }
    if (anim->time >= anim->keys[anim->lastKey].time) {
        camera->mode = 0;
    }
}

void func_80108BB0_12C390_DayAtTheRaces(const f32 in[4][4], f32 out[4][4]) {
    f32 det;

    det = in[0][0] * in[1][1] * in[2][2] + in[0][1] * in[1][2] * in[2][0] + in[0][2] * in[1][0] * in[2][1]
        - (in[0][2] * in[1][1] * in[2][0] + in[0][1] * in[1][0] * in[2][2] + in[0][0] * in[1][2] * in[2][1]);
    if (det == 0.0f) {
        det = 1.0f;
    } else {
        det = 1.0f / det;
    }
    out[0][0] = (in[1][1] * in[2][2] - in[1][2] * in[2][1]) * det;
    out[0][1] = -((in[0][1] * in[2][2] - in[0][2] * in[2][1]) * det);
    out[0][2] = (in[0][1] * in[1][2] - in[0][2] * in[1][1]) * det;
    out[0][3] = in[0][3];
    out[1][0] = -((in[1][0] * in[2][2] - in[1][2] * in[2][0]) * det);
    out[1][1] = (in[0][0] * in[2][2] - in[0][2] * in[2][0]) * det;
    out[1][2] = -((in[0][0] * in[1][2] - in[0][2] * in[1][0]) * det);
    out[1][3] = in[1][3];
    out[2][0] = (in[1][0] * in[2][1] - in[1][1] * in[2][0]) * det;
    out[2][1] = -((in[0][0] * in[2][1] - in[0][1] * in[2][0]) * det);
    out[2][2] = (in[0][0] * in[1][1] - in[0][1] * in[1][0]) * det;
    out[2][3] = in[2][3];
    out[3][0] = -(out[0][0] * in[3][0] + out[1][0] * in[3][1] + out[2][0] * in[3][2]);
    out[3][1] = -(out[0][1] * in[3][0] + out[1][1] * in[3][1] + out[2][1] * in[3][2]);
    out[3][2] = -(out[0][2] * in[3][0] + out[1][2] * in[3][1] + out[2][2] * in[3][2]);
    out[3][3] = in[3][3];
}

void func_80108E20_12C600_DayAtTheRaces(omObjData *obj) {
    RaceCamera *work = obj->data;
    HuCamera *camera = &D_800C9B80_CA780[work->no];
    HuCamMtxs *mtxs = &camera->mtxs[D_800FFFD6_100BD6];

    if (D_8010AAD0_12E2B0_DayAtTheRaces[work->mode] != NULL) {
        D_8010AAD0_12E2B0_DayAtTheRaces[work->mode](work);
    }
    func_800202DC_20EDC(work->no, work->fov, work->near, work->far);
    func_800B1C70_B2870(&mtxs->perspMtx, &camera->perspNorm, camera->fov, work->aspect, camera->near, camera->far, 1.0f);
    func_800B2400_B3000(work->matrix, work->rot.x, work->rot.y, work->rot.z, 1.0f, work->center.x, work->center.y, work->center.z);
    func_80108BB0_12C390_DayAtTheRaces(work->matrix, work->inverse);
    func_800B3040_B3C40((Mtx *)work->inverse, &mtxs->lookAtMtx);
    D_800FC8F8_FD4F8[work->no][1] = work->center.x;
    D_800FC8F8_FD4F8[work->no][2] = work->center.z;
    D_800FC8F8_FD4F8[work->no][0] = work->rot.y;
    D_800FC8F8_FD4F8[work->no][3] = 5000.0f;
}

void func_80108FE4_12C7C4_DayAtTheRaces(omObjData *obj) {
    MgSprite *sprite = D_8010AEC8_12E6A8_DayAtTheRaces.next;
    s16 model;

    while (sprite != NULL) {
        if (sprite->func != NULL && !(sprite->flags & 1)) {
            sprite->func(sprite);
            model = D_800F86D8_F92D8[sprite->id].unk00;
            func_80029714_2A314(model, sprite->pos.x, sprite->pos.y, sprite->pos.z);
            func_800297E8_2A3E8(model, sprite->scale, sprite->scale, sprite->scale);
            func_800211E8_21DE8(sprite->id, sprite->alpha);
        }
        sprite = sprite->next;
    }
}

void func_8010909C_12C87C_DayAtTheRaces(s32 num) {
    func_80020D20_21920((s16)num);
    D_8010AEBC_12E69C_DayAtTheRaces = omAddObj(6, 0, 0, -1, func_80108FE4_12C7C4_DayAtTheRaces);
    D_8010AEC8_12E6A8_DayAtTheRaces.flags = 1;
    D_8010AEC8_12E6A8_DayAtTheRaces.next = NULL;
    D_8010AEC8_12E6A8_DayAtTheRaces.prev = NULL;
    D_8010AF04_12E6E4_DayAtTheRaces = &D_8010AEC8_12E6A8_DayAtTheRaces;
}

void func_80109104_12C8E4_DayAtTheRaces(void) {
    func_80109FC4_12D7A4_DayAtTheRaces();
    omDelObj(D_8010AEBC_12E69C_DayAtTheRaces);
    func_80023124_23D24();
}

void func_80109134_12C914_DayAtTheRaces(omObjData *obj) {
    switch (D_8010AE70_12E650_DayAtTheRaces.step) {
        case 0:
            D_8010AE70_12E650_DayAtTheRaces.unk04 = 0;
            D_8010AE70_12E650_DayAtTheRaces.startTimer = 0;
            D_8010AE70_12E650_DayAtTheRaces.frame = 0;
            D_8010AE70_12E650_DayAtTheRaces.step = 1;
            for (D_8010AE70_12E650_DayAtTheRaces.resultNum = 0; D_8010AE70_12E650_DayAtTheRaces.resultNum < 4; D_8010AE70_12E650_DayAtTheRaces.resultNum++) {
                D_8010AE70_12E650_DayAtTheRaces.result[D_8010AE70_12E650_DayAtTheRaces.resultNum] = -1;
            }
            D_8010AE70_12E650_DayAtTheRaces.resultNum = 0;
            func_80109AFC_12D2DC_DayAtTheRaces(rand8());
            InitFadeIn(0, 16);
            break;
        case 1:
            if (func_8008F618_90218() == 0) {
                D_8010AE70_12E650_DayAtTheRaces.step++;
            }
            break;
        case 2:
            PlayMusic(0x58);
            D_8010AE70_12E650_DayAtTheRaces.step++;
            break;
    }
}

void func_80109240_12CA20_DayAtTheRaces(void) {
}

void func_80109248_12CA28_DayAtTheRaces(omObjData *obj) {
    if (func_80078EA8_79AA8() + D_80102720_103320 == 0) {
        if (D_8010AE70_12E650_DayAtTheRaces.startTimer >= 0) {
            D_8010AE70_12E650_DayAtTheRaces.startTimer++;
            if (D_8010AE70_12E650_DayAtTheRaces.startTimer == 30) {
                func_800691FC_69DFC(0xF);
            }
            if (D_8010AE70_12E650_DayAtTheRaces.startTimer > 30 && func_80069538_6A138() == 0) {
                D_8010AE70_12E650_DayAtTheRaces.startTimer = -1;
            }
        }
    }
}

void func_801092E4_12CAC4_DayAtTheRaces(void) {
}

void func_801092EC_12CACC_DayAtTheRaces(omObjData *obj) {
    switch (D_8010AE70_12E650_DayAtTheRaces.step) {
        case 0:
            if (func_80069538_6A138() == 0) {
                D_8010AE70_12E650_DayAtTheRaces.step++;
                D_8010AE70_12E650_DayAtTheRaces.timer = 60;
            }
            break;
        case 1:
            if (--D_8010AE70_12E650_DayAtTheRaces.timer == 0xFF) {
                D_8010AE70_12E650_DayAtTheRaces.step++;
            }
            break;
        case 2:
            gPlayers[0].coins_mg_bonus = func_80109DE4_12D5C4_DayAtTheRaces(0);
            gPlayers[1].coins_mg_bonus = func_80109DE4_12D5C4_DayAtTheRaces(1);
            gPlayers[2].coins_mg_bonus = func_80109DE4_12D5C4_DayAtTheRaces(2);
            gPlayers[3].coins_mg_bonus = func_80109DE4_12D5C4_DayAtTheRaces(3);
            func_80109DAC_12D58C_DayAtTheRaces(5);
            break;
    }
}

void func_801093E8_12CBC8_DayAtTheRaces(omObjData *obj) {
    switch (D_8010AE70_12E650_DayAtTheRaces.step) {
        case 0:
            func_80079614_7A214(20);
            func_800794A8_7A0A8(20);
            InitFadeOut(0, 20);
            D_8010AE70_12E650_DayAtTheRaces.step++;
            break;
        case 1:
            if (func_8008F618_90218() == 0) {
                D_8010AE70_12E650_DayAtTheRaces.step++;
            }
            break;
        case 2:
            func_80108414_12BBF4_DayAtTheRaces();
            func_801036C4_126EA4_DayAtTheRaces();
            func_80109104_12C8E4_DayAtTheRaces();
            func_8002864C_2924C();
            omOvlReturnEx(1);
            break;
    }
}

void func_801094AC_12CC8C_DayAtTheRaces(omObjData *obj) {
    if (D_801011FC_101DFC == 1 && D_8010AE70_12E650_DayAtTheRaces.mode != 5) {
        func_80109DAC_12D58C_DayAtTheRaces(5);
    }
    D_8010AE70_12E650_DayAtTheRaces.mode = D_8010AE70_12E650_DayAtTheRaces.nextMode;
    if (D_8010AE70_12E650_DayAtTheRaces.mode == 1 || D_8010AE70_12E650_DayAtTheRaces.mode == 2) {
        func_8010873C_12BF1C_DayAtTheRaces();
    } else {
        func_801087E0_12BFC0_DayAtTheRaces();
        func_80108900_12C0E0_DayAtTheRaces();
    }
    D_8010AADC_12E2BC_DayAtTheRaces[D_8010AE70_12E650_DayAtTheRaces.mode](obj);
    D_8010AE70_12E650_DayAtTheRaces.frame++;
}

void func_80109570_12CD50_DayAtTheRaces(omObjData *obj) {
    if (D_8010AE70_12E650_DayAtTheRaces.mode != 1 && D_8010AE70_12E650_DayAtTheRaces.mode != 2) {
        func_80108870_12C050_DayAtTheRaces();
    }
}

void func_801095A4_12CD84_DayAtTheRaces(Vec *vec) {
    if (!(func_800B33B0_B3FB0(vec) < 0.001f)) {
        func_800B33E0_B3FE0(vec);
    }
}

void func_801095F0_12CDD0_DayAtTheRaces(void) {
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80108670_12BE50_DayAtTheRaces();
    func_8010909C_12C87C_DayAtTheRaces(30);
}

void func_80109628_12CE08_DayAtTheRaces(void) {
    RaceCamera *work;
    s32 i;

    func_80020070_20C70(2);
    for (i = 0; i < 2; i++) {
        func_80020718_21318(i, func_8002EDA8_2F9A8, D_800FC8F8_FD4F8[i]);
        ViewportSet(i, D_8010AA60_12E240_DayAtTheRaces[i].viewport[0], D_8010AA60_12E240_DayAtTheRaces[i].viewport[1], 511.0f, D_8010AA60_12E240_DayAtTheRaces[i].viewport[2], D_8010AA60_12E240_DayAtTheRaces[i].viewport[3], 511.0f);
        ScissorSet(i, D_8010AA60_12E240_DayAtTheRaces[i].scissor[0], D_8010AA60_12E240_DayAtTheRaces[i].scissor[1], D_8010AA60_12E240_DayAtTheRaces[i].scissor[2], D_8010AA60_12E240_DayAtTheRaces[i].scissor[3]);
        D_8010AEB4_12E694_DayAtTheRaces[i] = omAddObj(0x7FDA, 0, 0, -1, func_80108E20_12C600_DayAtTheRaces);
        omSetStatBit(D_8010AEB4_12E694_DayAtTheRaces[i], 0xA0);
        work = func_80027154_27D54(sizeof(RaceCamera), 0x7918);
        HANG_IF(work == NULL);
        func_800B0EF0_B1AF0(work, 0, sizeof(RaceCamera));
        func_800B3170_B3D70(&work->center, &D_8010AA60_12E240_DayAtTheRaces[i].center);
        func_800B3170_B3D70(&work->rot, &D_8010AA60_12E240_DayAtTheRaces[i].rot);
        work->no = i;
        work->fov = 26.0f;
        work->near = 250.0f;
        work->far = 1500.0f;
        work->aspect = 4.0f / 3.0f;
        work->mode = 0;
        D_8010AEB4_12E694_DayAtTheRaces[i]->data = work;
    }
}

void func_801098DC_12D0BC_DayAtTheRaces(void) {
    s32 i;

    func_80026D28_27928(2);
    for (i = 0; i < 2; i++) {
        func_80026E00_27A00(i, D_8010AAB0_12E290_DayAtTheRaces[i].dir[0], D_8010AAB0_12E290_DayAtTheRaces[i].dir[1], D_8010AAB0_12E290_DayAtTheRaces[i].dir[2]);
        func_80026DAC_279AC(i, D_8010AAB0_12E290_DayAtTheRaces[i].color[0], D_8010AAB0_12E290_DayAtTheRaces[i].color[1], D_8010AAB0_12E290_DayAtTheRaces[i].color[2]);
    }
}

void func_80109A90_12D270_DayAtTheRaces(void) {
    omSetStatBit(omAddObj(0, 0, 0, -1, func_801094AC_12CC8C_DayAtTheRaces), 0xA0);
    omSetStatBit(omAddObj(7, 0, 0, -1, func_80109570_12CD50_DayAtTheRaces), 0xA0);
}

void func_80109AFC_12D2DC_DayAtTheRaces(s32 seed) {
    D_8010AEC0_12E6A0_DayAtTheRaces = seed % 0x8000;
}

s32 func_80109B20_12D300_DayAtTheRaces(void) {
    return D_8010AEC0_12E6A0_DayAtTheRaces;
}

s32 func_80109B2C_12D30C_DayAtTheRaces(s32 range) {
    D_8010AEC0_12E6A0_DayAtTheRaces = (D_8010AEC0_12E6A0_DayAtTheRaces * 149 + 1321) % 0x8000;
    return D_8010AEC0_12E6A0_DayAtTheRaces % range;
}

void func_80109BA4_12D384_DayAtTheRaces(s32 port, s8 stickX, s8 stickY, u16 arg3, u16 arg4) {
    D_800F870C_F930C[port] = stickX;
    D_800FDC94_FE894[port] = stickY;
    D_800F9D24_FA924[port] = arg4;
    D_8010163C_10223C[port] = arg3;
}

u16 func_80109BE0_12D3C0_DayAtTheRaces(s32 no) {
    return D_8010AE84_12E664_DayAtTheRaces[no].dirPress;
}

void func_80109BFC_12D3DC_DayAtTheRaces(s32 no, Vec *rot) {
    RaceCamera *work = D_8010AEB4_12E694_DayAtTheRaces[no]->data;

    if (work->mode == 1) {
        func_80108954_12C134_DayAtTheRaces(work);
    }
    if (rot != NULL) {
        func_800B3170_B3D70(rot, &work->rot);
    }
}

void func_80109C5C_12D43C_DayAtTheRaces(s32 no, Vec *center) {
    RaceCamera *work = D_8010AEB4_12E694_DayAtTheRaces[no]->data;

    if (center != NULL) {
        func_800B3170_B3D70(center, &work->center);
    }
}

void func_80109C98_12D478_DayAtTheRaces(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect) {
    RaceCamera *work = D_8010AEB4_12E694_DayAtTheRaces[no]->data;

    if (center != NULL) {
        func_800B3170_B3D70(&work->center, center);
    }
    if (rot != NULL) {
        func_800B3170_B3D70(&work->rot, rot);
    }
    if (fov != 0.0f) {
        work->fov = fov;
    }
    if (aspect != 0.0f) {
        work->aspect = aspect;
    }
}

void func_80109D40_12D520_DayAtTheRaces(s32 no, RaceCameraAnim *anim) {
    RaceCamera *work = D_8010AEB4_12E694_DayAtTheRaces[no]->data;

    HANG_IF(anim == NULL);
    work->anim = anim;
    anim->key = 1;
    anim->time = 0;
    work->mode = 2;
}

s32 func_80109D7C_12D55C_DayAtTheRaces(s32 no) {
    RaceCamera *work = D_8010AEB4_12E694_DayAtTheRaces[no]->data;

    return work->mode != 2;
}

u8 func_80109DA0_12D580_DayAtTheRaces(void) {
    return D_8010AE70_12E650_DayAtTheRaces.mode;
}

void func_80109DAC_12D58C_DayAtTheRaces(u8 mode) {
    HANG_IF(mode >= 6);
    D_8010AE70_12E650_DayAtTheRaces.nextMode = mode;
    D_8010AE70_12E650_DayAtTheRaces.step = 0;
}

u16 func_80109DD8_12D5B8_DayAtTheRaces(void) {
    return D_8010AE70_12E650_DayAtTheRaces.frame;
}

s16 func_80109DE4_12D5C4_DayAtTheRaces(s16 no) {
    return D_8010AE70_12E650_DayAtTheRaces.result[no];
}

void func_80109DFC_12D5DC_DayAtTheRaces(s16 arg0, s16 arg1) {
    D_8010AE70_12E650_DayAtTheRaces.result[arg0] = arg1;
}

MgSprite *func_80109E14_12D5F4_DayAtTheRaces(u16 flags, s16 anim, void (*func)(MgSprite *)) {
    MgSprite *sprite = func_80027154_27D54(sizeof(MgSprite), 0x7918);

    if (sprite != NULL) {
        sprite->flags = flags;
        sprite->id = func_80020EBC_21ABC((void *)-1, 0x684, 8);
        if (sprite->id != -1) {
            D_800F86D8_F92D8[sprite->id].unk02 = anim;
            func_80021160_21D60(sprite->id, 4, 4);
            func_80021250_21E50(sprite->id, 255, 255, 255);
            func_800212A4_21EA4(sprite->id);
            sprite->func = func;
            sprite->alpha = 255;
            sprite->scale = 1.0f;
            func_800B3160_B3D60(&sprite->pos, 0.0f, 0.0f, 0.0f);
            func_800B3160_B3D60(&sprite->speed, 0.0f, 0.0f, 0.0f);
            func_800B3160_B3D60(&sprite->accel, 0.0f, 0.0f, 0.0f);
            sprite->next = NULL;
            sprite->prev = D_8010AF04_12E6E4_DayAtTheRaces;
            D_8010AF04_12E6E4_DayAtTheRaces->next = sprite;
            D_8010AF04_12E6E4_DayAtTheRaces = sprite;
            return sprite;
        }
        func_800271D8_27DD8(sprite);
    }
    return NULL;
}

void func_80109F64_12D744_DayAtTheRaces(MgSprite *sprite) {
    func_8002308C_23C8C(sprite->id);
    sprite->prev->next = sprite->next;
    if (sprite->next != NULL) {
        sprite->next->prev = sprite->prev;
    } else {
        D_8010AF04_12E6E4_DayAtTheRaces = sprite->prev;
    }
    func_800271D8_27DD8(sprite);
}

void func_80109FC4_12D7A4_DayAtTheRaces(void) {
    MgSprite *sprite;

    while ((sprite = D_8010AF04_12E6E4_DayAtTheRaces) != &D_8010AEC8_12E6A8_DayAtTheRaces) {
        func_80109F64_12D744_DayAtTheRaces(sprite);
    }
}

s16 func_8010A018_12D7F8_DayAtTheRaces(s32 arg0) {
    void *temp_v0;
    s16 temp_s0;

    temp_v0 = DataReadTemp(arg0);
    temp_s0 = func_8003DF08_3EB08(temp_v0);
    DataCloseTemp(temp_v0);
    return temp_s0;
}
