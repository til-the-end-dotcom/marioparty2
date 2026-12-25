/*
 * The screen before a minigame of a board: name, picture and pages with the rules, control and advice, while the
 * players move in a small demo above the text. START starts the game, R a practice if there is one, C left and right
 * turn the pages.
 *
 * This overlay is for the minigames 1 to 29 (GwSystem.chosenMinigameIndex), overlay 60 is for the rest. Both have the
 * same screen code; what differs is the demo of each minigame: ...Init loads its players, ...Control moves them with
 * the controllers, ...Place puts them in their bubbles, ...Leave takes them off the screen.
 * Without explanations (GwSystem.unk_25) and for duels and Chance Time the minigame starts at once.
 * The minigames of the Mini-Game Coaster are set up in 3BC210.c.
 * Mario Party 3 has the same screen (overlay inst).
 */
#include "common.h"
#include "game/data.h"
#include "game/malloc.h"
#include "game/hvq.h"
#include "game/board.h"
#include "game/mgplayer.h"
#include "game/instplayer.h"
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

extern s16 inst_ControlPlayer; // player whose buttons count
extern s16 inst_DemoControlPlayer; // player whose buttons count
extern s16 inst_GameNo; // minigame, from 0
extern s16 inst_GameType; // its type
extern s16 inst_PracticeStartF; // the practice was asked for
extern void *inst_PictureData; // picture of the minigame
extern void *inst_PictureAlpha; // alpha values of the picture
extern void *inst_PictureDecode; // table to unpack the picture
// "gamen"
extern s16 inst_ItemSpr[]; // pictures of the five items
extern s16 inst_DemoType; // type of the minigame
extern s16 inst_DemoGameNoNext; // minigame of the demo that comes
extern s32 inst_DemoGameNo; // minigame of the demo
extern s32 instDemoState; // 0: the demo has not started, 1: it runs, INST_DEMO_LEAVE: the players leave
extern s16 inst_ItemOddsTbl[][5][6]; // chance of each item, by list and character
extern u16 inst_BackSpr; // background picture
extern u16 inst_StartSpr; // the sign PRESS START
extern u16 inst_StartShadowSpr; // its shadow
extern u16 inst_NextSpr; // the sign NEXT, never shown
extern u16 inst_PracticeSpr; // sign for the practice
extern s16 inst_PracticeF; // is this sign shown
extern s16 inst_GuideModel; // the guide
extern s16 inst_GuideMotions[]; // its motions
extern s16 inst_PictureModel; // model with the picture of the minigame
extern s16 inst_GuideItemModel; // sack of the guide of battle minigames, or coins for coin minigames
extern s16 inst_ItemNo; // item that is explained, or -1
extern s16 inst_PotGroup; // digits of these coins
extern s16 inst_PotShowF; // are the coins shown
extern s16 inst_RiseModels[]; // everything that rises: the small bubble, then the panels and bubbles below
extern s16 inst_TitleModels[]; // panel of the name and panel of the picture
extern omObjData *inst_RiseObjs[]; // the two panels and the bubbles, by model less 1
extern omObjData *inst_HeldObjs[]; // the players or items in the bubbles, from entry 3 of inst_FollowObjs on
extern s32 inst_ItemPos[][2]; // place of each item in the bubble
extern f32 inst_TitleTexOfs; // how far the texture of the title has moved
extern s16 inst_MesWin; // window of the messages
extern s16 inst_MesWinButtons[]; // frame and title of the page, NEXT, PRACTICE
extern s32 inst_ItemFile[]; // pictures of the items
extern s16 inst_PotCoins; // coins in the pot of a battle minigame
extern u16 inst_ItemTurnTbl[][3]; // last turn of each part of the game, by length of the game
extern u16 inst_ItemSetTbl[][3]; // list of items by rank and part of the game; 4: list 0 or 1
extern u16 inst_ItemTbl[][5]; // five items of each list
extern GAMEMES inst_NameMes[]; // name of the minigame as sprites
extern InstGame inst_DemoGameTbl[]; // functions of the demo of each minigame
extern char *inst_GrabBagBodyName[]; // part of the body that holds the bag, by character
extern s16 inst_GrabBagItemFile[]; // bag of each character
extern u16 inst_BumperBalloonCarsFile[]; // model of each character
extern u16 inst_BumperBalloonCarsTexFile[]; // picture for the car of each character
extern u16 inst_RakinEmInTexFile[]; // picture for the arm of the machine, by character
extern u16 inst_RakinEmInMotionFile[][2]; // motion of each character; the second is not used here
extern InstPart inst_BowlOverPin[]; // pin of each character, the head and the part of the pin it goes to
extern s16 inst_CraneGameFile[]; // model of each character
extern u16 inst_LookAwayFile[]; // model of each character
extern char *inst_LookAwayTexName[]; // texture of the face of each character
extern f32 inst_ShockDropFrameTbl[]; // length of the last eight frames
extern s8 inst_ShockDropFrameNo; // newest entry of that list
extern u16 inst_FiletRelayFile[]; // model of each character
extern InstFile inst_ArcherivalFile[][9]; // motions (0 to 3) and the hands for the bow (4 and 5) of each character
extern char *inst_ArcherivalHandName[][2]; // name of the two hands in their own models
extern char *inst_ArcherivalHandPartName[][2]; // name of the parts of the character that they replace
extern InstFile inst_ArcherivalTargetFile[]; // model of each character as target
extern u16 inst_BobsledRunMotionFile[]; // motion of each character
extern u16 inst_CrazyCuttersMotionFile[]; // motion of each character
extern u16 inst_PlayerMotionFile[]; // second motion of each character
extern s16 inst_MesTbl[][4]; // pages of the instructions of each minigame
extern s16 inst_MesGameNo; // row of the messages
extern omObjData *inst_ActionObj[]; // object that plays a motion of a player
extern s16 inst_HolderModels[]; // bubbles that hold the guide and the players
extern s16 inst_PictureGlossModel; // light on the picture
extern u16 inst_PadMaskTbl[]; // bit of each controller
extern RiseData inst_RiseTbl[]; // five small bubbles, then the places of the panels and bubbles
extern omObjData *inst_FollowObjs[]; // objects that stay at a panel or a bubble
extern Process *inst_GuideProc; // task that moves the guide

void inst_GameInit(void);
void inst_ItemsSet(s32 playerNo);
void inst_PotShow(void);
void inst_GroupsSet(void);
void inst_VariantChoose(void);
void inst_PlayerPosSet(s32 playerNo);
void inst_PlayerPosGet(s32 playerNo);
void inst_PlayerRotSet(s32 playerNo);
void inst_PlayerRotGet(s32 playerNo);
void inst_PlayerScaleSet(s32 playerNo);
void inst_PlayerCreate(s32 playerNo, s32 group);
void inst_PlayerPlace(s32 index, s32 bubble, f32 x, f32 y, f32 z);
void inst_QuestSetup(s16 game);
void inst_PlayerSprPlace(s32 playerNo);
void inst_Setup(void);
void inst_ScreenInit(void);
void inst_GameStart(s32);
void inst_Main(void);
void inst_GamePlace(void);
void inst_PlayersIdle(void);
void inst_PlayersWin(void);
void inst_IconLeaveMain(omObjData *obj);
void inst_NameHide(void);
void inst_PlayerJumpMain(omObjData *obj);
void inst_PlayerSync(omObjData *obj);
void inst_ShockDropOrRollControl(omObjData *obj);
void inst_PotCreate(void);
s32 inst_IsCoinGame(s32 game);
s32 inst_PracticeIsOpen(void);
void inst_PictureLoad(s16 model, void *decodeData, void *imageData, u8 *alphaData);
void inst_NameShow(s16 game);
void inst_NameUpdate(omObjData *obj);
void inst_DemoPlace(void);
void inst_DemoIdle(void);
void inst_DemoWin(void);
void inst_DemoSetup(void);

// Overlay entry: the instructions before a minigame, or the start without them.
void inst_OvlEntry0(void) {
    s32 camera;
    s32 i;

    inst_Setup();
    if (GwSystem.show_minigame_explanations == 1) {
        inst_GameStart(0);
        return;
    }
    switch (inst_GameType) {
    case MG_TYPE_CHANCE_TIME:
    case MG_TYPE_BOARD_DUEL:
        inst_GameStart(0);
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
    inst_ScreenInit();
    omAddPrcObj(inst_Main, 0x1001, 0x800, 0);

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }

    inst_ControlPlayer = inst_DemoControlPlayer = i;
    InitFadeIn(0, 0x10);
}

// Finds the minigame, its type and its players.
void inst_Setup(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(50, 20);
    HuWinInit();
    omPauseDisableF = 1;
    instDemoState = 0;
    instPracticeF = 0;
    inst_PracticeStartF = 0;
    inst_GameNo = inst_DemoGameNoNext = GwSystem.chosenMinigameIndex - 1;
    inst_GameType = inst_DemoType = mgInfoTbl[inst_GameNo].type;
    if (_CheckFlag(FLAG_COASTER)) {
        inst_QuestSetup(inst_GameNo);
        return;
    }
    inst_GroupsSet();
    inst_VariantChoose();
}

// Loads the pictures and models of the screen.
void inst_ScreenInit(void) {
    void *data;

    u16 part;

    inst_BackSpr = InitEspriteSlot(espFileLoad(0xB0011), 0, 0);
    espPosSet(inst_BackSpr, 160, 120);
    espAttrSet(inst_BackSpr, 0x4000);
    espTPLvlSet(inst_BackSpr, 0);
    inst_RiseModels[0] = ModelRead(0xB000E, 0xA8D);
    Hu3DModelColorChangeInit(inst_RiseModels[0]);
    Hu3DModelTPLvlSet(inst_RiseModels[0], 0x80);
    Hu3DModelDynamicFree(inst_RiseModels[0]);
    part = 0;
    switch (inst_GameType) {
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
            if (inst_IsCoinGame(inst_GameNo)) {
                part = 1;
            }
            break;
    }
    inst_TitleModels[0] = ModelRead(part | 0xB0000, 0xA8D);
    HmfModelObjAttrSet(inst_TitleModels[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(inst_TitleModels[0]);
    Hu3DModelVtxBufferCopy(inst_TitleModels[0]);
    Hu3DModelDynamicFree(inst_TitleModels[0]);
    inst_TitleModels[1] = ModelRead((part + 5) | 0xB0000, 0xA8D);
    HmfModelObjAttrSet(inst_TitleModels[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(inst_TitleModels[1]);
    Hu3DModelVtxBufferCopy(inst_TitleModels[1]);
    Hu3DModelDynamicFree(inst_TitleModels[1]);
    part = 0;
    inst_PictureGlossModel = ModelRead(0xB000A, 0xA9D);
    Hu3DMotionAttrChange(inst_PictureGlossModel, 0, HU3D_MOTATTR_LOOP);
    switch (inst_GameType) {
        case MG_TYPE_BATTLE:
            part = 2;
            break;
        case MG_TYPE_ITEM:
            part = 1;
            break;
    }

    inst_HolderModels[0] = ModelRead((part + 0xB) | 0xB0000, 0xA8D);
    HmfModelObjAttrSet(inst_HolderModels[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(inst_HolderModels[0]);
    Hu3DModelVtxBufferCopy(inst_HolderModels[0]);
    Hu3DModelDynamicFree(inst_HolderModels[0]);
    inst_HolderModels[1] = ModelRead(0xB000B, 0xA8D);
    HmfModelObjAttrSet(inst_HolderModels[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(inst_HolderModels[1]);
    Hu3DModelVtxBufferCopy(inst_HolderModels[1]);
    Hu3DModelDynamicFree(inst_HolderModels[1]);
    switch (inst_GameType) {
        case MG_TYPE_1VS3:
        case MG_TYPE_2VS2:
            if (inst_GameNo != MG_UNUSED_33) {
                inst_HolderModels[2] = ModelRead(0xB000B, 0xA8D);
                HmfModelObjAttrSet(inst_HolderModels[2], 0x20000, 0x20000);
                Hu3DModelRemakeStatic(inst_HolderModels[2]);
                Hu3DModelVtxBufferCopy(inst_HolderModels[2]);
                Hu3DModelDynamicFree(inst_HolderModels[2]);
            }
            break;
    }
    switch (inst_GameType) {
        case MG_TYPE_BATTLE:
            inst_GuideModel = ModelRead(0x800A6, 0xAAD);
            inst_GuideMotions[0] = HmfModelData[inst_GuideModel].motionNo;
            inst_GuideMotions[1] = Hu3DMotionCreate(DataRead(0x800AA), 0x1D);
            inst_GuideMotions[2] = Hu3DMotionCreate(DataRead(0x800AB), 0x1D);
            Hu3DMotionAttrChange(inst_GuideModel, 0, HU3D_MOTATTR_LOOP);
            Hu3DModelScaleSet(inst_GuideModel, 0.8f, 0.8f, 0.8f);
            data = DataRead(0x800AE);
            HmfAnimCreate(HmfModelData[inst_GuideModel].hmf, data, 0, "c164m_0_DEF");
            DataClose(data);
            Hu3DModelRemakeStatic(inst_GuideModel);
            Hu3DModelDynamicFree(inst_GuideModel);
            inst_GuideItemModel = ModelRead(0xB0010, 0xA9D);
            Hu3DModelRotSet(inst_GuideItemModel, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(inst_GuideItemModel, 0.8f, 0.8f, 0.8f);
            inst_PotCreate();
            break;
        case MG_TYPE_ITEM:
            inst_GuideModel = ModelRead(0x800A3, 0xAAD);
            inst_GuideMotions[0] = HmfModelData[inst_GuideModel].motionNo;
            inst_GuideMotions[1] = Hu3DMotionCreate(DataRead(0x80093), 0x1D);
            inst_GuideMotions[2] = Hu3DMotionCreate(DataRead(0x80091), 0x1D);
            inst_GuideMotions[3] = Hu3DMotionCreate(DataRead(0x8008E), 0x1D);
            inst_GuideMotions[4] = Hu3DMotionCreate(DataRead(0x800A1), 0x1D);
            Hu3DMotionSet(inst_GuideModel, inst_GuideMotions[1]);
            Hu3DMotionAttrChange(inst_GuideModel, 0, HU3D_MOTATTR_LOOP);
            Hu3DModelScaleSet(inst_GuideModel, 0.8f, 0.8f, 0.8f);
            data = DataRead(0x800A4);
            HmfAnimCreate(HmfModelData[inst_GuideModel].hmf, data, 0, "c103m_0_DEF");
            DataClose(data);
            Hu3DModelRemakeStatic(inst_GuideModel);
            Hu3DModelDynamicFree(inst_GuideModel);
            break;
        default:
            if (_CheckFlag(FLAG_COASTER)) {
                inst_GuideModel = ModelRead(0x80035, 0xAAD);
            } else {
                inst_GuideModel = ModelRead(0x80000, 0xAAD);
            }
            inst_GuideMotions[0] = Hu3DMotionCreate(DataRead(0x8002C), 0x1D);
            inst_GuideMotions[1] = Hu3DMotionCreate(DataRead(0x8002D), 0x1D);
            inst_GuideMotions[2] = Hu3DMotionCreate(DataRead(0x8002E), 0x1D);
            inst_GuideMotions[3] = Hu3DMotionCreate(DataRead(0x8002F), 0x1D);
            Hu3DMotionSet(inst_GuideModel, inst_GuideMotions[0]);
            Hu3DMotionAttrChange(inst_GuideModel, 0, HU3D_MOTATTR_LOOP);
            Hu3DModelScaleSet(inst_GuideModel, 0.8f, 0.8f, 0.8f);
            data = DataRead(0x80039);
            if (_CheckFlag(FLAG_COASTER)) {
                HmfAnimCreate(HmfModelData[inst_GuideModel].hmf, data, 0, "c180n_0_DEF");
            } else {
                HmfAnimCreate(HmfModelData[inst_GuideModel].hmf, data, 0, "c160n_0_DEF");
            }
            DataClose(data);
            Hu3DModelRemakeStatic(inst_GuideModel);
            Hu3DModelDynamicFree(inst_GuideModel);
            if (inst_IsCoinGame(inst_GameNo)) {
                inst_GuideItemModel = ModelRead(0xB0012, 0xA9D);
            }
            break;
    }
    inst_PictureModel = ModelRead(0xB000F, 0xA8D);
    part = mgInfoTbl[inst_GameNo].picture & 0xFFF;
    if (mgInfoTbl[inst_GameNo].picture >> 15 == 1) {
        part += mgVariantNo * 2;
    }
    inst_PictureData = DataRead(part | 0xB0000);
    inst_PictureDecode = DataRead((part + 1) | 0xB0000);
    inst_PictureAlpha = DataRead(0xB0024);
    inst_PictureLoad(inst_PictureModel, inst_PictureDecode, inst_PictureData, inst_PictureAlpha);
    inst_MesWin = HuWinStyledCreate(72, 188, 4);
    HuWinGet(inst_MesWin)->spaceX = 0;
    inst_MesWinButtons[0] = HuWinSprAdd(inst_MesWin, 0xB0013, 55, -40, 0);
    inst_MesWinButtons[1] = HuWinSprAdd(inst_MesWin, 0xB0017, 55, -40, 0);
    inst_MesWinButtons[2] = HuWinSprAdd(inst_MesWin, 0xB0021, 130, -40, 0);
    if (inst_PracticeIsOpen()) {
        inst_MesWinButtons[3] = HuWinSprAdd(inst_MesWin, 0xB0022, 190, -40, 0);
    }
    inst_StartSpr = InitEspriteSlot(espFileLoad(0xB001D), 0, 1);
    espDispOff(inst_StartSpr);
    inst_StartShadowSpr = InitEspriteSlot(espFileLoad(0xB001E), 0, 1);
    espColorSet(inst_StartShadowSpr, 0, 0, 0x80);
    espDispOff(inst_StartShadowSpr);
    inst_NextSpr = InitEspriteSlot(espFileLoad(0xB0021), 0, 1);
    espDispOff(inst_NextSpr);
    inst_PracticeSpr = InitEspriteSlot(espFileLoad(0x900FA), 0, 1);
    espDispOff(inst_PracticeSpr);
    inst_PracticeF = 0;
}

// A bubble or a panel rises and sways until it is at its place.
void inst_RiseMain(omObjData *obj) {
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
void inst_RiseStart(omObjData *obj) {
    RiseWork *work = obj->data;

    if (obj->work[0] == 0) {
        work->model = Hu3DModelLink(inst_RiseModels[0]);
    } else {
        work->model = inst_RiseModels[obj->work[0]];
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
    obj->func = inst_RiseMain;
}

// A bubble or a panel bursts and is gone.
void inst_BurstMain(omObjData *obj) {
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
void inst_BackFadeIn(omObjData *obj) {
    s32 alpha;

    alpha = obj->work[0]++ * 255 / obj->work[1];
    if (obj->work[0] > obj->work[1]) {
        alpha = 255;
    }
    espTPLvlSet(inst_BackSpr, alpha);
    if (alpha == 255) {
        omDelObj(obj);
    }
}

// Moves the texture of the title panel.
void inst_TitleTexScroll(omObjData *obj) {
    if ((u16)omPauseChk() + omAllPauseF == 0) {
        inst_TitleTexOfs += 0.3f;
    }
    if (inst_TitleTexOfs > 48.0f) {
        inst_TitleTexOfs = -48.0f;
    }
    Hu3DModelObjTexScrollSet(inst_TitleModels[0], inst_TitleTexOfs, 0.0f, 48, 40, "normal_title2-face3", 0);
}

// The guide turns and flies off the screen.
void inst_GuideLeaveMain(omObjData *obj) {
    InstWork *work = instWork;
    HmfModel *model;
    Vec dir;

    switch (obj->work[1]) {
        case 0:
            work->model = inst_GuideModel;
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
                Hu3DModelAttrChange(inst_GuideModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                omDelObj(obj);
            }
            break;
    }
    Hu3DModelPosSet(inst_GuideModel, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(inst_GuideModel, work->rot.x, work->rot.y, work->rot.z);
}

// The thing of the guide flies off the screen.
void inst_GuideItemLeaveMain(omObjData *obj) {
    HmfModel *model = &HmfModelData[inst_GuideItemModel];
    Vec dir;
    f32 angle;
    f32 x;
    f32 y;

    HuVecCopyXYZ(&dir, model->pos.x, 0.0f, model->pos.y);
    angle = atan2df(dir.x, dir.z);
    x = sindf(angle) * 20.0f + model->pos.x;
    y = cosdf(angle) * 20.0f + model->pos.y;
    Hu3DModelPosSet(inst_GuideItemModel, x, y, model->pos.z);
    if (model->pos.y < -700.0f) {
        Hu3DModelAttrChange(inst_GuideItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        omDelObj(obj);
    }
}

// Shows a page of the instructions.
void inst_MesShow(s16 window, s32 page) {
    s32 lastMess;
    s32 mess;
    s32 lastPage;
    s32 count;
    s32 i;

    lastMess = inst_MesTbl[inst_GameNo][2];
    if (lastMess == -1 || _CheckFlag(FLAG_COASTER)) {
        lastPage = 2;
    } else {
        lastPage = 3;
    }
    if (mgVariantNo != 0 && lastPage == page) {
        switch (inst_GameNo + 1) {
            case MG_ROLL_CALL + 1:
                mess = mgVariantNo;
                inst_MesGameNo = mess + 71;
                break;
            case MG_BUMPER_BALLS + 1:
                mess = mgVariantNo;
                inst_MesGameNo = mess + 73;

                break;
            default:
                inst_MesGameNo = inst_GameNo;
                break;
        }
        mess = inst_MesTbl[inst_MesGameNo][3];
    } else {
        mess = inst_MesTbl[inst_GameNo][0] + page;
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
    HuWinMesSet(inst_MesWin, mess, -1, -1);
    if (lastMess != -1 && _CheckFlag(FLAG_COASTER) == 0) {
        if (inst_GameNo == MG_SKY_PILOTS || inst_GameNo == MG_TORPEDO_TARGETS) {
            for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
                if (page == 1) {
                    switch (gPlayers[i].group) {
                        case 0:
                        case 2:
                            HuWinInsertMesSet(inst_MesWin, gPlayers[i].character + 0x1BA, count++);
                            break;
                    }
                } else {
                    switch (gPlayers[i].group) {
                        case 1:
                        case 3:
                            HuWinInsertMesSet(inst_MesWin, gPlayers[i].character + 0x1BA, count++);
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
            HuWinInsertMesSet(inst_MesWin, gPlayers[i].character + 0x1BA, 0);
        } else if (page == 2) {
            for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
                if (gPlayers[i].group != 0) {
                    HuWinInsertMesSet(inst_MesWin, gPlayers[i].character + 0x1BA, count++);
                }
            }
        }
    }
    while (HuWinStatGet(inst_MesWin) != 0) {
        HuPrcVSleep();
    }
    HuWinSprKill(inst_MesWin, inst_MesWinButtons[1]);
    if (lastMess == -1 || _CheckFlag(FLAG_COASTER)) {
        if (page == 1) {
            page = 4;
        }
        if (page == 2) {
            page = 3;
        }
    }
    inst_MesWinButtons[1] = HuWinSprAdd(inst_MesWin, (page + 0x14) | 0xB0000, 55, -40, 0);
}

// Keeps a sprite of an item or a player at the bubble.
void inst_SprFollowMain(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    u16 sprite;

    model = &HmfModelData[inst_HolderModels[1]];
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
void inst_ItemSprHold(void) {
    omObjData *obj;
    s32 i;

    for (i = 0; i < 5; i++) {
        obj = inst_HeldObjs[i] = omAddObj(100, 0, 0, -1, inst_SprFollowMain);
        obj->work[0] = inst_ItemSpr[i];
        obj->work[1] = (s8)inst_ItemPos[i][0];
        obj->work[2] = 0;
        obj->work[3] = (s8)inst_ItemPos[i][1];
    }
}

// The item that is chosen grows and shrinks.
void inst_ItemPulse(omObjData *obj) {
    s32 index = obj->work[0];
    PulseWork *work = obj->data;

    if (inst_ItemNo != index) {
        work->angle = 0.0f;
        work->scale = 1.0f;
    } else {
        work->scale = sindf(work->angle) * 0.2f + 1.0f;
        work->angle += work->speed;
        work->angle = HuAngleWrap(work->angle);
    }
    espScaleSet(inst_ItemSpr[index], work->scale, work->scale);
}

// Creates the pictures of the items.
void inst_ItemsCreate(void) {
    omObjData *obj;
    PulseWork *work;
    EspData *data;
    s32 sprite;
    s32 i;

    for (i = 0; i < 5; i++) {
        sprite = InitEspriteSlot(espFileLoad(inst_ItemFile[mgItemTbl[i]]), 0, 0);
        inst_ItemSpr[i] = sprite;
        data = &espData[sprite];
        SprAttrReset(data->sprGrp, 0, HUSPR_ATTR_XLU);
        espDispOff(sprite);
        espAttrSet(sprite, 0x4000);
        obj = omAddObj(100, 0, 0, -1, inst_ItemPulse);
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
void inst_IconLeaveMain(omObjData *obj) {
    LeaveWork *work = obj->data;
    EspData *sprite = &espData[obj->work[0]];

    sprite->x += sindf(work->angle) * 20.0f;
    sprite->y += cosdf(work->angle) * 20.0f;
    if (sprite->x < -100) {
        omDelObj(obj);
    }
}

// Starts to move a picture off the screen.
void inst_IconLeave(s32 unused, s32 spriteNo) {
    omObjData *obj;
    LeaveWork *work;
    EspData *sprite;
    Vec pos;

    obj = omAddObj(100, 0, 0, -1, inst_IconLeaveMain);
    obj->data = HuMemAllocTag(sizeof(LeaveWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(LeaveWork));
    work = obj->data;
    sprite = &espData[spriteNo];
    HuVecCopyXYZ(&pos, sprite->x - 160, 0.0f, sprite->y - 120);
    work->angle = atan2df(pos.x, pos.z);
    obj->work[0] = spriteNo;
}

// Moves all pictures off the screen.
void inst_IconsLeave(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        inst_IconLeave(i, inst_ItemSpr[i]);
    }
}

// The pot with the coins of a battle minigame grows.
void inst_PotShow(void) {
    f32 scale;
    s32 i;
    s16 digit;

    inst_PotShowF = 1;
    scale = 0.0f;
    SprPosSet(inst_PotGroup, 0, 220, 30);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            for (i = 0; i < 5; i++) {
                SprScaleSet(inst_PotGroup, i, 1.0f, 1.0f);
            }
            break;
        }
        for (i = 0; i < 5; i++) {
            SprScaleSet(inst_PotGroup, i, scale, scale);
        }
        for (i = 0; i < 3; i++) {
            SprAttrReset(inst_PotGroup, i, HUSPR_ATTR_DISPOFF);
        }
        digit = inst_PotCoins / 100;
        digit %= 10;
        if (digit != 0) {
            SprAttrReset(inst_PotGroup, 4, HUSPR_ATTR_DISPOFF);
            SprAttrReset(inst_PotGroup, 3, HUSPR_ATTR_DISPOFF);
        } else {
            digit = inst_PotCoins / 10;
            digit %= 10;
            if (digit != 0) {
                SprAttrReset(inst_PotGroup, 3, HUSPR_ATTR_DISPOFF);
            }
        }
        if (inst_PotShowF == 0) {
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
void inst_PotHide(void) {
    f32 scale;
    s32 i;

    inst_PotShowF = 0;
    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            break;
        }
        for (i = 0; i < 5; i++) {
            SprScaleSet(inst_PotGroup, i, scale, scale);
        }
        if (inst_PotShowF != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 5; i++) {
        SprAttrSet(inst_PotGroup, i, HUSPR_ATTR_DISPOFF);
    }
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Creates the pot and the digits of its coins.
void inst_PotCreate(void) {
    s32 group;
    s32 anim1;
    s32 anim2;
    s32 anim3;
    s32 i;

    if (_CheckFlag(FLAG_MG_FREE) == 0) {
        inst_PotCoins = mbBattleCoins;
    } else {
        inst_PotCoins = 0;
    }
    inst_PotShowF = 0;
    anim1 = espFileLoad(0xB001B);
    anim3 = espFileLoad(0xC000D);
    anim2 = espFileLoad(0xB001C);
    group = SprCreate(5, 5);
    inst_PotGroup = group;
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
    HuSprAnmSet(group, 2, inst_PotCoins % 10, 0);
    HuSprAnmSet(group, 3, inst_PotCoins / 10 % 10, 0);
    HuSprAnmSet(group, 4, inst_PotCoins / 100 % 10, 0);
}

// Keeps a model at a panel or a bubble.
void inst_FollowMain(omObjData *obj) {
    HmfModel *model = &HmfModelData[obj->work[0]];
    FollowWork *work = obj->data;

    Hu3DModelPosSet(obj->work[1], model->pos.x + work->offset.x, model->pos.y + work->offset.y, model->pos.z + work->offset.z);
    Hu3DModelAttrChange(obj->work[1], HU3D_ATTR_DISPOFF, 0);
    if (obj->work[2] != 0) {
        omDelObj(obj);
    }
}

// Puts a player in a bubble (3 or 4 in inst_RiseObjs).
void inst_PlayerPlace(s32 index, s32 bubble, f32 x, f32 y, f32 z) {
    omObjData *obj;
    FollowWork *work;

    obj = inst_HeldObjs[index] = omAddObj(101, 0, 0, -1, inst_FollowMain);
    obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(FollowWork));
    work = obj->data;
    work->offset.x = x;
    work->offset.y = y;
    work->offset.z = z;
    obj->work[0] = ((RiseWork *)inst_RiseObjs[bubble]->data)->model;
    obj->work[1] = instPlayer[index]->model;
    obj->work[2] = 0;
}

// Puts the sprite of a player in the bubble.
void inst_PlayerSprPlace(s32 playerNo) {
    omObjData *obj;

    obj = inst_HeldObjs[playerNo] = omAddObj(101, 0, 0, -1, inst_SprFollowMain);
    obj->work[0] = instPlayer[playerNo]->sprite;
    obj->work[1] = playerNo * 30 - 60;
    obj->work[2] = 0;
    obj->work[3] = 0;
}

// Has one of the players pressed a button.
s32 inst_PadCheck(u16 buttons) {
    s32 result;
    s32 i;

    result = 0;
    switch (inst_GameType) {
        case MG_TYPE_ITEM:
        case MG_TYPE_DUEL:
            if (!(gPlayers[inst_ControlPlayer].flags & PLAYER_IS_CPU)) {
                result = HuPadBtnDown[gPlayers[inst_ControlPlayer].port] & buttons;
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
s32 inst_PadCheckCom(s32 buttons, s32 mode) {
    s32 result;
    s32 isCpu;
    s32 i;

    result = 0;
    isCpu = 0;
    switch (inst_GameType) {
        case MG_TYPE_ITEM:
        case MG_TYPE_DUEL:
            isCpu = gPlayers[inst_ControlPlayer].flags & PLAYER_IS_CPU;
            break;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
            break;
        }
    }
    if (i < MAX_PLAYERS && isCpu == 0) {
        result = inst_PadCheck(buttons);
    } else if (mode == 0) {
        result = 1;
    }
    return result;
}

// Is this one of the minigames in which coins are collected.
s32 inst_IsCoinGame(s32 game) {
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
void inst_CoinsShowMain(omObjData *obj) {
    HmfModel *model;

    switch (obj->work[0]) {
        case 0:
            model = &HmfModelData[inst_GuideModel];
            Hu3DModelAttrChange(inst_GuideItemModel, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(inst_GuideItemModel, model->pos.x - 20.0f, model->pos.y, model->pos.z - 100.0f);
            Hu3DModelScaleSet(inst_GuideItemModel, 1.0f, 0.0f, 1.0f);
            obj->work[0] = 1;
            break;
        case 1:
            model = &HmfModelData[inst_GuideItemModel];
            Hu3DModelScaleSet(inst_GuideItemModel, model->scale.x, model->scale.y + 0.1f, model->scale.z);
            if (model->scale.y >= 1.0f) {
                model->scale.y = 1.0f;
                omDelObj(obj);
            }
            break;
    }
}

// The sign PRESS START grows.
void inst_StartSignShow(void) {
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    Vec unused;
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    f32 scale;

    scale = 0.0f;
    espDispOn(inst_StartSpr);
    espDispOn(inst_StartShadowSpr);
    model = &HmfModelData[inst_TitleModels[1]];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    espPosSet(inst_StartSpr, screen.x, 121);
    espPosSet(inst_StartShadowSpr, screen.x, 121);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            break;
        }
        espScaleSet(inst_StartSpr, scale, scale);
        espScaleSet(inst_StartShadowSpr, scale, scale);
        HuPrcVSleep();
    }
    scale = 1.0f;
    espScaleSet(inst_StartSpr, scale, scale);
    espScaleSet(inst_StartShadowSpr, scale, scale);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The sign PRESS START shrinks.
void inst_StartSignHide(void) {
    f32 scale;

    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            break;
        }
        espScaleSet(inst_StartSpr, scale, scale);
        espScaleSet(inst_StartShadowSpr, scale, scale);
        HuPrcVSleep();
    }
    scale = 0.0f;
    espScaleSet(inst_StartSpr, scale, scale);
    espScaleSet(inst_StartShadowSpr, scale, scale);
    espDispOff(inst_StartSpr);
    espDispOff(inst_StartShadowSpr);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The sign for the practice grows.
void inst_PracticeShow(void) {
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    Vec unused;
    Vec pos;
    Vec2f screen;
    HmfModel *model;
    f32 scale;
    s32 angle;

    inst_PracticeF = 1;
    scale = 0.0f;
    model = &HmfModelData[inst_TitleModels[1]];
    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    espPosSet(inst_PracticeSpr, screen.x, 70);
    while (TRUE) {
        scale += 0.1f;
        if (scale >= 1.0f) {
            espScaleSet(inst_PracticeSpr, 1.0f, 1.0f);
            break;
        }
        espScaleSet(inst_PracticeSpr, scale, scale);
        espDispOn(inst_PracticeSpr);
        if (inst_PracticeF == 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    angle = 0;
    while (TRUE) {
        if (angle > 180) {
            angle -= 180;
        }
        espTPLvlSet(inst_PracticeSpr, sindf(angle) * 255.0f);
        if (inst_PracticeF == 0) {
            omDelPrcObj(NULL);
        }
        angle += 10;
        HuPrcVSleep();
    }
}

// The sign for the practice shrinks.
void inst_PracticeHide(void) {
    f32 scale;

    inst_PracticeF = 0;
    scale = 1.0f;
    while (TRUE) {
        scale -= 0.1f;
        if (scale <= 0.0f) {
            espScaleSet(inst_PracticeSpr, 0.0f, 0.0f);
            break;
        }
        espScaleSet(inst_PracticeSpr, scale, scale);
        if (inst_PracticeF != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    espDispOff(inst_PracticeSpr);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The picture of the minigame moves to the middle and grows.
void inst_PictureZoom(void) {
    HmfModel *model = &HmfModelData[inst_PictureModel];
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
void inst_GuideIdle(void) {
    s32 count;

    while (TRUE) {
        while (Hu3DMotionTimeGet(inst_GuideModel) < Hu3DModelMotionMaxTimeGet(inst_GuideModel)) {
            HuPrcVSleep();
        }
        count = (rand8() & 3) + 1;
        while (count != 0) {
            Hu3DMotionTimeSet(inst_GuideModel, 0.0f);
            while (Hu3DMotionTimeGet(inst_GuideModel) < Hu3DModelMotionMaxTimeGet(inst_GuideModel)) {
                HuPrcVSleep();
            }
            count--;
        }
        Hu3DMotionShiftSet(inst_GuideModel, inst_GuideMotions[4], 0, 10, 0);
        while (Hu3DMotionShiftTimeGet(inst_GuideModel) != -1.0f) {
            HuPrcVSleep();
        }
        while (Hu3DMotionTimeGet(inst_GuideModel) < Hu3DModelMotionMaxTimeGet(inst_GuideModel)) {
            HuPrcVSleep();
        }
        Hu3DMotionShiftSet(inst_GuideModel, inst_GuideMotions[0], 0, 10, 0);
        while (Hu3DMotionShiftTimeGet(inst_GuideModel) != -1.0f) {
            HuPrcVSleep();
        }
    }
}

// Can this minigame be practised.
s32 inst_PracticeIsOpen(void) {
    s32 result;

    result = inst_GameNo != MG_DRIVERS_ED;
    if (_CheckFlag(FLAG_COASTER)) {
        result = 0;
    }
    return result;
}

// Has somebody asked for the practice.
s32 inst_PracticeCheck(void) {
    if (inst_PracticeIsOpen() != 0) {
        if (inst_PadCheck(R_TRIG) != 0) {
            _SetFlag(FLAG_PRACTICE);
            inst_PracticeStartF = 1;
            instPracticeF |= 1;
        }
    }
    return inst_PracticeStartF;
}

// Ends the practice.
void inst_PracticeEnd(void) {
    inst_PracticeStartF = 0;
    instPracticeF &= ~1;
    _ClearFlag(FLAG_PRACTICE);
    SprAttrReset(HuWinGet(inst_MesWin)->sprGrp, inst_MesWinButtons[2], HUSPR_ATTR_DISPOFF);
    HuWinSprKill(inst_MesWin, inst_MesWinButtons[3]);
    inst_MesWinButtons[3] = HuWinSprAdd(inst_MesWin, 0xB0022, 190, -40, 0);
    omAddPrcObj(inst_PracticeHide, 0x1001, 0x800, 0);
    if (inst_GameType == MG_TYPE_BATTLE) {
        omAddPrcObj(inst_PotShow, 0x1001, 0x800, 0);
    }
}

// Runs the screen.
void inst_Main(void) {
    omObjData *obj;
    RiseWork *rise;
    RiseData *data;
    FollowWork *follow;
    s16 mask;
    s32 i;
    s32 page;
    s32 mess;
    s32 timer;

    inst_ItemNo = -1;
    for (i = 0; i < 8; i++) {
        inst_FollowObjs[i] = NULL;
    }
    if (inst_GameType == MG_TYPE_ITEM) {
        inst_ItemsCreate();
    } else {
        inst_DemoSetup();
    }
    inst_NameShow(inst_GameNo);
    obj = omAddObj(100, 0, 0, -1, inst_BackFadeIn);
    obj->work[0] = 0;
    obj->work[1] = 30;
    for (i = 0; i < 5; i++) {
        obj = omAddObj(100, 0, 0, -1, inst_RiseStart);
        obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(RiseWork));
        rise = obj->data;
        data = &inst_RiseTbl[i];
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
    inst_RiseObjs[0] = obj = omAddObj(100, 0, 0, -1, inst_RiseStart);
    obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(RiseWork));
    rise = obj->data;
    rise->pos.x = rise->centerX = inst_RiseTbl[5].pos.x;
    rise->pos.y = inst_RiseTbl[5].pos.y - 500.0f;
    rise->pos.z = inst_RiseTbl[5].pos.z;
    rise->scale = 0.9f;
    rise->endY = inst_RiseTbl[5].pos.y;
    obj->work[0] = 1;
    obj->work[1] = 3;
    obj->work[2] = 50;
    obj->work[3] = 1;
    i = 6;
    switch (inst_GameType) {
        case MG_TYPE_1VS3:
            i = 7;
            break;
        case MG_TYPE_2VS2:
            if (inst_GameNo != MG_UNUSED_33) {
                i = 8;
            }
            break;
    }
    inst_RiseObjs[1] = obj = omAddObj(100, 0, 0, -1, inst_RiseStart);
    obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(RiseWork));
    rise = obj->data;
    rise->pos.x = rise->centerX = inst_RiseTbl[i].pos.x;
    rise->pos.y = inst_RiseTbl[i].pos.y - 600.0f;
    rise->pos.z = inst_RiseTbl[i].pos.z;
    rise->scale = 1.0f;
    rise->endY = inst_RiseTbl[i].pos.y;
    obj->work[0] = 2;
    obj->work[1] = 3;
    obj->work[2] = 80;
    obj->work[3] = 0;
    inst_RiseObjs[2] = obj = omAddObj(100, 0, 0, -1, inst_RiseStart);
    obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(RiseWork));
    rise = obj->data;
    rise->pos.x = rise->centerX = inst_RiseTbl[9].pos.x;
    rise->pos.y = inst_RiseTbl[9].pos.y - 400.0f;
    rise->pos.z = inst_RiseTbl[9].pos.z;
    rise->scale = 0.8f;
    rise->endY = inst_RiseTbl[9].pos.y;
    obj->work[0] = 3;
    obj->work[1] = 3;
    obj->work[2] = 50;
    obj->work[3] = 0;
    inst_RiseObjs[3] = obj = omAddObj(100, 0, 0, -1, inst_RiseStart);
    obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(RiseWork));
    rise = obj->data;
    rise->pos.x = rise->centerX = inst_RiseTbl[10].pos.x;
    rise->pos.y = inst_RiseTbl[10].pos.y - 400.0f;
    rise->pos.z = inst_RiseTbl[10].pos.z;
    rise->scale = 1.5f;
    rise->endY = inst_RiseTbl[10].pos.y;
    obj->work[0] = 4;
    obj->work[1] = 3;
    obj->work[2] = 70;
    obj->work[3] = 1;
    switch (inst_GameType) {
        case MG_TYPE_1VS3:
        case MG_TYPE_2VS2:
            if (inst_GameNo != MG_UNUSED_33) {
                inst_RiseObjs[4] = obj = omAddObj(100, 0, 0, -1, inst_RiseStart);
                obj->data = HuMemAllocTag(sizeof(RiseWork), OM_OBJ_TAG);
                memset(obj->data, 0, sizeof(RiseWork));
                rise = obj->data;
                rise->pos.x = rise->centerX = inst_RiseTbl[11].pos.x;
                rise->pos.y = inst_RiseTbl[11].pos.y - 400.0f;
                rise->pos.z = inst_RiseTbl[11].pos.z;
                rise->scale = 1.5f;
                rise->endY = inst_RiseTbl[11].pos.y;
                obj->work[0] = 5;
                obj->work[1] = 3;
                obj->work[2] = 70;
                obj->work[3] = 1;
            }
            break;
    }
    HuPrcVSleep();
    omAddObj(100, 0, 0, -1, inst_TitleTexScroll);

    inst_FollowObjs[0] = obj = omAddObj(101, 0, 0, -1, inst_FollowMain);
    obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(FollowWork));
    follow = obj->data;
    follow->offset.x = 0.0f;
    switch (inst_GameType) {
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
    rise = inst_RiseObjs[2]->data;
    obj->work[0] = rise->model;
    obj->work[1] = inst_GuideModel;
    obj->work[2] = 0;
    if (inst_GameType == MG_TYPE_BATTLE) {
        inst_FollowObjs[7] = obj = omAddObj(101, 0, 0, -1, inst_FollowMain);
        obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(FollowWork));
        follow = obj->data;
        follow->offset.x = 0.0f;
        follow->offset.y = -20.0f;
        follow->offset.z = -80.0f;
        rise = inst_RiseObjs[2]->data;
        obj->work[0] = rise->model;
        obj->work[1] = inst_GuideItemModel;
        obj->work[2] = 0;
    }
    inst_FollowObjs[1] = obj = omAddObj(101, 0, 0, -1, inst_FollowMain);
    obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(FollowWork));
    follow = obj->data;
    follow->offset.x = 0.0f;
    follow->offset.y = 0.0f;
    follow->offset.z = 10.0f;
    rise = inst_RiseObjs[1]->data;
    obj->work[0] = rise->model;
    obj->work[1] = inst_PictureModel;
    obj->work[2] = 0;
    inst_FollowObjs[2] = obj = omAddObj(101, 0, 0, -1, inst_FollowMain);
    obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(FollowWork));
    follow = obj->data;
    follow->offset.x = 0.0f;
    follow->offset.y = 0.0f;
    follow->offset.z = 15.0f;
    rise = inst_RiseObjs[1]->data;
    obj->work[0] = rise->model;
    obj->work[1] = inst_PictureGlossModel;
    obj->work[2] = 0;
    switch (inst_GameType) {
        case MG_TYPE_ITEM:
            inst_ItemSprHold();
            break;
        case MG_TYPE_DUEL:
            inst_FollowObjs[3] = obj = omAddObj(101, 0, 0, -1, inst_FollowMain);
            obj->data = HuMemAllocTag(sizeof(FollowWork), OM_OBJ_TAG);
            memset(obj->data, 0, sizeof(FollowWork));
            follow = obj->data;
            follow->offset.x = -20.0f;
            follow->offset.y = -50.0f;
            follow->offset.z = -80.0f;
            rise = inst_RiseObjs[3]->data;
            obj->work[0] = rise->model;
            obj->work[1] = instPlayer[0]->model;
            obj->work[2] = 0;
            break;
        default:
            inst_DemoPlace();
            break;
    }
    omAddObj(100, 0, 0, -1, inst_NameUpdate);
    HuPrcSleep(30);
    switch (inst_GameType) {
        case MG_TYPE_BATTLE:
            Hu3DMotionShiftSet(inst_GuideModel, inst_GuideMotions[1], 0, 2, 0);
            HuPrcSleep(2);
            break;
        case MG_TYPE_ITEM:
            Hu3DMotionSet(inst_GuideModel, inst_GuideMotions[2]);
            Hu3DMotionTimeSet(inst_GuideModel, Hu3DModelMotionMaxTimeGet(inst_GuideModel));
            Hu3DMotionAttrChange(inst_GuideModel, 0, HU3D_MOTATTR_REV);
            HuPrcSleep(30);
            break;
        default:
            Hu3DMotionShiftSet(inst_GuideModel, inst_GuideMotions[1], 0, 2, 0);
            HuPrcSleep(10);
            break;
    }
    switch (inst_GameType) {
        case MG_TYPE_BATTLE:
        case MG_TYPE_ITEM:
            for (i = 0; i < 8; i++) {
                if (inst_FollowObjs[i] != NULL) {
                    inst_FollowObjs[i]->work[2] = 1;
                }
            }
            break;
        case MG_TYPE_DUEL:
            for (i = 0; i < 4; i++) {
                if (inst_FollowObjs[i] != NULL) {
                    inst_FollowObjs[i]->work[2] = 1;
                }
            }
            break;
        default:
            for (i = 0; i < 7; i++) {
                if (inst_FollowObjs[i] != NULL) {
                    inst_FollowObjs[i]->work[2] = 1;
                }
            }
            break;
    }
    HuAudFXPlay(0x31F);
    switch (inst_GameType) {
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
    obj = omAddObj(100, 0, 0, -1, inst_BurstMain);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = inst_HolderModels[0];
    HuAudFXPlay(0x329);
    obj = omAddObj(100, 0, 0, -1, inst_BurstMain);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = inst_HolderModels[1];
    switch (inst_GameType) {
        case MG_TYPE_1VS3:
        case MG_TYPE_2VS2:
            if (inst_GameNo != MG_UNUSED_33) {
                HuAudFXPlay(0x329);
                obj = omAddObj(100, 0, 0, -1, inst_BurstMain);
                obj->work[0] = 0;
                obj->work[1] = 0;
                obj->work[2] = inst_HolderModels[2];
            }
            break;
    }
    switch (inst_GameType) {
        case MG_TYPE_ITEM:
            HuPrcSleep(20);
            Hu3DMotionSet(inst_GuideModel, inst_GuideMotions[0]);
            Hu3DMotionAttrChange(inst_GuideModel, 0, 0);
            inst_GuideProc = omAddPrcObj(inst_GuideIdle, 0x1001, 0x800, 0);
            break;
        case MG_TYPE_BATTLE:
            HuPrcSleep(20);
            Hu3DMotionShiftSet(inst_GuideModel, inst_GuideMotions[0], 0, 2, 0);
            Hu3DMotionAttrChange(inst_GuideModel, 0, HU3D_MOTATTR_LOOP);
            omAddPrcObj(inst_PotShow, 0x1001, 0x800, 0);
            break;
        default:
            HuPrcSleep(10);
            Hu3DMotionShiftSet(inst_GuideModel, inst_GuideMotions[2], 0, 2, 2);
            break;
    }
    if (inst_IsCoinGame(inst_GameNo)) {
        obj = omAddObj(100, 0, 0, -1, inst_CoinsShowMain);
        obj->work[0] = 0;
    }
    if (inst_GameType != MG_TYPE_ITEM) {
        inst_DemoIdle();
    }
    omAddPrcObj(inst_StartSignShow, 0x1001, 0x800, 0);
    page = 0;
    inst_MesShow(inst_MesWin, 0);
    HuWinStyledOpen(inst_MesWin, 1);
    switch (inst_GameType) {
        case MG_TYPE_ITEM:
        case MG_TYPE_DUEL:
            mask = inst_PadMaskTbl[gPlayers[inst_ControlPlayer].port];
            break;
        default:
            for (i = 0, mask = 0; i < 4; i++) {
                if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                    mask |= inst_PadMaskTbl[gPlayers[i].port];
                }
            }
            break;
    }
    HuWinPadMaskSet(inst_MesWin, mask);
    instDemoState = 1;
    timer = 60;
    while (!inst_PadCheckCom(START_BUTTON, timer--)) {
        if (inst_PadCheck(R_CBUTTONS)) {
            inst_ItemNo = -1;
            page++;
            if (inst_MesTbl[inst_GameNo][2] == -1 || _CheckFlag(FLAG_COASTER)) {
                if (page >= 3) {
                    page = 0;
                }
            } else {
                if (page >= 4) {
                    page = 0;
                }
            }
            inst_MesShow(inst_MesWin, page);
        }
        if (inst_PadCheck(L_CBUTTONS)) {
            inst_ItemNo = -1;
            page--;
            if (inst_MesTbl[inst_GameNo][2] == -1 || _CheckFlag(FLAG_COASTER)) {
                if (page < 0) {
                    page = 2;
                }
            } else {
                if (page < 0) {
                    page = 3;
                }
            }
            inst_MesShow(inst_MesWin, page);
        }
        if (inst_GameType == MG_TYPE_ITEM && inst_PadCheck(D_CBUTTONS) && page == 0) {
            HuWinSprKill(inst_MesWin, inst_MesWinButtons[1]);
            inst_MesWinButtons[1] = HuWinSprAdd(inst_MesWin, 0xB0019, 55, -40, 0);
            SprAttrSet(HuWinGet(inst_MesWin)->sprGrp, inst_MesWinButtons[2], HUSPR_ATTR_DISPOFF);
            HuWinMesSet(inst_MesWin, mgItemTbl[0] + 0x1D2, -1, -1);
            do {
                HuPrcVSleep();
            } while (HuWinStatGet(inst_MesWin));
            i = 0;
            inst_ItemNo = 0;
            while (TRUE) {
                if (inst_PadCheck(D_CBUTTONS)) {
                    inst_ItemNo++;
                    if (inst_ItemNo >= 5) {
                        inst_ItemNo = 0;
                    }
                    HuWinMesSet(inst_MesWin, mgItemTbl[inst_ItemNo] + 0x1D2, -1, -1);
                    while (HuWinStatGet(inst_MesWin)) {
                        HuPrcVSleep();
                    }
                }
                if (inst_PadCheck(U_CBUTTONS)) {
                    inst_ItemNo = -1;
                    SprAttrReset(HuWinGet(inst_MesWin)->sprGrp, inst_MesWinButtons[2], HUSPR_ATTR_DISPOFF);
                    inst_MesShow(inst_MesWin, page);
                    break;
                }
                if (inst_PadCheckCom(START_BUTTON, 1)) {
                    i = 1;
                    break;
                }
                if (inst_PracticeCheck()) {
                    inst_ItemNo = -1;
                    break;
                }
                HuPrcVSleep();
            }
            if (i != 0) {
                break;
            }
        }
        if (inst_PracticeCheck()) {
            HuAudFXPlay(2);
            HuWinAdvanceButtonSet(inst_MesWin, 0x1010);
            if (inst_GameType == MG_TYPE_BATTLE) {
                omAddPrcObj(inst_PotHide, 0x1001, 0x800, 0);
            }
            SprAttrSet(HuWinGet(inst_MesWin)->sprGrp, inst_MesWinButtons[2], HUSPR_ATTR_DISPOFF);
            omAddPrcObj(inst_PracticeShow, 0x1001, 0x800, 0);
            HuWinSprKill(inst_MesWin, inst_MesWinButtons[1]);
            inst_MesWinButtons[1] = HuWinSprAdd(inst_MesWin, 0xB001A, 55, -40, 0);
            HuWinSprKill(inst_MesWin, inst_MesWinButtons[3]);
            inst_MesWinButtons[3] = HuWinSprAdd(inst_MesWin, 0xB0023, 190, -40, 0);
            switch (inst_GameType) {
                case MG_TYPE_ITEM:
                    mess = 0x537;
                    break;
                case MG_TYPE_BATTLE:
                    mess = 0x53A;
                    break;
                default:
                    mess = 0x53D;
                    if (inst_IsCoinGame(inst_GameNo)) {
                        mess = 0x540;
                    }
                    break;
            }
            for (i = 0; i < 3; i++) {
                HuWinMesSet(inst_MesWin, mess + i, -1, -1);
                while (HuWinStatGet(inst_MesWin)) {
                    HuPrcVSleep();
                }
                if (HuWinData[inst_MesWin].btn & 0x10) {
                    i = 200;
                    break;
                }
                if (HuWinData[inst_MesWin].btn & 0x1000) {
                    i = 100;
                    break;
                }
            }
            if (i != 200) {
                if (i == 100) {
                    break;
                }
                if (inst_MesTbl[inst_GameNo][2] == -1 || _CheckFlag(FLAG_COASTER)) {
                    page = 2;
                } else {
                    page = 3;
                }
                inst_MesShow(inst_MesWin, page);
                HuWinMesSet(inst_MesWin, (s32)"\xFF", -1, -1);
                while (HuWinStatGet(inst_MesWin)) {
                    HuPrcVSleep();
                }
                if (!(HuWinData[inst_MesWin].btn & 0x10)) {
                    break;
                }
            }
            page = 0;
            inst_PracticeEnd();
            inst_MesShow(inst_MesWin, 0);
        }
        HuPrcVSleep();
    }
    if (inst_GameType != MG_TYPE_ITEM) {
        inst_DemoWin();
    }
    instDemoState = INST_DEMO_LEAVE;
    switch (inst_GameType) {
        case MG_TYPE_ITEM:
        case MG_TYPE_DUEL:
            omVibrate(inst_ControlPlayer, 10, 0, 10);
            break;
        default:
            for (i = 0; i < 4; i++) {
                omVibrate(i, 10, 0, 10);
            }
            break;
    }
    HuPrcSleep(4);
    if (inst_GameType == MG_TYPE_ITEM) {
        inst_IconsLeave();
    }
    switch (inst_GameType) {
        case MG_TYPE_ITEM:
            omDelPrcObj(inst_GuideProc);
            Hu3DMotionShiftSet(inst_GuideModel, inst_GuideMotions[3], 0, 3, 2);
            break;
        case MG_TYPE_BATTLE:
            Hu3DMotionShiftSet(inst_GuideModel, inst_GuideMotions[2], 0, 3, 2);
            break;
        default:
            Hu3DMotionShiftSet(inst_GuideModel, inst_GuideMotions[3], 0, 3, 2);
            break;
    }
    obj = omAddObj(0x7D00, 0, 0, -1, inst_GuideLeaveMain);
    obj->work[1] = 0;
    if (inst_IsCoinGame(inst_GameNo) || inst_GameType == MG_TYPE_BATTLE) {
        omAddObj(0x7D00, 0, 0, -1, inst_GuideItemLeaveMain);
    }
    HuAudFXPlay(0x329);
    obj = omAddObj(100, 0, 0, -1, inst_BurstMain);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = inst_TitleModels[1];
    Hu3DModelAttrChange(inst_PictureGlossModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HuPrcSleep(5);
    HuAudFXPlay(0x329);
    obj = omAddObj(100, 0, 0, -1, inst_BurstMain);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = inst_TitleModels[0];
    if (inst_GameType == MG_TYPE_BATTLE) {
        omAddPrcObj(inst_PotHide, 0x1001, 0x800, 0);
    }
    omAddPrcObj(inst_StartSignHide, 0x1001, 0x800, 0);
    if (_CheckFlag(FLAG_PRACTICE)) {
        omAddPrcObj(inst_PracticeHide, 0x1001, 0x800, 0);
    }
    HuWinStyledClose(inst_MesWin, 1);
    omAddPrcObj(inst_PictureZoom, 0x1001, 0x800, 0);
    HuAudFXPlay(0x345);
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 30);
    HuAudSeqFadeOut(25);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    GMesClose();
    inst_GameStart(1);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Unpacks the picture of the minigame onto the model.
void inst_PictureLoad(s16 model, void *decodeData, void *imageData, u8 *alphaData) {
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
void inst_NameShow(s16 game) {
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
    inst_NameMes[0].step = inst_NameMes[1].step = -1;
    lineNo = 0;
    for (text = line; *text != 0; text++) {
        if (*text < 0x20) {
            prev = text - 1;
            if (text[-1] == 0x10 || text[-1] == 0x20 || text[-1] == 0x1A) {
                *prev = 0;
            }
            *text = 0;
            index = inst_NameMes[lineNo].step = GMesStrCreateScale(&inst_NameMes[lineNo], (char *)line, 0, -1, -1);
            inst_NameMes[lineNo].x = 82.0f;
            inst_NameMes[lineNo].y = 40.0f;
            SprPosSet(inst_NameMes[lineNo].strGId[index], 0, inst_NameMes[lineNo].x, 40);
            lineNo++;
            line = text + 1;
        }
    }
    index = inst_NameMes[lineNo].step = GMesStrCreateScale(&inst_NameMes[lineNo], (char *)line, 0, -1, -1);
    inst_NameMes[lineNo].x = 82.0f;
    inst_NameMes[lineNo].y = (count != 0) ? 60.0f : 50.0f;
    SprPosSet(inst_NameMes[lineNo].strGId[index], 0, inst_NameMes[lineNo].x, inst_NameMes[lineNo].y);
    HuStrFree(message);
    inst_NameHide();
}

// Hides the name.
void inst_NameHide(void) {
    SprPosSet(inst_NameMes[0].strGId[inst_NameMes[0].step], 0, 0, -200);
    if (inst_NameMes[1].step != -1) {
        SprPosSet(inst_NameMes[1].strGId[inst_NameMes[1].step], 0, 0, -200);
    }
}

// Keeps the name on the panel.
void inst_NameUpdate(omObjData *obj) {
    HmfModel *model = &HmfModelData[inst_TitleModels[0]];
    Vec pos;
    Vec2f screen;

    pos.x = model->pos.x;
    pos.y = model->pos.y;
    pos.z = model->pos.z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    screen.x += 5.0f;
    screen.y -= 8.0f;
    if (inst_NameMes[1].step != -1) {
        SprPosSet(inst_NameMes[0].strGId[inst_NameMes[0].step], 0, screen.x, screen.y);
        SprPosSet(inst_NameMes[1].strGId[inst_NameMes[1].step], 0, screen.x, screen.y + 16.0f);
    } else {
        SprPosSet(inst_NameMes[0].strGId[inst_NameMes[0].step], 0, screen.x, screen.y + 10.0f);
    }
}

// Splits the players in groups for the type of the minigame.
void inst_GroupsSet(void) {
    s32 first;
    s32 second;
    s32 i;
    s32 pair;

    switch (inst_GameType) {
        case MG_TYPE_ITEM:
            inst_ItemsSet(GwSystem.current_player_index);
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
                switch (inst_GameNo) {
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
void inst_VariantChoose(void) {
    s32 value;
    s32 game;

    if (_CheckFlag(FLAG_PRACTICE)) {
        return;
    }
    value = rand8() * 0.00390625f * 100.0f;
    game = inst_GameNo;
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
void inst_GameStart(s32 closeData) {
    s16 minigameOverlayID;

    HuWinAllKill();
    MGCoinsReset();
    GWMgUnlockSet(-1);

    if (closeData != 0) {
        DataClose(inst_PictureDecode);
        DataClose(inst_PictureData);
        DataClose(inst_PictureAlpha);
        omOvlKill();
    }

    if (inst_PracticeStartF != 0) {
        omOvlCallEx(mgInfoTbl[inst_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
        minigameOverlayID = MgExplanationOvlGet(GwSystem.chosenMinigameIndex);
        omOvlHisChg(1, minigameOverlayID, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
        return;
    }

    _ClearFlag(FLAG_PRACTICE);
    if ((_CheckFlag(FLAG_MG_FREE) != 0) || !(_CheckFlag(FLAG_COASTER) == 0)) {
        omOvlGotoEx(mgInfoTbl[inst_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
        return;
    }

    switch (inst_GameType) {
        case MG_TYPE_CHANCE_TIME:
        case MG_TYPE_DUEL:
        case MG_TYPE_ITEM:
            omOvlGotoEx(mgInfoTbl[inst_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
            return;
        case MG_TYPE_BOARD_DUEL:
            GwSystem.current_board_index = inst_GameNo - MG_DESERT_DUEL;
            mbBoardData.duelPlayerMask = 1;
            mbBoardData.duelRivalMask = 0xE;
            omOvlGotoEx(mgInfoTbl[inst_GameNo].ovlNo, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE);
            return;

        case MG_TYPE_BATTLE:
            omOvlCallEx(mgInfoTbl[inst_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
            omOvlHisChg(1, OVL_BATTLE_RESULTS, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
            return;
    }
    omOvlCallEx(mgInfoTbl[inst_GameNo].ovlNo, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
    omOvlHisChg(1, OVL_RESULTS, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE);
}

// Sets the chance of each item for the character of the player.
void inst_ItemOddsSet(s32 playerNo, s32 set) {
    s32 character = gPlayers[playerNo].character;
    s32 i;

    for (i = 0; i < 5; i++) {
        mgItemOddsTbl[i] = inst_ItemOddsTbl[set][i][character];
    }
}

// Chooses the five items of an item minigame by rank and part of the game.
void inst_ItemsSet(s32 playerNo) {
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
                if (inst_ItemTurnTbl[set][i] >= GwSystem.current_turn) {
                    break;
                }
            }
            if (i >= 3) {
                osSyncPrintf("instmain.c : minigameitemset error");
                while (TRUE) {
                }
            }
            set = inst_ItemSetTbl[MBPlayerRankGet(playerNo)][i];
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
                if (inst_ItemTbl[set][i] == 3) {
                    break;
                }
            }
            if (i < 5) {
                if (set == 1) {
                    inst_ItemTbl[1][i] = 0;
                } else {
                    inst_ItemTbl[set][i] = 8;
                }
            }
        }
    }
    for (i = 0; i < 5; i++) {
        mgItemTbl[i] = inst_ItemTbl[set][i];
    }
    inst_ItemOddsSet(playerNo, set);
}

// Gets the memory for the players, then goes to OvlEntry.
void inst_WorkCreate(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        instPlayer[i] = HuMemAllocTag(sizeof(InstPlayer), OM_OBJ_TAG);
        memset(instPlayer[i], 0, sizeof(InstPlayer));
    }
    instWork = HuMemAllocTag(sizeof(InstWork)
, OM_OBJ_TAG);
    memset(instWork, 0, sizeof(InstWork)
);
    inst_OvlEntry0();
}

// Buttons a player has just pressed in the demo.
s32 inst_PadTrgGet(s32 playerNo, u16 buttons) {
    s32 result;

    result = 0;
    _CheckFlag(FLAG_PRACTICE); // Unused in the game: the result
    if (!(gPlayers[playerNo].flags & PLAYER_IS_CPU) && !(instPracticeF & 1)) {
        result = HuPadBtnDown[gPlayers[playerNo].port] & buttons;
    }
    return result;
}

// Buttons a player holds in the demo.
s32 inst_PadBtnGet(s32 playerNo, u16 buttons) {
    s32 result;

    result = 0;
    if (!(gPlayers[playerNo].flags & PLAYER_IS_CPU) && !(instPracticeF & 1)) {
        result = HuPadBtn[gPlayers[playerNo].port] & buttons;
    }
    return result;
}

// Stick of a player in the demo.
s32 inst_PadStickGet(s32 playerNo, s32 axis) {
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
void inst_HookModel(omObjData *obj) {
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
f32 inst_FallStep(f32 *time, f32 *y, f32 scale) {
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
void inst_PlayerJumpMain(omObjData *obj) {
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
            speed = inst_FallStep(&player->velocity.x, &player->pos.y, player->scale);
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
                if ((player->flags & INST_PLAYER_POUND) && inst_PadTrgGet(playerNo, Z_TRIG) != 0) {
                    player->velocity.x = -MgJumpSpeed * 0.1f;
                    Hu3DMotionSet(player->model, player->motion[6]);
                    obj->work[1] = 4;
                }
                if ((player->flags & INST_PLAYER_KICK) && inst_PadTrgGet(playerNo, B_BUTTON) != 0) {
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
            inst_FallStep(&player->velocity.x, &player->pos.y, player->scale);
            if (player->pos.y <= player->groundY) {
                player->pos.y = player->groundY;
                player->velocity.x = -MgJumpSpeed * 0.6f;
                obj->work[1] = 6;
            }
            break;
        case 6:
            inst_FallStep(&player->velocity.x, &player->pos.y, player->scale);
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
            inst_FallStep(&player->velocity.x, &player->pos.y, player->scale);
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
void inst_PlayerPunchMain(omObjData *obj) {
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
void inst_PlayerPosSet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    model->pos.x = player->pos.x;
    model->pos.y = player->pos.y;
    model->pos.z = player->pos.z;
}

// Copies the position from the model.
void inst_PlayerPosGet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    player->pos.x = model->pos.x;
    player->pos.y = model->pos.y;
    player->pos.z = model->pos.z;
    player->groundY = player->pos.y;
}

// Copies the rotation to the model.
void inst_PlayerRotSet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    model->rot.x = player->rot.x;
    model->rot.y = player->rot.y;
    model->rot.z = player->rot.z;
}

// Copies the rotation from the model.
void inst_PlayerRotGet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    player->rot.x = model->rot.x;
    player->rot.y = model->rot.y;
    player->rot.z = model->rot.z;
}

// Copies the scale to the model.
void inst_PlayerScaleSet(s32 playerNo) {
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];

    model->scale.x = model->scale.y = model->scale.z = player->scale;
}

// Loads a player for the demo.
void inst_PlayerCreate(s32 playerNo, s32 group) {
    InstGame *game;
    InstPlayer *player;
    omObjData *obj;
    s32 character;
    s32 dir;

    MgPhysicsInit();
    game = &inst_DemoGameTbl[inst_DemoGameNo];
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
            player->motion[1] = Hu3DMotionCreate(DataRead(inst_PlayerMotionFile[character] | 0x460000), 0x1D);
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
        player->jumpFunc = inst_PlayerJumpMain;
    } else {
        player->jumpFunc = NULL;
    }
    if (player->flags & INST_PLAYER_PUNCH) {
        player->attackFunc = inst_PlayerPunchMain;
    } else {
        player->attackFunc = NULL;
    }
    obj = omAddObj(100, 0, 0, -1, game->control);
    obj->work[0] = playerNo;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj = omAddObj(32000, 0, 0, -1, inst_PlayerSync);
    obj->work[0] = playerNo;
}

// Loads all players in the standard way.
void inst_PlayersInit(void) {
    s32 type = inst_DemoType;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        switch (type) {
            case MG_TYPE_4P:
            case MG_TYPE_BATTLE:
                inst_PlayerCreate(i, 0);
                break;
            default:
                inst_PlayerCreate(i, gPlayers[i].group);
                break;
        }
    }
}

// All players stand.
void inst_PlayersIdle(void) {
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
void inst_PlayersWin(void) {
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
void inst_PlayerControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
    omObjData *actionObj = inst_ActionObj[playerNo];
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
                inst_ActionObj[playerNo] = NULL;
                obj->work[1] = 1;
            }
            return;
        }
        if (player->flags & INST_PLAYER_WALK) {
            if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst_PadStickGet(playerNo, 1)) > 10.0f) {
                stickX = inst_PadStickGet(playerNo, 0);
                player->rot.y = atan2df(stickX, -inst_PadStickGet(playerNo, 1));
            }
            if (ABS(inst_PadStickGet(playerNo, 0)) > 30.0f || ABS(inst_PadStickGet(playerNo, 1)) > 30.0f) {
                if (player->flags & INST_PLAYER_RUN) {
                    if (obj->work[2] != 2) {
                        obj->work[2] = 2;
                        Hu3DMotionShiftSet(player->model, player->motion[2], 0, 5, 2);
                    }
                } else if (obj->work[2] != 1) {
                    obj->work[2] = 1;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 5, 2);
                }
            } else if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst_PadStickGet(playerNo, 1)) > 10.0f) {
                if (obj->work[2] != 1) {
                    obj->work[2] = 1;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 5, 2);
                }
            } else if (obj->work[2] != 0) {
                obj->work[2] = 0;
                Hu3DMotionShiftSet(player->model, player->motion[0], 0, 5, 2);
            }
        }
        if (inst_PadTrgGet(playerNo, A_BUTTON) != 0 && player->jumpFunc != NULL) {
            actionObj = inst_ActionObj[playerNo] = omAddObj(10, 0, 0, -1, player->jumpFunc);
            actionObj->work[0] = playerNo;
            actionObj->work[1] = 0;
            obj->work[1] = 2;
            obj->work[2] = 0;
        } else if (inst_PadTrgGet(playerNo, B_BUTTON) != 0 && player->attackFunc != NULL) {
            actionObj = inst_ActionObj[playerNo] = omAddObj(10, 0, 0, -1, player->attackFunc);
            actionObj->work[0] = playerNo;
            actionObj->work[1] = 0;
            obj->work[1] = 2;
            obj->work[2] = 0;
        }
    }
}

// Copies position, rotation and scale between player and model.
void inst_PlayerSync(omObjData *obj) {
    s32 playerNo = obj->work[0];

    inst_PlayerScaleSet(playerNo);
    if (instDemoState == 0) {
        inst_PlayerPosGet(playerNo);
        inst_PlayerRotGet(playerNo);
    } else {
        inst_PlayerPosSet(playerNo);
        inst_PlayerRotSet(playerNo);
    }
}

// Puts the pictures of the players in the bubble.
void inst_FaceLiftPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst_PlayerSprPlace(i);
    }
}

// Puts the players in a row in the bubble.
void inst_PlayersPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst_PlayerPlace(i, 3, i * 60.0f - 100.0f, -50.0f, -80.0f);
    }
}

// Puts one player and the other three in their bubbles.
void inst_PlayersPlace1Vs3(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            inst_PlayerPlace(i, 4, 0.0f, -50.0f, -80.0f);
        } else {
            inst_PlayerPlace(i, 3, count * 60.0f - 100.0f, -50.0f, -80.0f);
            count++;
        }
    }
}

// Puts the two teams in their bubbles.
void inst_PlayersPlace2Vs2(void) {
    s32 count1;
    s32 count2;
    s32 i;

    for (i = 0, count2 = 0, count1 = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            inst_PlayerPlace(i, 3, count1 * 60.0f - 100.0f, -50.0f, -80.0f);
            count1++;
        } else {
            inst_PlayerPlace(i, 4, count2 * 60.0f + -50.0f, -50.0f, -80.0f);
            count2++;
        }
    }
}

// Puts the players of the minigame in their bubbles.
void inst_GamePlace(void) {
    inst_DemoGameTbl[inst_DemoGameNo].place();
}

// Standard way for a player to leave.
void inst_PlayerLeave(omObjData *obj) {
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
            inst_PlayerPosSet(playerNo);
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
void inst_GameInit(void) {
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
    inst_DemoGameTbl[inst_DemoGameNo].init();
}

// Loads the players of the instructions of GrabBag.
void inst_GrabBagInit(void) {
    omObjData *obj;
    HookWork *work;
    InstPlayer *player;
    s32 character;
    s32 i;

    inst_PlayersInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        character = gPlayers[i].character;
        player->item[0] = ModelRead(inst_GrabBagItemFile[character] | 0x170000, 0x69D);
        obj = omAddObj(100, 0, 0, -1, inst_HookModel);
        obj->work[0] = 1;
        obj->data = HuMemAllocTag(sizeof(HookWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(HookWork));
        work = obj->data;
        work->model = player->item[0];
        work->parent = player->model;
        work->name = inst_GrabBagBodyName[character];
    }
}

// Text that the tables of this overlay point to
const char inst_Str_c005_000_cyl1_1_3[] = "c005_000-cyl1_1_3";
const char inst_Str_Luigi1_karada_2_1_1[] = "Luigi1-karada_2_1_1";
const char inst_Str_c003_000_yoshi_body_2_3[] = "c003_000-yoshi_body_2_3";
const char inst_Str_C002_000b_cone7_1_1_1_1_1[] = "C002_000b-cone7_1_1_1_1_1";
const char inst_Str_c001_000_karada_1[] = "c001_000-karada_1";
const char inst_Str_karada_2_1_1_1[] = "karada_2_1_1_1";

// Loads the players of the instructions of BumperBalloonCars.
void inst_BumperBalloonCarsInit(void) {
    omObjData *obj;
    InstPlayer *player;
    void *data;
    s32 character;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        character = gPlayers[i].character;
        player->model = ModelRead(inst_BumperBalloonCarsFile[character] | 0x190000, 0x69D);
        player->item[0] = ModelRead(0x190009, 0x69D);
        player->item[1] = ModelRead(0x19000C, 0x68D);
        data = DataRead(inst_BumperBalloonCarsTexFile[character] | 0x190000);
        HmfAnimFlagSet(HmfAnimCreate(HmfModelData[player->item[1]].hmf, data, 0, "baln_tex_mario_00_DEF"), HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        DataClose(data);
        Hu3DModelRemakeStatic(player->item[1]);
        Hu3DModelDynamicFree(player->item[1]);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.4f, 0.4f, 0.4f);
        Hu3DModelScaleSet(player->item[0], 0.4f, 0.4f, 0.4f);
        Hu3DModelScaleSet(player->item[1], 0.4f, 0.4f, 0.4f);
        player->rot.y = 0.0f;
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Steers a player in the demo of BumperBalloonCars.
void inst_BumperBalloonCarsControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[1], sindf(player->rot.y + 180.0f) * 37.15f + model->pos.x, model->pos.y + 25.727f, cosdf(player->rot.y + 180.0f) * 37.15f + model->pos.z);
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
            leaveObj = omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave);
            leaveObj->work[0] = playerNo;
            leaveObj->work[1] = 0;
            return;
        }
        if (inst_PadStickGet(playerNo, 0) > 10.0f) {
            player->rot.y -= 7.0f;
        }
        if (inst_PadStickGet(playerNo, 0) < -10.0f) {
            player->rot.y += 7.0f;
        }
        Hu3DModelRotSet(player->model, 0.0f, player->rot.y, 0.0f);
        Hu3DModelRotSet(player->item[0], 0.0f, player->rot.y, 0.0f);
        Hu3DModelRotSet(player->item[1], 0.0f, player->rot.y, 0.0f);
    }
}

// The players leave after the demo of BumperBalloonCars.
void inst_BumperBalloonCarsLeave(omObjData *obj) {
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
            inst_PlayerPosSet(playerNo);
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

// Loads the players of the instructions of RakinEmIn.
void inst_RakinEmInInit(void) {
    omObjData *obj;
    InstPlayer *player;
    void *data;
    s32 character;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        character = gPlayers[i].character;
        player->model = ModelRead3(0x1A0003, 0x6AD);
        player->rot.y = 30.0f;
        Hu3DModelRotSet(player->model, 0.0f, player->rot.y, 0.0f);
        player->motion[0] = HmfModelData[player->model].motionNo;
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_PAUSE);
        data = DataRead(inst_RakinEmInTexFile[character] | 0x1A0000);
        HmfAnimCreate(HmfModelData[player->model].hmf, data, 0, "arm_tex_00_DEF");
        DataClose(data);
        Hu3DModelRemakeStatic(player->model);
        Hu3DModelDynamicFree(player->model);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        player->scale = 0.35f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->item[0] = ModelRead3(CharFileNoTbl[gPlayers[i].character].motionDir | CharFileNoTbl[gPlayers[i].character].model[0], 0x69D);
        data = DataRead(inst_RakinEmInMotionFile[character][0] | 0x1A0000);
        player->motion[1] = Hu3DMotionCreate(data, 0x1D);
        Hu3DMotionSet(player->item[0], player->motion[1]);
        Hu3DMotionAttrChange(player->item[0], 0, HU3D_MOTATTR_PAUSE);
        Hu3DModelRotSet(player->item[0], 0.0f, player->rot.y, 0.0f);
        Hu3DModelScaleSet(player->item[0], player->scale, player->scale, player->scale);
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Puts the players of RakinEmIn in their bubbles.
void inst_RakinEmInPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst_PlayerPlace(i, 3, i * 60.0f - 120.0f, -50.0f, -280.0f);
    }
}

// Steers a player in the demo of RakinEmIn.
void inst_RakinEmInControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y + 37.5 * 0.35f, model->pos.z + -15.0 * 0.35f);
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
            leaveObj = omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave);
            leaveObj->work[0] = playerNo;
            leaveObj->work[1] = 0;
            return;
        }
        if (obj->work[1] == 2 && player->time <= Hu3DMotionTimeGet(player->model)) {
            obj->work[1] = 1;
        }
        if (inst_PadTrgGet(playerNo, A_BUTTON) != 0 && obj->work[1] == 1) {
            obj->work[1] = 2;
            Hu3DMotionSet(player->model, player->motion[0]);
            player->time = Hu3DModelMotionMaxTimeGet(player->model);
            Hu3DMotionSet(player->item[0], player->motion[1]);
        }
    }
}

// The players leave after the demo of RakinEmIn.
void inst_RakinEmInLeave(omObjData *obj) {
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
            inst_PlayerPosSet(playerNo);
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

// The players leave after the demo of FaceLift.
void inst_FaceLiftLeave(omObjData *obj) {
    s32 playerNo = obj->work[0];

    inst_IconLeave(playerNo, instPlayer[playerNo]->sprite);
}

// Loads the players of the instructions of DayAtTheRaces.
void inst_DayAtTheRacesInit(void) {
    omObjData *obj;
    InstPlayer *player;
    s32 character;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        player = instPlayer[i];
        player->model = ModelRead((character + 0xB) | 0x1B0000, 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Puts the players of DayAtTheRaces in their bubbles.
void inst_DayAtTheRacesPlace(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        inst_PlayerPlace(i, 3, i * 60.0f - 100.0f, 0.0f, -80.0f);
    }
}

// Steers a player in the demo of DayAtTheRaces.
void inst_DayAtTheRacesControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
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
        leaveObj = omAddObj(10, 0, 0, -1, game->leave
);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    }
}

// Loads the players of the instructions of HotBobOmb.
void inst_HotBobOmbInit(void) {
    InstPlayer *player;
    s32 i;

    inst_PlayersInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        player->motion[1] = Hu3DMotionCreate(DataRead(CharFileNoTbl[gPlayers[i].character].motionDir | 0x64), 0x1D);
        player->motion[2] = Hu3DMotionCreate(DataRead(CharFileNoTbl[gPlayers[i].character].motionDir | 0x66), 0x1D);
        player->motion[3] = Hu3DMotionCreate(DataRead(CharFileNoTbl[gPlayers[i].character].motionDir | 0x65), 0x1D);
        player->motion[4] = Hu3DMotionCreate(DataRead(CharFileNoTbl[gPlayers[i].character].motionDir | 0x64), 0x1D);
        Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    }
}

// Steers a player in the demo of HotBobOmb.
void inst_HotBobOmbControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
    omObjData *leaveObj;

    if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else {
        if (instDemoState == INST_DEMO_LEAVE) {
            leaveObj = omAddObj(10, 0, 0, -1, game->leave);
            leaveObj->work[0] = playerNo;
            leaveObj->work[1] = 0;
            omDelObj(obj);
            return;
        }
        switch (obj->work[1]) {
            case 2:
                if (--player->time == -1) {
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 5, 2);
                    obj->work[1] = 1;
                }
                break;
            case 3:
                if (--player->time == -1) {
                    obj->work[1] = 1;
                }
                break;
        }
        if (inst_PadTrgGet(playerNo, A_BUTTON) != 0 && obj->work[1] == 1) {
            obj->work[1] = 2;
            if (inst_PadStickGet(playerNo, 0) > 20) {
                Hu3DMotionShiftSet(player->model, player->motion[2], 0, 3, 0);
                player->time = Hu3DMotionMaxTimeGet(player->motion[2]) + 3.0f;
            } else if (inst_PadStickGet(playerNo, 0) < -20) {
                Hu3DMotionShiftSet(player->model, player->motion[3], 0, 3, 0);
                player->time = Hu3DMotionMaxTimeGet(player->motion[3]) + 3.0f;
            } else {
                Hu3DMotionShiftSet(player->model, player->motion[4], 0, 3, 0);
                player->time = Hu3DMotionMaxTimeGet(player->motion[4]) + 3.0f;
            }
        }
        if (inst_PadTrgGet(playerNo, B_BUTTON) != 0 && obj->work[1] == 1) {
            obj->work[1] = 3;
            Hu3DMotionShiftSet(player->model, player->motion[1], 0, 3, 0);
            player->time = Hu3DMotionMaxTimeGet(player->motion[1]) + 3.0f;
        }
    }
}

// Text that the tables of this overlay point to
const char inst_Str_114_Bowring1_kaodamy_3[] = "114_Bowring1-kaodamy_3";
const char inst_Str_c005_000_bmerge1[] = "c005_000-bmerge1";
const char inst_Str_114_Bowring1_kaodamy_1[] = "114_Bowring1-kaodamy_1";
const char inst_Str_Luigi1_atama_1[] = "Luigi1-atama_1";
const char inst_Str_114_Bowring1_kaodamy_5[] = "114_Bowring1-kaodamy_5";
const char inst_Str_c003_000_head_1[] = "c003_000-head_1";
const char inst_Str_114_Bowring1_kaodamy[] = "114_Bowring1-kaodamy";
const char inst_Str_C002_000b_bmerge10_1[] = "C002_000b-bmerge10_1";
const char inst_Str_114_Bowring1_kaodamy_2[] = "114_Bowring1-kaodamy_2";
const char inst_Str_c001_000_atama_2[] = "c001_000-atama_2";
const char inst_Str_114_Bowring0_kaodamy_4[] = "114_Bowring0-kaodamy_4";
const char inst_Str_atama_2[] = "atama_2";

// Loads the players of the instructions of BowlOver.
void inst_BowlOverInit(void) {
    omObjData *obj;
    HookWork *work;
    InstPlayer *player;
    s32 character;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        character = gPlayers[i].character;
        if (gPlayers[i].group == 0) {
            inst_PlayerCreate(i, 0);
            player->idleF = 0;
            player->item[0] = ModelRead(5, 0x69D);
            obj = omAddObj(100, 0, 0, -1, inst_HookModel);
            obj->work[0] = 1;
            obj->data = HuMemAllocTag(sizeof(HookWork), OM_OBJ_TAG);
            memset(obj->data, 0, sizeof(HookWork));
            work = obj->data;
            work->model = player->item[0];
            work->parent = player->model;
            work->name = "item_hook";
            player->motion[0] = Hu3DMotionCreate(DataRead(CharFileNoTbl[gPlayers[i].character].motionDir | 0x36), 0x1D);
            player->motion[1] = Hu3DMotionCreate(DataRead(CharFileNoTbl[gPlayers[i].character].motionDir | 0x34), 0x1D);
            Hu3DMotionSet(player->model, player->motion[0]);
            Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_STOP, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_STOP);
        } else {
            player->model = ModelRead3(inst_BowlOverPin[character].file | 0x1E0000, 0x6BD);
            player->item[0] = ModelRead3(CharFileNoTbl[character].motionDir | CharFileNoTbl[character].model[0], 0x6BD);
            Hu3DModelObjLink(player->item[0], inst_BowlOverPin[character].part, player->model, inst_BowlOverPin[character].parentPart);
            player->scale = 0.45f;
            Hu3DModelScaleSet(player->model, 0.45f, 0.45f, 0.45f);
            obj = omAddObj(100, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
            obj->work[0] = i;
            obj->work[1] = 0;
            obj = omAddObj(32000, 0, 0, -1, inst_PlayerSync);
            obj->work[0] = i;
        }
    }
}

// Steers a player in the demo of BowlOver.
void inst_BowlOverControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
    omObjData *leaveObj;
    HmfModel *model;
    f32 stickX;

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
    if (gPlayers[playerNo].group == 0) {
        if (obj->work[1] == 2) {
            if (player->time <= Hu3DMotionTimeGet(player->model)) {
                Hu3DMotionShiftSet(player->model, player->motion[0], 0, 10, 8);
                obj->work[1] = 1;
            }
        } else if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f) {
            Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_STOP, 0);
        } else {
            Hu3DMotionShiftSet(player->model, player->motion[0], 0, 2, 8);
        }
        if (inst_PadTrgGet(playerNo, A_BUTTON) != 0 && obj->work[1] == 1) {
            obj->work[1] = 2;
            Hu3DMotionShiftSet(player->model, player->motion[1], 0, 2, 0);
            player->time = Hu3DMotionMaxTimeGet(player->motion[1]);
        }
    } else {
        switch (obj->work[1]) {
            case 1:
                if (inst_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    obj->work[1] = 2;
                    model = &HmfModelData[player->model];
                    player->baseY = model->pos.y;
                    player->speed = 40.0f;
                }
                break;
            case 2:
                model = &HmfModelData[player->model];
                model->pos.y += player->speed * player->scale;
                player->speed -= 9.8f;
                if (model->pos.y <= player->baseY) {
                    model->pos.y = player->baseY;
                    player->time = -1;
                    player->bowlTime = 0;
                    player->speed = 2.5f;
                    obj->work[1] = 3;
                }
                player->pos.y = model->pos.y;
                break;
            case 3:
                if (player->bowlTime > 20) {
                    obj->work[1] = 1;
                    player->rot.x = 0.0f;
                } else {
                    if (player->time < 0) {
                        if (player->rot.x > 8.0f) {
                            player->speed = -4.1f;
                            player->time = ~player->time;
                        }
                    } else if (player->rot.x < -8.0f) {
                        player->speed = 4.1f;
                        player->time = ~player->time;
                    }
                    player->rot.x += player->speed / (player->bowlTime / 5.0f + 1.0);
                    player->bowlTime++;
                }
                break;
        }
        if (obj->work[1] == 1) {
            if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst_PadStickGet(playerNo, 1)) > 10.0f) {
                stickX = inst_PadStickGet(playerNo, 0);
                player->rot.y = atan2df(stickX, -inst_PadStickGet(playerNo, 1));
                Hu3DModelRotSet(player->model, 0.0f, player->rot.y, 0.0f);
            }
        }
    }
}

// Puff in front of the player after a shot.
void inst_RainbowRunShotMain(omObjData *obj) {
    InstPlayer *player = instPlayer[obj->work[2]];

    switch (obj->work[0]) {
        case 0:
            Hu3DModelPosSet(player->item[1], sindf(player->rot.y) * 30.0f + player->pos.x, player->pos.y + 50.0f, cosdf(player->rot.y) * 30.0f + player->pos.z);
            Hu3DModelRotSet(player->item[1], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(player->item[1], 0.1f, 0.1f, 0.1f);
            Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionSpeedSet(player->item[1], 2.5f);
            Hu3DMotionTimeSet(player->item[1], 0.0f);
            obj->work[0] = 1;
            break;
        case 1:
            if (Hu3DMotionTimeGet(player->item[1]) >= Hu3DModelMotionMaxTimeGet(player->item[1])) {
                Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                omDelObj(obj);
            }
            break;
    }
}

// Loads the players of the instructions of RainbowRun.
void inst_RainbowRunInit(void) {
    omObjData *obj;
    InstPlayer *player;
    s32 character;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        character = gPlayers[i].character;
        if (gPlayers[i].group == 0) {
            inst_PlayerCreate(i, 0);
            player->motion[0] = Hu3DMotionCreate(DataRead(CharFileNoTbl[gPlayers[i].character].motionDir | 0x39), 0x1D);
            player->motion[1] = Hu3DMotionCreate(DataRead(CharFileNoTbl[gPlayers[i].character].motionDir | 0x20), 0x1D);
            Hu3DMotionSet(player->model, player->motion[0]);
            Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        } else {
            player->model = ModelRead(CharFileNoTbl[character].motionDir | CharFileNoTbl[character].model[0], 0xA9D);
            player->item[0] = ModelRead3(0x1F0001, 0xA9D);
            Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
            Hu3DModelScaleSet(player->model, 0.3f, 0.3f, 0.3f);
            Hu3DModelScaleSet(player->item[0], 0.3f, 0.3f, 0.3f);
            player->item[1] = ModelRead(0x32000B, 0xA9D);
            obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
            obj->work[0] = i;
            obj->work[1] = 0;
        }
        player->scale = 0.5f;
    }
}

// Steers a player in the demo of RainbowRun.
void inst_RainbowRunControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
    omObjData *newObj;
    f32 stickX;

    if (gPlayers[playerNo].group != 0) {
        Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(player->item[0], sindf(player->pos.y) * 9.0f + model->pos.x, model->pos.y - 24.0f, cosdf(player->pos.y) * 9.0f + model->pos.z);
    }
    if (obj->work[1] == 12) {
        if (gPlayers[playerNo].group != 0) {
            Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
            Hu3DModelPosSet(player->item[0], sindf(model->pos.y) * 9.0f + model->pos.x, model->pos.y - 24.0f, cosdf(model->pos.y) * 9.0f + model->pos.z);
        }
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        newObj = omAddObj(10, 0, 0, -1, game->leave);
        newObj->work[0] = playerNo;
        newObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
        if (gPlayers[playerNo].group == 0) {
            omDelObj(obj);
        }
    } else {
        if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst_PadStickGet(playerNo, 1)) > 10.0f) {
            stickX = inst_PadStickGet(playerNo, 0);
            player->rot.y = atan2df(stickX, -inst_PadStickGet(playerNo, 1));
            Hu3DModelRotSet(player->model, 0.0f, player->rot.y, 0.0f);
        }
        if (gPlayers[playerNo].group == 0) {
            switch (obj->work[1]) {
                case 1:
                    if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst_PadStickGet(playerNo, 1)) > 10.0f) {
                        Hu3DMotionShiftSet(player->model, player->motion[1], 0, 3, 2);
                        obj->work[1] = 2;
                    }
                    break;
                case 2:
                    if (ABS(inst_PadStickGet(playerNo, 0)) <= 10.0f && ABS(inst_PadStickGet(playerNo, 1)) <= 10.0f) {
                        Hu3DMotionShiftSet(player->model, player->motion[0], 0, 3, 2);
                        obj->work[1] = 1;
                    }
                    break;
            }
        } else {
            switch (obj->work[1]) {
                case 1:
                    if (inst_PadTrgGet(playerNo, A_BUTTON) != 0) {
                        newObj = omAddObj(1000, 0, 0, -1, inst_RainbowRunShotMain);
                        newObj->work[0] = 0;
                        newObj->work[2] = playerNo;
                        player->pos.x = model->pos.x;
                        player->pos.y = model->pos.y;
                        player->pos.z = model->pos.z;
                        obj->work[1] = 2;
                        obj->work[2] = 30;
                    }
                    break;
                case 2:
                    if (--obj->work[2] == 0xFF) {
                        obj->work[1] = 1;
                    }
                    break;
            }
            Hu3DModelRotSet(player->item[0], 0.0f, player->rot.y, 0.0f);
        }
    }
}

// Loads the players of the instructions of CraneGame.
void inst_CraneGameInit(void) {
    omObjData *obj;
    InstPlayer *player;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        if (gPlayers[i].group == 0) {
            player->model = ModelRead(dir | CharFileNoTbl[character].model[0], 0xA9D);
            Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
            player->scale = 0.6f;
            Hu3DModelScaleSet(player->model, 0.6f, 0.6f, 0.6f);
            player->item[0] = ModelRead(0x200000, 0x69D);
            Hu3DModelPosSet(player->item[0], 0.0f, -1000.0f, 0.0f);
            Hu3DModelRotSet(player->item[0], 0.0f, 50.0f, 0.0f);
            player->scale = 0.3f;
            Hu3DModelScaleSet(player->item[0], 0.3f, 0.3f, 0.3f);
            player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x26), 0x1D);
            player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x27), 0x1D);
            Hu3DMotionSet(player->model, player->motion[0]);
            Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            player->time = 0;
            player->baseY = 300.0f;
        } else {
            player->model = ModelRead(inst_CraneGameFile[character] | 0x200000, 0xA9D);
            Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
            Hu3DModelScaleSet(player->model, 0.2f, 0.2f, 0.2f);
            Hu3DMotionSpeedSet(player->model, 0.0f);
            Hu3DMotionTimeSet(player->model, Hu3DModelMotionMaxTimeGet(player->model));
        }
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Puts the players of CraneGame in their bubbles.
void inst_CraneGamePlace(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            inst_PlayerPlace(i, 4, 0.0f, -50.0f, -80.0f);
        } else {
            inst_PlayerPlace(i, 3, count * 60.0f - 100.0f, 0.0f, -80.0f);
            count++;
        }
    }
}

// Steers a player in the demo of CraneGame.
void inst_CraneGameControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    if (gPlayers[playerNo].group == 0) {
        Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
        if (instDemoState != 0) {
            Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y + 1680.0f * 0.3f + player->baseY, model->pos.z);
        }
    }
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            player->groundY = model->pos.y;
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else if (gPlayers[playerNo].group == 0) {
        switch (obj->work[1]) {
            case 1:
                player->baseY -= 10.0f;
                if (player->baseY < 0.0f) {
                    player->time = 1;
                    player->baseY = 0.0f;
                    obj->work[1] = 2;
                }
                Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y + 1680.0f * 0.3f + player->baseY, model->pos.z);
                break;
            case 2:
                model->pos.y += 10.0f;
                if (model->pos.y > player->groundY + 100.0f) {
                    model->pos.y = player->groundY + 100.0f;
                    obj->work[1] = 3;
                }
                break;
            case 3:
                if (inst_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    obj->work[1] = 4;
                }
                break;
            case 4:
                model->pos.y -= 5.0f;
                if (model->pos.y < player->groundY + 30.0f) {
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 2, 0);
                    obj->work[1] = 5;
                }
                break;
            case 5:
                model->pos.y -= 5.0f;
                if (model->pos.y < player->groundY) {
                    model->pos.y = player->groundY;
                    player->bowlTime = 20;
                    obj->work[1] = 6;
                }
                break;
            case 6:
                if (--player->bowlTime == -1) {
                    obj->work[1] = 7;
                }
                break;
            case 7:
                model->pos.y += 5.0f;
                if (model->pos.y > player->groundY + 100.0f) {
                    model->pos.y = player->groundY + 100.0f;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 2, 0);
                    player->bowlTime = 20;
                    obj->work[1] = 8;
                }
                break;
            case 8:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 9;
                }
                break;
            case 9:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    obj->work[1] = 10;
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 10, 2);
                }
                break;
            case 10:
                if (--player->bowlTime == -1) {
                    obj->work[1] = 3;
                }
                break;
        }
        if (player->time != 0) {
            Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y + 1680.0f * 0.3f + player->baseY, model->pos.z);
        }
    } else {
        if (obj->work[1] == 2 && Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
            obj->work[1] = 1;
        }
        if (inst_PadTrgGet(playerNo, A_BUTTON) != 0 && obj->work[1] == 1) {
            obj->work[1] = 2;
            Hu3DMotionSpeedSet(player->model, 1.0f);
            Hu3DMotionTimeSet(player->model, 0.0f);
        }
    }
}

// Loads the players of the instructions of MoveToTheMusic.
void inst_MoveToTheMusicInit(void) {
    InstPlayer *player;
    s32 dir;
    s32 i;

    inst_PlayersInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        dir = CharFileNoTbl[gPlayers[i].character].motionDir;
        player = instPlayer[i];
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x74), 0x1D);
        player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x7A), 0x1D);
        player->motion[2] = Hu3DMotionCreate(DataRead(dir | 0x7B), 0x1D);
        player->motion[3] = Hu3DMotionCreate(DataRead(dir | 0x7C), 0x1D);
        player->motion[4] = Hu3DMotionCreate(DataRead(dir | 0x76), 0x1D);
        player->motion[5] = Hu3DMotionCreate(DataRead(dir | 0x78), 0x1D);
        player->motion[6] = Hu3DMotionCreate(DataRead(dir | 0x77), 0x1D);
        player->motion[7] = Hu3DMotionCreate(DataRead(dir | 0x79), 0x1D);
        player->time = 0;
    }
}

// Steers a player in the demo of MoveToTheMusic.
void inst_MoveToTheMusicControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    f32 stickX;
    s32 direction;
    s32 motion;

    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        direction = 0;
        if (ABS(inst_PadStickGet(playerNo, 0)) > 20.0f || ABS(inst_PadStickGet(playerNo, 1)) > 20.0f) {
            stickX = inst_PadStickGet(playerNo, 0);
            direction = HuAngleWrap(atan2df(stickX, inst_PadStickGet(playerNo, 1)) + 45.0f) / 90.0f + 1.0f;
        }
        switch (obj->work[1]) {
            case 1:
                if (inst_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    obj->work[1] = 2;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 8, 0);
                }
                if (inst_PadTrgGet(playerNo, B_BUTTON) != 0) {
                    obj->work[1] = 2;
                    Hu3DMotionShiftSet(player->model, player->motion[2], 0, 8, 0);
                }
                if (inst_PadTrgGet(playerNo, Z_TRIG) != 0) {
                    obj->work[1] = 2;
                    Hu3DMotionShiftSet(player->model, player->motion[3], 0, 8, 0);
                }
                if (player->time != direction && direction != 0) {
                    switch (direction) {
                        case 1:
                            motion = 4;
                            break;
                        case 2:
                            motion = 5;
                            break;
                        case 3:
                            motion = 6;
                            break;
                        case 4:
                            motion = 7;
                            break;
                        default:
                            motion = 4;
                            break;
                    }
                    obj->work[1] = 2;
                    Hu3DMotionShiftSet(player->model, player->motion[motion], 0, 8, 0);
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
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 8, 2);
                }
                break;
            case 4:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 1;
                }
                break;
        }
        player->time = direction;
    }
}

// Loads the players of the instructions of BobOmbBarrage.
void inst_BobOmbBarrageInit(void) {
    omObjData *obj;
    InstPlayer *player;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        if (gPlayers[i].group == 0) {
            player->model = ModelRead(0x220003, 0x69D);
            Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
            Hu3DModelScaleSet(player->model, 0.25f, 0.25f, 0.25f);
            player->item[0] = ModelRead(dir | CharFileNoTbl[character].model[0], 0x69D);
            Hu3DModelScaleSet(player->item[0], 0.4f, 0.4f, 0.4f);
            HuMtxTransF(HmfModelData[player->model].mtx, 0.0f, 70.0f, 0.0f);
            HuMtxTransF(HmfModelData[player->item[0]].mtx, 0.0f, 70.0f, 0.0f);
        } else {
            player->model = ModelRead(dir | CharFileNoTbl[character].model[0], 0x69D);
            Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
            player->rot.x = player->rot.z = 0.0f;
            player->rot.y = 180.0f;
            Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
            Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
            player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x9A), 0x1D);
            player->motion[1] = Hu3DMotionCreate(DataRead(dir | 0x9B), 0x1D);
            Hu3DMotionSet(player->model, player->motion[0]);
            Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        }
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Steers a player in the demo of BobOmbBarrage.
void inst_BobOmbBarrageControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    Vec stick;
    Vec *stickPtr;
    f32 stickX;
    f32 power;
    f32 angle;

    if (gPlayers[playerNo].group == 0) {
        Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z);
    }
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        if (gPlayers[playerNo].group == 0) {
            Hu3DModelRotSet(player->item[0], player->rot.x, player->rot.y, player->rot.z);
        }
    } else if (obj->work[1] == 0) {
        player->speed = model->pos.x;
        player->baseY = model->pos.y;
        player->baseZ = model->pos.z;
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else if (gPlayers[playerNo].group != 0) {
        stickPtr = &stick;
        stickPtr->x = inst_PadStickGet(playerNo, 0);
        stickPtr->y = 0.0f;
        stickPtr->z = inst_PadStickGet(playerNo, 1);
        power = HuVecGetLength3F(stickPtr);

        if (power > 70.0f) {
            power = 70.0f;
        }
        stickX = inst_PadStickGet(playerNo, 0);
        angle = HuAngleWrap(atan2df(stickX, -inst_PadStickGet(playerNo, 1)) - 90.0f);
        if (angle > 180.0f && angle < 360.0f && power > 10.0f && (obj->work[1] == 1 || obj->work[1] == 2)) {
            obj->work[1] = 2;
            model->rot.y = angle - 90.0f;
            Hu3DMotionTimeSet(player->model, Hu3DModelMotionMaxTimeGet(player->model) * power / 70.0f);
        }
        switch (obj->work[1]) {
            case 1:
                break;
            case 2:
                if (power
 < 5.0f) {
                    obj->work[1] = 3;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 8, 0);
                }
                break;
            case 3:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 4;
                }
                break;
            case 4:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    obj->work[1] = 5;
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 10, 1);
                }
                break;
            case 5:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 1;
                }
                break;
        }
    } else {
        if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f) {
            if (inst_PadStickGet(playerNo, 0) > 0) {
                Hu3DModelPosSet(player->model, model->pos.x + 2.0f, model->pos.y, model->pos.z);
                if (model->pos.x > player->speed + 10.0f) {
                    model->pos.x = player->speed + 10.0f;
                }
            } else {
                Hu3DModelPosSet(player->model, model->pos.x - 2.0f, model->pos.y, model->pos.z);
                if (model->pos.x < player->speed - 10.0f) {
                    model->pos.x = player->speed - 10.0f;
                }
            }
        }
        if (ABS(inst_PadStickGet(playerNo, 1)) > 10.0f) {
            if (inst_PadStickGet(playerNo, 1) < 0) {
                Hu3DModelPosSet(player->model, model->pos.x, model->pos.y, model->pos.z + 2.0f);
                if (model->pos.z > player->baseZ + 10.0f) {
                    model->pos.z = player->baseZ + 10.0f;
                }
            } else {
                Hu3DModelPosSet(player->model, model->pos.x, model->pos.y, model->pos.z - 2.0f);
                if (model->pos.z < player->baseZ - 10.0f) {
                    model->pos.z = player->baseZ - 10.0f;
                }
            }
        }
        Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z);
    }
}

// Loads the players of the instructions of LookAway.
void inst_LookAwayInit(void) {
    omObjData *obj;
    InstPlayer *player;
    void *data;
    s32 character;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        character = gPlayers[i].character;
        player->model = ModelRead3(inst_LookAwayFile[character] | 0x230000, 0x2A9);
        player->scale = 0.8f;
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.8f, 0.8f, 0.8f);
        data = DataRead(CharFileNoTbl[character].motionDir | 0xDF);
        HmfAnimCreate(HmfModelData[player->model].hmf, data, 0, inst_LookAwayTexName[character]);
        DataClose(data);
        Hu3DModelRemakeStatic(player->model);
        Hu3DModelDynamicFree(player->model);
        obj = omAddObj(31000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->work[2] = 0;
        obj = omAddObj(32000, 0, 0, -1, inst_PlayerSync);
        obj->work[0] = i;
    }
}

// Puts the players of LookAway in their bubbles.
void inst_LookAwayPlace(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            inst_PlayerPlace(i, 4, 0.0f, -10.0f, -80.0f);
        } else {
            inst_PlayerPlace(i, 3, count * 60.0f - 100.0f, -10.0f, -80.0f);
            count++;
        }
    }
}

// Text that the tables of this overlay point to
const char inst_Str_c005l_0_DEF[] = "c005l_0_DEF";
const char inst_Str_c004l_0_DEF[] = "c004l_0_DEF";
const char inst_Str_c003l_0_DEF[] = "c003l_0_DEF";
const char inst_Str_c002l_0_DEF[] = "c002l_0_DEF";
const char inst_Str_c001l_0_DEF[] = "c001l_0_DEF";
const char inst_Str_c000l_0_DEF[] = "c000l_0_DEF";
const char inst_Str_Empty[] = "";

// Steers a player in the demo of LookAway.
void inst_LookAwayControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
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
            omDelObj(obj);
            return;
        }
        switch (obj->work[2]) {
            case 0:
                player->speed = 0.0f;
                player->baseY = 0.0f;
                break;
            case 1:
                player->speed = 45.0f;
                player->baseY = 0.0f;
                break;
            case 2:
                player->speed = 0.0f;
                player->baseY = 90.0f;
                break;
            case 3:
                player->speed = -45.0f;
                player->baseY = 0.0f;
                break;
            case 4:
                player->speed = 0.0f;
                player->baseY = -90.0f;
                break;
        }
        if (player->speed == 0.0f) {
            if (player->rot.x > 0.0f) {
                player->rot.x -= 10.0f;
                if (player->rot.x < 0.0f) {
                    player->rot.x = 0.0f;
                }
            }
            if (player->rot.x < 0.0f) {
                player->rot.x += 10.0f;
                if (player->rot.x > 0.0f) {
                    player->rot.x = 0.0f;
                }
            }
        }
        if (player->baseY == 0.0f) {
            if (player->rot.y > 0.0f) {
                player->rot.y -= 10.0f;
                if (player->rot.y < 0.0f) {
                    player->rot.y = 0.0f;
                }
            }
            if (player->rot.y < 0.0f) {
                player->rot.y += 10.0f;
                if (player->rot.y > 0.0f) {
                    player->rot.y = 0.0f;
                }
            }
        }
        if (player->speed > 0.0f) {
            player->rot.x += 10.0f;
            if (player->rot.x > player->speed) {
                player->rot.x = player->speed;
            }
        }
        if (player->speed < 0.0f) {
            player->rot.x -= 10.0f;
            if (player->rot.x < player->speed) {
                player->rot.x = player->speed;
            }
        }
        if (player->baseY > 0.0f) {
            player->rot.y += 10.0f;
            if (player->rot.y > player->baseY) {
                player->rot.y = player->baseY;
            }
        }
        if (player->baseY < 0.0f) {
            player->rot.y -= 10.0f;
            if (player->rot.y < player->baseY) {
                player->rot.y = player->baseY;
            }
        }
        if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst_PadStickGet(playerNo, 1)) > 10.0f) {
            stickX = inst_PadStickGet(playerNo, 0);
            player->speed = atan2df(stickX, -inst_PadStickGet(playerNo, 1)) + 45.0f;
            player->speed = HuAngleWrap(player->speed);
            if (player->speed < 360.0f) {
                obj->work[2] = 4;
            }
            if (player->speed < 270.0f) {
                obj->work[2] = 3;
            }
            if (player->speed < 180.0f) {
                obj->work[2] = 2;
            }
            if (player->speed < 90.0f) {
                obj->work[2] = 1;
            }
        } else {
            obj->work[2] = 0;
        }
    }
}

// Loads the players of the instructions of ShockDropOrRoll.
void inst_ShockDropOrRollInit(void) {
    omObjData *obj;
    InstPlayer *player;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        if (gPlayers[i].group == 0) {
            player->item[0] = ModelRead(dir | CharFileNoTbl[character].model[0], 0x69D);
            Hu3DModelRotSet(player->item[0], 0.0f, -90.0f, 0.0f);
            Hu3DModelScaleSet(player->item[0], 0.5f, 0.5f, 0.5f);
            player->model = ModelRead(0x240006, 0x69D);
            Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
            Hu3DModelRotSet(player->model, 0.0f, 90.0f, 0.0f);
            Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
            player->motion[0] = Hu3DMotionCreate(DataRead(dir | 0x80), 0x1D);
            Hu3DMotionSet(player->item[0], player->motion[0]);
            Hu3DMotionAttrChange(player->item[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(player->item[0], 30.0f);
            Hu3DMotionTimeSet(player->model, 30.0f);
            player->speed = 0.0f;
            obj = omAddObj(32000, 0, 0, -1, inst_ShockDropOrRollControl);
            obj->work[0] = i;
            obj->work[1] = 0;
        } else {
            inst_PlayerCreate(i, 1);
            Hu3DModelRotSet(player->model, 0.0f, 90.0f, 0.0f);
        }
    }
}

// Puts the players of ShockDropOrRoll in their bubbles.
void inst_ShockDropOrRollPlace(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            inst_PlayerPlace(i, 4, 0.0f, -50.0f, -230.0f);
        } else {
            inst_PlayerPlace(i, 3, count * 60.0f - 100.0f, -50.0f, -230.0f);
            count++;
        }
    }
}

// Steers a player in the demo of ShockDropOrRoll.
void inst_ShockDropOrRollControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    f32 frame;
    s32 i;

    if (gPlayers[playerNo].group == 0) {
        Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z - 50.0f);
    }
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        if (gPlayers[playerNo].group == 0) {
            Hu3DModelRotSet(player->item[0], player->rot.x, player->rot.y, player->rot.z);
        }
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        player->time = inst_PadStickGet(playerNo, 0);
        if (player->time < -45) {
            player->time = -45;
        } else if (player->time > 45) {
            player->time = 45;
        }
        frame = (player->time + 45) / 90.0f * 60.0f;
        inst_ShockDropFrameTbl[inst_ShockDropFrameNo] = frame;
        inst_ShockDropFrameNo++;
        inst_ShockDropFrameNo &= 7;
        frame = 0.0f;
        for (i = 0; i < 8; i++) {
            frame += inst_ShockDropFrameTbl[i];
        }
        frame /= 8.0f;
        Hu3DMotionTimeSet(player->model, frame);
        Hu3DMotionTimeSet(player->item[0], frame);
    }
}

// Motion of a player with a hammer.
void inst_LightsOutHammer1(omObjData *obj) {
    InstPlayer *player = instPlayer[obj->work[0]];

    switch (obj->work[1]) {
        case 0:
            Hu3DMotionOverlayClear(player->model);
            Hu3DMotionSet(player->model, player->motion[4]);
            obj->work[1] = 1;
            break;
        case 1:
            if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                obj->work[1] = 2;
            }
            break;
        case 2:
            Hu3DMotionSet(player->model, player->motion[0]);
            Hu3DMotionOverlaySet(player->model, player->motion[3], 2);
            obj->work[1] = 100;
            break;
    }
}

// Motion of a player with a hammer.
void inst_LightsOutHammer2(omObjData *obj) {
    InstPlayer *player = instPlayer[obj->work[0]];

    switch (obj->work[1]) {
        case 0:
            Hu3DMotionOverlayClear(player->model);
            Hu3DMotionSet(player->model, player->motion[5]);
            obj->work[1] = 1;
            break;
        case 1:
            if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                obj->work[1] = 2;
            }
            break;
        case 2:
            Hu3DMotionSet(player->model, player->motion[0]);
            Hu3DMotionOverlaySet(player->model, player->motion[3], 2);
            obj->work[1] = 100;
            break;
    }
}

// Loads the players of the instructions of LightsOut.
void inst_LightsOutInit(void) {
    omObjData *obj;
    HookWork *work;
    InstPlayer *player;
    s32 dir;
    s32 i;

    inst_PlayersInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        dir = CharFileNoTbl[gPlayers[i].character].motionDir;
        player = instPlayer[i];
        if (gPlayers[i].group == 0) {
            player->motion[3] = Hu3DMotionCreate(DataRead(dir | 0x19), 0x1D);
            player->motion[4] = Hu3DMotionCreate(DataRead(dir | 0x1A), 0x1D);
            player->motion[5] = Hu3DMotionCreate(DataRead(dir | 0x1B), 0x1D);
            player->item[0] = ModelRead(0x10012, 0x69D);
            obj = omAddObj(100, 0, 0, -1, inst_HookModel);
            obj->work[0] = 1;
            obj->data = HuMemAllocTag(sizeof(HookWork), OM_OBJ_TAG);
            memset(obj->data, 0, sizeof(HookWork));
            work = obj->data;
            work->model = player->item[0];
            work->parent = player->model;
            work->name = "item_hook";
            Hu3DMotionOverlaySet(player->model, player->motion[3], 2);
            player->jumpFunc = inst_LightsOutHammer1;
            player->attackFunc = inst_LightsOutHammer2;
        } else {
            player->motion[3] = Hu3DMotionCreate(DataRead(dir | 0x13), 0x1D);
            player->item[0] = ModelRead(0x250001, 0x69D);
            obj = omAddObj(100, 0, 0, -1, inst_HookModel);
            obj->work[0] = 1;
            obj->data = HuMemAllocTag(sizeof(HookWork), OM_OBJ_TAG);
            memset(obj->data, 0, sizeof(HookWork));
            work = obj->data;
            work->model = player->item[0];
            work->parent = player->model;
            work->name = "item_hook";
            Hu3DMotionOverlaySet(player->model, player->motion[3], 2);
        }
        Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
    }
}

// Steers a player in the demo of LightsOut.
void inst_LightsOutControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
    omObjData *actionObj = inst_ActionObj[playerNo];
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
                inst_ActionObj[playerNo] = NULL;
                obj->work[1] = 1;
            }
            return;
        }
        if (player->flags & INST_PLAYER_WALK) {
            if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst_PadStickGet(playerNo, 1)) > 10.0f) {
                stickX = inst_PadStickGet(playerNo, 0);
                player->rot.y = atan2df(stickX, -inst_PadStickGet(playerNo, 1));
            }
            if (ABS(inst_PadStickGet(playerNo, 0)) > 30.0f || ABS(inst_PadStickGet(playerNo, 1)) > 30.0f) {
                if (player->flags & INST_PLAYER_RUN) {
                    if (obj->work[2] != 2) {
                        obj->work[2] = 2;
                        Hu3DMotionSet(player->model, player->motion[2]);
                        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
                    }
                } else if (obj->work[2] != 1) {
                    obj->work[2] = 1;
                    Hu3DMotionSet(player->model, player->motion[1]);
                    Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
                }
            } else if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f || ABS(inst_PadStickGet(playerNo, 1)) > 10.0f) {
                if (obj->work[2] != 1) {
                    obj->work[2] = 1;
                    Hu3DMotionSet(player->model, player->motion[1]);
                    Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
                }
            } else if (obj->work[2] != 0) {
                obj->work[2] = 0;
                Hu3DMotionSet(player->model, player->motion[0]);
                Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
            }
        }
        if (inst_PadTrgGet(playerNo, A_BUTTON) != 0 && player->jumpFunc != NULL) {
            actionObj = inst_ActionObj[playerNo] = omAddObj(10, 0, 0, -1, player->jumpFunc);
            actionObj->work[0] = playerNo;
            actionObj->work[1] = 0;
            obj->work[1] = 2;
            obj->work[2] = 0;
        } else if (inst_PadTrgGet(playerNo, B_BUTTON) != 0 && player->attackFunc != NULL) {
            actionObj = inst_ActionObj[playerNo] = omAddObj(10, 0, 0, -1, player->attackFunc);
            actionObj->work[0] = playerNo;
            actionObj->work[1] = 0;
            obj->work[1] = 2;
            obj->work[2] = 0;
        }
    }
}

// Loads the players of the instructions of FiletRelay.
void inst_FiletRelayInit(void) {
    omObjData *obj;
    HookWork *work;
    InstPlayer *player;
    u16 *file;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        file = &inst_FiletRelayFile[gPlayers[i].character];
        player = instPlayer[i];
        player->model = ModelRead3(*file | 0x260000, 0x69D);
        Hu3DModelScaleSet(player->model, 0.4f, 0.4f, 0.4f);
        player->item[0] = ModelRead((gPlayers[i].group != 0) ? 0x260003 : 0x260002, 0x69D);
        obj = omAddObj(100, 0, 0, -1, inst_HookModel);
        obj->work[0] = 1;
        obj->data = HuMemAllocTag(sizeof(HookWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(HookWork));
        work = obj->data;
        work->model = player->item[0];
        work->parent = player->model;
        work->name = "pengin-item_fook";
        player->motion[0] = Hu3DMotionCreate(DataRead(0x260015), 0x1D);
        player->motion[1] = Hu3DMotionCreate(DataRead(0x260016), 0x1D);
        player->motion[2] = Hu3DMotionCreate(DataRead(0x26001B), 0x1D);
        player->motion[3] = Hu3DMotionCreate(DataRead(0x26001E), 0x1D);
        player->motion[4] = Hu3DMotionCreate(DataRead(0x26001C), 0x1D);
        player->motion[5] = Hu3DMotionCreate(DataRead(0x26001D), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->work[2] = 10;
    }
}

// Steers a player in the demo of FiletRelay.
void inst_FiletRelayControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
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
                if (obj->work[2] > 30) {
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 2, 2);
                    obj->work[1] = 2;
                }
                break;
            case 2:
                Hu3DMotionSpeedSet(player->model, (obj->work[2] - 10) / 50.0f);
                if (obj->work[2] < 20) {
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 5, 2);
                    Hu3DMotionSpeedSet(player->model, 1.0f);
                    obj->work[1] = 1;
                }
                if (obj->work[2] >= 70) {
                    Hu3DMotionShiftSet(player->model, player->motion[2], 0, 2, 2);
                    Hu3DMotionSpeedSet(player->model, 1.0f);
                    obj->work[3] = 20;
                    obj->work[1] = 3;
                }
                break;
            case 3:
                if (--obj->work[3] == 0xFF) {
                    obj->work[1] = 4;
                }
                break;
            case 4:
                if (obj->work[2] < 60) {
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 5, 2);
                    obj->work[1] = 2;
                } else if (obj->work[2] >= 90) {
                    Hu3DMotionShiftSet(player->model, player->motion[4], 0, 2, 0);
                    obj->work[1] = 5;
                }
                break;
            case 5:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f && Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    Hu3DMotionShiftSet(player->model, player->motion[5], 0, 2, 0);
                    obj->work[1] = 6;
                }
                break;
            case 6:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f && Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 2, 2);
                    Hu3DMotionSpeedSet(player->model, 1.0f);
                    obj->work[2] = 10;
                    obj->work[1] = 1;
                }
                break;
        }
        if (inst_PadTrgGet(playerNo, A_BUTTON) != 0) {
            obj->work[2] += 15;
            if (obj->work[2] > 100) {
                obj->work[2] = 100;
            }
        }
        obj->work[2] -= 2;
        if (obj->work[2] < 10) {
            obj->work[2] = 10;
        }
    }
}

// Loads the players of the instructions of Archerival.
void inst_ArcherivalInit(void) {
    omObjData *obj;
    InstPlayer *player;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        if (gPlayers[i].group == 0) {
            player->model = ModelRead(dir | CharFileNoTbl[character].model[0], 0x69D);
            Hu3DModelScaleSet(player->model, 0.5f, 0.5f, 0.5f);
            player->item[0] = ModelRead3(0x27000A, 0x69D);
            player->item[1] = ModelRead3(inst_ArcherivalFile[character][4].file | 0x270000, 0x69D);
            Hu3DModelObjLink(player->item[1], inst_ArcherivalHandName[character][0], player->model, inst_ArcherivalHandPartName[character][0]);
            player->item[2] = ModelRead3(inst_ArcherivalFile[character][5].file | 0x270000, 0x69D);
            Hu3DModelObjLink(player->item[2], inst_ArcherivalHandName[character][1], player->model, inst_ArcherivalHandPartName[character][1]);
            player->motion[0] = HmfModelData[player->model].motionNo;
            player->motion[1] = Hu3DMotionCreate(DataRead(dir | inst_ArcherivalFile[character][1].file), 0x1D);
            player->motion[2] = Hu3DMotionCreate(DataRead(dir | inst_ArcherivalFile[character][2].file), 0x1D);
            player->motion[3] = Hu3DMotionCreate(DataRead(dir | inst_ArcherivalFile[character][0].file), 0x1D);
            player->motion[4] = Hu3DMotionCreate(DataRead(dir | inst_ArcherivalFile[character][3].file), 0x1D);
            player->time = 0;
        } else {
            player->model = ModelRead(inst_ArcherivalTargetFile[character].file | 0x270000, 0x69D);
            player->rot.x = player->rot.y = player->rot.z = 0.0f;
            Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
            Hu3DModelScaleSet(player->model, 0.8f, 0.8f, 0.8f);
        }
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Text that the tables of this overlay point to
const char inst_Str_c005_000_bmerge6[] = "c005_000-bmerge6";
const char inst_Str_Luigi1_migi_te1_1[] = "Luigi1-migi-te1_1";
const char inst_Str_c003_000_bmerge1_8[] = "c003_000-bmerge1_8";
const char inst_Str_C002_000b_bmerge16[] = "C002_000b-bmerge16";
const char inst_Str_c001_000_migi_te2_3[] = "c001_000-migi-te2_3";
const char inst_Str_migi_te3_2_1[] = "migi-te3_2_1";
const char inst_Str_Empty_2[] = "";

// Steers a player in the demo of Archerival.
void inst_ArcherivalControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    HmfModel *other;
    s32 i;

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
    } else if (gPlayers[playerNo].group == 0) {
        switch (obj->work[1]) {
            case 1:
                if (inst_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    player->time = 0;
                    obj->work[1] = 2;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 5, 0);
                } else if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f) {
                    switch (player->time) {
                        case 0:
                            player->time = 1;
                            Hu3DMotionShiftSet(player->model, player->motion[3], 0, 7, 1);
                            break;
                        case 1:
                            if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                                Hu3DMotionSet(player->model, player->motion[3]);
                                Hu3DMotionTimeSet(player->model, 0.0f);
                                if (inst_PadStickGet(playerNo, 0) > 0) {
                                    Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV,
                                                         HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
                                } else {
                                    Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                                }
                                player->time = 2;
                            }
                            break;
                    }
                } else if (player->time != 0) {
                    player->time = 0;
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 7, 1);
                }
                break;
            case 2:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
                    Hu3DModelHookSet(player->item[0], player->model, "item_hook");
                    obj->work[1] = 3;
                }
                break;
            case 3:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    obj->work[1] = 4;
                }
                break;
            case 4:
                if (inst_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    player->time = 0;
                    Hu3DMotionShiftSet(player->model, player->motion[2], 0, 5, 0);
                    obj->work[1] = 5;
                } else if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f) {
                    switch (player->time) {
                        case 0:
                            player->time = 1;
                            Hu3DMotionShiftSet(player->model, player->motion[4], 0, 7, 1);
                            break;
                        case 1:
                            if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                                Hu3DMotionSet(player->model, player->motion[4]);
                                Hu3DMotionTimeSet(player->model, 0.0f);
                                if (inst_PadStickGet(playerNo, 0) > 0) {
                                    Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV,
                                                         HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
                                } else {
                                    Hu3DMotionAttrChange(player->model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                                }
                                player->time = 2;
                            }
                            break;
                    }
                } else if (player->time != 0) {
                    player->time = 0;
                    Hu3DMotionShiftSet(player->model, player->motion[2], 0, 7, 1);
                }
                break;
            case 5:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_HOOK, 0);
                    obj->work[1] = 6;
                }
                break;
            case 6:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 20, 2);
                    obj->work[1] = 1;
                }
                break;
        }
    } else if (ABS(inst_PadStickGet(playerNo, 0)) > 10.0f) {
        if (inst_PadStickGet(playerNo, 0) > 0) {
            player->speed = model->pos.x + 3.0f;
            player->rot.y = 0.0f;
        } else {
            player->speed = model->pos.x - 3.0f;
            player->rot.y = 180.0f;
        }
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i != playerNo) {
                other = &HmfModelData[instPlayer[i]->model];
                if (ABS(player->speed - other->pos.x) < 45.0f) {
                    break;
                }
                if (player->speed < -250.0f || player->speed > -100.0f) {
                    break;
                }
            }
        }
        if (i >= MAX_PLAYERS) {
            model->pos.x = player->speed;
        }
    }
}

// Loads the players of the instructions of ToadBandstand.
void inst_ToadBandstandInit(void) {
    omObjData *obj;
    HookWork *work;
    InstPlayer *player;
    s32 character;
    s32 dir;
    s32 group;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        group = gPlayers[i].group;
        player->model = ModelRead(dir | CharFileNoTbl[character].model[0], 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        player->scale = 0.5f;
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->motion[0] = Hu3DMotionCreate(DataRead((group & 1) ? (dir | 0xA9) : (dir | 0xA6)), 0x1D);
        player->motion[1] = Hu3DMotionCreate(DataRead((group & 1) ? (dir | 0xAA) : (dir | 0xA7)), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
        player->item[0] = ModelRead((group & 1) ? ((group < 2) ? 0x28000C : 0x28000D) : 0x28000B, 0xA9D);
        obj = omAddObj(100, 0, 0, -1, inst_HookModel);
        obj->work[0] = 1;
        obj->data = HuMemAllocTag(sizeof(HookWork), OM_OBJ_TAG);
        memset(obj->data, 0, sizeof(HookWork));
        work = obj->data;
        work->model = player->item[0];
        work->parent = player->model;
        work->name = "item_hook";
        if (!(group & 1)) {
            player->item[1] = ModelRead((group < 2) ? 0x280006 : 0x280007, 0xA9D);
            Hu3DModelScaleSet(player->item[1], player->scale, player->scale, player->scale);
            player->item[2] = ModelRead(0x280008, 0xA9D);
            Hu3DModelScaleSet(player->item[2], player->scale, player->scale, player->scale);
            player->motion[2] = Hu3DMotionCreate(DataRead(0x280008), 0x1D);
            player->motion[3] = Hu3DMotionCreate(DataRead(0x280009), 0x1D);
            Hu3DMotionSet(player->item[2], player->motion[2]);
            Hu3DMotionAttrChange(player->item[2], 0, HU3D_MOTATTR_LOOP);
        }
        player->time = group;
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Puts the players of ToadBandstand in their bubbles.
void inst_ToadBandstandPlace(void) {
    s32 column;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group < 2) {
            column = gPlayers[i].group == 0;
            inst_PlayerPlace(i, 3, column * 60.0f - 100.0f, -50.0f, -80.0f);
        } else {
            inst_PlayerPlace(i, 4, (gPlayers[i].group - 2) * 60.0f + -50.0f, -50.0f, -80.0f);
        }
    }
}

// Steers a player in the demo of ToadBandstand.
void inst_ToadBandstandControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    if (!(player->time & 1)) {
        Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(player->item[2], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(player->item[1], model->pos.x, model->pos.y, model->pos.z + 50.0f);
        Hu3DModelPosSet(player->item[2], model->pos.x, model->pos.y, model->pos.z);
    }
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->model, player->rot.x, player->rot.y, player->rot.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave);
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
                if (inst_PadTrgGet(playerNo, A_BUTTON) != 0) {
                    obj->work[1] = 2;
                    Hu3DMotionShiftSet(player->model, player->motion[1], 0, 10, 0);
                    if (!(player->time & 1)) {
                        Hu3DMotionShiftSet(player->item[2], player->motion[3], 0, 8, 0);
                    }
                }
                break;
            case 2:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 3;
                }
                break;
            case 3:
                if (Hu3DMotionTimeGet(player->model) >= Hu3DModelMotionMaxTimeGet(player->model)) {
                    Hu3DMotionShiftSet(player->model, player->motion[0], 0, 10, 2);
                    if (!(player->time & 1)) {
                        Hu3DMotionShiftSet(player->item[2], player->motion[2], 0, 10, 2);
                    }
                    obj->work[1] = 4;
                }
                break;
            case 4:
                if (Hu3DMotionShiftTimeGet(player->model) == -1.0f) {
                    obj->work[1] = 1;
                }
                break;
        }
    }
}

// Loads the players of the instructions of BobsledRun.
void inst_BobsledRunInit(void) {
    s32 members[2];
    omObjData *obj;
    InstPlayer *player;
    s32 character;
    s32 dir;
    s32 group;
    s32 count;
    s32 i;

    for (group = 0; group < 2; group++) {
        for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
            if (gPlayers[i].group == group) {
                members[count++] = i;
            }
        }
        player = instPlayer[group];
        player->model = ModelRead(group | 0x290000, 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelRotSet(player->model, 0.0f, -90.0f, 0.0f);
        Hu3DModelScaleSet(player->model, 0.3f, 0.3f, 0.3f);
        for (i = 0; i < 2; i++) {
            character = gPlayers[members[i]].character;
            dir = CharFileNoTbl[character].motionDir;
            player->item[i] = ModelRead3(dir | CharFileNoTbl[character].model[0], 0xA9D);
            Hu3DModelScaleSet(player->item[i], 0.3f, 0.3f, 0.3f);
            player->item[i + 2] = ModelRead3((character + 0x17) | 0x290000, 0xA9D);
            Hu3DModelScaleSet(player->item[i + 2], 0.3f, 0.3f, 0.3f);
            player->motion[i] = Hu3DMotionCreate(DataRead(dir | 0x3B), 0x1D);
            player->motion[i + 2] = Hu3DMotionCreate(DataRead(dir | 0x3C), 0x1D);
            player->motion[i + 4] = Hu3DMotionCreate(DataRead(dir | 0x3A), 0x1D);
            player->motion[i + 6] = Hu3DMotionCreate(DataRead(inst_BobsledRunMotionFile[character] | 0x290000), 0x1D);
            Hu3DMotionSet(player->item[i], player->motion[i]);
            Hu3DMotionAttrChange(player->item[i], 0, HU3D_MOTATTR_LOOP);
            player->time = members[0];
            player->bowlTime = members[1];
            player->idleTime = 0;
            player->speed = 0.0f;
        }
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = group;
        obj->work[1] = 0;
    }
}

// Puts the players of BobsledRun in their bubbles.
void inst_BobsledRunPlace(void) {
    inst_PlayerPlace(0, 3, -80.0f, -50.0f, -80.0f);
    inst_PlayerPlace(1, 4, -50.0f, -50.0f, -80.0f);
}

// Steers a player in the demo of BobsledRun.
void inst_BobsledRunControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    s16 stick;

    if (player->speed == 0.0f) {
        player->speed = 1.0f;
        Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, 0);
    }
    Hu3DModelPosSet(player->item[0], sindf(model->rot.y) * -5.0f + model->pos.x, model->pos.y, cosdf(model->rot.y) * 25.0f + model->pos.z);
    Hu3DModelPosSet(player->item[1], sindf(model->rot.y) * -40.0f + model->pos.x, model->pos.y, cosdf(model->rot.y) * -35.0f + model->pos.z);
    Hu3DModelPosSet(player->item[2], sindf(model->rot.y) * -5.0f + model->pos.x, model->pos.y, cosdf(model->rot.y) * 25.0f + model->pos.z);
    Hu3DModelPosSet(player->item[3], sindf(model->rot.y) * -40.0f + model->pos.x, model->pos.y, cosdf(model->rot.y) * -35.0f + model->pos.z);
    Hu3DModelRotSet(player->item[0], model->rot.x, model->rot.y, model->rot.z);
    Hu3DModelRotSet(player->item[1], model->rot.x, model->rot.y, model->rot.z);
    Hu3DModelRotSet(player->item[2], model->rot.x, model->rot.y, model->rot.z);
    Hu3DModelRotSet(player->item[3], model->rot.x, model->rot.y, model->rot.z);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave);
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
                if (Hu3DMotionTimeGet(player->item[0]) >= Hu3DModelMotionMaxTimeGet(player->item[0])) {
                    obj->work[1] = 1;
                }
                break;
            case 3:
                if (Hu3DMotionShiftTimeGet(player->item[0]) == -1.0f) {
                    obj->work[1] = 4;
                }
                break;
            case 4:
                if (Hu3DMotionTimeGet(player->item[0]) >= Hu3DModelMotionMaxTimeGet(player->item[0])) {
                    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(player->item[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(player->item[2], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(player->item[3], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionSet(player->item[2], player->motion[6]);
                    Hu3DMotionAttrChange(player->item[2], 0, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSet(player->item[3], player->motion[7]);
                    Hu3DMotionAttrChange(player->item[3], 0, HU3D_MOTATTR_LOOP);
                    obj->work[1] = 5;
                }
                break;
            case 5:
                stick = inst_PadStickGet(player->time, 0);
                stick += inst_PadStickGet(player->bowlTime, 0);
                player->stick = stick / 2;
                if (player->stick > 10.0f) {
                    model->rot.y += 3.0f;
                    if (model->rot.y > -70.0f) {
                        model->rot.y = -70.0f;
                    }
                }
                if (player->stick < -10.0f) {
                    model->rot.y -= 3.0f;
                    if (model->rot.y < -110.0f) {
                        model->rot.y = -110.0f;
                    }
                }
                Hu3DModelRotSet(player->item[0], model->rot.x, model->rot.y, model->rot.z);
                Hu3DModelRotSet(player->item[1], model->rot.x, model->rot.y, model->rot.z);
                break;
        }
        if ((inst_PadTrgGet(player->time, A_BUTTON) != 0 || inst_PadTrgGet(player->bowlTime, A_BUTTON) != 0) && obj->work[1] != 3 && obj->work[1] != 4 && obj->work[1] != 5) {
            if (player->idleTime > 20) {
                obj->work[1] = 3;
                Hu3DMotionShiftSet(player->item[0], player->motion[4], 0, 3, 0);
                Hu3DMotionShiftSet(player->item[1], player->motion[5], 0, 3, 0);
            } else if (obj->work[1] == 1) {
                obj->work[1] = 2;
                Hu3DMotionShiftSet(player->item[0], player->motion[2], 0, 3, 0);
                Hu3DMotionShiftSet(player->item[1], player->motion[3], 0, 3, 0);
            }
            player->idleTime++;
        }
    }
}

// Loads the players of the instructions of HandcarHavoc.
void inst_HandcarHavocInit(void) {
    s32 members[2];
    omObjData *obj;
    InstPlayer *player;
    s32 character;
    s32 dir;
    s32 group;
    s32 count;
    s32 i;

    for (group = 0; group < 2; group++) {
        for (i = 0, count = 0; i < MAX_PLAYERS; i++) {
            if (gPlayers[i].group == group) {
                members[count++] = i;
            }
        }
        player = instPlayer[group];
        player->model = ModelRead(0x2A0002, 0xA9D);
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelRotSet(player->model, 0.0f, 90.0f, 0.0f);
        player->scale = 0.3f;
        Hu3DModelScaleSet(player->model, 0.3f, 0.3f, 0.3f);
        player->item[0] = ModelRead3(0x2A0001, 0xA9D);
        Hu3DModelScaleSet(player->item[0], player->scale, player->scale, player->scale);
        Hu3DMotionAttrChange(player->item[0], 0, HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(player->item[0], 0.0f);
        Hu3DMotionTimeSet(player->item[0], 0.0f);
        for (i = 0; i < 2; i++) {
            character = gPlayers[members[i]].character;
            dir = CharFileNoTbl[character].motionDir;
            player->item[i + 3] = ModelRead3(dir | CharFileNoTbl[character].model[0], 0xA9D);
            Hu3DModelScaleSet(player->item[i + 3], player->scale, player->scale, player->scale);
            player->motion[i] = Hu3DMotionCreate(DataRead(dir | 0x15), 0x1D);
            Hu3DMotionSet(player->item[i + 3], player->motion[i]);
            Hu3DMotionAttrChange(player->item[i + 3], 0, HU3D_MOTATTR_PAUSE);
            Hu3DMotionSpeedSet(player->item[i + 3], 0.0f);
            if (i == 0) {
                player->speed = Hu3DModelMotionMaxTimeGet(player->item[3]);
                Hu3DMotionTimeSet(player->item[3], player->speed);
            } else {
                player->baseY = 0.0f;
                Hu3DMotionTimeSet(player->item[i + 3], player->baseY);
            }

            player->baseZ = 0.0f;
            player->time = members[0];
            player->bowlTime = members[1];
            player->idleTime = 1;
        }
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = group;
        obj->work[1] = 0;
    }
}

// Puts the players of HandcarHavoc in their bubbles.
void inst_HandcarHavocPlace(void) {
    inst_PlayerPlace(0, 3, -70.0f, -50.0f, -80.0f);
    inst_PlayerPlace(1, 4, -40.0f, -50.0f, -80.0f);
}

// Steers a player in the demo of HandcarHavoc.
void inst_HandcarHavocControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;
    s16 stick;
    f32 angle;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(player->item[3], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(player->item[4], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z);
    Hu3DModelPosSet(player->item[3], sindf(model->rot.y) * 50.0f + model->pos.x, model->pos.y + 45.0f, cosdf(model->rot.y) * 50.0f + model->pos.z);
    Hu3DModelRotSet(player->item[3], 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(player->item[4], sindf(model->rot.y + 180.0f) * 50.0f + model->pos.x, model->pos.y + 45.0f, cosdf(model->rot.y + 180.0f) * 50.0f + model->pos.z);
    HuMtxRotXYZF(HmfModelData[player->item[0]].mtx, 0.0f, model->rot.y, 0.0f);
    HuMtxRotXYZF(HmfModelData[player->item[3]].mtx, 0.0f, model->rot.y, 0.0f);
    HuMtxRotXYZF(HmfModelData[player->item[4]].mtx, 0.0f, model->rot.y, 0.0f);
    if (obj->work[1] == 12) {
        Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
    } else if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else if (instDemoState == INST_DEMO_LEAVE) {
        obj->work[1] = 12;
        leaveObj = omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave);
        leaveObj->work[0] = playerNo;
        leaveObj->work[1] = 0;
        player->pos.x = model->pos.x;
        player->pos.y = model->pos.y;
        player->pos.z = model->pos.z;
        player->rot.x = model->rot.x;
        player->rot.y = model->rot.y;
        player->rot.z = model->rot.z;
    } else {
        stick = inst_PadStickGet(player->time, 0);
        stick += inst_PadStickGet(player->bowlTime, 0);
        player->stick = stick / 2;
        angle = player->stick / 50.0f * -15.0f;
        Hu3DModelRotSet(player->item[0], angle, 0.0f, 0.0f);
        Hu3DModelRotSet(player->item[3], angle, 180.0f, 0.0f);
        Hu3DModelRotSet(player->item[4], angle, 0.0f, 0.0f);
        Hu3DModelPosSet(player->item[3], sindf(model->rot.y) * 50.0f + model->pos.x, cosdf(angle) * 45.0f + model->pos.y, model->pos.z - sindf(angle) * 45.0f + cosdf(model->rot.y) * 50.0f);
        Hu3DModelPosSet(player->item[4], sindf(model->rot.y + 180.0f) * 50.0f + model->pos.x, cosdf(angle) * 45.0f + model->pos.y, model->pos.z - sindf(angle) * 45.0f + cosdf(model->rot.y + 180.0f) * 50.0f);
        if (inst_PadTrgGet(player->time, A_BUTTON) != 0 || inst_PadTrgGet(player->bowlTime, A_BUTTON) != 0) {
            player->baseZ += 0.3f;
            if (player->baseZ > 5.0f) {
                player->baseZ = 5.0f;
            }
        }
        if (player->idleTime != 0) {
            player->speed -= player->baseZ;
            player->baseY += player->baseZ;
            if (player->speed <= 0.0f) {
                player->idleTime = 0;
                player->speed = 0.0f;
                player->baseY = Hu3DModelMotionMaxTimeGet(player->item[4]);
            }
        } else {
            player->speed += player->baseZ;
            player->baseY -= player->baseZ;
            if (player->speed >= Hu3DModelMotionMaxTimeGet(player->item[3])) {
                player->idleTime = 1;
                player->speed = Hu3DModelMotionMaxTimeGet(player->item[3]);
                player->baseY = 0.0f;
            }
        }
        Hu3DMotionTimeSet(player->item[3], player->speed);
        Hu3DMotionTimeSet(player->item[4], player->baseY);
        Hu3DMotionTimeSet(player->item[0], player->baseY);
        player->baseZ -= 0.06f;
        if (player->baseZ < 0.0f) {
            player->baseZ = 0.0f;
        }
    }
}

// Loads the players of the instructions of FaceLift.
void inst_FaceLiftInit(void) {
    omObjData *obj;
    InstPlayer *player;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = instPlayer[i];
        player->sprite = InitEspriteSlot(espFileLoad((gPlayers[i].character + 0x36) | 0x310000), 0, 1);
        espAttrSet(player->sprite, 0x4000);
        espPosSet(player->sprite, -100, -100);
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->work[2] = 0;
    }
}

// Steers a player in the demo of FaceLift.
void inst_FaceLiftControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];

    if (obj->work[1] == 0) {
        if (instDemoState != 0) {
            obj->work[1] = 1;
        }
    } else {
        if (instDemoState == INST_DEMO_LEAVE) {
            omAddObj(10, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].leave)->work[0] = playerNo;
            omDelObj(obj);
            return;
        }
        if (inst_PadBtnGet(playerNo, A_BUTTON) == 0 && obj->work[1] == 2) {
            obj->work[1] = 1;
            espAnimFrameSet(player->sprite, 0, 0);
            espAnimTypeSet(player->sprite, 1);
        }
        if (inst_PadTrgGet(playerNo, A_BUTTON) != 0 && obj->work[1] == 1) {
            obj->work[1] = 2;
            espAnimFrameSet(player->sprite, 1, 0);
            espAnimTypeSet(player->sprite, 1);
        }
    }
}

// Loads the players of the instructions of CrazyCutters.
void inst_CrazyCuttersInit(void) {
    omObjData *obj;
    InstPlayer *player;
    void *data;
    s32 character;
    s32 dir;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        character = gPlayers[i].character;
        dir = CharFileNoTbl[character].motionDir;
        player = instPlayer[i];
        player->model = ModelRead3(dir | CharFileNoTbl[character].model[0], 0xA9D);
        player->scale = 0.5f;
        Hu3DModelPosSet(player->model, 0.0f, -1000.0f, 0.0f);
        Hu3DModelScaleSet(player->model, player->scale, player->scale, player->scale);
        player->motion[0] = Hu3DMotionCreate(DataRead(dir | inst_CrazyCuttersMotionFile[character]), 0x1D);
        Hu3DMotionSet(player->model, player->motion[0]);
        Hu3DMotionAttrChange(player->model, 0, HU3D_MOTATTR_LOOP);
        player->item[0] = ModelRead3(0x33001E, 0xA8D);
        Hu3DModelScaleSet(player->item[0], player->scale, player->scale, player->scale);
        data = DataRead(0x330002);
        player->time = HmfAnimCreate(HmfModelData[player->item[0]].hmf, data, 0, "16mt000_DEF");
        Hu3DModelRemakeStatic(player->item[0]);
        Hu3DModelDynamicFree(player->item[0]);
        HuMemMemoryFreePerm(data);
        obj = omAddObj(32000, 0, 0, -1, inst_DemoGameTbl[inst_DemoGameNo].control);
        obj->work[0] = i;
        obj->work[1] = 0;
    }
}

// Steers a player in the demo of CrazyCutters.
void inst_CrazyCuttersControl(omObjData *obj) {
    s32 playerNo = obj->work[0];
    InstPlayer *player = instPlayer[playerNo];
    InstGame *game = &inst_DemoGameTbl[inst_DemoGameNo];
    HmfModel *model = &HmfModelData[player->model];
    omObjData *leaveObj;

    Hu3DModelAttrChange(player->item[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(player->item[0], model->pos.x, model->pos.y, model->pos.z + 10.0f);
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
    }
}

// Puts the players in their bubbles.
void inst_DemoPlace(void) {
    inst_GamePlace();
}

// All players stand.
void inst_DemoIdle(void) {
    inst_PlayersIdle();
}

// All players play motion 10.
void inst_DemoWin(void) {
    inst_PlayersWin();
}

// Loads the players of the minigame.
void inst_DemoSetup(void) {
    inst_DemoGameNo = inst_DemoGameNoNext;
    inst_GameInit();
}
