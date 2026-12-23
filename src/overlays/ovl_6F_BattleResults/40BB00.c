#include "common.h"
#include "game/mgplayer.h"

#define MODEL(id) D_800FC834_FD434[id]

#define ESP_MODEL(id) D_800F86D8_F92D8[id].unk00

typedef struct ResultCoinWork {
    /* 0x00 */ f32 gravity;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 top;
    /* 0x0C */ f32 moveX;
    /* 0x10 */ s32 rumble;
    /* 0x14 */ s32 player;
} ResultCoinWork;

#define SPR_SHOW(group, member, scale)               \
    if ((scale) != 0.0f) {                           \
        SprAttrReset(group, member, 0x8000);         \
    } else {                                         \
        SprAttrSet(group, member, 0x8000);           \
    }

void func_80103518_40C818_BattleResults(omObjData *obj);
void func_801052D8_40E5D8_BattleResults(void);

extern UnkStruct_800CBB60 *D_800F86D8_F92D8;
extern u16 D_800F9208_F9E08;
extern s32 D_80105700_40EA00_BattleResults[];
extern Vec D_80105710_40EA10_BattleResults[];
extern f32 D_80105740_40EA40_BattleResults[];
extern s32 D_80105750_40EA50_BattleResults[][4];
extern s32 D_801057D0_40EAD0_BattleResults[][4];
extern s32 D_80105800_40EB00_BattleResults[];
extern s32 D_80105850_40EB50_BattleResults[];
extern s32 D_80105868_40EB68_BattleResults[];
extern s32 D_80105880_40EB80_BattleResults;
extern s32 D_80105884_40EB84_BattleResults;
extern s32 D_80105888_40EB88_BattleResults[];
extern s32 D_80105898_40EB98_BattleResults[];
extern s32 D_80105960_40EC60_BattleResults[];
extern s32 D_80105970_40EC70_BattleResults[];
extern s32 D_80105980_40EC80_BattleResults[];
extern s32 D_80105990_40EC90_BattleResults[];
extern s32 D_801059A0_40ECA0_BattleResults[];
extern s32 D_801059B0_40ECB0_BattleResults;
extern s32 D_801059B4_40ECB4_BattleResults;
extern s32 D_801059B8_40ECB8_BattleResults;
extern s32 D_801059BC_40ECBC_BattleResults;
extern s32 D_801059C0_40ECC0_BattleResults;
extern Vec D_801059C8_40ECC8_BattleResults[];
extern s32 D_801059F8_40ECF8_BattleResults[];
extern s32 D_80105A08_40ED08_BattleResults[];
extern s32 D_80105A18_40ED18_BattleResults;
extern s32 D_80105A1C_40ED1C_BattleResults;
extern s32 D_80105A20_40ED20_BattleResults;
extern s32 D_80105A28_40ED28_BattleResults[];
extern s32 D_80105A38_40ED38_BattleResults[];
extern s32 D_80105A48_40ED48_BattleResults[];
extern s32 D_80105A58_40ED58_BattleResults[];
extern s32 D_80105A6C_40ED6C_BattleResults;
extern s32 D_80105A70_40ED70_BattleResults;
void func_8001A708_1B308(u16 espId, u16 attr);
void func_8002C628_2D228(s16 model, s16 parent, const char *name);
u16 func_8002109C_21C9C(s16 arg0, u16 arg1);
void func_800212A4_21EA4(s16 arg0);
void func_800798F8_7A4F8(s32 seNo, s32 pan);
s16 func_800797DC_7A3DC(s16 seNo, s16 player);

void func_80104D30_40E030_BattleResults(f32 scale);

void func_80102800_40BB00_BattleResults(void) {
    s32 camIndex;

    func_80020D20_21920(64);
    omInitObjMan(30, 10);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, func_80079E60_7AA60), 0xA0);
    func_80018E30_19A30(1);
    camIndex = func_80018E78_19A78();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 15.0f, 500.0f, 5000.0f);
    D_800FA610_FB210 = 2300.0f;
    D_800FD474_FE074.x = 0.0f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_8010274C_10334C.x = 0.0f;
    D_8010274C_10334C.y = 0.0f;
    D_8010274C_10334C.z = 0.0f;
    func_80026D28_27928(2);
    func_80026DAC_279AC(0, 16, 16, 16);
    omAddObj(10, 0, 0, -1, func_80103518_40C818_BattleResults);
    omAddPrcObj(func_801052D8_40E5D8_BattleResults, 0x1001, 0x800, 0);
    PlayMusic(21);
    InitFadeIn(0, 16);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6F_BattleResults/40BB00", func_8010299C_40BC9C_BattleResults);

void func_80102E3C_40C13C_BattleResults(s32 player, f32 x, f32 y) {
    D_801059C8_40ECC8_BattleResults[player].x = x;
    D_801059C8_40ECC8_BattleResults[player].y = y;
}

void func_80102E64_40C164_BattleResults(s32 player, f32 x, f32 y) {
    D_801059C8_40ECC8_BattleResults[player].x += x;
    D_801059C8_40ECC8_BattleResults[player].y += y;
}

s32 func_80102EBC_40C1BC_BattleResults(s32 player) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_80105A08_40ED08_BattleResults[i] == player) {
            break;
        }
    }
    if (i >= 4) {
        osSyncPrintf("mresult.c: ranking error2\n");
        while (TRUE) {
        }
    }
    return i;
}

void func_80102F24_40C224_BattleResults(void) {
    HmfModel *model;
    s32 place;
    s32 i;

    for (i = 0; i < 4; i++) {
        place = func_80102EBC_40C1BC_BattleResults(i);
        model = &MODEL(D_80105960_40EC60_BattleResults[place]);
        func_80029714_2A314(D_80105980_40EC80_BattleResults[i], model->pos.x + D_80105740_40EA40_BattleResults[place] + D_801059C8_40ECC8_BattleResults[i].x, model->pos.y + 17.0f + D_801059C8_40ECC8_BattleResults[i].y - D_801059F8_40ECF8_BattleResults[i] * 2.0f, model->pos.z - 100.0f + D_801059C8_40ECC8_BattleResults[i].z);
        func_80029714_2A314(D_80105990_40EC90_BattleResults[i], model->pos.x + D_80105740_40EA40_BattleResults[place] + D_801059C8_40ECC8_BattleResults[i].x + (50.0f - i * 4.0f), model->pos.y + 36.0f + D_801059C8_40ECC8_BattleResults[i].y, model->pos.z - 200.0f + D_801059C8_40ECC8_BattleResults[i].z);
    }
}

void func_80103138_40C438_BattleResults(omObjData *obj) {
    ResultCoinWork *work = obj->data;
    s32 item = obj->work[1];
    s32 effect = obj->work[3];
    HmfModel *itemModel = &MODEL(ESP_MODEL(item));
    HmfModel *model;

    switch (obj->work[0]) {
        case 0:
            if (--obj->work[2] == 0xFF) {
                obj->work[0] = 1;
            }
            break;
        case 1:
            model = &MODEL(D_801059B0_40ECB0_BattleResults);
            func_80029714_2A314(ESP_MODEL(item), model->pos.x + 50.0f, model->pos.y, model->pos.z - 10.0f);
            func_800298A4_2A4A4(ESP_MODEL(item), 4, 0);
            work->gravity = 1.0f;
            work->speed = 0.0f;
            obj->work[0] = 2;
            break;
        case 2:
            work->speed -= work->gravity;
            work->gravity += 0.05f;
            if (itemModel->pos.y < work->top) {
                obj->work[0] = 3;
            }
            break;
        case 3:
            func_8007959C_7A19C(9);
            func_800212A4_21EA4(effect);
            func_80021160_21D60(effect, 4, 4);
            func_80021250_21E50(effect, 255, 255, 190);
            func_80029714_2A314(ESP_MODEL(effect), itemModel->pos.x, itemModel->pos.y, itemModel->pos.z);
            func_800297E8_2A3E8(ESP_MODEL(effect), 2.5f, 2.5f, 2.5f);
            if (work->rumble != 0) {
                func_80079D10_7A910(work->player, 5, 0, 5);
            }
            func_800298A4_2A4A4(ESP_MODEL(item), 4, 4);
            omDelObj(obj);
            return;
    }
    func_80029714_2A314(ESP_MODEL(item), itemModel->pos.x, itemModel->pos.y + work->speed, 800.0f);
}

s32 func_8010342C_40C72C_BattleResults(s32 delay, f32 top, s32 rumble, s32 player) {
    omObjData *obj;
    ResultCoinWork *work;
    s32 item;
    s32 effect;

    item = func_8002109C_21C9C(D_801059BC_40ECBC_BattleResults, 8);
    effect = func_8002109C_21C9C(D_801059C0_40ECC0_BattleResults, 8);
    obj = omAddObj(200, 0, 0, -1, func_80103138_40C438_BattleResults);
    obj->data = func_80027154_27D54(sizeof(ResultCoinWork), 0x7918);
    func_800B0EF0_B1AF0(obj->data, 0, sizeof(ResultCoinWork));
    work = obj->data;
    work->top = top;
    work->rumble = rumble;
    work->player = player;
    obj->work[0] = 0;
    obj->work[1] = item;
    obj->work[2] = delay;
    obj->work[3] = effect;
    return item;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6F_BattleResults/40BB00", func_80103518_40C818_BattleResults);

void func_80103E60_40D160_BattleResults(s16 id, f32 y) {
    HmfModel *model = &MODEL(id);

    func_80029714_2A314(id, model->pos.x, model->pos.y + y, model->pos.z);
}

f32 func_80103EB4_40D1B4_BattleResults(s16 id) {
    HmfModel *model = &MODEL(id);

    return model->pos.y;
}

void func_80103EDC_40D1DC_BattleResults(omObjData *obj) {
    f32 speed = 0.0f;

    switch (obj->work[2]) {
        case 0:
            speed = 7.0f;
            break;
        case 1:
            speed = 5.0f;
            break;
        case 2:
            speed = 3.0f;
            break;
        case 3:
            speed = 1.0f;
            break;
    }
    func_80103E60_40D160_BattleResults(D_80105960_40EC60_BattleResults[obj->work[0]], speed);
    func_80103E60_40D160_BattleResults(D_80105970_40EC70_BattleResults[obj->work[0]], speed);
    if (obj->work[1]-- <= 0) {
        omDelObj(obj);
    }
}

void func_80103FD8_40D2D8_BattleResults(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_80102E64_40C164_BattleResults(i, 0.0f, (f32)obj->work[3] / obj->work[2]);
    }
    if (obj->work[1]-- <= 0) {
        omDelObj(obj);
    }
}

void func_80104064_40D364_BattleResults(void) {
    func_800298A4_2A4A4(D_801059B4_40ECB4_BattleResults, 4, 4);
    func_800298A4_2A4A4(D_801059B4_40ECB4_BattleResults, 0x4000, 0);
    func_800298A4_2A4A4(D_801059B8_40ECB8_BattleResults, 0x4000, 0x4000);
    func_800298A4_2A4A4(D_801059B8_40ECB8_BattleResults, 4, 0);
    func_8002C9C0_2D5C0(D_801059B0_40ECB0_BattleResults, D_80105A1C_40ED1C_BattleResults);
    func_80029E80_2AA80(D_801059B0_40ECB0_BattleResults, 0, 2);
}

void func_801040F8_40D3F8_BattleResults(s32 count, f32 y, s32 player) {
    f32 top = y + 250.0f;

    switch (count) {
        case 5:
            func_8010342C_40C72C_BattleResults(0, top, 0, player);
            func_8010342C_40C72C_BattleResults(8, top, 0, player);
        case 3:
            func_8010342C_40C72C_BattleResults(2, top, 0, player);
            func_8010342C_40C72C_BattleResults(6, top, 0, player);
        case 1:
            func_8010342C_40C72C_BattleResults(4, top, 1, player);
            break;
    }
}

void func_801041C0_40D4C0_BattleResults(omObjData *obj, s32 place) {
    s32 player = D_80105A08_40ED08_BattleResults[place];
    s32 count;

    if (D_80105A58_40ED58_BattleResults[D_801059F8_40ECF8_BattleResults[player]] > 0) {
        if (++obj->work[place] == 1) {
            func_80104064_40D364_BattleResults();
        }
        switch (D_801059F8_40ECF8_BattleResults[D_80105A08_40ED08_BattleResults[place]]) {
            case 0:
                count = 5;
                break;
            case 1:
                count = 3;
                break;
            default:
                count = 1;
                break;
        }
        func_801040F8_40D3F8_BattleResults(count, func_80103EB4_40D1B4_BattleResults(D_80105960_40EC60_BattleResults[place]), player);
    }
}

void func_801042B0_40D5B0_BattleResults(omObjData *obj) {
    HmfModel *model = &MODEL(D_801059B0_40ECB0_BattleResults);

    func_80029714_2A314(D_801059B0_40ECB0_BattleResults, model->pos.x - obj->work[1], model->pos.y, model->pos.z);
    switch (obj->work[2]) {
        case 0:
            func_8007959C_7A19C(0xE8);
            obj->work[2] = 1;
            break;
        case 1:
            if (model->pos.x < D_80105710_40EA10_BattleResults[3].x + 10.0f) {
                func_801041C0_40D4C0_BattleResults(obj, 3);
                obj->work[2] = 2;
            }
            break;
        case 2:
            if (model->pos.x < D_80105710_40EA10_BattleResults[2].x + 10.0f) {
                func_801041C0_40D4C0_BattleResults(obj, 2);
                obj->work[2] = 3;
            }
            break;
        case 3:
            if (model->pos.x < D_80105710_40EA10_BattleResults[1].x + 10.0f) {
                func_801041C0_40D4C0_BattleResults(obj, 1);
                obj->work[2] = 4;
            }
            break;
        case 4:
            if (model->pos.x < D_80105710_40EA10_BattleResults[0].x + 10.0f) {
                func_801041C0_40D4C0_BattleResults(obj, 0);
                obj->work[2] = 5;
            }
            break;
    }
    if (model->pos.x < -330.0f) {
        func_800298A4_2A4A4(D_801059B0_40ECB0_BattleResults, 4, 4);
        func_800298A4_2A4A4(D_801059B8_40ECB8_BattleResults, 4, 4);
        obj->work[0] = 100;
    }
}

void func_801044AC_40D7AC_BattleResults(omObjData *obj) {
    ResultCoinWork *work = obj->data;
    s32 item = obj->work[1];
    s32 effect = obj->work[2];
    HmfModel *itemModel = &MODEL(ESP_MODEL(item));
    HmfModel *model;

    switch (obj->work[0]) {
        case 0:
            model = &MODEL(D_801059B0_40ECB0_BattleResults);
            func_80029714_2A314(ESP_MODEL(item), model->pos.x + 50.0f, model->pos.y, model->pos.z - 10.0f);
            func_800298A4_2A4A4(ESP_MODEL(item), 4, 0);
            obj->work[0] = 1;
            break;
        case 1:
            work->speed -= work->gravity;
            work->gravity += 0.05f;
            if (itemModel->pos.y < work->top) {
                obj->work[0] = 2;
            }
            break;
        case 2:
            func_8007959C_7A19C(9);
            func_800212A4_21EA4(effect);
            func_80021160_21D60(effect, 4, 4);
            func_80021250_21E50(effect, 255, 255, 190);
            func_80029714_2A314(ESP_MODEL(effect), itemModel->pos.x, itemModel->pos.y, itemModel->pos.z);
            func_800297E8_2A3E8(ESP_MODEL(effect), 2.5f, 2.5f, 2.5f);
            func_80079D10_7A910(obj->work[3], 5, 0, 5);
            func_800298A4_2A4A4(ESP_MODEL(item), 4, 4);
            D_80105A70_40ED70_BattleResults = 1;
            omDelObj(obj);
            return;
    }
    func_80029714_2A314(ESP_MODEL(item), itemModel->pos.x + work->moveX, itemModel->pos.y + work->speed, 800.0f);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6F_BattleResults/40BB00", func_80104770_40DA70_BattleResults);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6F_BattleResults/40BB00", func_801047C8_40DAC8_BattleResults);

void func_80104960_40DC60_BattleResults(omObjData *obj) {
    HmfModel *model = &MODEL(D_801059B0_40ECB0_BattleResults);

    switch (obj->work[1]) {
        case 0:
            func_800298A4_2A4A4(D_801059B0_40ECB0_BattleResults, 4, 0);
            func_8002979C_2A39C(D_801059B0_40ECB0_BattleResults, 0.0f, 90.0f, 0.0f);
            func_8002C9C0_2D5C0(D_801059B0_40ECB0_BattleResults, D_80105A18_40ED18_BattleResults);
            func_80029E80_2AA80(D_801059B0_40ECB0_BattleResults, 0, 2);
            func_8007959C_7A19C(0xE8);
            obj->work[1] = 1;
            break;
        case 1:
            func_80029714_2A314(D_801059B0_40ECB0_BattleResults, model->pos.x + 10.0f, model->pos.y, model->pos.z);
            if (D_80105710_40EA10_BattleResults[0].x < model->pos.x) {
                func_8002C9C0_2D5C0(D_801059B0_40ECB0_BattleResults, D_80105A20_40ED20_BattleResults);
                func_80029E80_2AA80(D_801059B0_40ECB0_BattleResults, 0, 2);
                obj->work[1] = 2;
                obj->work[2] = 0;
            }
            break;
        case 2:
            func_8002979C_2A39C(D_801059B0_40ECB0_BattleResults, 0.0f, 0.0f, 0.0f);
            if (obj->work[2]++ >= 5) {
                func_801047C8_40DAC8_BattleResults(D_80105A6C_40ED6C_BattleResults);
                obj->work[1] = 3;
                obj->work[2] = 0;
            }
            break;
        case 3:
            if (obj->work[2]++ >= 7) {
                func_8002979C_2A39C(D_801059B0_40ECB0_BattleResults, 0.0f, -90.0f, 0.0f);
                func_8002C9C0_2D5C0(D_801059B0_40ECB0_BattleResults, D_80105A18_40ED18_BattleResults);
                func_80029E80_2AA80(D_801059B0_40ECB0_BattleResults, 0, 2);
                obj->work[1] = 4;
            }
            break;
        case 4:
            func_80029714_2A314(D_801059B0_40ECB0_BattleResults, model->pos.x - 10.0f, model->pos.y, model->pos.z);
            if (model->pos.x < -330.0f) {
                func_800298A4_2A4A4(D_801059B0_40ECB0_BattleResults, 4, 4);
                obj->work[0] = 100;
            }
            break;
    }
}

void func_80104BAC_40DEAC_BattleResults(s32 id, s32 player) {
    HmfModel *model = &MODEL(D_80105980_40EC80_BattleResults[player]);

    func_80029714_2A314(id, model->pos.x, model->pos.y, model->pos.z + 50.0f);
}

void func_80104C14_40DF14_BattleResults(omObjData *obj) {
    s32 id = D_801059A0_40ECA0_BattleResults[obj->work[1]];
    HmfData *data = MODEL(id).hmf;
    s32 i;

    func_800298A4_2A4A4(id, 4, 0);
    for (i = 0; i < data->unk10; i++) {
        data->unk60[i].unk20 += 15;
    }
    if (--obj->work[0] == 0xFF) {
        for (i = 0; i < data->unk10; i++) {
            data->unk60[i].unk20 = 0x99;
        }
        omDelObj(obj);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6F_BattleResults/40BB00", func_80104D30_40E030_BattleResults);

void func_801052D8_40E5D8_BattleResults(void) {
    omObjData *obj;
    s32 i;
    s32 player;
    f32 scale;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(100, 0, 0, -1, func_80103EDC_40D1DC_BattleResults);
        obj->work[0] = i;
        obj->work[1] = 10;
        obj->work[2] = D_801059F8_40ECF8_BattleResults[D_80105A08_40ED08_BattleResults[i]];
    }
    obj = omAddObj(200, 0, 0, -1, func_80103FD8_40D2D8_BattleResults);
    obj->work[1] = 15;
    obj->work[2] = 15;
    obj->work[3] = 150;
    for (i = 0; i < 15; i++) {
        func_80102F24_40C224_BattleResults();
        HuPrcVSleep();
    }
    obj = omAddObj(200, 0, 0, -1, func_801042B0_40D5B0_BattleResults);
    obj->work[1] = 10;
    obj->work[2] = 0;
    obj->work[3] = 0;
    while (obj->work[0] != 100) {
        func_80102F24_40C224_BattleResults();
        HuPrcVSleep();
    }
    omDelObj(obj);
    HuPrcVSleep();
    if (D_80105A6C_40ED6C_BattleResults != -1) {
        D_80105A70_40ED70_BattleResults = 0;
        obj = omAddObj(200, 0, 0, -1, func_80104960_40DC60_BattleResults);
        obj->work[1] = 0;
        while (D_80105A70_40ED70_BattleResults == 0) {
            func_80102F24_40C224_BattleResults();
            HuPrcVSleep();
        }
        omDelObj(obj);
        HuPrcVSleep();
    }
    for (scale = 0.0f; scale < 1.0f; scale += 1.0f / 15.0f) {
        func_80104D30_40E030_BattleResults(scale);
        HuPrcVSleep();
    }
    func_80104D30_40E030_BattleResults(1.0f);
    HuPrcSleep(30);
    for (scale = 1.0f; scale > 0.0f; scale -= 0.1f) {
        func_80104D30_40E030_BattleResults(scale);
        HuPrcVSleep();
    }
    func_80104D30_40E030_BattleResults(0.0f);
    for (i = 0; i < 4; i++) {
        player = D_80105A08_40ED08_BattleResults[i];
        if (D_801059A0_40ECA0_BattleResults[player] != -1) {
            obj = omAddObj(300, 0, 0, -1, func_80104C14_40DF14_BattleResults);
            obj->work[0] = 10;
            obj->work[1] = player;
            func_80104BAC_40DEAC_BattleResults(D_801059A0_40ECA0_BattleResults[player], player);
        }
        func_8002C9C0_2D5C0(D_80105980_40EC80_BattleResults[player], D_80105A28_40ED28_BattleResults[player]);
        if (D_80105A38_40ED38_BattleResults[player] != -1) {
            func_800798F8_7A4F8(func_800797DC_7A3DC(D_80105A38_40ED38_BattleResults[player], player), (s16)D_80105700_40EA00_BattleResults[i]);
        }
    }
    HuPrcSleep(90);
    func_800794A8_7A0A8(40);
    InitFadeOut(0, 20);
    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    func_8002CA48_2D648(0, 0, 0);
    omOvlKill();
    omOvlReturnEx(1);
    while (TRUE) {
        HuPrcVSleep();
    }
}
