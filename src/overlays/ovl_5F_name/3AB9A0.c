#include "common.h"
#include "game/data.h"
#include "game/malloc.h"
#include "game/hvq.h"
#include "game/board.h"

#define UNK_SIZE 4
typedef struct InstPoly {
    u8 count;
    char unk01[3];
    s16 idx[24];
} InstPoly;

typedef struct InstPos {
    s16 x;
    s16 y;
    s16 z;
} InstPos;

typedef struct {
    /* 0x00 */ f32 angle;
} UnkAngleWork;

typedef struct Unk800F95D4 {
    /* 0x000 */ char unk_000[0x33C];
    /* 0x33C */ s32 flags;
} Unk800F95D4;

typedef struct Unk800CAD94 {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 unk_01[7];
} Unk800CAD94;

typedef struct MenuSprites {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 unk_02[11];
    /* 0x18 */ s16 groups[46];
} MenuSprites;

typedef struct FollowWork {
    /* 0x00 */ Vec offset;
} FollowWork;

typedef struct PulseWork {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 speed;
} PulseWork;

typedef struct ConfettiWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 centerX;
    /* 0x14 */ f32 speedY;
    /* 0x18 */ f32 endY;
    /* 0x1C */ f32 angle;
    /* 0x20 */ f32 angleSpeed;
    /* 0x24 */ s32 model;
} ConfettiWork;

typedef struct EffectWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 model;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s32 unk_08;
} EffectWork;

extern s16 D_80114DC4_3BDF64_name_5F;
extern s16 D_80114F70_3BE110_name_5F;
extern s16 D_80114DC0_3BDF60_name_5F;
extern s16 D_80114DC2_3BDF62_name_5F;
extern s16 D_80114E4A_3BDFEA_name_5F;
extern void* D_80114E4C_3BDFEC_name_5F;
extern void* D_80114E50_3BDFF0_name_5F;
extern void* D_80114E54_3BDFF4_name_5F;
// "gamen"
extern OvlEntrypoint D_80113700_3BC8A0_name_5F;
extern s16 D_80114E2E_3BDFCE_name_5F[];
extern u16 D_80114F60_3BE100_name_5F;
extern s16 D_80114F72_3BE112_name_5F;
extern s16 D_80114F74_3BE114_name_5F;
extern s32 D_80114F50_3BE0F0_name_5F;
extern Unk800F95D4 D_800F95D4_FA1D4;
extern s32 D_800FC89C_FD49C[];
extern u16 D_800F9D24_FA924[];
extern MenuSprites D_80114E60_3BE000_name_5F[];
extern s16 D_80113B78_3BCD18_name_5F[][5][6];
extern s16 D_800CAFE4[];
extern f32 D_800BF7A8_C03A8;
extern f32 D_800BF7D4_C03D4;
extern u16 D_80114E10_3BDFB0_name_5F;
extern u16 D_80114E12_3BDFB2_name_5F;
extern u16 D_80114E14_3BDFB4_name_5F;
extern u16 D_80114E1A_3BDFBA_name_5F;
extern s16 D_80114E1C_3BDFBC_name_5F;
extern s16 D_80114E1E_3BDFBE_name_5F;
extern s16 D_80114E20_3BDFC0_name_5F;
extern s16 D_80114E28_3BDFC8_name_5F;
extern s16 D_80114E2A_3BDFCA_name_5F;
extern s16 D_80114E2C_3BDFCC_name_5F;
extern s16 D_80114E38_3BDFD8_name_5F;
extern s16 D_80114E46_3BDFE6_name_5F;
extern s16 D_80114E48_3BDFE8_name_5F;
extern s16 D_80114DC8_3BDF68_name_5F[];
extern s16 D_80114DCA_3BDF6A_name_5F;
extern s16 D_80114DCC_3BDF6C_name_5F;
extern s16 D_80114DD0_3BDF70_name_5F;
extern omObjData *D_80114DD8_3BDF78_name_5F[];
extern omObjData *D_80114DFC_3BDF9C_name_5F[];
extern s8 D_801139A7_3BCB47_name_5F[][8];
extern s8 D_801139AB_3BCB4B_name_5F[][8];
extern f32 D_80113978_3BCB18_name_5F;
extern u8 D_80102720_103320;
extern s8 D_80102708_103308;
extern Unk800CAD94 D_800CAD94[];
extern s16 D_80114E3C_3BDFDC_name_5F;
extern s16 D_80114E42_3BDFE2_name_5F[];

void func_80089544_8A144(s16 arg0, s16 arg1);
TextWindow *func_80089674_8A274(s16 arg0);
void func_801046A4_3AD844_name_5F(void);

void func_8001A6BC_1B2BC(u16 spriteId, s16 arg1);
void func_8001A91C_1B51C(u16 spriteId, f32 x, f32 y);
void func_8002BED4_2CAD4(s16 arg0, f32 du, f32 dv, u16 w, u16 h, s32 name, u8 reset);
void func_8002C628_2D228(s16, s16, const char *);
f32 func_8002D958_2E558(f32 angle);
s32 func_80078EA8_79AA8(void);
void func_80108170_3B1310_name_5F(void);
void func_80108458_3B15F8_name_5F(void);
void func_8010938C_3B252C_name_5F(s32 playerNo);
void func_801093D4_3B2574_name_5F(s32 playerNo);
void func_80109424_3B25C4_name_5F(s32 playerNo);
void func_8010946C_3B260C_name_5F(s32 playerNo);
void func_801094B4_3B2654_name_5F(s32 playerNo);
void func_801094F4_3B2694_name_5F(s32 playerNo, u8 motion);
void func_80104DA8_3ADF48_name_5F(s32 index, s32 kind, f32 x, f32 y, f32 z);
void func_801136C4_3BC864_name_5F(s16 game);
void func_80104E98_3AE038_name_5F(s32 arg0);
void func_80102A14_3ABBB4_name_5F(void);
void func_80102AF0_3ABC90_name_5F(void);
void func_801085A0_3B1740_name_5F(s32);
void func_80105B94_3AED34_name_5F(void);
void func_8010A2B0_3B3450_name_5F(void *ptr);
void func_80109988_3B2B28_name_5F(void *ptr);
void func_80109A04_3B2BA4_name_5F(void *ptr);
s16 func_80038398_38F98(HmfData *, const char *);
void func_80104490_3AD630_name_5F(omObjData *obj);

void func_80102830_3AB9D0_name_5F(void) {
    s32 temp_s0;
    s32 i;

    func_80102A14_3ABBB4_name_5F();
    if (GwSystem.unk_25 == 1) {
        func_801085A0_3B1740_name_5F(0);
        return;
    }
    switch (D_80114DC2_3BDF62_name_5F) {
    case 6:
    case 7:
        func_801085A0_3B1740_name_5F(0);
        return;
    }
    
    PlayMusic(0x16);
    omSetStatBit(omAddObj(0x7FDA, 0U, 0U, -1, func_80079E60_7AA60), 0xA0U);
    func_80018E30_19A30(1);
    temp_s0 = func_80018E78_19A78();
    ScissorSet(temp_s0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(temp_s0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 10.0f, 500.0f, 5000.0f);
    D_800FA610_FB210 = 2500.0f;
    D_800FD474_FE074.x = 0.0f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_8010274C_10334C.x = 0.0f;
    D_8010274C_10334C.y = 0.0f;
    D_8010274C_10334C.z = 0.0f;
    func_80102AF0_3ABC90_name_5F();
    omAddPrcObj(&func_80105B94_3AED34_name_5F, 0x1001U, 0x800, 0);
    
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    
    D_80114DC4_3BDF64_name_5F = D_80114F70_3BE110_name_5F = i;
    InitFadeIn(0, 0x10);
}

void func_80102A14_3ABBB4_name_5F(void) {
    func_80020070_20C70(1);
    func_8002D4D0_2E0D0(1);
    func_80020D20_21920(25);
    omInitObjMan(50, 20);
    func_80088640_89240();
    D_80102708_103308 = 1;
    D_800FC89C_FD49C[1] = 0;
    D_800F95D4_FA1D4.flags = 0;
    D_80114E4A_3BDFEA_name_5F = 0;
    D_80114DC0_3BDF60_name_5F = D_80114F74_3BE114_name_5F = GwSystem.chosenMinigameIndex - 1;
    D_80114DC2_3BDF62_name_5F = D_80114F72_3BE112_name_5F = D_800CAD94[D_80114DC0_3BDF60_name_5F].type;
    if (_CheckFlag(12)) {
        func_801136C4_3BC864_name_5F(D_80114DC0_3BDF60_name_5F);
        return;
    }
    func_80108170_3B1310_name_5F();
    func_80108458_3B15F8_name_5F();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80102AF0_3ABC90_name_5F);

void func_8010352C_3AC6CC_name_5F(omObjData *obj) {
    ConfettiWork *work = obj->data;

    work->pos.x = func_800B83C0_B8FC0(work->angle) * obj->work[2] + work->centerX;
    work->angle += work->angleSpeed;
    work->pos.y += work->speedY;
    func_80029714_2A314(work->model, work->pos.x, work->pos.y, work->pos.z);
    if (work->pos.y > work->endY) {
        work->pos.y = work->endY;
        if (obj->work[1] < 3) {
            func_800298A4_2A4A4(work->model, 4, 4);
        }
        func_80029714_2A314(work->model, work->pos.x, work->pos.y, work->pos.z);
        omDelObj(obj);
    }
}

void func_80103608_3AC7A8_name_5F(omObjData *obj) {
    ConfettiWork *work = obj->data;

    if (obj->work[0] == 0) {
        work->model = func_80027D3C_2893C(D_80114DC8_3BDF68_name_5F[0]);
    } else {
        work->model = D_80114DC8_3BDF68_name_5F[obj->work[0]];
    }
    func_80029E80_2AA80(work->model, 0, 2);
    func_800298A4_2A4A4(work->model, 4, 0);
    func_80029714_2A314(work->model, work->pos.x, work->pos.y, work->pos.z);
    func_800297E8_2A3E8(work->model, work->scale, work->scale, work->scale);
    work->angle = 0.0f;
    work->angleSpeed = 6.0f;
    switch (obj->work[1]) {
        case 0:
            work->speedY = 10.0f;
            break;
        case 1:
            work->speedY = 13.0f;
            break;
        case 2:
            work->speedY = 15.0f;
            break;
        default:
            work->speedY = (work->endY - work->pos.y) / 30.0f;
            break;
    }
    if (obj->work[3] != 0) {
        work->angleSpeed = -work->angleSpeed;
    }
    obj->func = func_8010352C_3AC6CC_name_5F;
}

void func_80103778_3AC918_name_5F(omObjData *obj) {
    s32 model = obj->work[2];
    f32 time;

    switch (obj->work[0]) {
        case 0:
            time = obj->work[1] * 0.05f;
            func_8002AC10_2B810(model, time, time * 10.0f, 1);
            if (obj->work[1]++ > 20) {
                obj->work[0] = 1;
            }
            break;
        case 1:
            func_800298A4_2A4A4(model, 4, 4);
            omDelObj(obj);
            break;
    }
}

void func_8010382C_3AC9CC_name_5F(omObjData *obj) {
    s32 alpha;

    alpha = obj->work[0]++ * 255 / obj->work[1];
    if (obj->work[0] > obj->work[1]) {
        alpha = 255;
    }
    func_8001A6BC_1B2BC(D_80114E10_3BDFB0_name_5F, alpha);
    if (alpha == 255) {
        omDelObj(obj);
    }
}

void func_801038D4_3ACA74_name_5F(void) {
    if ((u16)func_80078EA8_79AA8() + D_80102720_103320 == 0) {
        D_80113978_3BCB18_name_5F += 0.3f;
    }
    if (D_80113978_3BCB18_name_5F > 48.0f) {
        D_80113978_3BCB18_name_5F = -48.0f;
    }
    func_8002BED4_2CAD4(D_80114DCA_3BDF6A_name_5F, D_80113978_3BCB18_name_5F, 0.0f, 48, 40, (s32)"normal_title2-face3", 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80103994_3ACB34_name_5F);

void func_80103B78_3ACD18_name_5F(omObjData *obj) {
    HmfModel *model = &D_800FC834_FD434[D_80114E2C_3BDFCC_name_5F];
    Vec dir;
    f32 angle;
    f32 x;
    f32 y;

    func_800B3160_B3D60(&dir, model->pos.x, 0.0f, model->pos.y);
    angle = func_800B75A8_B81A8(dir.x, dir.z);
    x = func_800B83C0_B8FC0(angle) * 20.0f + model->pos.x;
    y = func_800B7890_B8490(angle) * 20.0f + model->pos.y;
    func_80029714_2A314(D_80114E2C_3BDFCC_name_5F, x, y, model->pos.z);
    if (model->pos.y < -700.0f) {
        func_800298A4_2A4A4(D_80114E2C_3BDFCC_name_5F, 4, 4);
        omDelObj(obj);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80103C84_3ACE24_name_5F);

void func_801040D0_3AD270_name_5F(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    u16 sprite;

    model = &D_800FC834_FD434[D_80114DD0_3BDF70_name_5F];
    sprite = obj->work[0];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    func_800207C4_213C4(0, &pos, &screen);
    espPosSet(sprite, (s8)obj->work[1] + screen.x, (s8)obj->work[3] + screen.y);
    espDispOn(sprite);
    if (obj->work[2] != 0) {
        omDelObj(obj);
    }
}

void func_801041C4_3AD364_name_5F(void) {
    omObjData *obj;
    s32 i;

    for (i = 0; i < 5; i++) {
        obj = D_80114DFC_3BDF9C_name_5F[i] = omAddObj(100, 0, 0, -1, func_801040D0_3AD270_name_5F);
        obj->work[0] = D_80114E2E_3BDFCE_name_5F[i];
        obj->work[1] = D_801139A7_3BCB47_name_5F[i][0];
        obj->work[2] = 0;
        obj->work[3] = D_801139AB_3BCB4B_name_5F[i][0];
    }
}

void func_80104280_3AD420_name_5F(omObjData *obj) {
    s32 index = obj->work[0];
    PulseWork *work = obj->data;

    if (D_80114E38_3BDFD8_name_5F != index) {
        work->angle = 0.0f;
        work->scale = 1.0f;
    } else {
        work->scale = func_800B83C0_B8FC0(work->angle) * 0.2f + 1.0f;
        work->angle += work->speed;
        work->angle = func_8002D958_2E558(work->angle);
    }
    func_8001A91C_1B51C(D_80114E2E_3BDFCE_name_5F[index], work->scale, work->scale);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010433C_3AD4DC_name_5F);

void func_80104490_3AD630_name_5F(omObjData *obj) {
    UnkAngleWork *work = obj->data;
    D_800CD1DC_main_Struct *sprite = &D_800F93FC_F9FFC[obj->work[0]];

    sprite->unkA += func_800B83C0_B8FC0(work->angle) * 20.0f;
    sprite->unkC += func_800B7890_B8490(work->angle) * 20.0f;
    if (sprite->unkA < -100) {
        omDelObj(obj);
    }
}

void func_8010456C_3AD70C_name_5F(s32 arg0, s32 arg1) {
    omObjData *obj;
    UnkAngleWork *work;
    D_800CD1DC_main_Struct *sprite;
    Vec pos;

    obj = omAddObj(100, 0, 0, -1, func_80104490_3AD630_name_5F);
    obj->data = func_80027154_27D54(sizeof(UnkAngleWork), 0x7918);
    func_800B0EF0_B1AF0(obj->data, 0, sizeof(UnkAngleWork));
    work = obj->data;
    sprite = &D_800F93FC_F9FFC[arg1];
    func_800B3160_B3D60(&pos, sprite->unkA - 160, 0.0f, sprite->unkC - 120);
    work->angle = func_800B75A8_B81A8(pos.x, pos.z);
    obj->work[0] = arg1;
}

void func_80104650_3AD7F0_name_5F(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        func_8010456C_3AD70C_name_5F(i, D_80114E2E_3BDFCE_name_5F[i]);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_801046A4_3AD844_name_5F);

void func_801048F0_3ADA90_name_5F(void) {
    f32 scale;
    s32 i;

    D_80114E48_3BDFE8_name_5F = 0;
    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            break;
        }
        for (i = 0; i < 5; i++) {
            SprScaleSet(D_80114E46_3BDFE6_name_5F, i, scale, scale);
        }
        if (D_80114E48_3BDFE8_name_5F != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 5; i++) {
        SprAttrSet(D_80114E46_3BDFE6_name_5F, i, 0x8000);
    }
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_801049F4_3ADB94_name_5F);

void func_80104D08_3ADEA8_name_5F(omObjData *obj) {
    HmfModel *model = &D_800FC834_FD434[obj->work[0]];
    FollowWork *work = obj->data;

    func_80029714_2A314(obj->work[1], model->pos.x + work->offset.x, model->pos.y + work->offset.y, model->pos.z + work->offset.z);
    func_800298A4_2A4A4(obj->work[1], 4, 0);
    if (obj->work[2] != 0) {
        omDelObj(obj);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80104DA8_3ADF48_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80104E98_3AE038_name_5F);

s32 func_80104F18_3AE0B8_name_5F(u16 buttons) {
    s32 result;
    s32 i;

    result = 0;
    switch (D_80114DC2_3BDF62_name_5F) {
        case 4:
        case 5:
            if (!(gPlayers[D_80114DC4_3BDF64_name_5F].flags & 1)) {
                result = D_8010163C_10223C[gPlayers[D_80114DC4_3BDF64_name_5F].port] & buttons;
            }
            break;
        default:
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (!(gPlayers[i].flags & 1)) {
                    result = buttons & D_8010163C_10223C[gPlayers[i].port];
                    if (result != 0) {
                        break;
                    }
                }
            }
            break;
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80105008_3AE1A8_name_5F);

s32 func_801050DC_3AE27C_name_5F(s32 game) {
    s32 result;

    result = 0;
    switch (game) {
        case 0x18:
        case 0x23:
        case 0x37:
        case 0x46:
        case 0x47:
            result = 1;
            break;
    }
    return result;
}

void func_80105110_3AE2B0_name_5F(omObjData *obj) {
    HmfModel *model;

    switch (obj->work[0]) {
        case 0:
            model = &D_800FC834_FD434[D_80114E1E_3BDFBE_name_5F];
            func_800298A4_2A4A4(D_80114E2C_3BDFCC_name_5F, 4, 0);
            func_80029714_2A314(D_80114E2C_3BDFCC_name_5F, model->pos.x - 20.0f, model->pos.y, model->pos.z - 100.0f);
            func_800297E8_2A3E8(D_80114E2C_3BDFCC_name_5F, 1.0f, 0.0f, 1.0f);
            obj->work[0] = 1;
            break;
        case 1:
            model = &D_800FC834_FD434[D_80114E2C_3BDFCC_name_5F];
            func_800297E8_2A3E8(D_80114E2C_3BDFCC_name_5F, model->scale.x, model->scale.y + 0.1f, model->scale.z);
            if (model->scale.y >= 1.0f) {
                model->scale.y = 1.0f;
                omDelObj(obj);
            }
            break;
    }
}

void func_80105258_3AE3F8_name_5F(void) {
    Vec unused; // the original stack frame has 16 spare bytes here
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    f32 scale;

    scale = 0.0f;
    espDispOn(D_80114E12_3BDFB2_name_5F);
    espDispOn(D_80114E14_3BDFB4_name_5F);
    model = &D_800FC834_FD434[D_80114DCC_3BDF6C_name_5F];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    func_800207C4_213C4(0, &pos, &screen);
    espPosSet(D_80114E12_3BDFB2_name_5F, screen.x, 121);
    espPosSet(D_80114E14_3BDFB4_name_5F, screen.x, 121);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            break;
        }
        func_8001A91C_1B51C(D_80114E12_3BDFB2_name_5F, scale, scale);
        func_8001A91C_1B51C(D_80114E14_3BDFB4_name_5F, scale, scale);
        HuPrcVSleep();
    }
    scale = 1.0f;
    func_8001A91C_1B51C(D_80114E12_3BDFB2_name_5F, scale, scale);
    func_8001A91C_1B51C(D_80114E14_3BDFB4_name_5F, scale, scale);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_801053F0_3AE590_name_5F(void) {
    f32 scale;

    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            break;
        }
        func_8001A91C_1B51C(D_80114E12_3BDFB2_name_5F, scale, scale);
        func_8001A91C_1B51C(D_80114E14_3BDFB4_name_5F, scale, scale);
        HuPrcVSleep();
    }
    scale = 0.0f;
    func_8001A91C_1B51C(D_80114E12_3BDFB2_name_5F, scale, scale);
    func_8001A91C_1B51C(D_80114E14_3BDFB4_name_5F, scale, scale);
    espDispOff(D_80114E12_3BDFB2_name_5F);
    espDispOff(D_80114E14_3BDFB4_name_5F);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_801054EC_3AE68C_name_5F(void) {
    Vec unused; // the original stack frame has 16 spare bytes here
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    f32 scale;
    s32 angle;

    D_80114E1C_3BDFBC_name_5F = 1;
    scale = 0.0f;
    model = &D_800FC834_FD434[D_80114DCC_3BDF6C_name_5F];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    func_800207C4_213C4(0, &pos, &screen);
    espPosSet(D_80114E1A_3BDFBA_name_5F, screen.x, 70);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            func_8001A91C_1B51C(D_80114E1A_3BDFBA_name_5F, 1.0f, 1.0f);
            break;
        }
        func_8001A91C_1B51C(D_80114E1A_3BDFBA_name_5F, scale, scale);
        espDispOn(D_80114E1A_3BDFBA_name_5F);
        if (D_80114E1C_3BDFBC_name_5F == 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    angle = 0;
    while (TRUE) {
        if (angle > 180) {
            angle -= 180;
        }
        func_8001A6BC_1B2BC(D_80114E1A_3BDFBA_name_5F, func_800B83C0_B8FC0(angle) * 255.0f);
        if (D_80114E1C_3BDFBC_name_5F == 0) {
            omDelPrcObj(NULL);
        }
        angle += 10;
        HuPrcVSleep();
    }
}

void func_801056A8_3AE848_name_5F(void) {
    f32 scale;

    D_80114E1C_3BDFBC_name_5F = 0;
    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            func_8001A91C_1B51C(D_80114E1A_3BDFBA_name_5F, 0.0f, 0.0f);
            break;
        }
        func_8001A91C_1B51C(D_80114E1A_3BDFBA_name_5F, scale, scale);
        if (D_80114E1C_3BDFBC_name_5F != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    espDispOff(D_80114E1A_3BDFBA_name_5F);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010578C_3AE92C_name_5F);

void func_80105860_3AEA00_name_5F(void) {
    s32 count;

    while (TRUE) {
        while (func_80029CE4_2A8E4(D_80114E1E_3BDFBE_name_5F) < func_80029D0C_2A90C(D_80114E1E_3BDFBE_name_5F)) {
            HuPrcVSleep();
        }
        count = (rand8() & 3) + 1;
        while (count != 0) {
            func_80029C74_2A874(D_80114E1E_3BDFBE_name_5F, 0.0f);
            while (func_80029CE4_2A8E4(D_80114E1E_3BDFBE_name_5F) < func_80029D0C_2A90C(D_80114E1E_3BDFBE_name_5F)) {
                HuPrcVSleep();
            }
            count--;
        }
        func_80029BF0_2A7F0(D_80114E1E_3BDFBE_name_5F, D_80114E28_3BDFC8_name_5F, 0, 10, 0);
        while (func_80029E3C_2AA3C(D_80114E1E_3BDFBE_name_5F) != -1.0f) {
            HuPrcVSleep();
        }
        while (func_80029CE4_2A8E4(D_80114E1E_3BDFBE_name_5F) < func_80029D0C_2A90C(D_80114E1E_3BDFBE_name_5F)) {
            HuPrcVSleep();
        }
        func_80029BF0_2A7F0(D_80114E1E_3BDFBE_name_5F, D_80114E20_3BDFC0_name_5F, 0, 10, 0);
        while (func_80029E3C_2AA3C(D_80114E1E_3BDFBE_name_5F) != -1.0f) {
            HuPrcVSleep();
        }
    }
}

s32 func_80105A14_3AEBB4_name_5F(void) {
    s32 result;

    result = D_80114DC0_3BDF60_name_5F != 0x38;
    if (_CheckFlag(12)) {
        result = 0;
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80105A54_3AEBF4_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80105AB8_3AEC58_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_801147D8_3BD978_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80105B94_3AED34_name_5F);

void func_801072C8_3B0468_name_5F(s16 model, void *decodeData, void *imageData, u8 *alphaData) {
    HmfData *hmf;
    u16 *pixels;
    u8 *work;
    u8 *tex;
    u8 *alpha;
    HmfModelData_Unk64_Unk60_Struct *obj;
    Vtx *vtx;
    Vtx *vtxStart;
    Gfx *gfx;
    s16 w;
    s16 h;
    s16 i;
    s16 j;
    s16 objIdx;
    f32 x;
    f32 y;
    f32 minX, maxX, minY, maxY;
    f32 lminX, lmaxX, lminY, lmaxY;
    f32 rangeX, rangeY;
    s16 uls, lrs, ult, lrt;
    s16 vi;
    f32 ox, oy;
    u16 c;

    w = 0x80;
    h = 0x60;
    hmf = D_800FC834_FD434[model].hmf;
    pixels = HuMemMemoryAllocPerm(0x6000);
    func_80096C10_97810(0xFF);
    func_80096708_97308(decodeData);
    work = HuMemMemoryAllocPerm(0xC00);
    func_80096188_96D88(imageData, pixels, 0x80, work);
    HuMemMemoryFreePerm(work);
    tex = func_80027154_27D54(0xC000, hmf->unk0E);
    alphaData += (alphaData[10] << 16) + alphaData[11];
    y = 0.0f;
    i = 0;
    for (; y < h; y += 1.0f) {
        for (x = 0.0f; x < w; x += 1.0f) {
            c = pixels[i];
            tex[i * 4 + 0] = (c >> 8) & 0xF8;
            tex[i * 4 + 1] = (c >> 3) & 0xF8;
            tex[i * 4 + 2] = (c << 2) & ~7;
            tex[i * 4 + 3] = alphaData[i];
            i++;
        }
    }
    HuMemMemoryFreePerm(pixels);
    objIdx = func_80038398_38F98(hmf, "gameimage-grid1");
    obj = &hmf->unk60[objIdx];
    vtx = func_80027154_27D54(0x500, hmf->unk0E);
    hmf->unk3C->unk00[objIdx] = gfx = func_80027154_27D54(0x1000, hmf->unk0E);
    obj->unk50 |= 0x10000;
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
    gSPClearGeometryMode(gfx++, G_LIGHTING);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    maxX = maxY = -100000.0f;
    minX = minY = 100000.0f;
    for (i = 0; i < obj->unk22; i++) {
        for (j = 0; j < ((InstPoly *)obj->unk54)[i].count; j++) {
            vi = ((InstPoly *)obj->unk54)[i].idx[j];
            if (((InstPos *)hmf->unk50)[((InstPoly *)obj->unk54)[i].idx[j]].x < minX) {
                minX = ((InstPos *)hmf->unk50)[vi].x;
            }
            if (maxX < ((InstPos *)hmf->unk50)[vi].x) {
                maxX = ((InstPos *)hmf->unk50)[vi].x;
            }
            if (((InstPos *)hmf->unk50)[vi].y < minY) {
                minY = ((InstPos *)hmf->unk50)[vi].y;
            }
            if (maxY < ((InstPos *)hmf->unk50)[vi].y) {
                maxY = ((InstPos *)hmf->unk50)[vi].y;
            }
        }
    }
    rangeX = maxX - minX;
    rangeY = maxY - minY;
    ox = minX;
    oy = minY;
    for (i = 0; i < obj->unk22; i++) {
        vtxStart = vtx;
        maxX = maxY = -100000.0f;
        minX = minY = 100000.0f;
        for (j = 0; j < ((InstPoly *)obj->unk54)[i].count; j++) {
            vi = ((InstPoly *)obj->unk54)[i].idx[j];
            x = vtx->v.ob[0] = ((InstPos *)hmf->unk50)[vi].x;
            y = vtx->v.ob[1] = ((InstPos *)hmf->unk50)[vi].y;
            vtx->v.ob[2] = ((InstPos *)hmf->unk50)[vi].z;
            if (x < minX) {
                minX = x;
            }
            if (maxX < x) {
                maxX = x;
            }
            if (y < minY) {
                minY = y;
            }
            if (maxY < y) {
                maxY = y;
            }
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            x = w - w * ((-x - ox) / rangeX);
            y = h * ((-y - oy) / rangeY);
            vtx->v.tc[0] = x * 32.0f;
            vtx->v.tc[1] = y * 32.0f;
            vtx->v.cn[3] = 0xFF;
            vtx++;
        }
        minX = (minX - ox) / rangeX * w;
        maxX = (maxX - ox) / rangeX * w;
        minY = h - (minY - oy) / rangeY * h;
        if (minY == h) {
            minY = h - 0.1f;
        }
        maxY = h - (maxY - oy) / rangeY * h;
        ult = maxY;
        lrt = minY;
        lrs = maxX;
        uls = minX;
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPLoadTextureTile(gfx++, tex, G_IM_FMT_RGBA, G_IM_SIZ_32b, w, h, uls, ult, lrs, lrt, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPVertex(gfx++, vtxStart, ((InstPoly *)obj->unk54)[i].count, 0);
        if (((InstPoly *)obj->unk54)[i].count == 3) {
            gSP1Triangle(gfx++, 0, 1, 2, 0);
        } else {
            gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
        }
    }
    gSPEndDisplayList(gfx++);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80107C84_3B0E24_name_5F);

void func_80107F74_3B1114_name_5F(void) {
    SprPosSet(D_80114E60_3BE000_name_5F[0].groups[D_80114E60_3BE000_name_5F[0].index], 0, 0, -200);
    if (D_80114E60_3BE000_name_5F[1].index != -1) {
        SprPosSet(D_80114E60_3BE000_name_5F[1].groups[D_80114E60_3BE000_name_5F[1].index], 0, 0, -200);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80107FE0_3B1180_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80108170_3B1310_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80108458_3B15F8_name_5F);

void func_801085A0_3B1740_name_5F(s32 arg0) {
    s16 minigameOverlayID;

    func_8008CE5C_8DA5C();
    func_800727F0_733F0();
    func_80067EF8_68AF8(-1);
    
    if (arg0 != 0) {
        DataClose(D_80114E54_3BDFF4_name_5F);
        DataClose(D_80114E4C_3BDFEC_name_5F);
        DataClose(D_80114E50_3BDFF0_name_5F);
        omOvlKill();
    }
    
    if (D_80114E4A_3BDFEA_name_5F != 0) {
        omOvlCallEx(D_800CAD90[D_80114DC0_3BDF60_name_5F].unk_00, 0, 0x14);
        minigameOverlayID = func_8003F6F0_402F0(GwSystem.chosenMinigameIndex);
        omOvlHisChg(1, minigameOverlayID, 0, 0x14);
        return;
    } 
    
    _ClearFlag(0x15);
    if ((_CheckFlag(0x13) != 0) || !(_CheckFlag(0xC) == 0)) {
        omOvlGotoEx(D_800CAD90[D_80114DC0_3BDF60_name_5F].unk_00, 0, 0x14);
        return;
    }
    
    switch (D_80114DC2_3BDF62_name_5F) {
        case 6:
        case 5:
        case 4:
            omOvlGotoEx(D_800CAD90[D_80114DC0_3BDF60_name_5F].unk_00, 0, 0x14);
            return;
        case 7:
            GwSystem.current_board_index = (u16) D_80114DC0_3BDF60_name_5F - 0x3A;
            D_800F8D18[2] = 1;
            D_800F8D18[1] = 0xE;
            omOvlGotoEx(D_800CAD90[D_80114DC0_3BDF60_name_5F].unk_00, 0, 0x12);
            return;
            
        case 3:
            omOvlCallEx(D_800CAD90[D_80114DC0_3BDF60_name_5F].unk_00, 0, 0x14);
            omOvlHisChg(1, 0x6F, 0, 0x14);
            return;
    }
    omOvlCallEx(D_800CAD90[D_80114DC0_3BDF60_name_5F].unk_00, 0, 0x14);
    omOvlHisChg(1, 0x70, 0, 0x14);
}

void func_8010879C_3B193C_name_5F(s32 playerNo, s32 set) {
    s32 character = gPlayers[playerNo].character;
    s32 i;

    for (i = 0; i < 5; i++) {
        D_800CAFE4[i] = D_80113B78_3BCD18_name_5F[set][i][character];
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010881C_3B19BC_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80108AEC_3B1C8C_name_5F);

s32 func_80108B80_3B1D20_name_5F(s32 playerNo, u16 buttons) {
    s32 result;

    result = 0;
    _CheckFlag(21);
    if (!(gPlayers[playerNo].flags & 1) && !(D_800F95D4_FA1D4.flags & 1)) {
        result = D_8010163C_10223C[gPlayers[playerNo].port] & buttons;
    }
    return result;
}

s32 func_80108C24_3B1DC4_name_5F(s32 playerNo, u16 buttons) {
    s32 result;

    result = 0;
    if (!(gPlayers[playerNo].flags & 1) && !(D_800F95D4_FA1D4.flags & 1)) {
        result = D_800F9D24_FA924[gPlayers[playerNo].port] & buttons;
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80108C8C_3B1E2C_name_5F);

void func_80108D50_3B1EF0_name_5F(omObjData *obj) {
    EffectWork *work;

    if (--obj->work[0] == 0xFF) {
        work = obj->data;
        func_800298A4_2A4A4(work->model, 4, 0);
        func_800298A4_2A4A4(work->model, 0x4000, 0x4000);
        func_8002C628_2D228(work->model, work->unk_06, work->unk_08);
        omDelObj(obj);
    }
}

f32 func_80108DCC_3B1F6C_name_5F(f32 *time, f32 *y, f32 scale) {
    f32 t;

    t = *time;
    if (t > D_800BF7D4_C03D4) {
        t = D_800BF7D4_C03D4;
    }
    *y += t * t * ((t >= 0.0f) ? -35.0f : 35.0f) * scale;
    *time += D_800BF7A8_C03A8;
    return t;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80108E50_3B1FF0_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_801092B0_3B2450_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010938C_3B252C_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_801093D4_3B2574_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80109424_3B25C4_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010946C_3B260C_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_801094B4_3B2654_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_801094F4_3B2694_name_5F);

void func_801098FC_3B2A9C_name_5F(void) {
    s32 type = D_80114F72_3BE112_name_5F;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        switch (type) {
            case 0:
            case 3:
                func_801094F4_3B2694_name_5F(i, 0);
                break;
            default:
                func_801094F4_3B2694_name_5F(i, gPlayers[i].group);
                break;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80109988_3B2B28_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80109A04_3B2BA4_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80109A80_3B2C20_name_5F);

void func_80109FA0_3B3140_name_5F(omObjData *obj) {
    s32 playerNo = obj->work[0];

    func_801094B4_3B2654_name_5F(playerNo);
    if (D_800FC89C_FD49C[1] == 0) {
        func_801093D4_3B2574_name_5F(playerNo);
        func_8010946C_3B260C_name_5F(playerNo);
    } else {
        func_8010938C_3B252C_name_5F(playerNo);
        func_80109424_3B25C4_name_5F(playerNo);
    }
}

void func_8010A000_3B31A0_name_5F(void) {
    s32 i;

    for (i = 0; i < UNK_SIZE; i++) {
        func_80104E98_3AE038_name_5F(i);
    }
}

void func_8010A038_3B31D8_name_5F(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        func_80104DA8_3ADF48_name_5F(i, 3, i * 60.0f - 100.0f, -50.0f, -80.0f);
    }
}

void func_8010A0C4_3B3264_name_5F(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            func_80104DA8_3ADF48_name_5F(i, 4, 0.0f, -50.0f, -80.0f);
        } else {
            func_80104DA8_3ADF48_name_5F(i, 3, count * 60.0f - 100.0f, -50.0f, -80.0f);
            count++;
        }
    }
}

void func_8010A1A0_3B3340_name_5F(void) {
    s32 count1;
    s32 count2;
    s32 i;

    for (i = 0, count2 = 0, count1 = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            func_80104DA8_3ADF48_name_5F(i, 3, count1 * 60.0f - 100.0f, -50.0f, -80.0f);
            count1++;
        } else {
            func_80104DA8_3ADF48_name_5F(i, 4, count2 * 60.0f + -50.0f, -50.0f, -80.0f);
            count2++;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010A2B0_3B3450_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010A2EC_3B348C_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010A45C_3B35FC_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010A4F0_3B3690_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114A1C_3BDBBC_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114A30_3BDBD0_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114A44_3BDBE4_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114A5C_3BDBFC_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114A78_3BDC18_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114A8C_3BDC2C_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010A628_3B37C8_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010A818_3B39B8_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010AAA0_3B3C40_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010AC44_3B3DE4_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010AEF8_3B4098_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010AF84_3B4124_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010B168_3B4308_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010B30C_3B44AC_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010B33C_3B44DC_name_5F);

void func_8010B460_3B4600_name_5F(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        func_80104DA8_3ADF48_name_5F(i, 3, i * 60.0f - 100.0f, 0.0f, -80.0f);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010B4F0_3B4690_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010B624_3B47C4_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010B798_3B4938_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114AD8_3BDC78_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114AF0_3BDC90_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114B04_3BDCA4_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114B1C_3BDCBC_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114B2C_3BDCCC_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114B44_3BDCE4_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114B54_3BDCF4_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114B6C_3BDD0C_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114B84_3BDD24_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114B9C_3BDD3C_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114BB0_3BDD50_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114BC8_3BDD68_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114BD0_3BDD70_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010BA24_3B4BC4_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010BCF0_3B4E90_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010C2A8_3B5448_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010C40C_3B55AC_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010C61C_3B57BC_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010CD08_3B5EA8_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010CFB8_3B6158_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010D098_3B6238_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010D640_3B67E0_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010D798_3B6938_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010DC40_3B6DE0_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010DF10_3B70B0_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010E65C_3B77FC_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010E844_3B79E4_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114C24_3BDDC4_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114C30_3BDDD0_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114C3C_3BDDDC_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114C48_3BDDE8_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114C54_3BDDF4_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114C60_3BDE00_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010E920_3B7AC0_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010EEB4_3B8054_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010F0C8_3B8268_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010F1A4_3B8344_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010F488_3B8628_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010F578_3B8718_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010F668_3B8808_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010F8BC_3B8A5C_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8010FDD8_3B8F78_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80110050_3B91F0_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80110480_3B9620_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114CB0_3BDE50_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114CC4_3BDE64_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114CD8_3BDE78_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114CEC_3BDE8C_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114D00_3BDEA0_name_5F);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", D_80114D14_3BDEB4_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80110784_3B9924_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80110F2C_3BA0CC_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8011126C_3BA40C_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8011137C_3BA51C_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_801116B0_3BA850_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_801119A8_3BAB48_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80111A00_3BABA0_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80112080_3BB220_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8011238C_3BB52C_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_801123E4_3BB584_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80112A1C_3BBBBC_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80112B20_3BBCC0_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80112C64_3BBE04_name_5F);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_80112E68_3BC008_name_5F);

void func_80112FE8_3BC188_name_5F(void *ptr) {
    func_8010A2B0_3B3450_name_5F(ptr);
}

void func_80113004_3BC1A4_name_5F(void *ptr) {
    func_80109988_3B2B28_name_5F(ptr);
}

void func_80113020_3BC1C0_name_5F(void *ptr) {
    func_80109A04_3B2BA4_name_5F(ptr);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5F_name/3AB9A0", func_8011303C_3BC1DC_name_5F);
