#include "common.h"
#include "game/board.h"

extern Object *D_80103E00_40B930_MinigameCoaster[];
extern u8 D_01164160[];

//?
void func_800581D0_58DD0(void);
void func_80059704_5A304(void);
void func_8005E260_5EE60(s16);
void func_80103C98_40B7C8_MinigameCoaster(void);
void func_80103DD4_40B904_MinigameCoaster(void);
void func_80103C5C_40B78C_MinigameCoaster(void);
void func_80103D34_40B864_MinigameCoaster(void);
void func_80103360_40AE90_MinigameCoaster(void);
void func_80103C18_40B748_MinigameCoaster(omObjData *);
s16 func_8005AAC0_5B6C0(s32, s32, s16, s16);

#define OBJ_MODEL(obj) ((obj)->omObj1->model[0])
#define OPEN_MESSAGE(message, x, y)                                                   \
    func_8008DACC_8E6CC(1, size, message);                                                  \
    window = func_8005AAC0_5B6C0((320 - size[0]) / 2 + (x), y, size[0], size[1]);           \
    func_800890CC_89CCC(window, message, -1, -1);                                           \
    func_80089A48_8A648(window, 0);                                                         \
    func_80057534_58134(window)
#define CONFIRM_MESSAGE(message)                                                      \
    OPEN_MESSAGE(message, 0, 150);                                                    \
    func_8005774C_5834C(window, 0);                                                         \
    D_800F920C_F9E0C[window].unk20 = 1;                                                     \
    HuPrcVSleep();                                                                    \
    func_80102884_40A3B4_MinigameCoaster(window);                                                            \
    choice = func_8008BB48_8C748(window, 0, 1);                                             \
    func_8005762C_5822C(window)
extern Vec D_80103E14_40B944_MinigameCoaster;
extern Vec D_80103E20_40B950_MinigameCoaster;
extern Vec D_80103E2C_40B95C_MinigameCoaster;
extern Vec D_80103E38_40B968_MinigameCoaster;
extern Vec D_80103E44_40B974_MinigameCoaster;
extern Vec D_80103E50_40B980_MinigameCoaster;
extern Vec D_80103E5C_40B98C_MinigameCoaster[];
extern Vec D_80103E74_40B9A4_MinigameCoaster[];
extern u32 *D_80103F4C_40BA7C_MinigameCoaster[];
extern s32 D_80103F64_40BA94_MinigameCoaster[];
extern Vec D_80103F74_40BAA4_MinigameCoaster;
extern Vec D_80103F80_40BAB0_MinigameCoaster[];
extern s8 D_800FD8AC;
void func_8005DFE8_5EBE8(s16 playerNo, u32 *motions, s32 arg2);
omObjData *func_8005845C_5905C(s32 player, Vec *pos, s32 time, Object *target);
omObjData *func_80058F18_59B18(s32 player, Vec *target, s32 time, Object *model);
void func_8005774C_5834C(s32 window, s32 arg1);
s32 func_8005973C_5A33C(s32 file, s32 x, s32 y, s32 arg3);
void func_800598A4_5A4A4(s32 icon, s32 alpha);
void func_80059914_5A514(s32 icon, s32 attr);
void func_800599AC_5A5AC(s32 icon, u8 r, u8 g, u8 b);
void func_80059698_5A298(s32 icon);
void func_80061DC4_629C4(void);
void func_800622E4_62EE4(void);
void func_80062008_62C08(void);
void func_80062340_62F40(void);
s16 func_800797DC_7A3DC(s16 seNo, s16 player);

void func_80102800_40A330(void) {
    GwSystem.current_board_index = 7;
    omInitObjMan(50, 10);
    func_80103D34_40B864_MinigameCoaster();
    func_80103C5C_40B78C_MinigameCoaster();
    func_80088640_89240();
    func_8005E570_5F170();
    omAddPrcObj(&func_80103360_40AE90_MinigameCoaster, 0x300U, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &func_80103C18_40B748_MinigameCoaster);
}

void func_80102884_40A3B4_MinigameCoaster(s16 arg0) {
    s32 thing = 1 << gPlayers[0].port;
    func_8008D59C_8E19C(arg0, thing);
}

void func_801028B8_40A3E8_MinigameCoaster(void) {
    HuPrcSleep(22);
    func_80029E80_2AA80(OBJ_MODEL(D_80103E00_40B930_MinigameCoaster[3]), 2, 1);
    omDelPrcObj(NULL);
}

void func_801028FC_40A42C_MinigameCoaster(void) {
    Vec dir;
    f32 speed[4];
    Vec pos;
    Vec target;
    f32 step;
    Object *pipe;
    s32 i;
    s32 j;
    s32 stopped;

    for (i = 0; i < 2; i++) {
        func_8005DFE8_5EBE8(i, D_80103F4C_40BA7C_MinigameCoaster[gPlayers[i].character], 2);
        func_800B3170_B3D70(&gPlayers[i].player_obj->coords, &D_80103E44_40B974_MinigameCoaster);
        gPlayers[i].flags |= 2;
        func_80056658_57258(&gPlayers[i].player_obj->coords, &D_800FD2A8_FDEA8->pos, &gPlayers[i].player_obj->rot);
        func_80044494_45094(gPlayers[i].player_obj, 0, 0);
        func_800442DC_44EDC(gPlayers[i].player_obj);
        func_80029E80_2AA80(OBJ_MODEL(gPlayers[i].player_obj), 2, 1);
    }

    pipe = func_80043510_44110(14, NULL);
    func_800B3170_B3D70(&pipe->coords, &D_80103E44_40B974_MinigameCoaster);
    func_800B3160_B3D60(&pipe->scale, 0.0f, 0.0f, 0.0f);
    D_80103E00_40B930_MinigameCoaster[1] = func_80043510_44110(176, NULL);
    func_80043DAC_449AC(D_80103E00_40B930_MinigameCoaster[1]);
    D_80103E00_40B930_MinigameCoaster[2] = func_80043510_44110(175, NULL);
    func_80043DAC_449AC(D_80103E00_40B930_MinigameCoaster[2]);
    D_80103E00_40B930_MinigameCoaster[3] = func_80043510_44110(171, NULL);
    func_80043DAC_449AC(D_80103E00_40B930_MinigameCoaster[3]);
    D_80103E00_40B930_MinigameCoaster[4] = func_80043510_44110(177, NULL);
    func_800298A4_2A4A4(OBJ_MODEL(D_80103E00_40B930_MinigameCoaster[4]), 0x80000, 0x80000);
    func_80029A8C_2A68C(OBJ_MODEL(D_80103E00_40B930_MinigameCoaster[4]));
    func_80043DAC_449AC(D_80103E00_40B930_MinigameCoaster[4]);
    func_800B3170_B3D70(&D_80103E00_40B930_MinigameCoaster[1]->coords, &D_80103E2C_40B95C_MinigameCoaster);
    func_800B3170_B3D70(&D_80103E00_40B930_MinigameCoaster[2]->coords, &D_80103E38_40B968_MinigameCoaster);
    func_800B3170_B3D70(&D_80103E00_40B930_MinigameCoaster[3]->coords, &D_80103E14_40B944_MinigameCoaster);
    func_800B3160_B3D60(&D_80103E00_40B930_MinigameCoaster[3]->scale, 1.3f, 1.3f, 1.3f);
    func_800B3160_B3D60(&D_80103E00_40B930_MinigameCoaster[3]->rot, -1.0f, 0.0f, 0.0f);
    func_80029E80_2AA80(OBJ_MODEL(D_80103E00_40B930_MinigameCoaster[1]), 2, 1);
    func_80029E80_2AA80(OBJ_MODEL(D_80103E00_40B930_MinigameCoaster[2]), 2, 1);
    func_80029FE4_2ABE4(OBJ_MODEL(D_80103E00_40B930_MinigameCoaster[3]), 4.0f);
    func_8008F624_90224(255, 255, 255);
    InitFadeIn(2, 16);
    HuPrcSleep(16);
    func_8007959C_7A19C(0x326);
    for (i = 0; i < 90; i += 10) {
        pipe->scale.z = 1.0f;
        pipe->scale.x = 1.0f;
        pipe->scale.y = sinf(i * 0.017453292519943295);
        HuPrcVSleep();
    }

    D_80103E00_40B930_MinigameCoaster[0] = func_80043510_44110(167, D_80103F64_40BA94_MinigameCoaster);
    func_800B3170_B3D70(&D_80103E00_40B930_MinigameCoaster[0]->coords, &D_80103E44_40B974_MinigameCoaster);
    func_80056658_57258(&D_80103E00_40B930_MinigameCoaster[0]->coords, &D_800FD2A8_FDEA8->pos, &D_80103E00_40B930_MinigameCoaster[0]->rot);
    func_80044494_45094(D_80103E00_40B930_MinigameCoaster[0], 1, 2);
    func_8007959C_7A19C(0x328);
    func_80044258_44E58(D_80103E00_40B930_MinigameCoaster[0]);
    step = func_800B34B0_B40B0(&D_80103E00_40B930_MinigameCoaster[0]->coords, &D_80103F74_40BAA4_MinigameCoaster) / 6.0f;
    func_80056658_57258(&D_80103E00_40B930_MinigameCoaster[0]->coords, &D_80103F74_40BAA4_MinigameCoaster, &dir);
    for (i = 0; i < 6; i++) {
        D_80103E00_40B930_MinigameCoaster[0]->coords.x += step * dir.x;
        D_80103E00_40B930_MinigameCoaster[0]->velocity.x += step * dir.y;
        D_80103E00_40B930_MinigameCoaster[0]->coords.z += step * dir.z;
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        func_8007959C_7A19C(0x328);
        func_80044494_45094(gPlayers[i].player_obj, 0, 0);
        func_80044258_44E58(gPlayers[i].player_obj);
        step = func_800B34B0_B40B0(&gPlayers[i].player_obj->coords, &D_80103F80_40BAB0_MinigameCoaster[i]) / 6.0f;
        func_80056658_57258(&gPlayers[i].player_obj->coords, &D_80103F80_40BAB0_MinigameCoaster[i], &dir);
        for (j = 0; j < 6; j++) {
            gPlayers[i].player_obj->coords.x += step * dir.x;
            gPlayers[i].player_obj->velocity.x += step * dir.y;
            gPlayers[i].player_obj->coords.z += step * dir.z;
            HuPrcVSleep();
        }
    }

    func_8007959C_7A19C(0x327);
    func_8007959C_7A19C(0x457);
    func_8005845C_5905C(0, &D_80103E20_40B950_MinigameCoaster, 24, D_80103E00_40B930_MinigameCoaster[3]);
    omAddPrcObj(func_801028B8_40A3E8_MinigameCoaster, 0x300, 0, 0);
    for (i = 90; i >= 0; i -= 10) {
        pipe->scale.y = sinf(i * 0.017453292519943295);
        HuPrcVSleep();
    }
    func_8004430C_44F0C(pipe);

    speed[0] = 0.59f;
    speed[1] = 1.21f;
    speed[2] = 0.77f;
    speed[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        func_800B3170_B3D70(&gPlayers[i].player_obj->coords, &D_80103E5C_40B98C_MinigameCoaster[i]);
    }
    while (TRUE) {
        stopped = 0;
        for (i = 0; i < 2; i++) {
            gPlayers[i].player_obj->velocity.x -= speed[i];
            if (gPlayers[i].player_obj->velocity.x <= 0.0f) {
                gPlayers[i].player_obj->velocity.x = 0.0f;
                if (speed[i] != 0.0f) {
                    func_80044530_45130(gPlayers[i].player_obj, 2, 0, 5, 2);
                }
                speed[i] = 0.0f;
                stopped++;
            }
            speed[i] *= 1.1f;
        }
        if (stopped == 2) {
            break;
        }
        HuPrcVSleep();
    }

    PlayMusic(14);
    speed[0] = 50.0f;
    func_800B3170_B3D70(&D_80103E00_40B930_MinigameCoaster[0]->coords, &D_80103E50_40B980_MinigameCoaster);
    D_80103E00_40B930_MinigameCoaster[0]->velocity.x = 700.0f;
    do {
        D_80103E00_40B930_MinigameCoaster[0]->velocity.x -= speed[0];
        if (D_80103E00_40B930_MinigameCoaster[0]->velocity.x <= 0.0f) {
            D_80103E00_40B930_MinigameCoaster[0]->velocity.x = 0.0f;
            break;
        }
        if (D_80103E00_40B930_MinigameCoaster[0]->velocity.x < 200.0f) {
            func_800B3170_B3D70(&pos, &D_80103E00_40B930_MinigameCoaster[0]->coords);
            pos.z += 200.0f;
            func_80058F18_59B18(0, &pos, 10, gPlayers[0].player_obj);
            func_80058F18_59B18(0, &pos, 10, gPlayers[1].player_obj);
            func_80044494_45094(gPlayers[0].player_obj, 3, 2);
            func_80044494_45094(gPlayers[1].player_obj, 3, 2);
            func_800B3170_B3D70(&gPlayers[0].player_obj->coords, &D_80103E74_40B9A4_MinigameCoaster[0]);
            func_800B3170_B3D70(&gPlayers[1].player_obj->coords, &D_80103E74_40B9A4_MinigameCoaster[1]);
        }
        HuPrcVSleep();
    } while (TRUE);
    func_800B3170_B3D70(&target, &gPlayers[0].player_obj->coords);
    target.z += 200.0f;
    func_80058F18_59B18(0, &target, 10, D_80103E00_40B930_MinigameCoaster[0]);
    HuPrcSleep(5);
    func_80044530_45130(gPlayers[0].player_obj, 2, 0, 5, 2);
    func_80044530_45130(gPlayers[1].player_obj, 2, 0, 5, 2);
    HuPrcSleep(5);
    func_80044530_45130(D_80103E00_40B930_MinigameCoaster[0], 0, 0, 5, 2);
}

void func_801032AC_40ADDC_MinigameCoaster(s32 message, s32 x, s32 y) {
    s16 size[2];
    s16 window;

    func_8008DACC_8E6CC(1, size, message);
    window = func_8005AAC0_5B6C0((320 - size[0]) / 2 + x, y, size[0], size[1]);
    func_800890CC_89CCC(window, message, -1, -1);
    func_80089A48_8A648(window, 0);
    func_80057534_58134(window);
    func_80057730_58330(window, 0);
    func_8005762C_5822C(window);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6E_MinigameCoaster/40A330", func_80103360_40AE90_MinigameCoaster);

void func_80103BCC_40B6FC_MinigameCoaster(void) {
    if (func_8008F618_90218() == 0) {
        func_80103DD4_40B904_MinigameCoaster();
        func_80103C98_40B7C8_MinigameCoaster();
        func_8008CE5C_8DA5C();
        func_8005E584_5F184();
        omOvlReturnEx(1);
    }
}

void func_80103C18_40B748_MinigameCoaster(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        InitFadeOut(2, 16);
        obj->func = func_80103BCC_40B6FC_MinigameCoaster;
    }
}

void func_80103C5C_40B78C_MinigameCoaster(void) {
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
    func_8005965C_5A25C();
    func_800581A0_58DA0();
}

void func_80103C98_40B7C8_MinigameCoaster(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_8005E260_5EE60(i);
    }

    for (i = 0; i < 5; i++) {
        if (D_80103E00_40B930_MinigameCoaster[i] == 0) {
            continue;
        }
        func_8004430C_44F0C(D_80103E00_40B930_MinigameCoaster[i]);
        D_80103E00_40B930_MinigameCoaster[i] = 0;
    }

    func_80059400_5A000();
    func_80059704_5A304();
    func_800581D0_58DD0();
}

void func_80103D34_40B864_MinigameCoaster(void) {
    func_80018E30_19A30(1);
    ScissorSet(0, 0, 0, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_80050E00_51A00(0x2E);
}

void func_80103DD4_40B904_MinigameCoaster(void) {
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
}
