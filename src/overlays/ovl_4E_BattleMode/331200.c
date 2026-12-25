/*
 * Battle Mode: the roulette and the list that pick the next minigame (games that were played lately are left out),
 * random numbers, the camera, the hand cursor and the models of the scene.
 */
#include "common.h"
#include "game/mgmode.h"
#include "types.h"
#include "game/board.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/mgno.h"

typedef struct ItemSlotEntry {
    /* 0x00 */ s16 obj;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
} ItemSlotEntry;

typedef struct FrameWork {
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 count;
    /* 0x04 */ char unk_04[0x28];
} FrameWork;

typedef struct CameraPose {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
} CameraPose;

typedef struct WindowRect {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
} WindowRect;

typedef struct CameraKey {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ Vec center;
    /* 0x10 */ Vec rot;
    /* 0x1C */ Vec pos;
    /* 0x28 */ f32 dist;
} CameraKey;

extern s32 battleMode_RandSeed; // seed of the random numbers
extern s16 battleMode_LotBgGroup; // picture behind the list
extern u16 battleMode_CursorX; // x of the cursor
extern u16 battleMode_CursorY; // y of the cursor
extern s16 battleMode_CursorPlaceNo; // place of the cursor
extern s16 (*battleMode_CursorPlaces)[2];
extern s16 battleMode_CursorSpeed; // frames of a move of the cursor
extern u32 battleMode_TickSoundFrame; // frame of the last tick
extern ItemSlotEntry battleMode_LotSlots[6]; // windows of the lot
extern omObjData *battleMode_LotObj; // object of the lot
extern s16 battleMode_LotBgAnim; // picture behind the list
extern s16 battleMode_LotCursorAnim; // cursor of the list
extern s16 battleMode_LotCursorGroup; // cursor of the list
extern u8 battleMode_LotCount; // number of games in the lot
extern u8 battleMode_LotBgY[]; // y of the picture behind the list, by the number of games
extern s16 battleMode_LotCursorY[]; // y of the cursor, by the number of games
extern s8 battleMode_LotCursorMove[][2]; // how the cursor moves when a game is chosen: until which frame, and how far
extern s16 battleMode_ControlPort; // controller that chooses
extern s16 battleMode_CursorDispF; // is the hand cursor shown
extern s16 battleMode_CursorSpr; // the cursor
extern s16 battleMode_Models[]; // models of the room
extern s16 battleMode_Motions[]; // their motions
extern s8 battleModeHis[8][5]; // minigames that came up last, by minigame type
// last five minigames of each type
extern s8 battleModeHisPos[8]; // next entry of battleModeHis to write
extern CameraPose *battleMode_ViewWork; // places of the camera in use
extern Vec battleMode_CameraRot; // direction of the camera
extern f32 battleMode_CameraFov; // field of view
extern s8 battleMode_LotGames[]; // games in the lot
extern s8 battleMode_LotType; // type of the lot
extern WindowRect *battleMode_LotRectTbl[]; // windows by the number of games
extern s16 battleMode_TypePoolCount[]; // number of games of each type that can be played
extern s16 battleMode_PoolCount; // number of games that can be played
extern s16 battleMode_TypePool[][72]; // games of each type that can be played
extern s16 battleMode_TypeLocked[][72]; // games of each type that can't be played yet
extern s16 battleMode_LockedCount; // number of games that can't be played yet
extern s16 battleMode_TypeLockedCount[]; // games of each type that can't be played yet
extern s16 battleMode_TypeTotal[]; // all games of each type
extern s32 battleMode_TypeFirstGame[5]; // first minigame of each type
extern u8 battleMode_LotCountTbl[]; // games in the lot, by type
extern WindowRect battleMode_LotRects2[]; // windows for two games
extern WindowRect battleMode_LotRects3[]; // windows for three games
extern WindowRect battleMode_LotRects5[]; // windows for five games

s32 battleMode_RandNext(u32 seed);
s16 battleMode_LotBgGet(void);
void battleMode_CursorTableSet(s16 (*points)[2]);
void battleMode_ModelPoseSet(ModelPose *, s16, s16);
void battleMode_CursorFade(void);
void battleMode_CameraMoveTo(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work));
void battleMode_CameraSet(s16 index);
void battleMode_ScreenToWorld(s16 index, f32 depth, Vec2f *screen, Vec *out);
void battleMode_WorldToScreen(s16 camera, Vec *pos, Vec *out);
void battleMode_MenuMain(omObjData *obj);
void battleMode_GamesCount(void);
void battleMode_LotMain(omObjData *obj);
void battleMode_LotKill(void);
void battleMode_LotCursorCreate(void);

// Next value of the random numbers of this scene.
s32 battleMode_RandNext(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= osGetCount();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Takes the next random number.
void battleMode_RandStep(void) {
    battleMode_RandSeed = battleMode_RandNext(battleMode_RandSeed);
}

// Random number below max.
u32 battleMode_RandMax(u32 max) {
    s32 seed;

    seed = battleMode_RandNext(battleMode_RandSeed);
    battleMode_RandSeed = seed;
    return seed % max;
}

// Sound of the turning names, at most every four frames.
void battleMode_TickSoundPlay(void) {
    if (nnRetraceCount >= (battleMode_TickSoundFrame + 4)) {
        HuAudFXPlay(0x324);
        battleMode_TickSoundFrame = nnRetraceCount;
    }
}

// Draws the minigame by lot.
void battleMode_LotMain(omObjData *obj) {
    ItemSlotEntry *slot;
    s32 i;
    s16 y;

    switch (obj->work[0]) {
        case 0:
            obj->trans.y += 16.0f;
            for (i = 0; i < battleMode_LotCount; i++) {
                slot = &battleMode_LotSlots[i];
                HuWinPosSet(slot->obj, slot->x + slot->w / 2, (s32)obj->trans.y + slot->y + slot->h / 2);
            }
            y = battleMode_LotBgY[battleMode_LotCount];
            SprPosSet(battleMode_LotBgGroup, 0, 0xA0, y + ((s32)obj->trans.y + battleMode_LotSlots[0].y));
            if (obj->trans.y >= 218.0f) {
                battleMode_TickSoundPlay();
                obj->work[0] = 1;
                obj->scale.x = 1.0f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->work[1] = 0;
                obj->work[2] = MBRand(battleMode_LotCount);
                obj->work[3] = 0;
                battleMode_LotCursorCreate();
            }
            break;
        case 1:
            obj->scale.z += obj->scale.x;
            if (obj->scale.z >= 1.0f) {
                if (obj->work[3] != 0 && obj->scale.x <= 0.08f) {
                    obj->work[3]--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->work[1]++;
                    obj->work[1] %= battleMode_LotCount;
                } else {
                    obj->work[1]--;
                    if (obj->work[1] >= 0x80) {
                        obj->work[1] = battleMode_LotCount - 1;
                    }
                }
                battleMode_TickSoundPlay();
            }
            for (i = 0; i < battleMode_LotCount; i++) {
                slot = &battleMode_LotSlots[i];
                if (i == obj->work[1]) {
                    HuWinBGColSet(slot->obj, 0, 200, 0);
                    HuWinBGTPLvlSet(slot->obj, 0x100);
                    HuWinPriSet(slot->obj, 9000);
                } else {
                    HuWinBGColSet(slot->obj, 0x40, 0x40, 0x80);
                    HuWinBGTPLvlSet(slot->obj, 0);
                    HuWinPriSet(slot->obj, 10000);
                }
            }
            if (obj->work[1] == obj->work[2] || obj->scale.x < 1.0f) {
                obj->scale.x -= 0.02;
            }
            if (obj->scale.x <= 0.08f) {
                obj->scale.x = 0.08f;
                if (obj->work[1] == obj->work[2] && obj->work[3] == 0 && obj->scale.z + obj->scale.x >= 1.0f) {
                    if ((rand8() & 0xF) != 0 || obj->scale.y == 1.0f || obj->work[1] == 0) {
                        HuAudFXPlay(0x325);
                        obj->work[0] = 2;
                        obj->work[3] = 60;
                        HuWinSizeIgnoreBreaks();
                        HuWinMesClear(battleMode_LotSlots[obj->work[1]].obj);
                        HuWinMesSet(battleMode_LotSlots[obj->work[1]].obj, battleMode_LotGames[obj->work[1]] + 0x3D8, -2, 4);
                        switch (battleMode_LotGames[obj->work[1]]) {
                            case MG_UNUSED_24 + 1:
                            case MG_MAGNET_CARTA + 1:
                            case MG_UNUSED_55 + 1:
                                HuWinMesColSet(battleMode_LotSlots[obj->work[1]].obj, 4);
                                break;
                            default:
                                HuWinMesColSet(battleMode_LotSlots[obj->work[1]].obj, 1);
                                break;
                        }
                        HuWinMesPalFirstSet(battleMode_LotSlots[obj->work[1]].obj, 0xA0, 0xA0, 0xA0);
                        HuWinBGColSet(battleMode_LotSlots[obj->work[1]].obj, 0xFE, 0xFF, 0xD0);
                        HuWinMesSpeedSet(battleMode_LotSlots[obj->work[1]].obj, 0);
                    } else {
                        obj->scale.y = 1.0f;
                        obj->work[2]--;
                        if (obj->work[2] >= 0x80) {
                            obj->work[2] = battleMode_LotCount - 1;
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->work[3] != 0) {
                obj->work[3]--;
            } else {
                battleModeHis[battleMode_LotType][battleModeHisPos[battleMode_LotType]] = battleMode_LotGames[obj->work[2]];
                battleModeHisPos[battleMode_LotType]++;
                battleModeHisPos[battleMode_LotType] %= battleMode_LotCount;
                GWMgNoSet(battleMode_LotGames[obj->work[2]]);
                battleMode_LotKill();
            }
            obj->rot.z += 1.0f;
            if (obj->rot.z >= 13.0f) {
                obj->rot.z -= 13.0f;
            }
            break;
    }
    if (battleMode_LotCursorGroup != -1) {
        for (i = 0; !(obj->rot.z < *battleMode_LotCursorMove[i]); i++) {
        }
        y = battleMode_LotCursorY[battleMode_LotCount];
        SprPosSet(battleMode_LotCursorGroup, 0, battleMode_LotCursorMove[i][1] + 0x32, y + obj->work[1] * 0x14);
    }
}

// Forgets the games that were played.
void battleMode_HistoryClear(void) {
    s32 type;
    s32 i;

    for (type = MG_TYPE_4P; type < 8; type++) {
        for (i = 0; i < 5; i++) {
            battleModeHis[type][i] = -1;
        }
        battleModeHisPos[type] = 0;
    }
}

// Clears the windows of the lot.
void battleMode_LotInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(battleMode_LotSlots); i++) {
        battleMode_LotSlots[i].obj = -1;
    }

    battleMode_LotObj = NULL;
    battleMode_LotBgAnim = -1;
    battleMode_LotBgGroup = -1;
    battleMode_LotCursorAnim = -1;
    battleMode_LotCursorGroup = -1;
}

// Removes the windows of the lot.
void battleMode_LotKill(void) {
    ItemSlotEntry *entry;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(battleMode_LotSlots); i++) {
        entry = &battleMode_LotSlots[i];
        if (entry->obj != -1) {
            HuWinKill(entry->obj);
            entry->obj = -1;
        }
    }

    if (battleMode_LotObj != NULL) {
        omDelObj(battleMode_LotObj);
        battleMode_LotObj = NULL;
    }

    if (battleMode_LotBgGroup != -1) {
        SprKill(battleMode_LotBgGroup);
        battleMode_LotBgGroup = -1;
    }

    if (battleMode_LotBgAnim != -1) {
        SprAnimKill(battleMode_LotBgAnim);
        battleMode_LotBgAnim = -1;
    }

    if (battleMode_LotCursorGroup != -1) {
        SprKill(battleMode_LotCursorGroup);
        battleMode_LotCursorGroup = -1;
    }

    if (battleMode_LotCursorAnim != -1) {
        SprAnimKill(battleMode_LotCursorAnim);
        battleMode_LotCursorAnim = -1;
    }
}

// Creates the picture behind the list.
void battleMode_LotBgCreate(s32 useAltColor) {
    void *data;

    if (battleMode_LotBgGroup == -1) {
        battleMode_LotBgGroup = SprCreate(1, 5);
        data = DataRead(0xA0165);
        battleMode_LotBgAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(battleMode_LotBgGroup, 0, battleMode_LotBgAnim, 0);
        SprPrioSet(battleMode_LotBgGroup, 0, 0x3000);
        SprAttrSet(battleMode_LotBgGroup, 0, HUSPR_ATTR_XLU);
        SprPosSet(battleMode_LotBgGroup, 0, 160, battleMode_LotBgY[battleMode_LotCount] + battleMode_LotSlots[0].y);
        if (useAltColor != 0 && !(rand8() & 1)) {
            HuSprColorSet(battleMode_LotBgGroup, 0, 0xAD, 0x71, 0xFE);
        } else {
            HuSprColorSet(battleMode_LotBgGroup, 0, 0x35, 0x9D, 0xE6);
        }
    }
}

// Creates the cursor of the list.
void battleMode_LotCursorCreate(void) {
    void *data;

    if (battleMode_LotCursorGroup == -1) {
        battleMode_LotCursorGroup = SprCreate(1, 5);
        data = DataRead(0xA001B);
        battleMode_LotCursorAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(battleMode_LotCursorGroup, 0, battleMode_LotCursorAnim, 0);
        SprPrioSet(battleMode_LotCursorGroup, 0, 1);
        SprAttrSet(battleMode_LotCursorGroup, 0, HUSPR_ATTR_XLU);
        SprPosSet(battleMode_LotCursorGroup, 0, 50, battleMode_LotCursorY[battleMode_LotCount]);
    }
}

// Shows the names of games of one kind.
void battleMode_LotCreate(u32 group) {
    u32 type;
    WindowRect *rects;
    s16 *pool;
    s16 *next;
    s32 first;
    s32 second;
    ItemSlotEntry *slot;
    omObjData *obj;
    s16 total;
    s16 count;
    s32 id;
    s32 tries;
    s32 i;
    s32 j;

    type = (group < 9) ? group : 0;
    battleMode_LotType = type;
    battleMode_GamesCount();
    total = battleMode_TypePoolCount[type];
    battleMode_LotCount = battleMode_LotCountTbl[type];
    if (type == MG_TYPE_4P) {
        if (battleMode_LotCount > total) {
            battleMode_LotCount = 3;
        }
    } else if (type == MG_TYPE_BOARD_DUEL) {
        if (battleMode_LotCount > total) {
            battleMode_LotCount = 2;
        }
    }
    switch (battleMode_LotCount) {
        case 2:
            rects = battleMode_LotRects2;
            break;
        case 3:
            rects = battleMode_LotRects3;
            break;
        case 6:
        default:
            rects = battleMode_LotRects5;
            break;
    }
    pool = HuMemMemoryAllocPerm(128 * sizeof(s16));
    next = pool;
    for (i = 0; i < 128; i++) {
        *next++ = -1;
    }
    count = 0;
    next = pool;
    for (i = 0; i < total; i++) {
        id = battleMode_TypePool[type][i];
        if (total > battleMode_LotCount) {
            for (j = 0; j < battleMode_LotCount; j++) {
                if (id == battleModeHis[type][j]) {
                    break;
                }
            }
            if (j < battleMode_LotCount) {
                continue;
            }
        }
        *next++ = id;
        count++;
    }
    for (j = 0; count < battleMode_LotCount && j < battleMode_LotCount; j++) {
        id = battleModeHis[type][j];
        if (id >= 0) {
            for (i = 0; i < count; i++) {
                if (pool[i] == id) {
                    break;
                }
            }
            if (i >= count) {
                *next++ = id;
                count++;
            }
        }
    }
    for (tries = 8000; tries != 0; tries--) {
        first = battleMode_RandMax(count);
        id = pool[first];
        second = battleMode_RandMax(count);
        pool[first] = pool[second];
        pool[second] = id;
    }
    for (i = 0; i < battleMode_LotCount; i++) {
        slot = &battleMode_LotSlots[i];
        slot->x = rects[i].x;
        slot->y = rects[i].y;
        slot->w = rects[i].w;
        slot->h = rects[i].h;
        slot->obj = HuWinCreate(slot->x + slot->w / 2, slot->y + slot->h / 2, slot->w, slot->h, 0, WIN_CREATE_FREE);
        HuWinPriSet(slot->obj, 9000);
        HuWinStub(slot->obj);
        HuWinCenterPointSet(slot->obj, slot->w / 2, slot->h / 2);
        HuWinBGTPLvlSet(slot->obj, 0);
        battleMode_LotGames[i] = pool[i];
        HuWinSizeIgnoreBreaks();
        HuWinMesSet(slot->obj, battleMode_LotGames[i] + 0x3D8, -2, 4);
        HuWinMesColSet(slot->obj, mbMgColorTbl[battleMode_LotGames[i]]);
        HuWinMesSpeedSet(slot->obj, 0);
    }
    HuMemMemoryFreePerm(pool);
    obj = omAddObj(-0x8000, 0, 0, -1, battleMode_LotMain);
    battleMode_LotObj = obj;
    obj->work[0] = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    battleMode_LotBgCreate(1);
}

// Starts to draw.
void battleMode_LotStart(void) {
    battleMode_LotObj->work[0] = 0;
}

// Sprite group of the picture behind the list; -1 when the choice is over.
s16 battleMode_LotBgGet(void) {
    return battleMode_LotBgGroup;
}

// Shows the names of games to choose from.
void battleMode_MenuCreate(void) {
    WindowRect *rects;
    ItemSlotEntry *slot;
    omObjData *obj;
    s16 count;
    s32 i;

    battleMode_LotType = MG_TYPE_BOARD_DUEL;
    battleMode_GamesCount();
    count = battleMode_TypePoolCount[battleMode_LotType];
    if (battleMode_TypePoolCount[battleMode_LotType] > 6) {
        count = 6;
    }
    battleMode_LotCount = count;
    rects = battleMode_LotRectTbl[battleMode_LotCount];
    for (i = 0; i < battleMode_LotCount; i++) {
        slot = &battleMode_LotSlots[i];
        slot->x = rects[i].x;
        slot->y = rects[i].y;
        slot->w = rects[i].w;
        slot->h = rects[i].h;
        slot->obj = HuWinCreate(slot->x + slot->w / 2, slot->y + slot->h / 2, slot->w, slot->h, 0, WIN_CREATE_FREE);
        HuWinPriSet(slot->obj, 9000);
        HuWinStub(slot->obj);
        HuWinCenterPointSet(slot->obj, slot->w / 2, slot->h / 2);
        HuWinBGTPLvlSet(slot->obj, 0);
        battleMode_LotGames[i] = battleMode_TypePool[battleMode_LotType][i];
        HuWinSizeIgnoreBreaks();
        HuWinMesSet(slot->obj, battleMode_LotGames[i] + 0x3D8, -2, 4);
        HuWinMesColSet(slot->obj, mbMgColorTbl[battleMode_LotGames[i]]);
        HuWinMesSpeedSet(slot->obj, 0);
    }
    obj = omAddObj(-0x8000, 0, 0, -1, battleMode_MenuMain);
    battleMode_LotObj = obj;
    obj->work[0] = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    battleMode_LotBgCreate(0);
}

// Lets the player choose a game from the list.
void battleMode_MenuMain(omObjData *obj) {
    ItemSlotEntry *slot;
    s32 i;
    s16 y;
    s16 stickX;
    s16 stickY;

    switch (obj->work[0]) {
        case 0:
            obj->trans.y += 16.0f;
            for (i = 0; i < battleMode_LotCount; i++) {
                slot = &battleMode_LotSlots[i];
                HuWinPosSet(slot->obj, slot->x + slot->w / 2, (s32)obj->trans.y + slot->y + slot->h / 2);
            }
            y = battleMode_LotBgY[battleMode_LotCount];
            SprPosSet(battleMode_LotBgGroup, 0, 0xA0, y + ((s32)obj->trans.y + battleMode_LotSlots[0].y));
            if (obj->trans.y >= 218.0f) {
                battleMode_TickSoundPlay();
                obj->work[0] = 1;
                obj->scale.x = 1.0f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->work[1] = 0;
                obj->work[2] = 0;
                obj->work[3] = 0;
                battleMode_LotCursorCreate();
            }
            break;
        case 1:
            if (obj->work[2] == 0) {
                stickX = HuPadStkX[battleMode_ControlPort];
                stickY = HuPadStkY[battleMode_ControlPort];
            } else {
                obj->work[2]--;
                stickX = stickY = 0;
            }
            i = 0;
            if (ABS(stickX) > 30 || ABS(stickY) > 30) {
                obj->work[2] = 7;
                i++;
                if (stickX < 0 || stickY < 0) {
                    obj->work[1]++;
                    if (obj->work[1] >= battleMode_LotCount) {
                        obj->work[1] = 0;
                    }
                } else {
                    obj->work[1]--;
                    if (obj->work[1] >= 0x80) {
                        obj->work[1] = battleMode_LotCount - 1;
                    }
                }
            }
            if (i != 0) {
                battleMode_TickSoundPlay();
            }
            for (i = 0; i < battleMode_LotCount; i++) {
                slot = &battleMode_LotSlots[i];
                if (i == obj->work[1]) {
                    HuWinBGColSet(slot->obj, 0, 200, 0);
                    HuWinBGTPLvlSet(slot->obj, 0x100);
                    HuWinPriSet(slot->obj, 9000);
                } else {
                    HuWinBGColSet(slot->obj, 0x40, 0x40, 0x80);
                    HuWinBGTPLvlSet(slot->obj, 0);
                    HuWinPriSet(slot->obj, 10000);
                }
            }
            if (HuPadBtnDown[battleMode_ControlPort] & A_BUTTON) {
                HuAudFXPlay(0x325);
                obj->work[0] = 2;
                obj->work[3] = 60;
                HuWinSizeIgnoreBreaks();
                HuWinMesClear(battleMode_LotSlots[obj->work[1]].obj);
                HuWinMesSet(battleMode_LotSlots[obj->work[1]].obj, battleMode_LotGames[obj->work[1]] + 0x3D8, -2, 4);
                HuWinMesColSet(battleMode_LotSlots[obj->work[1]].obj, 1);
                HuWinMesPalFirstSet(battleMode_LotSlots[obj->work[1]].obj, 0xA0, 0xA0, 0xA0);
                HuWinBGColSet(battleMode_LotSlots[obj->work[1]].obj, 0xFE, 0xFF, 0xD0);
                HuWinMesSpeedSet(battleMode_LotSlots[obj->work[1]].obj, 0);
            }
            if (!(omovlevtno & 4) && (HuPadBtnDown[battleMode_ControlPort] & B_BUTTON)) {
                GWMgNoSet(-1);
                battleMode_LotKill();
            }
            break;
        case 2:
            if (obj->work[3] != 0) {
                obj->work[3]--;
            } else {
                GWMgNoSet(battleMode_LotGames[obj->work[1]]);
                battleMode_LotKill();
            }
            obj->rot.z += 1.0f;
            if (obj->rot.z >= 13.0f) {
                obj->rot.z -= 13.0f;
            }
            break;
    }
    if (battleMode_LotCursorGroup != -1) {
        for (i = 0; !(obj->rot.z < *battleMode_LotCursorMove[i]); i++) {
        }
        y = battleMode_LotCursorY[battleMode_LotCount];
        SprPosSet(battleMode_LotCursorGroup, 0, battleMode_LotCursorMove[i][1] + 0x32, y + obj->work[1] * 0x14);
    }
}

// Puts the camera to a stored view.
void battleMode_CameraSet(s16 index) {
    battleMode_CameraRot = CRot = battleMode_ViewWork[index].rot;
    Center = battleMode_ViewWork[index].center;
    CZoom = battleMode_ViewWork[index].zoom;
}

// Moves the camera to a stored view.
void battleMode_CameraMoveTo(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work)) {
    void (*func)(FrameWork *) = callback;
    Vec rotDiff;
    Vec centerDiff;
    Vec rot;
    Vec center;
    FrameWork work;
    f32 zoomDiff;
    f32 zoom;
    f32 diff;
    f32 rate;
    s16 i;

    diff = battleMode_ViewWork[index].rot.x - CRot.x;
    if (ABS(diff) > 180.0f) {
        if (battleMode_ViewWork[index].rot.x < CRot.x) {
            rotDiff.x = diff + 360.0f;
        } else {
            rotDiff.x = diff - 360.0f;
        }
    } else {
        rotDiff.x = diff;
    }
    diff = battleMode_ViewWork[index].rot.y - CRot.y;
    if (ABS(diff) > 180.0f) {
        if (battleMode_ViewWork[index].rot.y < CRot.y) {
            rotDiff.y = diff + 360.0f;
        } else {
            rotDiff.y = diff - 360.0f;
        }
    } else {
        rotDiff.y = diff;
    }
    diff = battleMode_ViewWork[index].rot.z - CRot.z;
    if (ABS(diff) > 180.0f) {
        if (battleMode_ViewWork[index].rot.z < CRot.z) {
            rotDiff.z = diff + 360.0f;
        } else {
            rotDiff.z = diff - 360.0f;
        }
    } else {
        rotDiff.z = diff;
    }
    centerDiff.x = battleMode_ViewWork[index].center.x - Center.x;
    centerDiff.y = battleMode_ViewWork[index].center.y - Center.y;
    centerDiff.z = battleMode_ViewWork[index].center.z - Center.z;
    zoomDiff = battleMode_ViewWork[index].zoom - CZoom;
    center = Center;
    rot = CRot;
    zoom = CZoom;
    work.count = count;
    if (mode == 1 || mode == 2) {
        for (i = 0; i < count; i++) {
            if (mode != 2) {
                rate = sindf(i * 90.0f / count);
            } else if (i <= count / 2) {
                rate = (1.0f - cosdf(i * 180.0f / count)) * 0.5f;
            } else {
                rate = -cosdf(i * 180.0f / count) * 0.5f + 0.5f;
            }
            battleMode_CameraRot.x = CRot.x = rate * rotDiff.x + rot.x;
            battleMode_CameraRot.y = CRot.y = rate * rotDiff.y + rot.y;
            battleMode_CameraRot.z = CRot.z = rate * rotDiff.z + rot.z;
            Center.x = rate * centerDiff.x + center.x;
            Center.y = rate * centerDiff.y + center.y;
            Center.z = rate * centerDiff.z + center.z;
            CZoom = rate * zoomDiff + zoom;
            if (callback != (void *)-1) {
                work.frame = i;
                func(&work);
            }
            HuPrcVSleep();
        }
    } else {
        for (i = 0; i <= count; i++) {
            rate = 1.0f / count * i;
            battleMode_CameraRot.x = CRot.x = rate * rotDiff.x + rot.x;
            battleMode_CameraRot.y = CRot.y = rate * rotDiff.y + rot.y;
            battleMode_CameraRot.z = CRot.z = rate * rotDiff.z + rot.z;
            Center.x = rate * centerDiff.x + center.x;
            Center.y = rate * centerDiff.y + center.y;
            Center.z = rate * centerDiff.z + center.z;
            CZoom = rate * zoomDiff + zoom;
            if (callback != (void *)-1) {
                work.frame = i;
                func(&work);
            }
            HuPrcVSleep();
        }
    }
    battleMode_CameraSet(index);
}

// Moves the camera along a list of views.
void battleMode_CameraPath(CameraKey *keys, f32 speed, void (*callback)(s16 count, s16 index, s16 frame)) {
    f32 values[4];
    f32 times[4];
    CameraKey *prev = NULL;
    void (*func)(s16, s16, s16) = callback;
    f32 total = 0.0f;
    CameraKey *key;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    s16 i;
    s16 index;

    for (i = 0, key = keys; key->zoom != 0.0f; i++, key = &keys[i]) {
        key->pos.x = sindf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.x;
        key->pos.y = -sindf(key->rot.x) * key->zoom + key->center.y;
        key->pos.z = cosdf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.z;
        if (i > 0) {
            dx = prev->pos.x - key->pos.x;
            dy = prev->pos.y - key->pos.y;
            dz = prev->pos.z - key->pos.z;
            len = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            if (len == 0.0f) {
                len = speed * 10.0f;
            }
            total += len / speed;
            key->dist = total;
        }
        prev = key;
    }
    total -= 10.0f;
    index = 1;
    for (i = 10; i < total; i++) {
        if (i > keys[index + 1].dist) {
            index++;
        }
        times[0] = keys[index - 1].dist;
        times[1] = keys[index].dist;
        times[2] = keys[index + 1].dist;
        times[3] = keys[index + 2].dist;
        values[0] = keys[index - 1].center.x;
        values[1] = keys[index].center.x;
        values[2] = keys[index + 1].center.x;
        values[3] = keys[index + 2].center.x;
        Center.x = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].center.y;
        values[1] = keys[index].center.y;
        values[2] = keys[index + 1].center.y;
        values[3] = keys[index + 2].center.y;
        Center.y = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].center.z;
        values[1] = keys[index].center.z;
        values[2] = keys[index + 1].center.z;
        values[3] = keys[index + 2].center.z;
        Center.z = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].rot.x;
        values[1] = keys[index].rot.x;
        values[2] = keys[index + 1].rot.x;
        values[3] = keys[index + 2].rot.x;
        battleMode_CameraRot.x = CRot.x = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].rot.y;
        values[1] = keys[index].rot.y;
        values[2] = keys[index + 1].rot.y;
        values[3] = keys[index + 2].rot.y;
        battleMode_CameraRot.y = CRot.y = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].rot.z;
        values[1] = keys[index].rot.z;
        values[2] = keys[index + 1].rot.z;
        values[3] = keys[index + 2].rot.z;
        battleMode_CameraRot.z = CRot.z = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].zoom;
        values[1] = keys[index].zoom;
        values[2] = keys[index + 1].zoom;
        values[3] = keys[index + 2].zoom;
        CZoom = HuCurveInterp(values, times, i);
        if (callback != (void *)-1) {
            func(total, index, i);
        }
        HuPrcVSleep();
    }
    index++;
    battleMode_CameraRot.x = CRot.x = keys[index].rot.x;
    battleMode_CameraRot.y = CRot.y = keys[index].rot.y;
    battleMode_CameraRot.z = CRot.z = keys[index].rot.z;
    CZoom = keys[index].zoom;
    Center.x = keys[index].center.x;
    Center.y = keys[index].center.y;
    Center.z = keys[index].center.z;
    HuWinPauseF = 0;
}

// Moves the hand cursor to its place.
void battleMode_CursorMain(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    battleMode_CursorDispF = 0;
    battleMode_CursorSpr = InitEspriteSlot(espFileLoad(0x900F8), 0, 1);
    espPriSet(battleMode_CursorSpr, 0x4800);
    espPosSet(battleMode_CursorSpr, 160, 120);
    espDispOff(battleMode_CursorSpr);
    battleMode_CursorX = 160;
    battleMode_CursorY = 120;
    battleMode_CursorSpeed = 10;
    omAddPrcObj(battleMode_CursorFade, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (battleMode_CursorDispF != 0) {
            if (prev != battleMode_CursorPlaceNo && battleMode_CursorPlaceNo != -1) {
                x0 = battleMode_CursorX;
                y0 = battleMode_CursorY;
                dx = battleMode_CursorPlaces[battleMode_CursorPlaceNo][0] - battleMode_CursorX;
                dy = battleMode_CursorPlaces[battleMode_CursorPlaceNo][1] - battleMode_CursorY;
                for (i = 1; i <= battleMode_CursorSpeed; i++) {
                    s = sindf(90.0f / battleMode_CursorSpeed * i);
                    battleMode_CursorX = (s16)(x0 + dx * s);
                    battleMode_CursorY = (s16)(y0 + dy * s);
                    espPosSet(battleMode_CursorSpr, battleMode_CursorX, battleMode_CursorY);
                    HuPrcVSleep();
                }
                prev = battleMode_CursorPlaceNo;
            }
        } else {
            prev = battleMode_CursorPlaceNo;
        }
        espPosSet(battleMode_CursorSpr, battleMode_CursorX, battleMode_CursorY);
    }
}

// Fades the hand cursor in and out.
void battleMode_CursorFade(void) {
    s8 shown;
    s16 active;
    s16 alpha;
    s16 oldAlpha;
    s16 step;

    shown = FALSE;
    active = FALSE;
    alpha = 0;
    step = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (shown != battleMode_CursorDispF) {
            shown = battleMode_CursorDispF;
            active = TRUE;
            step = (battleMode_CursorDispF != 0) ? 63 : -63;
        }
        if (active) {
            oldAlpha = alpha;
            alpha += step;
            if (alpha >= 255) {
                active = FALSE;
                alpha = 255;
            } else if (alpha <= 0) {
                active = FALSE;
                alpha = 0;
            }
            if (alpha != 0) {
                if (oldAlpha == 0) {
                    espDispOn(battleMode_CursorSpr);
                }
                espTPLvlSet(battleMode_CursorSpr, alpha);
            } else {
                espDispOff(battleMode_CursorSpr);
            }
        }
    }
}

// Puts the cursor to a place.
void battleMode_CursorJump(s16 index) {
    battleMode_CursorX = battleMode_CursorPlaces[index][0];
    battleMode_CursorY = battleMode_CursorPlaces[index][1];
    battleMode_CursorPlaceNo = index;
}

/* set the list of places for the cursor */
void battleMode_CursorTableSet(s16 (*points)[2]) {
    battleMode_CursorPlaces = points;
}

// Sets how many frames a move of the cursor takes.
void battleMode_CursorSpeedSet(s16 value) {
    battleMode_CursorSpeed = value;
}

// Chooses the place of the cursor.
void battleMode_CursorIndexSet(s16 value) {
    battleMode_CursorPlaceNo = value;
}

// Loads a list of models.
void battleMode_ModelLoadAll(ModelPose *poses) {
    ModelPose *pose = poses;
    s16 model;
    s16 i;

    for (i = 0; pose->file != -1; pose++, i++) {
        model = ModelRead3(pose->file, pose->attr);
        battleMode_Models[i] = model;
        battleMode_ModelPoseSet(poses, i, model);
        battleMode_Motions[i] = Hu3DModelMotionGet(model);
        if (battleMode_Motions[i] != -1) {
            Hu3DMotionAttrChange(model, -1, pose->motAttr);
        }
    }
}

// Places a model of the list.
void battleMode_ModelPoseSet(ModelPose *poses, s16 index, s16 model) {
    ModelPose *pose = &poses[index];

    Hu3DModelPosSet(model, pose->pos.x * 5.0f, pose->pos.y * 5.0f, pose->pos.z * 5.0f);
    Hu3DModelRotSet(model, pose->rot.x, pose->rot.y, pose->rot.z);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
}

// Shows the models of one scene.
void battleMode_ModelShowScene(ModelPose *poses, s16 scene) {
    s32 i;

    for (i = 0; poses->file != -1; poses++, i++) {
        if (poses->scene == scene && !(poses->attr & 4)) {
            Hu3DModelAttrChange(battleMode_Models[(s16)i], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(battleMode_Models[(s16)i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Position of a node in the world.
void battleMode_HookPosGet(s16 mdl, Vec *out, f32 (*hook)[4]) {
    f32 mtx[4][4];
    f32 res[4][4];
    HmfModel *m;

    m = &HmfModelData[mdl];
    HuMtxTransF(mtx, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(mtx, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(mtx, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

// Position of a node on the screen.
void battleMode_ModelNodeScreen(s16 model, Vec *out, f32 (*mtx)[4]) {
    Vec pos;

    battleMode_HookPosGet(model, &pos, mtx);
    battleMode_WorldToScreen(0, &pos, out);
}

// Position of a point on the screen.
void battleMode_WorldToScreen(s16 camera, Vec *point, Vec *out) {
    f32 view[4][4];
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;

    rx = CRot.x;
    ry = CRot.y;
    pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
    pos.y = Center.y + -sindf(rx) * CZoom;
    pos.z = Center.z + cosdf(ry) * cosdf(rx) * CZoom;
    at = Center;
    up.x = sindf(ry) * sindf(rx);
    up.y = cosdf(rx);
    up.z = cosdf(ry) * sindf(rx);
    HuMtxLookAtF(view, pos.x, pos.y, pos.z, at.x, at.y, at.z, up.x, up.y, up.z);
    x = point->x;
    y = point->y;
    z = point->z;
    x -= pos.x;
    y -= pos.y;
    z -= pos.z;
    vx = x * view[0][0] + y * view[1][0] + z * view[2][0];
    vy = x * view[0][1] + y * view[1][1] + z * view[2][1];
    vz = x * view[0][2] + y * view[1][2] + z * view[2][2];
    x = sindf(battleMode_CameraFov / 2.0f) / cosdf(battleMode_CameraFov / 2.0f) * vz * (4.0f / 3.0f);
    y = sindf(battleMode_CameraFov / 2.0f) / cosdf(battleMode_CameraFov / 2.0f) * vz;
    if (vz < 0.0f) {
        out->x = vx * (160.0f / -x) + 160.0f;
        out->y = vy * (120.0f / y) + 120.0f;
    } else {
        out->x = out->y = -200.0f;
    }
}

// Point in the world behind a place on the screen.
void battleMode_ScreenToWorld(s16 index, f32 depth, Vec2f *screen, Vec *out) {
    f32 view[4][4];
    Vec pos;
    Vec at;
    Vec up;
    CameraPose *pose;
    f32 rx;
    f32 ry;
    f32 zoom;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 u;
    f32 v;

    pose = &battleMode_ViewWork[index];
    rx = pose->rot.x;
    ry = pose->rot.y;
    zoom = pose->zoom;
    pos.x = sindf(ry) * cosdf(rx) * zoom + pose->center.x;
    pos.y = -sindf(rx) * zoom + pose->center.y;
    pos.z = cosdf(ry) * cosdf(rx) * zoom + pose->center.z;
    at = pose->center;
    up.x = sindf(ry) * sindf(rx);
    up.y = cosdf(rx);
    up.z = cosdf(ry) * sindf(rx);
    z = -depth;
    HuMtxLookAtF(view, pos.x, pos.y, pos.z, at.x, at.y, at.z, up.x, up.y, up.z);
    y = sindf(battleMode_CameraFov / 2.0f) / cosdf(battleMode_CameraFov / 2.0f) * z;
    x = y * (4.0f / 3.0f);
    vx = 320.0f - screen->x;
    vy = 240.0f - screen->y;
    u = vx / 320.0f;
    v = (240.0f - vy) / 240.0f;
    vx = 2.0f * x * u - x;
    vy = 2.0f * y * v - y;
    out->x = vx * view[0][0] + vy * view[0][1] + z * view[0][2] + pos.x;
    out->y = vx * view[1][0] + vy * view[1][1] + z * view[1][2] + pos.y;
    out->z = vx * view[2][0] + vy * view[2][1] + z * view[2][2] + pos.z;
}

// Counts the minigames of each kind that can be played.
void battleMode_GamesCount(void) {
    s16 i;
    s16 type;

    for (i = 0; i < 8; i++) {
        battleMode_TypeLockedCount[i] = battleMode_TypeTotal[i] = battleMode_TypePoolCount[i] = 0;
    }
    battleMode_LockedCount = battleMode_PoolCount = 0;
    for (i = 0; i < 72; i++) {
        for (type = MG_TYPE_4P; type < 5; type++) {
            if (i == battleMode_TypeFirstGame[type]) {
                break;
            }
        }
        if (type >= 5) {
            type = mgInfoTbl[i].type;
            if (type != MG_TYPE_BOARD_DUEL) {
                if (GWMgPlayedCheck(i) != 0) {
                    battleMode_TypePool[type][battleMode_TypePoolCount[type]] = i + 1;
                    battleMode_TypePoolCount[type]++;
                    battleMode_PoolCount++;
                } else {
                    battleMode_TypeLocked[type][battleMode_TypeLockedCount[type]] = i + 1;
                    battleMode_TypeLockedCount[type]++;
                    battleMode_LockedCount++;
                }
            } else {
                if (GWMgUnlockCheck(i) != 0) {
                    battleMode_TypePool[type][battleMode_TypePoolCount[type]] = i + 1;
                    battleMode_TypePoolCount[type]++;
                    battleMode_PoolCount++;
                } else {
                    battleMode_TypeLocked[type][battleMode_TypeLockedCount[type]] = i + 1;
                    battleMode_TypeLockedCount[type]++;
                    battleMode_LockedCount++;
                }
            }
            battleMode_TypeTotal[type]++;
        }
    }
}
