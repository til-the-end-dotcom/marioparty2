#include "common.h"

extern Object *D_80103880_3616F0_name_54;
extern s16 D_80103888_3616F8_name_54;
extern s16 D_8010388A_3616FA_name_54;
extern s16 D_8010388E_3616FE_name_54;
extern s32 D_8010388C_3616FC_name_54;
extern s16 D_800F64B0_F70B0;
extern u8 D_01164160[];

void func_80103430_3612A0_name_54(omObjData *);
void func_801036A8_361518_name_54(void);
void func_801037A8_361618_name_54(void);
s16 func_80079428_7A028(s16);
void func_80102ACC_36093C_name_54(void);
void func_801034C8_361338_name_54(void);
void func_8005321C_53E1C(f32, f32);
void func_801036EC_36155C_name_54(void);
void func_80103474_3612E4_name_54(omObjData *obj);
void func_8004430C_44F0C(Object *);

#include "game/board.h"
#define OBJ_MODEL_MTX(obj) ((f32 (*)[4])D_800FC834_FD434[(obj)->omObj1->model[0]].mtx)
extern GW_PLAYER *D_80103884_3616F4_name_54;
extern s16 D_801037D0_361640_name_54;
extern s16 D_801037D2_361642_name_54;
extern s16 D_801037D4_361644_name_54;
extern s16 D_801037D6_361646_name_54;
extern f32 D_801037D8_361648_name_54;
void func_8005DDEC_5E9EC(s32 playerNo, s16 arg1, s16 arg2, s16 arg3, u16 arg4);
void func_800B3870_B4470(f32 m[4][4], f32 angle);
void func_8005E154_5ED54(s16 playerNo);
omObjData *func_80058B58_59758(s32 target, Vec *pos, s32 time, Vec *rot);
omObjData *func_80058F18_59B18(s32 player, Vec *target, s32 time, Object *model);
void func_80055F60_56B60(s16 arg0, s32 arg1, s32 arg2);

void func_80102800_360670_name_54(void) {
    D_8010388C_3616FC_name_54 = GwSystem.current_player_index;
    omInitObjMan(80, 80);
    func_801036EC_36155C_name_54();
    func_801034C8_361338_name_54();
    func_80088640_89240();
    omAddPrcObj(func_80102ACC_36093C_name_54, 0x300, 0x4000, 0);
    omAddObj(0x1000, 0, 0, -1, func_80103474_3612E4_name_54);
    D_800F64B0_F70B0 = func_80079428_7A028(0x5E);
    func_8007959C_7A19C(0x367);
    func_8008F624_90224(255, 255, 255);
    InitFadeIn(0, 16);
}

void func_801028B4_360724_name_54(omObjData *obj) {
    f32 x;
    f32 y;

    if (D_801037D0_361640_name_54 == 1) {
        x = 1.0f - func_800B83C0_B8FC0(obj->scale.x) / 5.0f;
        y = 1.0f - func_800B83C0_B8FC0(obj->scale.x) / 5.0f;
        func_800B3160_B3D60(&D_80103880_3616F0_name_54->scale, x, y, 1.0f - func_800B83C0_B8FC0(obj->scale.x) / 5.0f);
        obj->scale.x += 40.0f;
    } else if (D_801037D0_361640_name_54 == 0) {
        func_800B3160_B3D60(&D_80103880_3616F0_name_54->scale, 1.0f, 1.0f, 1.0f);
    }
    if (D_801037D6_361646_name_54 != 0) {
        D_80103880_3616F0_name_54->velocity.x = func_800B83C0_B8FC0(obj->rot.y) * 30.0f;
        obj->rot.y += 2.0f;
        if (obj->rot.y >= 360.0f) {
            obj->rot.y -= 360.0f;
        }
    }
    if (D_801037D2_361642_name_54 != 0) {
        D_80103884_3616F4_name_54->player_obj->velocity.x = D_801037D8_361648_name_54 * D_80103880_3616F0_name_54->scale.x + D_80103880_3616F0_name_54->velocity.x;
        func_800B3170_B3D70(&D_80103884_3616F4_name_54->player_obj->coords, &D_80103880_3616F0_name_54->coords);
        func_800B3170_B3D70(&D_80103884_3616F4_name_54->player_obj->scale, &D_80103880_3616F0_name_54->scale);
    }
    if (D_801037D4_361644_name_54 != 0) {
        D_80103884_3616F4_name_54->player_obj->rot.x = D_80103880_3616F0_name_54->rot.x;
        D_80103884_3616F4_name_54->player_obj->rot.z = D_80103880_3616F0_name_54->rot.z;
    }
}

void func_80102ACC_36093C_name_54(void) {
    f32 speed;
    f32 angle;
    f32 scale;
    s32 i;

    HuPrcSleep(16);
    HuPrcSleep(30);
    func_8005DDEC_5E9EC(D_8010388C_3616FC_name_54, -1, 0, 10, 2);
    HuPrcSleep(15);
    D_801037D0_361640_name_54 = 0;
    func_80055E90_56A90(0x1E9);
    D_801037D6_361646_name_54 = 0;
    speed = 20.0f;
    while (D_80103880_3616F0_name_54->velocity.x < 1000.0f) {
        D_80103880_3616F0_name_54->velocity.x = speed + D_80103880_3616F0_name_54->velocity.x;
        speed += 5.0f;
        HuPrcVSleep();
    }
    func_800B3160_B3D60(&D_80103880_3616F0_name_54->coords, -1600.0f, -100.0f, 1600.0f);
    D_801037D6_361646_name_54 = 1;
    func_800B3870_B4470(OBJ_MODEL_MTX(D_80103880_3616F0_name_54), 0.0f);
    D_80103880_3616F0_name_54->rot.x = func_800B83C0_B8FC0(45.0f);
    D_80103880_3616F0_name_54->rot.z = func_800B7890_B8490(45.0f);
    speed = 50.0f;
    while (D_80103880_3616F0_name_54->coords.x < 0.0f) {
        D_80103880_3616F0_name_54->coords.x += speed * 2.0f;
        D_80103880_3616F0_name_54->coords.z += speed * 2.0f;
        speed -= 1.6f;
        if (speed <= 5.0f) {
            speed = 5.0f;
        }
        HuPrcVSleep();
    }
    func_8005DD68_5E968(D_8010388C_3616FC_name_54, 2, 0);
    {
        Vec pos = { 0.0f, -30.0f, 3200.0f };
        Vec rot = { 0.0f, 0.0f, 0.0f };

        func_80058B58_59758(D_8010388C_3616FC_name_54, &pos, 20, &rot);
    }
    D_80103884_3616F4_name_54->player_obj->velocity.y = 30.0f;
    D_80103884_3616F4_name_54->player_obj->velocity.z = -2.5f;
    HuPrcSleep(20);
    D_80103884_3616F4_name_54->player_obj->velocity.y = D_80103884_3616F4_name_54->player_obj->velocity.z = angle = 0.0f;
    D_801037D8_361648_name_54 = D_80103884_3616F4_name_54->player_obj->coords.y - D_80103880_3616F0_name_54->coords.y - 10.0f;
    D_801037D2_361642_name_54 = 1;
    D_801037D4_361644_name_54 = 1;
    func_8005DD68_5E968(D_8010388C_3616FC_name_54, -1, 2);
    {
        Vec pos = { 500.0f, 0.0f, 4000.0f };

        func_80058F18_59B18(D_8010388C_3616FC_name_54, &pos, 5, NULL);
    }
    HuPrcSleep(5);
    func_80055F60_56B60(-1, 0x1EA, 40);
    {
        Vec pos = { 200.0f, 200.0f, 5000.0f };
        Vec rot = { 0.0f, 0.0f, -200.0f };

        func_80058F18_59B18(0, &pos, 30, D_80103880_3616F0_name_54);
        func_80058B58_59758((s32)D_80103880_3616F0_name_54, &pos, 30, &rot);
    }
    for (i = 0; i < 30; i++) {
        func_800B3870_B4470(OBJ_MODEL_MTX(D_80103880_3616F0_name_54), angle);
        func_800B3870_B4470(OBJ_MODEL_MTX(D_80103884_3616F4_name_54->player_obj), angle);
        angle -= 2.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    D_801037D0_361640_name_54 = -1;
    for (i = 256; i >= 0; i -= 8) {
        func_80082488_83088(D_80103888_3616F8_name_54, 0, i);
        HuPrcVSleep();
    }
    func_80082488_83088(D_80103888_3616F8_name_54, 0, 0);
    func_8007959C_7A19C(0x361);
    {
        Vec look = { 300.0f, -100.0f, 3201.0f };
        Vec start = { -200.0f, 0.0f, 3200.0f };
        Vec pos = { 0.0f, -100.0f, 3200.0f };
        Vec rot = { -300.0f, 0.0f, 0.0f };

        func_800B3170_B3D70(&D_80103880_3616F0_name_54->coords, &start);
        func_800B3160_B3D60(&D_80103880_3616F0_name_54->scale, 0.1f, 0.1f, 0.1f);
        func_800B3870_B4470(OBJ_MODEL_MTX(D_80103880_3616F0_name_54), 0.0f);
        func_800B3870_B4470(OBJ_MODEL_MTX(D_80103884_3616F4_name_54->player_obj), 0.0f);
        D_80103880_3616F0_name_54->rot.x = func_800B83C0_B8FC0(-90.0f);
        D_80103880_3616F0_name_54->rot.z = func_800B7890_B8490(-90.0f);
        func_80058F18_59B18(0, &look, 60, D_80103880_3616F0_name_54);
        func_80058B58_59758((s32)D_80103880_3616F0_name_54, &pos, 60, &rot);
    }
    scale = 0.05f;
    for (i = 0; i < 60; i++) {
        func_800B3160_B3D60(&D_80103880_3616F0_name_54->scale, scale, scale, scale);
        scale += 0.017;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        HuPrcVSleep();
    }
    func_800B3160_B3D60(&D_80103880_3616F0_name_54->scale, 1.0f, 1.0f, 1.0f);
    D_801037D4_361644_name_54 = 0;
    {
        Vec dir;

        func_8005670C_5730C(&dir);
        func_80056B78_57778(&D_80103884_3616F4_name_54->player_obj->rot, &dir, &D_80103884_3616F4_name_54->player_obj->rot, 10);
        HuPrcSleep(10);
        func_8005DD68_5E968(D_8010388C_3616FC_name_54, 5, 0);
        func_80079718_7A318(0x103, gPlayers[D_8010388C_3616FC_name_54].character);
        HuPrcSleep(50);
        func_8005DD68_5E968(D_8010388C_3616FC_name_54, -1, 2);
        dir.x = 1.0f;
        dir.z = 0.0f;
        func_80056B78_57778(&D_80103884_3616F4_name_54->player_obj->rot, &dir, &D_80103884_3616F4_name_54->player_obj->rot, 10);
    }
    HuPrcSleep(10);
    D_801037D4_361644_name_54 = 1;
    func_8007959C_7A19C(0x362);
    {
        Vec look = { 0.0f, -100.0f, 3199.0f };
        Vec pos = { 200.0f, 0.0f, 3200.0f };
        Vec rot = { 300.0f, 0.0f, 0.0f };

        func_80058F18_59B18(0, &look, 60, D_80103880_3616F0_name_54);
        func_80058B58_59758((s32)D_80103880_3616F0_name_54, &pos, 60, &rot);
    }
    scale = 1.0f;
    for (i = 0; i < 60; i++) {
        func_800B3160_B3D60(&D_80103880_3616F0_name_54->scale, scale, scale, scale);
        scale -= 0.017;
        if (scale < 0.1f) {
            break;
        }
        HuPrcVSleep();
    }
    func_800B3160_B3D60(&D_80103880_3616F0_name_54->scale, 0.0f, 0.0f, 0.0f);
    D_801011FC_101DFC = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_80103430_3612A0_name_54(omObjData *arg0) {
    if (func_8008F618_90218() == 0) {
        func_801037A8_361618_name_54();
        func_801036A8_361518_name_54();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80103474_3612E4_name_54(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_8008F624_90224(255, 255, 255);
        InitFadeOut(0, 20);
        obj->func = func_80103430_3612A0_name_54;
    }
}

void func_801034C8_361338_name_54(void) {
    void *data;
    omObjData *obj;

    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    D_80103888_3616F8_name_54 = SprCreate(1, 5);
    data = DataRead(0xA0189);
    D_8010388A_3616FA_name_54 = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_80103888_3616F8_name_54, 0, D_8010388A_3616FA_name_54, 0);
    SprPrioSet(D_80103888_3616F8_name_54, 0, 10);
    func_8008225C_82E5C(D_80103888_3616F8_name_54, 0, 1);
    SprAttrSet(D_80103888_3616F8_name_54, 0, 0x5000);
    SprPosSet(D_80103888_3616F8_name_54, 0, 160, 120);
    SprScaleSet(D_80103888_3616F8_name_54, 0, 20.0f, 20.0f);
    func_8005E154_5ED54(D_8010388C_3616FC_name_54);
    func_8005DD68_5E968(D_8010388C_3616FC_name_54, 4, 2);
    D_80103884_3616F4_name_54 = BoardPlayerGet(D_8010388C_3616FC_name_54);
    func_800B3160_B3D60(&D_80103884_3616F4_name_54->player_obj->coords, 150.0f, -100.0f, 3000.0f);
    D_80103884_3616F4_name_54->player_obj->flags |= 1;
    D_80103880_3616F0_name_54 = func_80043510_44110(114, NULL);
    func_800B3160_B3D60(&D_80103880_3616F0_name_54->coords, -150.0f, -50.0f, 3000.0f);
    func_800B3870_B4470(OBJ_MODEL_MTX(D_80103880_3616F0_name_54), -60.0f);
    obj = omAddObj(0x1000, 0, 0, -1, func_801028B4_360724_name_54);
    obj->rot.y = 0.0f;
    obj->scale.x = 0.0f;
}

void func_801036A8_361518_name_54(void) {
    func_8004430C_44F0C(D_80103880_3616F0_name_54);
    func_8005E260_5EE60(D_8010388E_3616FE_name_54);
    SprAnimKill(D_8010388A_3616FA_name_54);
    SprKill(D_80103888_3616F8_name_54);
}

void func_801036EC_36155C_name_54(void) {
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_80050E00_51A00(0);
    func_8005321C_53E1C(200.0f, 3000.0f);
}

void func_801037A8_361618_name_54(void) {
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
}
