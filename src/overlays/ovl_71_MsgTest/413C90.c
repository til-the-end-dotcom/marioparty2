#include "common.h"
#include "gcc/string.h"
#include "types.h"

extern u16 D_80103670_414B00_MsgTest;

extern void func_8010340C_41489C_MsgTest(omObjData *data);
extern void func_80103468_4148F8_MsgTest(omObjData *data);
extern u16 D_800CD410_CE010;
extern void func_8007C898_7D498(s16);
extern s16 D_800CD436_CE036;
void func_801029C4_413E54_MsgTest(void);
void func_80103548_4149D8_MsgTest(void);

void func_80103494_414924_MsgTest(void);
typedef struct MsgTestEntry {
    /* 0x00 */ u8 *name;
    /* 0x04 */ u32 start;
    /* 0x08 */ u32 end;
} MsgTestEntry; //sizeof 0xC
void func_8008DF9C_8EB9C(s32, s16);
void func_8008EBE4_8F7E4(s16, s16);
extern MsgTestEntry D_80103688_414B18_MsgTest[];
extern u16 D_8010163C_10223C[];

void func_80023D74_24974(void *);
extern s16 D_80104400_415890_MsgTest[];
extern s16 D_80103686_414B16_MsgTest;
extern s16 D_80103672_414B02_MsgTest;
extern s16 D_80103674_414B04_MsgTest;
extern f32 D_80103678_414B08_MsgTest;
extern f32 D_8010367C_414B0C_MsgTest;
extern s16 D_80103680_414B10_MsgTest;
extern s16 D_80103684_414B14_MsgTest;
void func_800899F4_8A5F4(s16 winId, f32 angle);

void func_80102800_413C90_MsgTest() {
    omObjData *temp_v0;

    func_80020070_20C70(1);
    func_8002D4D0_2E0D0(1);
    func_80020D20_21920(0x19);
    omInitObjMan(0x33, 10);
    func_80088640_89240();
    temp_v0 = omAddObj(0x7FDA, 0, 0, -1, func_80079E60_7AA60);
    D_8010274C_10334C.y = 100.0f;
    D_800FA610_FB210 = 600.0f;
    D_800FD474_FE074.x = -30.0f;
    omSetStatBit(temp_v0, 0xA0);
    if (D_800CD410_CE010 != 0) {
        D_800CD410_CE010 = 0;
        func_8007C898_7D498(D_800CD436_CE036);
        D_800CD436_CE036 = -1;
    }
    omAddObj(0x2710, 0, 0, -1, func_8010340C_41489C_MsgTest);
    func_80026D28_27928(3);
    func_80026DAC_279AC(0, 0x78, 0x78, 0x78);
    func_80026DAC_279AC(1, 0x40, 0x40, 0x60);
    func_80026E00_27A00(1, -100.0f, 100.0f, 100.0f);
    func_80026DAC_279AC(2, 0, 0, 0);
    func_80026DAC_279AC(3, 0, 0, 0);
    omAddPrcObj(func_801029C4_413E54_MsgTest, 0x3F00, 0x800, 0);
    omAddPrcObj(func_80103548_4149D8_MsgTest, 0x3F00, 0x800, 0);
    omAddPrcObj(func_80103494_414924_MsgTest, 0x3F00, 0x800, 0);
    InitFadeIn(0, 0);
    func_80029708_2A308(1);
    func_8002CA48_2D648(0xFF, 0xFF, 0xFF);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103B90_415020_MsgTest);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", func_801029C4_413E54_MsgTest);

void func_80102B68_413FF8_MsgTest(void) {
    s16 stickX;
    s16 stickY;

    if (D_80103680_414B10_MsgTest >= 0) {
        stickX = D_800F870C_F930C[0];
        stickY = -D_800FDC94_FE894[0];
        D_80103672_414B02_MsgTest += stickX / 10.0f;
        D_80103674_414B04_MsgTest += stickY / 10.0f;
        func_800896DC_8A2DC(D_80103680_414B10_MsgTest, D_80103672_414B02_MsgTest, D_80103674_414B04_MsgTest);
        if (D_800F9D24_FA924[0] & 0x20) {
            D_80103678_414B08_MsgTest += 5.0;
        }
        if (D_800F9D24_FA924[0] & 0x10) {
            D_80103678_414B08_MsgTest -= 5.0;
        }
        func_800899F4_8A5F4(D_80103680_414B10_MsgTest, D_80103678_414B08_MsgTest);
        if (D_800F9D24_FA924[0] & 0x2000) {
            D_8010367C_414B0C_MsgTest += 0.1f;
        }
        func_80089764_8A364(D_80103680_414B10_MsgTest, D_8010367C_414B0C_MsgTest, D_8010367C_414B0C_MsgTest);
        func_8006D4D0_6E0D0(D_80103684_414B14_MsgTest-- / 30);
    }
}

void func_80102D58_4141E8_MsgTest(void) {
    s16 pos[2];
    s16 win2;
    s16 win;
    s16 count;
    s16 done;
    MsgTestEntry *e;
    u8 *mes;
    u8 *p;
    s16 i;
    s16 idx;
    s16 msg;
    s32 big;
    s16 noWait;

    for (count = 0; D_80103688_414B18_MsgTest[count].start != 0xFFFF; count++) {
    }
    win = func_8008E73C_8F33C(-1, 60, 20, 200, 20, 0);
    func_8008E978_8F578(win);
    done = 0;
    idx = 0;
    do {
        e = &D_80103688_414B18_MsgTest[idx];
        for (i = 0; i < func_800A5610_A6210((char *)e->name); i++) {
            if (e->name[i] == '.') {
                e->name[i] = 0x85;
            }
            if (e->name[i] == '!') {
                e->name[i] = 0xC2;
            }
            if (e->name[i] == '_' || e->name[i] == '-') {
                e->name[i] = '=';
            }
        }
        func_8008AD44_8B944(win);
        func_800890CC_89CCC(win, (s32)e->name, -1, -1);
        func_8008DBE0_8E7E0(pos, e->start, e->end);
        mes = func_80068CD4_698D4(e->start);
        for (i = 0, p = mes; i < 5; i++, p++) {
            if (p[0] == 0x1A && p[1] == 0x1A && p[2] == 0x1A) {
                break;
            }
        }
        func_80068D24_69924(mes);
        if (i == 5) {
            win2 = func_8008E73C_8F33C(0, 50, 44, pos[0], pos[1], 0);
            big = 0;
        } else {
            win2 = func_8008E73C_8F33C(7, 50, 44, pos[0], pos[1], 0);
            big = 1;
        }
        func_8008DF9C_8EB9C(win2, 0x3F);
        func_8008E978_8F578(win2);
        msg = e->start;
        while ((u32)msg <= e->end) {
            func_8008AD44_8B944(win2);
            mes = func_80068CD4_698D4(msg);
            p = mes;
            noWait = 0;
            while (*p != 0) {
                if (*p == 0xFF) {
                    noWait = 1;
                    break;
                }
                p += (*p == 0x18);
                p++;
            }
            p = mes;
            for (i = 0; i < 5; i++, p++) {
                if (p[0] == 0x1A && p[1] == 0x1A && p[2] == 0x1A) {
                    break;
                }
            }
            if ((big == 1) & (i == 5)) {
                func_8008EBE4_8F7E4(win2, 0);
                big = 0;
            } else if ((i != 5) & (big != 1)) {
                func_8008EBE4_8F7E4(win2, 7);
                big = 1;
            }
            func_80068D24_69924(mes);
            func_800890CC_89CCC(win2, msg, -1, -1);
            while (func_8008BA30_8C630(win2) != 0) {
                HuPrcVSleep();
            }
            if (D_800F920C_F9E0C[win2].unk_30 != 0) {
                func_8008BB48_8C748(win2, 0, 0);
            } else if (noWait == 0) {
                while (!(D_8010163C_10223C[0] & 0xC03F)) {
                    HuPrcVSleep();
                }
            }
            if ((D_800F920C_F9E0C[win2].unkA8 & 0x4000) || (D_8010163C_10223C[0] & 0x4000)) {
                if (e->start < msg) {
                    msg -= 2;
                } else {
                    msg -= 1;
                }
            }
            if ((D_800F920C_F9E0C[win2].unkA8 & 8) || (D_8010163C_10223C[0] & 8)) {
                if (idx != 0) {
                    idx -= 2;
                } else {
                    idx -= 1;
                }
                break;
            }
            if ((D_800F920C_F9E0C[win2].unkA8 & 4) || (D_8010163C_10223C[0] & 4)) {
                break;
            }
            if ((D_800F920C_F9E0C[win2].unkA8 & 2) || (D_8010163C_10223C[0] & 2)) {
                if (idx - 5 >= 0) {
                    idx -= 6;
                } else {
                    idx = -1;
                }
                break;
            }
            if ((D_800F920C_F9E0C[win2].unkA8 & 1) || (D_8010163C_10223C[0] & 1)) {
                if (idx + 5 < count) {
                    idx += 4;
                } else {
                    idx = count - 1;
                }
                break;
            }
            if ((D_800F9D24_FA924[0] & 0x30) == 0x30) {
                done = 1;
                break;
            }
            msg++;
        }
        func_8008CCA8_8D8A8(win2);
        D_800F920C_F9E0C[win2].unkA8 = 0;
        idx++;
        if (idx >= count) {
            idx--;
        }
    } while (done == 0);
}

void func_8010340C_41489C_MsgTest(omObjData *arg0) {
    if ((D_80103670_414B00_MsgTest != 0) || (D_801011FC_101DFC != 0)) {
        InitFadeOut(0, 8);
        arg0->func = &func_80103468_4148F8_MsgTest;
        func_800794A8_7A0A8(0x3C);
    }
}

void func_80103468_4148F8_MsgTest(omObjData *arg0) {
    if (func_8008F618_90218() == 0) {
        omOvlReturnEx(1);
    }
}

void func_80103494_414924_MsgTest(void) {
    s16 shown;

    do {
        HuPrcVSleep();
    } while (D_80103680_414B10_MsgTest == -1);
    shown = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (D_8010163C_10223C[0] & 0x20) {
            shown ^= 1;
            if (shown) {
                func_8008D5D8_8E1D8(D_80103680_414B10_MsgTest);
                func_80089284_89E84(D_80103680_414B10_MsgTest, 0x400, 0x400);
            } else {
                func_80089284_89E84(D_80103680_414B10_MsgTest, 0x400, 0);
                func_8008D6F0_8E2F0(D_80103680_414B10_MsgTest);
            }
        }
    }
}

void func_80103548_4149D8_MsgTest(void) {
    UnkStruct_80016784 *anim;
    s16 model;
    s16 motion;
    s16 frame;

    model = func_80018A98_19698(0x700D1, 0x2A9);
    motion = func_80018A98_19698(0x70001, 8);
    func_80029B80_2A780(model, motion);
    func_80029714_2A314(model, 0.0f, 0.0f, 100.0f);
    anim = func_800231D8_23DD8(model, 2);
    frame = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (D_80103670_414B00_MsgTest) {
            break;
        }
        func_80023A08_24608(model, anim, frame);
        if (frame >= func_80029D0C_2A90C(motion)) {
            frame = 0;
        }
        frame += 2;
    }
    func_80023D74_24974(anim);
    while (TRUE) {
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D18_4151A8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D1C_4151AC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D2C_4151BC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D34_4151C4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D40_4151D0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D4C_4151DC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D58_4151E8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D64_4151F4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D74_415204_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D84_415214_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103D90_415220_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DA0_415230_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DAC_41523C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DB8_415248_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DC4_415254_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DD4_415264_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DE8_415278_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103DF4_415284_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E00_415290_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E10_4152A0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E1C_4152AC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E2C_4152BC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E38_4152C8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E44_4152D4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E50_4152E0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E5C_4152EC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E68_4152F8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E74_415304_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E80_415310_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E8C_41531C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103E98_415328_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EA8_415338_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EB8_415348_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EC4_415354_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103ED0_415360_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EDC_41536C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EEC_41537C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103EF8_415388_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F04_415394_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F14_4153A4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F20_4153B0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F34_4153C4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F44_4153D4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F54_4153E4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F60_4153F0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F6C_4153FC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F7C_41540C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103F90_415420_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FA0_415430_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FAC_41543C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FBC_41544C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FCC_41545C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FD8_415468_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FE4_415474_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80103FF4_415484_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104000_415490_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104010_4154A0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010401C_4154AC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010402C_4154BC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010403C_4154CC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010404C_4154DC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104058_4154E8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104068_4154F8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104074_415504_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104084_415514_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104090_415520_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040A4_415534_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040B4_415544_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040C4_415554_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040D4_415564_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040E4_415574_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801040F4_415584_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104104_415594_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104114_4155A4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104120_4155B0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010412C_4155BC_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104140_4155D0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104150_4155E0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104160_4155F0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104170_415600_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010417C_41560C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010418C_41561C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010419C_41562C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041AC_41563C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041BC_41564C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041CC_41565C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041D8_415668_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041E8_415678_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801041F8_415688_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104204_415694_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104210_4156A0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104220_4156B0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104230_4156C0_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104238_4156C8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104248_4156D8_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104254_4156E4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104264_4156F4_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_80104270_415700_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010427C_41570C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010428C_41571C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_8010429C_41572C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042AC_41573C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042BC_41574C_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042C8_415758_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042D8_415768_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042E8_415778_MsgTest);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_71_MsgTest/413C90", D_801042F4_415784_MsgTest);
