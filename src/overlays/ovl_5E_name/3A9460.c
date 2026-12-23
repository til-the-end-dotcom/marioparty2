#include "common.h"
#include "game/board.h"

#define MG_ROT_X(x,y,z,a,vx,vy,vz) ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * func_800B7890_B8490(a)) + (vy) * ((x) * (y) * (1.0f - func_800B7890_B8490(a)) - (z) * func_800B83C0_B8FC0(a)) + (vz) * ((x) * (z) * (1.0f - func_800B7890_B8490(a)) + (y) * func_800B83C0_B8FC0(a)))
#define MG_ROT_Y(x,y,z,a,vx,vy,vz) ((vx) * ((x) * (y) * (1.0f - func_800B7890_B8490(a)) + (z) * func_800B83C0_B8FC0(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * func_800B7890_B8490(a)) + (vz) * ((y) * (z) * (1.0f - func_800B7890_B8490(a)) - (x) * func_800B83C0_B8FC0(a)))
#define MG_ROT_Z(x,y,z,a,vx,vy,vz) ((vx) * ((x) * (z) * (1.0f - func_800B7890_B8490(a)) - (y) * func_800B83C0_B8FC0(a)) + (vy) * ((y) * (z) * (1.0f - func_800B7890_B8490(a)) + (x) * func_800B83C0_B8FC0(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * func_800B7890_B8490(a)))
typedef struct SharksPathPoint {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 dist;
} SharksPathPoint;

typedef struct MgmodePair {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} MgmodePair;

extern s16 D_80104D9E_3AB9FE_name_5E;
extern s16 D_80104DA0_3ABA00_name_5E;
extern s16 D_80104DA2_3ABA02_name_5E;
extern s16 D_80104DA4_3ABA04_name_5E;
extern s16 D_80104D8E_3AB9EE_name_5E;
extern s16 D_80104DFC_3ABA5C_name_5E;
extern s16 D_80104DF6_3ABA56_name_5E;
extern s16 D_80104E18_3ABA78_name_5E;
extern s16 D_80104DE0_3ABA40_name_5E;
extern s16 D_80104E04_3ABA64_name_5E;
extern s16 D_80104DB4_3ABA14_name_5E;
extern MgmodePair *D_80104DB0_3ABA10_name_5E;
extern s16 D_80104DB6_3ABA16_name_5E;
extern s16 D_80104DBA_3ABA1A_name_5E;
extern s16 D_80104DB8_3ABA18_name_5E;
extern s16 D_80104DBE_3ABA1E_name_5E;
extern void *D_80104DD0_3ABA30_name_5E;
extern s16 D_80104DBC_3ABA1C_name_5E;
extern u16 *D_80104DC4_3ABA24_name_5E[3];
extern OvlEntrypoint D_80104C50_3AB8B0_name_5E;
extern s16 D_80104DC0_3ABA20_name_5E;
extern s8 D_80104D34_3AB994_name_5E;
extern Vec D_80104E24_3ABA84_name_5E;
extern Vec D_80104E08_3ABA68_name_5E;
extern f32 D_800FA5BC_FB1BC[];
extern f32 D_80101078_101C78;
extern f32 D_800F8410_F9010;
extern s16 D_80104D96_3AB9F6_name_5E;
extern s16 D_80104D92_3AB9F2_name_5E;
extern s16 D_80104D9A_3AB9FA_name_5E;
extern s16 D_800CAFEE;
extern u16 D_8010163C_10223C[];
extern s16 D_80104DF4_3ABA54_name_5E;
extern u16 D_80104C70_3AB8D0_name_5E;
extern s16 D_80104C72_3AB8D2_name_5E;
extern s16 D_80104D90_3AB9F0_name_5E;
extern s32 D_800F8CD0_F98D0;
extern s16 D_800F9208_F9E08;
extern u16 D_800FD80C_FE40C;
extern f32 D_80104D30_3AB990_name_5E;
extern f32 D_80104DE4_3ABA44_name_5E;
extern f32 D_80104DF8_3ABA58_name_5E;
extern u16 D_800CAD94[][4];

void func_80102A64_3A96C4_name_5E(void);

void func_80104B90_3AB7F0_name_5E(void);
void func_8001A6BC_1B2BC(u16, s16);
void func_801041E4_3AAE44_name_5E(void);
void func_80103174_3A9DD4_name_5E(void);
s16 func_80104964_3AB5C4_name_5E(void);
void func_80104A5C_3AB6BC_name_5E(s16 arg0);
void func_80103A1C_3AA67C_name_5E(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_80103C7C_3AA8DC_name_5E(void);
void func_8010331C_3A9F7C_name_5E(u8 *str);
void func_80103E98_3AAAF8_name_5E(omObjData *obj);
void func_80102E34_3A9A94_name_5E(void);
void func_80103E08_3AAA68_name_5E(omObjData *obj);
void func_80104390_3AAFF0_name_5E(void);

void func_80102830_3A9490_name_5E(void) {
    func_80020070_20C70(1);
    func_8002D4D0_2E0D0(1);
    func_80020D20_21920(25);
    omInitObjMan(51, 25);
    func_80088640_89240();
    func_80079128_79D28();
    omAddObj(10000, 0, 0, -1, func_80103E08_3AAA68_name_5E);
    func_80026D28_27928(1);
    D_80104DF8_3ABA58_name_5E = 8000.0f;
    D_80104D30_3AB990_name_5E = 17.0f;
    D_80104DE4_3ABA44_name_5E = 500.0f;
    func_800202DC_20EDC(0, D_80104D30_3AB990_name_5E, D_80104DE4_3ABA44_name_5E, D_80104DF8_3ABA58_name_5E);
    omPrcSetStatBit(omAddPrcObj(func_80104390_3AAFF0_name_5E, 0x1100, 0x800, 0), 0xA0);
    InitFadeIn(0, 16);
    func_80029708_2A308(1);
    func_8002CA48_2D648(255, 255, 255);
    D_80104DF4_3ABA54_name_5E = D_800FD80C_FE40C;
    D_80104DFC_3ABA5C_name_5E = 1;
    D_80104DF6_3ABA56_name_5E = func_8003F6F0_402F0(GwSystem.chosenMinigameIndex);
    D_80104E18_3ABA78_name_5E = 0;
    D_80104D96_3AB9F6_name_5E = GwSystem.chosenMinigameIndex - 1;
    if (D_80104D96_3AB9F6_name_5E == 0x38) {
        PlayMusic(0x3A);
    } else {
        PlayMusic(0x16);
    }
    D_80104D9A_3AB9FA_name_5E = ((D_800CAD94[D_80104D96_3AB9F6_name_5E][1] & 0x7FFF) >> 12) + 1;
    if (D_80104D9A_3AB9FA_name_5E != 1) {
        omAddPrcObj(func_80102A64_3A96C4_name_5E, 0x3F00, 0x2000, 0);
    } else {
        omAddPrcObj(func_80102E34_3A9A94_name_5E, 0x3F00, 0x2000, 0);
    }
}

void func_801029F8_3A9658_name_5E(void) {
    s16 overlay;

    func_80020070_20C70(1);
    func_8002D4D0_2E0D0(1);
    func_80020D20_21920(25);
    omInitObjMan(51, 25);
    omOvlHisChg(0, 0x5E, 0, 0x114);
    overlay = func_8003F6F0_402F0(GwSystem.chosenMinigameIndex);
    omOvlCallEx(overlay, 0, 0x111);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5E_name/3A9460", func_80102A64_3A96C4_name_5E);

void func_80102E34_3A9A94_name_5E(void) {
    s16 size[2];
    u16 spr;
    s16 win;
    s16 i;

    if (D_80104D96_3AB9F6_name_5E != 0x38) {
        spr = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(0xB0011), 0, 1);
        espPosSet(spr, 160, 120);
        func_8001A788_1B388(spr, 0x7000);
    }
    D_800CAFEE = -1;
    omAddPrcObj(func_80103174_3A9DD4_name_5E, 0x3F00, 0x800, 0);
    spr = func_80104964_3AB5C4_name_5E();
    func_80104A5C_3AB6BC_name_5E(D_800CAD90[D_80104D96_3AB9F6_name_5E].unk_06 & 0xFFF);
    espPosSet(spr, 0, -100);
    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    func_80103A1C_3AA67C_name_5E(60, 110, 260, 110);
    D_80104D92_3AB9F2_name_5E = 0;
    for (i = 0; i < 11; i++) {
        espPosSet(spr, func_800B83C0_B8FC0(i * 9.0f) * 240.0f - 80.0f, 115);
        HuPrcVSleep();
    }
    func_8008DACC_8E6CC(1, size, 0x52C);
    win = func_8008E73C_8F33C(-1, (320 - size[0]) / 2, 180, size[0], size[1], 0);
    func_80089A48_8A648(win, 0);
    func_8008E978_8F578(win);
    func_800890CC_89CCC(win, 0x52C, -1, -1);
    while (func_8008BA30_8C630(win) != 0) {
        HuPrcVSleep();
    }
    while (1) {
        if (D_8010163C_10223C[D_80104DF4_3ABA54_name_5E] & 0x8000) {
            func_8007959C_7A19C(2);
            break;
        }
        if (D_8010163C_10223C[D_80104DF4_3ABA54_name_5E] & 0x4000) {
            func_8007959C_7A19C(4);
            D_80104DFC_3ABA5C_name_5E = 0;
            D_80104C70_3AB8D0_name_5E = 1;
            while (1) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
    func_80103C7C_3AA8DC_name_5E();
    func_8008CCA8_8D8A8(win);
    D_80104DFC_3ABA5C_name_5E = 2;
    D_80104DF6_3ABA56_name_5E = func_8003F6F0_402F0(GwSystem.chosenMinigameIndex);
    D_80104E18_3ABA78_name_5E = 0;
    D_80104C70_3AB8D0_name_5E = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void func_80103174_3A9DD4_name_5E(void) {
    GAMEMES mes;
    char *str;
    s16 sel;
    s16 i;
    f32 y;

    str = func_80068CD4_698D4(D_80104D96_3AB9F6_name_5E + 0x3D9);
    func_8010331C_3A9F7C_name_5E(str);
    sel = func_8006A608_6B208(&mes, str, 0, -1, -1);
    SprPosSet(mes.strGId[sel], 0, 0, -100);
    func_80068D24_69924(str);
    D_80104D92_3AB9F2_name_5E = -1;
    y = (D_80104D9A_3AB9FA_name_5E != 1) ? 28.0f : 44.0f;
    while (TRUE) {
        if (D_80104D92_3AB9F2_name_5E == 0) {
            for (i = 0; i < 11; i++) {
                SprPosSet(mes.strGId[sel], 0, func_800B83C0_B8FC0(i * 9.0f) * 160.0f, y);
                HuPrcVSleep();
            }
            D_80104D92_3AB9F2_name_5E = -1;
        }
        HuPrcVSleep();
    }
}

void func_8010331C_3A9F7C_name_5E(u8 *str) {
    u8 *src = str;

    while (*src != 0) {
        *str = *src;
        if (*src >= 0x20 || *src == 0x10 || *src == 0x20 || *src == 0x11) {
            str++;
        }
        src++;
    }
    *str = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5E_name/3A9460", func_80103388_3A9FE8_name_5E);

void func_80103A1C_3AA67C_name_5E(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_80104D9E_3AB9FE_name_5E = arg0;
    D_80104DA0_3ABA00_name_5E = arg2;
    D_80104DA2_3ABA02_name_5E = arg1;
    D_80104DA4_3ABA04_name_5E = arg3;
    D_80104D8E_3AB9EE_name_5E = 1;
}

void func_80103A4C_3AA6AC_name_5E(void) {
    s8 cur = 0;
    s16 active = 0;
    u16 spr1;
    u16 spr2;
    s16 alpha;
    s16 prev;
    s16 delta;
    s16 id1;
    s16 id2;

    D_80104D90_3AB9F0_name_5E = 0;
    D_80104D8E_3AB9EE_name_5E = 0;
    id1 = func_8001A2F8_1AEF8(0x900C7);
    id2 = func_8001A2F8_1AEF8(0x900C8);
    spr1 = func_8001AAAC_1B6AC(id1, 0, 1);
    spr2 = func_8001AAAC_1B6AC(id2, 0, 1);
    func_8001A788_1B388(spr1, 0x4800);
    func_8001A788_1B388(spr2, 0x4800);
    espPosSet(spr1, 160, 120);
    espPosSet(spr2, 160, 120);
    espDispOff(spr1);
    espDispOff(spr2);
    alpha = 0;
    delta = 0;
    while (1) {
        HuPrcVSleep();
        if (cur != D_80104D90_3AB9F0_name_5E) {
            cur = D_80104D90_3AB9F0_name_5E;
            active = 1;
            delta = (D_80104D90_3AB9F0_name_5E != 0) ? 63 : -63;
        }
        if (active) {
            prev = alpha;
            alpha += delta;
            if (alpha >= 255) {
                active = 0;
                alpha = 255;
            } else if (alpha <= 0) {
                active = 0;
                alpha = 0;
            }
            if (alpha != 0) {
                if (prev == 0) {
                    espDispOn(spr1);
                    espDispOn(spr2);
                }
                func_8001A6BC_1B2BC(spr1, alpha);
                func_8001A6BC_1B2BC(spr2, alpha);
            } else {
                espDispOff(spr1);
                espDispOff(spr2);
            }
        }
        if (D_80104D8E_3AB9EE_name_5E != 0) {
            espPosSet(spr1, D_80104D9E_3AB9FE_name_5E, D_80104DA2_3ABA02_name_5E);
            espPosSet(spr2, D_80104DA0_3ABA00_name_5E, D_80104DA4_3ABA04_name_5E);
            D_80104D8E_3AB9EE_name_5E = 0;
        }
    }
}

void func_80103C7C_3AA8DC_name_5E(void) {
    s16 type = D_800CAD90[D_80104D96_3AB9F6_name_5E].type;
    s16 i;

    if (type == 1 || type == 2) {
        for (i = 0; i < 4; i++) {
            if (gPlayers[i].group >= 2) {
                break;
            }
        }
        if (i == 4) {
            return;
        }
        if (type == 1) {
            for (i = 0; i < 4; i++) {
                if (gPlayers[i].group != 0) {
                    gPlayers[i].group = 1;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (gPlayers[i].group < 2) {
                    gPlayers[i].group = 0;
                } else {
                    gPlayers[i].group = 1;
                }
            }
        }
    }
}

void func_80103E08_3AAA68_name_5E(omObjData *obj) {
    if (D_80104C70_3AB8D0_name_5E != 0 || D_801011FC_101DFC != 0) {
        if (D_80104C72_3AB8D2_name_5E == 0) {
            InitFadeOut(0, 8);
            if (D_80104D96_3AB9F6_name_5E == 0x38 || D_80104DFC_3ABA5C_name_5E == 0) {
                func_800794A8_7A0A8(60);
            }
        }
        obj->func = func_80103E98_3AAAF8_name_5E;
    }
}

void func_80103E98_3AAAF8_name_5E(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80104B90_3AB7F0_name_5E();
        func_8008CE5C_8DA5C();
        switch (D_80104DFC_3ABA5C_name_5E) {
            case 0:
                omOvlReturnEx(1);
                break;
            case 2:
                omOvlCallEx(D_80104DF6_3ABA56_name_5E, D_80104E18_3ABA78_name_5E, 0x111);
                break;
            case 1:
                omOvlGotoEx(D_80104DF6_3ABA56_name_5E, D_80104E18_3ABA78_name_5E, 0x111);
                break;
        }
    }
}

void func_80103F50_3AABB0_name_5E(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    D_80104DE0_3ABA40_name_5E = 0;
    D_80104E04_3ABA64_name_5E = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(0x900F8), 0, 1);
    func_8001A788_1B388(D_80104E04_3ABA64_name_5E, 1);
    espPosSet(D_80104E04_3ABA64_name_5E, 0xA0, 0x78);
    espDispOff(D_80104E04_3ABA64_name_5E);
    D_80104DB4_3ABA14_name_5E = 0xA0;
    D_80104DB6_3ABA16_name_5E = 0x78;
    D_80104DB8_3ABA18_name_5E = 10;
    omAddPrcObj(func_801041E4_3AAE44_name_5E, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (D_80104DE0_3ABA40_name_5E != 0) {
            if (prev != D_80104DBA_3ABA1A_name_5E && D_80104DBA_3ABA1A_name_5E != -1) {
                x0 = D_80104DB4_3ABA14_name_5E;
                y0 = D_80104DB6_3ABA16_name_5E;
                dx = D_80104DB0_3ABA10_name_5E[D_80104DBA_3ABA1A_name_5E].unk00 - D_80104DB4_3ABA14_name_5E;
                dy = D_80104DB0_3ABA10_name_5E[D_80104DBA_3ABA1A_name_5E].unk02 - D_80104DB6_3ABA16_name_5E;
                for (i = 1; i <= D_80104DB8_3ABA18_name_5E; i++) {
                    s = func_800B83C0_B8FC0(90.0f / D_80104DB8_3ABA18_name_5E * i);
                    D_80104DB4_3ABA14_name_5E = x0 + dx * s;
                    D_80104DB6_3ABA16_name_5E = y0 + dy * s;
                    espPosSet(D_80104E04_3ABA64_name_5E, D_80104DB4_3ABA14_name_5E, D_80104DB6_3ABA16_name_5E);
                    HuPrcVSleep();
                }
                prev = D_80104DBA_3ABA1A_name_5E;
            }
        } else {
            prev = D_80104DBA_3ABA1A_name_5E;
        }
        espPosSet(D_80104E04_3ABA64_name_5E, D_80104DB4_3ABA14_name_5E, D_80104DB6_3ABA16_name_5E);
    }
}

void func_801041E4_3AAE44_name_5E(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == D_80104DE0_3ABA40_name_5E) {
            continue;
        }
        if (D_80104DE0_3ABA40_name_5E != 0) {
            espDispOn(D_80104E04_3ABA64_name_5E);
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_80104E04_3ABA64_name_5E, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                func_8001A6BC_1B2BC(D_80104E04_3ABA64_name_5E, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(D_80104E04_3ABA64_name_5E);
        }
        prev = D_80104DE0_3ABA40_name_5E;
    }
}

void func_80104334_3AAF94_name_5E(s16 index) {
    D_80104DB4_3ABA14_name_5E = D_80104DB0_3ABA10_name_5E[index].unk00;
    D_80104DB6_3ABA16_name_5E = D_80104DB0_3ABA10_name_5E[index].unk02;
    D_80104DBA_3ABA1A_name_5E = index;
}

void func_8010436C_3AAFCC_name_5E(MgmodePair *arg0) {
    D_80104DB0_3ABA10_name_5E = arg0;
}

void func_80104378_3AAFD8_name_5E(s16 arg0) {
    D_80104DB8_3ABA18_name_5E = arg0;
}

void func_80104384_3AAFE4_name_5E(s16 arg0) {
    D_80104DBA_3ABA1A_name_5E = arg0;
}

void func_80104390_3AAFF0_name_5E(void) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    while (TRUE) {
        if (D_80104D34_3AB994_name_5E == 0) {
            rx = D_800FD474_FE074.x;
            ry = D_800FD474_FE074.y;
            rz = D_800FD474_FE074.z;
            pos.x = D_8010274C_10334C.x + func_800B83C0_B8FC0(ry) * func_800B7890_B8490(rx) * D_800FA610_FB210;
            pos.y = -func_800B83C0_B8FC0(rx) * D_800FA610_FB210 + D_8010274C_10334C.y;
            pos.z = func_800B7890_B8490(ry) * func_800B7890_B8490(rx) * D_800FA610_FB210 + D_8010274C_10334C.z;
            at.x = D_8010274C_10334C.x;
            at.y = D_8010274C_10334C.y;
            at.z = D_8010274C_10334C.z;
            ux = func_800B83C0_B8FC0(ry) * func_800B83C0_B8FC0(rx);
            uy = func_800B7890_B8490(rx);
            uz = func_800B7890_B8490(ry) * func_800B83C0_B8FC0(rx);
            dx = at.x - pos.x;
            dy = at.y - pos.y;
            dz = at.z - pos.z;
            len = func_800B1830_B2430(dx * dx + dy * dy + dz * dz);
            dx /= len;
            dy /= len;
            dz /= len;
            up.x = MG_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MG_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MG_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = D_80104E24_3ABA84_name_5E;
            at = D_80104E08_3ABA68_name_5E;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
        }
        D_800FA5BC_FB1BC[0] = pos.x;
        D_800FA5BC_FB1BC[1] = pos.z;
        D_800FA5BC_FB1BC[-1] = D_800FD474_FE074.y;
        D_800FA5BC_FB1BC[2] = D_800C9B80_CA780->fov;
        D_800FA5BC_FB1BC[3] = D_80101078_101C78;
        D_800FA5BC_FB1BC[4] = D_800F8410_F9010;
        func_80020260_20E60(0, &pos, &at, &up);
        func_800203DC_20FDC(0);
        HuPrcVSleep();
    }
}

s16 func_80104964_3AB5C4_name_5E(void) {
    s16 sprGrp;
    s16 i;

    D_80104DBC_3ABA1C_name_5E = func_8001A2F8_1AEF8(0x900C9);
    sprGrp = func_8001AAAC_1B6AC(D_80104DBC_3ABA1C_name_5E, 0, 1);
    D_80104DBE_3ABA1E_name_5E = sprGrp;
    for (i = 0; i < ARRAY_COUNT(D_80104DC4_3ABA24_name_5E); i++) {
        D_80104DC4_3ABA24_name_5E[i] = func_80027154_27D54(0x6000, 0x7918);
    }
    D_80104DD0_3ABA30_name_5E = func_80082550_83150(D_800F93FC_F9FFC[sprGrp].unk04, 0)->unk_84->unk00->unk00;
    D_80104DC0_3ABA20_name_5E = 0;
    espDispOff(sprGrp);
    return sprGrp;
}

void func_80104A5C_3AB6BC_name_5E(s16 arg0) {
    HvqImageHeader *imageData;
    HvqFileHeader *decodeData;
    u8 *workBuffer;

    imageData = DataRead(arg0 | 0xB0000);
    decodeData = DataRead((arg0 + 1) | 0xB0000);
    func_80096C10_97810(0xFF);
    func_80096708_97308(decodeData);
    workBuffer = HuMemMemoryAllocPerm(0xC00);
    func_80096188_96D88(imageData, D_80104DC4_3ABA24_name_5E[D_80104DC0_3ABA20_name_5E], 0x80, workBuffer);
    HuMemMemoryFreePerm(workBuffer);
    DataClose(imageData);
    DataClose(decodeData);
    func_80082550_83150(D_800F93FC_F9FFC[D_80104DBE_3ABA1E_name_5E].unk04, 0)->unk_84->unk00->unk00 =
        D_80104DC4_3ABA24_name_5E[D_80104DC0_3ABA20_name_5E];
    D_80104DC0_3ABA20_name_5E++;
    if (D_80104DC0_3ABA20_name_5E >= ARRAY_COUNT(D_80104DC4_3ABA24_name_5E)) {
        D_80104DC0_3ABA20_name_5E = 0;
    }
    espDispOn(D_80104DBE_3ABA1E_name_5E);
}

void func_80104B90_3AB7F0_name_5E(void) {
    s16 i;

    func_80082550_83150(D_800F93FC_F9FFC[D_80104DBE_3ABA1E_name_5E].unk04, 0)->unk_84->unk00->unk00 = D_80104DD0_3ABA30_name_5E;
    func_8001AC44_1B844(D_80104DBE_3ABA1E_name_5E);
    SprAnimKill(D_80104DBC_3ABA1C_name_5E);
    for (i = 0; i < ARRAY_COUNT(D_80104DC4_3ABA24_name_5E); i++) {
        func_800271D8_27DD8(D_80104DC4_3ABA24_name_5E[i]);
    }
}
