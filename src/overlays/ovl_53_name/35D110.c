#include "common.h"
#include "types.h"
#include "game/board.h"

#define WINDOW_SIZE D_80105DCC_3606DC_name_53

#define MESSAGE_WINDOW(mes, y)                                                                      \
    func_8008DACC_8E6CC(1, WINDOW_SIZE, mes);                                                             \
    window = func_8005AAC0_5B6C0((320 - WINDOW_SIZE[0]) / 2, y, WINDOW_SIZE[0], WINDOW_SIZE[1])

#define MESSAGE_OPEN(mes, y)                                                                        \
    MESSAGE_WINDOW(mes, y);                                                                         \
    func_800890CC_89CCC(window, mes, -1, -1)

#define ROULETTE_MODE work[0]

#define ROULETTE_CURSOR work[1]

#define ROULETTE_GOAL work[2]

#define ROULETTE_TIMER work[3]

typedef struct IconFrame {
    /* 0x00 */ s8 time;
    /* 0x01 */ s8 x;
} IconFrame;

typedef struct WindowRect {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
} WindowRect;

void func_800615F0_621F0(s32 arg0);
s32 func_80060210_60E10(s32 arg0);

extern s32 D_80105DC4_3606D4_name_53;
extern s32 D_80105DC8_3606D8_name_53;
extern s16 D_80105DBA_3606CA_name_53;
extern s16 D_80105DBC_3606CC_name_53;
extern u32 D_800FDC6C_FE86C;
extern u32 D_80105C70_360580_name_53;
extern s16 D_80105DD2_3606E2_name_53;
extern s16 D_80105D70_360680_name_53[5][5];
extern omObjData *D_80105DA8_3606B8_name_53;
extern s16 D_80105DAC_3606BC_name_53[2];
extern s16 D_80105DB0_3606C0_name_53;
extern s16 D_80105DB4_3606C4_name_53;
extern s16 D_80105DB2_3606C2_name_53;
extern s16 D_80105DB8_3606C8_name_53;
extern s16 D_80105DB6_3606C6_name_53;
extern s16 D_80105D6A_36067A_name_53;
extern u8 D_80105B88_360498_name_53;

extern u8 D_01164160[];
extern WindowRect D_80105B60_360470_name_53[];
extern IconFrame D_80105B8C_36049C_name_53[];
extern s32 D_80105B94_3604A4_name_53[];
extern s32 D_80105BAC_3604BC_name_53[];
extern s32 D_80105BC4_3604D4_name_53[][4];
extern s32 D_80105C24_360534_name_53[];
extern void (*D_80105C2C_36053C_name_53[])(void);
extern s32 D_80105C58_360568_name_53[];
extern s32 D_80105C74_360584_name_53[];
extern u16 D_80105C9C_3605AC_name_53[][3][4];
extern s32 D_80105CCC_3605DC_name_53[][2];
extern char D_80105D60_360670_name_53[];
extern u8 D_80105DA2_3606B2_name_53[];
extern s32 D_80105DC0_3606D0_name_53;
extern s16 D_80105DCC_3606DC_name_53[];
extern s16 D_80105DD0_3606E0_name_53;
extern Object *D_80105DD4_3606E4_name_53;
extern s32 D_800CC5F8[];
extern s16 D_800F8D16_F9916;
extern u16 D_8010163C_10223C[];
void func_80026D50_27950(s16 light, u8 arg1, u8 arg2);
void func_8005321C_53E1C(f32 near, f32 far);
void func_8005FE10_60A10(void);
void func_800601A0_60DA0(s32 playerNo, s32 arg1);
void func_80060034_60C34(u32 playerNo, s32 color);
void func_8005AB50_5B750(Object *obj, s16 arg1, s16 arg2, s32 file);
s32 func_8005AAC0_5B6C0(s32 x, s32 y, s32 w, s32 h);
u32 func_80059520_5A120(Object *obj, s16 arg1, s16 arg2);
void func_8005A4EC_5B0EC(s32 playerNo, s32 strength);
void func_8006135C_61F5C(s32 playerNo, s32 coins, s32 playSe);
void func_80060F90_61B90(s32 playerNo);
void func_80061078_61C78(s32 playerNo);
void func_80057448_58048(void);
s32 func_8004E94C_4F54C(void);
s32 func_80059FD0_5ABD0(s32 playerNo);
s32 func_80104A40_35F350_name_53(s32 type, s32 playerNo);
void func_80102A08_35D318_name_53(void);
void func_80102D28_35D638_name_53(omObjData *obj);

void func_80102800_35D110_name_53(void) {
    omInitObjMan(30, 20);
    func_80079128_79D28();
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_80026E00_27A00(1, 16.0f, 71.0f, -94.0f);
    func_80026E00_27A00(2, 9.0f, 109.0f, 48.0f);
    func_80026DAC_279AC(2, 226, 251, 35);
    func_80026D50_27950(1, 1, 1);
    func_80026D50_27950(2, 1, 1);
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
    func_800581A0_58DA0();
    func_8005965C_5A25C();
    func_8005FE10_60A10();
    func_80060034_60C34(0, gPlayers[0].player_space_color);
    func_80060034_60C34(1, gPlayers[1].player_space_color);
    func_80060034_60C34(2, gPlayers[2].player_space_color);
    func_80060034_60C34(3, gPlayers[3].player_space_color);
    func_800601A0_60DA0(0, 1);
    func_800601A0_60DA0(1, 1);
    func_800601A0_60DA0(2, 1);
    func_800601A0_60DA0(3, 1);
    func_80088640_89240();
    omAddPrcObj(func_80102A08_35D318_name_53, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, func_80102D28_35D638_name_53);
    D_80105DD0_3606E0_name_53 = GwSystem.current_board_index;
    D_80105DD2_3606E2_name_53 = GwSystem.current_player_index;
}

void func_80102A08_35D318_name_53(void) {
    s32 window;

    func_80050E00_51A00(D_80105B94_3604A4_name_53[D_80105DD0_3606E0_name_53]);
    func_8005321C_53E1C(80.0f, 8000.0f);
    D_80105DD4_3606E4_name_53 = MBModelFileCreate(D_80105BAC_3604BC_name_53[D_80105DD0_3606E0_name_53], 13, 1.0f, 3.0f, D_80105BC4_3604D4_name_53[D_80105DD0_3606E0_name_53]);
    func_8005AB50_5B750(D_80105DD4_3606E4_name_53, 2, 9, D_80105C24_360534_name_53[0]);
    func_80043DAC_449AC(D_80105DD4_3606E4_name_53);
    D_80105DD4_3606E4_name_53->coords.x = 0.0f;
    D_80105DD4_3606E4_name_53->coords.y = 0.0f;
    D_80105DD4_3606E4_name_53->coords.z = 0.0f;
    D_80105DD4_3606E4_name_53->scale.x = D_80105DD4_3606E4_name_53->scale.y = D_80105DD4_3606E4_name_53->scale.z = 2.0f;
    func_80044494_45094(D_80105DD4_3606E4_name_53, 0, 2);
    func_80103F00_35E810_name_53();
    func_80104570_35EE80_name_53(D_80105DD2_3606E2_name_53);
    PlayMusic(0x12);
    InitFadeIn(3, 16);
    HuPrcSleep(16);
    if (D_800CD414_CE014 == 1) {
        D_80105DC4_3606D4_name_53 = 10;
    } else {
        func_8007959C_7A19C(0x333);
        func_8008D974_8E574(D_800CC5F8[gPlayers[D_80105DD2_3606E2_name_53].character], 0);
        MESSAGE_WINDOW(0x262, 45);
        func_80089308_89F08(window, D_800CC5F8[gPlayers[D_80105DD2_3606E2_name_53].character], 0);
        func_800890CC_89CCC(window, 0x262, -1, -1);
        func_80057534_58134(window);
        func_80057730_58330(window, D_80105DD2_3606E2_name_53);
        func_8005762C_5822C(window);
        func_8007959C_7A19C(0x123);
        func_80044530_45130(D_80105DD4_3606E4_name_53, 1, 0, 8, 0);
        func_80059520_5A120(D_80105DD4_3606E4_name_53, 0, 2);
        HuPrcSleep(20);
        func_80104A30_35F340_name_53();
        while (D_80105DA8_3606B8_name_53 != NULL) {
            HuPrcVSleep();
        }
    }
    D_80105C2C_36053C_name_53[D_80105DC4_3606D4_name_53]();
    InitFadeOut(3, 20);
    func_800794A8_7A0A8(60);
    HuPrcSleep(20);
    func_80102D54_35D664_name_53();
    omOvlKill();
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_80102D28_35D638_name_53(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80102D54_35D664_name_53();
    }
}

void func_80102D54_35D664_name_53(void) {
    s32 i;

    func_80050E1C_51A1C();
    func_80050AE0_516E0();
    for (i = 0; i < 4; i++) {
        func_8005E260_5EE60(i);
    }
    func_80059400_5A000();
    func_8008CE5C_8DA5C();
    if (D_80105DC4_3606D4_name_53 == 2) {
        _SetFlag(0x45);
        omOvlGotoEx(0x34, 0, 0x92);
        for (i = 0; i < 4; i++) {
            gPlayers[i].group = 1;
        }
        gPlayers[D_80105DD2_3606E2_name_53].group = 0;
    } else if (D_80105DC4_3606D4_name_53 == 5) {
        omOvlCallEx(D_80105C58_360568_name_53[D_80105DD0_3606E0_name_53], 4, 0x192);
        omOvlHisChg(1, 0x53, 1, 0x192);
    } else {
        omOvlReturnEx(1);
    }
}

void func_80102E84_35D794_name_53(void) {
    if (D_800FDC6C_FE86C >= (D_80105C70_360580_name_53 + 4)) {
        func_8007959C_7A19C(0x324);
        D_80105C70_360580_name_53 = D_800FDC6C_FE86C;
    }
}

void func_80102ED0_35D7E0_name_53(omObjData *obj) {
    s16 *panel;
    s32 i;
    s32 value;
    s32 goal;
    s32 lucky;

    switch (obj->ROULETTE_MODE) {
        case 0:
            obj->trans.y += 16.0f;
            for (i = 0; i < 5; i++) {
                panel = D_80105D70_360680_name_53[i];
                func_800896DC_8A2DC(panel[0], panel[1] + panel[3] / 2, panel[2] + panel[4] / 2 + (s16)obj->trans.y);
            }
            if (D_80105DB6_3606C6_name_53 != -1) {
                SprPosSet(D_80105DB6_3606C6_name_53, 0, D_80105D70_360680_name_53[0][1] + 100, (s32)obj->trans.y + D_80105D70_360680_name_53[0][2] + 50);
            }
            if (D_80105DB2_3606C2_name_53 != -1) {
                SprPosSet(D_80105DB2_3606C2_name_53, 0, D_80105D70_360680_name_53[0][1] + 100, (s32)obj->trans.y + D_80105D70_360680_name_53[0][2] - 30);
            }
            for (i = 0; i < 2; i++) {
                if (D_80105DAC_3606BC_name_53[i] != -1) {
                    SprPosSet(D_80105DAC_3606BC_name_53[i], 0, D_80105D70_360680_name_53[0][1] + i * 200, (s32)obj->trans.y + D_80105D70_360680_name_53[0][2] - 40);
                }
            }
            if (obj->trans.y >= 288.0f) {
                func_80102E84_35D794_name_53();
                func_8008D6F0_8E2F0(D_80105D6A_36067A_name_53);
                obj->ROULETTE_MODE = 1;
                obj->scale.x = 1.0f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->ROULETTE_CURSOR = 0;
                obj->ROULETTE_TIMER = 0;
                obj->trans.z = 0.0f;
                for (i = 0; i < 5; i++) {
                    /* empty in the original as well */
                }
                lucky = (u8)(rand8() % 50);
                i = rand8();
                if (i < 76.8) {
                    obj->rot.y = 0.0f;
                } else if (i < 115.2) {
                    obj->rot.y = 1.0f;
                } else if (i < 161.28) {
                    obj->rot.y = 2.0f;
                } else if (i < 186.88) {
                    obj->rot.y = 3.0f;
                } else if (i < 199.68) {
                    obj->rot.y = 4.0f;
                } else if (i < 225.28) {
                    obj->rot.y = -1.0f;
                } else if (i < 243.20000000000002) {
                    obj->rot.y = -2.0f;
                } else {
                    obj->rot.y = -3.0f;
                }
                if (lucky == 25) {
                    for (i = 0; i < 5; i++) {
                        if (D_80105DA2_3606B2_name_53[i] >= 6) {
                            goal = i - (s32)obj->rot.y;
                            break;
                        }
                    }
                    if (goal < 0) {
                        goal += 5;
                    } else {
                        goal %= 5;
                    }
                } else {
                    do {
                        goal = (u8)(rand8() % 5) - (s32)obj->rot.y;
                        if (goal < 0) {
                            goal += 5;
                        } else {
                            goal %= 5;
                        }
                    } while (D_80105DA2_3606B2_name_53[goal] >= 6);
                }
                obj->ROULETTE_GOAL = goal;
                i = rand8();
                if (i < 153.6) {
                    obj->mdlcnt = 20;
                } else if (i < 230.4) {
                    obj->mdlcnt = 14;
                } else {
                    obj->mdlcnt = 8;
                }
                obj->mtncnt = 0;
                func_801044A8_35EDB8_name_53();
            }
            break;
        case 1:
            if (gPlayers[D_80105DC0_3606D0_name_53].flags & 1) {
                obj->trans.z = 1.0f;
            } else if (D_8010163C_10223C[gPlayers[D_80105DC0_3606D0_name_53].port] & 0x8000) {
                obj->trans.z = 1.0f;
            }
            if (obj->mtncnt != 0) {
                obj->scale.x = obj->mdlcnt / 100.0f;
            }
            obj->scale.z += obj->scale.x;
            if (obj->scale.z >= 1.0f) {
                if (obj->ROULETTE_TIMER != 0 && obj->scale.x <= 0.08f) {
                    obj->ROULETTE_TIMER--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->ROULETTE_CURSOR++;
                    obj->ROULETTE_CURSOR %= 5;
                } else {
                    obj->ROULETTE_CURSOR--;
                    if (obj->ROULETTE_CURSOR >= 0x80) {
                        obj->ROULETTE_CURSOR = 4;
                    }
                }
                func_80102E84_35D794_name_53();
            }
            for (i = 0; i < 5; i++) {
                panel = D_80105D70_360680_name_53[i];
                if (i == obj->ROULETTE_CURSOR) {
                    func_8008D530_8E130(panel[0], 0, 200, 0);
                    func_80089B2C_8A72C(panel[0], 0x100);
                    func_80089A7C_8A67C(panel[0], 9000);
                } else {
                    func_8008D530_8E130(panel[0], 64, 64, 128);
                    func_80089B2C_8A72C(panel[0], 0);
                    func_80089A7C_8A67C(panel[0], 10000);
                }
            }
            if (obj->ROULETTE_CURSOR == obj->ROULETTE_GOAL || obj->scale.x < 1.0f) {
                if (obj->trans.z != 0.0f && obj->mtncnt == 0) {
                    obj->scale.x -= 0.02;
                }
            }
            if (obj->scale.x <= 0.08f || obj->mtncnt != 0) {
                if (obj->mtncnt == 0) {
                    obj->scale.x = 0.08f;
                }
                if (obj->ROULETTE_CURSOR == obj->ROULETTE_GOAL && obj->ROULETTE_TIMER == 0 && obj->scale.z + obj->scale.x >= 1.0f) {
                    if ((obj->rot.y > 0.0f) ? (obj->rot.y <= 0.5f) : (0.0f - obj->rot.y <= 0.5f)) {
                        func_8007959C_7A19C(0x325);
                        obj->ROULETTE_MODE = 2;
                        obj->ROULETTE_TIMER = 60;
                        func_8008AD44_8B944(D_80105D70_360680_name_53[obj->ROULETTE_CURSOR][0]);
                        if (D_80105DA2_3606B2_name_53[obj->ROULETTE_CURSOR] == 0) {
                            func_80089308_89F08(D_80105D70_360680_name_53[obj->ROULETTE_CURSOR][0], (u32)D_80105D60_360670_name_53, 0);
                            func_8008D974_8E574((u32)D_80105D60_360670_name_53, 0);
                        }
                        func_800890CC_89CCC(D_80105D70_360680_name_53[obj->ROULETTE_CURSOR][0], D_80105DA2_3606B2_name_53[obj->ROULETTE_CURSOR] + 0x258, -2, 4);
                        func_80089C78_8A878(D_80105D70_360680_name_53[obj->ROULETTE_CURSOR][0], 1);
                        func_80089DA0_8A9A0(D_80105D70_360680_name_53[obj->ROULETTE_CURSOR][0], 160, 160, 160);
                        func_8008D530_8E130(D_80105D70_360680_name_53[obj->ROULETTE_CURSOR][0], 254, 255, 208);
                        func_80089A48_8A648(D_80105D70_360680_name_53[obj->ROULETTE_CURSOR][0], 0);
                        value = D_80105C74_360584_name_53[D_80105DA2_3606B2_name_53[obj->ROULETTE_GOAL]];
                        if (value != 0) {
                            if (value > 10) {
                                for (i = 0; i < 4; i++) {
                                    switch (value - 10) {
                                        case 3:
                                            func_8005A4EC_5B0EC(i, 3);
                                            break;
                                        case 4:
                                            func_8005A4EC_5B0EC(i, 4);
                                            break;
                                        case 5:
                                            func_8005A4EC_5B0EC(i, 5);
                                            break;
                                    }
                                }
                            } else {
                                switch (value) {
                                    case 3:
                                        func_8005A4EC_5B0EC(D_80105DD2_3606E2_name_53, 3);
                                        break;
                                    case 4:
                                        func_8005A4EC_5B0EC(D_80105DD2_3606E2_name_53, 4);
                                        break;
                                    case 5:
                                        func_8005A4EC_5B0EC(D_80105DD2_3606E2_name_53, 5);
                                        break;
                                }
                            }
                        }
                    } else {
                        obj->mtncnt = 1;
                        if (obj->rot.y >= 0.5f) {
                            obj->rot.y -= 1.0f;
                            obj->ROULETTE_GOAL++;
                            obj->ROULETTE_GOAL %= 5;
                        } else {
                            obj->rot.y += 1.0f;
                            obj->scale.y = 1.0f;
                            obj->ROULETTE_GOAL--;
                            if (obj->ROULETTE_GOAL >= 0x80) {
                                obj->ROULETTE_GOAL = 4;
                            }
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->ROULETTE_TIMER == 0) {
                obj->ROULETTE_MODE = 4;
                func_80103FB8_35E8C8_name_53();
            } else {
                obj->ROULETTE_TIMER--;
                obj->rot.z += 1.0f;
                if (obj->rot.z >= 13.0f) {
                    obj->rot.z -= 13.0f;
                }
            }
            break;
        case 3:
            break;
        case 4:
            obj->trans.y -= 32.0f;
            for (i = 0; i < 5; i++) {
                panel = D_80105D70_360680_name_53[i];
                func_800896DC_8A2DC(panel[0], panel[1] + panel[3] / 2, panel[2] + panel[4] / 2 + (s16)obj->trans.y);
            }
            if (D_80105DB6_3606C6_name_53 != -1) {
                SprPosSet(D_80105DB6_3606C6_name_53, 0, D_80105D70_360680_name_53[0][1] + 100, (s32)obj->trans.y + D_80105D70_360680_name_53[0][2] + 50);
            }
            if (D_80105DB2_3606C2_name_53 != -1) {
                SprPosSet(D_80105DB2_3606C2_name_53, 0, D_80105D70_360680_name_53[0][1] + 100, (s32)obj->trans.y + D_80105D70_360680_name_53[0][2] - 30);
            }
            for (i = 0; i < 2; i++) {
                if (D_80105DAC_3606BC_name_53[i] != -1) {
                    SprPosSet(D_80105DAC_3606BC_name_53[i], 0, D_80105D70_360680_name_53[0][1] + i * 200, (s32)obj->trans.y + D_80105D70_360680_name_53[0][2] - 40);
                }
            }
            if (obj->trans.y <= 0.0f) {
                D_80105DC4_3606D4_name_53 = D_80105DA2_3606B2_name_53[obj->ROULETTE_GOAL];
                func_8010401C_35E92C_name_53();
            }
            break;
    }
    if (D_80105DBA_3606CA_name_53 != -1) {
        for (i = 0; !(obj->rot.z < (&D_80105B8C_36049C_name_53[i])->time); i++) {
        }
        SprPosSet(D_80105DBA_3606CA_name_53, 0, D_80105B8C_36049C_name_53[i].x + 50, D_80105B88_360498_name_53 + obj->ROULETTE_CURSOR * 20);
    }
}

s32 func_80103ECC_35E7DC_name_53(void) {
    return D_80105DC4_3606D4_name_53;
}

s32 func_80103ED8_35E7E8_name_53(void) {
    return D_80105DC8_3606D8_name_53;
}

s32 func_80103EE4_35E7F4_name_53(void) {
    if (D_80105DA8_3606B8_name_53 == NULL) {
        return -1;
    }
    return D_80105DA8_3606B8_name_53->ROULETTE_MODE;
}

void func_80103F00_35E810_name_53(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80105D70_360680_name_53); i++) {
        D_80105D70_360680_name_53[i][0] = -1;
    }

    D_80105DA8_3606B8_name_53 = NULL;

    for (i = 0; i < ARRAY_COUNT(D_80105DAC_3606BC_name_53); i++) {
        D_80105DAC_3606BC_name_53[i] = -1;
    }

    D_80105DB0_3606C0_name_53 = -1;
    D_80105DB4_3606C4_name_53 = -1;
    D_80105DB2_3606C2_name_53 = -1;
    D_80105DB8_3606C8_name_53 = -1;
    D_80105DB6_3606C6_name_53 = -1;
    D_80105DBC_3606CC_name_53 = -1;
    D_80105DBA_3606CA_name_53 = -1;
    D_80105DC4_3606D4_name_53 = -1;
    D_80105D6A_36067A_name_53 = -1;
}

void func_80103FB8_35E8C8_name_53(void) {
    if (D_80105DBA_3606CA_name_53 != -1) {
        SprKill(D_80105DBA_3606CA_name_53);
        D_80105DBA_3606CA_name_53 = -1;
    }
    if (D_80105DBC_3606CC_name_53 != -1) {
        SprAnimKill(D_80105DBC_3606CC_name_53);
        D_80105DBC_3606CC_name_53 = -1;
    }
}

void func_8010401C_35E92C_name_53(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80105D70_360680_name_53); i++) {
        s16 *temp = D_80105D70_360680_name_53[i];
        if (temp[0] != -1) {
            func_8008CCA8_8D8A8(temp[0]);
            temp[0] = -1;
        }
    }

    if (D_80105D6A_36067A_name_53 != -1) {
        func_8008CCA8_8D8A8(D_80105D6A_36067A_name_53);
        D_80105D6A_36067A_name_53 = -1;
    }

    if (D_80105DA8_3606B8_name_53 != NULL) {
        omDelObj(D_80105DA8_3606B8_name_53);
        D_80105DA8_3606B8_name_53 = NULL;
    }

    if (D_80105DB6_3606C6_name_53 != -1) {
        SprKill(D_80105DB6_3606C6_name_53);
        D_80105DB6_3606C6_name_53 = -1;
    }

    if (D_80105DB8_3606C8_name_53 != -1) {
        SprAnimKill(D_80105DB8_3606C8_name_53);
        D_80105DB8_3606C8_name_53 = -1;
    }

    if (D_80105DB2_3606C2_name_53 != -1) {
        SprKill(D_80105DB2_3606C2_name_53);
        D_80105DB2_3606C2_name_53 = -1;
    }

    if (D_80105DB4_3606C4_name_53 != -1) {
        SprAnimKill(D_80105DB4_3606C4_name_53);
        D_80105DB4_3606C4_name_53 = -1;
    }

    for (i = 0; i < ARRAY_COUNT(D_80105DAC_3606BC_name_53); i++) {
        if (D_80105DAC_3606BC_name_53[i] != -1) {
            SprKill(D_80105DAC_3606BC_name_53[i]);
            D_80105DAC_3606BC_name_53[i] = -1;
        }
    }

    if (D_80105DB0_3606C0_name_53 != -1) {
        SprAnimKill(D_80105DB0_3606C0_name_53);
        D_80105DB0_3606C0_name_53 = -1;
    }

    func_80103FB8_35E8C8_name_53();
}

void func_801041E4_35EAF4_name_53(void) {
    void *data;
    s32 i;

    if (D_80105DB6_3606C6_name_53 == -1) {
        D_80105DB6_3606C6_name_53 = SprCreate(1, 5);
        data = DataRead(0xA0019);
        D_80105DB8_3606C8_name_53 = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(D_80105DB6_3606C6_name_53, 0, D_80105DB8_3606C8_name_53, 0);
        SprPrioSet(D_80105DB6_3606C6_name_53, 0, 0x4770);
        SprAttrSet(D_80105DB6_3606C6_name_53, 0, 0x1000);
        SprPosSet(D_80105DB6_3606C6_name_53, 0, D_80105D70_360680_name_53[0][1] + 100, D_80105D70_360680_name_53[0][2] + 50);
        func_80082450_83050(D_80105DB6_3606C6_name_53, 0, 0, 0, 0);
        D_80105DB2_3606C2_name_53 = SprCreate(1, 5);
        data = DataRead(0xA001C);
        D_80105DB4_3606C4_name_53 = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(D_80105DB2_3606C2_name_53, 0, D_80105DB4_3606C4_name_53, 0);
        SprPrioSet(D_80105DB2_3606C2_name_53, 0, 0x4770);
        SprAttrSet(D_80105DB2_3606C2_name_53, 0, 0x1000);
        SprPosSet(D_80105DB2_3606C2_name_53, 0, D_80105D70_360680_name_53[0][1] + 100, D_80105D70_360680_name_53[0][2] - 30);
        data = DataRead(0xA010D);
        D_80105DB0_3606C0_name_53 = SprAnimRead(data);
        DataClose(data);
        for (i = 0; i < 2; i++) {
            D_80105DAC_3606BC_name_53[i] = SprCreate(1, 5);
            SprAnimSet(D_80105DAC_3606BC_name_53[i], 0, D_80105DB0_3606C0_name_53, 1);
            SprPrioSet(D_80105DAC_3606BC_name_53[i], 0, 0x4770);
            SprAttrSet(D_80105DAC_3606BC_name_53[i], 0, 0x1000);
            SprPosSet(D_80105DAC_3606BC_name_53[i], 0, D_80105D70_360680_name_53[0][1] + i * 200, D_80105D70_360680_name_53[0][2] - 40);
            func_80082450_83050(D_80105DAC_3606BC_name_53[i], 0, 0xFF, 0, 0);
        }
    }
}

void func_801044A8_35EDB8_name_53(void) {
    void *temp_v0;

    if (D_80105DBA_3606CA_name_53 == -1) {
        D_80105DBA_3606CA_name_53 = SprCreate(1, 5);
        temp_v0 = DataRead(0xA001D);
        D_80105DBC_3606CC_name_53 = SprAnimRead(temp_v0);
        DataClose(temp_v0);
        SprAnimSet(D_80105DBA_3606CA_name_53, 0, D_80105DBC_3606CC_name_53, 0);
        SprPrioSet(D_80105DBA_3606CA_name_53, 0, 0x100);
        SprAttrSet(D_80105DBA_3606CA_name_53, 0, 0x1000);
        SprPosSet(D_80105DBA_3606CA_name_53, 0, 0x32, D_80105B88_360498_name_53);
    }
}

void func_80104570_35EE80_name_53(s32 playerNo) {
    s16 *panel;
    WindowRect *rects;
    omObjData *obj;
    s32 i;
    s32 a;
    s32 b;
    u8 temp;

    rects = D_80105B60_360470_name_53;
    b = 0xFF;
    for (i = 0; i < 5; i++) {
        panel = D_80105D70_360680_name_53[i];
        panel[1] = rects[i].x;
        panel[2] = rects[i].y;
        panel[3] = rects[i].w;
        panel[4] = rects[i].h;
        panel[0] = func_800888A8_894A8(panel[1] + panel[3] / 2, panel[2] + panel[4] / 2, panel[3], panel[4], 0, 4);
        func_8008D88C_8E48C(panel[0]);
        func_800898F0_8A4F0(panel[0], panel[3] / 2, panel[4] / 2);
        func_80089B2C_8A72C(panel[0], 0);
        if (i < 2) {
            D_80105DA2_3606B2_name_53[i] = 0;
        } else if (i == 2) {
            D_80105DA2_3606B2_name_53[2] = (rand8() & 3) + 6;
        } else {
            do {
                a = (u8)(rand8() % 150);
                if (a < 50) {
                    D_80105DA2_3606B2_name_53[i] = 1;
                } else if (a < 90) {
                    D_80105DA2_3606B2_name_53[i] = 2;
                } else if (a < 120) {
                    D_80105DA2_3606B2_name_53[i] = 3;
                } else if (func_8004E94C_4F54C()) {
                    D_80105DA2_3606B2_name_53[i] = 5;
                } else if (a < 140) {
                    D_80105DA2_3606B2_name_53[i] = 5;
                } else {
                    D_80105DA2_3606B2_name_53[i] = 4;
                }
            } while (i == 4 && D_80105DA2_3606B2_name_53[4] == b);
            if (i == 3) {
                b = D_80105DA2_3606B2_name_53[3];
            }
        }
    }
    for (i = 0; i < 10; i++) {
        do {
            a = (u8)(rand8() % 5);
            b = (u8)(rand8() % 5);
        } while (a == b);
        temp = D_80105DA2_3606B2_name_53[a];
        D_80105DA2_3606B2_name_53[a] = D_80105DA2_3606B2_name_53[b];
        D_80105DA2_3606B2_name_53[b] = temp;
    }
    for (i = 0; i < 5; i++) {
        panel = D_80105D70_360680_name_53[i];
        if (D_80105DA2_3606B2_name_53[i] == 0) {
            sprintf(D_80105D60_360670_name_53, "%d", func_80104A40_35F350_name_53(0, D_80105DD2_3606E2_name_53));
            func_80089308_89F08(panel[0], (u32)D_80105D60_360670_name_53, 0);
            func_8008D974_8E574((u32)D_80105D60_360670_name_53, 0);
        }
        func_800890CC_89CCC(panel[0], D_80105DA2_3606B2_name_53[i] + 0x258, -2, 4);
        func_80089A48_8A648(panel[0], 0);
    }
    D_80105DA8_3606B8_name_53 = obj = omAddObj(-0x8000, 0, 0, -1, func_80102ED0_35D7E0_name_53);
    obj->ROULETTE_MODE = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    func_801041E4_35EAF4_name_53();
    D_80105DC0_3606D0_name_53 = playerNo;
    D_80105D6A_36067A_name_53 = func_800888A8_894A8(95, 200, 130, 20, 0, 0);
    func_80089B2C_8A72C(D_80105D6A_36067A_name_53, 0);
    func_800890CC_89CCC(D_80105D6A_36067A_name_53, 0x27C, -1, -1);
    func_80089A48_8A648(D_80105D6A_36067A_name_53, 0);
    func_80057730_58330(D_80105D6A_36067A_name_53, D_80105DD2_3606E2_name_53);
    func_8008D5D8_8E1D8(D_80105D6A_36067A_name_53);
}

void func_80104A30_35F340_name_53(void) {
    D_80105DA8_3606B8_name_53->ROULETTE_MODE = 0;
}

s32 func_80104A40_35F350_name_53(s32 type, s32 playerNo) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (GwSystem.current_turn <= D_80105CCC_3605DC_name_53[GwSystem.current_game_length][i]) {
            break;
        }
    }
    return D_80105C9C_3605AC_name_53[type][i][func_80059FD0_5ABD0(playerNo)];
}

void func_80104AEC_35F3FC_name_53(void) {
    s32 window;
    s32 coins;
    s32 mes;
    s32 mesAfter;

    coins = func_80104A40_35F350_name_53(0, D_80105DD2_3606E2_name_53);
    if (gPlayers[D_80105DD2_3606E2_name_53].coins >= coins) {
        mes = 0x263;
        mesAfter = 0x264;
    } else if (gPlayers[D_80105DD2_3606E2_name_53].coins > 0) {
        mes = 0x265;
        mesAfter = 0x266;
    } else {
        mes = 0x267;
        coins = -10;
        mesAfter = 0x268;
    }
    func_8008D974_8E574((u32)D_80105D60_360670_name_53, 0);
    MESSAGE_WINDOW(mes, 80);
    func_80089308_89F08(window, (u32)D_80105D60_360670_name_53, 0);
    func_800890CC_89CCC(window, mes, -1, -1);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8008CCA8_8D8A8(window);
    func_80105B24_360434_name_53();
    func_80044494_45094(D_80105DD4_3606E4_name_53, 1, 0);
    func_80059520_5A120(D_80105DD4_3606E4_name_53, 0, 2);
    HuPrcSleep(14);
    func_8005A4EC_5B0EC(D_80105DD2_3606E2_name_53, 4);
    func_800614B4_620B4(D_80105DD2_3606E2_name_53, -coins);
    HuPrcSleep(45);
    MESSAGE_OPEN(mesAfter, 80);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8005762C_5822C(window);
    func_8007959C_7A19C(0x332);
    func_80044530_45130(D_80105DD4_3606E4_name_53, 2, 0, 6, 2);
    HuPrcSleep(30);
}

void func_80104D6C_35F67C_name_53(void) {
    s32 best;
    s32 isBest;
    s32 i;
    s32 mes;
    s32 coins;
    s32 mesAfter;
    s32 window;
    s32 bestNo;

    best = 0;
    mes = 0x269;
    mesAfter = 0x26A;
    coins = func_80104A40_35F350_name_53(1, D_80105DD2_3606E2_name_53);
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].coins < coins) {
            mesAfter = 0x26C;
            mes = 0x26B;
        }
        best += (gPlayers[i].coins == 0);
    }
    if (best == 4) {
        coins = -10;
        mes = 0x26D;
        mesAfter = 0x26E;
    }
    sprintf(D_80105D60_360670_name_53, "%d", coins);
    func_8008D974_8E574((u32)D_80105D60_360670_name_53, 0);
    MESSAGE_WINDOW(mes, 80);
    func_80089308_89F08(window, (u32)D_80105D60_360670_name_53, 0);
    func_800890CC_89CCC(window, mes, -1, -1);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8008CCA8_8D8A8(window);
    func_80060210_60E10(0);
    HuPrcSleep(20);
    best = 0;
    bestNo = 0;
    for (i = 0; i < 4; i++) {
        s32 diff = gPlayers[i].coins - coins;

        if (best < diff) {
            best = diff;
            bestNo = i;
        }
    }
    func_80044494_45094(D_80105DD4_3606E4_name_53, 1, 0);
    func_80059520_5A120(D_80105DD4_3606E4_name_53, 0, 2);
    HuPrcSleep(14);
    for (i = 0; i < 4; i++) {
        isBest = (i == bestNo);
        func_8005A4EC_5B0EC(i, 4);
        func_8006135C_61F5C(i, -coins, isBest);
    }
    HuPrcSleep(45);
    MESSAGE_OPEN(mesAfter, 80);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8005762C_5822C(window);
    func_8007959C_7A19C(0x332);
    func_80044530_45130(D_80105DD4_3606E4_name_53, 2, 0, 6, 2);
    HuPrcSleep(30);
}

void func_80105088_35F998_name_53(void) {
    s32 window;

    MESSAGE_OPEN(0x26F, 80);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8005762C_5822C(window);
    func_80044494_45094(D_80105DD4_3606E4_name_53, 1, 0);
    func_80059520_5A120(D_80105DD4_3606E4_name_53, 0, 2);
    HuPrcSleep(20);
}

void func_80105150_35FA60_name_53(void) {
    s32 best;
    s32 isBest;
    s32 i;
    s32 coins;
    s32 bestNo;
    s32 mes;
    s32 window;

    coins = 0;
    for (i = 0; i < 4; i++) {
        coins += gPlayers[i].coins;
    }
    mes = -1;
    if (coins == 0) {
        MESSAGE_OPEN(0x274, 80);
        func_80057534_58134(window);
        func_80057730_58330(window, D_80105DD2_3606E2_name_53);
        mes = 0x275;
    } else {
        MESSAGE_OPEN(0x272, 80);
        func_80057534_58134(window);
        func_80057730_58330(window, D_80105DD2_3606E2_name_53);
        func_8005762C_5822C(window);
        func_80060210_60E10(0);
        HuPrcSleep(20);
        func_80044494_45094(D_80105DD4_3606E4_name_53, 1, 0);
        func_80059520_5A120(D_80105DD4_3606E4_name_53, 0, 2);
        HuPrcSleep(20);
        coins /= 4;
        best = 0;
        for (i = 0; i < 4; i++) {
            s32 diff;

            func_80060F90_61B90(i);
            diff = coins - gPlayers[i].coins;
            if (best < diff) {
                best = diff;
                bestNo = i;
            }
        }
        func_8007959C_7A19C(0x33B);
        for (i = 0; i < 60; i++) {
            func_80060034_60C34(0, i % 5);
            func_80060034_60C34(1, i % 5);
            func_80060034_60C34(2, i % 5);
            func_80060034_60C34(3, i % 5);
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            isBest = (i == bestNo);
            if (gPlayers[i].coins > coins) {
                func_8005A4EC_5B0EC(i, 4);
            }
            func_8006135C_61F5C(i, coins - gPlayers[i].coins, isBest);
        }
        for (i = 0; i < 30; i++) {
            func_80060034_60C34(0, i % 5);
            func_80060034_60C34(1, i % 5);
            func_80060034_60C34(2, i % 5);
            func_80060034_60C34(3, i % 5);
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            func_80060034_60C34(i, gPlayers[i].player_space_color);
            func_80061078_61C78(i);
        }
        HuPrcSleep(45);
        MESSAGE_OPEN(0x273, 80);
        func_80057534_58134(window);
        func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    }
    if (mes != -1) {
        func_8008CCA8_8D8A8(window);
        MESSAGE_OPEN(0x275, 80);
        func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    }
    func_8005762C_5822C(window);
    func_8007959C_7A19C(0x332);
    func_80044530_45130(D_80105DD4_3606E4_name_53, 2, 0, 6, 2);
    HuPrcSleep(30);
}

void func_8010565C_35FF6C_name_53(void) {
    s32 i;
    s32 window;

    MESSAGE_OPEN(0x276, 80);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8008CCA8_8D8A8(window);
    MESSAGE_OPEN(0x277, 80);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8005762C_5822C(window);
    func_8007959C_7A19C(0x350);
    func_80044530_45130(D_80105DD4_3606E4_name_53, 1, 0, 2, 0);
    HuPrcSleep(18);
    for (i = 0; i < 20; i++) {
        D_80105DD4_3606E4_name_53->velocity.x += 120.0f;
        HuPrcVSleep();
    }
    func_800442DC_44EDC(D_80105DD4_3606E4_name_53);
    MESSAGE_OPEN(0x278, 80);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8005762C_5822C(window);
    D_800F8D16_F9916 = 1;
}

void func_80105870_360180_name_53(void) {
    s32 window;

    MESSAGE_OPEN(0x279, 80);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8005762C_5822C(window);
    func_8007959C_7A19C(0x122);
    func_80044494_45094(D_80105DD4_3606E4_name_53, 1, 0);
    func_80059520_5A120(D_80105DD4_3606E4_name_53, 0, 2);
    HuPrcSleep(20);
    func_80057448_58048();
}

void func_80105948_360258_name_53(void) {
    s32 window;

    MESSAGE_OPEN(0x27A, 80);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8005762C_5822C(window);
    func_8007959C_7A19C(0x332);
    func_80044530_45130(D_80105DD4_3606E4_name_53, 2, 0, 6, 2);
    HuPrcSleep(30);
}

void func_80105A10_360320_name_53(void) {
    s32 i;
    s32 window;

    HuPrcSleep(60);
    func_8007959C_7A19C(0x350);
    func_80044530_45130(D_80105DD4_3606E4_name_53, 1, 0, 2, 0);
    HuPrcSleep(18);
    for (i = 0; i < 20; i++) {
        D_80105DD4_3606E4_name_53->velocity.x += 120.0f;
        HuPrcVSleep();
    }
    func_800442DC_44EDC(D_80105DD4_3606E4_name_53);
    MESSAGE_OPEN(0x27B, 80);
    func_80057534_58134(window);
    func_80057730_58330(window, D_80105DD2_3606E2_name_53);
    func_8005762C_5822C(window);
}

void func_80105B24_360434_name_53(void) {
    func_800615F0_621F0(D_80105DD2_3606E2_name_53);
    func_80060210_60E10(0x18);
    func_800615F0_621F0(-1);
    HuPrcSleep(20);
}
