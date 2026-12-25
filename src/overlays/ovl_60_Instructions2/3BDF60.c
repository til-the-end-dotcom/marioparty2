/*
 * The screen before a minigame of a board: name, picture and pages with the rules, control and advice, while the
 * players move in a small demo above the text. START starts the game, R a practice if there is one, C left and right
 * turn the pages.
 *
 * This overlay is for the minigames from 30 on (GwSystem.chosenMinigameIndex), overlay 5F is for the first 29. Both
 * have the same screen code; what differs is the demo of each minigame: ...Init loads its players, ...Control moves
 * them with the controllers, ...Place puts them in their bubbles, ...Leave takes them off the screen.
 * Without explanations (GwSystem.unk_25) and for duels and Chance Time the minigame starts at once.
 * The minigames of the Mini-Game Coaster are set up in 3CE370.c.
 * Mario Party 3 has the same screen (overlay inst).
 */
#include "common.h"
#include "game/data.h"
#include "game/malloc.h"
#include "game/hvq.h"
#include "game/board.h"
#include "game/mgplayer.h"
#include "game/instplayer.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"
#include "game/mgno.h"

typedef struct InstPos {
    s16 x;
    s16 y;
    s16 z;
} InstPos;

typedef struct {
    /* 0x00 */ f32 angle;
} LeaveWork;

typedef struct FollowWork {
    /* 0x00 */ Vec offset;
} FollowWork;

typedef struct PulseWork {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 speed;
} PulseWork;

typedef struct RiseWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 centerX;
    /* 0x14 */ f32 speedY;
    /* 0x18 */ f32 endY;
    /* 0x1C */ f32 angle;
    /* 0x20 */ f32 angleSpeed;
    /* 0x24 */ s32 model;
} RiseWork;

typedef struct HookWork {
    /* 0x00 */ s32 model;
    /* 0x04 */ s32 parent;
    /* 0x08 */ char *name;
} HookWork;

typedef struct InstPart {
    /* 0x00 */ s32 file;
    /* 0x04 */ char *part;
    /* 0x08 */ char *parentPart;
} InstPart;

typedef struct InstFile {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 unk_04;
} InstFile;

typedef struct RiseData {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 endY;
    /* 0x10 */ f32 scale;
    /* 0x14 */ s16 model;
    /* 0x16 */ s16 speed;
    /* 0x18 */ s16 sway;
    /* 0x1A */ s16 reverse;
} RiseData;

extern s16 inst2_ControlPlayer; // player whose buttons count
extern s16 inst2_DemoControlPlayer; // player whose buttons count
extern s16 inst2_GameNo; // minigame, from 0
extern s16 inst2_GameType; // its type
extern s16 inst2_PracticeStartF; // the practice was asked for
extern void *inst2_PictureData; // picture of the minigame
extern void *inst2_PictureAlpha; // alpha values of the picture
extern void *inst2_PictureDecode; // table to unpack the picture
// "gamen"
extern s16 inst2_ItemSpr[]; // pictures of the five items
extern s16 inst2_DemoType; // type of the minigame
extern s16 inst2_DemoGameNoNext; // minigame of the demo that comes
extern s32 inst2_DemoGameNo; // minigame of the demo, from 29
extern s32 instDemoState; // 0: the demo has not started, 1: it runs, INST_DEMO_LEAVE: the players leave
extern s16 inst2_ItemOddsTbl[][5][6]; // chance of each item, by list and character
extern u16 inst2_BackSpr; // background picture
extern u16 inst2_StartSpr; // the sign PRESS START
extern u16 inst2_StartShadowSpr; // its shadow
extern u16 inst2_NextSpr; // the sign NEXT, never shown
extern u16 inst2_PracticeSpr; // sign for the practice
extern s16 inst2_PracticeF; // is this sign shown
extern s16 inst2_GuideModel; // the guide
extern s16 inst2_GuideMotions[]; // its motions
extern s16 inst2_PictureModel; // model with the picture of the minigame
extern s16 inst2_GuideItemModel; // sack of the guide of battle minigames, or coins for coin minigames
extern s16 inst2_ItemNo; // item that is explained, or -1
extern s16 inst2_PotGroup; // digits of these coins
extern s16 inst2_PotShowF; // are the coins shown
extern s16 inst2_RiseModels[]; // everything that rises: the small bubble, then the panels and bubbles below
extern s16 inst2_TitleModels[]; // panel of the name and panel of the picture
extern omObjData *inst2_RiseObjs[]; // the two panels and the bubbles, by model less 1
extern omObjData *inst2_HeldObjs[]; // the players or items in the bubbles, from entry 3 of inst2_FollowObjs on
extern s32 inst2_ItemPos[][2]; // place of each item in the bubble
extern f32 inst2_TitleTexOfs; // how far the texture of the title has moved
extern s16 inst2_MesWin; // window of the messages
extern s16 inst2_MesWinButtons[]; // frame and title of the page, NEXT, PRACTICE
extern s32 inst2_ItemFile[]; // pictures of the items
extern s16 inst2_PotCoins; // coins in the pot of a battle minigame
extern u16 inst2_ItemTurnTbl[][3]; // last turn of each part of the game, by length of the game
extern u16 inst2_ItemSetTbl[][3]; // list of items by rank and part of the game; 4: list 0 or 1
extern u16 inst2_ItemTbl[][5]; // five items of each list
extern GAMEMES inst2_NameMes[]; // name of the minigame as sprites
extern InstGame inst2_DemoGameTbl[]; // functions of the demo of each minigame
extern u16 inst2_PlayerMotionFile[]; // second motion of each character
extern s16 inst2_MesTbl[][4]; // pages of the instructions of each minigame
extern s16 inst2_MesGameNo; // row of the messages
extern omObjData *inst2_ActionObj[]; // object that plays a motion of a player
extern s16 inst2_HolderModels[]; // bubbles that hold the guide and the players
extern s16 inst2_PictureGlossModel; // light on the picture
extern u16 inst2_PadMaskTbl[]; // bit of each controller
extern RiseData inst2_RiseTbl[]; // five small bubbles, then the places of the panels and bubbles
extern omObjData *inst2_FollowObjs[]; // objects that stay at a panel or a bubble
extern Process *inst2_GuideProc; // task that moves the guide
extern u16 inst2_SkyPilotsFileA[]; // model of each character as pilot
extern u16 inst2_SkyPilotsFileB[]; // model of each character as second pilot
extern u16 inst2_SpeedHockeyItemFile[]; // racket of each character
extern u16 inst2_MagnetCartaFile[]; // model of each character
extern s16 inst2_MagnetCartaItemFile[]; // magnet of each group
extern s32 inst2_ShellShockedFile[]; // tank of each character
extern char *inst2_ShellShockedPartName[][2]; // turret and gun in the tank of each character
extern u16 inst2_MechaMarathonTexFile[]; // three pictures of each character
extern char *inst2_MechaMarathonTexName[]; // names of these textures
extern u16 inst2_MechaMarathonMotionFile[]; // motion of each character
extern HmfNodeData *inst2_ShellShockedParts[][2]; // these parts of each player
extern char *inst2_BumperBallsTexName[]; // texture of the ball of each character
extern char *inst2_SkateboardScamperTexName[]; // texture of the board of each character
extern u16 inst2_SlotCarDerbyFile[]; // car of each character
extern char *inst2_HeadNameTbl[]; // name of the head in the model of each character
extern s32 inst2_ShyGuySaysItemFile[][4]; // two hands with flags, and their second shapes, by character
extern char *inst2_ShyGuySaysHandPartName[][2]; // parts of the character that the hands replace
extern char *inst2_ShyGuySaysHandName[][2]; // name of the hands in their own models
extern u16 inst2_SneakNSnoreItemFile[]; // thing of each character
extern u16 inst2_DriversEdFile[]; // car of each character
extern u16 inst2_TorpedoTargetsFileA[]; // model of each character as pilot
extern u16 inst2_TorpedoTargetsFileB[]; // model of each character as gunner
extern u16 inst2_DeepSeaSalvageFile[]; // model of each character

void inst2_GameInit(void);
void inst2_ItemsSet(s32 playerNo);
void inst2_PotShow(void);
void inst2_GroupsSet(void);
void inst2_VariantChoose(void);
void inst2_PlayerPosSet(s32 playerNo);
void inst2_PlayerPosGet(s32 playerNo);
void inst2_PlayerRotSet(s32 playerNo);
void inst2_PlayerRotGet(s32 playerNo);
void inst2_PlayerScaleSet(s32 playerNo);
void inst2_PlayerCreate(s32 playerNo, s32 group);
void inst2_PlayerPlace(s32 index, s32 bubble, f32 x, f32 y, f32 z);
void inst2_QuestSetup(s16 game);
void inst2_PlayerSprPlace(s32 playerNo);
void inst2_Setup(void);
void inst2_ScreenInit(void);
void inst2_GameStart(s32);
void inst2_Main(void);
void inst2_GamePlace(void);
void inst2_PlayersIdle(void);
void inst2_PlayersWin(void);
void inst2_IconLeaveMain(omObjData *obj);
void inst2_NameHide(void);
void inst2_PlayerJumpMain(omObjData *obj);
void inst2_PlayerSync(omObjData *obj);
void inst2_PotCreate(void);
s32 inst2_IsCoinGame(s32 game);
s32 inst2_PracticeIsOpen(void);
void inst2_PictureLoad(s16 model, void *decodeData, void *imageData, u8 *alphaData);
void inst2_NameShow(s16 game);
void inst2_NameUpdate(omObjData *obj);
void inst2_DemoPlace(void);
void inst2_DemoIdle(void);
void inst2_DemoWin(void);
void inst2_DemoSetup(void);
void inst2_QuicksandCacheControl(omObjData *obj);

// Overlay entry: the instructions before a minigame, or the start without them.
void inst2_OvlEntry0(void) {
    s32 camera;
    s32 i;

    inst2_Setup();
    if (GwSystem.show_minigame_explanations == 1) {
        inst2_GameStart(0);
        return;
    }
    switch (inst2_GameType) {
    case MG_TYPE_CHANCE_TIME:
    case MG_TYPE_BOARD_DUEL:
        inst2_GameStart(0);
        return;
    }

    PlayMusic(0x16);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    camera = omCameraViewAdd();
    ScissorSet(camera, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 10.0f, 500.0f, 5000.0f);
    CZoom = 2500.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = 0.0f;
    inst2_ScreenInit();
    omAddPrcObj(inst2_Main, 0x1001, 0x800, 0);

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }

    inst2_ControlPlayer = inst2_DemoControlPlayer = i;
    InitFadeIn(0, 0x10);
}

// Finds the minigame, its type and its players.
void inst2_Setup(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(50, 20);
    HuWinInit();
    omPauseDisableF = 1;
    instDemoState = 0;
    instPracticeF = 0;
    inst2_PracticeStartF = 0;
    inst2_GameNo = inst2_DemoGameNoNext = GwSystem.chosenMinigameIndex - 1;
    inst2_GameType = inst2_DemoType = mgInfoTbl[inst2_GameNo].type;
    if (_CheckFlag(FLAG_COASTER)) {
        inst2_QuestSetup(inst2_GameNo);
        return;
    }
    inst2_GroupsSet();
    inst2_VariantChoose();
}

// Loads the pictures and models of the screen.
void inst2_ScreenInit(void) {
    void *data;

    u16 part;

    inst2_BackSpr = InitEspriteSlot(espFileLoad(0xB0011), 0, 0);
    espPosSet(inst2_BackSpr, 160, 120);
    espAttrSet(inst2_BackSpr, 0x4000);
    espTPLvlSet(inst2_BackSpr, 0);
    inst2_RiseModels[0] = ModelRead(0xB000E, 0xA8D);
    Hu3DModelColorChangeInit(inst2_RiseModels[0]);
    Hu3DModelTPLvlSet(inst2_RiseModels[0], 0x80);
    Hu3DModelDynamicFree(inst2_RiseModels[0]);
    part = 0;
    switch (inst2_GameType) {
        case MG_TYPE_BATTLE:
            part = 3;
            break;
        case MG_TYPE_DUEL:
            part = 4;
            break;
        case MG_TYPE_ITEM:
            part = 2;
            break;
        default:
            if (inst2_IsCoinGame(inst2_GameNo)) {
                part = 1;
            }
            break;
    }
    inst2_TitleModels[0] = ModelRead(part | 0xB0000, 0xA8D);
    HmfModelObjAttrSet(inst2_TitleModels[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(inst2_TitleModels[0]);
    Hu3DModelVtxBufferCopy(inst2_TitleModels[0]);
    Hu3DModelDynamicFree(inst2_TitleModels[0]);
    inst2_TitleModels[1] = ModelRead((part + 5) | 0xB0000, 0xA8D);
    HmfModelObjAttrSet(inst2_TitleModels[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(inst2_TitleModels[1]);
    Hu3DModelVtxBufferCopy(inst2_TitleModels[1]);
    Hu3DModelDynamicFree(inst2_TitleModels[1]);
    part = 0;
    inst2_PictureGlossModel = ModelRead(0xB000A, 0xA9D);
    Hu3DMotionAttrChange(inst2_PictureGlossModel, 0, HU3D_MOTATTR_LOOP);
    switch (inst2_GameType) {
        case MG_TYPE_BATTLE:
            part = 2;
            break;
        case MG_TYPE_ITEM:
            part = 1;
            break;
    }

    inst2_HolderModels[0] = ModelRead((part + 0xB) | 0xB0000, 0xA8D);
    HmfModelObjAttrSet(inst2_HolderModels[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(inst2_HolderModels[0]);
    Hu3DModelVtxBufferCopy(inst2_HolderModels[0]);
    Hu3DModelDynamicFree(inst2_HolderModels[0]);
    inst2_HolderModels[1] = ModelRead(0xB000B, 0xA8D);
    HmfModelObjAttrSet(inst2_HolderModels[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(inst2_HolderModels[1]);
    Hu3DModelVtxBufferCopy(inst2_HolderModels[1]);
    Hu3DModelDynamicFree(inst2_HolderModels[1]);
    switch (inst2_GameType) {
        case MG_TYPE_1VS3:
        case MG_TYPE_2VS2:
            if (inst2_GameNo != MG_UNUSED_33) {
                inst2_HolderModels[2] = ModelRead(0xB000B, 0xA8D);
                HmfModelObjAttrSet(inst2_HolderModels[2], 0x20000, 0x20000);
                Hu3DModelRemakeStatic(inst2_HolderModels[2]);
                Hu3DModelVtxBufferCopy(inst2_HolderModels[2]);
                Hu3DModelDynamicFree(inst2_HolderModels[2]);
            }
            break;
    }
    switch (inst2_GameType) {
        case MG_TYPE_BATTLE:
            inst2_GuideModel = ModelRead(0x800A6, 0xAAD);
            inst2_GuideMotions[0] = HmfModelData[inst2_GuideModel].motionNo;
            inst2_GuideMotions[1] = Hu3DMotionCreate(DataRead(0x800AA), 0x1D);
            inst2_GuideMotions[2] = Hu3DMotionCreate(DataRead(0x800AB), 0x1D);
            Hu3DMotionAttrChange(inst2_GuideModel, 0, HU3D_MOTATTR_LOOP);
            Hu3DModelScaleSet(inst2_GuideModel, 0.8f, 0.8f, 0.8f);
            data = DataRead(0x800AE);
            HmfAnimCreate(HmfModelData[inst2_GuideModel].hmf, data, 0, "c164m_0_DEF");
            DataClose(data);
            Hu3DModelRemakeStatic(inst2_GuideModel);
            Hu3DModelDynamicFree(inst2_GuideModel);
            inst2_GuideItemModel = ModelRead(0xB0010, 0xA9D);
            Hu3DModelRotSet(inst2_GuideItemModel, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(inst2_GuideItemModel, 0.8f, 0.8f, 0.8f);
            inst2_PotCreate();
            break;
        case MG_TYPE_ITEM:
            inst2_GuideModel = ModelRead(0x800A3, 0xAAD);
            inst2_GuideMotions[0] = HmfModelData[inst2_GuideModel].motionNo;
            inst2_GuideMotions[1] = Hu3DMotionCreate(DataRead(0x80093), 0x1D);
            inst2_GuideMotions[2] = Hu3DMotionCreate(DataRead(0x80091), 0x1D);
            inst2_GuideMotions[3] = Hu3DMotionCreate(DataRead(0x8008E), 0x1D);
            inst2_GuideMotions[4] = Hu3DMotionCreate(DataRead(0x800A1), 0x1D);
            Hu3DMotionSet(inst2_GuideModel, inst2_GuideMotions[1]);
            Hu3DMotionAttrChange(inst2_GuideModel, 0, HU3D_MOTATTR_LOOP);
            Hu3DModelScaleSet(inst2_GuideModel, 0.8f, 0.8f, 0.8f);
            data = DataRead(0x800A4);
            HmfAnimCreate(HmfModelData[inst2_GuideModel].hmf, data, 0, "c103m_0_DEF");
            DataClose(data);
            Hu3DModelRemakeStatic(inst2_GuideModel);
            Hu3DModelDynamicFree(inst2_GuideModel);
            break;
        default:
            if (_CheckFlag(FLAG_COASTER)) {
                inst2_GuideModel = ModelRead(0x80035, 0xAAD);
            } else {
                inst2_GuideModel = ModelRead(0x80000, 0xAAD);
            }
            inst2_GuideMotions[0] = Hu3DMotionCreate(DataRead(0x8002C), 0x1D);
            inst2_GuideMotions[1] = Hu3DMotionCreate(DataRead(0x8002D), 0x1D);
            inst2_GuideMotions[2] = Hu3DMotionCreate(DataRead(0x8002E), 0x1D);
            inst2_GuideMotions[3] = Hu3DMotionCreate(DataRead(0x8002F), 0x1D);
            Hu3DMotionSet(inst2_GuideModel, inst2_GuideMotions[0]);
            Hu3DMotionAttrChange(inst2_GuideModel, 0, HU3D_MOTATTR_LOOP);
            Hu3DModelScaleSet(inst2_GuideModel, 0.8f, 0.8f, 0.8f);
            data = DataRead(0x80039);
            if (_CheckFlag(FLAG_COASTER)) {
                HmfAnimCreate(HmfModelData[inst2_GuideModel].hmf, data, 0, "c180n_0_DEF");
            } else {
                HmfAnimCreate(HmfModelData[inst2_GuideModel].hmf, data, 0, "c160n_0_DEF");
            }
            DataClose(data);
            Hu3DModelRemakeStatic(inst2_GuideModel);
            Hu3DModelDynamicFree(inst2_GuideModel);
            if (inst2_IsCoinGame(inst2_GameNo)) {
                inst2_GuideItemModel = ModelRead(0xB0012, 0xA9D);
            }
            break;
    }
    inst2_PictureModel = ModelRead(0xB000F, 0xA8D);
    part = mgInfoTbl[inst2_GameNo].picture & 0xFFF;
    if (mgInfoTbl[inst2_GameNo].picture >> 15 == 1) {
        part += mgVariantNo * 2;
    }
    inst2_PictureData = DataRead(part | 0xB0000);
    inst2_PictureDecode = DataRead((part + 1) | 0xB0000);
    inst2_PictureAlpha = DataRead(0xB0024);
    inst2_PictureLoad(inst2_PictureModel, inst2_PictureDecode, inst2_PictureData, inst2_PictureAlpha);
    inst2_MesWin = HuWinStyledCreate(72, 188, 4);
    HuWinGet(inst2_MesWin)->spaceX = 0;
    inst2_MesWinButtons[0] = HuWinSprAdd(inst2_MesWin, 0xB0013, 55, -40, 0);
    inst2_MesWinButtons[1] = HuWinSprAdd(inst2_MesWin, 0xB0017, 55, -40, 0);
    inst2_MesWinButtons[2] = HuWinSprAdd(inst2_MesWin, 0xB0021, 130, -40, 0);
    if (inst2_PracticeIsOpen()) {
        inst2_MesWinButtons[3] = HuWinSprAdd(inst2_MesWin, 0xB0022, 190, -40, 0);
    }
    inst2_StartSpr = InitEspriteSlot(espFileLoad(0xB001D), 0, 1);
    espDispOff(inst2_StartSpr);
    inst2_StartShadowSpr = InitEspriteSlot(espFileLoad(0xB001E), 0, 1);
    espColorSet(inst2_StartShadowSpr, 0, 0, 0x80);
    espDispOff(inst2_StartShadowSpr);
    inst2_NextSpr = InitEspriteSlot(espFileLoad(0xB0021), 0, 1);
    espDispOff(inst2_NextSpr);
    inst2_PracticeSpr = InitEspriteSlot(espFileLoad(0x900FA), 0, 1);
    espDispOff(inst2_PracticeSpr);
    inst2_PracticeF = 0;
}

// A bubble or a panel rises and sways until it is at its place.
void inst2_RiseMain(omObjData *obj) {
    RiseWork *work = obj->data;

    work->pos.x = sindf(work->angle) * obj->work[2] + work->centerX;
    work->angle += work->angleSpeed;
    work->pos.y += work->speedY;
    Hu3DModelPosSet(work->model, work->pos.x, work->pos.y, work->pos.z);
    if (work->pos.y > work->endY) {
        work->pos.y = work->endY;
        if (obj->work[1] < 3) {
            Hu3DModelAttrChange(work->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosSet(work->model, work->pos.x, work->pos.y, work->pos.z);
        omDelObj(obj);
    }
}

// Shows a bubble or a panel and lets it rise.
void inst2_RiseStart(omObjData *obj) {
    RiseWork *work = obj->data;

    if (obj->work[0] == 0) {
        work->model = Hu3DModelLink(inst2_RiseModels[0]);
    } else {
        work->model = inst2_RiseModels[obj->work[0]];
    }
    Hu3DMotionAttrChange(work->model, 0, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrChange(work->model, HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(work->model, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelScaleSet(work->model, work->scale, work->scale, work->scale);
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
    obj->func = inst2_RiseMain;
}

// A bubble or a panel bursts and is gone.
void inst2_BurstMain(omObjData *obj) {
    s32 model = obj->work[2];
    f32 time;

    switch (obj->work[0]) {
        case 0:
            time = obj->work[1] * 0.05f;
            Hu3DModelExplodeSet(model, time, time * 10.0f, 1);
            if (obj->work[1]++ > 20) {
                obj->work[0] = 1;
            }
            break;
        case 1:
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            omDelObj(obj);
            break;
    }
}

// Fades the background picture in.
void inst2_BackFadeIn(omObjData *obj) {
    s32 alpha;

    alpha = obj->work[0]++ * 255 / obj->work[1];
    if (obj->work[0] > obj->work[1]) {
        alpha = 255;
    }
    espTPLvlSet(inst2_BackSpr, alpha);
    if (alpha == 255) {
        omDelObj(obj);
    }
}

// Moves the texture of the title panel.
void inst2_TitleTexScroll(omObjData *obj) {
    if ((u16)omPauseChk() + omAllPauseF == 0) {
        inst2_TitleTexOfs += 0.3f;
    }
    if (inst2_TitleTexOfs > 48.0f) {
        inst2_TitleTexOfs = -48.0f;
    }
    Hu3DModelObjTexScrollSet(inst2_TitleModels[0], inst2_TitleTexOfs, 0.0f, 48, 40, "normal_title2-face3", 0);
}

// The guide turns and flies off the screen.
void inst2_GuideLeaveMain(omObjData *obj) {
    InstWork *work = instWork;
    HmfModel *model;
    Vec dir;

    switch (obj->work[1]) {
        case 0:
            work->model = inst2_GuideModel;
            model = &HmfModelData[work->model];
            work->pos.x = model->pos.x;
            work->pos.y = model->pos.y;
            work->pos.z = model->pos.z;
            work->rot.x = model->rot.x;
            work->rot.y = model->rot.y;
            work->rot.z = model->rot.z;
            HuVecCopyXYZ(&dir, work->pos.x, 0.0f, work->pos.y);
            work->angle = atan2df(dir.x, dir.z);
            work->time = 7;
            work->rotSpeed = (work->angle - work->rot.z) / 7.0f;
            obj->work[1] = 1;
            break;
        case 1:
            work->pos.x += sindf(work->angle) * 20.0f;
            work->pos.y += cosdf(work->angle) * 20.0f;
            work->rot.y += 20.0f;
            if (work->time != 0) {
                work->time--;
                work->rot.z -= work->rotSpeed;
            }
            if (work->pos.y < -700.0f) {
                Hu3DModelAttrChange(inst2_GuideModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                omDelObj(obj);
            }
            break;
    }
    Hu3DModelPosSet(inst2_GuideModel, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(inst2_GuideModel, work->rot.x, work->rot.y, work->rot.z);
}

// The thing of the guide flies off the screen.
void inst2_GuideItemLeaveMain(omObjData *obj) {
    HmfModel *model = &HmfModelData[inst2_GuideItemModel];
    Vec dir;
    f32 angle;
    f32 x;
    f32 y;

    HuVecCopyXYZ(&dir, model->pos.x, 0.0f, model->pos.y);
    angle = atan2df(dir.x, dir.z);
    x = sindf(angle) * 20.0f + model->pos.x;
    y = cosdf(angle) * 20.0f + model->pos.y;
    Hu3DModelPosSet(inst2_GuideItemModel, x, y, model->pos.z);
    if (model->pos.y < -700.0f) {
        Hu3DModelAttrChange(inst2_GuideItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        omDelObj(obj);
    }
}

// Shows a page of the instructions.
void inst2_MesShow(s16 window, s32 page) {
    s32 lastMess;
    s32 mess;
    s32 lastPage;
    s32 count;
    s32 i;

    lastMess = inst2_MesTbl[inst2_GameNo][2];
    if (lastMess == -1 || _CheckFlag(FLAG_COASTER)) {
        lastPage = 2;
    } else {
        lastPage = 3;
    }
    if (mgVariantNo != 0 && lastPage == page) {
        switch (inst2_GameNo + 1) {
            case MG_ROLL_CALL + 1:
                mess = mgVariantNo;
                inst2_MesGameNo = mess + 71;
                break;
            case MG_BUMPER_BALLS + 1:
                mess = mgVariantNo;
                inst2_MesGameNo = mess + 73;

                break;
            default:
                inst2_MesGameNo = inst2_GameNo;
                break;
        }
        mess = inst2_MesTbl[inst2_MesGameNo][3];
    } else {
        mess = inst2_MesTbl[inst2_GameNo][0] + page;
    }
    if (_CheckFlag(FLAG_COASTER)) {
        switch (page) {
            case 0:
                mess = instWork->questMess[0];
                break;
            case 1:
                mess = instWork->questMess[1];
                break;
            case 2:
                mess = instWork->questMess[2];
                break;
        }
    }
    HuWinMesSet(inst2_MesWin, mess, -1, -1);
    if (lastMess != -1 && _CheckFlag(FLAG_COASTER) == 0) {
        if (inst2_GameNo == MG_SKY_PILOTS || inst2_GameNo == MG_TORPEDO_TARGETS) {
            for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
                if (page == 1) {
                    switch (gPlayers[i].group) {
                        case 0:
                        case 2:
                            HuWinInsertMesSet(inst2_MesWin, gPlayers[i].character + 0x1BA, count++);
                            break;
                    }
                } else {
                    switch (gPlayers[i].group) {
                        case 1:
                        case 3:
                            HuWinInsertMesSet(inst2_MesWin, gPlayers[i].character + 0x1BA, count++);
                            break;
                    }
                }
            }
        } else if (page == 1) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (gPlayers[i].group == 0) {
                    break;
                }
            }
            if (i >= MAX_PLAYERS) {
                osSyncPrintf("instmain.c: mainplayer error\n");
                while (TRUE) {
                }
            }
            HuWinInsertMesSet(inst2_MesWin, gPlayers[i].character + 0x1BA, 0);
        } else if (page == 2) {
            for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
                if (gPlayers[i].group != 0) {
                    HuWinInsertMesSet(inst2_MesWin, gPlayers[i].character + 0x1BA, count++);
                }
            }
        }
    }
    while (HuWinStatGet(inst2_MesWin) != 0) {
        HuPrcVSleep();
    }
    HuWinSprKill(inst2_MesWin, inst2_MesWinButtons[1]);
    if (lastMess == -1 || _CheckFlag(FLAG_COASTER)) {
        if (page == 1) {
            page = 4;
        }
        if (page == 2) {
            page = 3;
        }
    }
    inst2_MesWinButtons[1] = HuWinSprAdd(inst2_MesWin, (page + 0x14) | 0xB0000, 55, -40, 0);
}

// Keeps a sprite of an item or a player at the bubble.
void inst2_SprFollowMain(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    u16 sprite;

    model = &HmfModelData[inst2_HolderModels[1]];
    sprite = obj->work[0];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    espPosSet(sprite, (s8)obj->work[1] + screen.x, (s8)obj->work[3] + screen.y);
    espDispOn(sprite);
    if (obj->work[2] != 0) {
        omDelObj(obj);
    }
}

// Puts the pictures of the items in the bubble.
void inst2_ItemSprHold(void) {
    omObjData *obj;
    s32 i;

    for (i = 0; i < 5; i++) {
        obj = inst2_HeldObjs[i] = omAddObj(100, 0, 0, -1, inst2_SprFollowMain);
        obj->work[0] = inst2_ItemSpr[i];
        obj->work[1] = (s8)inst2_ItemPos[i][0];
        obj->work[2] = 0;
        obj->work[3] = (s8)inst2_ItemPos[i][1];
    }
}

// The item that is chosen grows and shrinks.
void inst2_ItemPulse(omObjData *obj) {
    s32 index = obj->work[0];
    PulseWork *work = obj->data;

    if (inst2_ItemNo != index) {
        work->angle = 0.0f;
        work->scale = 1.0f;
    } else {
        work->scale = sindf(work->angle) * 0.2f + 1.0f;
        work->angle += work->speed;
        work->angle = HuAngleWrap(work->angle);
    }
    espScaleSet(inst2_ItemSpr[index], work->scale, work->scale);
}

// Creates the pictures of the items.
void inst2_ItemsCreate(void) {
    omObjData *obj;
    PulseWork *work;
    EspData *data;
    s32 sprite;
    s32 i;

    for (i = 0; i < 5; i++) {
        sprite = InitEspriteSlot(espFileLoad(inst2_ItemFile[mgItemTbl[i]]), 0, 0);
        inst2_ItemSpr[i] = sprite;
        data = &espData[sprite];
        SprAttrReset(data->sprGrp, 0, HUSPR_ATTR_XLU);
        espDispOff(sprite);
        espAttrSet(sprite, 0x4000);
        obj = omAddObj(100, 0, 0, -1, inst2_ItemPulse);
        obj->data = HuMemAllocTag(sizeof(PulseWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(PulseWork));
        work = obj->data;
        work->scale = 1.0f;
        work->angle = 0.0f;
        work->speed = 10.0f;
        obj->work[0] = i;
    }
}

// A picture flies off the screen.
void inst2_IconLeaveMain(omObjData *obj) {
    LeaveWork *work = obj->data;
    EspData *sprite = &espData[obj->work[0]];

    sprite->x += sindf(work->angle) * 20.0f;
    sprite->y += cosdf(work->angle) * 20.0f;
    if (sprite->x < -100) {
        omDelObj(obj);
    }
}

// Starts to move a picture off the screen.
void inst2_IconLeave(s32 unused, s32 spriteNo) {
    omObjData *obj;
    LeaveWork *work;
    EspData *sprite;
    Vec pos;

    obj = omAddObj(100, 0, 0, -1, inst2_IconLeaveMain);
    obj->data = HuMemAllocTag(sizeof(LeaveWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(LeaveWork));
    work = obj->data;
    sprite = &espData[spriteNo];
    HuVecCopyXYZ(&pos, sprite->x - 160, 0.0f, sprite->y - 120);
    work->angle = atan2df(pos.x, pos.z);
    obj->work[0] = spriteNo;
}

// Moves all pictures off the screen.
void inst2_IconsLeave(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        inst2_IconLeave(i, inst2_ItemSpr[i]);
    }
}

// The pot with the coins of a battle minigame grows.
void inst2_PotShow(void) {
    f32 scale;
    s32 i;
    s16 digit;

    inst2_PotShowF = 1;
    scale = 0.0f;
    SprPosSet(inst2_PotGroup, 0, 220, 30);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            for (i = 0; i < 5; i++) {
                SprScaleSet(inst2_PotGroup, i, 1.0f, 1.0f);
            }
            break;
        }
        for (i = 0; i < 5; i++) {
            SprScaleSet(inst2_PotGroup, i, scale, scale);
        }
        for (i = 0; i < 3; i++) {
            SprAttrReset(inst2_PotGroup, i, HUSPR_ATTR_DISPOFF);
        }
        digit = inst2_PotCoins / 100;
        digit %= 10;
        if (digit != 0) {
            SprAttrReset(inst2_PotGroup, 4, HUSPR_ATTR_DISPOFF);
            SprAttrReset(inst2_PotGroup, 3, HUSPR_ATTR_DISPOFF);
        } else {
            digit = inst2_PotCoins / 10;
            digit %= 10;
            if (digit != 0) {
                SprAttrReset(inst2_PotGroup, 3, HUSPR_ATTR_DISPOFF);
            }
        }
        if (inst2_PotShowF == 0) {
            break;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The pot shrinks.
void inst2_PotHide(void) {
    f32 scale;
    s32 i;

    inst2_PotShowF = 0;
    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            break;
        }
        for (i = 0; i < 5; i++) {
            SprScaleSet(inst2_PotGroup, i, scale, scale);
        }
        if (inst2_PotShowF != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 5; i++) {
        SprAttrSet(inst2_PotGroup, i, HUSPR_ATTR_DISPOFF);
    }
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Creates the pot and the digits of its coins.
void inst2_PotCreate(void) {
    s32 group;
    s32 anim1;
    s32 anim2;
    s32 anim3;
    s32 i;

    if (_CheckFlag(FLAG_MG_FREE) == 0) {
        inst2_PotCoins = mbBattleCoins;
    } else {
        inst2_PotCoins = 0;
    }
    inst2_PotShowF = 0;
    anim1 = espFileLoad(0xB001B);
    anim3 = espFileLoad(0xC000D);
    anim2 = espFileLoad(0xB001C);
    group = SprCreate(5, 5);
    inst2_PotGroup = group;
    SprAnimSet(group, 0, anim1, 0);
    HuSprParentSet(group, 0, -1);
    SprAttrSet(group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprAnimSet(group, 1, anim2, 0);
    HuSprParentSet(group, 1, 0);
    SprAttrSet(group, 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    for (i = 1; i < 4; i++) {
        SprAnimSet(group, i + 1, anim3, 0);
        HuSprParentSet(group, i + 1, 0);
        HuSprAnmModeSet(group, i + 1, HUSPR_ANM_FRAMES);
        HuSprAnmSpeedSet(group, i + 1, 0.0f);
        SprAttrSet(group, i + 1, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(group, i + 1, -24 - (i - 1) * 10, 0);
    }
    HuSprAnmSet(group, 2, inst2_PotCoins % 10, 0);
    HuSprAnmSet(group, 3, inst2_PotCoins / 10 % 10, 0);
    HuSprAnmSet(group, 4, inst2_PotCoins / 100 % 10, 0);
}

// Keeps a model at a panel or a bubble.
void inst2_FollowMain(omObjData *obj) {
    HmfModel *model = &HmfModelData[obj->work[0]];
    FollowWork *work = obj->data;

    Hu3DModelPosSet(obj->work[1], model->pos.x + work->offset.x, model->pos.y + work->offset.y, model->pos.z + work->offset.z);
    Hu3DModelAttrChange(obj->work[1], HU3D_ATTR_DISPOFF, 0);
    if (obj->work[2] != 0) {
        omDelObj(obj);
    }
}

// Puts a player in a bubble (3 or 4 in inst2_RiseObjs).
void inst2_PlayerPlace(s32 index, s32 bubble, f32 x, f32 y, f32 z) {
    omObjData *obj;
    FollowWork *work;

    obj = inst2_HeldObjs[index] = omAddObj(101, 0, 0, -1, inst2_FollowMain);
    obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(FollowWork));
    work = obj->data;
    work->offset.x = x;
    work->offset.y = y;
    work->offset.z = z;
    obj->work[0] = ((RiseWork *)inst2_RiseObjs[bubble]->data)->model;
    obj->work[1] = instPlayer[index]->model;
    obj->work[2] = 0;
}

// Puts the sprite of a player in the bubble.
void inst2_PlayerSprPlace(s32 playerNo) {
    omObjData *obj;

    obj = inst2_HeldObjs[playerNo] = omAddObj(101, 0, 0, -1, inst2_SprFollowMain);
    obj->work[0] = instPlayer[playerNo]->sprite;
    obj->work[1] = playerNo * 30 - 60;
    obj->work[2] = 0;
    obj->work[3] = 0;
}

// Has one of the players pressed a button.
s32 inst2_PadCheck(u16 buttons) {
    s32 result;
    s32 i;

    result = 0;
    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
        case MG_TYPE_DUEL:
            if (!(gPlayers[inst2_ControlPlayer].flags & PLAYER_IS_CPU)) {
                result = HuPadBtnDown[gPlayers[inst2_ControlPlayer].port] & buttons;
            }
            break;
        default:
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                    result = buttons & HuPadBtnDown[gPlayers[i].port];
                    if (result != 0) {
                        break;
                    }
                }
            }
            break;
    }
    return result;
}

// The same, with a timer for computer players.
s32 inst2_PadCheckCom(s32 buttons, s32 mode) {
    s32 result;
    s32 isCpu;
    s32 i;

    result = 0;
    isCpu = 0;
    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
        case MG_TYPE_DUEL:
            isCpu = gPlayers[inst2_ControlPlayer].flags & PLAYER_IS_CPU;
            break;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
            break;
        }
    }
    if (i < MAX_PLAYERS && isCpu == 0) {
        result = inst2_PadCheck(buttons);
    } else if (mode == 0) {
        result = 1;
    }
    return result;
}

// Is this one of the minigames in which coins are collected.
s32 inst2_IsCoinGame(s32 game) {
    s32 result;

    result = 0;
    switch (game) {
        case MG_UNUSED_24:
        case MG_MAGNET_CARTA:
        case MG_UNUSED_55:
        case MG_QUICKSAND_CACHE:
        case MG_DEEP_SEA_SALVAGE:
            result = 1;
            break;
    }
    return result;
}

// The coins behind the guide of a coin minigame grow.
void inst2_CoinsShowMain(omObjData *obj) {
    HmfModel *model;

    switch (obj->work[0]) {
        case 0:
            model = &HmfModelData[inst2_GuideModel];
            Hu3DModelAttrChange(inst2_GuideItemModel, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(inst2_GuideItemModel, model->pos.x - 20.0f, model->pos.y, model->pos.z - 100.0f);
            Hu3DModelScaleSet(inst2_GuideItemModel, 1.0f, 0.0f, 1.0f);
            obj->work[0] = 1;
            break;
        case 1:
            model = &HmfModelData[inst2_GuideItemModel];
            Hu3DModelScaleSet(inst2_GuideItemModel, model->scale.x, model->scale.y + 0.1f, model->scale.z);
            if (model->scale.y >= 1.0f) {
                model->scale.y = 1.0f;
                omDelObj(obj);
            }
            break;
    }
}

// The sign PRESS START grows.
void inst2_StartSignShow(void) {
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    Vec unused;
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    f32 scale;

    scale = 0.0f;
    espDispOn(inst2_StartSpr);
    espDispOn(inst2_StartShadowSpr);
    model = &HmfModelData[inst2_TitleModels[1]];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    espPosSet(inst2_StartSpr, screen.x, 121);
    espPosSet(inst2_StartShadowSpr, screen.x, 121);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            break;
        }
        espScaleSet(inst2_StartSpr, scale, scale);
        espScaleSet(inst2_StartShadowSpr, scale, scale);
        HuPrcVSleep();
    }
    scale = 1.0f;
    espScaleSet(inst2_StartSpr, scale, scale);
    espScaleSet(inst2_StartShadowSpr, scale, scale);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The sign PRESS START shrinks.
void inst2_StartSignHide(void) {
    f32 scale;

    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            break;
        }
        espScaleSet(inst2_StartSpr, scale, scale);
        espScaleSet(inst2_StartShadowSpr, scale, scale);
        HuPrcVSleep();
    }
    scale = 0.0f;
    espScaleSet(inst2_StartSpr, scale, scale);
    espScaleSet(inst2_StartShadowSpr, scale, scale);
    espDispOff(inst2_StartSpr);
    espDispOff(inst2_StartShadowSpr);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The sign for the practice grows.
void inst2_PracticeShow(void) {
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    Vec unused;
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    f32 scale;
    s32 angle;

    inst2_PracticeF = 1;
    scale = 0.0f;
    model = &HmfModelData[inst2_TitleModels[1]];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    espPosSet(inst2_PracticeSpr, screen.x, 70);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            espScaleSet(inst2_PracticeSpr, 1.0f, 1.0f);
            break;
        }
        espScaleSet(inst2_PracticeSpr, scale, scale);
        espDispOn(inst2_PracticeSpr);
        if (inst2_PracticeF == 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    angle = 0;
    while (TRUE) {
        if (angle > 180) {
            angle -= 180;
        }
        espTPLvlSet(inst2_PracticeSpr, sindf(angle) * 255.0f);
        if (inst2_PracticeF == 0) {
            omDelPrcObj(NULL);
        }
        angle += 10;
        HuPrcVSleep();
    }
}

// The sign for the practice shrinks.
void inst2_PracticeHide(void) {
    f32 scale;

    inst2_PracticeF = 0;
    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            espScaleSet(inst2_PracticeSpr, 0.0f, 0.0f);
            break;
        }
        espScaleSet(inst2_PracticeSpr, scale, scale);
        if (inst2_PracticeF != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    espDispOff(inst2_PracticeSpr);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The picture of the minigame moves to the middle and grows.
void inst2_PictureZoom(void) {
    HmfModel *model = &HmfModelData[inst2_PictureModel];
    s32 time = 30;
    f32 stepX = model->pos.x / time;
    f32 stepY = model->pos.y / time;
    f32 stepScale = 0.06666667f;

    while (time != 0) {
        model->pos.x -= stepX;
        model->pos.y -= stepY;
        model->scale.y = model->scale.z = model->scale.x = stepScale + model->scale.x;
        HuPrcVSleep();
        time--;
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The guide of an item minigame stands, and moves once after one to four rounds.
void inst2_GuideIdle(void) {
    s32 count;

    while (TRUE) {
        while (Hu3DMotionTimeGet(inst2_GuideModel) < Hu3DModelMotionMaxTimeGet(inst2_GuideModel)) {
            HuPrcVSleep();
        }
        count = (rand8() & 3) + 1;
        while (count != 0) {
            Hu3DMotionTimeSet(inst2_GuideModel, 0.0f);
            while (Hu3DMotionTimeGet(inst2_GuideModel) < Hu3DModelMotionMaxTimeGet(inst2_GuideModel)) {
                HuPrcVSleep();
            }
            count--;
        }
        Hu3DMotionShiftSet(inst2_GuideModel, inst2_GuideMotions[4], 0, 10, 0);
        while (Hu3DMotionShiftTimeGet(inst2_GuideModel) != -1.0f) {
            HuPrcVSleep();
        }
        while (Hu3DMotionTimeGet(inst2_GuideModel) < Hu3DModelMotionMaxTimeGet(inst2_GuideModel)) {
            HuPrcVSleep();
        }
        Hu3DMotionShiftSet(inst2_GuideModel, inst2_GuideMotions[0], 0, 10, 0);
        while (Hu3DMotionShiftTimeGet(inst2_GuideModel) != -1.0f) {
            HuPrcVSleep();
        }
    }
}

// Can this minigame be practised.
s32 inst2_PracticeIsOpen(void) {
    s32 result;

    result = inst2_GameNo != MG_DRIVERS_ED;
    if (_CheckFlag(FLAG_COASTER)) {
        result = 0;
    }
    return result;
}

// Has somebody asked for the practice.
s32 inst2_PracticeCheck(void) {
    if (inst2_PracticeIsOpen() != 0) {
        if (inst2_PadCheck(R_TRIG) != 0) {
            _SetFlag(FLAG_PRACTICE);
            inst2_PracticeStartF = 1;
            instPracticeF |= 1;
        }
    }
    return inst2_PracticeStartF;
}

// Ends the practice.
void inst2_PracticeEnd(void) {
    inst2_PracticeStartF = 0;
    instPracticeF &= ~1;
    _ClearFlag(FLAG_PRACTICE);
    SprAttrReset(HuWinGet(inst2_MesWin)->sprGrp, inst2_MesWinButtons[2], HUSPR_ATTR_DISPOFF);
    HuWinSprKill(inst2_MesWin, inst2_MesWinButtons[3]);
    inst2_MesWinButtons[3] = HuWinSprAdd(inst2_MesWin, 0xB0022, 190, -40, 0);
    omAddPrcObj(inst2_PracticeHide, 0x1001, 0x800, 0);
    if (inst2_GameType == MG_TYPE_BATTLE) {
        omAddPrcObj(inst2_PotShow, 0x1001, 0x800, 0);
    }
}

// Runs the screen.
void inst2_Main(void) {
    omObjData *obj;
    RiseWork *rise;
    RiseData *data;
    FollowWork *follow;
    s16 mask;
    s32 i;
    s32 page;
    s32 mess;
    s32 timer;

    inst2_ItemNo = -1;
    for (i = 0; i < 8; i++) {
        inst2_FollowObjs[i] = NULL;
    }
    if (inst2_GameType == MG_TYPE_ITEM) {
        inst2_ItemsCreate();
    } else {
        inst2_DemoSetup();
    }
    inst2_NameShow(inst2_GameNo);
    obj = omAddObj(100, 0, 0, -1, inst2_BackFadeIn);
    obj->work[0] = 0;
    obj->work[1] = 30;
    for (i = 0; i < 5; i++) {
        obj = omAddObj(100, 0, 0, -1, inst2_RiseStart);
        obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(RiseWork));
        rise = obj->data;
        data = &inst2_RiseTbl[i];
        rise->pos.x = rise->centerX = data->pos.x;
        rise->pos.y = data->pos.y;
        rise->pos.z = data->pos.z;
        rise->scale = data->scale;
        rise->endY = data->endY;
        obj->work[0] = data->model;
        obj->work[1] = data->speed;
        obj->work[2] = data->sway;
        obj->work[3] = data->reverse;
    }
    inst2_RiseObjs[0] = obj = omAddObj(100, 0, 0, -1, inst2_RiseStart);
    obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(RiseWork));
    rise = obj->data;
    rise->pos.x = rise->centerX = inst2_RiseTbl[5].pos.x;
    rise->pos.y = inst2_RiseTbl[5].pos.y - 500.0f;
    rise->pos.z = inst2_RiseTbl[5].pos.z;
    rise->scale = 0.9f;
    rise->endY = inst2_RiseTbl[5].pos.y;
    obj->work[0] = 1;
    obj->work[1] = 3;
    obj->work[2] = 50;
    obj->work[3] = 1;
    i = 6;
    switch (inst2_GameType) {
        case MG_TYPE_1VS3:
            i = 7;
            break;
        case MG_TYPE_2VS2:
            if (inst2_GameNo != MG_UNUSED_33) {
                i = 8;
            }
            break;
    }
    inst2_RiseObjs[1] = obj = omAddObj(100, 0, 0, -1, inst2_RiseStart);
    obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(RiseWork));
    rise = obj->data;
    rise->pos.x = rise->centerX = inst2_RiseTbl[i].pos.x;
    rise->pos.y = inst2_RiseTbl[i].pos.y - 600.0f;
    rise->pos.z = inst2_RiseTbl[i].pos.z;
    rise->scale = 1.0f;
    rise->endY = inst2_RiseTbl[i].pos.y;
    obj->work[0] = 2;
    obj->work[1] = 3;
    obj->work[2] = 80;
    obj->work[3] = 0;
    inst2_RiseObjs[2] = obj = omAddObj(100, 0, 0, -1, inst2_RiseStart);
    obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(RiseWork));
    rise = obj->data;
    rise->pos.x = rise->centerX = inst2_RiseTbl[9].pos.x;
    rise->pos.y = inst2_RiseTbl[9].pos.y - 400.0f;
    rise->pos.z = inst2_RiseTbl[9].pos.z;
    rise->scale = 0.8f;
    rise->endY = inst2_RiseTbl[9].pos.y;
    obj->work[0] = 3;
    obj->work[1] = 3;
    obj->work[2] = 50;
    obj->work[3] = 0;
    inst2_RiseObjs[3] = obj = omAddObj(100, 0, 0, -1, inst2_RiseStart);
    obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(RiseWork));
    rise = obj->data;
    rise->pos.x = rise->centerX = inst2_RiseTbl[10].pos.x;
    rise->pos.y = inst2_RiseTbl[10].pos.y - 400.0f;
    rise->pos.z = inst2_RiseTbl[10].pos.z;
    rise->scale = 1.5f;
    rise->endY = inst2_RiseTbl[10].pos.y;
    obj->work[0] = 4;
    obj->work[1] = 3;
    obj->work[2] = 70;
    obj->work[3] = 1;
    switch (inst2_GameType) {
        case MG_TYPE_1VS3:
        case MG_TYPE_2VS2:
            if (inst2_GameNo != MG_UNUSED_33) {
                inst2_RiseObjs[4] = obj = omAddObj(100, 0, 0, -1, inst2_RiseStart);
                obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
                memset(obj->data, 0, sizeof(RiseWork));
                rise = obj->data;
                rise->pos.x = rise->centerX = inst2_RiseTbl[11].pos.x;
                rise->pos.y = inst2_RiseTbl[11].pos.y - 400.0f;
                rise->pos.z = inst2_RiseTbl[11].pos.z;
                rise->scale = 1.5f;
                rise->endY = inst2_RiseTbl[11].pos.y;
                obj->work[0] = 5;
                obj->work[1] = 3;
                obj->work[2] = 70;
                obj->work[3] = 1;
            }
            break;
    }
    HuPrcVSleep();
    omAddObj(100, 0, 0, -1, inst2_TitleTexScroll);

    inst2_FollowObjs[0] = obj = omAddObj(101, 0, 0, -1, inst2_FollowMain);
    obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(FollowWork));
    follow = obj->data;
    follow->offset.x = 0.0f;
    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
            follow->offset.y = -70.0f;
            break;
        case MG_TYPE_BATTLE:
            follow->offset.y = -20.0f;
            break;
        default:
            follow->offset.y = -60.0f;
            break;
    }
    follow->offset.z = -80.0f;
    rise = inst2_RiseObjs[2]->data;
    obj->work[0] = rise->model;
    obj->work[1] = inst2_GuideModel;
    obj->work[2] = 0;
    if (inst2_GameType == MG_TYPE_BATTLE) {
        inst2_FollowObjs[7] = obj = omAddObj(101, 0, 0, -1, inst2_FollowMain);
        obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(FollowWork));
        follow = obj->data;
        follow->offset.x = 0.0f;
        follow->offset.y = -20.0f;
        follow->offset.z = -80.0f;
        rise = inst2_RiseObjs[2]->data;
        obj->work[0] = rise->model;
        obj->work[1] = inst2_GuideItemModel;
        obj->work[2] = 0;
    }
    inst2_FollowObjs[1] = obj = omAddObj(101, 0, 0, -1, inst2_FollowMain);
    obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(FollowWork));
    follow = obj->data;
    follow->offset.x = 0.0f;
    follow->offset.y = 0.0f;
    follow->offset.z = 10.0f;
    rise = inst2_RiseObjs[1]->data;
    obj->work[0] = rise->model;
    obj->work[1] = inst2_PictureModel;
    obj->work[2] = 0;
    inst2_FollowObjs[2] = obj = omAddObj(101, 0, 0, -1, inst2_FollowMain);
    obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(FollowWork));
    follow = obj->data;
    follow->offset.x = 0.0f;
    follow->offset.y = 0.0f;
    follow->offset.z = 15.0f;
    rise = inst2_RiseObjs[1]->data;
    obj->work[0] = rise->model;
    obj->work[1] = inst2_PictureGlossModel;
    obj->work[2] = 0;
    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
            inst2_ItemSprHold();
            break;
        case MG_TYPE_DUEL:
            inst2_FollowObjs[3] = obj = omAddObj(101, 0, 0, -1, inst2_FollowMain);
            obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
            memset(obj->data, 0, sizeof(FollowWork));
            follow = obj->data;
            follow->offset.x = -20.0f;
            follow->offset.y = -50.0f;
            follow->offset.z = -80.0f;
            rise = inst2_RiseObjs[3]->data;
            obj->work[0] = rise->model;
            obj->work[1] = instPlayer[0]->model;
            obj->work[2] = 0;
            break;
        default:
            inst2_DemoPlace();
            break;
    }
    omAddObj(100, 0, 0, -1, inst2_NameUpdate);
    HuPrcSleep(30);
    switch (inst2_GameType) {
        case MG_TYPE_BATTLE:
            Hu3DMotionShiftSet(inst2_GuideModel, inst2_GuideMotions[1], 0, 2, 0);
            HuPrcSleep(2);
            break;
        case MG_TYPE_ITEM:
            Hu3DMotionSet(inst2_GuideModel, inst2_GuideMotions[2]);
            Hu3DMotionTimeSet(inst2_GuideModel, Hu3DModelMotionMaxTimeGet(inst2_GuideModel));
            Hu3DMotionAttrChange(inst2_GuideModel, 0, HU3D_MOTATTR_REV);
            HuPrcSleep(30);
            break;
        default:
            Hu3DMotionShiftSet(inst2_GuideModel, inst2_GuideMotions[1], 0, 2, 0);
            HuPrcSleep(10);
            break;
    }
    switch (inst2_GameType) {
        case MG_TYPE_BATTLE:
        case MG_TYPE_ITEM:
            for (i = 0; i < 8; i++) {
                if (inst2_FollowObjs[i] != NULL) {
                    inst2_FollowObjs[i]->work[2] = 1;
                }
            }
            break;
        case MG_TYPE_DUEL:
            for (i = 0; i < 4; i++) {
                if (inst2_FollowObjs[i] != NULL) {
                    inst2_FollowObjs[i]->work[2] = 1;
                }
            }
            break;
        default:
            for (i = 0; i < 7; i++) {
                if (inst2_FollowObjs[i] != NULL) {
                    inst2_FollowObjs[i]->work[2] = 1;
                }
            }
            break;
    }
    HuAudFXPlay(0x31F);
    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
            HuAudFXPlay(0xE6);
            break;
        case MG_TYPE_BATTLE:
            HuAudFXPlay(0xE8);
            break;
        default:
            HuAudFXPlay(0x11E);
            break;
    }
    obj = omAddObj(100, 0, 0, -1, inst2_BurstMain);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = inst2_HolderModels[0];
    HuAudFXPlay(0x329);
    obj = omAddObj(100, 0, 0, -1, inst2_BurstMain);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = inst2_HolderModels[1];
    switch (inst2_GameType) {
        case MG_TYPE_1VS3:
        case MG_TYPE_2VS2:
            if (inst2_GameNo != MG_UNUSED_33) {
                HuAudFXPlay(0x329);
                obj = omAddObj(100, 0, 0, -1, inst2_BurstMain);
                obj->work[0] = 0;
                obj->work[1] = 0;
                obj->work[2] = inst2_HolderModels[2];
            }
            break;
    }
    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
            HuPrcSleep(20);
            Hu3DMotionSet(inst2_GuideModel, inst2_GuideMotions[0]);
            Hu3DMotionAttrChange(inst2_GuideModel, 0, 0);
            inst2_GuideProc = omAddPrcObj(inst2_GuideIdle, 0x1001, 0x800, 0);
            break;
        case MG_TYPE_BATTLE:
            HuPrcSleep(20);
            Hu3DMotionShiftSet(inst2_GuideModel, inst2_GuideMotions[0], 0, 2, 0);
            Hu3DMotionAttrChange(inst2_GuideModel, 0, HU3D_MOTATTR_LOOP);
            omAddPrcObj(inst2_PotShow, 0x1001, 0x800, 0);
            break;
        default:
            HuPrcSleep(10);
            Hu3DMotionShiftSet(inst2_GuideModel, inst2_GuideMotions[2], 0, 2, 2);
            break;
    }
    if (inst2_IsCoinGame(inst2_GameNo)) {
        obj = omAddObj(100, 0, 0, -1, inst2_CoinsShowMain);
        obj->work[0] = 0;
    }
    if (inst2_GameType != MG_TYPE_ITEM) {
        inst2_DemoIdle();
    }
    omAddPrcObj(inst2_StartSignShow, 0x1001, 0x800, 0);
    page = 0;
    inst2_MesShow(inst2_MesWin, 0);
    HuWinStyledOpen(inst2_MesWin, 1);
    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
        case MG_TYPE_DUEL:
            mask = inst2_PadMaskTbl[gPlayers[inst2_ControlPlayer].port];
            break;
        default:
            for (i = 0, mask = 0; i < 4; i++) {
                if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                    mask |= inst2_PadMaskTbl[gPlayers[i].port];
                }
            }
            break;
    }
    HuWinPadMaskSet(inst2_MesWin, mask);
    instDemoState = 1;
    timer = 60;
    while (!inst2_PadCheckCom(START_BUTTON, timer--)) {
        if (inst2_PadCheck(R_CBUTTONS)) {
            inst2_ItemNo = -1;
            page++;
            if (inst2_MesTbl[inst2_GameNo][2] == -1 || _CheckFlag(FLAG_COASTER)) {
                if (page >= 3) {
                    page = 0;
                }
            } else {
                if (page >= 4) {
                    page = 0;
                }
            }
            inst2_MesShow(inst2_MesWin, page);
        }
        if (inst2_PadCheck(L_CBUTTONS)) {
            inst2_ItemNo = -1;
            page--;
            if (inst2_MesTbl[inst2_GameNo][2] == -1 || _CheckFlag(FLAG_COASTER)) {
                if (page < 0) {
                    page = 2;
                }
            } else {
                if (page < 0) {
                    page = 3;
                }
            }
            inst2_MesShow(inst2_MesWin, page);
        }
        if (inst2_GameType == MG_TYPE_ITEM && inst2_PadCheck(D_CBUTTONS) && page == 0) {
            HuWinSprKill(inst2_MesWin, inst2_MesWinButtons[1]);
            inst2_MesWinButtons[1] = HuWinSprAdd(inst2_MesWin, 0xB0019, 55, -40, 0);
            SprAttrSet(HuWinGet(inst2_MesWin)->sprGrp, inst2_MesWinButtons[2], HUSPR_ATTR_DISPOFF);
            HuWinMesSet(inst2_MesWin, mgItemTbl[0] + 0x1D2, -1, -1);
            do {
                HuPrcVSleep();
            } while (HuWinStatGet(inst2_MesWin));
            i = 0;
            inst2_ItemNo = 0;
            while (TRUE) {
                if (inst2_PadCheck(D_CBUTTONS)) {
                    inst2_ItemNo++;
                    if (inst2_ItemNo >= 5) {
                        inst2_ItemNo = 0;
                    }
                    HuWinMesSet(inst2_MesWin, mgItemTbl[inst2_ItemNo] + 0x1D2, -1, -1);
                    while (HuWinStatGet(inst2_MesWin)) {
                        HuPrcVSleep();
                    }
                }
                if (inst2_PadCheck(U_CBUTTONS)) {
                    inst2_ItemNo = -1;
                    SprAttrReset(HuWinGet(inst2_MesWin)->sprGrp, inst2_MesWinButtons[2], HUSPR_ATTR_DISPOFF);
                    inst2_MesShow(inst2_MesWin, page);
                    break;
                }
                if (inst2_PadCheckCom(START_BUTTON, 1)) {
                    i = 1;
                    break;
                }
                if (inst2_PracticeCheck()) {
                    inst2_ItemNo = -1;
                    break;
                }
                HuPrcVSleep();
            }
            if (i != 0) {
                break;
            }
        }
        if (inst2_PracticeCheck()) {
            HuAudFXPlay(2);
            HuWinAdvanceButtonSet(inst2_MesWin, 0x1010);
            if (inst2_GameType == MG_TYPE_BATTLE) {
                omAddPrcObj(inst2_PotHide, 0x1001, 0x800, 0);
            }
            SprAttrSet(HuWinGet(inst2_MesWin)->sprGrp, inst2_MesWinButtons[2], HUSPR_ATTR_DISPOFF);
            omAddPrcObj(inst2_PracticeShow, 0x1001, 0x800, 0);
            HuWinSprKill(inst2_MesWin, inst2_MesWinButtons[1]);
            inst2_MesWinButtons[1] = HuWinSprAdd(inst2_MesWin, 0xB001A, 55, -40, 0);
            HuWinSprKill(inst2_MesWin, inst2_MesWinButtons[3]);
            inst2_MesWinButtons[3] = HuWinSprAdd(inst2_MesWin, 0xB0023, 190, -40, 0);
            switch (inst2_GameType) {
                case MG_TYPE_ITEM:
                    mess = 0x537;
                    break;
                case MG_TYPE_BATTLE:
                    mess = 0x53A;
                    break;
                default:
                    mess = 0x53D;
                    if (inst2_IsCoinGame(inst2_GameNo)) {
                        mess = 0x540;
                    }
                    break;
            }
            for (i = 0; i < 3; i++) {
                HuWinMesSet(inst2_MesWin, mess + i, -1, -1);
                while (HuWinStatGet(inst2_MesWin)) {
                    HuPrcVSleep();
                }
                if (HuWinData[inst2_MesWin].btn & 0x10) {
                    i = 200;
                    break;
                }
                if (HuWinData[inst2_MesWin].btn & 0x1000) {
                    i = 100;
                    break;
                }
            }
            if (i != 200) {
                if (i == 100) {
                    break;
                }
                if (inst2_MesTbl[inst2_GameNo][2] == -1 || _CheckFlag(FLAG_COASTER)) {
                    page = 2;
                } else {
                    page = 3;
                }
                inst2_MesShow(inst2_MesWin, page);
                HuWinMesSet(inst2_MesWin, (s32)"\xFF", -1, -1);
                while (HuWinStatGet(inst2_MesWin)) {
                    HuPrcVSleep();
                }
                if (!(HuWinData[inst2_MesWin].btn & 0x10)) {
                    break;
                }
            }
            page = 0;
            inst2_PracticeEnd();
            inst2_MesShow(inst2_MesWin, 0);
        }
        HuPrcVSleep();
    }
    if (inst2_GameType != MG_TYPE_ITEM) {
        inst2_DemoWin();
    }
    instDemoState = INST_DEMO_LEAVE;
    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
        case MG_TYPE_DUEL:
            omVibrate(inst2_ControlPlayer, 10, 0, 10);
            break;
        default:
            for (i = 0; i < 4; i++) {
                omVibrate(i, 10, 0, 10);
            }
            break;
    }
    HuPrcSleep(4);
    if (inst2_GameType == MG_TYPE_ITEM) {
        inst2_IconsLeave();
    }
    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
            omDelPrcObj(inst2_GuideProc);
            Hu3DMotionShiftSet(inst2_GuideModel, inst2_GuideMotions[3], 0, 3, 2);
            break;
        case MG_TYPE_BATTLE:
            Hu3DMotionShiftSet(inst2_GuideModel, inst2_GuideMotions[2], 0, 3, 2);
            break;
        default:
            Hu3DMotionShiftSet(inst2_GuideModel, inst2_GuideMotions[3], 0, 3, 2);
            break;
    }
    obj = omAddObj(0x7D00, 0, 0, -1, inst2_GuideLeaveMain);
    obj->work[1] = 0;
    if (inst2_IsCoinGame(inst2_GameNo) || inst2_GameType == MG_TYPE_BATTLE) {
        omAddObj(0x7D00, 0, 0, -1, inst2_GuideItemLeaveMain);
    }
    HuAudFXPlay(0x329);
    obj = omAddObj(100, 0, 0, -1, inst2_BurstMain);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = inst2_TitleModels[1];
    Hu3DModelAttrChange(inst2_PictureGlossModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HuPrcSleep(5);
    HuAudFXPlay(0x329);
    obj = omAddObj(100, 0, 0, -1, inst2_BurstMain);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = inst2_TitleModels[0];
    if (inst2_GameType == MG_TYPE_BATTLE) {
        omAddPrcObj(inst2_PotHide, 0x1001, 0x800, 0);
    }
    omAddPrcObj(inst2_StartSignHide, 0x1001, 0x800, 0);
    if (_CheckFlag(FLAG_PRACTICE)) {
        omAddPrcObj(inst2_PracticeHide, 0x1001, 0x800, 0);
    }
    HuWinStyledClose(inst2_MesWin, 1);
    omAddPrcObj(inst2_PictureZoom, 0x1001, 0x800, 0);
    HuAudFXPlay(0x345);
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 30);
    HuAudSeqFadeOut(25);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    GMesClose();
    inst2_GameStart(1);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Unpacks the picture of the minigame onto the model.
void inst2_PictureLoad(s16 model, void *decodeData, void *imageData, u8 *alphaData) {
    HmfData *hmf;
    u16 *pixels;
    u8 *work;
    u8 *tex;
    HmfObjData *obj;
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
    f32 rangeX, rangeY;
    s16 uls, lrs, ult, lrt;
    s16 vi;
    f32 ox, oy;
    u16 c;

    w = 0x80;
    h = 0x60;
    hmf = HmfModelData[model].hmf;
    pixels = HuMemMemoryAllocPerm(0x6000);
    hvqMpsInit1(0xFF);
    hvqMpsDecodeStart1(decodeData);
    work = HuMemMemoryAllocPerm(0xC00);
    hvqMpsDecode1(imageData, pixels, 0x80, work);
    HuMemMemoryFreePerm(work);
    tex = HuMemAllocTag(0xC000, hmf->memTag);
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
    objIdx = Hu3DObjIndexGet(hmf, "gameimage-grid1");
    obj = &hmf->objs[objIdx];
    vtx = HuMemAllocTag(0x500, hmf->memTag);
    hmf->dispList[objIdx] = gfx = HuMemAllocTag(0x1000, hmf->memTag);
    obj->attr |= 0x10000;
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
    gSPClearGeometryMode(gfx++, G_LIGHTING);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    maxX = maxY = -100000.0f;
    minX = minY = 100000.0f;
    for (i = 0; i < obj->faceNum; i++) {
        for (j = 0; j < obj->faces[i].vtxNum; j++) {
            vi = obj->faces[i].vtxNo[j];
            if (((InstPos *)hmf->srcVtx)[obj->faces[i].vtxNo[j]].x < minX) {
                minX = ((InstPos *)hmf->srcVtx)[vi].x;
            }
            if (maxX < ((InstPos *)hmf->srcVtx)[vi].x) {
                maxX = ((InstPos *)hmf->srcVtx)[vi].x;
            }
            if (((InstPos *)hmf->srcVtx)[vi].y < minY) {
                minY = ((InstPos *)hmf->srcVtx)[vi].y;
            }
            if (maxY < ((InstPos *)hmf->srcVtx)[vi].y) {
                maxY = ((InstPos *)hmf->srcVtx)[vi].y;
            }
        }
    }
    rangeX = maxX - minX;
    rangeY = maxY - minY;
    ox = minX;
    oy = minY;
    for (i = 0; i < obj->faceNum; i++) {
        vtxStart = vtx;
        maxX = maxY = -100000.0f;
        minX = minY = 100000.0f;
        for (j = 0; j < obj->faces[i].vtxNum; j++) {
            vi = obj->faces[i].vtxNo[j];
            x = vtx->v.ob[0] = ((InstPos *)hmf->srcVtx)[vi].x;
            y = vtx->v.ob[1] = ((InstPos *)hmf->srcVtx)[vi].y;
            vtx->v.ob[2] = ((InstPos *)hmf->srcVtx)[vi].z;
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
        gSPVertex(gfx++, vtxStart, obj->faces[i].vtxNum, 0);
        if (obj->faces[i].vtxNum == 3) {
            gSP1Triangle(gfx++, 0, 1, 2, 0);
        } else {
            gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
        }
    }
    gSPEndDisplayList(gfx++);
}

// Shows the name of the minigame.
void inst2_NameShow(s16 game) {
    u8 *message;
    u8 *text;
    u8 *line;
    u8 *prev;
    s16 count;
    s16 lineNo;
    s16 index;

    message = HuStrRead(game + 0x3D9);
    line = message + 1;
    for (text = line, count = 0; *text != 0; text++) {
        if (*text < 0x20) {
            count++;
        }
    }
    inst2_NameMes[0].step = inst2_NameMes[1].step = -1;
    lineNo = 0;
    for (text = line; *text != 0; text++) {
        if (*text < 0x20) {
            prev = text - 1;
            if (text[-1] == 0x10 || text[-1] == 0x20 || text[-1] == 0x1A) {
                *prev = 0;
            }
            *text = 0;
            index = inst2_NameMes[lineNo].step = GMesStrCreateScale(&inst2_NameMes[lineNo], (char *)line, 0, -1, -1);
            inst2_NameMes[lineNo].x = 82.0f;
            inst2_NameMes[lineNo].y = 40.0f;
            SprPosSet(inst2_NameMes[lineNo].strGId[index], 0, inst2_NameMes[lineNo].x, 40);
            lineNo++;
            line = text + 1;
        }
    }
    index = inst2_NameMes[lineNo].step = GMesStrCreateScale(&inst2_NameMes[lineNo], (char *)line, 0, -1, -1);
    inst2_NameMes[lineNo].x = 82.0f;
    inst2_NameMes[lineNo].y = (count != 0) ? 60.0f : 50.0f;
    SprPosSet(inst2_NameMes[lineNo].strGId[index], 0, inst2_NameMes[lineNo].x, inst2_NameMes[lineNo].y);
    HuStrFree(message);
    inst2_NameHide();
}

// Hides the name.
void inst2_NameHide(void) {
    SprPosSet(inst2_NameMes[0].strGId[inst2_NameMes[0].step], 0, 0, -200);
    if (inst2_NameMes[1].step != -1) {
        SprPosSet(inst2_NameMes[1].strGId[inst2_NameMes[1].step], 0, 0, -200);
    }
}

// Keeps the name on the panel.
void inst2_NameUpdate(omObjData *obj) {
    HmfModel *model = &HmfModelData[inst2_TitleModels[0]];
    Vec pos;
    Vec2f screen;

    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    screen.x += 5.0f;
    screen.y -= 8.0f;
    if (inst2_NameMes[1].step != -1) {
        SprPosSet(inst2_NameMes[0].strGId[inst2_NameMes[0].step], 0, screen.x, screen.y);
        SprPosSet(inst2_NameMes[1].strGId[inst2_NameMes[1].step], 0, screen.x, screen.y + 16.0f);
    } else {
        SprPosSet(inst2_NameMes[0].strGId[inst2_NameMes[0].step], 0, screen.x, screen.y + 10.0f);
    }
}

// Splits the players in groups for the type of the minigame.
void inst2_GroupsSet(void) {
    s32 first;
    s32 second;
    s32 i;
    s32 pair;

    switch (inst2_GameType) {
        case MG_TYPE_ITEM:
            inst2_ItemsSet(GwSystem.current_player_index);
            /* fall through */
        case MG_TYPE_DUEL:
        case MG_TYPE_CHANCE_TIME:
            for (i = 0; i < MAX_PLAYERS; i++) {
                gPlayers[i].group = 1;
            }
            gPlayers[GwSystem.current_player_index].group = 0;
            break;
        case MG_TYPE_4P:
        case MG_TYPE_BATTLE:
            for (i = 0; i < MAX_PLAYERS; i++) {
                gPlayers[i].group = i;
            }
            break;
        case MG_TYPE_2VS2:
            first = 0;
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (gPlayers[i].group == 0) {
                    first++;
                }
            }
            if (first >= 2) {
                switch (inst2_GameNo) {
                    case MG_TOAD_BANDSTAND:
                    case MG_SKY_PILOTS:
                    case MG_SPEED_HOCKEY:
                    case MG_LOONEY_LUMBERJACKS:
                    case MG_TORPEDO_TARGETS:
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

// Chooses the variant (stage, song, face) of some minigames at random.
void inst2_VariantChoose(void) {
    s32 value;
    s32 game;

    if (_CheckFlag(FLAG_PRACTICE)) {
        return;
    }
    value = rand8() * 0.00390625f * 100.0f;
    game = inst2_GameNo;
    switch (game) {
        case MG_SLOT_CAR_DERBY:
            if (value < 50) {
                value = 0;
            } else if (value < 80) {
                value = 1;
            } else {
                value = 2;
            }
            break;
        case MG_BUMPER_BALLS:
            if (value < 60) {
                value = 0;
            } else if (value < 80) {
                value = 1;
            } else {
                value = 2;
            }
            break;
        case MG_SHELL_SHOCKED:
            if (value < 40) {
                value = 0;
            } else if (value < 70) {
                value = 1;
            } else {
                value = 2;
            }
            break;
        case MG_MOVE_TO_THE_MUSIC:
        case MG_TOAD_BANDSTAND:
            if (value < 50) {
                value = 0;
            } else {
                value = 1;
            }
            break;
        case MG_CRAZY_CUTTERS:
        case MG_BOWL_OVER:
        case MG_ROLL_CALL:
        case MG_DESTRUCTION_DUET:
        case MG_TILE_DRIVER:
            if (value < 33) {
                value = 0;
            } else if (value < 66) {
                value = 1;
            } else {
                value = 2;
            }
            break;
        case MG_FACE_LIFT:
            value = rand8() & 3;
            value = gPlayers[value].character;
            break;
        default:
            value = 0;
            break;
    }
    if (mgVariantSelNo != -1) {
        value = mgVariantSelNo;
    }
    mgVariantNo = value;
}

// Starts the minigame.
void inst2_GameStart(s32 closeData) {
    s16 minigameOverlayID;

    HuWinAllKill();
    MGCoinsReset();
    GWMgUnlockSet(-1);

    if (closeData != 0) {
        DataClose(inst2_PictureDecode);
        DataClose(inst2_PictureData);
        DataClose(inst2_PictureAlpha);
        omOvlKill();
    }

    if (inst2_PracticeStartF != 0) {
        omOvlCallEx(mgInfoTbl[inst2_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
        minigameOverlayID = MgExplanationOvlGet(GwSystem.chosenMinigameIndex);
        omOvlHisChg(1, minigameOverlayID, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
        return;
    }

    _ClearFlag(FLAG_PRACTICE);
    if ((_CheckFlag(FLAG_MG_FREE) != 0) || !(_CheckFlag(FLAG_COASTER) == 0)) {
        omOvlGotoEx(mgInfoTbl[inst2_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
        return;
    }

    switch (inst2_GameType) {
        case MG_TYPE_CHANCE_TIME:
        case MG_TYPE_DUEL:
        case MG_TYPE_ITEM:
            omOvlGotoEx(mgInfoTbl[inst2_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
            return;
        case MG_TYPE_BOARD_DUEL:
            GwSystem.current_board_index = inst2_GameNo - MG_DESERT_DUEL;
            mbBoardData.duelPlayerMask = 1;
            mbBoardData.duelRivalMask = 0xE;
            omOvlGotoEx(mgInfoTbl[inst2_GameNo].ovlNo, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE);
            return;

        case MG_TYPE_BATTLE:
            omOvlCallEx(mgInfoTbl[inst2_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
            omOvlHisChg(1, OVL_BATTLE_RESULTS, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
            return;
    }
    omOvlCallEx(mgInfoTbl[inst2_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
    omOvlHisChg(1, OVL_RESULTS, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
}

// Sets the chance of each item for the character of the player.
void inst2_ItemOddsSet(s32 playerNo, s32 set) {
    s32 character = gPlayers[playerNo].character;
    s32 i;

    for (i = 0; i < 5; i++) {
        mgItemOddsTbl[i] = inst2_ItemOddsTbl[set][i][character];
    }
}

// Chooses the five items of an item minigame by rank and part of the game.
void inst2_ItemsSet(s32 playerNo) {
    s32 set;
    s32 i;

    set = 0;
    if (_CheckFlag(FLAG_BOARD_GAME) == 0) {
        if (_CheckFlag(FLAG_PRACTICE)) {
            set = instItemSetNo;
        } else {
            set = rand8() & 3;
            instItemSetNo = set;
        }
    } else {
        if (_CheckFlag(FLAG_PRACTICE)) {
            set = instItemSetNo;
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
                if (inst2_ItemTurnTbl[set][i] >= GwSystem.current_turn) {
                    break;
                }
            }
            if (i >= 3) {
                osSyncPrintf("instmain.c : minigameitemset error");
                while (TRUE) {
                }
            }
            set = inst2_ItemSetTbl[MBPlayerRankGet(playerNo)][i];
            if (set == 4) {
                set = (rand8() % 10 < 6) ? 0 : 1;
            }
            if (set >= 4) {
                osSyncPrintf("instmain.c : minigameitemset error2");
                while (TRUE) {
                }
            }
            instItemSetNo = set;
        }
        if (MBItemKoopaBombCheck() == 1) {
            for (i = 0; i < 5; i++) {
                if (inst2_ItemTbl[set][i] == 3) {
                    break;
                }
            }
            if (i < 5) {
                if (set == 1) {
                    inst2_ItemTbl[1][i] = 0;
                } else {
                    inst2_ItemTbl[set][i] = 8;
                }
            }
        }
    }
    for (i = 0; i < 5; i++) {
        mgItemTbl[i] = inst2_ItemTbl[set][i];
    }
    inst2_ItemOddsSet(playerNo, set);
}

// Gets the memory for the players, then goes to OvlEntry.
void inst2_WorkCreate(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        instPlayer[i] = HuMemAllocTag(sizeof(InstPlayer), OM_OBJ_TAG);
        memset(instPlayer[i], 0, sizeof(InstPlayer));
    }
    instWork = HuMemAllocTag(sizeof(InstWork)
, OM_OBJ_TAG);
    memset(instWork, 0, sizeof(InstWork)
);
    inst2_OvlEntry0();
}

// Buttons a player has just pressed in the demo.
s32 inst2_PadTrgGet(s32 playerNo, u16 buttons) {
    s32 result;

    result = 0;
    _CheckFlag(FLAG_PRACTICE); // Unused in the game: the result
    if (!(gPlayers[playerNo].flags & PLAYER_IS_CPU) && !(instPracticeF & 1)) {
        result = HuPadBtnDown[gPlayers[playerNo].port] & buttons;
    }
    return result;
}

// Buttons a player holds in the demo.
s32 inst2_PadBtnGet(s32 playerNo, u16 buttons) {
    s32 result;

    result = 0;
    if (!(gPlayers[playerNo].flags & PLAYER_IS_CPU) && !(instPracticeF & 1)) {
        result = HuPadBtn[gPlayers[playerNo].port] & buttons;
    }
    return result;
}

// Stick of a player in the demo.
s32 inst2_PadStickGet(s32 playerNo, s32 axis) {
    s32 result;

    result = 0;
    if (!(gPlayers[playerNo].flags & PLAYER_IS_CPU) && !(instPracticeF & 1)) {
        InstPlayer *player = instPlayer[playerNo];

        if (axis == 0) {
            if (!(player->flags & INST_PLAYER_NO_STICK_X)) {
                result = HuPadStkX[gPlayers[playerNo].port];
            }
        } else if (!(player->flags & INST_PLAYER_NO_STICK_Y)) {
            result = HuPadStkY[gPlayers[playerNo].port];
        }
    }
    return result;
}

// Hangs a model on a figure after a time.
void inst2_HookModel(omObjData *obj) {
    HookWork *work;

    if (--obj->work[0] == 0xFF) {
        work = obj->data;
        Hu3DModelAttrChange(work->model, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(work->model, HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
        Hu3DModelHookSet(work->model, work->parent, work->name);
        omDelObj(obj);
    }
}

// One step of a jump or fall.
f32 inst2_FallStep(f32 *time, f32 *y, f32 scale) {
    f32 t;

    t = *time;
    if (t > MgFallTimeMax) {
        t = MgFallTimeMax;
    }
    *y += t * t * ((t >= 0.0f) ? -35.0f : 35.0f) * scale;
    *time += MgGravity;
    return t;
}

// The player jumps.
void inst2_PlayerJumpMain(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    f32 speed;
    s32 frame;

    switch (obj->work[1]) {
        case 0:
            Hu3DMotionSet(player->model, player->motion[4]);
            player->velocity.x = -MgJumpSpeed;
            obj->work[1] = 1;
            break;
        case 1:
            speed = inst2_FallStep(&player->velocity.x, &player->pos.y, player->scale);
            if (player->pos.y <= player->groundY) {
                player->pos.y = player->groundY;
                Hu3DMotionSet(player->model, player->motion[8]);
                player->time = Hu3DModelMotionMaxTimeGet(player->model);
                obj->work[1] = 2;
                break;
            }
            frame = Hu3DMotionTimeGet(player->model);
            if (frame > 5.0f && frame < 7.0f) {
                if (!(HuPadBtn[gPlayers[playerNo].port] & A_BUTTON) && speed < 0.0f) {
                    player->velocity.x = -MgJumpSpeed * 0.2f;
                }
            } else {
                if ((player->flags & INST_PLAYER_POUND) && inst2_PadTrgGet(playerNo, Z_TRIG) != 0) {
                    player->velocity.x = -MgJumpSpeed * 0.1f;
                    Hu3DMotionSet(player->model, player->motion[6]);
                    obj->work[1] = 4;
                }
                if ((player->flags & INST_PLAYER_KICK) && inst2_PadTrgGet(playerNo, B_BUTTON) != 0) {
                    player->velocity.x = -MgJumpSpeed * 0.1f;
                    Hu3DMotionSet(player->model, player->motion[5]);
                    obj->work[1] = 7;
                }
            }
            break;
        case 2:
            if (player->time <= Hu3DMotionTimeGet(player->model)) {
                Hu3DMotionShiftSet(player->model, player->motion[0], 0, 10, 2);
                obj->work[1] = 10;
            }
            break;
        case 4:
            if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                obj->work[1] = 5;
            }
            break;
        case 5:
            inst2_FallStep(&player->velocity.x, &player->pos.y, player->scale);
            if (player->pos.y <= player->groundY) {
                player->pos.y = player->groundY;
                player->velocity.x = -MgJumpSpeed * 0.6f;
                obj->work[1] = 6;
            }
            break;
        case 6:
            inst2_FallStep(&player->velocity.x, &player->pos.y, player->scale);
            if (player->pos.y <= player->groundY) {
                player->pos.y = player->groundY;
                Hu3DMotionSet(player->model, player->motion[7]);
                player->time = Hu3DModelMotionMaxTimeGet(player->model);
                obj->work[1] = 2;
            }
            break;
        case 7:
            if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                Hu3DMotionShiftSet(player->model, player->motion[4], 0, 20, 0);
                obj->work[1] = 8;
            }
            break;
        case 8:
            inst2_FallStep(&player->velocity.x, &player->pos.y, player->scale);
            if (player->pos.y <= player->groundY) {
                player->pos.y = player->groundY;
                Hu3DMotionSet(player->model, player->motion[8]);
                player->time = Hu3DModelMotionMaxTimeGet(player->model);
                obj->work[1] = 2;
            }
            break;
        case 10:
            obj->work[1] = 100;
            break;
    }
}

// The player plays a motion once.
void inst2_PlayerPunchMain(omObjData *obj) {
    InstPlayer *player = instPlayer[obj->work[0]];

    switch (obj->work[1]) {
        case 0:
            Hu3DMotionSet(player->model, player->motion[3]);
            player->time = Hu3DModelMotionMaxTimeGet(player->model);
            obj->work[1] = 1;
            break;
        case 1:
            if (player->time <= Hu3DMotionTimeGet(player->model)) {
                Hu3DMotionShiftSet(player->model, player->motion[0], 0, 10, 2);
                obj->work[1] = 100;
            }
            break;
    }
}

// Copies the position to the model.
void inst2_PlayerPosSet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    model->pos.x = player->pos.x;
    model->pos.y = player->pos.y;
    model->pos.z = player->pos.z;
}

// Copies the position from the model.
void inst2_PlayerPosGet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    player->pos.x = model->pos.x;
    player->pos.y = model->pos.y;
    player->pos.z = model->pos.z;
    player->groundY = player->pos.y;
}

// Copies the rotation to the model.
void inst2_PlayerRotSet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    model->rot.x = player->rot.x;
    model->rot.y = player->rot.y;
    model->rot.z = player->rot.z;
}

// Copies the rotation from the model.
void inst2_PlayerRotGet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    player->rot.x = model->rot.x;
    player->rot.y = model->rot.y;
    player->rot.z = model->rot.z;
}

// Copies the scale to the model.
void inst2_PlayerScaleSet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    model->scale.x = model->scale.y = model->scale.z = player->scale;
}

// Loads a player for the demo.
void inst2_PlayerCreate(s32 playerNo, s32 group) {
    InstGame *game;
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;

    MgPhysicsInit();
    game = &inst2_DemoGameTbl[inst2_DemoGameNo];
    player = instPlayer[playerNo];
    if (group == 0) {
        player->flags = game->flags[0];
    } else {
        player->flags = game->flags[1];
    }
    character = gPlayers[playerNo].character;
    player->model = ModelRead(CharFileNoTbl[character].motionDir | CharFileNoTbl[character].model[0], 0x69D);
    dir = CharFileNoTbl[gPlayers[playerNo].character].motionDir;
    if (player->flags & INST_PLAYER_CARRY) {
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 8), 0x1D);
    } else {
        player->motion[0] = HmfModelData[player->model].motionNo;
    }
    player->motion[9] = Hu3DMotionCreate(DataRead((player->flags & INST_PLAYER_CARRY) ? (dir | 0x16) : (dir | 0x41)), 0x1D);
    player->motion[10] = Hu3DMotionCreate(DataRead(dir | 0x25), 0x1D);
    if (player->flags & INST_PLAYER_WALK) {
        if (player->flags & INST_PLAYER_CARRY) {
            player->motion[1] = Hu3DMotionCreate(DataRead(inst2_PlayerMotionFile[character] | 0x460000), 0x1D);
        } else {
            player->motion[1] = Hu3DMotionCreate(DataRead(dir | 1), 0x1D);
        }
    }
    if (player->flags & INST_PLAYER_RUN) {
        player->motion[2] = Hu3DMotionCreate(DataRead(dir | 2), 0x1D);
    }
    if (player->flags & INST_PLAYER_PUNCH) {
        player->motion[3] = Hu3DMotionCreate(DataRead(dir | 3), 0x1D);
    }
    if (player->flags & INST_PLAYER_JUMP) {
        player->motion[4] = Hu3DMotionCreate(DataRead(dir | 4), 0x1D);
        player->motion[8] = Hu3DMotionCreate(DataRead(dir | 0x2E), 0x1D);
        if (player->flags & INST_PLAYER_POUND) {
            player->motion[6] = Hu3DMotionCreate(DataRead(dir | 6), 0x1D);
            player->motion[7] = Hu3DMotionCreate(DataRead(dir | 0x10), 0x1D);
        }
        if (player->flags & INST_PLAYER_KICK) {
            player->motion[5] = Hu3DMotionCreate(DataRead(dir | 5), 0x1D);
        }
    }
    Hu3DMotionSet(player->model, player->motion[9]);
    Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
    player->idleF = 1;
    player->time = playerNo;
    player->pos.x = player->pos.z = 0.0f;
    player->pos.y = -1000.0f;
    player->rot.x = player->rot.y = player->rot.z = 0.0f;
    player->scale = 0.5f;
    player->groundY = 0.0f;
    Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
    Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
    if (player->flags & INST_PLAYER_JUMP) {
        player->jumpFunc = inst2_PlayerJumpMain;
    } else {
        player->jumpFunc = NULL;
    }
    if (player->flags & INST_PLAYER_PUNCH) {
        player->attackFunc = inst2_PlayerPunchMain;
    } else {
        player->attackFunc = NULL;
    }
    obj = omAddObj(100, 0, 0, -1, game->control);
    obj->work[0] = playerNo;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj = omAddObj(32000, 0, 0, -1, inst2_PlayerSync);
    obj->work[0] = playerNo;
}

// Loads all players in the standard way.
void inst2_PlayersInit(void) {
    s32 type = inst2_DemoType;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        switch (type) {
            case MG_TYPE_4P:
            case MG_TYPE_BATTLE:
                inst2_PlayerCreate(i, 0);
                break;
            default:
                inst2_PlayerCreate(i, gPlayers[i].group);
                break;
        }
    }
}

// All players stand.
void inst2_PlayersIdle(void) {
    InstPlayer *player;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        if (player->idleF & 1) {
            Hu3DMotionShiftSet(player->model, player->motion[0], 0, 5, 2);
        }
    }
}

// All players play motion 10.
void inst2_PlayersWin(void) {
    InstPlayer *player;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        if (player->idleF & 1) {
            Hu3DMotionShiftSet(player->model, player->motion[10], 0, 5, 2);
        }
    }
}

// Standard control of a player in the demo.
void inst2_PlayerControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst2_DemoGameTbl[inst2_DemoGameNo];
    omObjData *actionObj = inst2_ActionObj[playerNo];
    omObjData *leaveObj;
    f32 stickX;

    if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else {
        if (instDemoState == INST_DEMO_LEAVE) {
            leaveObj = omAddObj(10, 0, 0, -1, game->leave);
            leaveObj->work[0] = playerNo;
            leaveObj->work[1] = 0;
            if (actionObj != NULL) {
                omDelObj(actionObj);
            }
            omDelObj(obj);
            return;
        }
        if (obj->work[1] == 2) {
            if (actionObj->work[1] == 100) {
                omDelObj(actionObj);
                inst2_ActionObj[playerNo] = NULL;
                obj->work[1] = 1;
            }
            return;
        }
        if (player->flags & INST_PLAYER_WALK) {
            if (ABS(inst2_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst2_PadStickGet(playerNo, 1)) > 10.0f) {
                stickX = inst2_PadStickGet(playerNo, 0);
                player->rot.y = atan2df(stickX, -inst2_PadStickGet(playerNo, 1));
            }
            if (ABS(inst2_PadStickGet(playerNo, 0)) > 30.0f || ABS(inst2_PadStickGet(playerNo, 1)) > 30.0f) {
                if (player->flags & INST_PLAYER_RUN) {
                    if (obj->work[2] != 2) {
                        obj->work[2] = 2;
                        Hu3DMotionShiftSet(player->model, player->motion[2], 0, 5, 2);
                    }
                } else if (obj->work[2] != 1) {
                    obj->work[2] = 1;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 5, 2);
                }
            } else if (ABS(inst2_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst2_PadStickGet(playerNo, 1)) > 10.0f) {
                if (obj->work[2] != 1) {
                    obj->work[2] = 1;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 5, 2);
                }
            } else if (obj->work[2] != 0) {
                obj->work[2] = 0;
                Hu3DMotionShiftSet(player->model, player->motion[0], 0, 5, 2);
            }
        }
        if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0 && player->jumpFunc != NULL) {
            actionObj = inst2_ActionObj[playerNo] = omAddObj(10, 0, 0, -1, player->jumpFunc);
            actionObj->work[0] = playerNo;
            actionObj->work[1] = 0;
            obj->work[1] = 2;
            obj->work[2] = 0;
        } else if (inst2_PadTrgGet(playerNo, B_BUTTON) != 0 && player->attackFunc != NULL) {
            actionObj = inst2_ActionObj[playerNo] = omAddObj(10, 0, 0, -1, player->attackFunc);
            actionObj->work[0] = playerNo;
            actionObj->work[1] = 0;
            obj->work[1] = 2;
            obj->work[2] = 0;
        }
    }
}

// Copies position, rotation and scale between player and model.
void inst2_PlayerSync(omObjData *obj) {
    s32 playerNo = obj->work[0];

    inst2_PlayerScaleSet(playerNo);
    if (instDemoState == 0) {
        inst2_PlayerPosGet(playerNo);
        inst2_PlayerRotGet(playerNo);
    } else {
        inst2_PlayerPosSet(playerNo);
        inst2_PlayerRotSet(playerNo);
    }
}

// Puts the pictures of the players in the bubble. Unused: only FaceLift in overlay 5F has them.
void inst2_SpritesPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst2_PlayerSprPlace(i);
    }
}

// Puts the players in a row in the bubble.
void inst2_PlayersPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst2_PlayerPlace(i, 3, i * 60.0f - 100.0f, -50.0f, -80.0f);
    }
}

// Puts one player and the other three in their bubbles.
void inst2_PlayersPlace1Vs3(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            inst2_PlayerPlace(i, 4, 0.0f, -50.0f, -80.0f);
        } else {
            inst2_PlayerPlace(i, 3, count * 60.0f - 100.0f, -50.0f, -80.0f);
            count++;
        }
    }
}

// Puts the two teams in their bubbles.
void inst2_PlayersPlace2Vs2(void) {
    s32 count1;
    s32 count2;
    s32 i;

    for (i = 0, count2 = 0, count1 = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            inst2_PlayerPlace(i, 3, count1 * 60.0f - 100.0f, -50.0f, -80.0f);
            count1++;
        } else {
            inst2_PlayerPlace(i, 4, count2 * 60.0f + -50.0f, -50.0f, -80.0f);
            count2++;
        }
    }
}

// Puts the players of the minigame in their bubbles.
void inst2_GamePlace(void) {
    inst2_DemoGameTbl[inst2_DemoGameNo].place();
}

// Standard way for a player to leave.
void inst2_PlayerLeave(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    Vec dir;

    switch (obj->work[1]) {
        case 0:
            HuVecCopyXYZ(&dir, player->pos.x, 0.0f, player->pos.y);
            player->angle = atan2df(dir.x, dir.z);
            player->time = 7;
            player->speed = (player->angle - player->rot.z) / 7.0f;
            obj->work[1] = 1;
            break;
        case 1:
            player->pos.x += sindf(player->angle) * 20.0f;
            player->pos.y += cosdf(player->angle) * 20.0f;
            player->rot.y += 20.0f;
            inst2_PlayerPosSet(playerNo);
            if (player->time != 0) {
                player->time--;
                player->rot.z -= player->speed;
            }
            if (player->pos.y < -600.0f) {
                Hu3DModelAttrChange(player->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                omDelObj(obj);
            }
            break;
    }
}

// Clears the players and loads those of the minigame.
void inst2_GameInit(void) {
    InstPlayer *player;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        player->model = -1;
        player->flags = 0;
        player->idleF = 0;
        for (j = 0; j < 11; j++) {
            player->motion[j] = -1;
        }
    }
    inst2_DemoGameTbl[inst2_DemoGameNo].init();
}

// Puts the players of AbandonShip in their bubbles.
void inst2_AbandonShipPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst2_PlayerPlace(i, 3, i * 60.0f - 100.0f, 0.0f, -80.0f);
    }
}

// Puts the players in a row, 20 below the middle.
void inst2_PlayersPlaceLow(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst2_PlayerPlace(i, 3, i * 60.0f - 100.0f, -20.0f, -80.0f);
    }
}

// Loads the players of the instructions of BalloonBurst.
void inst2_BalloonBurstInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 file;

    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead(dir | CharFileNoTbl[character].model[0], 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x15), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_PAUSE);
        if (gPlayers[i].group != 0) {
            file = 0x2B0003;
        } else {
            file = 0x2B0004;
        }
        player->item[0] = ModelRead(file, 0x1088D);
        HmfModelObjAttrSet(player->item[0], 0x600, 0x600);
        Hu3DModelPrimColorSet(player->item[0], 0, 0, 0, 0);
        Hu3DModelEnvColorSet(player->item[0], 0, 0, 0, 0);
        Hu3DModelRemakeStatic(player->item[0]);
        Hu3DModelDynamicFree(player->item[0]);
        Hu3DModelScaleSet(player->item[0], 0.5f, 0.5f, 0.5f);
        Hu3DMotionAttrChange(player->item[0], 0, HU3D_MOTATTR_PAUSE);
        player->time = 0;
        player->speed = 0.0f;
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Steers a player in the demo of BalloonBurst.
void inst2_BalloonBurstControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z + 50.0f);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        if (player->speed == 0.0f) {
            player->time = !player->time;
            if (player->time) {
                Hu3DModelPrimColorSet(player->item[0], 0x40, 0x40, 0x40, 0);
                Hu3DModelEnvColorSet(player->item[0], 0, 0, 0, 0);
            } else {
                Hu3DModelPrimColorSet(player->item[0], 0, 0, 0, 0);
                Hu3DModelEnvColorSet(player->item[0], 0x10, 0x10, 0x10, 0);
            }
        } else {
            Hu3DModelPrimColorSet(player->item[0], 0, 0, 0, 0);
            Hu3DModelEnvColorSet(player->item[0], 0, 0, 0, 0);
        }
        if (inst2_PadBtnGet(playerNo, A_BUTTON) != 0) {
            player->speed += 2.0f;
            if (player->speed > Hu3DModelMotionMaxTimeGet(player->model) - 2.0f) {
                player->speed = Hu3DModelMotionMaxTimeGet(player->model) - 2.0f;
            }
            Hu3DMotionTimeSet(player->model, player->speed);
            Hu3DMotionTimeSet(player->item[0], player->speed);
        }
        if (inst2_PadBtnGet(playerNo, B_BUTTON) != 0 || inst2_PadBtnGet(playerNo, Z_TRIG) != 0) {
            player->speed -= 2.0f;
            if (player->speed < 0.0f) {
                player->speed = 0.0f;
            }
            Hu3DMotionTimeSet(player->model, player->speed);
            Hu3DMotionTimeSet(player->item[0], player->speed);
        }
    }
}

// Turns the plane to the side with the stick of the first player of the team.
void inst2_SkyPilotsTurn(InstPlayer *player, f32 stick, s32 side) {
    f32 angle;
    f32 time;

    stick *= 10.0f;
    if (stick > 10.0f) {
        stick = 10.0f;
    }
    if (stick < -10.0f) {
        stick = -10.0f;
    }
    if (stick != 0.0f) {
        player->speed += stick * 0.05f;
        if (player->speed > 0.0f) {
            if (player->speed > stick) {
                player->speed *= 0.9f;
            }
        } else if (player->speed < stick) {
            player->speed *= 0.9f;
        }
    } else {
        player->speed *= 0.9f;
    }
    angle = player->speed;
    if (angle >= 9.0f) {
        angle = 9.5f;
    }
    if (player->speed <= -9.0f) {
        angle = -9.5f;
    }
    time = 10.0f - angle;
    Hu3DMotionTimeSet(player->item[0], time);
    Hu3DMotionTimeSet(player->item[2], time);
    player->rot.y = 20.0f - time * 20.0f / 10.0f;
    player->rot.z = -10.0f + time * 10.0f / 10.0f;
}

// Tilts the plane up and down with the same stick.
void inst2_SkyPilotsPitch(InstPlayer *player, f32 stick) {
    f32 angle;
    f32 time;

    stick *= 20.0f;
    if (stick > 10.0f) {
        stick = 10.0f;
    }
    if (stick < -10.0f) {
        stick = -10.0f;
    }
    if (stick != 0.0f) {
        player->baseY += stick * 0.05f;
        if (player->baseY > 0.0f) {
            if (player->baseY > stick) {
                player->baseY *= 0.9f;
            }
        } else if (player->baseY < stick) {
            player->baseY *= 0.9f;
        }
    } else {
        player->baseY *= 0.9f;
    }
    angle = player->baseY;
    if (angle >= 9.0f) {
        angle = 9.5f;
    }
    if (player->baseY <= -9.0f) {
        angle = -9.5f;
    }
    time = 10.0f - angle;
    Hu3DMotionTimeSet(player->item[1], time);
    player->rot.x = 20.0f - time * 20.0f / 10.0f;
}

// Moves the model with the stick of the second player of the team.
void inst2_SkyPilotsPedal(InstPlayer *player, f32 stick, s32 side) {
    f32 time;
    f32 diff;

    if (stick > 1.0f) {
        stick = 1.0f;
    }
    if (stick < -1.0f) {
        stick = -1.0f;
    }
    time = Hu3DMotionTimeGet(player->model);
    diff = (stick + 1.0f) * 10.0f - time;
    if (diff > 1.0f) {
        time += 1.5f;
    } else if (diff < -1.0f) {
        time -= 2.0f;
    }
    if (time < 0.0f) {
        time = 0.0f;
    }
    if (time > 20.0f) {
        time = 20.0f;
    }
    Hu3DMotionTimeSet(player->model, time);
    Hu3DMotionTimeSet(player->item[3], time);
}

// Loads the players of the instructions of SkyPilots.
void inst2_SkyPilotsInit(void) {
    InstPlayer *player;
    omObjData *obj;

    s32 file;
    s32 dir;

    s32 side;
    s32 i;

    for (side = 0; side < 2; side++) {
        player = instPlayer[side];
        player->model = ModelRead((side != 0) ? 0x2C0001 : 0x2C0000, 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        player->scale = 0.3f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->rot.x = player->rot.z = 0.0f;
        player->rot.y = 240.0f;
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(player->model, Hu3DModelMotionMaxTimeGet(player->model) / 2.0f);
        player->item[0] = ModelRead((side != 0) ? 0x2C0003 : 0x2C0002, 0xA9D);
        Hu3DModelRotSet(player->item[0], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelScaleSet(player->item[0], player->scale, player->scale, player->scale);
        Hu3DMotionAttrChange(player->item[0], 0, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(player->item[0], Hu3DModelMotionMaxTimeGet(player->item[0]) / 2.0f);
        player->item[1] = ModelRead((side != 0) ? 0x2C0005 : 0x2C0004, 0xA9D);
        Hu3DModelRotSet(player->item[1], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelScaleSet(player->item[1], player->scale, player->scale, player->scale);
        Hu3DMotionAttrChange(player->item[1], 0, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(player->item[1], Hu3DModelMotionMaxTimeGet(player->item[1]) / 2.0f);
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (gPlayers[i].group == side * 2) {
                break;
            }
        }
        player->time = i;
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (gPlayers[i].group == side * 2 + 1) {
                break;
            }
        }
        player->bowlTime = i;
        player->speed = player->baseY = 0.0f;
        for (i = 0, dir = 0x2C0000; i < 2; i++) {
            if (i == 0) {
                file = inst2_SkyPilotsFileA[gPlayers[player->time].character];
            } else {
                file = inst2_SkyPilotsFileB[gPlayers[player->bowlTime].character];
            }
            player->item[i + 2] = ModelRead3(dir | file, 0xA9D);
            Hu3DModelRotSet(player->item[i + 2], player->rot.x, player->rot.y, player->rot.z);
            Hu3DModelScaleSet(player->item[i + 2], player->scale, player->scale, player->scale);
            Hu3DMotionAttrChange(player->item[i + 2], 0, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(player->item[i + 2], Hu3DModelMotionMaxTimeGet(player->item[1]) / 2.0f);
        }
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = side;
        obj->work[1] = 0;
    }
}

// Puts the players of SkyPilots in their bubbles.
void inst2_SkyPilotsPlace(void) {
    inst2_PlayerPlace(0, 3, -70.0f, 0.0f, -80.0f);
    inst2_PlayerPlace(1, 4, -40.0f, 0.0f, -80.0f);
}

// Steers a player in the demo of SkyPilots.
void inst2_SkyPilotsControl(omObjData *obj) {
    s32 side = obj->work[0];
    InstPlayer *player = instPlayer[side];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    f32 stickX;
    f32 stickY;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(player->item[2], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(player->item[3], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[1], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[2], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[3], model->pos.x, model->pos.y, model->pos.z);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = side;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        stickX = -inst2_PadStickGet(player->time, 0) / 60.0f;
        stickY = inst2_PadStickGet(player->time, 1) / 120.0f;
        inst2_SkyPilotsTurn(player, stickX, player->time - side * 2);
        inst2_SkyPilotsPitch(player, stickY);
        stickX = inst2_PadStickGet(player->bowlTime, 0) / 60.0f;
        stickY = inst2_PadStickGet(player->bowlTime, 1) / 60.0f;
        inst2_SkyPilotsPedal(player, inst2_PadStickGet(player->bowlTime, 1) / 60.0f, player->bowlTime - side * 2);
        HuMtxRotXYZF(HmfModelData[player->model].mtx, player->rot.x, player->rot.y, player->rot.z);
        HuMtxRotXYZF(HmfModelData[player->item[0]].mtx, player->rot.x, player->rot.y, player->rot.z);
        HuMtxRotXYZF(HmfModelData[player->item[1]].mtx, player->rot.x, player->rot.y, player->rot.z);
        HuMtxRotXYZF(HmfModelData[player->item[2]].mtx, player->rot.x, player->rot.y, player->rot.z);
        HuMtxRotXYZF(HmfModelData[player->item[3]].mtx, player->rot.x, player->rot.y, player->rot.z);
    }
}

// Loads the players of the instructions of SpeedHockey.
void inst2_SpeedHockeyInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 file;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        player = instPlayer[i];
        if (gPlayers[i].group < 2) {
            file = 2;
        } else {
            file = 1;
        }
        player->model = ModelRead3(file | 0x2D0000, 0x69D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.2664f, 0.2664f, 0.2664f);
        player->item[0] = ModelRead3(inst2_SpeedHockeyItemFile[character] | 0x2D0000, 0x69D);
        Hu3DModelScaleSet(player->item[0], 0.4f, 0.4f, 0.4f);
        if (gPlayers[i].group < 2) {
            Hu3DModelRotSet(player->model, 30.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(player->item[0], 0.0f, 90.0f, 0.0f);
            HuMtxRotXYZF(HmfModelData[player->item[0]].mtx, 0.0f, 0.0f, 30.0f);
        } else {
            Hu3DModelRotSet(player->model, 30.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(player->item[0], 0.0f, -90.0f, 0.0f);
            HuMtxRotXYZF(HmfModelData[player->item[0]].mtx, 0.0f, 0.0f, -30.0f);
        }
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Puts the players of SpeedHockey in their bubbles.
void inst2_SpeedHockeyPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group < 2) {
            inst2_PlayerPlace(i, 3, gPlayers[i].group * 60.0f - 100.0f, -25.0f, -80.0f);
        } else {
            inst2_PlayerPlace(i, 4, (gPlayers[i].group - 2) * 60.0f + -50.0f, -25.0f, -80.0f);
        }
    }
}

// Steers a player in the demo of SpeedHockey.
void inst2_SpeedHockeyControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y + 20.0f, model->pos.z);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            player->speed = model->pos.z;
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        if (inst2_PadStickGet(playerNo, 1) > 10) {
            if (model->pos.z > player->speed - 80.0f) {
                model->pos.z -= 10.0f;
                model->pos.y += 3.0f;
            }
        }
        if (inst2_PadStickGet(playerNo, 1) < -10) {
            if (model->pos.z < player->speed + 80.0f) {
                model->pos.z += 10.0f;
                model->pos.y -= 3.0f;
            }
        }
        Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y + 20.0f, model->pos.z);
    }
}

// Loads the players of the instructions of CakeFactory.
void inst2_CakeFactoryInit(void) {
    InstPlayer *player;
    s32 dir;
    s32 i;

    inst2_PlayersInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        dir = CharFileNoTbl[gPlayers[i].character].motionDir;
        player = instPlayer[i];
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x5A), 0x1D);
        player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x49), 0x1D);
        player->motion[2] = Hu3DMotionCreate(DataRead(dir | 0x4A), 0x1D);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
    }
}

// Text that the tables of this overlay point to
const char inst2_Str_c100_1_atama[] = "c100_1-atama";
const char inst2_Str_c005_000_bmerge1[] = "c005_000-bmerge1";
const char inst2_Str_Luigi1_atama_1[] = "Luigi1-atama_1";
const char inst2_Str_c003_000_head_1[] = "c003_000-head_1";
const char inst2_Str_C002_000b_bmerge10_1[] = "C002_000b-bmerge10_1";
const char inst2_Str_c001_000_atama_2[] = "c001_000-atama_2";
const char inst2_Str_atama_2[] = "atama_2";
const char inst2_Str_Empty[] = "";

// Steers a player in the demo of CakeFactory.
void inst2_CakeFactoryControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        switch (obj->work[1]) {
            case 1:
                if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    obj->work[1] = 2;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 5, 0);
                }
                break;
            case 2:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 3;
                }
                break;
            case 3:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model) && inst2_PadBtnGet(playerNo, A_BUTTON) == 0) {
                    Hu3DMotionShiftSet(player->model, player->motion[2], 0, 5, 0);
                    obj->work[1] = 4;
                }
                break;
            case 4:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 5;
                }
                break;
            case 5:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 5, 2);
                    obj->work[1] = 6;
                }
                break;
            case 6:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 1;
                }
                break;
        }
    }
}

// Loads the players of the instructions of DungeonDash.
void inst2_DungeonDashInit(void) {
    InstPlayer *player;
    s32 dir;
    s32 i;

    inst2_PlayersInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        dir = CharFileNoTbl[gPlayers[i].character].motionDir;
        player = instPlayer[i];
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
        player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x29), 0x1D);
        player->motion[2] = Hu3DMotionCreate(DataRead(dir | 0x2A), 0x1D);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
    }
}

// Steers a player in the demo of DungeonDash.
void inst2_DungeonDashControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        switch (obj->work[1]) {
            case 1:
                if (inst2_PadStickGet(playerNo, 0) > 10.0f) {
                    obj->work[1] = 2;
                    Hu3DMotionSet(player->model, player->motion[1]);
                    Hu3DMotionAttrChange(player->model, 0, 0);
                }
                break;
            case 2:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    obj->work[1] = 3;
                }
                break;
            case 3:
                if (inst2_PadStickGet(playerNo, 0) < -10.0f) {
                    obj->work[1] = 4;
                    Hu3DMotionSet(player->model, player->motion[2]);
                    Hu3DMotionAttrChange(player->model, 0, 0);
                }
                break;
            case 4:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    obj->work[1] = 1;
                }
                break;
        }
    }
}

// Loads the players of the instructions of MagnetCarta.
void inst2_MagnetCartaInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        player->model = ModelRead(inst2_MagnetCartaFile[gPlayers[i].character] | 0x300000, 0x69D);
        player->item[0] = ModelRead(0x300002, 0x69D);
        player->item[1] = ModelRead(inst2_MagnetCartaItemFile[gPlayers[i].group] | 0x300000, 0x69D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.4f, 0.4f, 0.4f);
        Hu3DModelScaleSet(player->item[0], 0.4f, 0.4f, 0.4f);
        Hu3DModelScaleSet(player->item[1], 0.4f, 0.4f, 0.4f);
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Puts the players of MagnetCarta in their bubbles.
void inst2_MagnetCartaPlace(void) {
    s32 count1;
    s32 count2;
    s32 i;

    for (i = 0, count2 = 0, count1 = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            inst2_PlayerPlace(i, 4, count2 * 60.0f + -50.0f, -50.0f, -80.0f);
            count2++;
        } else {
            inst2_PlayerPlace(i, 3, count1 * 60.0f - 100.0f, -50.0f, -80.0f);
            count1++;
        }
    }
}

// Steers a player in the demo of MagnetCarta.
void inst2_MagnetCartaControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[1], model->pos.x, model->pos.y, model->pos.z);
    if (obj->work[1] == 12) {
        return;
    }
    if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else {
        if (instDemoState == INST_DEMO_LEAVE) {
            obj->work[1] = 12;
            leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
            leaveObj->work[0] = playerNo;
            leaveObj->work[1] = 0;
            return;
        }
        if (inst2_PadStickGet(playerNo, 0) > 10.0f) {
            player->rot.y -= 7.0f;
        }
        if (inst2_PadStickGet(playerNo, 0) < -10.0f) {
            player->rot.y += 7.0f;
        }
        Hu3DModelRotSet(player->model, 0.0f, player->rot.y, 0.0f);
        Hu3DModelRotSet(player->item[0], 0.0f, player->rot.y, 0.0f);
        Hu3DModelRotSet(player->item[1], 0.0f, player->rot.y, 0.0f);
    }
}

// The players leave after the demo of MagnetCarta.
void inst2_MagnetCartaLeave(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    Vec dir;

    switch (obj->work[1]) {
        case 0:
            player->pos.x = model->pos.x;
            player->pos.y = model->pos.y;
            player->pos.z = model->pos.z;
            HuVecCopyXYZ(&dir, player->pos.x, 0.0f, player->pos.y);
            player->angle = atan2df(dir.x, dir.z);
            player->time = 7;
            player->speed = (player->angle - player->rot.z) / 7.0f;
            obj->work[1] = 1;
            break;
        case 1:
            player->pos.x += sindf(player->angle) * 20.0f;
            player->pos.y += cosdf(player->angle) * 20.0f;
            player->rot.y += 20.0f;
            inst2_PlayerPosSet(playerNo);
            if (player->time != 0) {
                player->time--;
                player->rot.z -= player->speed;
            }
            if (player->pos.y < -500.0f) {
                Hu3DModelAttrChange(player->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                omDelObj(obj);
            }
            break;
    }
}

// Puff in front of the tank after a shot.
void inst2_ShellShockedShotMain(omObjData *obj) {
    InstPlayer *player = instPlayer[obj->work[2]];

    switch (obj->work[0]) {
        case 0:
            if (obj->work[1] == 0) {
                Hu3DModelPosSet(player->item[0], sindf(player->rot.y) * 70.0f + player->pos.x, player->pos.y + 30.0f, cosdf(player->rot.y) * 70.0f + player->pos.z);
            } else {
                Hu3DModelPosSet(player->item[0], sindf(player->rot.y) * 70.0f + player->pos.x, player->pos.y + 70.0f, cosdf(player->rot.y) * 70.0f + player->pos.z);
            }
            Hu3DModelRotSet(player->item[0], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(player->item[0], 0.1f, 0.1f, 0.1f);
            Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionSpeedSet(player->item[0], 2.5f);
            Hu3DMotionTimeSet(player->item[0], 0.0f);
            obj->work[0] = 1;
            break;
        case 1:
            if (Hu3DMotionTimeGet(player->item[0]) >= Hu3DModelMotionMaxTimeGet(player->item[0])) {
                Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                omDelObj(obj);
            }
            break;
    }
}

// Loads the players of the instructions of ShellShocked.
void inst2_ShellShockedInit(void) {
    InstGame *game = &inst2_DemoGameTbl[inst2_DemoGameNo];
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        character = gPlayers[i].character;
        if (_CheckFlag(FLAG_COASTER_LAST_GAME)) {
            if (gPlayers[i].group != 0) {
                character = 6;
            }
        }
        player->model = ModelRead(inst2_ShellShockedFile[character] | 0x320000, 0x6BD);
        player->scale = 0.5f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        inst2_ShellShockedParts[i][0] = Hu3DModelObjGroupGet(player->model, inst2_ShellShockedPartName[character][0]);
        inst2_ShellShockedParts[i][1] = Hu3DModelObjGroupGet(player->model, inst2_ShellShockedPartName[character][1]);
        inst2_ShellShockedParts[i][1]->rot.x = 0.0f;
        inst2_ShellShockedParts[i][1]->rot.y = 0.0f;
        inst2_ShellShockedParts[i][1]->rot.z = 0.0f;
        player->item[0] = ModelRead(0x32000B, 0x69D);
        obj = omAddObj(100, 0, 0, -1, game->control);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->work[2] = 0;
        obj = omAddObj(32000, 0, 0, -1, inst2_PlayerSync);
        obj->work[0] = i;
    }
}

// Steers a player in the demo of ShellShocked.
void inst2_ShellShockedControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst2_DemoGameTbl[inst2_DemoGameNo];
    omObjData *leaveObj;
    omObjData *effectObj;

    if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
        return;
    }
    if (instDemoState == INST_DEMO_LEAVE) {
        leaveObj = omAddObj(10, 0, 0, -1, game->leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        omDelObj(obj);
        return;
    }
    if (inst2_PadStickGet(playerNo, 0) > 10.0f) {
        player->rot.y -= 7.0f;
    }
    if (inst2_PadStickGet(playerNo, 0) < -10.0f) {
        player->rot.y += 7.0f;
    }
    switch (obj->work[1]) {
        case 2:
            if (--obj->work[2] == 0xFF) {
                obj->work[1] = 1;
            }
            break;
        case 3:
            switch (obj->work[2]) {
                case 0:
                    inst2_ShellShockedParts[playerNo][1]->rot.x -= 8.0f;
                    if (inst2_ShellShockedParts[playerNo][1]->rot.x < -45.0f) {
                        obj->work[2] = 1;
                        effectObj = omAddObj(1000, 0, 0, -1, inst2_ShellShockedShotMain);
                        effectObj->work[0] = 0;
                        effectObj->work[1] = 1;
                        effectObj->work[2] = playerNo;
                    }
                    break;
                case 1:
                    inst2_ShellShockedParts[playerNo][1]->rot.x += 5.0f;
                    if (inst2_ShellShockedParts[playerNo][1]->rot.x >= 0.0f) {
                        inst2_ShellShockedParts[playerNo][1]->rot.x = 0.0f;
                        obj->work[2] = 2;
                        obj->work[3] = 10;
                    }
                    break;
                case 2:
                    if (--obj->work[3] == 0xFF) {
                        obj->work[1] = 1;
                    }
                    break;
            }
            break;
    }
    if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0 && obj->work[1] == 1) {
        obj->work[1] = 2;
        obj->work[2] = 30;
        effectObj = omAddObj(1000, 0, 0, -1, inst2_ShellShockedShotMain);
        effectObj->work[0] = 0;
        effectObj->work[1] = 0;
        effectObj->work[2] = playerNo;
    }
    if (inst2_PadTrgGet(playerNo, B_BUTTON) != 0 && obj->work[1] == 1) {
        obj->work[1] = 3;
        obj->work[2] = 0;
    }
}

// Loads the players of the instructions of MechaMarathon.
void inst2_MechaMarathonInit(void) {
    InstPlayer *player;
    omObjData *obj;
    void *data;
    s32 character;
    s32 dir;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead3(dir | CharFileNoTbl[character].model[0], 0x69D);
        player->scale = 0.5f;
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        player->rot.x = 0.0f;
        player->rot.y = -30.0f;
        player->rot.z = 0.0f;
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        player->scale = 0.5f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->motion[0] = Hu3DMotionCreate(DataRead(inst2_MechaMarathonMotionFile[character] | 0x350000), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_PAUSE);
        player->item[0] = ModelRead3(0x35000C, 0x68D);
        for (j = 0; j < 3; j++) {
            data = DataRead(inst2_MechaMarathonTexFile[character * 3 + j] | 0x350000);
            HmfAnimCreate(HmfModelData[player->item[0]].hmf, data, 0, inst2_MechaMarathonTexName[j]);
            DataClose(data);
        }
        Hu3DModelRemakeStatic(player->item[0]);
        Hu3DModelDynamicFree(player->item[0]);
        Hu3DModelRotSet(player->item[0], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelScaleSet(player->item[0], 0.32000002f, 0.32000002f, 0.32000002f);
        player->motion[1] = Hu3DMotionCreate(DataRead(0x35000C), 0x1D);
        Hu3DMotionSet(player->item[0], player->motion[1]);
        Hu3DMotionAttrChange(player->item[0], 0, HU3D_MOTATTR_PAUSE);
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Puts the players of MechaMarathon in their bubbles.
void inst2_MechaMarathonPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst2_PlayerPlace(i, 3, i * 55.0f - 80.0f, -40.0f, -80.0f);
    }
}

// Steers a player in the demo of MechaMarathon.
void inst2_MechaMarathonControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst2_DemoGameTbl[inst2_DemoGameNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], sindf(model->rot.y) * 50.0f + model->pos.x, model->pos.y, cosdf(model->rot.y) * 50.0f + model->pos.z);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, game->leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        if (obj->work[1] == 2 && Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
            obj->work[1] = 1;
        }
        if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0 && inst2_PadTrgGet(playerNo, B_BUTTON) != 0 && obj->work[1] == 1) {
            obj->work[1] = 2;
            Hu3DMotionSet(player->model, player->motion[0]);
            Hu3DMotionSet(player->item[0], player->motion[1]);
        }
    }
}

// Text that the tables of this overlay point to
const char inst2_Str_143tank_kuppa_pipe[] = "143tank_kuppa-pipe";
const char inst2_Str_143tank_kuppa_kat[] = "143tank_kuppa-kat";
const char inst2_Str_143tank_bmerge2[] = "143tank-bmerge2";
const char inst2_Str_143tank_cube8[] = "143tank-cube8";
const char inst2_Str_heiho_mario_head_DEF[] = "heiho_mario_head_DEF";
const char inst2_Str_heiho_mario_elbow_DEF[] = "heiho_mario_elbow_DEF";
const char inst2_Str_heiho_mario_body_DEF[] = "heiho_mario_body_DEF";

// Loads the players of the instructions of RollCall.
void inst2_RollCallInit(void) {
    InstPlayer *player;
    omObjData *obj;
    void *data;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead3(dir | CharFileNoTbl[character].model[0], 0xA9D);
        player->scale = 0.4f;
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0xA2), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
        player->item[0] = ModelRead3(0x360002, 0xABD);
        Hu3DModelScaleSet(player->item[0], player->scale, player->scale, player->scale);
        Hu3DMotionAttrChange(player->item[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        player->item[1] = ModelRead3(0x360001, 0xAAD);
        Hu3DModelScaleSet(player->item[1], player->scale, player->scale, player->scale);
        Hu3DMotionAttrChange(player->item[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        HmfModelObjAttrSet(player->item[1], 0x180, 0);
        data = DataRead(0x360004);
        player->bowlTime = HmfAnimCreate(HmfModelData[player->item[1]].hmf, data, 0, "0_DEF");
        player->idleTime = HmfAnimLink(HmfModelData[player->item[1]].hmf, player->bowlTime, 0, "1_DEF");
        DataClose(data);
        HmfAnimTimeSet(player->bowlTime, 10);
        HmfAnimTimeSet(player->idleTime, 0);
        HmfAnimFlagSet(player->bowlTime, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        HmfAnimFlagSet(player->idleTime, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        Hu3DModelRemakeStatic(player->item[1]);
        Hu3DModelDynamicFree(player->item[1]);
        player->item[2] = ModelRead3(0x360003, 0xA9D);
        Hu3DModelScaleSet(player->item[2], player->scale, player->scale, player->scale);
        Hu3DMotionAttrChange(player->item[2], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        player->time = 0;
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Steers a player in the demo of RollCall.
void inst2_RollCallControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst2_DemoGameTbl[inst2_DemoGameNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(player->item[2], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[1], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[2], model->pos.x, model->pos.y, model->pos.z + 5.0f);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, game->leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0) {
            if (++player->time >= 100) {
                player->time = 99;
            }
        }
        if (inst2_PadTrgGet(playerNo, B_BUTTON) != 0) {
            if (--player->time < 0) {
                player->time = 0;
            }
        }
        if (player->time < 10) {
            HmfAnimTimeSet(player->bowlTime, 10);
        } else {
            HmfAnimTimeSet(player->bowlTime, player->time / 10);
        }

        HmfAnimTimeSet(player->idleTime, player->time % 10);
    }
}

// Loads the players of the instructions of AbandonShip.
void inst2_AbandonShipInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead3(dir | CharFileNoTbl[character].model[0], 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        player->rot.x = player->rot.z = 0.0f;
        player->rot.y = 250.0f;
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        player->scale = 0.4f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x8B), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_PAUSE);
        player->time = 0;
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->work[2] = 0;
    }
}

// Steers a player in the demo of AbandonShip.
void inst2_AbandonShipControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        switch (obj->work[1]) {
            case 1:
                if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    obj->work[1] = 2;
                    Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, 0);
                }
                break;
            case 2:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    obj->work[1] = 3;
                }
                break;
            case 3:
                if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    obj->work[1] = 4;
                    Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_REV);
                }
                break;
            case 4:
                if (Hu3DMotionTimeGet(player->model) <= 0.0f) {
                    obj->work[1] = 1;
                }
                break;
        }
        switch (player->time) {
            case 0:
                if (inst2_PadStickGet(playerNo, 0) < -20) {
                    player->time = 1;
                }
                break;
            case 1:
                model->rot.y -= 10.0f;
                if (model->rot.y < 90.0f) {
                    model->rot.y = 90.0f;
                    player->time = 2;
                }
                break;
            case 2:
                if (inst2_PadStickGet(playerNo, 0) > 20) {
                    player->time = 3;
                }
                break;
            case 3:
                model->rot.y += 10.0f;
                if (model->rot.y > 250.0f) {
                    model->rot.y = 250.0f;
                    player->time = 0;
                }
                break;
        }
    }
}

// Text that the tables of this overlay point to
const char inst2_Str_152_01f_DEF[] = "152_01f_DEF";
const char inst2_Str_152_01e_DEF[] = "152_01e_DEF";
const char inst2_Str_152_01d_DEF[] = "152_01d_DEF";
const char inst2_Str_152_01c_DEF[] = "152_01c_DEF";
const char inst2_Str_152_01b_DEF[] = "152_01b_DEF";
const char inst2_Str_152_01a_DEF[] = "152_01a_DEF";

// Loads the players of the instructions of BumperBalls.
void inst2_BumperBallsInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 i;

    ModelRead3(0x3A0007, 0xA9D);
    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->scale = 0.4f;
        player->model = ModelRead3(0x3A0006, 0xA8D);
        Hu3DModelTexReplace(player->model, inst2_Str_152_01a_DEF, inst2_BumperBallsTexName[character]);
        Hu3DModelRemakeStatic(player->model);
        Hu3DModelDynamicFree(player->model);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        player->rot.x = player->rot.y = player->rot.z = 0.0f;
        player->speed = 0.0f;
        player->baseY = 0.5f;
        player->item[0] = ModelRead3(dir | CharFileNoTbl[character].model[0], 0xA9D);
        Hu3DModelScaleSet(player->item[0], player->scale, player->scale, player->scale);
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x5B), 0x1D);
        player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x5C), 0x1D);
        player->motion[2] = Hu3DMotionCreate(DataRead(dir | 0x5D), 0x1D);
        Hu3DMotionSet(player->item[0], player->motion[0]);
        Hu3DMotionAttrChange(player->item[0], 0, HU3D_MOTATTR_LOOP);
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->work[2] = 0;
    }
}

// Steers a player in the demo of BumperBalls.
void inst2_BumperBallsControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst2_DemoGameTbl[inst2_DemoGameNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    f32 stickX;
    s32 length;
    Vec stick;
    Vec *stickPtr;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y + 24.0f, model->pos.z);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, game->leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        if (ABS(inst2_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst2_PadStickGet(playerNo, 1)) > 10.0f) {
            stickX = inst2_PadStickGet(playerNo, 0);
            player->rot.y = atan2df(stickX, -inst2_PadStickGet(playerNo, 1));
        }
        stickPtr = &stick;
        stick.x = inst2_PadStickGet(playerNo, 0);
        stick.y = 0.0f;
        stick.z = inst2_PadStickGet(playerNo, 1);
        length = HuVecGetLength3F(stickPtr);
        if (length > 5.0f) {
            player->speed += length * 0.02f;
            if (player->speed > 10.0f) {
                player->speed = 10.0f;
            }
        }
        player->rot.x = HuAngleWrap(player->rot.x + player->speed);
        player->speed -= 0.7f;
        if (player->speed < 0.0f) {
            player->speed = 0.0f;
        }
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelRotSet(player->item[0], 0.0f, player->rot.y, 0.0f);
        if (ABS(inst2_PadStickGet(playerNo, 0)) > 30.0f || ABS(inst2_PadStickGet(playerNo, 1)) > 30.0f) {
            if (obj->work[2] != 2) {
                obj->work[2] = 2;
                Hu3DMotionShiftSet(player->item[0], player->motion[2], 0, 5, 2);
            }
        } else if (ABS(inst2_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst2_PadStickGet(playerNo, 1)) > 10.0f) {
            if (obj->work[2] != 1) {
                obj->work[2] = 1;
                Hu3DMotionShiftSet(player->item[0], player->motion[1], 0, 5, 2);
            }
        } else if (obj->work[2] != 0) {
            obj->work[2] = 0;
            Hu3DMotionShiftSet(player->item[0], player->motion[0], 0, 5, 2);
        }
    }
}

// Loads the players of the instructions of HoneycombHavoc.
void inst2_HoneycombHavocInit(void) {
    InstPlayer *player;
    omObjData *obj;
    HookWork *work;
    s32 i;

    inst2_PlayersInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        player->motion[5] = Hu3DMotionCreate(DataRead(CharFileNoTbl[gPlayers[i].character].motionDir | 0x13), 0x1D);
        Hu3DMotionOverlaySet(player->model, player->motion[5], 2);
        player->item[0] = ModelRead(0x3D000C, 0x69D);
        obj = omAddObj(100, 0, 0, -1, inst2_HookModel);
        obj->work[0] = 1;
        obj->data = HuMemAllocTag(sizeof(HookWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(HookWork));
        work = obj->data;
        work->model = player->item[0];
        work->parent = player->model;
        work->name = "item_hook";
    }
}

// Loads the players of the instructions of SkateboardScamper.
void inst2_SkateboardScamperInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 i;

    MgPhysicsInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead3(0x3F000B, 0x68D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        player->item[1] = ModelRead(0x3F000C, 0x68D);
        Hu3DModelTexReplace(player->model, inst2_SkateboardScamperTexName[0], inst2_SkateboardScamperTexName[character]);
        Hu3DModelRemakeStatic(player->model);
        Hu3DModelDynamicFree(player->model);
        player->scale = 0.4f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->item[0] = ModelRead(dir | CharFileNoTbl[character].model[0], 0x69D);
        Hu3DModelScaleSet(player->item[0], 0.4f, 0.4f, 0.4f);
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x1D), 0x1D);
        player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x1E), 0x1D);
        player->motion[2] = Hu3DMotionCreate(DataRead(dir | 0x1F), 0x1D);
        player->motion[3] = Hu3DMotionCreate(DataRead(dir | 0x35), 0x1D);
        Hu3DMotionSet(player->item[0], player->motion[0]);
        Hu3DMotionAttrChange(player->item[0], 0, HU3D_MOTATTR_LOOP);
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Text that the tables of this overlay point to
const char inst2_Str_m159_05_DEF[] = "m159_05_DEF";
const char inst2_Str_m159_04_DEF[] = "m159_04_DEF";
const char inst2_Str_m159_03_DEF[] = "m159_03_DEF";
const char inst2_Str_m159_02_DEF[] = "m159_02_DEF";
const char inst2_Str_m159_01_DEF[] = "m159_01_DEF";
const char inst2_Str_m159_00_DEF[] = "m159_00_DEF";
const char inst2_Str_Empty_2[] = "";

// Steers a player in the demo of SkateboardScamper.
void inst2_SkateboardScamperControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    HmfModel *itemModel = &HmfModelData[player->item[0]];
    omObjData *leaveObj;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelRotSet(player->item[0], player->rot.x, player->rot.y, player->rot.z);
    } else if (obj->work[1] == 0) {
        player->pos.y = player->groundY = model->pos.y;
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        switch (obj->work[1]) {
            case 2:
                if (Hu3DMotionShiftTimeGet(player->item[0]) == -1.0f) {
                    obj->work[1] = 3;
                }
                break;
            case 3:
                if (Hu3DMotionTimeGet(player->item[0]) >= Hu3DModelMotionMaxTimeGet(player->item[0])) {
                    Hu3DMotionShiftSet(player->item[0], player->motion[0], 0, 10, 2);
                    obj->work[1] = 4;
                }
                break;
            case 4:
                if (Hu3DMotionShiftTimeGet(player->item[0]) == -1.0f) {
                    obj->work[1] = 1;
                }
                break;
            case 5:
                inst2_FallStep(&player->velocity.x, &player->pos.y, player->scale);
                if (model->rot.x > -45.0f) {
                    model->rot.x -= 3.5f;
                }
                if (player->pos.y <= player->groundY) {
                    player->pos.y = player->groundY;
                    Hu3DMotionSet(player->item[0], player->motion[3]);
                    player->time = Hu3DModelMotionMaxTimeGet(player->item[0]);
                    obj->work[1] = 6;
                }
                itemModel->pos.y = model->pos.y = player->pos.y;
                break;
            case 6:
                model->rot.x += 15.0f;
                if (model->rot.x > 0.0f) {
                    model->rot.x = 0.0f;
                }
                if (player->time <= Hu3DMotionTimeGet(player->item[0])) {
                    Hu3DMotionShiftSet(player->item[0], player->motion[0], 0, 10, 2);
                    obj->work[1] = 7;
                }
                break;
            case 7:
                obj->work[1] = 1;
                break;
        }
        if (inst2_PadTrgGet(playerNo, B_BUTTON) != 0 && obj->work[1] == 1) {
            obj->work[1] = 2;
            Hu3DMotionShiftSet(player->item[0], player->motion[1], 0, 5, 0);
        }
        if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0 && obj->work[1] == 1) {
            obj->work[1] = 5;
            Hu3DMotionShiftSet(player->item[0], player->motion[2], 0, 5, 0);
            player->velocity.x = -MgJumpSpeed;
        }
        itemModel->rot.y = model->rot.y = HuAngleWrap(model->rot.y + 2.0f);
    }
}

// Loads the players of the instructions of SlotCarDerby.
void inst2_SlotCarDerbyInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead3(inst2_SlotCarDerbyFile[character] | 0x400000, 0xA9D);
        player->scale = 0.5f;
        player->rot.x = player->rot.y = player->rot.z = 0.0f;
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->item[0] = ModelRead(dir | CharFileNoTbl[character].model[1], 0xA9D);
        Hu3DModelObjLink(player->item[0], inst2_HeadNameTbl[character], player->model, "head");
        Hu3DModelScaleSet(player->item[0], player->scale, player->scale, player->scale);
        player->time = 0;
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Puts the players of SlotCarDerby in their bubbles.
void inst2_SlotCarDerbyPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst2_PlayerPlace(i, 3, i * 60.0f - 100.0f, -20.0f, -80.0f);
    }
}

// Steers a player in the demo of SlotCarDerby.
void inst2_SlotCarDerbyControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    f32 stickX;
    f32 stickY;
    f32 speed;
    f32 angle;
    f32 x;
    f32 z;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
    } else if (obj->work[1] == 0) {
        player->pos.x = model->pos.x;
        player->pos.y = player->groundY = model->pos.y;
        player->pos.z = model->pos.z;
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        stickX = inst2_PadStickGet(playerNo, 0) / 10;
        stickY = inst2_PadStickGet(playerNo, 1) / 10;
        speed = stickX * stickX + stickY * stickY;
        if (speed != 0.0f) {
            player->time = speed / 2.0f;
            if (player->time <= 30) {
                angle = player->time;
            } else {
                angle = 30.0f;
            }
        } else {
            if (player->time != 0) {
                player->time /= 2;
                if (player->time < 0.5f) {
                    player->time = 0;
                }
            }
            angle = player->time;
        }
        player->rot.x = -angle;
        x = sindf(player->rot.y) * player->time / 2.0f + player->pos.x;
        z = cosdf(player->rot.y) * player->time / 2.0f + player->pos.z;
        Hu3DModelPosSet(player->model, x, sindf(angle) * 20.0f + player->pos.y, z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        player->rot.y = HuAngleWrap(player->rot.y + 1.0f);
    }
}

// Loads the players of the instructions of ShyGuySays.
void inst2_ShyGuySaysInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead(dir | CharFileNoTbl[character].model[0], 0xABD);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        player->scale = 0.3f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        for (j = 0; j < 4; j++) {
            player->item[j] = ModelRead3(inst2_ShyGuySaysItemFile[character][j] | 0x410000, 0xABD);
        }
        Hu3DModelObjLink(player->item[0], inst2_ShyGuySaysHandName[character][0], player->model, inst2_ShyGuySaysHandPartName[character][0]);
        Hu3DModelObjLink(player->item[1], inst2_ShyGuySaysHandName[character][1], player->model, inst2_ShyGuySaysHandPartName[character][1]);
        player->speed = 0.0f;
        Hu3DModelVtxBufferCopy(player->item[0]);
        Hu3DModelVtxBufferCopy(player->item[1]);
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x4B), 0x1D);
        player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x4C), 0x1D);
        player->motion[2] = Hu3DMotionCreate(DataRead(dir | 0x4D), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->work[2] = 0;
    }
}

// Puts the players of ShyGuySays in their bubbles.
void inst2_ShyGuySaysPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i < 2) {
            inst2_PlayerPlace(i, 3, i * 100.0f - 90.0f, 20.0f, -80.0f);
        } else {
            inst2_PlayerPlace(i, 3, (i - 2.0f) * 100.0f - 40.0f, -20.0f, -80.0f);
        }
    }
}

// Steers a player in the demo of ShyGuySays.
void inst2_ShyGuySaysControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    InstGame *game = &inst2_DemoGameTbl[inst2_DemoGameNo];
    omObjData *leaveObj;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, 0.0f, 0.0f, player->rot.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, game->leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        switch (obj->work[1]) {
            case 1:
                if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    obj->work[1] = 2;
                    Hu3DMotionShiftSet(player->model, player->motion[2], 0, 2, 0);
                } else if (inst2_PadTrgGet(playerNo, B_BUTTON) != 0) {
                    obj->work[1] = 2;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 2, 0);
                }
                break;
            case 2:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 3;
                }
                break;
            case 3:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    obj->work[1] = 4;
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 20, 0);
                }
                break;
            case 4:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 1;
                }
                break;
        }
        player->speed += 10.0f;
        if (player->speed > 180.0f) {
            player->speed -= 180.0f;
        }
        player->baseY = sindf(player->speed);
        Hu3DModelVtxBlend(player->item[0], player->item[2], player->baseY);
        Hu3DModelVtxBlend(player->item[1], player->item[3], player->baseY);
    }
}

// Loads the players of the instructions of SneakNSnore.
void inst2_SneakNSnoreInit(void) {
    InstPlayer *player;
    omObjData *obj;
    HookWork *work;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead(dir | CharFileNoTbl[character].model[0], 0x69D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
        player->item[0] = ModelRead3(inst2_SneakNSnoreItemFile[character] | 0x420000, 0x69D);
        obj = omAddObj(100, 0, 0, -1, inst2_HookModel);
        obj->work[0] = 1;
        obj->data = HuMemAllocTag(sizeof(HookWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(HookWork));
        work = obj->data;
        work->model = player->item[0];
        work->parent = player->model;
        work->name = "item_hook";
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x82), 0x1D);
        player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x83), 0x1D);
        player->motion[2] = Hu3DMotionCreate(DataRead(dir | 0x84), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
        player->time = 0;
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->work[2] = 0;
        obj->work[3] = 0;
    }
}

// Steers a player in the demo of SneakNSnore.
void inst2_SneakNSnoreControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    InstGame *game = &inst2_DemoGameTbl[inst2_DemoGameNo];
    omObjData *leaveObj;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, 0.0f, 0.0f, player->rot.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, game->leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        if (ABS(inst2_PadStickGet(playerNo, 1)) > 10.0f) {
            if (obj->work[2] != 1) {
                obj->work[2] = 1;
                player->time = 0;
                Hu3DMotionShiftSet(player->model, player->motion[1], 0, 5, 2);
                Hu3DMotionSpeedSet(player->model, 1.0f);
            }
            if (ABS(inst2_PadStickGet(playerNo, 1)) > 40) {
                player->time++;
            }
        } else if (obj->work[2] != 0 && obj->work[2] != 6) {
            if (obj->work[3]++ >= 3) {
                obj->work[3] = 0;
                obj->work[2] = 6;
                if (player->time < 30) {
                    Hu3DMotionSpeedSet(player->model, 0.5f);
                } else {
                    Hu3DMotionSpeedSet(player->model, 1.0f);
                }
                Hu3DMotionSet(player->model, player->motion[2]);
            }
        }
    }
}

// Loads the players of the instructions of DriversEd.
void inst2_DriversEdInit(void) {
    InstPlayer *player;
    omObjData *obj;

    player = instPlayer[inst2_DemoControlPlayer];
    player->model = ModelRead(inst2_DriversEdFile[gPlayers[inst2_DemoControlPlayer].character] | 0x430000, 0x69D);
    Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
    player->scale = 0.5f;
    Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
    obj = omAddObj(100, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
    obj->work[0] = inst2_DemoControlPlayer;
    obj->work[1] = 0;
    obj = omAddObj(32000, 0, 0, -1, inst2_PlayerSync);
    obj->work[0] = inst2_DemoControlPlayer;
}

// Steers a player in the demo of DriversEd.
void inst2_DriversEdControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    omObjData *leaveObj;

    if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else {
        if (instDemoState == INST_DEMO_LEAVE) {
            leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
            leaveObj->work[0] = playerNo;
            leaveObj->work[1] = 0;
            return;
        }
        if (inst2_PadStickGet(playerNo, 0) > 10.0f) {
            player->rot.y -= 7.0f;
        }
        if (inst2_PadStickGet(playerNo, 0) < -10.0f) {
            player->rot.y += 7.0f;
        }
        Hu3DModelRotSet(player->model, 0.0f, player->rot.y, 0.0f);
    }
}

// Loads the players of the instructions of LooneyLumberjacks.
void inst2_LooneyLumberjacksInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead(dir | CharFileNoTbl[character].model[0], 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        if (gPlayers[i].group < 2) {
            if (gPlayers[i].group != 0) {
                player->rot.y = -90.0f;
            } else {
                player->rot.y = 90.0f;
            }
        } else {
            if (gPlayers[i].group != 2) {
                player->rot.y = -90.0f;
            } else {
                player->rot.y = 90.0f;
            }
        }

        Hu3DModelRotSet(player->model, 0.0f, player->rot.y, 0.0f);
        player->scale = 0.4f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0xC0), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(player->model, Hu3DModelMotionMaxTimeGet(player->model) / 2.0f);
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Puts the players of LooneyLumberjacks in their bubbles.
void inst2_LooneyLumberjacksPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group < 2) {
            inst2_PlayerPlace(i, 3, gPlayers[i].group * 90.0f - 100.0f, -50.0f, -80.0f);
        } else {
            inst2_PlayerPlace(i, 4, (gPlayers[i].group - 2) * 90.0f + -80.0f, -50.0f, -80.0f);
        }
    }
}

// Steers a player in the demo of LooneyLumberjacks.
void inst2_LooneyLumberjacksControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        switch (obj->work[1]) {
            case 1:
                if (inst2_PadBtnGet(playerNo, A_BUTTON) != 0) {
                    Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, 0);
                    obj->work[1] = 2;
                } else if (inst2_PadBtnGet(playerNo, B_BUTTON) != 0) {
                    Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_REV);
                    obj->work[1] = 3;
                }
                break;
            case 2:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    obj->work[1] = 1;
                }
                break;
            case 3:
                if (Hu3DMotionTimeGet(player->model) <= 0.0f) {
                    obj->work[1] = 1;
                }
                break;
        }
    }
}

// Text that the tables of this overlay point to
const char inst2_Str_c005_000_bmerge6[] = "c005_000-bmerge6";
const char inst2_Str_c005_000_bmerge4[] = "c005_000-bmerge4";
const char inst2_Str_Luigi1_migi_te1_1[] = "Luigi1-migi-te1_1";
const char inst2_Str_Luigi1_migi_te1_2[] = "Luigi1-migi-te1_2";
const char inst2_Str_c003_000_bmerge1_8[] = "c003_000-bmerge1_8";
const char inst2_Str_c003_000_bmerge1_13_1[] = "c003_000-bmerge1_13_1";
const char inst2_Str_C002_000b_bmerge16[] = "C002_000b-bmerge16";
const char inst2_Str_C002_000b_bmerge14[] = "C002_000b-bmerge14";
const char inst2_Str_c001_000_migi_te2_3[] = "c001_000-migi-te2_3";
const char inst2_Str_c001_000_migi_te2_2[] = "c001_000-migi-te2_2";
const char inst2_Str_migi_te3_2_1[] = "migi-te3_2_1";
const char inst2_Str_migi_te2_4[] = "migi-te2_4";

// Loads the players of the instructions of QuicksandCache.
void inst2_QuicksandCacheInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        if (gPlayers[i].group == 0) {
            player->model = ModelRead3(0x80081, 0xA9D);
            player->scale = 0.4f;
            Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
            player->item[0] = ModelRead3(dir | CharFileNoTbl[character].model[0], 0xA9D);
            Hu3DModelObjLink(player->item[0], inst2_HeadNameTbl[character], player->model, "21_kimoti_1b-atama_3");
            player->motion[0] = Hu3DMotionCreate(DataRead(0x80083), 0x1D);
            player->motion[1] = Hu3DMotionCreate(DataRead(0x8008A), 0x1D);
            Hu3DMotionSet(player->model, player->motion[0]);
            Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
            obj = omAddObj(32000, 0, 0, -1, inst2_QuicksandCacheControl);
            obj->work[0] = i;
            obj->work[1] = 0;
        } else {
            inst2_PlayerCreate(i, 1);
        }
    }
}

// Steers a player in the demo of QuicksandCache.
void inst2_QuicksandCacheControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        if (ABS(inst2_PadStickGet(playerNo, 0)) > 10 || ABS(inst2_PadStickGet(playerNo, 1)) > 10) {
            switch (obj->work[1]) {
                case 1:
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 10, 0);
                    obj->work[1] = 2;
                    break;
                case 2:
                    if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                        obj->work[1] = 3;
                    }
                    break;
                case 3:
                    if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                        Hu3DMotionShiftSet(player->model, player->motion[0], 0, 10, 0);
                        obj->work[1] = 1;
                    }
                    break;
            }
        }
    }
}

// Loads the players of the instructions of BowsersBigBlast.
void inst2_BowsersBigBlastInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead(dir | CharFileNoTbl[character].model[0], 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
        player->motion[0] = HmfModelData[player->model].motionNo;
        player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x15), 0x1D);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
        player->sprite = SprModelRead(0x49000B, 0x29D, 8);
        Hu3DModelScaleSet(HmfSprData[player->sprite].model, 2.0f, 1.75f, 1.0f);
        HmfSprAttrChange(player->sprite, HMFSPR_ATTR_STOP, HMFSPR_ATTR_STOP);
        HmfSprData[player->sprite].frame = 0;
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Steers a player in the demo of BowsersBigBlast.
void inst2_BowsersBigBlastControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    Hu3DModelAttrChange(HmfSprData[player->sprite].model, HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(HmfSprData[player->sprite].model, model->pos.x, model->pos.y + 20.0f, model->pos.z + 50.0f);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        switch (obj->work[1]) {
            case 1:
                if (inst2_PadBtnGet(playerNo, A_BUTTON) != 0) {
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 10, 0);
                    obj->work[1] = 2;
                }
                break;
            case 2:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 3;
                    HmfSprAttrChange(player->sprite, HMFSPR_ATTR_STOP, 0);
                }
                break;
            case 3:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 10, 2);
                    obj->work[1] = 4;
                }
                break;
        }
    }
}

// Turns the submarine to the side with the stick of the first player of the team.
void inst2_TorpedoTargetsTurn(InstPlayer *player, f32 stick, s32 side) {
    f32 angle;
    f32 time;

    stick *= 10.0f;
    if (stick > 10.0f) {
        stick = 10.0f;
    }
    if (stick < -10.0f) {
        stick = -10.0f;
    }
    if (stick != 0.0f) {
        player->speed += stick * 0.05f;
        if (player->speed > 0.0f) {
            if (player->speed > stick) {
                player->speed *= 0.9f;
            }
        } else if (player->speed < stick) {
            player->speed *= 0.9f;
        }
    } else {
        player->speed *= 0.9f;
    }
    angle = player->speed;
    if (angle >= 9.0f) {
        angle = 9.5f;
    }
    if (player->speed <= -9.0f) {
        angle = -9.5f;
    }
    time = 10.0f - angle;
    Hu3DMotionTimeSet(player->item[0], time);
    player->rot.y = 200.0f - time * 20.0f / 10.0f;
    player->rot.z = 10.0f - time * 10.0f / 10.0f;
}

// Tilts the submarine up and down with the same stick.
void inst2_TorpedoTargetsPitch(InstPlayer *player, f32 stick) {
    f32 angle;
    f32 time;

    stick *= 20.0f;
    if (stick > 10.0f) {
        stick = 10.0f;
    }
    if (stick < -10.0f) {
        stick = -10.0f;
    }
    if (stick != 0.0f) {
        player->baseY += stick * 0.05f;
        if (player->baseY > 0.0f) {
            if (player->baseY > stick) {
                player->baseY *= 0.9f;
            }
        } else if (player->baseY < stick) {
            player->baseY *= 0.9f;
        }
    } else {
        player->baseY *= 0.9f;
    }
    angle = player->baseY;
    if (angle >= 9.0f) {
        angle = 9.5f;
    }
    if (player->baseY <= -9.0f) {
        angle = -9.5f;
    }
    time = 10.0f - angle;
    Hu3DMotionTimeSet(player->item[1], time);
    player->rot.x = 20.0f - time * 20.0f / 10.0f;
}

// A runs the propeller forward, B backward.
void inst2_TorpedoTargetsSpeed(InstPlayer *player) {
    if (inst2_PadBtnGet(player->time, A_BUTTON) != 0) {
        player->baseZ += 0.02f;
        if (player->baseZ > 1.2f) {
            player->baseZ = 1.2f;
        }
    } else if (inst2_PadBtnGet(player->time, B_BUTTON) != 0) {
        player->baseZ -= 0.02f;
        if (player->baseZ < -1.2f) {
            player->baseZ = -1.2f;
        }
    } else {
        player->baseZ *= 0.9f;
    }
    if (player->baseZ > 0.0f) {
        Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP);
    } else {
        Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
    }
    Hu3DMotionSpeedSet(player->model, __builtin_fabsf(player->baseZ)
);
}

// Loads the players of the instructions of TorpedoTargets.
void inst2_TorpedoTargetsInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 file;
    s32 dir;
    s32 side;
    s32 i;

    for (side = 0; side < 2; side++) {
        player = instPlayer[side];
        player->model = ModelRead((side != 0) ? 0x4A0005 : 0x4A0000, 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        player->scale = 0.3f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->rot.x = player->rot.z = 0.0f;
        player->rot.y = 180.0f;
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        Hu3DMotionTimeSet(player->model, Hu3DModelMotionMaxTimeGet(player->model) / 2.0f);
        player->item[0] = ModelRead((side != 0) ? 0x4A0006 : 0x4A0001, 0xA9D);
        Hu3DModelRotSet(player->item[0], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelScaleSet(player->item[0], player->scale, player->scale, player->scale);
        Hu3DMotionAttrChange(player->item[0], 0, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(player->item[0], Hu3DModelMotionMaxTimeGet(player->item[0]) / 2.0f);
        player->item[1] = ModelRead((side != 0) ? 0x4A0007 : 0x4A0002, 0xA9D);
        Hu3DModelRotSet(player->item[1], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelScaleSet(player->item[1], player->scale, player->scale, player->scale);
        Hu3DMotionAttrChange(player->item[1], 0, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(player->item[1], Hu3DModelMotionMaxTimeGet(player->item[1]) / 2.0f);
        player->item[2] = ModelRead((side != 0) ? 0x4A0008 : 0x4A0003, 0xA9D);
        Hu3DModelRotSet(player->item[2], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelScaleSet(player->item[2], player->scale, player->scale, player->scale);
        player->item[3] = ModelRead((side != 0) ? 0x4A0009 : 0x4A0004, 0xA9D);
        Hu3DModelRotSet(player->item[3], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelScaleSet(player->item[3], player->scale, player->scale, player->scale);
        Hu3DMotionTimeSet(player->item[3], Hu3DModelMotionMaxTimeGet(player->item[3]));
        player->item[4] = ModelRead((side != 0) ? 0x4A000B : 0x4A000A, 0xA9D);
        Hu3DModelRotSet(player->item[4], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelScaleSet(player->item[4], player->scale, player->scale, player->scale);
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (gPlayers[i].group == side * 2) {
                break;
            }
        }
        player->time = i;
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (gPlayers[i].group == side * 2 + 1) {
                break;
            }
        }
        player->bowlTime = i;
        player->idleTime = 0;
        player->stick = 0;
        player->speed = player->baseY = player->baseZ = 0.0f;
        for (i = 0, dir = 0x4A0000; i < 2; i++) {
            if (i == 0) {
                file = inst2_TorpedoTargetsFileA[gPlayers[player->time].character];
            } else {
                file = inst2_TorpedoTargetsFileB[gPlayers[player->bowlTime].character];
            }
            player->item[i + 5] = ModelRead3(dir | file, 0xA9D);
            Hu3DModelRotSet(player->item[i + 5], player->rot.x, player->rot.y, player->rot.z);
            Hu3DModelScaleSet(player->item[i + 5], player->scale, player->scale, player->scale);
            Hu3DMotionAttrChange(player->item[i + 5], 0, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(player->item[i + 5], Hu3DModelMotionMaxTimeGet(player->item[1]) / 2.0f);
        }
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = side;
        obj->work[1] = 0;
    }
}

// Puts the players of TorpedoTargets in their bubbles.
void inst2_TorpedoTargetsPlace(void) {
    inst2_PlayerPlace(0, 3, -70.0f, 0.0f, -80.0f);
    inst2_PlayerPlace(1, 4, -40.0f, 0.0f, -80.0f);
}

// Steers a player in the demo of TorpedoTargets.
void inst2_TorpedoTargetsControl(omObjData *obj) {
    s32 side = obj->work[0];
    InstPlayer *player = instPlayer[side];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    f32 stickX;
    f32 stickY;

    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[1], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[2], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[3], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[4], model->pos.x, model->pos.y - player->scale * 122.5f, model->pos.z);
    Hu3DModelPosSet(player->item[5], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[6], model->pos.x, model->pos.y, model->pos.z);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(player->item[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(player->item[3], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(player->item[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(player->item[5], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(player->item[6], HU3D_ATTR_DISPOFF, 0);
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = side;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        stickX = -inst2_PadStickGet(player->time, 0) / 60.0f;
        stickY = inst2_PadStickGet(player->time, 1) / 120.0f;
        inst2_TorpedoTargetsTurn(player, stickX, player->time - side * 2);
        inst2_TorpedoTargetsPitch(player, stickY);
        inst2_TorpedoTargetsSpeed(player);
        switch (player->idleTime) {
            case 0:
                if (inst2_PadTrgGet(player->bowlTime, A_BUTTON) != 0) {
                    Hu3DModelAttrChange(player->item[2], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(player->item[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DMotionAttrChange(player->item[2], HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
                    Hu3DMotionTimeSet(player->item[2], Hu3DModelMotionMaxTimeGet(player->item[2]));
                    player->idleTime = 1;
                    player->stick = 30;
                }
                break;
            case 1:
                if (--player->stick == -1) {
                    Hu3DModelAttrChange(player->item[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(player->item[3], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionTimeSet(player->item[3], 0.0f);
                    player->idleTime = 2;
                }
                break;
            case 2:
                if (Hu3DMotionTimeGet(player->item[3]) >= Hu3DModelMotionMaxTimeGet(player->item[3])) {
                    player->idleTime = 0;
                }
                break;
        }
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelRotSet(player->item[0], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelRotSet(player->item[1], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelRotSet(player->item[2], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelRotSet(player->item[3], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelRotSet(player->item[4], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelRotSet(player->item[5], player->rot.x, player->rot.y, player->rot.z);
        Hu3DModelRotSet(player->item[6], player->rot.x, player->rot.y, player->rot.z);
    }
}

// Loads the players of the instructions of DeepSeaSalvage.
void inst2_DeepSeaSalvageInit(void) {
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead3(inst2_DeepSeaSalvageFile[character] | 0x4C0000, 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        player->rot.x = player->rot.z = 0.0f;
        player->rot.y = 90.0f;
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        player->scale = 0.3f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->item[0] = ModelRead3(dir | CharFileNoTbl[character].model[1], 0xA9D);
        Hu3DModelObjLink(player->item[0], inst2_HeadNameTbl[character], player->model, "kubi");
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(player->model, 0.0f);
        player->speed = 0.0f;
        player->baseY = -10.0f;
        obj = omAddObj(32000, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->work[2] = 0;
    }
}

// Steers a player in the demo of DeepSeaSalvage.
void inst2_DeepSeaSalvageControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            player->groundY = model->pos.y;
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst2_DemoGameTbl[inst2_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        if (ABS(inst2_PadStickGet(playerNo, 0)) >= 5) {
            if (inst2_PadStickGet(playerNo, 0) < 0) {
                player->speed -= 1.0f;
                if (player->speed < -8.0f) {
                    player->speed = -8.0f;
                }
            } else {
                player->speed += 1.0f;
                if (player->speed > 8.0f) {
                    player->speed = 8.0f;
                }
            }
        }
        if (player->speed < 0.0f) {
            model->rot.y -= 11.25f;
            if (model->rot.y < -90.0f) {
                model->rot.y = -90.0f;
            }
        } else {
            model->rot.y += 11.25f;
            if (model->rot.y > 90.0f) {
                model->rot.y = 90.0f;
            }
        }
        if (inst2_PadTrgGet(playerNo, A_BUTTON) != 0) {
            player->baseY += 1.2f;
        }
        player->baseY -= 0.075f;
        if (player->baseY > 3.0f) {
            player->baseY = 3.0f;
        }
        if (player->baseY < -3.0f) {
            player->baseY = -3.0f;
        }
        model->pos.y += player->baseY;
        if (model->pos.y >= player->groundY + 50.0f) {
            model->pos.y = player->groundY + 50.0f;
            player->baseY = 0.0f;
        } else if (model->pos.y <= player->groundY) {
            model->pos.y = player->groundY;
        }
    }
}

// Puts the players in their bubbles.
void inst2_DemoPlace(void) {
    inst2_GamePlace();
}

// All players stand.
void inst2_DemoIdle(void) {
    inst2_PlayersIdle();
}

// All players play motion 10.
void inst2_DemoWin(void) {
    inst2_PlayersWin();
}

// Loads the players of the minigame.
void inst2_DemoSetup(void) {
    inst2_DemoGameNo = inst2_DemoGameNoNext - 29;
    inst2_GameInit();
}
