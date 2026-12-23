#include "common.h"

void func_8010481C_2B0DCC_Last5Turns(omObjData *);
void func_80104864_2B0E14_Last5Turns(omObjData *obj);

typedef struct PanelMove {
    /* 0x00 */ s16 pos[4][4];
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 time;
} PanelMove;

#include "game/board.h"
#define WAIT_SIGNAL()          \
    D_80104B18_2B10C8_Last5Turns = 0;            \
    while (D_80104B18_2B10C8_Last5Turns == 0) {  \
        HuPrcVSleep();         \
    }
extern u8 D_01164160[];
extern s32 D_80104940_2B0EF0_Last5Turns;
extern s32 D_80104944_2B0EF4_Last5Turns;
extern s32 D_80104948_2B0EF8_Last5Turns[];
extern PanelMove D_80104958_2B0F08_Last5Turns[];
extern s32 D_801049A0_2B0F50_Last5Turns;
extern s32 D_801049A4_2B0F54_Last5Turns;
extern s16 D_801049A8_2B0F58_Last5Turns[];
extern Vec D_801049B0_2B0F60_Last5Turns;
extern Vec D_801049BC_2B0F6C_Last5Turns;
extern Vec D_801049C8_2B0F78_Last5Turns;
extern Vec D_801049D4_2B0F84_Last5Turns;
extern s32 D_80104A30_2B0FE0_Last5Turns[];
extern s32 *D_80104A44_2B0FF4_Last5Turns[];
extern Object *D_80104B10_2B10C0_Last5Turns;
extern Object *D_80104B14_2B10C4_Last5Turns;
extern s32 D_80104B18_2B10C8_Last5Turns;
extern s32 D_80104B1C_2B10CC_Last5Turns;
extern s32 D_80104B20_2B10D0_Last5Turns;
extern s32 D_80104B24_2B10D4_Last5Turns;
extern s32 D_80104B28_2B10D8_Last5Turns;
extern s32 D_80104B2C_2B10DC_Last5Turns;
extern s32 D_80104B30_2B10E0_Last5Turns;
extern s32 D_80104B34_2B10E4_Last5Turns;
extern s32 D_80104B38_2B10E8_Last5Turns;
extern s32 D_80104B3C_2B10EC_Last5Turns;
extern s32 D_80104B40_2B10F0_Last5Turns;
extern s32 D_80104B44_2B10F4_Last5Turns;
extern s32 D_80104B48_2B10F8_Last5Turns[];
extern s32 D_80104B58_2B1108_Last5Turns;
extern s32 D_80104B60_2B1110_Last5Turns[];
extern s32 D_80104B70_2B1120_Last5Turns[];
extern s32 D_80104B80_2B1130_Last5Turns;
extern BoardStatus D_80101510_102110[];
extern Vec2f D_800FC990_FD590;
extern Vec2f D_800FD854_FE454;
extern s16 D_800FA604_FB204;
void func_8005FE10_60A10(void);
void func_800601A0_60DA0(s32 playerNo, s32 arg1);
void func_800600F8_60CF8(s32 playerNo, s16 x, s16 y);
void func_8005AB50_5B750(Object *obj, s16 arg1, s16 arg2, s32 file);
Name81Alloc *func_8005A718_5B318(Object *obj, f32 speed, s16 arg2, Vec *pos);
s32 func_8005A778_5B378(Name81Alloc *move);
omObjData *func_800446B4_452B4(Object *obj, Vec *pos, s32 time);
void func_80057DA4_589A4(s32 window);
void func_8005321C_53E1C(f32 near, f32 far);
s32 func_80059FD0_5ABD0(s32 playerNo);
void func_80102D20_2AF2D0_Last5Turns(void);
void func_80103B98_2B0148_Last5Turns(void);
void func_80103D60_2B0310_Last5Turns(void);
void func_80104750_2B0D00_Last5Turns(omObjData *obj);
void func_801048B8_2B0E68_Last5Turns(void);

void func_80102C40_2AF1F0_Last5Turns(omObjData *obj);

#define WAIT_SIGNAL()          \
    D_80104B18_2B10C8_Last5Turns = 0;            \
    while (TRUE) {             \
        if (D_80104B18_2B10C8_Last5Turns != 0) { \
            break;             \
        }                      \
        HuPrcVSleep();         \
    }
s32 func_80104404_2B09B4_Last5Turns(s32 index);
s16 func_801041B4_2B0764_Last5Turns(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s16 speed);

void func_80102800_2AEDB0_Last5Turns(void) {
    omInitObjMan(30, 10);
    func_80079128_79D28();
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
    func_800581A0_58DA0();
    func_8010294C_2AEEFC_Last5Turns();
    func_80088640_89240();
    func_8005FE10_60A10();
    func_800601A0_60DA0(0, 1);
    func_800601A0_60DA0(1, 1);
    func_800601A0_60DA0(2, 1);
    func_800601A0_60DA0(3, 1);
    omAddPrcObj(func_80102D20_2AF2D0_Last5Turns, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, func_80102C40_2AF1F0_Last5Turns);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_40_Last5Turns/2AEDB0", func_8010294C_2AEEFC_Last5Turns);

void func_80102C40_2AF1F0_Last5Turns(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80102C94_2AF244_Last5Turns(void) {
    Vec pos;
    Vec at;
    Vec up;

    pos.x = 0.0f;
    pos.y = 150.0f;
    pos.z = 1300.0f;
    at.x = at.z = pos.x;
    at.y = 100.0f;
    up.x = pos.x;
    up.y = 1.0f;
    up.z = pos.x;
    func_80020260_20E60(0, &pos, &at, &up);
    func_800203DC_20FDC(0);
}

void func_80102D20_2AF2D0_Last5Turns(void) {
    s32 modelFile[4] = { 0x800A3, 0x8008B, 0x800BE, 0x80049 };
    s32 motionNo[4] = { 6, 7, 0, 9 };
    f32 scale[4] = { 1.0f, 1.0f, 5.0f, 3.0f };
    Vec pos;
    s32 backFile[6] = { 4, 12, 18, 26, 32, 39 };
    s32 hostFile[6] = { 14, 22, 40, 28, 35, 14 };
    s16 unk[6] = { 8, 9, 11, 10, 12, 13 };
    Name81Alloc *move;
    s32 file;
    s16 motion;

    func_80050E00_51A00(backFile[GwSystem.current_board_index]);
    func_8005321C_53E1C(80.0f, 8000.0f);
    if (GwSystem.current_board_index == 5) {
        D_80104B10_2B10C0_Last5Turns = MBModelFileCreate(0x800B0, 13, 1.0f, 1.0f, D_80104A30_2B0FE0_Last5Turns);
        func_8005AB50_5B750(D_80104B10_2B10C0_Last5Turns, 2, 10, D_80104944_2B0EF4_Last5Turns);
    } else {
        D_80104B10_2B10C0_Last5Turns = MBModelFileCreate(0x80000 | hostFile[GwSystem.current_board_index], 13, 1.0f, 1.0f, NULL);
        func_8005AB50_5B750(D_80104B10_2B10C0_Last5Turns, 2, 8, D_80104940_2B0EF0_Last5Turns);
    }
    func_80043DAC_449AC(D_80104B10_2B10C0_Last5Turns);
    D_80104B10_2B10C0_Last5Turns->coords.x = D_801049B0_2B0F60_Last5Turns.x;
    D_80104B10_2B10C0_Last5Turns->coords.y = D_801049B0_2B0F60_Last5Turns.y;
    D_80104B10_2B10C0_Last5Turns->coords.z = D_801049B0_2B0F60_Last5Turns.z;
    func_80056658_57258(&D_80104B10_2B10C0_Last5Turns->coords, &D_801049B0_2B0F60_Last5Turns, &D_80104B10_2B10C0_Last5Turns->rot);
    D_80104B10_2B10C0_Last5Turns->velocity.x = D_801049B0_2B0F60_Last5Turns.y;
    D_80104B10_2B10C0_Last5Turns->velocity.y = 0.0f;
    D_80104B10_2B10C0_Last5Turns->velocity.z = 0.0f;
    D_80104B14_2B10C4_Last5Turns = MBModelFileCreate(modelFile[D_80104B44_2B10F4_Last5Turns], 13, 1.0f, scale[D_80104B44_2B10F4_Last5Turns], D_80104A44_2B0FF4_Last5Turns[D_80104B44_2B10F4_Last5Turns]);
    file = D_80104948_2B0EF8_Last5Turns[D_80104B44_2B10F4_Last5Turns];
    motion = motionNo[D_80104B44_2B10F4_Last5Turns];
    if (motion != 0) {
        func_8005AB50_5B750(D_80104B14_2B10C4_Last5Turns, 2, motion, file);
    }
    func_80043DAC_449AC(D_80104B14_2B10C4_Last5Turns);
    D_80104B14_2B10C4_Last5Turns->coords.x = D_801049BC_2B0F6C_Last5Turns.x;
    D_80104B14_2B10C4_Last5Turns->coords.y = D_801049BC_2B0F6C_Last5Turns.y;
    D_80104B14_2B10C4_Last5Turns->coords.z = D_801049BC_2B0F6C_Last5Turns.z;
    PlayMusic(0x13);
    InitFadeIn(0, 16);
    HuPrcSleep(31);
    if (GwSystem.current_board_index == 5) {
        func_8007959C_7A19C(0x363);
        D_80104B30_2B10E0_Last5Turns = 0x2AF;
    } else {
        func_8007959C_7A19C(0x11E);
        D_80104B30_2B10E0_Last5Turns = 0x2A1;
    }
    D_80104B24_2B10D4_Last5Turns = 65;
    D_80104B28_2B10D8_Last5Turns = 90;
    D_80104B34_2B10E4_Last5Turns |= 1;
    D_80104B2C_2B10DC_Last5Turns = 0;
    omAddPrcObj(func_80103D60_2B0310_Last5Turns, 0x12, 0, 0);
    WAIT_SIGNAL();
    D_80104B40_2B10F0_Last5Turns = 0;
    omAddPrcObj(func_80103B98_2B0148_Last5Turns, 0x5000, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        D_80104B30_2B10E0_Last5Turns = 0x2B0;
    } else {
        D_80104B30_2B10E0_Last5Turns = 0x2A2;
    }
    D_80104B24_2B10D4_Last5Turns = 140;
    D_80104B28_2B10D8_Last5Turns = 90;
    D_80104B34_2B10E4_Last5Turns &= ~1;
    D_80104B2C_2B10DC_Last5Turns = 3;
    omAddPrcObj(func_80103D60_2B0310_Last5Turns, 0x12, 0, 0);
    WAIT_SIGNAL();
    D_80104B40_2B10F0_Last5Turns++;
    omAddPrcObj(func_80103B98_2B0148_Last5Turns, 0x5000, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        D_80104B30_2B10E0_Last5Turns = 0x2B1;
    } else {
        D_80104B30_2B10E0_Last5Turns = 0x2A3;
    }
    D_80104B24_2B10D4_Last5Turns = 140;
    D_80104B28_2B10D8_Last5Turns = 90;
    D_80104B2C_2B10DC_Last5Turns = 3;
    omAddPrcObj(func_80103D60_2B0310_Last5Turns, 0x12, 0, 0);
    WAIT_SIGNAL();
    D_80104B40_2B10F0_Last5Turns++;
    omAddPrcObj(func_80103B98_2B0148_Last5Turns, 0x5000, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        D_80104B30_2B10E0_Last5Turns = 0x2B2;
    } else {
        D_80104B30_2B10E0_Last5Turns = 0x2A4;
    }
    D_80104B24_2B10D4_Last5Turns = 140;
    D_80104B28_2B10D8_Last5Turns = 90;
    D_80104B2C_2B10DC_Last5Turns = 3;
    omAddPrcObj(func_80103D60_2B0310_Last5Turns, 0x12, 0, 0);
    WAIT_SIGNAL();
    D_80104B40_2B10F0_Last5Turns++;
    omAddPrcObj(func_80103B98_2B0148_Last5Turns, 0x5000, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        D_80104B30_2B10E0_Last5Turns = 0x2B3;
    } else {
        D_80104B30_2B10E0_Last5Turns = 0x2A5;
    }
    D_80104B24_2B10D4_Last5Turns = 140;
    D_80104B28_2B10D8_Last5Turns = 90;
    D_80104B2C_2B10DC_Last5Turns = 3;
    omAddPrcObj(func_80103D60_2B0310_Last5Turns, 0x12, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        D_80104B30_2B10E0_Last5Turns = 0x2B4;
    } else {
        D_80104B30_2B10E0_Last5Turns = 0x2A6;
    }
    D_80104B24_2B10D4_Last5Turns = 140;
    D_80104B28_2B10D8_Last5Turns = 90;
    D_80104B34_2B10E4_Last5Turns |= 1;
    D_80104B2C_2B10DC_Last5Turns = 4;
    omAddPrcObj(func_80103D60_2B0310_Last5Turns, 0x12, 0, 0);
    WAIT_SIGNAL();

    omAddPrcObj(func_801048B8_2B0E68_Last5Turns, 0x12, 0, 0);
    HuPrcSleep(30);
    func_80044530_45130(D_80104B14_2B10C4_Last5Turns, 1, 0, 5, 2);
    if (D_80104B44_2B10F4_Last5Turns != 2 && D_80104B44_2B10F4_Last5Turns != 3) {
        move = func_8005A718_5B318(D_80104B14_2B10C4_Last5Turns, 30.0f, 1, &D_801049C8_2B0F78_Last5Turns);
    } else {
        move = func_8005A718_5B318(D_80104B14_2B10C4_Last5Turns, 10.0f, 1, &D_801049D4_2B0F84_Last5Turns);
    }
    while (TRUE) {
        if (func_8005A778_5B378(move)) {
            break;
        }
        HuPrcVSleep();
    }
    HuMemMemoryFreePerm(move);
    func_80044530_45130(D_80104B14_2B10C4_Last5Turns, 0, 0, 5, 2);
    func_800B3160_B3D60(&pos, D_800C9B80_CA780->pos.x, D_80104B14_2B10C4_Last5Turns->coords.y, D_800C9B80_CA780->pos.z);
    func_800446B4_452B4(D_80104B14_2B10C4_Last5Turns, &pos, 10);
    D_80104B18_2B10C8_Last5Turns = 2;
    HuPrcSleep(30);

    if (GwSystem.current_board_index == 5) {
        func_8007959C_7A19C(0x122);
        if (D_80104B80_2B1130_Last5Turns == 1) {
            D_80104B30_2B10E0_Last5Turns = 0x2B5;
            D_80104B24_2B10D4_Last5Turns = 150;
            D_80104B28_2B10D8_Last5Turns = 50;
            D_80104B2C_2B10DC_Last5Turns = 0;
        } else {
            D_80104B30_2B10E0_Last5Turns = 0x2B6;
            D_80104B24_2B10D4_Last5Turns = 150;
            D_80104B28_2B10D8_Last5Turns = 50;
            D_80104B2C_2B10DC_Last5Turns = 5;
        }
    } else {
        if (D_80104B44_2B10F4_Last5Turns == 0) {
            func_80044530_45130(D_80104B14_2B10C4_Last5Turns, 3, 0, 5, 2);
            func_8007959C_7A19C(0xE6);
        }
        if (D_80104B44_2B10F4_Last5Turns == 1) {
            func_80044530_45130(D_80104B14_2B10C4_Last5Turns, 3, 0, 5, 2);
            func_8007959C_7A19C(0xE7);
            HuPrcSleep(4);
            func_8007959C_7A19C(0xE7);
        }
        if (D_80104B44_2B10F4_Last5Turns == 2) {
            func_8007959C_7A19C(0xEA);
        }
        D_80104B30_2B10E0_Last5Turns = D_801049A8_2B0F58_Last5Turns[D_80104B44_2B10F4_Last5Turns] + 0x2A7;
        D_80104B24_2B10D4_Last5Turns = 150;
        D_80104B28_2B10D8_Last5Turns = 50;
        if (D_80104B44_2B10F4_Last5Turns == 2) {
            D_80104B2C_2B10DC_Last5Turns = 0;
        } else {
            D_80104B2C_2B10DC_Last5Turns = 5;
        }
    }
    omAddPrcObj(func_80103D60_2B0310_Last5Turns, 0x12, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        func_80044530_45130(D_80104B14_2B10C4_Last5Turns, 2, 0, 5, 2);
    }
    if (D_80104B44_2B10F4_Last5Turns == 0 || D_80104B44_2B10F4_Last5Turns == 1) {
        func_80044530_45130(D_80104B14_2B10C4_Last5Turns, 0, 0, 5, 2);
    }
    D_80104B38_2B10E8_Last5Turns = D_80104B20_2B10D0_Last5Turns;
    func_80104418_2B09C8_Last5Turns(0);
    while (TRUE) {
        if (D_80104B18_2B10C8_Last5Turns != 0) {
            break;
        }
        HuPrcVSleep();
    }

    func_800B3160_B3D60(&pos, D_800C9B80_CA780->pos.x, 0.0f, D_800C9B80_CA780->pos.z);
    func_800446B4_452B4(D_80104B10_2B10C0_Last5Turns, &pos, 10);
    HuPrcSleep(10);
    if (GwSystem.current_board_index == 5) {
        D_80104B30_2B10E0_Last5Turns = 0x2B7;
    } else {
        D_80104B30_2B10E0_Last5Turns = 0x2AA;
    }
    D_80104B24_2B10D4_Last5Turns = 70;
    D_80104B28_2B10D8_Last5Turns = 90;
    D_80104B34_2B10E4_Last5Turns &= ~1;
    D_80104B2C_2B10DC_Last5Turns = 6;
    omAddPrcObj(func_80103D60_2B0310_Last5Turns, 0x12, 0, 0);
    WAIT_SIGNAL();
    func_800614B4_620B4(D_80104B20_2B10D0_Last5Turns, 10);
    HuPrcSleep(30);
    func_80104418_2B09C8_Last5Turns(1);
    func_800B3160_B3D60(&pos, D_801049BC_2B0F6C_Last5Turns.x, 0.0f, D_801049BC_2B0F6C_Last5Turns.z);
    func_800446B4_452B4(D_80104B14_2B10C4_Last5Turns, &pos, 10);
    HuPrcSleep(10);
    if (GwSystem.current_board_index != 5) {
        func_80044530_45130(D_80104B14_2B10C4_Last5Turns, 1, 0, 5, 2);
    }
    if (D_80104B44_2B10F4_Last5Turns != 2 && D_80104B44_2B10F4_Last5Turns != 3) {
        move = func_8005A718_5B318(D_80104B14_2B10C4_Last5Turns, 35.0f, 1, &D_801049BC_2B0F6C_Last5Turns);
    } else {
        omAddPrcObj(func_801048B8_2B0E68_Last5Turns, 0x12, 0, 0);
        move = func_8005A718_5B318(D_80104B14_2B10C4_Last5Turns, 10.0f, 1, &D_801049BC_2B0F6C_Last5Turns);
    }
    while (TRUE) {
        if (func_8005A778_5B378(move)) {
            break;
        }
        HuPrcVSleep();
    }
    HuMemMemoryFreePerm(move);
    while (TRUE) {
        if (D_80104B18_2B10C8_Last5Turns != 0) {
            break;
        }
        HuPrcVSleep();
    }
    if (D_80104B44_2B10F4_Last5Turns == 2 || D_80104B44_2B10F4_Last5Turns == 3) {
        D_80104B18_2B10C8_Last5Turns = 2;
        HuPrcVSleep();
        func_800B3160_B3D60(&pos, D_800C9B80_CA780->pos.x, 0.0f, D_800C9B80_CA780->pos.z);
        func_800446B4_452B4(D_80104B10_2B10C0_Last5Turns, &pos, 10);
    }
    HuPrcSleep(30);
    if (GwSystem.current_board_index == 5) {
        D_80104B30_2B10E0_Last5Turns = 0x2B8;
    } else {
        D_80104B30_2B10E0_Last5Turns = 0x2AB;
    }
    D_80104B24_2B10D4_Last5Turns = 65;
    D_80104B28_2B10D8_Last5Turns = 90;
    D_80104B34_2B10E4_Last5Turns |= 1;
    D_80104B2C_2B10DC_Last5Turns = 0;
    omAddPrcObj(func_80103D60_2B0310_Last5Turns, 0x12, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        func_80044530_45130(D_80104B10_2B10C0_Last5Turns, 2, 0, 5, 2);
        HuPrcSleep(45);
    }
    func_801047E8_2B0D98_Last5Turns();
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_80103B98_2B0148_Last5Turns(void) {
    s32 startY[4] = { -197, -133, -74, -19 };
    s32 endY[4] = { 16, 75, 132, 186 };
    f32 startSpeed[4] = { 29.4f, 29.4f, 29.4f, 29.4f };
    s32 index;
    s16 x;
    s16 y;
    f32 speed;
    f32 accel;
    s32 player;

    index = D_801049A0_2B0F50_Last5Turns;
    x = 24;
    y = startY[index];
    speed = startSpeed[index];
    accel = -2.1f;
    player = func_80104404_2B09B4_Last5Turns(D_80104B40_2B10F0_Last5Turns);
    while (TRUE) {
        func_800600F8_60CF8(player, x, y);
        y = y + speed;
        speed += accel;
        if (speed < 0.0f && endY[index] >= y) {
            y = endY[index];
            func_800600F8_60CF8(player, x, y);
            D_801049A0_2B0F50_Last5Turns++;
            D_80104B18_2B10C8_Last5Turns = 1;
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
}

void func_80103D60_2B0310_Last5Turns(void) {
    s16 size[2];
    char num[256];
    char name[256];
    s16 window;
    s32 player;

    if (D_80104B2C_2B10DC_Last5Turns == 1) {
        sprintf(num, "%d", D_80104B1C_2B10CC_Last5Turns);
        func_8008D974_8E574((u32)num, 0);
    }
    if (D_80104B2C_2B10DC_Last5Turns == 2) {
        sprintf(num, "%d", D_80104B1C_2B10CC_Last5Turns);
        sprintf(name, "%c%c", 0x18, gPlayers[D_80104B20_2B10D0_Last5Turns].character);
        func_8008D974_8E574((u32)name, 0);
        func_8008D974_8E574((u32)num, 1);
        func_8008D974_8E574((u32)name, 2);
    }
    if (D_80104B2C_2B10DC_Last5Turns == 3) {
        player = func_80104404_2B09B4_Last5Turns(D_80104B40_2B10F0_Last5Turns);
        D_80104B30_2B10E0_Last5Turns = func_80059FD0_5ABD0(player) + 0x2A2;
        sprintf(num, "%c%c", 0x18, gPlayers[player].character);
        func_8008D974_8E574((u32)num, 0);
    }
    if (D_80104B2C_2B10DC_Last5Turns == 4) {
        func_8008D974_8E574(D_80104B44_2B10F4_Last5Turns + 0x2AC, 0);
    }
    if (D_80104B2C_2B10DC_Last5Turns == 5) {
        sprintf(num, "%c%c", 0x18, gPlayers[D_80104B20_2B10D0_Last5Turns].character);
        func_8008D974_8E574((u32)num, 0);
    }
    if (D_80104B2C_2B10DC_Last5Turns == 6) {
        sprintf(num, "%c%c", 0x18, gPlayers[D_80104B20_2B10D0_Last5Turns].character);
        func_8008D974_8E574((u32)num, 0);
        func_8008D974_8E574(D_80104B44_2B10F4_Last5Turns + 0x2AC, 1);
    }
    func_8008DACC_8E6CC(1, size, D_80104B30_2B10E0_Last5Turns);
    window = func_801041B4_2B0764_Last5Turns(D_80104B24_2B10D4_Last5Turns, D_80104B28_2B10D8_Last5Turns, size[0], size[1], 0, 0, 200);
    if (D_80104B34_2B10E4_Last5Turns & 1) {
        func_80057534_58134(window);
    }
    if (D_80104B2C_2B10DC_Last5Turns == 1 || D_80104B2C_2B10DC_Last5Turns == 3 || D_80104B2C_2B10DC_Last5Turns == 4 || D_80104B2C_2B10DC_Last5Turns == 5) {
        func_80089308_89F08(window, (u32)num, 0);
    }
    if (D_80104B2C_2B10DC_Last5Turns == 2) {
        func_80089308_89F08(window, (u32)name, 0);
        func_80089308_89F08(window, (u32)num, 1);
        func_80089308_89F08(window, (u32)name, 2);
    }
    if (D_80104B2C_2B10DC_Last5Turns == 4) {
        func_80089308_89F08(window, D_80104B44_2B10F4_Last5Turns + 0x2AC, 0);
    }
    if (D_80104B2C_2B10DC_Last5Turns == 6) {
        func_80089308_89F08(window, (u32)num, 0);
        func_80089308_89F08(window, D_80104B44_2B10F4_Last5Turns + 0x2AC, 1);
    }
    func_8008AD44_8B944(window);
    func_800890CC_89CCC(window, D_80104B30_2B10E0_Last5Turns, -1, -1);
    func_80057DA4_589A4(window);
    while (TRUE) {
        if (D_80104B34_2B10E4_Last5Turns & 1) {
            func_8005762C_5822C(window);
        } else {
            func_8008CCA8_8D8A8(window);
        }
        D_80104B18_2B10C8_Last5Turns = 1;
        omDelPrcObj(NULL);
        HuPrcVSleep();
    }
}

s16 func_801041B4_2B0764_Last5Turns(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s16 speed) {
    s16 window;

    window = func_800888A8_894A8(x, y, w, h, arg4, flags);
    func_80089284_89E84(window, 0x40, 0x40);
    func_80089A48_8A648(window, 0);
    func_8008D88C_8E48C(window);
    func_80089B2C_8A72C(window, speed);
    if (D_80104B3C_2B10EC_Last5Turns != -1) {
        func_8008D59C_8E19C(window, (1 << gPlayers[D_80104B38_2B10E8_Last5Turns].port) | (1 << gPlayers[D_80104B3C_2B10EC_Last5Turns].port));
    } else {
        func_8008D59C_8E19C(window, 1 << gPlayers[D_80104B38_2B10E8_Last5Turns].port);
    }
    return window;
}

void func_8010431C_2B08CC_Last5Turns(void) {
    s32 score[4];
    s32 i;
    s32 j;
    s32 temp;

    for (i = 0; i < 4; i++) {
        score[i] = func_80059FD0_5ABD0(i) * 4 + i;
        D_80104B60_2B1110_Last5Turns[i] = i;
    }
    for (i = 0; i < 3; i++) {
        for (j = i; j < 4; j++) {
            if (score[i] > score[j]) {
                temp = score[j];
                score[j] = score[i];
                score[i] = temp;
                temp = D_80104B60_2B1110_Last5Turns[j];
                D_80104B60_2B1110_Last5Turns[j] = D_80104B60_2B1110_Last5Turns[i];
                D_80104B60_2B1110_Last5Turns[i] = temp;
            }
        }
    }
}

s32 func_80104404_2B09B4_Last5Turns(s32 index) {
    return D_80104B60_2B1110_Last5Turns[index];
}

void func_80104418_2B09C8_Last5Turns(s32 no) {
    BoardStatus *status;
    omObjData *obj;
    s32 *work;
    s32 count;
    s32 slot;
    s32 i;

    D_80104B18_2B10C8_Last5Turns = 0;
    obj = omAddObj(18, 0, 0, -1, func_80104750_2B0D00_Last5Turns);
    work = obj->data = func_80027154_27D54(8, 0x7918);
    work[0] = no;
    count = 0;
    for (i = 0; i < 4; i++) {
        if (D_80104B48_2B10F8_Last5Turns[i] != 0) {
            status = &D_80101510_102110[i];
            if (i == D_80104B38_2B10E8_Last5Turns) {
                slot = 3;
            } else if (i == D_80104B3C_2B10EC_Last5Turns) {
                slot = 2;
            } else {
                slot = count;
                D_80104B70_2B1120_Last5Turns[slot] = i;
                count = slot + 1;
            }
            if (D_80104958_2B0F08_Last5Turns[no].pos[slot][0] != -1) {
                status->xPos = D_80104958_2B0F08_Last5Turns[no].pos[slot][0];
            }
            if (D_80104958_2B0F08_Last5Turns[no].pos[slot][1] != -1) {
                status->yPos = D_80104958_2B0F08_Last5Turns[no].pos[slot][1];
            }
            func_800600F8_60CF8(i, status->xPos, status->yPos);
            status->unk_0C = D_80104958_2B0F08_Last5Turns[no].time - 1;
            if (D_80104958_2B0F08_Last5Turns[no].pos[slot][2] != -1) {
                status->unk_18 = D_80104958_2B0F08_Last5Turns[no].pos[slot][2];
            }
            if (D_80104958_2B0F08_Last5Turns[no].pos[slot][3] != -1) {
                status->unk_1C = D_80104958_2B0F08_Last5Turns[no].pos[slot][3];
            }
            status->unk_20 = status->unk_28 = 2.0f * (status->unk_18 - status->xPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
            status->unk_24 = status->unk_2C = 2.0f * (status->unk_1C - status->yPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
        }
    }
    if (D_801049A4_2B0F54_Last5Turns == 1) {
        status = &D_80101510_102110[D_80104B38_2B10E8_Last5Turns];
        D_800FD854_FE454.x = D_800FC990_FD590.x = status->unk_28;
        D_800FD854_FE454.y = D_800FC990_FD590.y = status->unk_2C;
        D_800FA604_FB204 = D_80104958_2B0F08_Last5Turns[no].time - 1;
    }
}

void func_80104750_2B0D00_Last5Turns(omObjData *obj) {
    s32 done = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_80104B48_2B10F8_Last5Turns[i] != 0) {
            BoardStatus *status = &D_80101510_102110[i];

            if (status->unk_0C == 0) {
                status->xPos = status->unk_18;
                status->yPos = status->unk_1C;
                done++;
            }
        }
    }
    if (done == D_80104B58_2B1108_Last5Turns) {
        D_80104B18_2B10C8_Last5Turns = 1;
        omDelObj(obj);
    }
}

void func_801047E8_2B0D98_Last5Turns(void) {
    omAddObj(16, 0, 0, -1, func_8010481C_2B0DCC_Last5Turns);
}

void func_8010481C_2B0DCC_Last5Turns(omObjData *obj) {
    if (func_800696E4_6A2E4() == 0) {
        InitFadeOut(0, 20);
        func_800794A8_7A0A8(45);
        obj->func = func_80104864_2B0E14_Last5Turns;
    }
}

void func_80104864_2B0E14_Last5Turns(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_801048B8_2B0E68_Last5Turns(void) {
    Vec pos;

    while (D_80104B18_2B10C8_Last5Turns != 2) {
        func_800B3160_B3D60(&pos, D_80104B14_2B10C4_Last5Turns->coords.x, 0.0f, D_80104B14_2B10C4_Last5Turns->coords.z);
        func_800446B4_452B4(D_80104B10_2B10C0_Last5Turns, &pos, 10);
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}
