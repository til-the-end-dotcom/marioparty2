#include "common.h"
#include "game/board.h"

void func_801028DC_32539C_name_4B(void);
void func_80102C6C_32572C_name_4B(s16 index);

extern Object *D_80103108_325BC8_name_4B;
extern Object *D_80103110_325BD0_name_4B[];

void func_801029BC_32547C_name_4B(void);
void func_80102A2C_3254EC_name_4B(void);
void func_80102D64_325824_name_4B(void);

extern event_table_entry D_801030C4_325B84_name_4B;
extern Object *D_80103100_325BC0_name_4B;
extern Object *D_80103104_325BC4_name_4B;
extern s16 D_80103050_325B10_name_4B[];
extern f32 D_80103058_325B18_name_4B[];
extern f32 D_80103064_325B24_name_4B[];
extern s16 D_80103070_325B30_name_4B[];
void func_8004655C_4715C(s32 playerNo);
s32 func_80046D2C_4792C(s32 playerNo);
void func_80056168_56D68(void);
void func_80056368_56F68(s16 window, u32 mesId, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80056C30_57830(s16 playerNo, s32 time, s16 space);
s32 func_80059FD0_5ABD0(s32 playerNo);

void func_80102830_3252F0_name_4B(void) {
    GwSystem.current_board_index = 6;
    _SetFlag(13);
    omInitObjMan(10, 0);
    omOvlGotoEx(0x3D, 0, 0x192);
}

void func_80102874_325334_name_4B(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_800572E0_57EE0(1, 0, 0);
    func_800572E0_57EE0(2, 0, 0);
    func_800572E0_57EE0(3, 0, 0);
    omOvlReturnEx(1);
}

void func_801028DC_32539C_name_4B(void) {
    omInitObjMan(160, 80);
    func_80026DAC_279AC(1, 100, 100, 100);
    func_80026DAC_279AC(2, 200, 200, 200);
    func_80062E10_63A10(43, 70, 45, 0);
    func_801029BC_32547C_name_4B();
    func_80102A2C_3254EC_name_4B();
    func_80102D64_325824_name_4B();
}

void func_80102950_325410_name_4B(void) {
    PlayMusic(0x36);
    func_80020070_20C70(2);
    func_801028DC_32539C_name_4B();
    func_8005568C_5628C(&D_801030C4_325B84_name_4B);
    func_80066C34_67834(0);
}

void func_80102990_325450_name_4B(void) {
    func_80020070_20C70(1U);
    func_801028DC_32539C_name_4B();
    func_80066C34_67834(1U);
}

void func_801029BC_32547C_name_4B(void) {
    Object *obj = func_80043510_44110(0xA7, NULL);

    func_80043DAC_449AC(obj);
    D_80103100_325BC0_name_4B = obj;
    obj->flags |= 2;
    func_800B3170_B3D70(&obj->coords, &GetSpaceData(0x17)->coords);
    func_80041AEC_426EC(6, obj, 0, 0);
}

void func_80102A2C_3254EC_name_4B(void) {
    Object *obj = func_80043510_44110(0xA5, NULL);

    func_800298A4_2A4A4(obj->omObj1->model[0], 0x80000, 0x80000);
    func_80029A8C_2A68C(obj->omObj1->model[0]);
    func_80043DAC_449AC(obj);
    D_80103104_325BC4_name_4B = obj;
    obj->flags |= 2;
}

void func_80102A9C_32555C_name_4B(void) {
    Vec dir;
    Object *obj = HuPrcCurrentGet()->user_data;

    while (TRUE) {
        func_80056658_57258(&obj->coords, &BoardPlayerGet(-1)->player_obj->coords, &dir);
        func_80056B78_57778(&obj->rot, &dir, &obj->rot, 6);
        HuPrcSleep(7);
    }
}

void func_80102B0C_3255CC_name_4B(void) {
    Vec dir;
    Object *obj;
    s32 timer;
    s32 mode;

    timer = 0;
    obj = HuPrcCurrentGet()->user_data;
    while (TRUE) {
        if (timer == 0) {
            mode = (u8)(rand8() % 3);
            timer = (u8)(rand8() % 30) + D_80103050_325B10_name_4B[mode];
            obj->velocity.y = D_80103058_325B18_name_4B[mode] / 10.0f;
            obj->velocity.z = D_80103064_325B24_name_4B[mode] / 10.0f;
        }
        timer--;
        func_80056658_57258(&obj->coords, &BoardPlayerGet(-1)->player_obj->coords, &dir);
        func_80056B78_57778(&obj->rot, &dir, &obj->rot, 6);
        HuPrcSleep(7);
    }
}

void func_80102C6C_32572C_name_4B(s16 index) {
    Object *obj;

    if (D_80103110_325BD0_name_4B[index] == NULL) {
        if (D_80103108_325BC8_name_4B == NULL) {
            obj = func_80043510_44110(0xA6, NULL);
            func_80043DAC_449AC(obj);
            D_80103108_325BC8_name_4B = obj;
        } else {
            obj = func_80043F7C_44B7C(D_80103108_325BC8_name_4B);
        }
        D_80103110_325BD0_name_4B[index] = obj;
        obj->flags |= 2;
        func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80103070_325B30_name_4B[index])->coords);
        omAddPrcObj((index & 1) ? func_80102B0C_3255CC_name_4B : func_80102A9C_32555C_name_4B, 0x4800, 0, 0)->user_data = obj;
    }
}

void func_80102D64_325824_name_4B(void) {
    s32 i;

    D_80103108_325BC8_name_4B = NULL;
    for (i = 0; i < 9; i++) {
        D_80103110_325BD0_name_4B[i] = 0;
        func_80102C6C_32572C_name_4B(i);
    }
}

void func_80102DC4_325884_name_4B(void) {
    func_8005734C_57F4C(-1, 1, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_name/3252C0", func_80102DE8_3258A8_name_4B);

void func_80102FC8_325A88_name_4B(void) {
    BoardPlayerGet(-1)->player_obj->flags |= 1;
}

void func_80102FF4_325AB4_name_4B(void) {
    BoardPlayerGet(-1)->player_obj->flags &= ~1;
}
