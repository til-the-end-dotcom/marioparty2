#include "common.h"
#include "types.h"

typedef struct BoardResultSprSlot {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 group;
} BoardResultSprSlot;

void func_80102EDC_3594BC_name_52(void);
void func_80103338_359918_name_52(void);
void func_80105C24_35C204_name_52(void);
void func_800537F8_543F8(Vec *, Vec2f *);

extern Vec D_80106B78_35D158_name_52;
extern omObjData *D_801067FC_35CDDC_name_52[];
extern BoardResultSprSlot D_80106B60_35D140_name_52[];
extern s16 D_80106B72_35D152_name_52;
extern s32 D_80106B70_35D150_name_52;
typedef struct ObjBobArgs {
    /* 0x00 */ Object *obj;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 amplitude;
    /* 0x0C */ f32 base;
} ObjBobArgs;
extern u8 D_01164160[];

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80102800_358DE0_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_801028C4_358EA4_name_52);

void func_80102978_358F58_name_52(void) {
    func_8006AE14_6BA14(&D_80106B78_35D158_name_52);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AA0_35D080_name_52);

void func_80102998_358F78_name_52(omObjData *obj) {
    f32 s;
    s32 i;
    BoardResultSprSlot *slot;

    s = sinf(obj->rot.x * 0.017453292519943295) * 0.3f + 1.0;
    for (i = 0; i < obj->work[1]; i++) {
        slot = D_80106B60_35D140_name_52;
        SprScaleSet(slot[obj->work[0]].group, i, s, s);
    }
    obj->rot.x += 30.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

void func_80102AA0_359080_name_52(void) {
    s32 d[3];
    Vec pos;
    Vec2f scr;
    void *data;
    s32 i;
    s32 j;
    s32 n;
    s32 c;

    data = DataRead(0xA00D5);
    D_80106B70_35D150_name_52 = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        *(s32 *)&(D_80106B60_35D140_name_52 + i)[0] = SprCreate(3, 5);
        c = gPlayers[i].coins;
        if (c >= 100) {
            n = 3;
            d[0] = c / 100;
            c -= d[0] * 100;
            d[1] = c / 10;
            c -= d[1] * 10;
            d[2] = c;
        } else if (c >= 10) {
            n = 2;
            c %= 100;
            d[0] = c / 10;
            c -= d[0] * 10;
            d[1] = c;
        } else {
            n = 1;
            d[0] = c;
        }
        for (j = 0; j < n; j++) {
            SprAnimSet((D_80106B60_35D140_name_52 + i)[0].group, j, D_80106B72_35D152_name_52, 0);
            func_8008225C_82E5C((D_80106B60_35D140_name_52 + i)[0].group, j, 1);
            func_800822A8_82EA8((D_80106B60_35D140_name_52 + i)[0].group, j, d[j], 0);
            SprPrioSet((D_80106B60_35D140_name_52 + i)[0].group, j, 0x4790);
            SprAttrSet((D_80106B60_35D140_name_52 + i)[0].group, j, 0x1000);
            func_80082450_83050((D_80106B60_35D140_name_52 + i)[0].group, j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = gPlayers[i].player_obj->coords.x;
                pos.y = gPlayers[i].player_obj->coords.y + 300.0f;
                pos.z = gPlayers[i].player_obj->coords.z;
                func_800537F8_543F8(&pos, &scr);
                SprPosSet((D_80106B60_35D140_name_52 + i)[0].group, 0, scr.x - (n - 1) * 7, scr.y);
            } else {
                SprPosSet((D_80106B60_35D140_name_52 + i)[0].group, j, j * 14, 0);
            }
        }
        c = gPlayers[i].coins;
        for (j = 0; j < 4; j++) {
            if (j != i && c < gPlayers[j].coins) {
                c = gPlayers[j].coins;
            }
        }
        if (c == gPlayers[i].coins) {
            D_801067FC_35CDDC_name_52[i] = omAddObj(0x1000, 0, 0, -1, func_80102998_358F78_name_52);
            D_801067FC_35CDDC_name_52[i]->work[0] = i;
            D_801067FC_35CDDC_name_52[i]->work[1] = n;
            D_801067FC_35CDDC_name_52[i]->rot.x = 0.0f;
        }
    }
}

void func_80102EDC_3594BC_name_52(void) {
    s32 i = 0;
    omObjData **objs = D_801067FC_35CDDC_name_52;
    BoardResultSprSlot *slots = D_80106B60_35D140_name_52;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i].group);
    }
    SprAnimKill(D_80106B72_35D152_name_52);
    HuPrcVSleep();
}

void func_80102F78_359558_name_52(void) {
    s32 d[2];
    Vec pos;
    Vec2f scr;
    void *data;
    s32 i;
    s32 j;
    s32 n;
    s32 c;

    data = DataRead(0xA00D5);
    D_80106B70_35D150_name_52 = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        *(s32 *)&(D_80106B60_35D140_name_52 + i)[0] = SprCreate(2, 5);
        c = gPlayers[i].stars;
        if (c >= 10) {
            n = 2;
            c %= 100;
            d[0] = c / 10;
            c -= d[0] * 10;
            d[1] = c;
        } else {
            n = 1;
            d[0] = c;
        }
        for (j = 0; j < n; j++) {
            SprAnimSet((D_80106B60_35D140_name_52 + i)[0].group, j, D_80106B72_35D152_name_52, 0);
            func_8008225C_82E5C((D_80106B60_35D140_name_52 + i)[0].group, j, 1);
            func_800822A8_82EA8((D_80106B60_35D140_name_52 + i)[0].group, j, d[j], 0);
            SprPrioSet((D_80106B60_35D140_name_52 + i)[0].group, j, 0x4790);
            SprAttrSet((D_80106B60_35D140_name_52 + i)[0].group, j, 0x1000);
            func_80082450_83050((D_80106B60_35D140_name_52 + i)[0].group, j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = gPlayers[i].player_obj->coords.x;
                pos.y = gPlayers[i].player_obj->coords.y + 300.0f;
                pos.z = gPlayers[i].player_obj->coords.z;
                func_800537F8_543F8(&pos, &scr);
                SprPosSet((D_80106B60_35D140_name_52 + i)[0].group, 0, scr.x - (n - 1) * 7, scr.y);
            } else {
                SprPosSet((D_80106B60_35D140_name_52 + i)[0].group, j, j * 14, 0);
            }
        }
        c = gPlayers[i].stars;
        for (j = 0; j < 4; j++) {
            if (j != i && c < gPlayers[j].stars) {
                c = gPlayers[j].stars;
            }
        }
        if (c == gPlayers[i].stars) {
            D_801067FC_35CDDC_name_52[i] = omAddObj(0x1000, 0, 0, -1, func_80102998_358F78_name_52);
            D_801067FC_35CDDC_name_52[i]->work[0] = i;
            D_801067FC_35CDDC_name_52[i]->work[1] = n;
            D_801067FC_35CDDC_name_52[i]->rot.x = 0.0f;
        }
    }
}

void func_80103338_359918_name_52(void) {
    s32 i = 0;
    omObjData **objs = D_801067FC_35CDDC_name_52;
    BoardResultSprSlot *slots = D_80106B60_35D140_name_52;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i].group);
    }
    SprAnimKill(D_80106B72_35D152_name_52);
    HuPrcVSleep();
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AC8_35D0A8_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_801033D4_3599B4_name_52);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AD8_35D0B8_name_52);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AE8_35D0C8_name_52);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_52_name/358DE0", D_80106AF8_35D0D8_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80103814_359DF4_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105574_35BB54_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105640_35BC20_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105674_35BC54_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105A48_35C028_name_52);

void func_80105B8C_35C16C_name_52(void) {
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
}

void func_80105C24_35C204_name_52(void) {
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_80105C48_35C228_name_52);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_52_name/358DE0", func_8010604C_35C62C_name_52);

void func_8010670C_35CCEC_name_52(void) {
    Object *obj = HuPrcCurrentGet()->user_data;
    f32 angle = 180.0f;

    while (TRUE) {
        obj->scale.y += 4.0f;
        if (obj->scale.y >= 360.0f) {
            obj->scale.y -= 360.0f;
        }
        obj->rot.y = func_800B83C0_B8FC0(angle) * 10.0f + 230.0f;
        angle += 10.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();
    }
}
