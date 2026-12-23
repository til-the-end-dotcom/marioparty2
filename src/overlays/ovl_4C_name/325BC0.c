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

void func_8010291C_325CDC_name_4C(void);
void func_801029AC_325D6C_name_4C(void);
void func_80102A64_325E24_name_4C(void);
void func_80102AEC_325EAC_name_4C(void);
void func_800670BC_67CBC(Vec *);
void func_8005812C_58D2C(s32);
u16 func_800445B8_451B8(Object *);
void func_80060034_60C34(s32, s32);
void func_80063C40_64840(s32 playerNo, s32 arg1);
void func_80051500_52100(void);
void func_80056728_57328(s16 playerNo);
void func_80052E68_53A68(f32 zoom);
void func_80047DB0_489B0(s32, s32);
Process *func_80048800_49400(s32);
void func_80049498_4A098(s32);
s16 func_80104E50_328210_name_4C(s32 player);
void func_800494FC_4A0FC(s32);
void func_8005660C_5720C(s16 playerNo, s16 spaceIdx);
void func_800514F0_520F0(void);
void func_80103C9C_32705C_name_4C(void);

extern s32 D_80105670_328A30_name_4C;
extern s32 D_80105674_328A34_name_4C;
extern s32 D_80105678_328A38_name_4C;
extern Object *D_8010567C_328A3C_name_4C;
extern s32 D_80105594_328954_name_4C[];
extern s16 D_80105680_328A40_name_4C;
extern s16 D_80105682_328A42_name_4C;
extern s16 D_80105684_328A44_name_4C;
extern s16 D_801055B8_328978_name_4C;
extern u8 D_801054F0_3288B0_name_4C[][2];
extern s32 D_8010556C_32892C_name_4C[];
extern s32 D_801055BC_32897C_name_4C;
extern u8 D_800F8C56_F9856;
extern s32 D_8010554C_32890C_name_4C[];

void func_80102D2C_3260EC_name_4C(void);

extern s32 D_80105500_3288C0_name_4C[];
extern s16 D_8010552C_3288EC_name_4C[];
extern s16 D_80105534_3288F4_name_4C[];

void func_80056884_57484(s16 playerNo, s16 spaceType);
Process *func_80049028_49C28(s32 playerNo);
Process *func_80049408_4A008(s32 playerNo);
u8 func_80049470_4A070(void);
void func_8004947C_4A07C(void);
void func_8004948C_4A08C(void);
void func_80103C90_327050_name_4C(s16 arg0);

void func_80102830_325BF0_name_4C(void) {
    GwSystem.current_board_index = 8;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x3D, 0, 0x192U);
}

void func_8010286C_325C2C_name_4C(void) {
    s32 i;
    u8 *tbl;

    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_800572E0_57EE0(1, 0, 0);
    func_800572E0_57EE0(2, 0, 0);
    func_800572E0_57EE0(3, 0, 0);
    func_80102D2C_3260EC_name_4C();
    for (i = 0, tbl = D_801054F0_3288B0_name_4C[0]; i < 4; i++) {
        BoardPlayerGet(i)->character = tbl[i * 2 + 1];
    }
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_8010291C_325CDC_name_4C);

void func_8010298C_325D4C_name_4C(void) {
    D_80105670_328A30_name_4C = 0;
    func_8010291C_325CDC_name_4C();
}

void func_801029AC_325D6C_name_4C(void) {
    Object *obj;

    if (D_80105674_328A34_name_4C == NULL) {
        obj = func_80043510_44110(8, NULL);
        func_8002D124_2DD24(obj->omObj1->model[0]);
        func_8002D124_2DD24(obj->omObj2->model[0]);
        D_80105674_328A34_name_4C = obj;
        obj->flags |= 2;
        obj->velocity.x = 10.0f;
        func_800B3170_B3D70(&obj->coords, &GetSpaceData(0x15)->coords);
        func_800442DC_44EDC(obj);
    }
}

void func_80102A44_325E04_name_4C(void) {
    D_80105674_328A34_name_4C = 0;
    func_801029AC_325D6C_name_4C();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_80102A64_325E24_name_4C);

void func_80102ACC_325E8C_name_4C(void) {
    D_80105678_328A38_name_4C = 0;
    func_80102A64_325E24_name_4C();
}

void func_80102AEC_325EAC_name_4C(void) {
    Object *obj;

    if (D_8010567C_328A3C_name_4C == NULL) {
        obj = func_80043510_44110(6, D_80105500_3288C0_name_4C);
        func_80043DAC_449AC(obj);
        D_8010567C_328A3C_name_4C = obj;
        obj->flags |= 2;
        func_800B3170_B3D70(&obj->coords, &GetSpaceData(20)->coords);
        func_800442DC_44EDC(D_8010567C_328A3C_name_4C);
    }
}

void func_80102B68_325F28_name_4C(void) {
    D_8010567C_328A3C_name_4C = 0;
    func_80102AEC_325EAC_name_4C();
}

void func_80102B88_325F48_name_4C(void) {
    func_8005734C_57F4C(-1, 2, 8);
}

void func_80102BAC_325F6C_name_4C(void) {
    func_8005734C_57F4C(-1, 0, 1);
}

void func_80102BD0_325F90_name_4C(void) {
    while (func_80053998_54598() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    HuPrcSleep(3);
}

void func_80102C14_325FD4_name_4C(void) {
}

void func_80102C1C_325FDC_name_4C(void) {
    UnkEA790Struct *win;
    s32 sel;
    s32 i;
    s32 count;

    func_8005DD68_5E968(-1, -1, 2);
    func_80102BD0_325F90_name_4C();
    win = func_80041A74_42674(-1, D_8010552C_3288EC_name_4C);
    func_800417EC_423EC(win, -1, 0);
    if (func_8005DCA0_5E8A0(-1)) {
        count = D_80105534_3288F4_name_4C[D_800F8CE4_F98E4.data[0]++];
        for (i = 0; i < count; i++) {
            func_80041610_42210(win, -2);
        }
        func_80041610_42210(win, -4);
    }
    sel = func_800418D8_424D8(win);
    func_8004108C_41C8C(win);
    func_80102C14_325FD4_name_4C();
    if (sel == 0) {
        func_8005734C_57F4C(-1, 2, 0);
    } else {
        func_8005734C_57F4C(-1, 1, 0);
    }
    omDelPrcObj(NULL);
}

void func_80102D2C_3260EC_name_4C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        BoardPlayerGet(i)->flags |= 1;
    }
}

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

W10SprWork *func_80102DE8_3261A8_name_4C(s16 index, s16 x, s16 y) {
    W10SprWork *work = HuMemMemoryAllocTemp(sizeof(W10SprWork));
    void *data;

    work->grpId = SprCreate(3, 0);
    data = DataRead(0xA0026);
    work->sprId[0] = SprAnimRead(data);
    SprAnimSet(work->grpId, 0, work->sprId[0], 0);
    SprPrioSet(work->grpId, 0, 11);
    SprAttrSet(work->grpId, 0, 0x1000);
    SprPosSet(work->grpId, 0, x + 5, y);
    DataClose(data);
    data = DataRead(0xA0027);
    work->sprId[1] = SprAnimRead(data);
    SprAnimSet(work->grpId, 1, work->sprId[1], 0);
    SprPrioSet(work->grpId, 1, 11);
    SprAttrSet(work->grpId, 1, 0x1000);
    SprPosSet(work->grpId, 1, x + 5, y);
    func_80082488_83088(work->grpId, 1, 0xFF);
    func_80082450_83050(work->grpId, 1, 0xFF, 0xD3, 0x4F);
    DataClose(data);
    data = DataRead(D_8010556C_32892C_name_4C[index]);
    work->sprId[2] = SprAnimRead(data);
    SprAnimSet(work->grpId, 2, work->sprId[2], 0);
    SprPrioSet(work->grpId, 2, 10);
    SprAttrSet(work->grpId, 2, 0x1000);
    SprPosSet(work->grpId, 2, x, y);
    DataClose(data);
    return work;
}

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

void func_80103150_326510_name_4C(void) {
    D_80105684_328A44_name_4C = -1;
    func_80063C40_64840(0, 1);
    func_80063C40_64840(1, 1);
    func_80063C40_64840(2, 1);
    func_80063C40_64840(3, 1);
    InitFadeIn(2, 16);
    func_8008F624_90224(255, 255, 255);
    while (func_8008F618_90218() != 0) {
        HuPrcVSleep();
    }
    func_80051500_52100();
    while (TRUE) {
        if (D_80105684_328A44_name_4C < 0) {
            func_80053620_54220(&BoardPlayerGet(-1)->player_obj->coords);
        } else {
            func_80053620_54220(&GetSpaceData(D_80105684_328A44_name_4C)->coords);
        }
        HuPrcVSleep();
    }
}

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

void func_801032A8_326668_name_4C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        GW_PLAYER *player = BoardPlayerGet(i);

        player->player_space_color = 0;
        player->flags &= ~2;
    }
}

void func_801032F0_3266B0_name_4C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_80060034_60C34(i, BoardPlayerGet(i)->player_space_color);
    }
}

void func_80103334_3266F4_name_4C(void) {
    GW_PLAYER *player;
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    if (++system->current_player_index >= 4) {
        system->current_player_index = 0;
    }
    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        func_80056728_57328(i);
        func_80044494_45094(player->player_obj, -1, 2);
        func_80063C40_64840(i, 1);
    }
    func_80052E68_53A68(1.0f);
}

void func_801033DC_32679C_name_4C(Vec *arg0) {
    func_800670BC_67CBC(arg0);
}

void func_801033F8_3267B8_name_4C(void) {
    Process *temp_s0;

    temp_s0 = HuPrcCurrentGet();
    HuPrcChildLink(temp_s0, func_800500CC_50CCC(GwSystem.current_player_index));
    HuPrcChildWatch();
}

void func_8010343C_3267FC_name_4C(s16 arg0) {
    GW_SYSTEM *system = &GwSystem;
    Process *self;
    Process *child;

    func_80047DB0_489B0(system->current_player_index, arg0);
    self = HuPrcCurrentGet();
    HuPrcChildLink(self, func_80052F70_53B70(1.3f));
    child = func_80048800_49400(system->current_player_index);
    HuPrcChildWatch();
    HuPrcChildLink(self, child);
    HuPrcChildWatch();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4C_name/325BC0", func_801034C8_326888_name_4C);

void func_801037E4_326BA4_name_4C(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = BoardPlayerGet(-1);
    SpaceData *space = GetSpaceData(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index));

    func_80056884_57484(-1, space->space_type);
    func_80060034_60C34(system->current_player_index, player->player_space_color);
    switch (space->space_type) {
        case 1:
            func_8004CA34_4D634(system->current_player_index, 3);
            func_800614B4_620B4(system->current_player_index, 3);
            func_8007959C_7A19C(0x316);
            HuPrcSleep(30);
            break;
        case 2:
            func_8004CA34_4D634(system->current_player_index, -3);
            func_800614B4_620B4(system->current_player_index, -3);
            func_8007959C_7A19C(0x317);
            HuPrcSleep(30);
            break;
    }
}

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

void func_80103A48_326E08_name_4C(UnkMBGuideData *arg0, s16 arg1) {
    s32 i;
    Object *obj;
    s16 step;
    s16 pos = arg0->spriteGroup;

    obj = arg0->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.5f;
    func_80044494_45094(arg0->obj, 0, 0);
    step = (arg1 - pos) / 14;

    for (i = 0; i < 14; i++) {
        pos = arg0->spriteGroup;
        func_800505C4_511C4(arg0, pos + step, 8);
        HuPrcVSleep();
    }
    func_800505C4_511C4(arg0, arg1, 8);
    while (func_800445B8_451B8(arg0->obj) == 0) {
        HuPrcVSleep();
    }
    func_80044494_45094(arg0->obj, -1, 2);
}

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

void func_80104CC4_328084_name_4C(W10Window *win) {
    GW_SYSTEM *system = &GwSystem;
    Process *self = HuPrcCurrentGet();
    Process *child;

    HuPrcChildLink(self, func_80052F70_53B70(1.6f));
    child = func_80049408_4A008(system->current_player_index);
    func_8004947C_4A07C();
    HuPrcChildWatch();
    func_80103C90_327050_name_4C(1);
    func_801038C8_326C88_name_4C(win, 0x62F);
    func_80103C90_327050_name_4C(-2);
    func_8004948C_4A08C();
    while (!func_80049470_4A070()) {
        HuPrcVSleep();
    }
    HuPrcChildLink(self, child);
    HuPrcChildWatch();
    func_801038C8_326C88_name_4C(win, 0x630);
    child = func_80049028_49C28(system->current_player_index);
    func_8004947C_4A07C();
    func_8004948C_4A08C();
    while (!func_80049470_4A070()) {
        HuPrcVSleep();
    }
    func_80103930_326CF0_name_4C(win, 0x631);
    func_8004948C_4A08C();
    HuPrcChildLink(self, child);
    HuPrcChildWatch();
    func_8010396C_326D2C_name_4C((W10WindowArgs *)win);
    func_80103C90_327050_name_4C(-2);
    HuPrcChildLink(self, func_80052F70_53B70(1.3f));
    HuPrcChildWatch();
    HuPrcSleep(1);
}

s16 func_80104E50_328210_name_4C(s32 player) {
    UnkBoard8 *back;
    UnkBoard8 *frame;
    void *data;
    s16 size[2];
    s16 win;
    s16 choice;

    func_800794F0_7A0F0(0x60);
    back = func_8005E688_5F288(1, 0);
    data = DataRead(0xA00D6);
    back->model[0] = SprAnimRead(data);
    SprAnimSet(back->spriteGroup, 0, back->model[0], 0);
    SprPrioSet(back->spriteGroup, 0, 9);
    SprAttrSet(back->spriteGroup, 0, 0x1000);
    SprPosSet(back->spriteGroup, 0, 0xA0, 0x78);
    SprScaleSet(back->spriteGroup, 0, 40.0f, 30.0f);
    func_800824B4_830B4(back->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    frame = func_8005E688_5F288(2, 0);
    data = DataRead(0xA01E0);
    frame->model[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(frame->spriteGroup, 0, frame->model[0], 0);
    SprPrioSet(frame->spriteGroup, 0, 8);
    SprAttrSet(frame->spriteGroup, 0, 0x1000);
    SprPosSet(frame->spriteGroup, 0, 0x9E, 0x78);
    func_80082450_83050(frame->spriteGroup, 0, 0x0, 0x0, 0xFF);
    data = DataRead(0xA01E1);
    frame->model[1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(frame->spriteGroup, 1, frame->model[1], 0);
    SprPrioSet(frame->spriteGroup, 1, 7);
    SprAttrSet(frame->spriteGroup, 1, 0x1000);
    SprPosSet(frame->spriteGroup, 1, 0x9E, 0x78);
    func_8008DACC_8E6CC(1, size, 0x649);
    win = func_800888A8_894A8(0x49, 0x4B, size[0], size[1], 0, 2);
    func_80089A7C_8A67C(win, 5);
    func_80089B2C_8A72C(win, 0);
    func_8008D88C_8E48C(win);
    func_800890CC_89CCC(win, 0x649, -1, -1);
    func_80089A48_8A648(win, 0);
    while (func_8008BA30_8C630(win) != 0) {
        HuPrcVSleep();
    }
    func_8008D59C_8E19C(win, 1 << player);
    choice = func_8008BB48_8C748(win, 0, 0);
    func_8008CCA8_8D8A8(win);
    func_800794F0_7A0F0(0x7F);
    func_8005E6E4_5F2E4(back);
    func_8005E6E4_5F2E4(frame);
    return choice == 1;
}

void func_80105164_328524_name_4C(void) {
    Vec2f pos;
    s32 turn;
    s32 i;

    while (1) {
        HuPrcVSleep();
        if (func_8008F618_90218() != 0 || D_800F8C56_F9856 == 3) {
            continue;
        }
        turn = GetCurrentPlayerIndex();
        for (i = 0; i < 4; i++) {
            if (!(D_800F6098_F6C98[i] & 0x1000) || D_801055BC_32897C_name_4C == 0) {
                continue;
            }
            func_80049498_4A098(turn);
            func_800537A0_543A0(&pos);
            func_800536E4_542E4(&pos);
            D_800F851A_F911A = 1;
            func_80078EC8_79AC8();
            D_800FDC9C_FE89C = 1;
            if (func_80104E50_328210_name_4C(i)) {
                func_800794A8_7A0A8(90);
                InitFadeOut(0, 16);
                HuPrcSleep(17);
                func_80063178_63D78();
                func_80062CC0_638C0();
                omOvlReturnEx(1);
                omOvlKill();
                HuPrcVSleep();
            }
            D_800FDC9C_FE89C = 0;
            func_80078FF8_79BF8();
            D_800F851A_F911A = 0;
            func_800494FC_4A0FC(turn);
            break;
        }
    }
}

void func_801052CC_32868C_name_4C(void) {
    Vec dir;
    SpaceData *space;
    GW_PLAYER *player;
    s16 masu;
    s32 i;

    PlayMusic(5);
    func_80020070_20C70(2);
    omInitObjMan(0x50, 0x28);
    func_80079128_79D28();
    func_80026D28_27928(1);
    func_80026DAC_279AC(0, 0x78, 0x78, 0x78);
    func_80026DAC_279AC(1, 0x40, 0x40, 0x60);
    func_80026E00_27A00(1, -100.0f, 100.0f, 300.0f);
    func_80062E10_63A10(0x3B, 0x50, 0, 0);
    space = GetSpaceData(0x1C);
    func_80056658_57258(&space->coords, &GetSpaceData(0x17)->coords, &dir);
    func_80054268_54E68(func_80042BE0_437E0(&dir) + 180.0f);
    for (i = 0; i < 4; i++) {
        BoardPlayerGet(i)->coins = 10;
    }
    func_8010298C_325D4C_name_4C();
    func_80102A44_325E04_name_4C();
    func_80102ACC_325E8C_name_4C();
    func_80102B68_325F28_name_4C();
    func_8005568C_5628C(D_8010554C_32890C_name_4C);
    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        masu = func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index);
        func_8005660C_5720C(i, masu);
        func_80056728_57328(i);
    }
    func_800514F0_520F0();
    func_80053608_54208(1.0f);
    func_80053980_54580(-1.0f);
    func_80053620_54220(&BoardPlayerGet(-1)->player_obj->coords);
    omAddPrcObj(func_80103C9C_32705C_name_4C, 0xEFFF, 0, 0);
    omAddPrcObj(func_80103150_326510_name_4C, 0x1005, 0, 0);
    omPrcSetStatBit(omAddPrcObj(func_80105164_328524_name_4C, 0x1005, 0, 0), 0x80);
}
