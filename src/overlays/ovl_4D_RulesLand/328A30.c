#include "common.h"
#include "game/board.h"

void func_80102880_328AB0_RulesLand(s32 arg0, s32 arg1);
void func_80103590_3297C0_RulesLand(void);
void func_80103438_329668_RulesLand(void);
void func_80103294_3294C4_RulesLand(void);
void func_801033E4_329614_RulesLand(omObjData *);
void func_80103330_329560_RulesLand(omObjData *obj);
void func_8005321C_53E1C(f32, f32);
u16 func_800445B8_451B8(Object *);

extern s16 D_80104006_32A236_RulesLand;
extern s8 D_80104004_32A234_RulesLand;
extern u8 D_01164160[];

extern Vec D_80103DD4_32A004_RulesLand;
extern Vec D_80103DE0_32A010_RulesLand;
extern Vec D_80103DEC_32A01C_RulesLand[];
extern Vec D_80103F1C_32A14C_RulesLand;
extern Vec D_80103F28_32A158_RulesLand[];
extern s32 *D_80103EF4_32A124_RulesLand[];
extern s32 D_80103F0C_32A13C_RulesLand[];
extern omObjData *D_80103D50_329F80_RulesLand[];
extern s32 D_80103D90_329FC0_RulesLand[];
extern Object *D_80103DA0_329FD0_RulesLand[];
extern omObjData *D_80103DB0_329FE0_RulesLand[];
extern s32 D_80103DC0_329FF0_RulesLand;
extern s32 D_80103DC4_329FF4_RulesLand;
extern s32 D_80103DC8_329FF8_RulesLand;
extern Process *D_80103DCC_329FFC_RulesLand;
extern s32 D_80103DD0_32A000_RulesLand;
extern GAMEMES D_80103F90_32A1C0_RulesLand;
extern u16 D_8010163C_10223C[];
s16 func_8008DFC4_8EBC4(s32 x, s32 y, s32 arg2);
void func_80046238_46E38(void);
void func_800461C8_46DC8(void);
s16 func_80046F98_47B98(s32 playerNo);
void func_80046308_46F08(s32 playerNo);
void func_80047D2C_4892C(void);
void func_8005E130_5ED30(s16 playerNo, s32 *motions);
void func_8005FF9C_60B9C(void);
void func_80047B78_48778(void);
void func_8005812C_58D2C(s32 window);
void func_80047DB0_489B0(s32 playerNo, s32 value);
u32 func_80059520_5A120(Object *obj, s16 arg1, s16 arg2);
void func_80047BB8_487B8(s32 playerNo);
s32 func_80047DE8_489E8(s32 playerNo);
void func_80046CD8_478D8(s32 playerNo);
void func_8005FE10_60A10(void);
void func_800601A0_60DA0(s32 playerNo, s32 arg1);
void func_800595E8_5A1E8(Object *obj, s16 arg1, s32 arg2);
s32 func_80060210_60E10(s32 arg0);
s32 func_800609D8_615D8(void);
s32 func_80046D2C_4792C(s32 playerNo);

void func_80102800_328A30_RulesLand(void) {
    D_80104004_32A234_RulesLand = GwSystem.current_board_index;
    omInitObjMan(0x32, 0xA);
    func_80103590_3297C0_RulesLand();
    func_80103438_329668_RulesLand();
    func_80088640_89240();
    omAddPrcObj(func_80103294_3294C4_RulesLand, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, func_801033E4_329614_RulesLand);
}

void func_80102880_328AB0_RulesLand(s32 arg0, s32 arg1) {
    GW_PLAYER *a;
    GW_PLAYER *b;
    void *temp;

    a = BoardPlayerGet(arg0);
    b = BoardPlayerGet(arg1);
    temp = HuMemMemoryAllocPerm(sizeof(GW_PLAYER));
    bcopy(a, temp, sizeof(GW_PLAYER));
    bcopy(b, a, sizeof(GW_PLAYER));
    bcopy(temp, b, sizeof(GW_PLAYER));
    HuMemMemoryFreePerm(temp);
}

void func_80102908_328B38_RulesLand(void) {
    s32 i;
    s32 j;

    for (i = 3; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (gPlayers[j].turn > gPlayers[j + 1].turn) {
                func_80102880_328AB0_RulesLand(j, j + 1);
            }
        }
    }
}

void func_801029AC_328BDC_RulesLand(Object *obj) {
    HuPrcSleep(5);
    obj->velocity.y = 20.0f;
    obj->velocity.z = -2.5f;
    func_80044494_45094(obj, 2, 0);
    HuPrcSleep(10);
    obj->velocity.y = 0.0f;
    obj->velocity.z = 0.0f;
    while (!func_800445B8_451B8(obj)) {
        HuPrcVSleep();
    }
    func_80044494_45094(obj, 0, 2);
    D_80103DD0_32A000_RulesLand = 1;
}

void func_80102A50_328C80_RulesLand(Object *obj) {
    obj->velocity.y = 20.0f;
    obj->velocity.z = -3.0f;
    func_80044494_45094(obj, 0, 0);
    HuPrcSleep(3);
    while (!func_800445B8_451B8(obj)) {
        HuPrcVSleep();
    }
    func_80044494_45094(obj, -1, 2);
}

void func_80102AD4_328D04_RulesLand(void) {
    Vec dir;
    f32 speed[4];
    f32 step;
    Object *pipe;
    s32 i;
    s32 j;
    s32 stopped;

    pipe = func_80043510_44110(14, NULL);
    func_800B3170_B3D70(&pipe->coords, &D_80103DD4_32A004_RulesLand);
    func_800B3160_B3D60(&pipe->scale, 0.0f, 0.0f, 0.0f);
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

    D_80103DA0_329FD0_RulesLand[0] = func_80043510_44110(168, D_80103F0C_32A13C_RulesLand);
    D_80103DA0_329FD0_RulesLand[0]->flags |= 1;
    func_800B3170_B3D70(&D_80103DA0_329FD0_RulesLand[0]->coords, &D_80103DD4_32A004_RulesLand);
    func_800B3160_B3D60(&D_80103DA0_329FD0_RulesLand[0]->scale, 0.65f, 0.65f, 0.65f);
    D_80103DA0_329FD0_RulesLand[0]->omObj1->rot.x = -10.0f;
    func_80056658_57258(&D_80103DA0_329FD0_RulesLand[0]->coords, &D_800FD2A8_FDEA8->pos, &D_80103DA0_329FD0_RulesLand[0]->rot);
    for (i = 0; i < 4; i++) {
        func_8005E130_5ED30(i, D_80103EF4_32A124_RulesLand[gPlayers[i].character]);
        func_800B3170_B3D70(&gPlayers[i].player_obj->coords, &D_80103DD4_32A004_RulesLand);
        gPlayers[i].flags |= 2;
        func_80056658_57258(&gPlayers[i].player_obj->coords, &D_800FD2A8_FDEA8->pos, &gPlayers[i].player_obj->rot);
        func_80044494_45094(gPlayers[i].player_obj, 0, 0);
        func_800442DC_44EDC(gPlayers[i].player_obj);
        func_80029E80_2AA80(gPlayers[i].player_obj->omObj1->model[0], 2, 1);
    }

    func_8007959C_7A19C(0x328);
    func_80044258_44E58(D_80103DA0_329FD0_RulesLand[0]);
    step = func_800B34B0_B40B0(&D_80103DA0_329FD0_RulesLand[0]->coords, &D_80103F1C_32A14C_RulesLand) / 6.0f;
    func_80056658_57258(&D_80103DA0_329FD0_RulesLand[0]->coords, &D_80103F1C_32A14C_RulesLand, &dir);
    for (i = 0; i < 6; i++) {
        D_80103DA0_329FD0_RulesLand[0]->coords.x += step * dir.x;
        D_80103DA0_329FD0_RulesLand[0]->velocity.x += step * dir.y;
        D_80103DA0_329FD0_RulesLand[0]->coords.z += step * dir.z;
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        func_8007959C_7A19C(0x328);
        func_80044494_45094(gPlayers[i].player_obj, 0, 0);
        func_80044258_44E58(gPlayers[i].player_obj);
        step = func_800B34B0_B40B0(&gPlayers[i].player_obj->coords, &D_80103F28_32A158_RulesLand[i]) / 6.0f;
        func_80056658_57258(&gPlayers[i].player_obj->coords, &D_80103F28_32A158_RulesLand[i], &dir);
        for (j = 0; j < 6; j++) {
            gPlayers[i].player_obj->coords.x += step * dir.x;
            gPlayers[i].player_obj->velocity.x += step * dir.y;
            gPlayers[i].player_obj->coords.z += step * dir.z;
            HuPrcVSleep();
        }
    }

    func_8007959C_7A19C(0x327);
    for (i = 90; i >= 0; i -= 10) {
        pipe->scale.y = sinf(i * 0.017453292519943295);
        HuPrcVSleep();
    }
    func_8004430C_44F0C(pipe);

    speed[0] = 0.59f;
    speed[1] = 1.21f;
    speed[2] = 0.77f;
    speed[3] = 1.0f;
    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj->coords.x = D_80103DEC_32A01C_RulesLand[i].x;
        gPlayers[i].player_obj->coords.z = D_80103DEC_32A01C_RulesLand[i].z;
    }
    while (TRUE) {
        stopped = 0;
        for (i = 0; i < 4; i++) {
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
        if (stopped == 4) {
            break;
        }
        HuPrcVSleep();
    }

    speed[0] = 50.0f;
    D_80103DA0_329FD0_RulesLand[0]->coords.x = D_80103DE0_32A010_RulesLand.x;
    D_80103DA0_329FD0_RulesLand[0]->coords.y = D_80103DE0_32A010_RulesLand.y;
    D_80103DA0_329FD0_RulesLand[0]->coords.z = D_80103DE0_32A010_RulesLand.z;
    D_80103DA0_329FD0_RulesLand[0]->velocity.x = 700.0f;
    func_80056658_57258(&D_80103DA0_329FD0_RulesLand[0]->coords, &D_800FD2A8_FDEA8->pos, &D_80103DA0_329FD0_RulesLand[0]->rot);
    for (;; HuPrcVSleep()) {
        D_80103DA0_329FD0_RulesLand[0]->velocity.x -= speed[0];
        if (D_80103DA0_329FD0_RulesLand[0]->velocity.x <= 0.0f) {
            D_80103DA0_329FD0_RulesLand[0]->velocity.x = 0.0f;
            break;
        }
    }
    func_80044494_45094(D_80103DA0_329FD0_RulesLand[0], 0, 2);
}

void func_80103220_329450_RulesLand(void) {
    s32 i;

    func_80102A50_328C80_RulesLand(D_80103DA0_329FD0_RulesLand[0]);
    D_80103DC8_329FF8_RulesLand = 1;
    func_80046238_46E38();
    func_800461C8_46DC8();
    for (i = 0; i < 4; i++) {
        func_80046F98_47B98(i);
        func_80046308_46F08(i);
    }
    func_80047D2C_4892C();
    HuPrcSleep(20);
}

void func_80103294_3294C4_RulesLand(void) {
    func_80026D28_27928(1);
    func_80026DAC_279AC(0, 120, 120, 120);
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, -100.0f, 100.0f, 300.0f);
    func_80102AD4_328D04_RulesLand();
    PlayMusic(5);
    func_801036E0_329910_RulesLand();
    func_80103220_329450_RulesLand();
    func_80103748_329978_RulesLand();
    D_801011FC_101DFC = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_80103330_329560_RulesLand(omObjData *obj) {
    s32 i;

    if (func_8008F618_90218() == 0) {
        func_8010364C_32987C_RulesLand();
        func_80103464_329694_RulesLand();
        func_8008CE5C_8DA5C();
        if (D_80103DC0_329FF0_RulesLand != 0) {
            func_8005FF9C_60B9C();
        }
        if (D_80103DC4_329FF4_RulesLand != 0) {
            func_8006AE14_6BA14(&D_80103F90_32A1C0_RulesLand);
        }
        for (i = 0; i < 16; i++) {
            if (D_80103D50_329F80_RulesLand[i] != NULL) {
                omDelObj(D_80103D50_329F80_RulesLand[i]);
            }
        }
        omOvlReturnEx(1);
    }
}

void func_801033E4_329614_RulesLand(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_8008F624_90224(255, 255, 255);
        InitFadeOut(2, 20);
        obj->func = func_80103330_329560_RulesLand;
    }
}

void func_80103438_329668_RulesLand(void) {
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
}

void func_80103464_329694_RulesLand(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_8005E260_5EE60(i);
    }
    for (i = 0; i < 4; i++) {
        if (D_80103D90_329FC0_RulesLand[i] != -1) {
            func_800283DC_28FDC(D_80103D90_329FC0_RulesLand[i]);
            D_80103D90_329FC0_RulesLand[i] = -1;
        }
        if (D_80103DA0_329FD0_RulesLand[i] != NULL) {
            func_8004430C_44F0C(D_80103DA0_329FD0_RulesLand[i]);
            D_80103DA0_329FD0_RulesLand[i] = NULL;
        }
        if (D_80103DB0_329FE0_RulesLand[i] != NULL) {
            omDelObj(D_80103DB0_329FE0_RulesLand[i]);
            D_80103DB0_329FE0_RulesLand[i] = NULL;
        }
    }
    if (D_80103DC8_329FF8_RulesLand != 0) {
        func_80047B78_48778();
    }
    if (D_80103DCC_329FFC_RulesLand != NULL) {
        omDelPrcObj(D_80103DCC_329FFC_RulesLand);
    }
    func_80059400_5A000();
}

void func_80103590_3297C0_RulesLand(void) {
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_80050E00_51A00(60);
    func_8005321C_53E1C(200.0f, 2500.0f);
}

void func_8010364C_32987C_RulesLand() {
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
}

void func_80103670_3298A0_RulesLand(void) {
    if (D_80103DD0_32A000_RulesLand == 0) {
        D_80104006_32A236_RulesLand = func_8008DFC4_8EBC4(80, 202, 3);
    } else {
        D_80104006_32A236_RulesLand = func_8008DFC4_8EBC4(80, 164, 3);
    }
}

void func_801036B0_3298E0_RulesLand(void) {
    func_8008E4D0_8F0D0(D_80104006_32A236_RulesLand, 1);
    func_8008E6AC_8F2AC(D_80104006_32A236_RulesLand);
}

void func_801036E0_329910_RulesLand(void) {
    func_80103670_3298A0_RulesLand();
    func_800890CC_89CCC(D_80104006_32A236_RulesLand, 0x61C, -1, -1);
    func_80089A48_8A648(D_80104006_32A236_RulesLand, 0);
    func_8008E2DC_8EEDC(D_80104006_32A236_RulesLand, 1);
    func_8005812C_58D2C(D_80104006_32A236_RulesLand);
    func_801036B0_3298E0_RulesLand();
}

void func_80103748_329978_RulesLand(void) {
    s32 timer[4];
    u8 state[4];
    u8 hits[4];
    u8 order[4];
    s32 i;
    s32 j;
    s32 value;

    func_80103670_3298A0_RulesLand();
    func_800890CC_89CCC(D_80104006_32A236_RulesLand, 0x61D, -1, -1);
    func_80089A48_8A648(D_80104006_32A236_RulesLand, 0);
    func_8008E2DC_8EEDC(D_80104006_32A236_RulesLand, 1);
    func_8005812C_58D2C(D_80104006_32A236_RulesLand);
    func_801036B0_3298E0_RulesLand();
    for (i = 0; i < 4; i++) {
        switch (gPlayers[i].character) {
            case 0:
                value = 10;
                break;
            case 1:
                value = (rand8() & 3) + 6;
                break;
            case 2:
                value = (rand8() & 3) + 2;
                break;
            case 3:
            case 4:
                value = 1;
                break;
            default:
                value = 5;
                break;
        }
        func_80047DB0_489B0(i, value);
    }
    for (i = 0; i < 4; i++) {
        state[i] = 1;
        hits[i] = 0;
        timer[i] = 10;
    }
    while (TRUE) {
        for (i = 0; i < 4; i++) {
            timer[i]--;
            if (state[i] == 1) {
                if ((gPlayers[i].flags & 1) ? (timer[i] <= 0) : (D_8010163C_10223C[gPlayers[i].port] & 0x8000)) {
                    state[i] = 2;
                    func_80044494_45094(gPlayers[i].player_obj, 5, 0);
                    func_80059520_5A120(gPlayers[i].player_obj, 2, 2);
                }
            } else if (state[i] == 2) {
                hits[i]++;
                if (hits[i] == 5) {
                    func_80047BB8_487B8(i);
                    state[i] = 0;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (state[i] != 0) {
                break;
            }
        }
        if (i == 4) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        state[i] = func_80047DE8_489E8(i);
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = i; j < 4; j++) {
            if (state[i] < state[j]) {
                timer[0] = state[i];
                state[i] = state[j];
                state[j] = timer[0];
                timer[0] = order[i];
                order[i] = order[j];
                order[j] = timer[0];
            }
        }
    }
    for (i = 0; i < 4; i++) {
        gPlayers[order[i]].turn = i;
        func_80046CD8_478D8(i);
    }
    func_80102908_328B38_RulesLand();
    func_8005FE10_60A10();
    D_80103DC0_329FF0_RulesLand = 1;
    for (i = 0; i < 4; i++) {
        func_800601A0_60DA0(i, 1);
    }
    HuPrcSleep(5);
    func_80103670_3298A0_RulesLand();
    func_800890CC_89CCC(D_80104006_32A236_RulesLand, 0x61E, -1, -1);
    func_80089A48_8A648(D_80104006_32A236_RulesLand, 0);
    func_8008E2DC_8EEDC(D_80104006_32A236_RulesLand, 1);
    func_8005812C_58D2C(D_80104006_32A236_RulesLand);
    for (i = 0; i < 4; i++) {
        if (i != 0) {
            func_80103670_3298A0_RulesLand();
        } else {
            func_8008AD44_8B944(D_80104006_32A236_RulesLand);
        }
        func_800890CC_89CCC(D_80104006_32A236_RulesLand, i + 0x61F, -1, -1);
        func_80089A48_8A648(D_80104006_32A236_RulesLand, 0);
        if (i != 0) {
            func_8008E2DC_8EEDC(D_80104006_32A236_RulesLand, 1);
        }
        func_8005812C_58D2C(D_80104006_32A236_RulesLand);
        func_801036B0_3298E0_RulesLand();
        func_800595E8_5A1E8(gPlayers[i].player_obj, 6, 0);
        func_80079718_7A318(0x103, gPlayers[i].character);
        func_80046D2C_4792C(order[i]);
        func_80060210_60E10(i + 10);
        if (i == 2) {
            func_801029AC_328BDC_RulesLand(D_80103DA0_329FD0_RulesLand[0]);
        }
        while (func_800609D8_615D8()) {
            HuPrcVSleep();
        }
        HuPrcSleep((i == 2) ? 10 : 20);
    }
    func_80103670_3298A0_RulesLand();
    func_800890CC_89CCC(D_80104006_32A236_RulesLand, 0x623, -1, -1);
    func_80089A48_8A648(D_80104006_32A236_RulesLand, 0);
    func_8008E2DC_8EEDC(D_80104006_32A236_RulesLand, 1);
    func_8005812C_58D2C(D_80104006_32A236_RulesLand);
    func_801036B0_3298E0_RulesLand();
    func_80047B78_48778();
}
