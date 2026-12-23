#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/camera.h"
#include "game/hmflight.h"
#include "game/esprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/audio.h"
#include "engine/input.h"

typedef struct HockeyGame {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 nextMode;
    /* 0x02 */ u8 step;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s16 startTimer;
    /* 0x0A */ s16 time;
    /* 0x0C */ s16 winner[2];
    /* 0x10 */ s16 winnerNum;
    /* 0x12 */ s16 winnerSide;
    /* 0x14 */ u16 frame;
} HockeyGame;

u8 func_80106548_1B8698_SpeedHockey(void);
s16 func_8010658C_1B86DC_SpeedHockey(void);
void func_80106580_1B86D0_SpeedHockey(s16 arg0);
void func_80105934_1B7A84_SpeedHockey(void);
void func_801057B0_1B7900_SpeedHockey(void);

extern CameraSetup D_80106BD0_1B8D20_SpeedHockey[];
extern LightSetup D_80106C04_1B8D54_SpeedHockey[];
extern omObjFunc D_80106C24_1B8D74_SpeedHockey[];
extern HockeyGame D_80106EB0_1B9000_SpeedHockey;
extern PadSave D_80106EC6_1B9016_SpeedHockey[];
extern u8 D_80102720_103320;
extern f32 D_80101078_101C78;
extern f32 D_800F8410_F9010;
void func_8002864C_2924C(void);
u16 func_80078EA8_79AA8(void);
void func_800B33E0_B3FE0(Vec *vec);
void func_8007A7FC_7B3FC(void *arg0);
void func_8007A27C_7AE7C(s32 prio, s16 group, void *func, f32 fov, Vec *pos, Vec *rot);
void func_80105768_1B78B8_SpeedHockey(void);
void func_80104584_1B66D4_SpeedHockey(void);
s32 func_801046EC_1B683C_SpeedHockey(void);
void func_80106554_1B86A4_SpeedHockey(u8 mode);

void func_801057B0_1B7900_SpeedHockey(void) {
    D_80106EB0_1B9000_SpeedHockey.mode = 0;
    D_80106EB0_1B9000_SpeedHockey.nextMode = 0;
    D_80106EB0_1B9000_SpeedHockey.step = 0;
    D_80106EB0_1B9000_SpeedHockey.timer = 0;
}

u16 func_801057CC_1B791C_SpeedHockey(s32 file, u32 no) {
    s16 id;

    HANG_IF(no >= 2);
    id = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(file), 0, 0);
    D_80106BD0_1B8D20_SpeedHockey[no].espId = id;
    HANG_IF(id == -1);
    espDispOff(D_80106BD0_1B8D20_SpeedHockey[no].espId);
    return D_800F93FC_F9FFC[D_80106BD0_1B8D20_SpeedHockey[no].espId].unk04;
}

void func_801058A4_1B79F4_SpeedHockey(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_80106EC6_1B9016_SpeedHockey[i].stickX = D_800F870C_F930C[i];
        D_80106EC6_1B9016_SpeedHockey[i].stickY = D_800FDC94_FE894[i];
        D_80106EC6_1B9016_SpeedHockey[i].hold = D_800F9D24_FA924[i];
        D_80106EC6_1B9016_SpeedHockey[i].press = D_8010163C_10223C[i];
    }
}

void func_80105934_1B7A84_SpeedHockey(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F870C_F930C[i] = D_80106EC6_1B9016_SpeedHockey[i].stickX;
        D_800FDC94_FE894[i] = D_80106EC6_1B9016_SpeedHockey[i].stickY;
        D_800F9D24_FA924[i] = D_80106EC6_1B9016_SpeedHockey[i].hold;
        D_8010163C_10223C[i] = D_80106EC6_1B9016_SpeedHockey[i].press;
    }
}

void func_801059C4_1B7B14_SpeedHockey(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F870C_F930C[i] = D_800FDC94_FE894[i] = 0;
        D_8010163C_10223C[i] = D_800F9D24_FA924[i] = 0;
    }
}

void func_80105A18_1B7B68_SpeedHockey(omObjData *obj) {
    switch (D_80106EB0_1B9000_SpeedHockey.step) {
        case 0:
            D_80106EB0_1B9000_SpeedHockey.startTimer = 1;
            D_80106EB0_1B9000_SpeedHockey.time = 1800;
            D_80106EB0_1B9000_SpeedHockey.frame = 0;
            D_80106EB0_1B9000_SpeedHockey.step = 1;
            D_80106EB0_1B9000_SpeedHockey.winner[0] = -1;
            D_80106EB0_1B9000_SpeedHockey.winner[1] = -1;
            D_80106EB0_1B9000_SpeedHockey.winnerNum = 0;
            D_80106EB0_1B9000_SpeedHockey.winnerSide = -1;
            InitFadeIn(0, 16);
            break;
        case 1:
            if (func_8008F618_90218() == 0) {
                D_80106EB0_1B9000_SpeedHockey.step++;
            }
            break;
        case 2:
            PlayMusic(0x1D);
            func_800691FC_69DFC(0);
            D_80106EB0_1B9000_SpeedHockey.step++;
            break;
        case 3:
            if (func_80069538_6A138() == 0) {
                D_80106EB0_1B9000_SpeedHockey.step++;
            }
            break;
        case 4:
            func_80106554_1B86A4_SpeedHockey(1);
            D_80106EB0_1B9000_SpeedHockey.step = 0;
            break;
    }
}

void func_80105B00_1B7C50_SpeedHockey(omObjData *obj) {
    if (func_80078EA8_79AA8() + D_80102720_103320 == 0) {
        D_80106EB0_1B9000_SpeedHockey.startTimer--;
        if (D_80106EB0_1B9000_SpeedHockey.startTimer < 0) {
            func_800691FC_69DFC(10, 60, 160, 32);
            func_80106554_1B86A4_SpeedHockey(2);
        }
    }
}

void func_80105B6C_1B7CBC_SpeedHockey(omObjData *obj) {
    s32 side;

    if (func_80078EA8_79AA8() + D_80102720_103320 == 0) {
        D_80106EB0_1B9000_SpeedHockey.time--;
        func_8006D4D0_6E0D0(D_80106EB0_1B9000_SpeedHockey.time / 30 + 1);
        if (D_80106EB0_1B9000_SpeedHockey.time < 0) {
            func_8006D4D0_6E0D0(0);
            side = func_801046EC_1B683C_SpeedHockey();
            if (side != -1) {
                func_80106580_1B86D0_SpeedHockey(side);
            }
            func_80106554_1B86A4_SpeedHockey(3);
        }
    }
}

void func_80105C28_1B7D78_SpeedHockey(omObjData *obj) {
    switch (D_80106EB0_1B9000_SpeedHockey.step) {
        case 0:
            func_800794A8_7A0A8(60);
            func_800691FC_69DFC(3);
            func_8006D518_6E118();
            D_80106EB0_1B9000_SpeedHockey.timer = 60;
            D_80106EB0_1B9000_SpeedHockey.step++;
            break;
        case 1:
            if (_CheckFlag(12)) {
                if (--D_80106EB0_1B9000_SpeedHockey.timer == -1) {
                    if (D_80106EB0_1B9000_SpeedHockey.winnerSide >= 0) {
                        gPlayers[D_80106EB0_1B9000_SpeedHockey.winner[0]].coins_mg_bonus += 10;
                        gPlayers[D_80106EB0_1B9000_SpeedHockey.winner[1]].coins_mg_bonus += 10;
                    }
                    func_80106554_1B86A4_SpeedHockey(4);
                }
            } else if (func_80069538_6A138() == 0) {
                D_80106EB0_1B9000_SpeedHockey.timer = 15;
                D_80106EB0_1B9000_SpeedHockey.step++;
            }
            break;
        case 3:
            if (D_80106EB0_1B9000_SpeedHockey.winnerSide < 0) {
                PlayMusic(0x57);
                func_800691FC_69DFC(0x13);
                D_80106EB0_1B9000_SpeedHockey.timer = 120;
            } else {
                PlayMusic(0x52);
                func_800691FC_69DFC(0x11, gPlayers[D_80106EB0_1B9000_SpeedHockey.winner[0]].character, gPlayers[D_80106EB0_1B9000_SpeedHockey.winner[1]].character);
                D_80106EB0_1B9000_SpeedHockey.timer = 168;
            }
            D_80106EB0_1B9000_SpeedHockey.step++;
            break;
        case 2:
        case 4:
            if (--D_80106EB0_1B9000_SpeedHockey.timer == -1) {
                D_80106EB0_1B9000_SpeedHockey.step++;
            }
            break;
        case 5:
            if (D_80106EB0_1B9000_SpeedHockey.winnerSide >= 0) {
                gPlayers[D_80106EB0_1B9000_SpeedHockey.winner[0]].coins_mg_bonus += 10;
                gPlayers[D_80106EB0_1B9000_SpeedHockey.winner[1]].coins_mg_bonus += 10;
            }
            func_80106554_1B86A4_SpeedHockey(4);
            D_80106EB0_1B9000_SpeedHockey.step = 0;
            break;
    }
}

void func_80105ED4_1B8024_SpeedHockey(omObjData *obj) {
    switch (D_80106EB0_1B9000_SpeedHockey.step) {
        case 0:
            func_800794A8_7A0A8(40);
            InitFadeOut(0, 20);
            D_80106EB0_1B9000_SpeedHockey.step++;
            break;
        case 1:
            if (func_8008F618_90218() == 0) {
                D_80106EB0_1B9000_SpeedHockey.step++;
            }
            break;
        case 2:
            func_80105768_1B78B8_SpeedHockey();
            func_80104584_1B66D4_SpeedHockey();
            func_8002864C_2924C();
            func_80023124_23D24();
            omOvlReturnEx(1);
            break;
    }
}

void func_80105F90_1B80E0_SpeedHockey(omObjData *obj) {
    if (D_801011FC_101DFC == 1 && D_80106EB0_1B9000_SpeedHockey.mode != 4) {
        func_80106554_1B86A4_SpeedHockey(4);
    }
    D_80106EB0_1B9000_SpeedHockey.mode = D_80106EB0_1B9000_SpeedHockey.nextMode;
    if (D_80106EB0_1B9000_SpeedHockey.mode != 2) {
        func_801058A4_1B79F4_SpeedHockey();
        func_801059C4_1B7B14_SpeedHockey();
    }
    D_80106C24_1B8D74_SpeedHockey[D_80106EB0_1B9000_SpeedHockey.mode](obj);
    D_80106EB0_1B9000_SpeedHockey.frame++;
}

void func_80106044_1B8194_SpeedHockey(void) {
    if (D_80106EB0_1B9000_SpeedHockey.mode != 2) {
        func_80105934_1B7A84_SpeedHockey();
    }
}

void func_80106074_1B81C4_SpeedHockey(Vec *vec) {
    if (!(func_800B33B0_B3FB0(vec) < 0.001f)) {
        func_800B33E0_B3FE0(vec);
    }
}

void func_801060C0_1B8210_SpeedHockey(void) {
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_801057B0_1B7900_SpeedHockey();
    func_80020D20_21920(30);
}

void func_801060F8_1B8248_SpeedHockey(void) {
    s32 i;
    u8 camera;

    func_80018E30_19A30(1);
    for (i = 0; i < 1; i++) {
        camera = func_80018E78_19A78();
        ScissorSet(camera, D_80106BD0_1B8D20_SpeedHockey[i].scissor[0], D_80106BD0_1B8D20_SpeedHockey[i].scissor[1], D_80106BD0_1B8D20_SpeedHockey[i].scissor[2], D_80106BD0_1B8D20_SpeedHockey[i].scissor[3]);
        ViewportSet(camera, D_80106BD0_1B8D20_SpeedHockey[i].viewport[0], D_80106BD0_1B8D20_SpeedHockey[i].viewport[1], 511.0f, D_80106BD0_1B8D20_SpeedHockey[i].viewport[2], D_80106BD0_1B8D20_SpeedHockey[i].viewport[3], 511.0f);
    }
    D_80101078_101C78 = 5000.0f;
    D_800F8410_F9010 = 1000.0f;
    func_8007A27C_7AE7C(0x7FDA, func_801057CC_1B791C_SpeedHockey(D_80106BD0_1B8D20_SpeedHockey[0].file, 0), func_8007A7FC_7B3FC, D_80106BD0_1B8D20_SpeedHockey[0].fov, &D_80106BD0_1B8D20_SpeedHockey[0].pos, &D_80106BD0_1B8D20_SpeedHockey[0].rot);
    func_800202DC_20EDC(0, D_80106BD0_1B8D20_SpeedHockey[0].fov, 2000.0f, 5000.0f);
}

void func_801062EC_1B843C_SpeedHockey(void) {
    s32 i;

    func_80026D28_27928(2);
    for (i = 0; i < 2; i++) {
        func_80026E00_27A00(i, D_80106C04_1B8D54_SpeedHockey[i].dir[0], D_80106C04_1B8D54_SpeedHockey[i].dir[1], D_80106C04_1B8D54_SpeedHockey[i].dir[2]);
        func_80026DAC_279AC(i, D_80106C04_1B8D54_SpeedHockey[i].color[0], D_80106C04_1B8D54_SpeedHockey[i].color[1], D_80106C04_1B8D54_SpeedHockey[i].color[2]);
    }
}

void func_801064A0_1B85F0_SpeedHockey(void) {
    omSetStatBit(omAddObj(0, 0, 0, -1, func_80105F90_1B80E0_SpeedHockey), 0xA0);
    omSetStatBit(omAddObj(6, 0, 0, -1, func_80106044_1B8194_SpeedHockey), 0xA0);
}

void func_8010650C_1B865C_SpeedHockey(s32 port, s8 stickX, s8 stickY, u16 arg3, u16 arg4) {
    D_800F870C_F930C[port] = stickX;
    D_800FDC94_FE894[port] = stickY;
    D_800F9D24_FA924[port] = arg4;
    D_8010163C_10223C[port] = arg3;
}

u8 func_80106548_1B8698_SpeedHockey(void) {
    return D_80106EB0_1B9000_SpeedHockey.mode;
}

void func_80106554_1B86A4_SpeedHockey(u8 mode) {
    HANG_IF(mode >= 5);
    D_80106EB0_1B9000_SpeedHockey.step = 0;
    D_80106EB0_1B9000_SpeedHockey.nextMode = mode;
}

void func_80106580_1B86D0_SpeedHockey(s16 arg0) {
    D_80106EB0_1B9000_SpeedHockey.winnerSide = arg0;
}

s16 func_8010658C_1B86DC_SpeedHockey(void) {
    return D_80106EB0_1B9000_SpeedHockey.winnerSide;
}

void func_80106598_1B86E8_SpeedHockey(s16 player) {
    s16 no = D_80106EB0_1B9000_SpeedHockey.winnerNum;

    if (no < 2) {
        D_80106EB0_1B9000_SpeedHockey.winnerNum = no + 1;
        D_80106EB0_1B9000_SpeedHockey.winner[no] = player;
    }
}
