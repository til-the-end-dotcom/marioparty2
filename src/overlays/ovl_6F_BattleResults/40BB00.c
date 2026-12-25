/*
 * The results of a battle minigame: the four players rise on boxes by their place, a Goomba flies over them and lets
 * the coins of the pot fall. What cannot be divided goes to a random player.
 * Mario Party 3 has the same screen (overlay mgresultbattle).
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "libfuncs.h"
#include "game/hmfman.h"
#include "game/board.h"
#include "game/careffect.h"

#define MODEL(id) HmfModelData[id]
#define ESP_MODEL(id) HmfSprData[id].model
#define ABS_GE(x, limit) (((x) >= 0) ? ((x) >= (limit)) : (-(x) >= (limit)))
#define SPR_SHOW(group, member, scale)               \
    if ((scale) != 0.0f) {                           \
        SprAttrReset(group, member, HUSPR_ATTR_DISPOFF);         \
    } else {                                         \
        SprAttrSet(group, member, HUSPR_ATTR_DISPOFF);           \
    }

typedef struct ResultCoinWork {
    /* 0x00 */ f32 gravity;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 top;
    /* 0x0C */ f32 moveX;
    /* 0x10 */ s32 rumble;
    /* 0x14 */ s32 player;
} ResultCoinWork;

typedef struct ResultRank {
    /* 0x00 */ s32 player[4];
    /* 0x10 */ s32 point[4];
} ResultRank; // sizeof 0x20

extern s32 mgResultBattle_SePanTbl[]; // from which side a sound is heard
extern Vec mgResultBattle_PlacePos[]; // places of the platforms
extern f32 mgResultBattle_PlaceShiftX[]; // how far each player is moved to the side
extern s32 mgResultBattle_RankTbl[][4]; // the ways in which places can be shared
extern s32 mgResultBattle_ShareTbl[][4]; // part of the coins for each place, in percent
extern s32 mgResultBattle_WinMotionFile[]; // winning motion of each character
extern s32 mgResultBattle_LoseMotionFile[]; // losing motion of each character
extern s32 mgResultBattle_ShadowModel; // first of the shadows, to be copied
extern s32 mgResultBattle_WinEffectModel; // first of the effects, to be copied
extern s32 mgResultBattle_NumPosX[]; // x of the numbers
extern s32 mgResultBattle_NumPosY[]; // y of the numbers
extern s32 mgResultBattle_PlatformModels[]; // the platforms
extern s32 mgResultBattle_PlatformShadowModels[]; // something at each platform
extern s32 mgResultBattle_PlayerModels[]; // the players
extern s32 mgResultBattle_ShadowModels[]; // shadows of the players
extern s32 mgResultBattle_WinEffectModels[]; // effects of the winners, or -1
extern s32 mgResultBattle_GuideModel; // the guide of the battle minigames
extern s32 mgResultBattle_BagModelA; // bag in the hand of the guide
extern s32 mgResultBattle_BagModelB; // the open bag
extern s32 mgResultBattle_CoinSprModel; // the coins
extern s32 mgResultBattle_CoinEffectModel; // glitter of the coins
extern Vec mgResultBattle_PlayerOfs[]; // how far each player is moved
extern s32 mgResultBattle_PlayerRank[]; // place of each player
extern s32 mgResultBattle_PlaceOrder[]; // players in the order of the places
extern s32 mgResultBattle_GuideMotionA; // motion of the guide
extern s32 mgResultBattle_GuideMotionB; // the guide opens the bag
extern s32 mgResultBattle_GuideMotionC; // the guide flies
extern s32 mgResultBattle_PlayerMotions[]; // last motion of each player
extern s32 mgResultBattle_PlayerSe[]; // sound of each player, or -1
extern s32 mgResultBattle_NumGroup[]; // coins of each player as digits
extern s32 mgResultBattle_PlayerCoins[]; // coins that each player gets
extern s32 mgResultBattle_BonusPlayer; // player who gets the bonus, or -1
extern s32 mgResultBattle_BonusEndF; // the bonus coins have arrived

void mgResultBattle_ObjInit(omObjData *obj);
void mgResultBattle_Main(void);
void mgResultBattle_NumDraw(f32 scale);

// Entry of the results of a battle minigame.
void mgResultBattle_OvlEntry(void) {
    s32 camIndex;

    HmfSprInit(64);
    omInitObjMan(30, 10);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 15.0f, 500.0f, 5000.0f);
    CZoom = 2300.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = 0.0f;
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 16, 16, 16);
    omAddObj(10, 0, 0, -1, mgResultBattle_ObjInit);
    omAddPrcObj(mgResultBattle_Main, 0x1001, 0x800, 0);
    PlayMusic(21);
    InitFadeIn(0, 16);
}

// Places the four players and splits the coins.
void mgResultBattle_RankSet(void) {
    ResultRank rank;
    s32 total;
    s32 step;
    s32 place;
    s32 count;

    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        rank.point[i] = 10 - gPlayers[i].coins_mg_bonus;
    }
    for (i = 0; i < 4; i++) {
        rank.player[i] = i;
    }
    for (i = 4; i >= 2; i--) {
        for (count = 0, j = 1; j < i; j++, count++) {
            if (rank.point[rank.player[count]] < rank.point[rank.player[j]]) {
                total = rank.player[count];
                rank.player[count] = rank.player[j];
                rank.player[j] = total;
            }
        }
    }
    mgResultBattle_PlayerRank[rank.player[0]] = 0;
    for (i = 0, place = 0, step = 1, j = 1; i < 3; i++, j++) {
        if (rank.point[rank.player[i]] > rank.point[rank.player[j]]) {
            place += step;
            mgResultBattle_PlayerRank[rank.player[j]] = place;
            step = 1;
        } else {
            mgResultBattle_PlayerRank[rank.player[j]] = place;
            step++;
        }
    }
    for (i = 0, count = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (mgResultBattle_PlayerRank[j] == i) {
                mgResultBattle_PlaceOrder[count] = j;
                count++;
            }
        }
    }
    if (count > 4) {
        osSyncPrintf("mresult.c: ranking error\n");
        while (TRUE) {
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            if (mgResultBattle_RankTbl[i][j] != mgResultBattle_PlayerRank[mgResultBattle_PlaceOrder[j]]) {
                break;
            }
        }
        if (j >= 4) {
            break;
        }
    }
    if (i >= 8) {
        osSyncPrintf("mresult.c: ranking error3\n");
        while (TRUE) {
        }
    }
    for (j = 0; j < 4; j++) {
        if (i == 3) {
            if (mgResultBattle_ShareTbl[i][j] == 33) {
                mgResultBattle_PlayerCoins[j] = mbBattleCoins / 3;
            } else {
                mgResultBattle_PlayerCoins[j] = 0;
            }
        } else {
            mgResultBattle_PlayerCoins[j] = mbBattleCoins * mgResultBattle_ShareTbl[i][j] / 100;
        }
    }
    total = 0;
    for (j = 0; j < 4; j++) {
        total += mgResultBattle_PlayerCoins[mgResultBattle_PlayerRank[j]];
    }
    if (mbBattleCoins < total) {
        osSyncPrintf("mresult.c: coin error\n");
        while (TRUE) {
        }
    }
    mgResultBattle_PlayerCoins[4] = mbBattleCoins - total;
    if (mgResultBattle_PlayerCoins[4] > 0) {
        mgResultBattle_BonusPlayer = rand8() & 3;
    }
    for (j = 0; j < 4; j++) {
        gPlayers[j].coins_mg = 0;
        gPlayers[j].coins_mg_bonus = mgResultBattle_PlayerCoins[mgResultBattle_PlayerRank[j]];
        if (mgResultBattle_BonusPlayer == j) {
            gPlayers[j].coins_mg_bonus += mgResultBattle_PlayerCoins[4];
        }
    }
}

// Place of a player on the box.
void mgResultBattle_PlayerOfsSet(s32 player, f32 x, f32 y) {
    mgResultBattle_PlayerOfs[player].x = x;
    mgResultBattle_PlayerOfs[player].y = y;
}

// Moves that place.
void mgResultBattle_PlayerOfsAdd(s32 player, f32 x, f32 y) {
    mgResultBattle_PlayerOfs[player].x += x;
    mgResultBattle_PlayerOfs[player].y += y;
}

// Which box a player stands on.
s32 mgResultBattle_PlayerPosGet(s32 player) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mgResultBattle_PlaceOrder[i] == player) {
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

// Places the four figures and their shadows.
void mgResultBattle_PlayerUpdate(void) {
    HmfModel *model;
    s32 place;
    s32 i;

    for (i = 0; i < 4; i++) {
        place = mgResultBattle_PlayerPosGet(i);
        model = &MODEL(mgResultBattle_PlatformModels[place]);
        Hu3DModelPosSet(mgResultBattle_PlayerModels[i], model->pos.x + mgResultBattle_PlaceShiftX[place] + mgResultBattle_PlayerOfs[i].x, model->pos.y + 17.0f + mgResultBattle_PlayerOfs[i].y - mgResultBattle_PlayerRank[i] * 2.0f, model->pos.z - 100.0f + mgResultBattle_PlayerOfs[i].z);
        Hu3DModelPosSet(mgResultBattle_ShadowModels[i], model->pos.x + mgResultBattle_PlaceShiftX[place] + mgResultBattle_PlayerOfs[i].x + (50.0f - i * 4.0f), model->pos.y + 36.0f + mgResultBattle_PlayerOfs[i].y, model->pos.z - 200.0f + mgResultBattle_PlayerOfs[i].z);
    }
}

// A coin falls on a player.
void mgResultBattle_CoinDropMain(omObjData *obj) {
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
            model = &MODEL(mgResultBattle_GuideModel);
            Hu3DModelPosSet(ESP_MODEL(item), model->pos.x + 50.0f, model->pos.y, model->pos.z - 10.0f);
            Hu3DModelAttrChange(ESP_MODEL(item), HU3D_ATTR_DISPOFF, 0);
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
            HuAudFXPlay(9);
            HmfSprRestart(effect);
            HmfSprAttrChange(effect, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
            HmfSprColorSet(effect, 255, 255, 190);
            Hu3DModelPosSet(ESP_MODEL(effect), itemModel->pos.x, itemModel->pos.y, itemModel->pos.z);
            Hu3DModelScaleSet(ESP_MODEL(effect), 2.5f, 2.5f, 2.5f);
            if (work->rumble != 0) {
                omVibrate(work->player, 5, 0, 5);
            }
            Hu3DModelAttrChange(ESP_MODEL(item), HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            omDelObj(obj);
            return;
    }
    Hu3DModelPosSet(ESP_MODEL(item), itemModel->pos.x, itemModel->pos.y + work->speed, 800.0f);
}

// Drops a coin after a delay.
s32 mgResultBattle_CoinDropCreate(s32 delay, f32 top, s32 rumble, s32 player) {
    omObjData *obj;
    ResultCoinWork *work;
    s32 item;
    s32 effect;

    item = HmfSprModelLink(mgResultBattle_CoinSprModel, 8);
    effect = HmfSprModelLink(mgResultBattle_CoinEffectModel, 8);
    obj = omAddObj(200, 0, 0, -1, mgResultBattle_CoinDropMain);
    obj->data = HuMemAllocTag(sizeof(ResultCoinWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(ResultCoinWork));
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

// Loads boxes, players, Bowser's helper, coins and digits.
void mgResultBattle_ObjInit(omObjData *obj) {
    EspData *sprite;
    HmfData *hmf;
    void *data;
    s32 file;
    s32 i;
    s32 j;
    s32 esp;
    s32 anim;
    s16 numAnim;
    s32 group;

    for (i = 0; i < 4; i++) {
        mgResultBattle_PlayerOfs[i].x = 0.0f;
        mgResultBattle_PlayerOfs[i].y = 0.0f;
        mgResultBattle_PlayerOfs[i].z = 0.0f;
    }
    mgResultBattle_BonusPlayer = -1;
    mgResultBattle_RankSet();
    anim = espFileLoad(0xC0009);
    esp = InitEspriteSlot(anim, 0, 0);
    espPosSet(esp, 160, 120);
    espAttrSet(esp, 0x4000);
    sprite = &espData[esp];
    SprAttrReset(sprite->sprGrp, 0, HUSPR_ATTR_XLU);
    anim = espFileLoad(0xC000A);
    esp = InitEspriteSlot(anim, 0, 0);
    espPosSet(esp, 160, 225);
    sprite = &espData[esp];
    SprAttrReset(sprite->sprGrp, 0, HUSPR_ATTR_XLU);
    for (i = 0; i < 4; i++) {
        mgResultBattle_PlatformModels[i] = ModelRead((mgResultBattle_PlayerRank[mgResultBattle_PlaceOrder[i]] + 2) | 0xC0000, 0x299);
        Hu3DModelPosSet(mgResultBattle_PlatformModels[i], mgResultBattle_PlacePos[i].x, mgResultBattle_PlacePos[i].y, mgResultBattle_PlacePos[i].z);
        mgResultBattle_PlatformShadowModels[i] = ModelRead(0xC000C, 0x299);
        Hu3DModelVtxBufferCopy(mgResultBattle_PlatformShadowModels[i]);
        Hu3DModelPosSet(mgResultBattle_PlatformShadowModels[i], mgResultBattle_PlacePos[i].x, mgResultBattle_PlacePos[i].y, mgResultBattle_PlacePos[i].z - 100.0f);
    }
    for (i = 0; i < 4; i++) {
        mgResultBattle_PlayerModels[i] = ModelRead(CharFileNoTbl[gPlayers[i].character].motionDir | CharFileNoTbl[gPlayers[i].character].model[0], 0x299);
        Hu3DMotionAttrChange(mgResultBattle_PlayerModels[i], 0, HU3D_MOTATTR_LOOP);
        if (mgResultBattle_PlayerCoins[mgResultBattle_PlayerRank[i]] > 0 || mgResultBattle_BonusPlayer == i) {
            file = mgResultBattle_WinMotionFile[gPlayers[i].character];
            mgResultBattle_PlayerSe[i] = 0x103;
        } else {
            file = mgResultBattle_LoseMotionFile[gPlayers[i].character];
            mgResultBattle_PlayerSe[i] = -1;
        }
        mgResultBattle_PlayerMotions[i] = Hu3DMotionCreate(DataRead(file | CharFileNoTbl[gPlayers[i].character].motionDir), 0x18);
        Hu3DModelScaleSet(mgResultBattle_PlayerModels[i], 0.5f, 0.5f, 0.5f);
        mgResultBattle_PlayerOfsSet(i, 0.0f, 0.0f);
        if (mgResultBattle_ShadowModel == 0x80) {
            mgResultBattle_ShadowModel = mgResultBattle_ShadowModels[i] = ModelRead(0xC000B, 0x29D);
        } else {
            mgResultBattle_ShadowModels[i] = Hu3DModelLink(mgResultBattle_ShadowModel);
        }
    }
    mgResultBattle_GuideModel = ModelRead(0x800A6, 0x299);
    mgResultBattle_GuideMotionA = Hu3DMotionCreate(DataRead(0x800A8), 0x18);
    mgResultBattle_GuideMotionB = Hu3DMotionCreate(DataRead(0x800A9), 0x18);
    mgResultBattle_GuideMotionC = MODEL(mgResultBattle_GuideModel).motionNo;
    Hu3DMotionSet(mgResultBattle_GuideModel, mgResultBattle_GuideMotionA);
    Hu3DMotionAttrChange(mgResultBattle_GuideModel, 0, HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(mgResultBattle_GuideModel, 0.5f, 0.5f, 0.5f);
    Hu3DModelRotSet(mgResultBattle_GuideModel, 0.0f, -90.0f, 0.0f);
    Hu3DModelPosSet(mgResultBattle_GuideModel, 300.0f, 125.0f, 700.0f);
    mgResultBattle_BagModelA = ModelRead(0xC0006, 0x299);
    Hu3DModelHookSet(mgResultBattle_BagModelA, mgResultBattle_GuideModel, "item_hook");
    Hu3DModelAttrChange(mgResultBattle_BagModelA, HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    mgResultBattle_BagModelB = ModelRead(0xC0007, 0x29D);
    Hu3DModelHookSet(mgResultBattle_BagModelB, mgResultBattle_GuideModel, "item_hook");
    data = DataRead(0xE);
    mgResultBattle_CoinSprModel = HmfSprModelCreate(data, 0x29D, 8);
    DataClose(data);
    HmfModelObjAttrSet(ESP_MODEL(mgResultBattle_CoinSprModel), 0x70000000, 0x70000000);
    Hu3DModelScaleSet(ESP_MODEL(mgResultBattle_CoinSprModel), 1.0f, 1.0f, 1.0f);
    data = DataRead(0x14);
    mgResultBattle_CoinEffectModel = HmfSprModelCreate(data, 0x29D, 8);
    DataClose(data);
    HmfModelObjAttrSet(ESP_MODEL(mgResultBattle_CoinEffectModel), 0x70000000, 0x70000000);
    for (i = 0; i < 4; i++) {
        if (mgResultBattle_PlayerCoins[mgResultBattle_PlayerRank[i]] > 0 || mgResultBattle_BonusPlayer == i) {
            mgResultBattle_WinEffectModel = mgResultBattle_WinEffectModels[i] = ModelRead(0xC0008, 0x28D);
            HmfModelObjAttrSet(mgResultBattle_WinEffectModels[i], 0x10000, 0x10000);
            hmf = MODEL(mgResultBattle_WinEffectModels[i]).hmf;
            for (j = 0; j < hmf->matNum; j++) {
                hmf->materials[j].attr |= 5;
                hmf->materials[j].tpLvl = 0;
            }
            Hu3DModelRemakeStatic(mgResultBattle_WinEffectModels[i]);
            Hu3DModelDynamicFree(mgResultBattle_WinEffectModels[i]);
        } else {
            mgResultBattle_WinEffectModels[i] = -1;
        }
    }
    anim = espFileLoad(0xC0000);
    numAnim = espFileLoad(0xC000D);
    for (i = 0; i < 4; i++) {
        mgResultBattle_NumGroup[i] = group = SprCreate(5, 5);
        SprAnimSet(group, 0, anim, 0);
        HuSprParentSet(group, 0, -1);
        SprAttrSet(group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        for (j = 0; j < 4; j++) {
            SprAnimSet(group, j + 1, numAnim, 0);
            HuSprParentSet(group, j + 1, 0);
            HuSprAnmModeSet(group, j + 1, HUSPR_ANM_FRAMES);
            HuSprAnmSpeedSet(group, j + 1, 0.0f);
            SprAttrSet(group, j + 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        }
    }
    omDelObj(obj);
}

// Moves a model up.
void mgResultBattle_ModelPosYAdd(s16 id, f32 y) {
    HmfModel *model = &MODEL(id);

    Hu3DModelPosSet(id, model->pos.x, model->pos.y + y, model->pos.z);
}

// Height of a model.
f32 mgResultBattle_ModelPosYGet(s16 id) {
    HmfModel *model = &MODEL(id);

    return model->pos.y;
}

// The box of a player rises by the place.
void mgResultBattle_BoxRiseMain(omObjData *obj) {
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
    mgResultBattle_ModelPosYAdd(mgResultBattle_PlatformModels[obj->work[0]], speed);
    mgResultBattle_ModelPosYAdd(mgResultBattle_PlatformShadowModels[obj->work[0]], speed);
    if (obj->work[1]-- <= 0) {
        omDelObj(obj);
    }
}

// The players rise with the boxes.
void mgResultBattle_PlayerRiseMain(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mgResultBattle_PlayerOfsAdd(i, 0.0f, (f32)obj->work[3] / obj->work[2]);
    }
    if (obj->work[1]-- <= 0) {
        omDelObj(obj);
    }
}

// The figure in the air opens its bag.
void mgResultBattle_BagOpenMotionSet(void) {
    Hu3DModelAttrChange(mgResultBattle_BagModelA, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(mgResultBattle_BagModelA, HU3D_ATTR_HOOK, 0);
    Hu3DModelAttrChange(mgResultBattle_BagModelB, HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DModelAttrChange(mgResultBattle_BagModelB, HU3D_ATTR_DISPOFF, 0);
    Hu3DMotionSet(mgResultBattle_GuideModel, mgResultBattle_GuideMotionB);
    Hu3DMotionAttrChange(mgResultBattle_GuideModel, 0, HU3D_MOTATTR_LOOP);
}

// 1, 3 or 5 coins for a player.
void mgResultBattle_CoinDropSet(s32 count, f32 y, s32 player) {
    f32 top = y + 250.0f;

    switch (count) {
        case 5:
            mgResultBattle_CoinDropCreate(0, top, 0, player);
            mgResultBattle_CoinDropCreate(8, top, 0, player);
            /* fall through */
        case 3:
            mgResultBattle_CoinDropCreate(2, top, 0, player);
            mgResultBattle_CoinDropCreate(6, top, 0, player);
            /* fall through */
        case 1:
            mgResultBattle_CoinDropCreate(4, top, 1, player);
            break;
    }
}

// Drops the coins of one place.
void mgResultBattle_CoinDropCheck(omObjData *obj, s32 place) {
    s32 player = mgResultBattle_PlaceOrder[place];
    s32 count;

    if (mgResultBattle_PlayerCoins[mgResultBattle_PlayerRank[player]] > 0) {
        if (++obj->work[place] == 1) {
            mgResultBattle_BagOpenMotionSet();
        }
        switch (mgResultBattle_PlayerRank[mgResultBattle_PlaceOrder[place]]) {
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
        mgResultBattle_CoinDropSet(count, mgResultBattle_ModelPosYGet(mgResultBattle_PlatformModels[place]), player);
    }
}

// Flies over the players from right to left.
void mgResultBattle_FlyOverMain(omObjData *obj) {
    HmfModel *model = &MODEL(mgResultBattle_GuideModel);

    Hu3DModelPosSet(mgResultBattle_GuideModel, model->pos.x - obj->work[1], model->pos.y, model->pos.z);
    switch (obj->work[2]) {
        case 0:
            HuAudFXPlay(0xE8);
            obj->work[2] = 1;
            break;
        case 1:
            if (model->pos.x < mgResultBattle_PlacePos[3].x + 10.0f) {
                mgResultBattle_CoinDropCheck(obj, 3);
                obj->work[2] = 2;
            }
            break;
        case 2:
            if (model->pos.x < mgResultBattle_PlacePos[2].x + 10.0f) {
                mgResultBattle_CoinDropCheck(obj, 2);
                obj->work[2] = 3;
            }
            break;
        case 3:
            if (model->pos.x < mgResultBattle_PlacePos[1].x + 10.0f) {
                mgResultBattle_CoinDropCheck(obj, 1);
                obj->work[2] = 4;
            }
            break;
        case 4:
            if (model->pos.x < mgResultBattle_PlacePos[0].x + 10.0f) {
                mgResultBattle_CoinDropCheck(obj, 0);
                obj->work[2] = 5;
            }
            break;
    }
    if (model->pos.x < -330.0f) {
        Hu3DModelAttrChange(mgResultBattle_GuideModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(mgResultBattle_BagModelB, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->work[0] = 100;
    }
}

// The coin for the left over amount falls.
void mgResultBattle_BonusCoinMain(omObjData *obj) {
    ResultCoinWork *work = obj->data;
    s32 item = obj->work[1];
    s32 effect = obj->work[2];
    HmfModel *itemModel = &MODEL(ESP_MODEL(item));
    HmfModel *model;

    switch (obj->work[0]) {
        case 0:
            model = &MODEL(mgResultBattle_GuideModel);
            Hu3DModelPosSet(ESP_MODEL(item), model->pos.x + 50.0f, model->pos.y, model->pos.z - 10.0f);
            Hu3DModelAttrChange(ESP_MODEL(item), HU3D_ATTR_DISPOFF, 0);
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
            HuAudFXPlay(9);
            HmfSprRestart(effect);
            HmfSprAttrChange(effect, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
            HmfSprColorSet(effect, 255, 255, 190);
            Hu3DModelPosSet(ESP_MODEL(effect), itemModel->pos.x, itemModel->pos.y, itemModel->pos.z);
            Hu3DModelScaleSet(ESP_MODEL(effect), 2.5f, 2.5f, 2.5f);
            omVibrate(obj->work[3], 5, 0, 5);
            Hu3DModelAttrChange(ESP_MODEL(item), HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            mgResultBattle_BonusEndF = 1;
            omDelObj(obj);
            return;
    }
    Hu3DModelPosSet(ESP_MODEL(item), itemModel->pos.x + work->moveX, itemModel->pos.y + work->speed, 800.0f);
}

// How long the fall takes.
s32 mgResultBattle_BonusCoinTimeGet(ResultCoinWork *work, f32 startY, f32 top) {
    f32 y = startY;
    f32 speed = work->speed;
    f32 gravity = work->gravity;
    s32 count = 0;

    while (y > top) {
        speed -= gravity;
        gravity += 0.05f;
        y += speed;
        count++;
    }
    return count;
}

// Creates that coin.
s32 mgResultBattle_BonusCoinCreate(s32 player) {
    HmfModel *model = &MODEL(mgResultBattle_GuideModel);
    HmfModel *coinModel;
    ResultCoinWork *work;
    omObjData *obj;
    s32 item;
    s32 effect;
    s32 place;
    s32 time;

    item = HmfSprModelLink(mgResultBattle_CoinSprModel, 8);
    effect = HmfSprModelLink(mgResultBattle_CoinEffectModel, 8);
    obj = omAddObj(200, 0, 0, -1, mgResultBattle_BonusCoinMain);
    obj->data = HuMemAllocTag(sizeof(ResultCoinWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(ResultCoinWork));
    work = obj->data;
    place = mgResultBattle_PlayerPosGet(player);
    work->top = mgResultBattle_ModelPosYGet(mgResultBattle_PlatformModels[place]) + 250.0f;
    work->gravity = 0.0f;
    work->speed = 5.0f;
    time = mgResultBattle_BonusCoinTimeGet(work, model->pos.y, work->top);
    coinModel = &MODEL(mgResultBattle_PlatformModels[place]);
    work->moveX = (coinModel->pos.x - (model->pos.x + 50.0f)) / time;
    obj->work[0] = 0;
    obj->work[1] = item;
    obj->work[2] = effect;
    obj->work[3] = player;
    return item;
}

// Flies back and drops that coin.
void mgResultBattle_FlyBackMain(omObjData *obj) {
    HmfModel *model = &MODEL(mgResultBattle_GuideModel);

    switch (obj->work[1]) {
        case 0:
            Hu3DModelAttrChange(mgResultBattle_GuideModel, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelRotSet(mgResultBattle_GuideModel, 0.0f, 90.0f, 0.0f);
            Hu3DMotionSet(mgResultBattle_GuideModel, mgResultBattle_GuideMotionA);
            Hu3DMotionAttrChange(mgResultBattle_GuideModel, 0, HU3D_MOTATTR_LOOP);
            HuAudFXPlay(0xE8);
            obj->work[1] = 1;
            break;
        case 1:
            Hu3DModelPosSet(mgResultBattle_GuideModel, model->pos.x + 10.0f, model->pos.y, model->pos.z);
            if (mgResultBattle_PlacePos[0].x < model->pos.x) {
                Hu3DMotionSet(mgResultBattle_GuideModel, mgResultBattle_GuideMotionC);
                Hu3DMotionAttrChange(mgResultBattle_GuideModel, 0, HU3D_MOTATTR_LOOP);
                obj->work[1] = 2;
                obj->work[2] = 0;
            }
            break;
        case 2:
            Hu3DModelRotSet(mgResultBattle_GuideModel, 0.0f, 0.0f, 0.0f);
            if (obj->work[2]++ >= 5) {
                mgResultBattle_BonusCoinCreate(mgResultBattle_BonusPlayer);
                obj->work[1] = 3;
                obj->work[2] = 0;
            }
            break;
        case 3:
            if (obj->work[2]++ >= 7) {
                Hu3DModelRotSet(mgResultBattle_GuideModel, 0.0f, -90.0f, 0.0f);
                Hu3DMotionSet(mgResultBattle_GuideModel, mgResultBattle_GuideMotionA);
                Hu3DMotionAttrChange(mgResultBattle_GuideModel, 0, HU3D_MOTATTR_LOOP);
                obj->work[1] = 4;
            }
            break;
        case 4:
            Hu3DModelPosSet(mgResultBattle_GuideModel, model->pos.x - 10.0f, model->pos.y, model->pos.z);
            if (model->pos.x < -330.0f) {
                Hu3DModelAttrChange(mgResultBattle_GuideModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                obj->work[0] = 100;
            }
            break;
    }
}

// Places the effect on a player.
void mgResultBattle_EffectPosSet(s32 id, s32 player) {
    HmfModel *model = &MODEL(mgResultBattle_PlayerModels[player]);

    Hu3DModelPosSet(id, model->pos.x, model->pos.y, model->pos.z + 50.0f);
}

// Plays the effect of a winner.
void mgResultBattle_EffectMain(omObjData *obj) {
    s32 id = mgResultBattle_WinEffectModels[obj->work[1]];
    HmfData *data = MODEL(id).hmf;
    s32 i;

    Hu3DModelAttrChange(id, HU3D_ATTR_DISPOFF, 0);
    for (i = 0; i < data->objNum; i++) {
        data->objs[i].tpLvl += 15;
    }
    if (--obj->work[0] == 0xFF) {
        for (i = 0; i < data->objNum; i++) {
            data->objs[i].tpLvl = 0x99;
        }
        omDelObj(obj);
    }
}

// Shows the amounts of all players in a size.
void mgResultBattle_NumDraw(f32 scale) {
    s32 num;
    s32 group;
    s32 digit;
    s32 x;
    s32 y;
    s32 i;

    for (i = 0; i < 4; i++) {
        num = mgResultBattle_PlayerCoins[mgResultBattle_PlayerRank[mgResultBattle_PlaceOrder[i]]];
        if (mgResultBattle_BonusPlayer == mgResultBattle_PlaceOrder[i]) {
            num += mgResultBattle_PlayerCoins[4];
        }
        group = mgResultBattle_NumGroup[i];
        SPR_SHOW(group, 0, scale);
        SprBankSet(group, 0, 0);
        SprScaleSet(group, 0, scale, scale);
        SprPosSet(group, 0, mgResultBattle_NumPosX[i], mgResultBattle_NumPosY[mgResultBattle_PlayerRank[mgResultBattle_PlaceOrder[i]]]);
        if (!ABS_GE(num, 100)) {
            x = 8;
        } else {
            x = 12;
        }
        y = -2;
        SPR_SHOW(group, 1, scale);
        digit = (num >= 0) ? num % 10 : -num % 10;
        HuSprAnmSet(group, 1, digit, 0);
        SprScaleSet(group, 1, scale, scale);
        SprPosSet(group, 1, x, y);
        x -= 8;
        if (ABS_GE(num, 10)) {
            SPR_SHOW(group, 2, scale);
            digit = (num >= 0) ? num % 100 / 10 : -num % 100 / 10;
            if (digit >= 10) {
                digit = 9;
            }
            HuSprAnmSet(group, 2, digit, 0);
            SprScaleSet(group, 2, scale, scale);
            SprPosSet(group, 2, x, y);
            x -= 8;
        }
        if (ABS_GE(num, 100)) {
            SPR_SHOW(group, 3, scale);
            digit = (num >= 0) ? num / 100 : -num / 100;
            if (digit >= 10) {
                digit = 9;
            }
            HuSprAnmSet(group, 3, digit, 0);
            SprScaleSet(group, 3, scale, scale);
            SprPosSet(group, 3, x, y);
            x -= 8;
        }
        SPR_SHOW(group, 4, scale);
        if (num >= 0) {
            HuSprAnmSet(group, 4, 11, 0);
        } else {
            HuSprAnmSet(group, 4, 1, 0);
        }
        SprScaleSet(group, 4, scale, scale);
        SprPosSet(group, 4, x, y);
    }
}

// Runs the results.
void mgResultBattle_Main(void) {
    omObjData *obj;
    s32 i;
    s32 player;
    f32 scale;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(100, 0, 0, -1, mgResultBattle_BoxRiseMain);
        obj->work[0] = i;
        obj->work[1] = 10;
        obj->work[2] = mgResultBattle_PlayerRank[mgResultBattle_PlaceOrder[i]];
    }
    obj = omAddObj(200, 0, 0, -1, mgResultBattle_PlayerRiseMain);
    obj->work[1] = 15;
    obj->work[2] = 15;
    obj->work[3] = 150;
    for (i = 0; i < 15; i++) {
        mgResultBattle_PlayerUpdate();
        HuPrcVSleep();
    }
    obj = omAddObj(200, 0, 0, -1, mgResultBattle_FlyOverMain);
    obj->work[1] = 10;
    obj->work[2] = 0;
    obj->work[3] = 0;
    while (obj->work[0] != 100) {
        mgResultBattle_PlayerUpdate();
        HuPrcVSleep();
    }
    omDelObj(obj);
    HuPrcVSleep();
    if (mgResultBattle_BonusPlayer != -1) {
        mgResultBattle_BonusEndF = 0;
        obj = omAddObj(200, 0, 0, -1, mgResultBattle_FlyBackMain);
        obj->work[1] = 0;
        while (mgResultBattle_BonusEndF == 0) {
            mgResultBattle_PlayerUpdate();
            HuPrcVSleep();
        }
        omDelObj(obj);
        HuPrcVSleep();
    }
    for (scale = 0.0f; scale < 1.0f; scale += 1.0f / 15.0f) {
        mgResultBattle_NumDraw(scale);
        HuPrcVSleep();
    }
    mgResultBattle_NumDraw(1.0f);
    HuPrcSleep(30);
    for (scale = 1.0f; scale > 0.0f; scale -= 0.1f) {
        mgResultBattle_NumDraw(scale);
        HuPrcVSleep();
    }
    mgResultBattle_NumDraw(0.0f);
    for (i = 0; i < 4; i++) {
        player = mgResultBattle_PlaceOrder[i];
        if (mgResultBattle_WinEffectModels[player] != -1) {
            obj = omAddObj(300, 0, 0, -1, mgResultBattle_EffectMain);
            obj->work[0] = 10;
            obj->work[1] = player;
            mgResultBattle_EffectPosSet(mgResultBattle_WinEffectModels[player], player);
        }
        Hu3DMotionSet(mgResultBattle_PlayerModels[player], mgResultBattle_PlayerMotions[player]);
        if (mgResultBattle_PlayerSe[player] != -1) {
            HuAudFXPanSet(CharFXPlayPlayer(mgResultBattle_PlayerSe[player], player), (s16)mgResultBattle_SePanTbl[i]);
        }
    }
    HuPrcSleep(90);
    HuAudSeqFadeOut(40);
    InitFadeOut(0, 20);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    Hu3DBGColorSet(0, 0, 0);
    omOvlKill();
    omOvlReturnEx(1);
    while (TRUE) {
        HuPrcVSleep();
    }
}
