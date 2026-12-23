#include "common.h"
#include "game/board.h"
#include "types.h"

typedef struct W10SprWork {
    /* 0x00 */ s16 grpId;
    /* 0x02 */ s16 sprId[3];
} W10SprWork;

typedef struct W10Window {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 window;
} W10Window;

typedef struct W10WindowArgs {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 window;
} W10WindowArgs;

extern s32 D_80105670_328A30_name_4C;
extern s32 D_80105674_328A34_name_4C;
extern s32 D_80105678_328A38_name_4C;
extern s32 D_8010567C_328A3C_name_4C;
extern s32 D_80105594_328954_name_4C[];
extern s16 D_80105680_328A40_name_4C;
extern s16 D_80105682_328A42_name_4C;
extern s16 D_80105684_328A44_name_4C;
extern s16 D_801055B8_328978_name_4C;

void func_8010291C_325CDC_name_4C(void);
void func_801029AC_325D6C_name_4C(void);
void func_80102A64_325E24_name_4C(void);
void func_80102AEC_325EAC_name_4C(void);
void func_800670BC_67CBC(Vec *);
void func_8005812C_58D2C(s32);
u16 func_800445B8_451B8(Object *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80102830_325BF0_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_8010286C_325C2C_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_8010291C_325CDC_name_4C);

void func_8010298C_325D4C_name_4C(void) {
    D_80105670_328A30_name_4C = 0;
    func_8010291C_325CDC_name_4C();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_801029AC_325D6C_name_4C);

void func_80102A44_325E04_name_4C(void) {
    D_80105674_328A34_name_4C = 0;
    func_801029AC_325D6C_name_4C();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80102A64_325E24_name_4C);

void func_80102ACC_325E8C_name_4C(void) {
    D_80105678_328A38_name_4C = 0;
    func_80102A64_325E24_name_4C();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80102AEC_325EAC_name_4C);

void func_80102B68_325F28_name_4C(void) {
    D_8010567C_328A3C_name_4C = 0;
    func_80102AEC_325EAC_name_4C();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80102B88_325F48_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80102BAC_325F6C_name_4C);

void func_80102BD0_325F90_name_4C(void) {
    while (func_80053998_54598() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    HuPrcSleep(3);
}

void func_80102C14_325FD4_name_4C(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80102C1C_325FDC_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80102D2C_3260EC_name_4C);

void func_80102D70_326130_name_4C(void) {
    Process *temp_s0;

    temp_s0 = HuPrcCurrentGet();
    HuPrcChildLink(temp_s0, func_8005E478_5F078());
    HuPrcChildWatch();
}

void func_80102DAC_32616C_name_4C(void) {
    Process *temp_s0;

    temp_s0 = HuPrcCurrentGet();
    HuPrcChildLink(temp_s0, func_8005E544_5F144());
    HuPrcChildWatch();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80102DE8_3261A8_name_4C);

void func_80102FF8_3263B8_name_4C(W10SprWork *work) {
    SprAnimKill(work->sprId[0]);
    SprAnimKill(work->sprId[1]);
    SprAnimKill(work->sprId[2]);
    SprKill(work->grpId);
    HuMemMemoryFreeTemp(work);
}

void func_80103040_326400_name_4C(s16 index, s16 x, s16 y) {
    void *data;

    D_80105680_328A40_name_4C = SprCreate(1, 0);
    data = DataRead(D_80105594_328954_name_4C[index]);
    D_80105682_328A42_name_4C = SprAnimRead(data);
    SprAnimSet(D_80105680_328A40_name_4C, 0, D_80105682_328A42_name_4C, 0);
    SprPrioSet(D_80105680_328A40_name_4C, 0, 11);
    SprAttrSet(D_80105680_328A40_name_4C, 0, 0x1000);
    SprPosSet(D_80105680_328A40_name_4C, 0, x, y);
    DataClose(data);
}

void func_80103124_3264E4_name_4C(void) {
    SprAnimKill(D_80105682_328A42_name_4C);
    SprKill(D_80105680_328A40_name_4C);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80103150_326510_name_4C);

void func_80103230_3265F0_name_4C(s16 arg0) {
    D_80105684_328A44_name_4C = arg0;
    func_80053980_54580(4.0f);
}

void func_8010325C_32661C_name_4C(void) {
    HuPrcSleep(3);
    while (func_80053998_54598() != 0) {
        HuPrcVSleep();
    }
    func_80053980_54580(-1.0f);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_801032A8_326668_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_801032F0_3266B0_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80103334_3266F4_name_4C);

void func_801033DC_32679C_name_4C(Vec *arg0) {
    func_800670BC_67CBC(arg0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_801033F8_3267B8_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_8010343C_3267FC_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_801034C8_326888_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_801037E4_326BA4_name_4C);

void func_801038C8_326C88_name_4C(W10Window *win, s32 mesNo) {
    func_800890CC_89CCC(win->window, mesNo, -1, -1);
    func_8008E2DC_8EEDC(win->window, 1);
    func_8005812C_58D2C(win->window);
    func_8008E4D0_8F0D0(win->window, 1);
    func_8008AD44_8B944(win->window);
    HuPrcVSleep();
}

void func_80103930_326CF0_name_4C(W10Window *win, s32 mesNo) {
    func_800890CC_89CCC(win->window, mesNo, -1, -1);
    func_8008E2DC_8EEDC(win->window, 1);
}

void func_8010396C_326D2C_name_4C(W10WindowArgs *args) {
    func_8005812C_58D2C(args->window);
    func_8008E4D0_8F0D0(args->window, 1);
    func_8008AD44_8B944(args->window);
    HuPrcVSleep();
}

void func_801039B4_326D74_name_4C(Object **objp) {
    Object *obj = *objp;

    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.6f;
    func_80044494_45094(*objp, 0, 0);
    HuPrcSleep(3);
    while (!func_800445B8_451B8(*objp)) {
        HuPrcVSleep();
    }
    func_80044494_45094(*objp, -1, 2);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80103A48_326E08_name_4C);

void func_80103B74_326F34_name_4C(void) {
    Object **objp = HuPrcCurrentGet()->user_data;
    s16 request;

    while (TRUE) {
        HuPrcVSleep();
        if (D_801055B8_328978_name_4C == -1) {
            continue;
        }
        if (D_801055B8_328978_name_4C == -2) {
            D_801055B8_328978_name_4C = -1;
            func_80044530_45130(*objp, -1, 0, 10, 0);
        } else {
            func_80044530_45130(*objp, D_801055B8_328978_name_4C, 0, 10, 0);
        }
        request = D_801055B8_328978_name_4C;
        D_801055B8_328978_name_4C = -1;
        while (!func_800445B8_451B8(*objp) && D_801055B8_328978_name_4C == -1) {
            HuPrcVSleep();
        }
        switch (request) {
            case 1:
                func_80044494_45094(*objp, 3, 2);
                break;
            case 2:
                func_80044494_45094(*objp, 4, 2);
                break;
            default:
                func_80044494_45094(*objp, -1, 2);
                break;
        }
    }
}

void func_80103C90_327050_name_4C(s16 arg0) {
    D_801055B8_328978_name_4C = arg0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80103C9C_32705C_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80104CC4_328084_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80104E50_328210_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80105164_328524_name_4C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_801052CC_32868C_name_4C);
