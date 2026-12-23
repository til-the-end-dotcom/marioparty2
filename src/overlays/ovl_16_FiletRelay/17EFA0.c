#include "common.h"
#include "types.h"
#include "overlays/ovl_16.h"
#include "game/camera.h"
#include "game/hmflight.h"
#include "game/esprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/audio.h"
#include "engine/input.h"
#include "engine/mallocblock.h"

typedef struct RelayGame {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 nextMode;
    /* 0x02 */ u8 step;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s16 startTimer;
    /* 0x0A */ s16 time;
    /* 0x0C */ s16 winner[3];
    /* 0x12 */ s16 winnerNum;
    /* 0x14 */ s16 winnerSide;
    /* 0x16 */ u16 frame;
} RelayGame;

typedef struct RelayCameraSetup {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ s16 viewport[4];
    /* 0x20 */ s16 scissor[4];
} RelayCameraSetup; // sizeof 0x28

typedef struct RelayCamera {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 no;
    /* 0x06 */ s16 centerNo;
    /* 0x08 */ Vec center[8];
    /* 0x68 */ Vec rot;
    /* 0x74 */ f32 fov;
    /* 0x78 */ f32 near;
    /* 0x7C */ f32 far;
    /* 0x80 */ f32 aspect;
    /* 0x84 */ f32 inverse[4][4];
    /* 0xC4 */ f32 matrix[4][4];
} RelayCamera; // sizeof 0x104

extern omObjData *D_801096D8_181488_FiletRelay;

u8 func_80108990_180740_FiletRelay(void);
s16 func_801089D4_180784_FiletRelay(void);
s16 func_80108C20_1809D0_FiletRelay(s32 arg0);
void func_80108BCC_18097C_FiletRelay(void);
void func_8010729C_17F04C_FiletRelay(void);
void func_80107438_17F1E8_FiletRelay(s32 num);
void func_801071F0_17EFA0_FiletRelay(void);

extern u16 D_801011FC_101DFC;
extern u8 D_80102720_103320;
extern s16 D_800FFFD6_100BD6;
extern f32 D_800FC8F8_FD4F8[][6];
extern f32 D_801093C0_181170_FiletRelay;
extern RelayCameraSetup D_801093C4_181174_FiletRelay[];
extern LightSetup D_80109414_1811C4_FiletRelay[];
extern omObjFunc D_80109434_1811E4_FiletRelay[];
extern void (*D_80109448_1811F8_FiletRelay[])(RelayCamera *);
extern RelayGame D_801096A0_181450_FiletRelay;
extern PadSave D_801096B8_181468_FiletRelay[];
extern omObjData *D_801096D0_181480_FiletRelay[];
extern RelaySprite D_801096E0_181490_FiletRelay;
extern RelaySprite *D_8010971C_1814CC_FiletRelay;
extern UnkStruct_800CBB60 *D_800F86D8_F92D8;
void func_8002864C_2924C(void);
u16 func_80078EA8_79AA8(void);
void func_800B33E0_B3FE0(Vec *vec);
void func_80107018_17EDC8_FiletRelay(void);
void func_80103E44_17BBF4_FiletRelay(void);
void func_8010899C_18074C_FiletRelay(u8 mode);
void func_80108B6C_18091C_FiletRelay(RelaySprite *sprite);
void func_8002EDA8_2F9A8(void *arg0, struct HmfModel *model);
void func_800B1C70_B2870(Mtx *m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale);
void func_800B2400_B3000(f32 mf[4][4], f32 rx, f32 ry, f32 rz, f32 scale, f32 tx, f32 ty, f32 tz);
void func_800212A4_21EA4(s16 id);

void func_801071F0_17EFA0_FiletRelay(void) {
    D_801096A0_181450_FiletRelay.mode = 0;
    D_801096A0_181450_FiletRelay.nextMode = 0;
    D_801096A0_181450_FiletRelay.step = 0;
    D_801096A0_181450_FiletRelay.timer = 0;
}

void func_8010720C_17EFBC_FiletRelay(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_801096B8_181468_FiletRelay[i].stickX = D_800F870C_F930C[i];
        D_801096B8_181468_FiletRelay[i].stickY = D_800FDC94_FE894[i];
        D_801096B8_181468_FiletRelay[i].hold = D_800F9D24_FA924[i];
        D_801096B8_181468_FiletRelay[i].press = D_8010163C_10223C[i];
    }
}

void func_8010729C_17F04C_FiletRelay(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F870C_F930C[i] = D_801096B8_181468_FiletRelay[i].stickX;
        D_800FDC94_FE894[i] = D_801096B8_181468_FiletRelay[i].stickY;
        D_800F9D24_FA924[i] = D_801096B8_181468_FiletRelay[i].hold;
        D_8010163C_10223C[i] = D_801096B8_181468_FiletRelay[i].press;
    }
}

void func_8010732C_17F0DC_FiletRelay(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F870C_F930C[i] = D_800FDC94_FE894[i] = 0;
        D_8010163C_10223C[i] = D_800F9D24_FA924[i] = 0;
    }
}

void func_80107380_17F130_FiletRelay(omObjData *obj) {
    RelaySprite *sprite = D_801096E0_181490_FiletRelay.next;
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

void func_80107438_17F1E8_FiletRelay(s32 num) {
    func_80020D20_21920((s16)num);
    D_801096D8_181488_FiletRelay = omAddObj(5, 0, 0, -1, func_80107380_17F130_FiletRelay);
    D_801096E0_181490_FiletRelay.flags = 1;
    D_801096E0_181490_FiletRelay.next = NULL;
    D_801096E0_181490_FiletRelay.prev = NULL;
    D_8010971C_1814CC_FiletRelay = &D_801096E0_181490_FiletRelay;
}

void func_801074A0_17F250_FiletRelay(void) {
    func_80108BCC_18097C_FiletRelay();
    omDelObj(D_801096D8_181488_FiletRelay);
    func_80023124_23D24();
}

void func_801074D0_17F280_FiletRelay(omObjData *obj) {
    switch (D_801096A0_181450_FiletRelay.step) {
        case 0:
            D_801096A0_181450_FiletRelay.startTimer = 1;
            D_801096A0_181450_FiletRelay.time = 9000;
            D_801096A0_181450_FiletRelay.frame = 0;
            D_801096A0_181450_FiletRelay.step = 1;
            D_801096A0_181450_FiletRelay.winner[0] = -1;
            D_801096A0_181450_FiletRelay.winner[1] = -1;
            D_801096A0_181450_FiletRelay.winner[2] = -1;
            D_801096A0_181450_FiletRelay.winnerNum = 0;
            D_801096A0_181450_FiletRelay.winnerSide = -1;
            InitFadeIn(0, 16);
            break;
        case 1:
            if (func_8008F618_90218() == 0) {
                D_801096A0_181450_FiletRelay.step++;
            }
            break;
        case 2:
            PlayMusic(0x29);
            func_800691FC_69DFC(0xF);
            D_801096A0_181450_FiletRelay.step++;
            break;
        case 3:
            if (func_80069538_6A138() == 0) {
                D_801096A0_181450_FiletRelay.step++;
            }
            break;
        case 4:
            func_8010899C_18074C_FiletRelay(1);
            D_801096A0_181450_FiletRelay.step = 0;
            break;
    }
}

void func_801075BC_17F36C_FiletRelay(omObjData *obj) {
    if (func_80078EA8_79AA8() + D_80102720_103320 == 0) {
        D_801096A0_181450_FiletRelay.startTimer--;
        if (D_801096A0_181450_FiletRelay.startTimer < 0) {
            func_8010899C_18074C_FiletRelay(2);
        }
    }
}

void func_80107618_17F3C8_FiletRelay(omObjData *obj) {
    if (func_80078EA8_79AA8() + D_80102720_103320 == 0) {
        D_801096A0_181450_FiletRelay.time--;
        if (D_801096A0_181450_FiletRelay.time == 900) {
            func_800691FC_69DFC(10, 30, 160, 32);
        }
        if (D_801096A0_181450_FiletRelay.time < 900) {
            func_8006D4D0_6E0D0(D_801096A0_181450_FiletRelay.time / 30 + 1);
        }
        if (D_801096A0_181450_FiletRelay.time < 0) {
            func_8006D4D0_6E0D0(0);
            func_8010899C_18074C_FiletRelay(3);
        }
    }
}

void func_801076EC_17F49C_FiletRelay(omObjData *obj) {
    switch (D_801096A0_181450_FiletRelay.step) {
        case 0:
            func_800794A8_7A0A8(45);
            func_800691FC_69DFC((D_801096A0_181450_FiletRelay.time < 0) ? 0x12 : 0x14);
            func_8006D518_6E118();
            D_801096A0_181450_FiletRelay.timer = 60;
            D_801096A0_181450_FiletRelay.step++;
            break;
        case 1:
            if (_CheckFlag(12)) {
                if (--D_801096A0_181450_FiletRelay.timer == -1) {
                    if (D_801096A0_181450_FiletRelay.winnerSide >= 0 && D_801096A0_181450_FiletRelay.winnerNum == 1) {
                        gPlayers[D_801096A0_181450_FiletRelay.winner[0]].coins_mg_bonus += 10;
                    }
                    func_8010899C_18074C_FiletRelay(4);
                }
            } else if (func_80069538_6A138() == 0) {
                D_801096A0_181450_FiletRelay.timer = 15;
                D_801096A0_181450_FiletRelay.step++;
            }
            break;
        case 3:
            if (D_801096A0_181450_FiletRelay.winnerSide < 0) {
                PlayMusic(0x57);
                func_800691FC_69DFC(0x13);
                D_801096A0_181450_FiletRelay.timer = 120;
            } else if (D_801096A0_181450_FiletRelay.winnerNum == 1) {
                D_801096A0_181450_FiletRelay.timer = 120;
                PlayMusic(0x51);
                func_800691FC_69DFC(6, gPlayers[D_801096A0_181450_FiletRelay.winner[0]].character);
            } else {
                D_801096A0_181450_FiletRelay.timer = 168;
                PlayMusic(0x52);
                func_800691FC_69DFC(0x15, gPlayers[D_801096A0_181450_FiletRelay.winner[0]].character, gPlayers[D_801096A0_181450_FiletRelay.winner[1]].character, gPlayers[D_801096A0_181450_FiletRelay.winner[2]].character);
            }
            D_801096A0_181450_FiletRelay.step++;
            break;
        case 2:
        case 4:
            if (--D_801096A0_181450_FiletRelay.timer == -1) {
                D_801096A0_181450_FiletRelay.step++;
            }
            break;
        case 5:
            if (D_801096A0_181450_FiletRelay.winnerSide >= 0) {
                if (D_801096A0_181450_FiletRelay.winnerNum == 1) {
                    gPlayers[D_801096A0_181450_FiletRelay.winner[0]].coins_mg_bonus += 10;
                } else {
                    gPlayers[D_801096A0_181450_FiletRelay.winner[0]].coins_mg_bonus += 10;
                    gPlayers[D_801096A0_181450_FiletRelay.winner[1]].coins_mg_bonus += 10;
                    gPlayers[D_801096A0_181450_FiletRelay.winner[2]].coins_mg_bonus += 10;
                }
            }
            func_8010899C_18074C_FiletRelay(4);
            break;
    }
}

void func_80107A3C_17F7EC_FiletRelay(omObjData *obj) {
    switch (D_801096A0_181450_FiletRelay.step) {
        case 0:
            func_800794A8_7A0A8(40);
            InitFadeOut(0, 20);
            D_801096A0_181450_FiletRelay.step++;
            break;
        case 1:
            if (func_8008F618_90218() == 0) {
                D_801096A0_181450_FiletRelay.step++;
            }
            break;
        case 2:
            func_80107018_17EDC8_FiletRelay();
            func_80103E44_17BBF4_FiletRelay();
            func_801074A0_17F250_FiletRelay();
            func_8002864C_2924C();
            omOvlReturnEx(1);
            break;
    }
}

void func_80107AF8_17F8A8_FiletRelay(omObjData *obj) {
    if (D_801011FC_101DFC == 1 && D_801096A0_181450_FiletRelay.mode != 4) {
        func_8010899C_18074C_FiletRelay(4);
    }
    D_801096A0_181450_FiletRelay.mode = D_801096A0_181450_FiletRelay.nextMode;
    if (D_801096A0_181450_FiletRelay.mode != 2) {
        func_8010720C_17EFBC_FiletRelay();
        func_8010732C_17F0DC_FiletRelay();
    }
    D_80109434_1811E4_FiletRelay[D_801096A0_181450_FiletRelay.mode](obj);
    D_801096A0_181450_FiletRelay.frame++;
}

void func_80107BAC_17F95C_FiletRelay(void) {
    if (D_801096A0_181450_FiletRelay.mode != 2) {
        func_8010729C_17F04C_FiletRelay();
    }
}

void func_80107BDC_17F98C_FiletRelay(RelayCamera *camera) {
    func_800B3170_B3D70(&camera->rot, &D_801093C4_181174_FiletRelay[camera->no].rot);
    camera->fov = 90.0f;
    camera->aspect = 0.675f;
}

void func_80107C44_17F9F4_FiletRelay(RelayCamera *camera) {
    camera->mode = 0;
}

void func_80107C4C_17F9FC_FiletRelay(const f32 in[4][4], f32 out[4][4]) {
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

void func_80107EBC_17FC6C_FiletRelay(omObjData *obj) {
    RelayCamera *work = obj->data;
    HuCamera *camera = &D_800C9B80_CA780[work->no];
    HuCamMtxs *mtxs = &camera->mtxs[D_800FFFD6_100BD6];

    if (D_80109448_1811F8_FiletRelay[work->mode] != NULL) {
        D_80109448_1811F8_FiletRelay[work->mode](work);
    }
    func_800202DC_20EDC(work->no, work->fov, work->near, work->far);
    func_800B1C70_B2870(&mtxs->perspMtx, &camera->perspNorm, camera->fov, work->aspect, camera->near, camera->far, 1.0f);
    func_800B2400_B3000(work->matrix, work->rot.x, work->rot.y, work->rot.z, 1.0f, work->center[work->centerNo].x, work->center[work->centerNo].y,
        work->center[work->centerNo].z);
    func_80107C4C_17F9FC_FiletRelay(work->matrix, work->inverse);
    func_800B3040_B3C40((Mtx *)work->inverse, &mtxs->lookAtMtx);
    D_800FC8F8_FD4F8[work->no][1] = work->center[work->centerNo].x;
    D_800FC8F8_FD4F8[work->no][2] = work->center[work->centerNo].z;
    D_800FC8F8_FD4F8[work->no][0] = work->rot.y;
    D_800FC8F8_FD4F8[work->no][3] = D_801093C0_181170_FiletRelay;
}

void func_801080E0_17FE90_FiletRelay(Vec *vec) {
    if (!(func_800B33B0_B3FB0(vec) < 0.001f)) {
        func_800B33E0_B3FE0(vec);
    }
}

void func_8010812C_17FEDC_FiletRelay(void) {
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_801071F0_17EFA0_FiletRelay();
    func_80107438_17F1E8_FiletRelay(30);
}

void func_80108164_17FF14_FiletRelay(void) {
    RelayCamera *work;
    s32 i;
    s32 j;

    func_80020070_20C70(2);
    for (i = 0; i < 2; i++) {
        func_80020718_21318(i, func_8002EDA8_2F9A8, D_800FC8F8_FD4F8[i]);
        ViewportSet(i, D_801093C4_181174_FiletRelay[i].viewport[0], D_801093C4_181174_FiletRelay[i].viewport[1], 511.0f, D_801093C4_181174_FiletRelay[i].viewport[2], D_801093C4_181174_FiletRelay[i].viewport[3], 511.0f);
        ScissorSet(i, D_801093C4_181174_FiletRelay[i].scissor[0], D_801093C4_181174_FiletRelay[i].scissor[1], D_801093C4_181174_FiletRelay[i].scissor[2], D_801093C4_181174_FiletRelay[i].scissor[3]);
        D_801096D0_181480_FiletRelay[i] = omAddObj(0x7FDA, 0, 0, -1, func_80107EBC_17FC6C_FiletRelay);
        omSetStatBit(D_801096D0_181480_FiletRelay[i], 0xA0);
        work = func_80027154_27D54(sizeof(RelayCamera), 0x7918);
        HANG_IF(work == NULL);
        func_800B0EF0_B1AF0(work, 0, sizeof(RelayCamera));
        for (j = 0; j < 8; j++) {
            func_800B3170_B3D70(&work->center[j], &D_801093C4_181174_FiletRelay[i].center);
        }
        func_800B3170_B3D70(&work->rot, &D_801093C4_181174_FiletRelay[i].rot);
        work->no = i;
        work->fov = 90.0f;
        work->near = 5.0f;
        work->far = 700.0f;
        work->aspect = 0.675f;
        work->mode = 0;
        D_801096D0_181480_FiletRelay[i]->data = work;
        func_8002C59C_2D19C(0x3D4, 0x3E8, 0x54, 0x60, 0x80);
    }
}

void func_80108458_180208_FiletRelay(void) {
    s32 i;

    func_80026D28_27928(2);
    for (i = 0; i < 2; i++) {
        func_80026E00_27A00(i, D_80109414_1811C4_FiletRelay[i].dir[0], D_80109414_1811C4_FiletRelay[i].dir[1], D_80109414_1811C4_FiletRelay[i].dir[2]);
        func_80026DAC_279AC(i, D_80109414_1811C4_FiletRelay[i].color[0], D_80109414_1811C4_FiletRelay[i].color[1], D_80109414_1811C4_FiletRelay[i].color[2]);
    }
}

void func_8010860C_1803BC_FiletRelay(void) {
    omSetStatBit(omAddObj(0, 0, 0, -1, func_80107AF8_17F8A8_FiletRelay), 0xA0);
    omSetStatBit(omAddObj(6, 0, 0, -1, func_80107BAC_17F95C_FiletRelay), 0xA0);
}

void func_80108678_180428_FiletRelay(s32 port, s8 stickX, s8 stickY, u16 arg3, u16 arg4) {
    D_800F870C_F930C[port] = stickX;
    D_800FDC94_FE894[port] = stickY;
    D_800F9D24_FA924[port] = arg4;
    D_8010163C_10223C[port] = arg3;
}

void func_801086B4_180464_FiletRelay(s32 no, Vec *rot) {
    RelayCamera *work = D_801096D0_181480_FiletRelay[no]->data;

    if (work->mode == 1) {
        func_80107BDC_17F98C_FiletRelay(work);
    }
    if (rot != NULL) {
        func_800B3170_B3D70(rot, &work->rot);
    }
}

void func_80108714_1804C4_FiletRelay(s32 no, Vec *center) {
    RelayCamera *work = D_801096D0_181480_FiletRelay[no]->data;
    s32 centerNo;

    if (center != NULL) {
        centerNo = work->centerNo - 1;
        if (centerNo < 0) {
            centerNo = 7;
        }
        func_800B3170_B3D70(center, &work->center[centerNo]);
    }
}

void func_80108770_180520_FiletRelay(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect) {
    RelayCamera *work = D_801096D0_181480_FiletRelay[no]->data;
    s32 i;

    if (center != NULL) {
        if (work->mode != 0) {
            for (i = 0; i < 8; i++) {
                func_800B3170_B3D70(&work->center[i], center);
            }
            work->mode = 0;
        } else {
            func_800B3170_B3D70(&work->center[work->centerNo], center);
            work->centerNo++;
            if (work->centerNo >= 8) {
                work->centerNo = 0;
            }
        }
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

void func_801088A4_180654_FiletRelay(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect) {
    RelayCamera *work = D_801096D0_181480_FiletRelay[no]->data;
    s32 i;

    if (center != NULL) {
        for (i = 0; i < 8; i++) {
            func_800B3170_B3D70(&work->center[i], center);
        }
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
    work->mode = 1;
}

u8 func_80108990_180740_FiletRelay(void) {
    return D_801096A0_181450_FiletRelay.mode;
}

void func_8010899C_18074C_FiletRelay(u8 mode) {
    HANG_IF(mode >= 5);
    D_801096A0_181450_FiletRelay.step = 0;
    D_801096A0_181450_FiletRelay.nextMode = mode;
}

void func_801089C8_180778_FiletRelay(s16 arg0) {
    D_801096A0_181450_FiletRelay.winnerSide = arg0;
}

s16 func_801089D4_180784_FiletRelay(void) {
    return D_801096A0_181450_FiletRelay.winnerSide;
}

void func_801089E0_180790_FiletRelay(s16 player) {
    s16 no = D_801096A0_181450_FiletRelay.winnerNum;

    if (no < 3) {
        D_801096A0_181450_FiletRelay.winnerNum = no + 1;
        D_801096A0_181450_FiletRelay.winner[no] = player;
    }
}

RelaySprite *func_80108A1C_1807CC_FiletRelay(u16 flags, s16 anim, void (*func)(RelaySprite *)) {
    RelaySprite *sprite = func_80027154_27D54(sizeof(RelaySprite), 0x7918);

    if (sprite != NULL) {
        sprite->flags = flags;
        sprite->id = func_80020EBC_21ABC((void *)-1, 0x284, 8);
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
            sprite->prev = D_8010971C_1814CC_FiletRelay;
            D_8010971C_1814CC_FiletRelay->next = sprite;
            D_8010971C_1814CC_FiletRelay = sprite;
            return sprite;
        }
        func_800271D8_27DD8(sprite);
    }
    return NULL;
}

void func_80108B6C_18091C_FiletRelay(RelaySprite *sprite) {
    func_8002308C_23C8C(sprite->id);
    sprite->prev->next = sprite->next;
    if (sprite->next != NULL) {
        sprite->next->prev = sprite->prev;
    } else {
        D_8010971C_1814CC_FiletRelay = sprite->prev;
    }
    func_800271D8_27DD8(sprite);
}

void func_80108BCC_18097C_FiletRelay(void) {
    RelaySprite *sprite;

    while ((sprite = D_8010971C_1814CC_FiletRelay) != &D_801096E0_181490_FiletRelay) {
        func_80108B6C_18091C_FiletRelay(sprite);
    }
}

s16 func_80108C20_1809D0_FiletRelay(s32 arg0) {
    void *temp_v0;
    s16 temp_s0;

    temp_v0 = DataReadTemp(arg0);
    temp_s0 = func_8003DF08_3EB08(temp_v0);
    DataCloseTemp(temp_v0);
    return temp_s0;
}
