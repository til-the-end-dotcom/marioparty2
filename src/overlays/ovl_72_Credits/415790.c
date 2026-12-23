#include "common.h"
#include "types.h"
#include "game/board.h"
#include "game/gamemes.h"

typedef struct CreditActor {
    /* 0x00 */ s32 model;
    /* 0x04 */ s32 motion;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s16 unk0C;
    /* 0x10 */ f32 startX;
    /* 0x14 */ f32 endX;
    /* 0x18 */ Vec rot;
    /* 0x24 */ f32 scale;
    /* 0x28 */ s16 frame;
} CreditActor;

typedef struct CreditActorWork {
    /* 0x00 */ u16 model;
    /* 0x02 */ u16 motionId;
    /* 0x04 */ u16 motion;
    /* 0x06 */ u16 motion2;
    /* 0x08 */ char unk08[0x3C];
} CreditActorWork;

typedef struct CreditModel {
    /* 0x00 */ s16 used;
    /* 0x04 */ s32 file;
    /* 0x08 */ u16 model;
} CreditModel;

typedef struct CreditTextWork {
    /* 0x00 */ u16 len;
    /* 0x02 */ s16 group;
    /* 0x04 */ f32 y;
    /* 0x08 */ s16 next;
    /* 0x0A */ s16 gone;
    /* 0x0C */ s16 last;
} CreditTextWork;

typedef struct CreditSection {
    /* 0x00 */ s16 title;
    /* 0x04 */ s16 *names;
} CreditSection;

typedef struct CreditPart {
    /* 0x00 */ s16 title;
    /* 0x04 */ CreditSection *sections;
} CreditPart;

void func_80104980_417910_Credits(s16);

extern u8 D_01164160[];
extern s32 D_80104E80_417E10_Credits;
extern s32 D_80104E84_417E14_Credits;
extern s32 D_80104E88_417E18_Credits;
extern s32 D_80104E8C_417E1C_Credits;
extern s32 D_80104E90_417E20_Credits;
extern s32 D_80104E94_417E24_Credits;
extern s32 D_80104E98_417E28_Credits;
extern s32 D_80104E9C_417E2C_Credits;
extern s32 D_80104EA0_417E30_Credits[];
extern s32 D_80104ED8_417E68_Credits;
extern CreditActor D_80104EDC_417E6C_Credits[];
extern CreditPart D_80105994_418924_Credits[];
extern s32 D_80105AC0_418A50_Credits;
extern s32 D_80105AC4_418A54_Credits;
extern s32 D_80105AC8_418A58_Credits;
extern CreditActorWork D_80105AD0_418A60_Credits[];
extern s32 D_80105C24_418BB4_Credits;
extern s32 D_80105C28_418BB8_Credits;
extern CreditModel D_80105C30_418BC0_Credits[];
extern CreditTextWork D_80105D20_418CB0_Credits[];
extern CreditTextWork D_80105DA0_418D30_Credits;
extern GAMEMES D_80105DB0_418D40_Credits[];
extern u16 D_8010163C_10223C[];
void func_8005321C_53E1C(f32 near, f32 far);
void func_8007E224_7EE24(void);
void func_80069698_6A298(void);
f32 func_80051810_52410(void);
f32 func_8002CA14_2D614(s16 motion);
s16 func_80089234_89E34(u8 *str);
void func_8006985C_6A45C(GAMEMES *gMes);
void func_80102D6C_415CFC_Credits(void);
void func_80102F10_415EA0_Credits(void);
void func_80103960_4168F0_Credits(void);
void func_80103FA4_416F34_Credits(void);
void func_80104248_4171D8_Credits(void);
void func_801049A0_417930_Credits(void);
void func_80104D44_417CD4_Credits(void);
s32 func_8010393C_4168CC_Credits(char *str);
s16 func_80104480_417410_Credits(u8 *str, s16 title, s16 x, s16 member);
s16 func_801047E8_417778_Credits(s16 x, s16 y);
void func_801028A8_415838_Credits(void);
void func_80104D44_417CD4_Credits(void);

void func_80102800_415790_Credits(void) {
    omInitObjMan(30, 20);
    func_80088640_89240();
    func_80050A30_51630(D_01164160);
    func_80026D28_27928(2);
    func_80026DAC_279AC(0, 16, 16, 16);
    func_80026E00_27A00(1, 0.0f, -100.0f, 65.0f);
    func_80102A90_415A20_Credits();
    omAddPrcObj(func_80104D44_417CD4_Credits, 0x1001, 0x800, 0);
    omAddPrcObj(func_801028A8_415838_Credits, 0x1001, 0x800, 0);
    InitFadeIn(0, 90);
}

void func_801028A8_415838_Credits(void) {
    s32 i;

    while (TRUE) {
        if (_CheckFlag(11)) {
            for (i = 0; i < 4; i++) {
                if (D_8010163C_10223C[i] & 0x1000) {
                    D_80104E8C_417E1C_Credits = 1;
                }
            }
        }
        if (D_80104E88_417E18_Credits != 0) {
            for (i = 0; i < 4; i++) {
                if (D_8010163C_10223C[i] & 0x1000) {
                    D_80104E8C_417E1C_Credits = 1;
                }
            }
        }
        if (D_80104E8C_417E1C_Credits != 0) {
            while (func_8008F618_90218()) {
                HuPrcVSleep();
            }
            func_8008F624_90224(0, 0, 0);
            InitFadeOut(0, 30);
            func_800794A8_7A0A8(60);
            while (func_8008F618_90218()) {
                HuPrcVSleep();
            }
            if (!_CheckFlag(11)) {
                _SetFlag(11);
                func_8007E224_7EE24();
            }
            func_8002CA48_2D648(0, 0, 0);
            func_80050E1C_51A1C();
            func_80050AE0_516E0();
            SprAnimKill(D_80105C24_418BB4_Credits);
            SprAnimKill(D_80105C28_418BB8_Credits);
            func_80069698_6A298();
            func_8008CE5C_8DA5C();
            omOvlKill();
            if (_CheckFlag(26)) {
                omOvlReturnEx(1);
            } else {
                omovlhisidx = -1;
                omOvlCallEx(0x57, 0, 0x84);
            }
            while (TRUE) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
}

void func_80102A90_415A20_Credits(void) {
    CreditModel *entry;
    void *data;
    s32 count;
    s32 i;

    func_80050E00_51A00(0x41);
    func_8005321C_53E1C(10.0f, 5000.0f);
    data = DataRead(0xB00E3);
    D_80105C24_418BB4_Credits = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0xB00E4);
    D_80105C28_418BB8_Credits = SprAnimRead(data);
    DataClose(data);
    D_80105AC0_418A50_Credits = func_80018A30_19630(0xA0227, 0xA9D);
    func_80029C74_2A874(D_80105AC0_418A50_Credits, func_80029D0C_2A90C(D_80105AC0_418A50_Credits));
    D_80105AC4_418A54_Credits = func_80018A30_19630(0xA0228, 0xA9D);
    func_80029C74_2A874(D_80105AC4_418A54_Credits, func_80029D0C_2A90C(D_80105AC4_418A54_Credits));
    D_80105AC8_418A58_Credits = func_80018A30_19630(0xA0229, 0xA9D);
    func_80029C74_2A874(D_80105AC8_418A58_Credits, func_80029D0C_2A90C(D_80105AC8_418A58_Credits));
    i = 0;
    count = 0;
    while (D_80104EA0_417E30_Credits[i] != -1) {
        entry = &D_80105C30_418BC0_Credits[count];
        count++;
        if (count >= 20) {
            break;
        }
        entry->used = 1;
        entry->file = D_80104EA0_417E30_Credits[i];
        entry->model = func_80018A30_19630(entry->file, 0x16B9);
        func_800298A4_2A4A4(entry->model, 4, 4);
        i++;
    }
    func_8007273C_7333C((const s16 *)"\x82\x60", 0);
}

s32 func_80102CBC_415C4C_Credits(s32 file, s32 attr) {
    CreditModel *entry;
    s32 model;
    s32 i;

    model = -1;
    for (i = 0; i < 20; i++) {
        entry = &D_80105C30_418BC0_Credits[i];
        if (entry->file == file) {
            model = entry->model;
            func_800298A4_2A4A4(entry->model, 4, 0);
            break;
        }
    }
    if (i >= 20) {
        model = func_80018A30_19630(file, attr);
    }
    return model;
}

void func_80102D6C_415CFC_Credits(void) {
    s32 *model = HuPrcCurrentGet()->user_data;
    f32 x;
    f32 y;
    f32 scale;

    HuPrcSleep(300);
    while (TRUE) {
        while (func_80029CE4_2A8E4(*model) < func_80029D0C_2A90C(*model)) {
            HuPrcVSleep();
        }
        func_800298A4_2A4A4(*model, 4, 4);
        HuPrcSleep((rand8() & 0xF) + 30);
        x = (u8)(rand8() % 200) * 3 + -300.0f;
        y = (rand8() & 0x7F) + 300.0f;
        func_80029714_2A314(*model, x, y, -1000.0f);
        scale = 9.0f - 3.0f / ((rand8() & 0xF) + 1);
        func_800297E8_2A3E8(*model, scale, scale, scale);
        func_80029C74_2A874(*model, 0.0f);
        func_800298A4_2A4A4(*model, 4, 0);
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80102F10_415EA0_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_8010371C_4166AC_Credits);

void func_80103920_4168B0_Credits(GAMEMES *gMes) {
    func_8006985C_6A45C(gMes);
}

s32 func_8010393C_4168CC_Credits(char *str) {
    s32 len = 0;

    while (*str != 0) {
        str++;
        len++;
    }
    return len - 1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80103960_4168F0_Credits);

void func_80103FA4_416F34_Credits(void) {
    CreditTextWork *work = HuPrcCurrentGet()->user_data;
    s32 alpha;
    s32 i;
    f32 x;
    f32 y;

    alpha = 0;
    x = 295 - work->len * 10;
    y = work->y + 220.0f;
    SprPosSet(work->group, 0, x, y);
    for (i = 0; i < work->len * 2;) {
        i++;
        func_80082488_83088(work->group, i, alpha);
    }
    while (TRUE) {
        y -= 0.4f;
        if (y <= 170.0f) {
            break;
        }
        if (y > 210.0f) {
            alpha += 10.0f;
            if (alpha >= 255) {
                alpha = 255;
            }
        }
        if (y < 180.0f) {
            alpha -= 10.0f;
            if (alpha <= 0) {
                alpha = 0;
            }
        }
        if (y < 205.0f) {
            work->y = y - (s32)y;
            work->next = 1;
        }
        for (i = 0; i < work->len * 2;) {
            i++;
            func_80082488_83088(work->group, i, alpha);
        }
        SprPosSet(work->group, 0, x, y);
        HuPrcVSleep();
    }
    work->gone = 1;
    func_80104980_417910_Credits(work->group);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80104248_4171D8_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80104480_417410_Credits);

s16 func_801047E8_417778_Credits(s16 x, s16 y) {
    s16 group;

    group = SprCreate(3, 5);
    x = -x;
    y = -y;
    SprAnimSet(group, 1, D_80105C28_418BB8_Credits, 0);
    SprPosSet(group, 1, x, y);
    SprPrioSet(group, 1, 5);
    func_80082488_83088(group, 1, 255);
    SprAttrReset(group, 1, 0xFFFF);
    SprAttrSet(group, 1, 0x1008);
    func_800824F4_830F4(group, 1, 0);
    SprAnimSet(group, 2, D_80105C28_418BB8_Credits, 0);
    SprPosSet(group, 2, x, y);
    SprPrioSet(group, 2, 5);
    func_80082488_83088(group, 2, 255);
    SprAttrReset(group, 2, 0xFFFF);
    SprAttrSet(group, 2, 0x1008);
    func_800824F4_830F4(group, 2, 0);
    SprAnimSet(group, 0, D_80105C28_418BB8_Credits, 0);
    SprAttrSet(group, 0, 0x8000);
    func_800824F4_830F4(group, 0, -1);
    return group;
}

void func_80104980_417910_Credits(s16 arg0) {
    SprKill(arg0);
}

void func_801049A0_417930_Credits(void) {
    s16 groups[8];
    Process *process;
    CreditSection *section;
    CreditTextWork *title;
    CreditTextWork *work;
    s16 *name;
    char *str;
    s32 part;
    s32 no;
    s16 group;
    f32 y;

    while (D_80104E90_417E20_Credits == 0) {
        HuPrcVSleep();
    }
    no = 0;
    for (part = 0; D_80105994_418924_Credits[part].title != -1; part++) {
        for (section = D_80105994_418924_Credits[part].sections; section->title != -1; section++) {
            D_80104E94_417E24_Credits = 0;
            D_80104E98_417E28_Credits = 0;
            D_80104E9C_417E2C_Credits = 0;
            if (section->title == -2) {
                group = func_801047E8_417778_Credits(-29, -20);
            } else {
                str = func_80068CD4_698D4(section->title);
                group = func_80104480_417410_Credits((u8 *)str, 1, 0, 0);
            }
            process = omAddPrcObj(func_80104248_4171D8_Credits, 0x1001, 0x800, 0);
            title = &D_80105DA0_418D30_Credits;
            process->user_data = title;
            if (section->title == -2) {
                title->len = 1;
            } else {
                title->len = func_8010393C_4168CC_Credits(str);
            }
            title->y = 0.0f;
            title->next = 0;
            title->gone = 0;
            title->last = 0;
            title->group = group;
            if (section->title != -2) {
                func_80068D24_69924(str);
            }
            do {
                if (D_80104E94_417E24_Credits != 0) {
                    break;
                }
                HuPrcVSleep();
            } while (TRUE);
            name = section->names;
            y = 0.0f;
            for (; *name != -1; name++) {
                if (*name == -2) {
                    groups[no] = func_801047E8_417778_Credits(50, 0);
                } else {
                    str = func_80068CD4_698D4(*name);
                    groups[no] = func_80104480_417410_Credits((u8 *)str, 0, 0, 0);
                }
                process = omAddPrcObj(func_80103FA4_416F34_Credits, 0x1001, 0x800, 0);
                work = &D_80105D20_418CB0_Credits[no];
                process->user_data = work;
                if (*name == -2) {
                    work->len = 1;
                } else {
                    work->len = func_8010393C_4168CC_Credits(str);
                }
                work->y = y;
                work->next = 0;
                work->gone = 0;
                work->last = 0;
                work->group = groups[no];
                no++;
                if (no >= 8) {
                    no = 0;
                }
                if (*name != -2) {
                    func_80068D24_69924(str);
                }
                do {
                    if (work->next != 0) {
                        break;
                    }
                    HuPrcVSleep();
                } while (TRUE);
                y = work->y;
            }
            work->last = 1;
            while (work->gone == 0) {
                HuPrcVSleep();
            }
            if (section[1].title == -1) {
                D_80104E84_417E14_Credits = 0;
            }
            D_80104E98_417E28_Credits = 1;
            while (D_80104E9C_417E2C_Credits == 0) {
                HuPrcVSleep();
            }
        }
        D_80104E84_417E14_Credits = 0;
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_80104D44_417CD4_Credits(void) {
    s32 done = 0;

    D_80104E90_417E20_Credits = 0;
    omAddPrcObj(func_80102F10_415EA0_Credits, 0x1001, 0x800, 0);
    omAddPrcObj(func_80103960_4168F0_Credits, 0x1001, 0x1000, 0)->user_data = &done;
    omAddPrcObj(func_801049A0_417930_Credits, 0x1001, 0x1000, 0);
    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    omAddPrcObj(func_80102D6C_415CFC_Credits, 0x1001, 0x800, 0)->user_data = &D_80105AC0_418A50_Credits;
    omAddPrcObj(func_80102D6C_415CFC_Credits, 0x1001, 0x800, 0)->user_data = &D_80105AC4_418A54_Credits;
    omAddPrcObj(func_80102D6C_415CFC_Credits, 0x1001, 0x800, 0)->user_data = &D_80105AC8_418A58_Credits;
    while (done == 0) {
        HuPrcVSleep();
    }
    D_80104E88_417E18_Credits = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}
