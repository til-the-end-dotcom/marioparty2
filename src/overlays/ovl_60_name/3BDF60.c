#include "common.h"
#include "game/data.h"
#include "game/malloc.h"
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

typedef struct EffectWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 model;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s32 unk_08;
} EffectWork;

typedef struct Unk800F95D4 {
    /* 0x000 */ char unk_000[0x33C];
    /* 0x33C */ s32 flags;
} Unk800F95D4;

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

typedef struct Unk800CAD94 {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 unk_01[7];
} Unk800CAD94;

typedef struct MoveWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 angle;
    /* 0x10 */ Vec rot;
    /* 0x1C */ s16 model;
    /* 0x1E */ s16 time;
    /* 0x20 */ s32 unk_20[2];
    /* 0x28 */ f32 rotSpeed;
} MoveWork;

/* the functions that show one minigame in the introduction */
typedef struct InstGame {
    /* 0x00 */ void (*init)(void);
    /* 0x04 */ void (*update)(void);
    /* 0x08 */ s32 unk_08[3];
} InstGame;

extern s16 D_801148F2_3D0052_name_60;
extern s16 D_801148F4_3D0054_name_60;
extern s16 D_80114AC2_3D0222_name_60;
extern OvlEntrypoint D_801132A0_3CEA00_name_60;
extern s16 D_8011495E_3D00BE_name_60[];
extern s32 D_800FC89C_FD49C[];
extern s16 D_80114AC0_3D0220_name_60;
extern f32 D_800BF7D4_C03D4;
extern f32 D_800BF7A8_C03A8;
extern Unk800F95D4 D_800F95D4_FA1D4;
extern u16 D_800F9D24_FA924[];
extern s16 D_800CAFE4[];
extern s16 D_80113718_3CEE78_name_60[][5][6];
extern s16 D_801148F0_3D0050_name_60;
extern s16 D_8011494E_3D00AE_name_60;
extern s16 D_80114958_3D00B8_name_60;
extern s16 D_80114950_3D00B0_name_60;
extern s16 D_8011494C_3D00AC_name_60;
extern u16 D_8011494A_3D00AA_name_60;
extern s16 D_801148FC_3D005C_name_60;
extern u16 D_80114942_3D00A2_name_60;
extern u16 D_80114944_3D00A4_name_60;
extern s16 D_8011495C_3D00BC_name_60;
extern s16 D_80114978_3D00D8_name_60;
extern s16 D_80114976_3D00D6_name_60;
extern s16 D_80114968_3D00C8_name_60;
extern omObjData *D_8011492C_3D008C_name_60[];
extern s8 D_80113547_3CECA7_name_60[][8];
extern s8 D_8011354B_3CECAB_name_60[][8];
extern s16 D_80114900_3D0060_name_60;
extern u8 D_80102720_103320;
extern f32 D_80113518_3CEC78_name_60;
extern s16 D_801148FA_3D005A_name_60;
extern u16 D_80114940_3D00A0_name_60;
extern s16 D_801148F8_3D0058_name_60[];
extern s8 D_80102708_103308;
extern s16 D_8011497A_3D00DA_name_60;
extern s16 D_80114AC4_3D0224_name_60;
extern Unk800CAD94 D_800CAD94[];
extern s16 D_800CAFEE;
extern u8 D_800FA656;
extern s16 D_8011496A_3D00CA_name_60;
extern u16 D_800F9208_F9E08;
extern s32 D_8011351C_3CEC7C_name_60[];
extern s16 D_800CAFD8[];
extern MoveWork *D_800FC88C_FD48C[];
extern s32 D_80114A80_3D01E0_name_60;
extern s16 D_80102758_103358[];
extern u16 D_801136C4_3CEE24_name_60[][3];
extern u16 D_801136D8_3CEE38_name_60[][3];
extern u16 D_801136F0_3CEE50_name_60[][5];
extern GAMEMES D_80114988_3D00E8_name_60[];
extern InstGame D_80113810_3CEF70_name_60[];

void func_8010A45C_3C5BBC_name_60(void);
void func_80104E98_3C05F8_name_60(s32 arg0);
void func_80102A14_3BE174_name_60(void);
void func_80102AF0_3BE250_name_60(void);
void func_801085A0_3C3D00_name_60(s32);
void func_80105B94_3C12F4_name_60(void);
void func_8010A2B0_3C5A10_name_60(void *ptr);
void func_80109988_3C50E8_name_60(void *ptr);
void func_80109A04_3C5164_name_60(void *ptr);
s16 func_80038398_38F98(HmfData *, const char *);
void func_80104490_3BFBF0_name_60(omObjData *obj);
void func_80104DA8_3C0508_name_60(s32 index, s32 kind, f32 x, f32 y, f32 z);
void func_801094B4_3C4C14_name_60(s32 playerNo);
void func_801093D4_3C4B34_name_60(s32 playerNo);
void func_8010946C_3C4BCC_name_60(s32 playerNo);
void func_8010938C_3C4AEC_name_60(s32 playerNo);
void func_80109424_3C4B84_name_60(s32 playerNo);
void func_801094F4_3C4C54_name_60(s32 playerNo, u8 motion);
void func_8002C628_2D228(s16, s16, const char *);
void func_8001A91C_1B51C(u16 spriteId, f32 x, f32 y);
void func_8001A6BC_1B2BC(u16 spriteId, s16 arg1);
f32 func_8002D958_2E558(f32 angle);
s32 func_80078EA8_79AA8(void);
void func_8002BED4_2CAD4(s16 arg0, f32 du, f32 dv, u16 w, u16 h, s32 name, u8 reset);
void func_80113264_3CE9C4_name_60(s16 game);
void func_80108170_3C38D0_name_60(void);
void func_80108458_3C3BB8_name_60(void);
void func_8010881C_3C3F7C_name_60(s32 playerNo);
void func_801046A4_3BFE04_name_60(void);
void func_8001A708_1B308(u16 arg0, u16 arg1);
s32 func_80059FD0_5ABD0(s32 player);
s32 func_8004E94C_4F54C(void);
s16 func_8006A67C_6B27C(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y);
void func_80107F74_3C36D4_name_60(void);

void func_80102830_3BDF90_name_60(void) {
    s32 temp_s0;
    s32 i;

    func_80102A14_3BE174_name_60();
    if ((GwSystem.unk_25 == 1)) {
        func_801085A0_3C3D00_name_60(0);
        return;
    }

    switch (D_801148F2_3D0052_name_60) {
    case 6:
    case 7:
        func_801085A0_3C3D00_name_60(0);
        return;
    }

    PlayMusic(0x16);
    omSetStatBit(omAddObj(0x7FDA, 0U, 0U, -1, &func_80079E60_7AA60), 0xA0);
    func_80018E30_19A30(1);
    temp_s0 = func_80018E78_19A78();
    ScissorSet(temp_s0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(temp_s0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 10.0f, 500.0f, 5000.0f);
    D_800FA610_FB210 = 2500.0f;
    D_800FD474_FE074.x = 0;
    D_800FD474_FE074.y = 0;
    D_800FD474_FE074.z = 0;
    D_8010274C_10334C.x = 0;
    D_8010274C_10334C.y = 0;
    D_8010274C_10334C.z = 0;
    func_80102AF0_3BE250_name_60();
    omAddPrcObj(&func_80105B94_3C12F4_name_60, 0x1001U, 0x800, 0);
    
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }

    D_801148F4_3D0054_name_60 = D_80114AC2_3D0222_name_60 = i;
    InitFadeIn(0, 0x10);
}

void func_80102A14_3BE174_name_60(void) {
    func_80020070_20C70(1);
    func_8002D4D0_2E0D0(1);
    func_80020D20_21920(25);
    omInitObjMan(50, 20);
    func_80088640_89240();
    D_80102708_103308 = 1;
    D_800FC89C_FD49C[1] = 0;
    D_800F95D4_FA1D4.flags = 0;
    D_8011497A_3D00DA_name_60 = 0;
    D_801148F0_3D0050_name_60 = D_80114AC4_3D0224_name_60 = GwSystem.chosenMinigameIndex - 1;
    D_801148F2_3D0052_name_60 = D_80114AC0_3D0220_name_60 = D_800CAD94[D_801148F0_3D0050_name_60].type;
    if (_CheckFlag(12)) {
        func_80113264_3CE9C4_name_60(D_801148F0_3D0050_name_60);
        return;
    }
    func_80108170_3C38D0_name_60();
    func_80108458_3C3BB8_name_60();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80102AF0_3BE250_name_60);

void func_8010352C_3BEC8C_name_60(omObjData *obj) {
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

void func_80103608_3BED68_name_60(omObjData *obj) {
    ConfettiWork *work = obj->data;

    if (obj->work[0] == 0) {
        work->model = func_80027D3C_2893C(D_801148F8_3D0058_name_60[0]);
    } else {
        work->model = D_801148F8_3D0058_name_60[obj->work[0]];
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
    obj->func = func_8010352C_3BEC8C_name_60;
}

void func_80103778_3BEED8_name_60(omObjData *obj) {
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

void func_8010382C_3BEF8C_name_60(omObjData *obj) {
    s32 alpha;

    alpha = obj->work[0]++ * 255 / obj->work[1];
    if (obj->work[0] > obj->work[1]) {
        alpha = 255;
    }
    func_8001A6BC_1B2BC(D_80114940_3D00A0_name_60, alpha);
    if (alpha == 255) {
        omDelObj(obj);
    }
}

void func_801038D4_3BF034_name_60(void) {
    if ((u16)func_80078EA8_79AA8() + D_80102720_103320 == 0) {
        D_80113518_3CEC78_name_60 += 0.3f;
    }
    if (D_80113518_3CEC78_name_60 > 48.0f) {
        D_80113518_3CEC78_name_60 = -48.0f;
    }
    func_8002BED4_2CAD4(D_801148FA_3D005A_name_60, D_80113518_3CEC78_name_60, 0.0f, 48, 40, (s32)"normal_title2-face3", 0);
}

void func_80103994_3BF0F4_name_60(omObjData *obj) {
    MoveWork *work = D_800FC88C_FD48C[1];
    HmfModel *model;
    Vec dir;

    switch (obj->work[1]) {
        case 0:
            work->model = D_8011494E_3D00AE_name_60;
            model = &D_800FC834_FD434[work->model];
            work->pos.x = model->pos.x;
            work->pos.y = model->pos.y;
            work->pos.z = model->pos.z;
            work->rot.x = model->rot.x;
            work->rot.y = model->rot.y;
            work->rot.z = model->rot.z;
            func_800B3160_B3D60(&dir, work->pos.x, 0.0f, work->pos.y);
            work->angle = func_800B75A8_B81A8(dir.x, dir.z);
            work->time = 7;
            work->rotSpeed = (work->angle - work->rot.z) / 7.0f;
            obj->work[1] = 1;
            break;
        case 1:
            work->pos.x += func_800B83C0_B8FC0(work->angle) * 20.0f;
            work->pos.y += func_800B7890_B8490(work->angle) * 20.0f;
            work->rot.y += 20.0f;
            if (work->time != 0) {
                work->time--;
                work->rot.z -= work->rotSpeed;
            }
            if (work->pos.y < -700.0f) {
                func_800298A4_2A4A4(D_8011494E_3D00AE_name_60, 4, 4);
                omDelObj(obj);
            }
            break;
    }
    func_80029714_2A314(D_8011494E_3D00AE_name_60, work->pos.x, work->pos.y, work->pos.z);
    func_8002979C_2A39C(D_8011494E_3D00AE_name_60, work->rot.x, work->rot.y, work->rot.z);
}

void func_80103B78_3BF2D8_name_60(omObjData *obj) {
    HmfModel *model = &D_800FC834_FD434[D_8011495C_3D00BC_name_60];
    Vec dir;
    f32 angle;
    f32 x;
    f32 y;

    func_800B3160_B3D60(&dir, model->pos.x, 0.0f, model->pos.y);
    angle = func_800B75A8_B81A8(dir.x, dir.z);
    x = func_800B83C0_B8FC0(angle) * 20.0f + model->pos.x;
    y = func_800B7890_B8490(angle) * 20.0f + model->pos.y;
    func_80029714_2A314(D_8011495C_3D00BC_name_60, x, y, model->pos.z);
    if (model->pos.y < -700.0f) {
        func_800298A4_2A4A4(D_8011495C_3D00BC_name_60, 4, 4);
        omDelObj(obj);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80103C84_3BF3E4_name_60);

void func_801040D0_3BF830_name_60(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    u16 sprite;

    model = &D_800FC834_FD434[D_80114900_3D0060_name_60];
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

void func_801041C4_3BF924_name_60(void) {
    omObjData *obj;
    s32 i;

    for (i = 0; i < 5; i++) {
        obj = D_8011492C_3D008C_name_60[i] = omAddObj(100, 0, 0, -1, func_801040D0_3BF830_name_60);
        obj->work[0] = D_8011495E_3D00BE_name_60[i];
        obj->work[1] = D_80113547_3CECA7_name_60[i][0];
        obj->work[2] = 0;
        obj->work[3] = D_8011354B_3CECAB_name_60[i][0];
    }
}

void func_80104280_3BF9E0_name_60(omObjData *obj) {
    s32 index = obj->work[0];
    PulseWork *work = obj->data;

    if (D_80114968_3D00C8_name_60 != index) {
        work->angle = 0.0f;
        work->scale = 1.0f;
    } else {
        work->scale = func_800B83C0_B8FC0(work->angle) * 0.2f + 1.0f;
        work->angle += work->speed;
        work->angle = func_8002D958_2E558(work->angle);
    }
    func_8001A91C_1B51C(D_8011495E_3D00BE_name_60[index], work->scale, work->scale);
}

void func_8010433C_3BFA9C_name_60(void) {
    omObjData *obj;
    PulseWork *work;
    D_800CD1DC_main_Struct *data;
    s32 sprite;
    s32 i;

    for (i = 0; i < 5; i++) {
        sprite = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(D_8011351C_3CEC7C_name_60[(u16)D_800CAFD8[i]]), 0, 0);
        D_8011495E_3D00BE_name_60[i] = sprite;
        data = &D_800F93FC_F9FFC[sprite];
        SprAttrReset(data->unk04, 0, 0x1000);
        espDispOff(sprite);
        func_8001A708_1B308(sprite, 0x4000);
        obj = omAddObj(100, 0, 0, -1, func_80104280_3BF9E0_name_60);
        obj->data = func_80027154_27D54(sizeof(PulseWork), 0x7918);
        func_800B0EF0_B1AF0(obj->data, 0, sizeof(PulseWork));
        work = obj->data;
        work->scale = 1.0f;
        work->angle = 0.0f;
        work->speed = 10.0f;
        obj->work[0] = i;
    }
}

void func_80104490_3BFBF0_name_60(omObjData *obj) {
    UnkAngleWork *work = obj->data;
    D_800CD1DC_main_Struct *sprite = &D_800F93FC_F9FFC[obj->work[0]];

    sprite->unkA += func_800B83C0_B8FC0(work->angle) * 20.0f;
    sprite->unkC += func_800B7890_B8490(work->angle) * 20.0f;
    if (sprite->unkA < -100) {
        omDelObj(obj);
    }
}

void func_8010456C_3BFCCC_name_60(s32 arg0, s32 arg1) {
    omObjData *obj;
    UnkAngleWork *work;
    D_800CD1DC_main_Struct *sprite;
    Vec pos;

    obj = omAddObj(100, 0, 0, -1, func_80104490_3BFBF0_name_60);
    obj->data = func_80027154_27D54(sizeof(UnkAngleWork), 0x7918);
    func_800B0EF0_B1AF0(obj->data, 0, sizeof(UnkAngleWork));
    work = obj->data;
    sprite = &D_800F93FC_F9FFC[arg1];
    func_800B3160_B3D60(&pos, sprite->unkA - 160, 0.0f, sprite->unkC - 120);
    work->angle = func_800B75A8_B81A8(pos.x, pos.z);
    obj->work[0] = arg1;
}

void func_80104650_3BFDB0_name_60(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        func_8010456C_3BFCCC_name_60(i, D_8011495E_3D00BE_name_60[i]);
    }
}

void func_801046A4_3BFE04_name_60(void) {
    f32 scale;
    s32 i;
    s16 digit;

    D_80114978_3D00D8_name_60 = 1;
    scale = 0.0f;
    SprPosSet(D_80114976_3D00D6_name_60, 0, 220, 30);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            for (i = 0; i < 5; i++) {
                SprScaleSet(D_80114976_3D00D6_name_60, i, 1.0f, 1.0f);
            }
            break;
        }
        for (i = 0; i < 5; i++) {
            SprScaleSet(D_80114976_3D00D6_name_60, i, scale, scale);
        }
        for (i = 0; i < 3; i++) {
            SprAttrReset(D_80114976_3D00D6_name_60, i, 0x8000);
        }
        digit = D_8011496A_3D00CA_name_60 / 100;
        digit %= 10;
        if (digit != 0) {
            SprAttrReset(D_80114976_3D00D6_name_60, 4, 0x8000);
            SprAttrReset(D_80114976_3D00D6_name_60, 3, 0x8000);
        } else {
            digit = D_8011496A_3D00CA_name_60 / 10;
            digit %= 10;
            if (digit != 0) {
                SprAttrReset(D_80114976_3D00D6_name_60, 3, 0x8000);
            }
        }
        if (D_80114978_3D00D8_name_60 == 0) {
            break;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_801048F0_3C0050_name_60(void) {
    f32 scale;
    s32 i;

    D_80114978_3D00D8_name_60 = 0;
    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            break;
        }
        for (i = 0; i < 5; i++) {
            SprScaleSet(D_80114976_3D00D6_name_60, i, scale, scale);
        }
        if (D_80114978_3D00D8_name_60 != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 5; i++) {
        SprAttrSet(D_80114976_3D00D6_name_60, i, 0x8000);
    }
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_801049F4_3C0154_name_60(void) {
    s32 group;
    s32 anim1;
    s32 anim2;
    s32 anim3;
    s32 i;

    if (_CheckFlag(19) == 0) {
        D_8011496A_3D00CA_name_60 = D_800F9208_F9E08;
    } else {
        D_8011496A_3D00CA_name_60 = 0;
    }
    D_80114978_3D00D8_name_60 = 0;
    anim1 = func_8001A2F8_1AEF8(0xB001B);
    anim3 = func_8001A2F8_1AEF8(0xC000D);
    anim2 = func_8001A2F8_1AEF8(0xB001C);
    group = SprCreate(5, 5);
    D_80114976_3D00D6_name_60 = group;
    SprAnimSet(group, 0, anim1, 0);
    func_800824F4_830F4(group, 0, -1);
    SprAttrSet(group, 0, 0x9000);
    SprAnimSet(group, 1, anim2, 0);
    func_800824F4_830F4(group, 1, 0);
    SprAttrSet(group, 1, 0x9000);
    for (i = 1; i < 4; i++) {
        SprAnimSet(group, i + 1, anim3, 0);
        func_800824F4_830F4(group, i + 1, 0);
        func_8008225C_82E5C(group, i + 1, 1);
        func_8008221C_82E1C(group, i + 1, 0.0f);
        SprAttrSet(group, i + 1, 0x9000);
        SprPosSet(group, i + 1, -24 - (i - 1) * 10, 0);
    }
    func_800822A8_82EA8(group, 2, D_8011496A_3D00CA_name_60 % 10, 0);
    func_800822A8_82EA8(group, 3, D_8011496A_3D00CA_name_60 / 10 % 10, 0);
    func_800822A8_82EA8(group, 4, D_8011496A_3D00CA_name_60 / 100 % 10, 0);
}

void func_80104D08_3C0468_name_60(omObjData *obj) {
    HmfModel *model = &D_800FC834_FD434[obj->work[0]];
    FollowWork *work = obj->data;

    func_80029714_2A314(obj->work[1], model->pos.x + work->offset.x, model->pos.y + work->offset.y, model->pos.z + work->offset.z);
    func_800298A4_2A4A4(obj->work[1], 4, 0);
    if (obj->work[2] != 0) {
        omDelObj(obj);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80104DA8_3C0508_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80104E98_3C05F8_name_60);

s32 func_80104F18_3C0678_name_60(u16 buttons) {
    s32 result;
    s32 i;

    result = 0;
    switch (D_801148F2_3D0052_name_60) {
        case 4:
        case 5:
            if (!(gPlayers[D_801148F4_3D0054_name_60].flags & 1)) {
                result = D_8010163C_10223C[gPlayers[D_801148F4_3D0054_name_60].port] & buttons;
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

s32 func_80105008_3C0768_name_60(s32 buttons, s32 mode) {
    s32 result;
    s32 isCpu;
    s32 i;

    result = 0;
    isCpu = 0;
    switch (D_801148F2_3D0052_name_60) {
        case 4:
        case 5:
            isCpu = gPlayers[D_801148F4_3D0054_name_60].flags & 1;
            break;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (!(gPlayers[i].flags & 1)) {
            break;
        }
    }
    if (i < MAX_PLAYERS && isCpu == 0) {
        result = func_80104F18_3C0678_name_60(buttons);
    } else if (mode == 0) {
        result = 1;
    }
    return result;
}

s32 func_801050DC_3C083C_name_60(s32 game) {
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

void func_80105110_3C0870_name_60(omObjData *obj) {
    HmfModel *model;

    switch (obj->work[0]) {
        case 0:
            model = &D_800FC834_FD434[D_8011494E_3D00AE_name_60];
            func_800298A4_2A4A4(D_8011495C_3D00BC_name_60, 4, 0);
            func_80029714_2A314(D_8011495C_3D00BC_name_60, model->pos.x - 20.0f, model->pos.y, model->pos.z - 100.0f);
            func_800297E8_2A3E8(D_8011495C_3D00BC_name_60, 1.0f, 0.0f, 1.0f);
            obj->work[0] = 1;
            break;
        case 1:
            model = &D_800FC834_FD434[D_8011495C_3D00BC_name_60];
            func_800297E8_2A3E8(D_8011495C_3D00BC_name_60, model->scale.x, model->scale.y + 0.1f, model->scale.z);
            if (model->scale.y >= 1.0f) {
                model->scale.y = 1.0f;
                omDelObj(obj);
            }
            break;
    }
}

void func_80105258_3C09B8_name_60(void) {
    Vec unused; // the original stack frame has 16 spare bytes here
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    f32 scale;

    scale = 0.0f;
    espDispOn(D_80114942_3D00A2_name_60);
    espDispOn(D_80114944_3D00A4_name_60);
    model = &D_800FC834_FD434[D_801148FC_3D005C_name_60];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    func_800207C4_213C4(0, &pos, &screen);
    espPosSet(D_80114942_3D00A2_name_60, screen.x, 121);
    espPosSet(D_80114944_3D00A4_name_60, screen.x, 121);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            break;
        }
        func_8001A91C_1B51C(D_80114942_3D00A2_name_60, scale, scale);
        func_8001A91C_1B51C(D_80114944_3D00A4_name_60, scale, scale);
        HuPrcVSleep();
    }
    scale = 1.0f;
    func_8001A91C_1B51C(D_80114942_3D00A2_name_60, scale, scale);
    func_8001A91C_1B51C(D_80114944_3D00A4_name_60, scale, scale);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_801053F0_3C0B50_name_60(void) {
    f32 scale;

    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            break;
        }
        func_8001A91C_1B51C(D_80114942_3D00A2_name_60, scale, scale);
        func_8001A91C_1B51C(D_80114944_3D00A4_name_60, scale, scale);
        HuPrcVSleep();
    }
    scale = 0.0f;
    func_8001A91C_1B51C(D_80114942_3D00A2_name_60, scale, scale);
    func_8001A91C_1B51C(D_80114944_3D00A4_name_60, scale, scale);
    espDispOff(D_80114942_3D00A2_name_60);
    espDispOff(D_80114944_3D00A4_name_60);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

void func_801054EC_3C0C4C_name_60(void) {
    Vec unused; // the original stack frame has 16 spare bytes here
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    f32 scale;
    s32 angle;

    D_8011494C_3D00AC_name_60 = 1;
    scale = 0.0f;
    model = &D_800FC834_FD434[D_801148FC_3D005C_name_60];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    func_800207C4_213C4(0, &pos, &screen);
    espPosSet(D_8011494A_3D00AA_name_60, screen.x, 70);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            func_8001A91C_1B51C(D_8011494A_3D00AA_name_60, 1.0f, 1.0f);
            break;
        }
        func_8001A91C_1B51C(D_8011494A_3D00AA_name_60, scale, scale);
        espDispOn(D_8011494A_3D00AA_name_60);
        if (D_8011494C_3D00AC_name_60 == 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    angle = 0;
    while (TRUE) {
        if (angle > 180) {
            angle -= 180;
        }
        func_8001A6BC_1B2BC(D_8011494A_3D00AA_name_60, func_800B83C0_B8FC0(angle) * 255.0f);
        if (D_8011494C_3D00AC_name_60 == 0) {
            omDelPrcObj(NULL);
        }
        angle += 10;
        HuPrcVSleep();
    }
}

void func_801056A8_3C0E08_name_60(void) {
    f32 scale;

    D_8011494C_3D00AC_name_60 = 0;
    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            func_8001A91C_1B51C(D_8011494A_3D00AA_name_60, 0.0f, 0.0f);
            break;
        }
        func_8001A91C_1B51C(D_8011494A_3D00AA_name_60, scale, scale);
        if (D_8011494C_3D00AC_name_60 != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    espDispOff(D_8011494A_3D00AA_name_60);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010578C_3C0EEC_name_60);

void func_80105860_3C0FC0_name_60(void) {
    s32 count;

    while (TRUE) {
        while (func_80029CE4_2A8E4(D_8011494E_3D00AE_name_60) < func_80029D0C_2A90C(D_8011494E_3D00AE_name_60)) {
            HuPrcVSleep();
        }
        count = (rand8() & 3) + 1;
        while (count != 0) {
            func_80029C74_2A874(D_8011494E_3D00AE_name_60, 0.0f);
            while (func_80029CE4_2A8E4(D_8011494E_3D00AE_name_60) < func_80029D0C_2A90C(D_8011494E_3D00AE_name_60)) {
                HuPrcVSleep();
            }
            count--;
        }
        func_80029BF0_2A7F0(D_8011494E_3D00AE_name_60, D_80114958_3D00B8_name_60, 0, 10, 0);
        while (func_80029E3C_2AA3C(D_8011494E_3D00AE_name_60) != -1.0f) {
            HuPrcVSleep();
        }
        while (func_80029CE4_2A8E4(D_8011494E_3D00AE_name_60) < func_80029D0C_2A90C(D_8011494E_3D00AE_name_60)) {
            HuPrcVSleep();
        }
        func_80029BF0_2A7F0(D_8011494E_3D00AE_name_60, D_80114950_3D00B0_name_60, 0, 10, 0);
        while (func_80029E3C_2AA3C(D_8011494E_3D00AE_name_60) != -1.0f) {
            HuPrcVSleep();
        }
    }
}

s32 func_80105A14_3C1174_name_60(void) {
    s32 result;

    result = D_801148F0_3D0050_name_60 != 0x38;
    if (_CheckFlag(12)) {
        result = 0;
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80105A54_3C11B4_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80105AB8_3C1218_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114348_3CFAA8_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80105B94_3C12F4_name_60);

void func_801072C8_3C2A28_name_60(s16 model, void *decodeData, void *imageData, u8 *alphaData) {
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

void func_80107C84_3C33E4_name_60(s16 game) {
    u8 *message;
    u8 *text;
    u8 *line;
    u8 *prev;
    s16 count;
    s16 lineNo;
    s16 index;

    message = func_80068CD4_698D4(game + 0x3D9);
    line = message + 1;
    for (text = line, count = 0; *text != 0; text++) {
        if (*text < 0x20) {
            count++;
        }
    }
    D_80114988_3D00E8_name_60[0].unk08 = D_80114988_3D00E8_name_60[1].unk08 = -1;
    lineNo = 0;
    for (text = line; *text != 0; text++) {
        if (*text < 0x20) {
            prev = text - 1;
            if (text[-1] == 0x10 || text[-1] == 0x20 || text[-1] == 0x1A) {
                *prev = 0;
            }
            *text = 0;
            index = D_80114988_3D00E8_name_60[lineNo].unk08 = func_8006A67C_6B27C(&D_80114988_3D00E8_name_60[lineNo], line, 0, -1, -1);
            D_80114988_3D00E8_name_60[lineNo].unk60 = 82.0f;
            D_80114988_3D00E8_name_60[lineNo].unk64 = 40.0f;
            SprPosSet(D_80114988_3D00E8_name_60[lineNo].strGId[index], 0, D_80114988_3D00E8_name_60[lineNo].unk60, 40);
            lineNo++;
            line = text + 1;
        }
    }
    index = D_80114988_3D00E8_name_60[lineNo].unk08 = func_8006A67C_6B27C(&D_80114988_3D00E8_name_60[lineNo], line, 0, -1, -1);
    D_80114988_3D00E8_name_60[lineNo].unk60 = 82.0f;
    D_80114988_3D00E8_name_60[lineNo].unk64 = (count != 0) ? 60.0f : 50.0f;
    SprPosSet(D_80114988_3D00E8_name_60[lineNo].strGId[index], 0, D_80114988_3D00E8_name_60[lineNo].unk60, D_80114988_3D00E8_name_60[lineNo].unk64);
    func_80068D24_69924(message);
    func_80107F74_3C36D4_name_60();
}

void func_80107F74_3C36D4_name_60(void) {
    SprPosSet(D_80114988_3D00E8_name_60[0].strGId[D_80114988_3D00E8_name_60[0].unk08], 0, 0, -200);
    if (D_80114988_3D00E8_name_60[1].unk08 != -1) {
        SprPosSet(D_80114988_3D00E8_name_60[1].strGId[D_80114988_3D00E8_name_60[1].unk08], 0, 0, -200);
    }
}

void func_80107FE0_3C3740_name_60(void) {
    HmfModel *model = &D_800FC834_FD434[D_801148FA_3D005A_name_60];
    Vec pos;
    Vec2f screen;

    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    func_800207C4_213C4(0, &pos, &screen);
    screen.x += 5.0f;
    screen.y -= 8.0f;
    if (D_80114988_3D00E8_name_60[1].unk08 != -1) {
        SprPosSet(D_80114988_3D00E8_name_60[0].strGId[D_80114988_3D00E8_name_60[0].unk08], 0, screen.x, screen.y);
        SprPosSet(D_80114988_3D00E8_name_60[1].strGId[D_80114988_3D00E8_name_60[1].unk08], 0, screen.x, screen.y + 16.0f);
    } else {
        SprPosSet(D_80114988_3D00E8_name_60[0].strGId[D_80114988_3D00E8_name_60[0].unk08], 0, screen.x, screen.y + 10.0f);
    }
}

void func_80108170_3C38D0_name_60(void) {
    s32 first;
    s32 second;
    s32 i;
    s32 pair;

    switch (D_801148F2_3D0052_name_60) {
        case 4:
            func_8010881C_3C3F7C_name_60(GwSystem.current_player_index);
        case 5:
        case 6:
            for (i = 0; i < MAX_PLAYERS; i++) {
                gPlayers[i].group = 1;
            }
            gPlayers[GwSystem.current_player_index].group = 0;
            break;
        case 0:
        case 3:
            for (i = 0; i < MAX_PLAYERS; i++) {
                gPlayers[i].group = i;
            }
            break;
        case 2:
            first = 0;
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (gPlayers[i].group == 0) {
                    first++;
                }
            }
            if (first >= 2) {
                switch (D_801148F0_3D0050_name_60) {
                    case 25:
                    case 30:
                    case 31:
                    case 65:
                    case 66:
                        for (i = 0, first = 0, second = 1; i < MAX_PLAYERS; i++) {
                            if (gPlayers[i].group != 0) {
                                gPlayers[i].group += second++;
                            } else {
                                gPlayers[i].group += first++;
                            }
                        }
                        for (pair = 0; pair < 3; pair += 2) {
                            if (rand8() & 1) {
                                for (i = 0; i < MAX_PLAYERS; i++) {
                                    if (gPlayers[i].group == pair) {
                                        first = i;
                                    }
                                    if (gPlayers[i].group == pair + 1) {
                                        second = i;
                                    }
                                }
                                gPlayers[first].group = pair + 1;
                                gPlayers[second].group = pair;
                            }
                        }
                        break;
                }
            }
            break;
    }
}

void func_80108458_3C3BB8_name_60(void) {
    s32 value;
    s32 game;

    if (_CheckFlag(21)) {
        return;
    }
    value = rand8() * 0.00390625f * 100.0f;
    game = D_801148F0_3D0050_name_60;
    switch (game) {
        case 52:
            if (value < 50) {
                value = 0;
            } else if (value < 80) {
                value = 1;
            } else {
                value = 2;
            }
            break;
        case 45:
            if (value < 60) {
                value = 0;
            } else if (value < 80) {
                value = 1;
            } else {
                value = 2;
            }
            break;
        case 38:
            if (value < 40) {
                value = 0;
            } else if (value < 70) {
                value = 1;
            } else {
                value = 2;
            }
            break;
        case 17:
        case 25:
            if (value < 50) {
                value = 0;
            } else {
                value = 1;
            }
            break;
        case 12:
        case 14:
        case 41:
        case 67:
        case 69:
            if (value < 33) {
                value = 0;
            } else if (value < 66) {
                value = 1;
            } else {
                value = 2;
            }
            break;
        case 11:
            value = rand8() & 3;
            value = gPlayers[value].character;
            break;
        default:
            value = 0;
            break;
    }
    if (D_800CAFEE != -1) {
        value = D_800CAFEE;
    }
    D_800FA656 = value;
}

extern s16 D_801148F0_3D0050_name_60;
extern s16 D_801148F2_3D0052_name_60;
extern s16 D_8011497A_3D00DA_name_60;
extern void* D_8011497C_3D00DC_name_60;
extern void* D_80114980_3D00E0_name_60;
extern void* D_80114984_3D00E4_name_60;

void func_801085A0_3C3D00_name_60(s32 arg0) {
    s16 minigameOverlayID;

    func_8008CE5C_8DA5C();
    func_800727F0_733F0();
    func_80067EF8_68AF8(-1);
    
    if (arg0 != 0) {
        DataClose(D_80114984_3D00E4_name_60);
        DataClose(D_8011497C_3D00DC_name_60);
        DataClose(D_80114980_3D00E0_name_60);
        omOvlKill();
    }
    
    if (D_8011497A_3D00DA_name_60 != 0) {
        omOvlCallEx(D_800CAD90[D_801148F0_3D0050_name_60].unk_00, 0, 0x14);
        minigameOverlayID = func_8003F6F0_402F0(GwSystem.chosenMinigameIndex);
        omOvlHisChg(1, minigameOverlayID, 0, 0x14);
        return;
    } 
    
    _ClearFlag(0x15);
    if ((_CheckFlag(0x13) != 0) || !(_CheckFlag(0xC) == 0)) {
        omOvlGotoEx(D_800CAD90[D_801148F0_3D0050_name_60].unk_00, 0, 0x14);
        return;
    }
    
    switch (D_801148F2_3D0052_name_60) {
        case 6:
        case 5:
        case 4:
            omOvlGotoEx(D_800CAD90[D_801148F0_3D0050_name_60].unk_00, 0, 0x14);
            return;
        case 7:
            GwSystem.current_board_index = (u16) D_801148F0_3D0050_name_60 - 0x3A;
            D_800F8D18[2] = 1;
            D_800F8D18[1] = 0xE;
            omOvlGotoEx(D_800CAD90[D_801148F0_3D0050_name_60].unk_00, 0, 0x12);
            return;
            
        case 3:
            omOvlCallEx(D_800CAD90[D_801148F0_3D0050_name_60].unk_00, 0, 0x14);
            omOvlHisChg(1, 0x6F, 0, 0x14);
            return;
    }
    omOvlCallEx(D_800CAD90[D_801148F0_3D0050_name_60].unk_00, 0, 0x14);
    omOvlHisChg(1, 0x70, 0, 0x14);
}

void func_8010879C_3C3EFC_name_60(s32 playerNo, s32 set) {
    s32 character = gPlayers[playerNo].character;
    s32 i;

    for (i = 0; i < 5; i++) {
        D_800CAFE4[i] = D_80113718_3CEE78_name_60[set][i][character];
    }
}

void func_8010881C_3C3F7C_name_60(s32 playerNo) {
    s32 set;
    s32 i;

    set = 0;
    if (_CheckFlag(23) == 0) {
        if (_CheckFlag(21)) {
            set = D_80102758_103358[8];
        } else {
            set = rand8() & 3;
            D_80102758_103358[8] = set;
        }
    } else {
        if (_CheckFlag(21)) {
            set = D_80102758_103358[8];
        } else {
            switch (GwSystem.current_game_length) {
                case 0:
                    set = 0;
                    break;
                case 1:
                    set = 1;
                    break;
                case 2:
                    set = 2;
                    break;
            }
            for (i = 0; i < 3; i++) {
                if (D_801136C4_3CEE24_name_60[set][i] >= GwSystem.current_turn) {
                    break;
                }
            }
            if (i >= 3) {
                osSyncPrintf("instmain.c : minigameitemset error");
                while (TRUE) {
                }
            }
            set = D_801136D8_3CEE38_name_60[func_80059FD0_5ABD0(playerNo)][i];
            if (set == 4) {
                set = (rand8() % 10 < 6) ? 0 : 1;
            }
            if (set >= 4) {
                osSyncPrintf("instmain.c : minigameitemset error2");
                while (TRUE) {
                }
            }
            D_80102758_103358[8] = set;
        }
        if (func_8004E94C_4F54C() == 1) {
            for (i = 0; i < 5; i++) {
                if (D_801136F0_3CEE50_name_60[set][i] == 3) {
                    break;
                }
            }
            if (i < 5) {
                if (set == 1) {
                    D_801136F0_3CEE50_name_60[1][i] = 0;
                } else {
                    D_801136F0_3CEE50_name_60[set][i] = 8;
                }
            }
        }
    }
    for (i = 0; i < 5; i++) {
        D_800CAFD8[i] = D_801136F0_3CEE50_name_60[set][i];
    }
    func_8010879C_3C3EFC_name_60(playerNo, set);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80108AEC_3C424C_name_60);

s32 func_80108B80_3C42E0_name_60(s32 playerNo, u16 buttons) {
    s32 result;

    result = 0;
    _CheckFlag(21);
    if (!(gPlayers[playerNo].flags & 1) && !(D_800F95D4_FA1D4.flags & 1)) {
        result = D_8010163C_10223C[gPlayers[playerNo].port] & buttons;
    }
    return result;
}

s32 func_80108C24_3C4384_name_60(s32 playerNo, u16 buttons) {
    s32 result;

    result = 0;
    if (!(gPlayers[playerNo].flags & 1) && !(D_800F95D4_FA1D4.flags & 1)) {
        result = D_800F9D24_FA924[gPlayers[playerNo].port] & buttons;
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80108C8C_3C43EC_name_60);

void func_80108D50_3C44B0_name_60(omObjData *obj) {
    EffectWork *work;

    if (--obj->work[0] == 0xFF) {
        work = obj->data;
        func_800298A4_2A4A4(work->model, 4, 0);
        func_800298A4_2A4A4(work->model, 0x4000, 0x4000);
        func_8002C628_2D228(work->model, work->unk_06, work->unk_08);
        omDelObj(obj);
    }
}

f32 func_80108DCC_3C452C_name_60(f32 *time, f32 *y, f32 scale) {
    f32 t;

    t = *time;
    if (t > D_800BF7D4_C03D4) {
        t = D_800BF7D4_C03D4;
    }
    *y += t * t * ((t >= 0.0f) ? -35.0f : 35.0f) * scale;
    *time += D_800BF7A8_C03A8;
    return t;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80108E50_3C45B0_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_801092B0_3C4A10_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010938C_3C4AEC_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_801093D4_3C4B34_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80109424_3C4B84_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010946C_3C4BCC_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_801094B4_3C4C14_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_801094F4_3C4C54_name_60);

void func_801098FC_3C505C_name_60(void) {
    s32 type = D_80114AC0_3D0220_name_60;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        switch (type) {
            case 0:
            case 3:
                func_801094F4_3C4C54_name_60(i, 0);
                break;
            default:
                func_801094F4_3C4C54_name_60(i, gPlayers[i].group);
                break;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80109988_3C50E8_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80109A04_3C5164_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80109A80_3C51E0_name_60);

void func_80109FA0_3C5700_name_60(omObjData *obj) {
    s32 playerNo = obj->work[0];

    func_801094B4_3C4C14_name_60(playerNo);
    if (D_800FC89C_FD49C[1] == 0) {
        func_801093D4_3C4B34_name_60(playerNo);
        func_8010946C_3C4BCC_name_60(playerNo);
    } else {
        func_8010938C_3C4AEC_name_60(playerNo);
        func_80109424_3C4B84_name_60(playerNo);
    }
}

void func_8010A000_3C5760_name_60(void) {
    s32 i;

    for (i = 0; i < UNK_SIZE; i++) {
        func_80104E98_3C05F8_name_60(i);
    }
}

void func_8010A038_3C5798_name_60(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        func_80104DA8_3C0508_name_60(i, 3, i * 60.0f - 100.0f, -50.0f, -80.0f);
    }
}

void func_8010A0C4_3C5824_name_60(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            func_80104DA8_3C0508_name_60(i, 4, 0.0f, -50.0f, -80.0f);
        } else {
            func_80104DA8_3C0508_name_60(i, 3, count * 60.0f - 100.0f, -50.0f, -80.0f);
            count++;
        }
    }
}

void func_8010A1A0_3C5900_name_60(void) {
    s32 count1;
    s32 count2;
    s32 i;

    for (i = 0, count2 = 0, count1 = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            func_80104DA8_3C0508_name_60(i, 3, count1 * 60.0f - 100.0f, -50.0f, -80.0f);
            count1++;
        } else {
            func_80104DA8_3C0508_name_60(i, 4, count2 * 60.0f + -50.0f, -50.0f, -80.0f);
            count2++;
        }
    }
}

void func_8010A2B0_3C5A10_name_60(void *ptr) {
    D_80113810_3CEF70_name_60[D_80114A80_3D01E0_name_60].update();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010A2EC_3C5A4C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010A45C_3C5BBC_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010A4F0_3C5C50_name_60);

void func_8010A580_3C5CE0_name_60(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        func_80104DA8_3C0508_name_60(i, 3, i * 60.0f - 100.0f, -20.0f, -80.0f);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010A60C_3C5D6C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010A834_3C5F94_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010AB44_3C62A4_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010AD2C_3C648C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010AEF4_3C6654_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010B048_3C67A8_name_60);

void func_8010B488_3C6BE8_name_60(void) {
    func_80104DA8_3C0508_name_60(0, 3, -70.0f, 0.0f, -80.0f);
    func_80104DA8_3C0508_name_60(1, 4, -40.0f, 0.0f, -80.0f);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010B4E0_3C6C40_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010B884_3C6FE4_name_60);

void func_8010BAF4_3C7254_name_60(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group < 2) {
            func_80104DA8_3C0508_name_60(i, 3, gPlayers[i].group * 60.0f - 100.0f, -25.0f, -80.0f);
        } else {
            func_80104DA8_3C0508_name_60(i, 4, (gPlayers[i].group - 2) * 60.0f + -50.0f, -25.0f, -80.0f);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010BBFC_3C735C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010BE6C_3C75CC_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_8011458C_3CFCEC_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_8011459C_3CFCFC_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801145B0_3CFD10_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801145C0_3CFD20_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801145D0_3CFD30_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801145E8_3CFD48_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801145FC_3CFD5C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010BFA8_3C7708_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010C284_3C79E4_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010C3A8_3C7B08_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010C634_3C7D94_name_60);

void func_8010C7F4_3C7F54_name_60(void) {
    s32 count1;
    s32 count2;
    s32 i;

    for (i = 0, count2 = 0, count1 = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            func_80104DA8_3C0508_name_60(i, 4, count2 * 60.0f + -50.0f, -50.0f, -80.0f);
            count2++;
        } else {
            func_80104DA8_3C0508_name_60(i, 3, count1 * 60.0f - 100.0f, -50.0f, -80.0f);
            count1++;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010C904_3C8064_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010CB10_3C8270_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010CCB4_3C8414_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010CE78_3C85D8_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010D070_3C87D0_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010D3D0_3C8B30_name_60);

void func_8010D6C0_3C8E20_name_60(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        func_80104DA8_3C0508_name_60(i, 3, i * 55.0f - 80.0f, -40.0f, -80.0f);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010D74C_3C8EAC_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114620_3CFD80_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114634_3CFD94_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114648_3CFDA8_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114658_3CFDB8_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114668_3CFDC8_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114680_3CFDE0_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114698_3CFDF8_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010D994_3C90F4_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010DC98_3C93F8_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010DF64_3C96C4_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010E11C_3C987C_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801146C0_3CFE20_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801146CC_3CFE2C_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801146D8_3CFE38_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801146E4_3CFE44_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801146F0_3CFE50_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801146FC_3CFE5C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010E454_3C9BB4_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010E6A0_3C9E00_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114708_3CFE68_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010EC90_3CA3F0_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010EDD4_3CA534_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114714_3CFE74_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114720_3CFE80_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_8011472C_3CFE8C_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114738_3CFE98_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114744_3CFEA4_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114750_3CFEB0_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010F01C_3CA77C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010F480_3CABE0_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010F63C_3CAD9C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010F6C8_3CAE28_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010FA50_3CB1B0_name_60);

void func_8010FCC8_3CB428_name_60(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i < 2) {
            func_80104DA8_3C0508_name_60(i, 3, i * 100.0f - 90.0f, 20.0f, -80.0f);
        } else {
            func_80104DA8_3C0508_name_60(i, 3, (i - 2.0f) * 100.0f - 40.0f, -20.0f, -80.0f);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_8010FDA8_3CB508_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_801100BC_3CB81C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_801102F4_3CBA54_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_801105D4_3CBD34_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80110700_3CBE60_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80110858_3CBFB8_name_60);

void func_80110A84_3CC1E4_name_60(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group < 2) {
            func_80104DA8_3C0508_name_60(i, 3, gPlayers[i].group * 90.0f - 100.0f, -50.0f, -80.0f);
        } else {
            func_80104DA8_3C0508_name_60(i, 4, (gPlayers[i].group - 2) * 90.0f + -80.0f, -50.0f, -80.0f);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80110B7C_3CC2DC_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114780_3CFEE0_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114794_3CFEF4_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801147A8_3CFF08_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801147BC_3CFF1C_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801147D0_3CFF30_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801147E4_3CFF44_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_801147FC_3CFF5C_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114810_3CFF70_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114824_3CFF84_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_80114838_3CFF98_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_8011484C_3CFFAC_name_60);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_60_name/3BDF60", D_8011485C_3CFFBC_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80110DA8_3CC508_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80110F7C_3CC6DC_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80111228_3CC988_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80111430_3CCB90_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_801116F0_3CCE50_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_801118C8_3CD028_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80111A90_3CD1F0_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80111BCC_3CD32C_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80112100_3CD860_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80112158_3CD8B8_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80112610_3CDD70_name_60);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_60_name/3BDF60", func_80112818_3CDF78_name_60);

void func_80112B8C_3CE2EC_name_60(void *ptr) {
    func_8010A2B0_3C5A10_name_60(ptr);
}

void func_80112BA8_3CE308_name_60(void *ptr) {
    func_80109988_3C50E8_name_60(ptr);
}

void func_80112BC4_3CE324_name_60(void *ptr) {
    func_80109A04_3C5164_name_60(ptr);
}

void func_80112BE0_3CE340_name_60(void) {
    D_80114A80_3D01E0_name_60 = D_80114AC4_3D0224_name_60 - 29;
    func_8010A45C_3C5BBC_name_60();
}
