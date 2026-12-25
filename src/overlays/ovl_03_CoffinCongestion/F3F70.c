/*
 * Coffin Congestion, an item minigame for one player.
 *
 * Five items appear in the coffins and Koopa Kid ("Baby Bowser" in the text of the game) climbs into the
 * last one. The lids close and open five times, and behind the closed lids the contents change places.
 * Then the player has ten seconds to open a coffin with a punch or a ground pound. The player gets the
 * item in it, Koopa Kid ends the game without an item.
 *
 * The game runs in modes (MODE_...): for each mode there is one function of the game
 * (coffinCongestion_modeFuncs), of the coffins, the lids, the items, Koopa Kid and the player.
 */
#include "common.h"
#include "types.h"
#include "enums.h"
#include "game/board.h"
#include "game/gamemes.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/mgsetup.h"
#include "game/pause.h"
#include "game/effect.h"
#include "game/mgplayer_defs.h"
#include "libfuncs.h"

#define COFFIN(obj) ((CoffinWork *)((MgObjWork *)(obj)->data)->work)

#define PLAYER_DATA(obj) ((MgPlayerData *)(obj)->data)

#define SLOT_NUM 6
#define ITEM_KOOPA_KID 10 // CoffinWork.item: Koopa Kid instead of an item

/* objects of the stage group: the first of each kind */
enum {
    OBJ_COFFIN = 0,
    OBJ_LID = 6,
    OBJ_SHADOW = 12,
    OBJ_LIGHT = 18,
    OBJ_ITEM = 20,
    OBJ_KOOPA_KID = 25,
    OBJ_SPARKLE = 26,
    OBJ_NUM = 27
};

/* phase of the intro and the shuffle: what the lids of the coffins do */
enum {
    LID_REST = 0,
    LID_OPEN = 1,
    LID_SHAKE = 2,
    LID_CLOSE = 3
};

/* modes of the game, each has a function in modeFuncs */
enum {
    MODE_START = 0, /* the screen fades in */
    MODE_INTRO = 1, /* the items appear and Koopa Kid climbs into a coffin */
    MODE_SHUFFLE_START = 2,
    MODE_SHUFFLE = 3, /* the contents of the coffins change places */
    MODE_CHOOSE = 4, /* the player walks to a coffin and opens it, the time runs */
    MODE_FINISH = 5, /* the player walks back to the middle */
    MODE_RESULT = 6,
    MODE_EXIT = 7
};

typedef struct CoffinWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s16 id; // number of the object; in the trail 1 if the picture is in use
    /* 0x0E */ s16 alpha;
    /* 0x10 */ s16 step;
    /* 0x12 */ s16 item; // item number, ITEM_KOOPA_KID or -1
    /* 0x14 */ omObjData *player; // player who opened the coffin; for the sparkles the item that they follow
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 count;
    /* 0x1C */ s16 itemStep;
    /* 0x1E */ s16 opened; // the player chose this coffin or content
    /* 0x20 */ f32 baseY;
    /* 0x24 */ f32 angle;
    /* 0x28 */ char unk28[8];
} CoffinWork; // sizeof 0x30

typedef void (*CoffinFunc)(omObjData *, CoffinWork *);

typedef struct CoffinState {
    /* 0x00 */ s16 phase;
    /* 0x02 */ s16 prevPhase;
    /* 0x04 */ s32 slot; // last coffin that got a content
    /* 0x08 */ CoffinWork *slots[SLOT_NUM]; // content of each coffin
} CoffinState;

typedef struct CoffinHit {
    /* 0x00 */ f32 stickX;
    /* 0x04 */ s16 objNo;
} CoffinHit;

typedef struct KoopaKidMotion {
    /* 0x00 */ s32 file;
    /* 0x04 */ s16 frames;
    /* 0x06 */ s16 loopStart;
} KoopaKidMotion;

typedef struct CoffinObjSetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 file;
    /* 0x14 */ s32 attr;
    /* 0x18 */ u16 type;
    /* 0x1A */ u8 modelNum;
    /* 0x1B */ u8 motionNum;
} CoffinObjSetup; // sizeof 0x1C

typedef struct ComTarget {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 stickY;
    /* 0x10 */ s32 wait;
} ComTarget;

typedef struct ComWork {
    /* 0x00 */ u16 mode;
    /* 0x02 */ u16 flags;
    /* 0x04 */ ComTarget *target;
    /* 0x08 */ s8 wait;
    /* 0x09 */ s8 character;
    /* 0x0A */ s16 level;
    /* 0x0C */ s16 walkStep;
    /* 0x0E */ s16 walkTimer;
    /* 0x10 */ s16 endStep;
    /* 0x12 */ s16 endTimer;
} ComWork; // sizeof 0x14

typedef void (*ComFunc)(omObjData *, MgPlayerData *, ComWork *);

typedef struct PlayerMotionSetup {
    /* 0x00 */ u16 no;
    /* 0x04 */ s32 file;
    /* 0x08 */ u16 attr;
    /* 0x0A */ u16 loopStart;
} PlayerMotionSetup;

typedef struct PlayerModelSetup {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 attr;
} PlayerModelSetup;

typedef struct GameWork {
    /* 0x00 */ u16 mode;
    /* 0x02 */ u16 nextMode;
    /* 0x04 */ s16 step;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 time;
    /* 0x0C */ s16 item;
    /* 0x0E */ s16 winner;
    /* 0x10 */ s32 frame;
} GameWork;

extern Process *coffinCongestion_mainProcess; // process of the overlay, never set
extern GameWork coffinCongestion_game; // mode, step and timer of the game

extern CoffinObjSetup coffinCongestion_objectSetup[]; // model, motions and type of each object
extern s32 coffinCongestion_itemFiles[]; // model of each item
extern KoopaKidMotion coffinCongestion_koopaKidMotions[]; // files, length and loop of the motions of Koopa Kid
extern Vec coffinCongestion_slotPos[]; // places of the contents of the coffins
extern CoffinFunc coffinCongestion_coffinFuncs[]; // function of a coffin for each mode
extern CoffinFunc coffinCongestion_lidFuncs[]; // function of a lid for each mode
extern CoffinFunc coffinCongestion_itemFuncs[]; // function of an item for each mode
extern CoffinFunc coffinCongestion_koopaKidFuncs[]; // function of Koopa Kid for each mode
extern omObjFunc coffinCongestion_objectFuncs[]; // function of each type of object
extern Vec coffinCongestion_playerStartPos; // place where the player starts
extern ComTarget coffinCongestion_comTargets[]; // places in front of the coffins to which the computer player walks
extern ComTarget coffinCongestion_comMiddleTarget; // the middle of the stage, where the player goes with the item
extern ComTarget coffinCongestion_comAisleTarget; // place between the rows of coffins on the way there
extern u8 coffinCongestion_comWaits[][4]; // waiting times of the computer player for each level
extern PlayerMotionSetup coffinCongestion_playerMotions[]; // motions of the player
extern PlayerModelSetup coffinCongestion_playerModels[]; // models of the player
extern ComFunc coffinCongestion_comFuncs[]; // function for each mode of the computer player
extern ComFunc coffinCongestion_playerFuncs[]; // function of the player for each mode
extern CameraSetup coffinCongestion_cameraSetup[]; // place and size of the cameras on the screen
extern LightSetup coffinCongestion_lightSetup[]; // direction and color of the lights
extern s16 coffinCongestion_introTimes[]; // length of the steps before the start
extern s16 coffinCongestion_introPhases[]; // phase of the lids in each step before the start
extern s32 coffinCongestion_shuffleNo; // number of the shuffle, 0 to 4
extern s16 coffinCongestion_shuffleTimes[][6]; // length of the steps for each of the five shuffles
extern s16 coffinCongestion_shufflePhases[]; // phase of the lids in each step of the shuffle
extern omObjFunc coffinCongestion_modeFuncs[]; // function for each mode of the game
extern omObjData **coffinCongestion_stageObjs[]; // objects of the stage group (OBJ_...)
extern omObjData **coffinCongestion_itemObjs[]; // pictures of the trail behind the item
extern CoffinState coffinCongestion_coffinState; // contents of the coffins and phase of the lids
extern CoffinHit coffinCongestion_playerHit; // coffin off which the player bounces, and the stick for it
extern omObjData **coffinCongestion_playerObjs[]; // objects of the player group
extern PadSave coffinCongestion_padSaves[]; // saved controller inputs

void coffinCongestion_ModeShuffleStart(void);
void coffinCongestion_ModeSet(u16 mode);
Process* coffinCongestion_MainProcessGet();
s16 coffinCongestion_ModeStateGet(void);
s16 coffinCongestion_ItemGet(void);
void coffinCongestion_PadRestore(void);
void coffinCongestion_GameWorkInit(void);
u16 coffinCongestion_ModeGet(void);
void coffinCongestion_ResultSet(s16 player, s16 item);
void coffinCongestion_PadSet(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold);
void coffinCongestion_TrailAdd(f32 x, f32 y, f32 z);
void coffinCongestion_VecNormalize(Vec *vec);
f32 coffinCongestion_PlayerPosXGet(void);
s32 coffinCongestion_PlayerPoundProc(omObjData *obj, MgObjWork *hit);
s32 coffinCongestion_PlayerLandProc(omObjData *obj, MgObjWork *hit);
s32 coffinCongestion_PlayerPushProc(omObjData *obj);
s32 coffinCongestion_PlayerChooseProc(omObjData *obj);

// Changes the motion of Koopa Kid.
s32 coffinCongestion_MotionSet(omObjData *obj, s32 motion) {
    MgObjWork *data = obj->data;

    if (data->u.coffin.motion != motion) {
        data->u.coffin.motion = motion;
        if (coffinCongestion_koopaKidMotions[motion].loopStart < 0) {
            Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 5, 0);
        } else {
            Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 5, 2);
            Hu3DMotionShiftStartSet(obj->model[0], coffinCongestion_koopaKidMotions[motion].loopStart);
        }
        return 1;
    }
    return 0;
}

// Puts an item or Koopa Kid into the next coffin.
void coffinCongestion_NextSlotSet(CoffinWork *work, Vec *pos) {
    coffinCongestion_coffinState.slot++;
    if (coffinCongestion_coffinState.slot >= SLOT_NUM) {
        coffinCongestion_coffinState.slot -= SLOT_NUM;
    }
    coffinCongestion_coffinState.slots[coffinCongestion_coffinState.slot] = work;
    HuVecCopy3F(pos, &coffinCongestion_slotPos[coffinCongestion_coffinState.slot]);
}

// Coffin step: fades in.
void coffinCongestion_CoffinFadeIn(omObjData *obj, CoffinWork *work) {
    if (work->timer++ >= 46) {
        if (work->alpha < 6) {
            HuAudFXPlay(0x134);
        }
        work->alpha += 6;
    }
}

// Coffin step: shakes in the phase before the shuffle.
void coffinCongestion_CoffinShake(omObjData *obj, CoffinWork *work) {
    if (coffinCongestion_coffinState.phase == LID_SHAKE) {
        omSetTra(obj, (u8)(rand8() % 10) - 5 + work->pos.x, work->pos.y, (u8)(rand8() % 10) - 5 + work->pos.z);
    } else {
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    }
}

// Coffin step: fades out.
void coffinCongestion_CoffinFadeOut(omObjData *obj, CoffinWork *work) {
    if (work->step == 0) {
        if (work->count++ >= 61) {
            work->count = 0;
            work->step++;
            HuAudFXPlay(0x138);
        }
    } else {
        work->alpha -= 6;
    }
}

// Runs a coffin each frame.
void coffinCongestion_CoffinMain(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    if (coffinCongestion_coffinFuncs[coffinCongestion_ModeGet()] != NULL) {
        coffinCongestion_coffinFuncs[coffinCongestion_ModeGet()](obj, work);
    }
    if (work->alpha < 0) {
        work->alpha = 0;
    }
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    Hu3DModelTPLvlSet(obj->model[0], work->alpha);
}

// Lid step: fades in.
void coffinCongestion_LidFadeIn(omObjData *obj, CoffinWork *work) {
    if (work->timer++ >= 46) {
        work->alpha += 6;
    }
}

// Lid step: opens, shakes and closes with the phase.
void coffinCongestion_LidMove(omObjData *obj, CoffinWork *work) {
    f32 x;

    switch (coffinCongestion_coffinState.phase) {
        case LID_OPEN:
            if (coffinCongestion_coffinState.phase != coffinCongestion_coffinState.prevPhase) {
                HuAudFXPlay(0x135);
            }
            obj->trans.x -= 15.0f;
            x = work->pos.x - 150.0f;
            if (obj->trans.x < x) {
                obj->trans.x = x;
            }
            break;
        case LID_SHAKE:
            if (coffinCongestion_coffinState.phase != coffinCongestion_coffinState.prevPhase) {
                HuAudFXPlay(0x137);
            }
            omSetTra(obj, (u8)(rand8() % 10) - 5 + work->pos.x, work->pos.y, (u8)(rand8() % 10) - 5 + work->pos.z);
            break;
        case LID_CLOSE:
            if (coffinCongestion_coffinState.phase != coffinCongestion_coffinState.prevPhase) {
                HuAudFXPlay(0x136);
            }
            obj->trans.x += 30.0f;
            x = work->pos.x;
            if (obj->trans.x > x) {
                obj->trans.x = x;
            }
            break;
    }
}

// Lid step: opens when a player chose the coffin.
void coffinCongestion_LidOpen(omObjData *obj, CoffinWork *work) {
    if (work->opened == 1) {
        HuAudFXPlay(0x135);
        omVibrate(PLAYER_DATA(work->player)->playerNo, 10, 0, 10);
        coffinCongestion_ResultSet(PLAYER_DATA(work->player)->playerNo, coffinCongestion_coffinState.slots[work->id - OBJ_LID]->item);
    }
}

// Lid step: the lid of the opened coffin fades out.
void coffinCongestion_LidFadeOut(omObjData *obj, CoffinWork *work) {
    if (work->opened == 1) {
        work->alpha -= 6;
        if (work->alpha < 0) {
            work->alpha = 0;
        }
    }
}

// Lid step: the other coffins open at the end.
void coffinCongestion_LidResult(omObjData *obj, CoffinWork *work) {
    f32 x;

    if (work->opened == 1) {
        work->alpha -= 6;
        if (work->alpha < 0) {
            work->alpha = 0;
        }
    } else {
        switch (work->step) {
            case 0:
                if (work->count++ >= 31) {
                    work->count = 0;
                    if (coffinCongestion_ItemGet() < 0) {
                        work->step = 2;
                    } else {
                        work->step++;
                        HuAudFXPlay(0x135);
                    }
                }
                break;
            case 1:
                obj->trans.x -= 15.0f;
                x = work->pos.x - 150.0f;
                if (obj->trans.x < x) {
                    obj->trans.x = x;
                    work->step++;
                }
                work->count++;
                break;
            case 2:
                if (work->count++ >= 31) {
                    work->count = 0;
                    work->step++;
                }
                break;
            default:
                work->alpha -= 6;
                break;
        }
    }
}

// Runs the lid of a coffin each frame.
void coffinCongestion_LidMain(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    if (coffinCongestion_lidFuncs[coffinCongestion_ModeGet()] != NULL) {
        coffinCongestion_lidFuncs[coffinCongestion_ModeGet()](obj, work);
    }
    if (work->alpha < 0) {
        work->alpha = 0;
    }
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    Hu3DModelTPLvlSet(obj->model[0], work->alpha);
}

// Moves a shadow.
void coffinCongestion_ShadowMain(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);
    omObjData *coffin = coffinCongestion_stageObjs[0][work->id - OBJ_LID];

    work->alpha = COFFIN(coffin)->alpha;
    omSetTra(obj, coffin->trans.x, -3.0f, coffin->trans.z);
    Hu3DModelTPLvlSet(obj->model[0], work->alpha);
}

// Lets the light flicker.
void coffinCongestion_LightMain(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    obj->trans.x = ((u8)(rand8() % 100) - 50) * 0.05f + work->pos.x;
    obj->trans.z = ((u8)(rand8() % 100) - 50) * 0.05f + work->pos.z;
    Hu3DModelTPLvlSet(obj->model[0], rand8() & 0x3F);
}

// Item step: fades in.
void coffinCongestion_ItemFadeIn(omObjData *obj, CoffinWork *work) {
    if (work->step != 0) {
        work->alpha += 6;
    }
}

// Item step: goes to its new coffin while the lids are closed.
void coffinCongestion_ItemShuffle(omObjData *obj, CoffinWork *work) {
    if (coffinCongestion_coffinState.phase != LID_SHAKE) {
        work->count = 1;
    } else if (work->count == 1) {
        coffinCongestion_NextSlotSet(work, &work->pos);
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        work->count = 0;
    }
}

// Runs one picture of the trail.
void coffinCongestion_TrailMain(omObjData *obj) {
    CoffinWork *work = obj->data;

    work->alpha -= 6;
    if (work->alpha < 0) {
        work->alpha = 0;
        work->id = 0;
    }
    Hu3DModelTPLvlSet(obj->model[0], work->alpha);
}

// Loads the pictures of the trail behind an item.
void coffinCongestion_ItemTrailCreate(s32 item) {
    omObjData *obj;
    CoffinWork *work;
    s32 i;

    if (coffinCongestion_itemObjs[0] == NULL) {
        omMakeGroup(2, 6);
        coffinCongestion_itemObjs[0] = omGetGroupMemberList(2);
        for (i = 0; i < 6; i++) {
            obj = omAddObj(4, 1, 0, 2, coffinCongestion_TrailMain);
            coffinCongestion_itemObjs[0][i] = obj;
            work = HuMemAllocTag(sizeof(CoffinWork), OM_OBJ_TAG);
            memset(work, 0, sizeof(CoffinWork));
            obj->data = work;
            obj->model[0] = ModelRead(coffinCongestion_itemFiles[item], 0x2A9);
            Hu3DModelColorChangeInit(obj->model[0]);
            Hu3DModelTPLvlSet(obj->model[0], 0);
        }
    }
}

// Finds an unused part of the trail.
omObjData *coffinCongestion_TrailFreeGet(void) {
    omObjData *obj;
    s32 i;

    for (i = 0; i < 6; i++) {
        obj = coffinCongestion_itemObjs[0][i];
        if (((CoffinWork *)obj->data)->id == 0) {
            return obj;
        }
    }
    return NULL;
}

// Adds a part to the trail.
void coffinCongestion_TrailAdd(f32 x, f32 y, f32 z) {
    omObjData *obj = coffinCongestion_TrailFreeGet();
    CoffinWork *work;

    if (obj != NULL) {
        omSetTra(obj, x, y, z);
        work = obj->data;
        work->alpha = 192;
        work->id = 1;
    }
}

// Item step at the end: the chosen item comes up out of its coffin and flies to the middle, the others fade out.
void coffinCongestion_ItemRise(omObjData *obj, CoffinWork *work) {
    Vec dir;
    CoffinWork *sparkle;

    if (work->timer++ >= 30) {
        if (work->opened == 0) {
            work->alpha -= 6;
            return;
        }
        switch (work->itemStep) {
            case 0:
                sparkle = COFFIN(coffinCongestion_stageObjs[0][OBJ_SPARKLE]);
                sparkle->player = obj;
                if (sparkle->step == 0) {
                    sparkle->step++;
                }
                coffinCongestion_ItemTrailCreate(work->item);
                work->itemStep++;
                break;
            case 1:
                obj->trans.y += 10.0f;
                if (obj->trans.y > 300.0f) {
                    work->baseY = obj->trans.y;
                    work->itemStep++;
                }
                if (work->count++ % 5 == 0) {
                    coffinCongestion_TrailAdd(obj->trans.x, obj->trans.y, obj->trans.z);
                }
                break;
            case 2:
                obj->trans.y = sindf(work->angle) * 30.0f + work->baseY;
                work->angle += 12.0f;
                if (work->angle > 360.0f) {
                    work->angle -= 360.0f;
                }
                if (work->timer >= 91) {
                    HuAudFXPlay(0x12E);
                    work->itemStep++;
                }
                if (work->count++ % 5 == 0) {
                    coffinCongestion_TrailAdd(obj->trans.x, obj->trans.y, obj->trans.z);
                }
                break;
            case 3:
                HuVecCopyXYZ(&dir, -obj->trans.x, 0.0f, -obj->trans.z);
                if (HuVecGetLength3F(&dir) > 16.0f) {
                    coffinCongestion_VecNormalize(&dir);
                    HuVecMulScalar(&dir, 16.0f, &dir);
                    omSetTra(obj, obj->trans.x + dir.x, obj->trans.y + dir.y, obj->trans.z + dir.z);
                } else {
                    work->itemStep++;
                }
                if (work->count++ % 5 == 0) {
                    coffinCongestion_TrailAdd(obj->trans.x, obj->trans.y, obj->trans.z);
                }
                break;
            case 4:
                obj->trans.y = sindf(work->angle) * 30.0f + work->baseY;
                work->angle += 12.0f;
                if (work->angle > 360.0f) {
                    work->angle -= 360.0f;
                }
                break;
        }
    }
}

// Runs the item each frame.
void coffinCongestion_ItemMain(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    if (coffinCongestion_itemFuncs[coffinCongestion_ModeGet()] != NULL) {
        coffinCongestion_itemFuncs[coffinCongestion_ModeGet()](obj, work);
    }
    if (work->alpha < 0) {
        work->alpha = 0;
    }
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    Hu3DModelTPLvlSet(obj->model[0], work->alpha);
}

// Koopa Kid step: walks in, jumps into the last coffin and lies down.
void coffinCongestion_KoopaKidEnter(omObjData *obj, CoffinWork *work) {
    switch (work->step) {
        case 1:
            coffinCongestion_MotionSet(obj, 1);
            obj->rot.y = 180.0f;
            obj->trans.z -= 25.0f;
            if (obj->trans.z < 210.0f) {
                obj->rot.y = -90.0f;
                work->baseY = -10.0f;
                work->step++;
            }
            break;
        case 2:
            coffinCongestion_MotionSet(obj, 2);
            obj->trans.x -= 8.6f;
            obj->trans.y = 200.0f - work->baseY * work->baseY * 2.2f;
            work->baseY += 1.0f;
            if (work->baseY > 10.0f) {
                obj->rot.y = -45.0f;
                work->step++;
            }
            break;
        case 3:
            obj->rot.y = 0.0f;
            coffinCongestion_MotionSet(obj, 3);
            work->step++;
            break;
        case 0:
        case 4:
            break;
    }
}

// Koopa Kid step: goes to a new coffin; how many coffins it is moved on is random.
void coffinCongestion_KoopaKidShuffle(omObjData *obj, CoffinWork *work) {
    if (coffinCongestion_coffinState.phase != LID_SHAKE) {
        if (work->timer == 0) {
            coffinCongestion_coffinState.slot += (u8)(rand8() % 3) + 1;
            if (coffinCongestion_coffinState.slot >= 6) {
                coffinCongestion_coffinState.slot -= 6;
            }
            work->timer = 1;
        }
    } else if (work->timer == 1) {
        coffinCongestion_NextSlotSet(work, &work->pos);
        if (work->pos.z < 0.0f) {
            work->pos.z = -290.0f;
        } else {
            work->pos.z = 210.0f;
        }
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        work->timer = 0;
    }
}

// Koopa Kid step at the end: gets up if its coffin was chosen, otherwise walks out of the picture.
void coffinCongestion_KoopaKidResult(omObjData *obj, CoffinWork *work) {
    if (work->opened == 1) {
        if (work->step++ >= 120) {
            if (work->step == 121) {
                HuAudFXPlay(0x13C);
            }
            coffinCongestion_MotionSet(obj, 4);
        }
    } else if (work->step++ >= 94) {
        switch (work->count) {
            case 0:
                coffinCongestion_MotionSet(obj, 1);
                if (obj->trans.x < coffinCongestion_PlayerPosXGet()) {
                    work->baseY = -5.0f;
                } else {
                    work->baseY = 5.0f;
                }
                work->count++;
                break;
            case 1:
                obj->trans.x += work->baseY;
                work->baseY *= 0.98f;
                obj->trans.z += 10.0f;
                if (obj->trans.z > 1000.0f) {
                    work->count++;
                }
                break;
        }
    }
}

// Runs Koopa Kid each frame.
void coffinCongestion_KoopaKidMain(omObjData *obj) {
    if (coffinCongestion_koopaKidFuncs[coffinCongestion_ModeGet()] != NULL) {
        coffinCongestion_koopaKidFuncs[coffinCongestion_ModeGet()](obj, COFFIN(obj));
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 3.0f, obj->trans.z);
}

// Runs the sparkles around the item that was won.
void coffinCongestion_SparkleMain(omObjData *obj) {
    CoffinWork *work = COFFIN(obj);

    switch (work->step) {
        case 1:
            omSetTra(obj, work->player->trans.x, work->player->trans.y, work->player->trans.z);
            Hu3DModelPosSet(obj->model[work->timer], work->player->trans.x, work->player->trans.y + 180.0f, work->player->trans.z);
            Hu3DMotionSpeedSet(obj->model[work->timer], (u8)(rand8() % 50) * 0.1f + 1.0f);
            Hu3DModelAttrChange(obj->model[work->timer], HU3D_ATTR_DISPOFF, 0);
            work->timer++;
            if (work->timer >= 6) {
                work->timer -= 6;
            }
            work->step++;
            break;
        case 2:
        case 3:
            work->step++;
            break;
        case 4:
            work->step = 1;
            break;
    }
}

// Creates all objects of the stage.
void coffinCongestion_ObjectCreateAll(void) {
    omObjData *obj;
    MgObjWork *data;
    CoffinWork *work;
    s32 i;
    s32 j;

    omMakeGroup(1, OBJ_NUM);
    coffinCongestion_stageObjs[0] = omGetGroupMemberList(1);
    MgFloorObjNum = 0;
    for (i = 0; i < OBJ_NUM; i++) {
        obj = omAddObj(3, coffinCongestion_objectSetup[i].modelNum, coffinCongestion_objectSetup[i].motionNum, 1, coffinCongestion_objectFuncs[coffinCongestion_objectSetup[i].type]);
        coffinCongestion_stageObjs[0][i] = obj;
        data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
        memset(data, 0, sizeof(MgObjWork));
        data->type = 1;
        data->slowdown = 0.5f;
        data->tiltScale = 20.0f;
        data->no = i;
        obj->data = data;
        MgFloorObjs[MgFloorObjNum++] = obj;
        work = HuMemAllocTag(sizeof(CoffinWork), OM_OBJ_TAG);
        memset(work, 0, sizeof(CoffinWork));
        data->work = work;
        if (i >= OBJ_ITEM && i < OBJ_KOOPA_KID) {
            work->item = mgItemTbl[i - OBJ_ITEM];
            coffinCongestion_objectSetup[i].file = coffinCongestion_itemFiles[work->item];
        } else {
            work->item = -1;
        }
        obj->model[0] = ModelRead(coffinCongestion_objectSetup[i].file, coffinCongestion_objectSetup[i].attr);
        if (coffinCongestion_objectSetup[i].attr == 0x2A9 || coffinCongestion_objectSetup[i].attr == 0x6A9 || coffinCongestion_objectSetup[i].attr == 0xAA9) {
            Hu3DModelColorChangeInit(obj->model[0]);
            Hu3DModelTPLvlSet(obj->model[0], 0);
        }
        omSetTra(obj, coffinCongestion_objectSetup[i].pos.x, coffinCongestion_objectSetup[i].pos.y, coffinCongestion_objectSetup[i].pos.z);
        omSetSca(obj, coffinCongestion_objectSetup[i].scale, coffinCongestion_objectSetup[i].scale, coffinCongestion_objectSetup[i].scale);
        HuVecCopy3F(&work->pos, &coffinCongestion_objectSetup[i].pos);
        work->id = i;
        if (i == OBJ_SPARKLE) {
            omSetSca(obj, 1.2f, 1.2f, 0.0f);
            for (j = 1; j < 6; j++) {
                obj->model[j] = ModelRead(coffinCongestion_objectSetup[i].file, coffinCongestion_objectSetup[i].attr);
                Hu3DModelScaleSet(obj->model[j], 1.2f, 1.2f, 0.0f);
            }
            for (j = 0; j < 6; j++) {
                Hu3DMotionSpeedSet(obj->model[j], 0.0f);
                Hu3DMotionAttrChange(obj->model[j], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrChange(obj->model[j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
        }
        if (i == OBJ_KOOPA_KID) {
            obj->model[1] = ModelRead2(0xD, 0x2B9);
            Hu3DModelPosSet(obj->model[1], coffinCongestion_objectSetup[i].pos.x, coffinCongestion_objectSetup[i].pos.y, coffinCongestion_objectSetup[i].pos.z);
            Hu3DModelScaleSet(obj->model[1], coffinCongestion_objectSetup[i].scale, coffinCongestion_objectSetup[i].scale, coffinCongestion_objectSetup[i].scale);
            for (j = 0; j < 5; j++) {
                obj->motion[j] = Hu3DMotionCreate(DataRead(coffinCongestion_koopaKidMotions[j].file), 0x18);
                HANG_IF(obj->motion[j] < 0);
                coffinCongestion_koopaKidMotions[j].frames = Hu3DMotionMaxTimeGet(obj->motion[j]);
            }
            coffinCongestion_MotionSet(obj, 0);
            work->item = ITEM_KOOPA_KID;
        }
    }
    MgStageObjSet(0);
    MgObjBoxSet(coffinCongestion_stageObjs[0][0], 3.0f, -650.0f, -450.0f, 650.0f, 450.0f);
}

// Sets the start values of the stage.
void coffinCongestion_StageInit(void) {
    Hu3DAnimInit(0x25);
    Hu3DGridHitListInit(&MgHitList, 0xC0);
    coffinCongestion_ObjectCreateAll();
    coffinCongestion_itemObjs[0] = NULL;
    Hu3DBGColorSet(0, 0, 0);
    Hu3DBackClearSet(1);
}

// Removes the objects of the stage.
void coffinCongestion_StageKill(void) {
    s32 i;

    for (i = 0; i < OBJ_NUM; i++) {
        omDelObj(omGetGroupMember(1, i));
    }
    if (coffinCongestion_itemObjs[0] != NULL) {
        for (i = 0; i < 6; i++) {
            omDelObj(omGetGroupMember(2, i));
        }
        coffinCongestion_itemObjs[0] = NULL;
    }
    Hu3DGridKillAll();
    Hu3DBGColorSet(0, 0, 0);
    Hu3DBackClearSet(1);
}

// Sets what the player touches: only the lids and the floor; the other objects are ignored.
void coffinCongestion_PlayerHitFlagInit(omObjData *obj) {
    s32 i;

    for (i = 0; i < OBJ_NUM; i++) {
        MgPlayerHitFlagSet(obj, i, 1);
    }
    for (i = OBJ_LID; i < OBJ_SHADOW; i++) {
        MgPlayerHitFlagSet(obj, i, 2);
    }
    MgPlayerHitFlagSet(obj, 0, 2);
}

// Sets the phase of the lids.
void coffinCongestion_PhaseSet(s16 phase) {
    coffinCongestion_coffinState.prevPhase = coffinCongestion_coffinState.phase;
    coffinCongestion_coffinState.phase = phase;
}

// Lets the items appear.
void coffinCongestion_ItemStart(void) {
    s32 i;

    for (i = OBJ_ITEM; i < OBJ_KOOPA_KID; i++) {
        CoffinWork *work = COFFIN(coffinCongestion_stageObjs[0][i]);
        if (work->step == 0) {
            work->step++;
        }
    }
}

// Lets Koopa Kid come in.
void coffinCongestion_KoopaKidStart(void) {
    CoffinWork *work = COFFIN(coffinCongestion_stageObjs[0][OBJ_KOOPA_KID]);

    if (work->step == 0) {
        work->step++;
    }
}

// Finds the coffin with an item or Koopa Kid.
s32 coffinCongestion_SlotFind(s32 item) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (coffinCongestion_coffinState.slots[i]->item == item) {
            return i;
        }
    }
    return -1;
}

// A computer player chooses a coffin: sometimes that of Koopa Kid, otherwise by the odds of the items.
s32 coffinCongestion_ComSlotChoose(s32 player) {
    s32 value;
    s32 slot;
    s32 total;
    s32 i;

    value = (u8)(rand8() % 100);
    slot = coffinCongestion_SlotFind(ITEM_KOOPA_KID);
    HANG_IF(slot < 0);
    switch (gPlayers[player].cpu_difficulty) {
        case 0:
            if (value < 30) {
                return slot;
            }
            break;
        case 1:
            if (value < 20) {
                return slot;
            }
            break;
        case 2:
            if (value < 10) {
                return slot;
            }
            break;
        case 3:
            if (value < 5) {
                return slot;
            }
            break;
    }
    value = (u8)(rand8() % 100);
    total = 0;
    for (i = 0; i < 5; i++) {
        total += mgItemOddsTbl[i];
        if (value < total) {
            break;
        }
    }
    slot = coffinCongestion_SlotFind(mgItemTbl[i]);
    HANG_IF(slot < 0);
    return slot;
}

// The player bounces off a coffin to the side.
void coffinCongestion_PlayerPushBack(omObjData *obj, omObjData *coffin) {
    MgPlayerData *data = obj->data;

    MgPlayerMotionSet(obj, MG_MOTION_JUMP);
    if (coffin->trans.x < obj->trans.x) {
        coffinCongestion_playerHit.stickX = 60.0f;
        data->angle = 90.0f;
    } else {
        coffinCongestion_playerHit.stickX = -60.0f;
        data->angle = -90.0f;
    }
    PLAYER_DATA(obj)->velY = -MgJumpSpeed * 0.4f;
    MgPlayerEffectPlay(obj, MG_EFFECT_HURT, obj->trans.x, obj->trans.y + 15.0f, obj->trans.z, 90.0f, 0.0f);
    coffinCongestion_PadSet(PLAYER_DATA(obj)->padNo, 0, 0, 0, 0);
}

// A player lands on an object after a jump and is pushed off, unless it is the floor.
s32 coffinCongestion_PlayerLandProc(omObjData *obj, MgObjWork *hit) {
    s32 result;

    if (hit->no == 0) {
        coffinCongestion_playerHit.objNo = 0;
        result = 0;
    } else {
        coffinCongestion_PlayerPushBack(obj, coffinCongestion_stageObjs[0][hit->no]);
        coffinCongestion_playerHit.objNo = hit->no;
        result = 1;
    }
    return result;
}

// A player lands on a coffin with a ground pound and chooses it.
s32 coffinCongestion_PlayerPoundProc(omObjData *obj, MgObjWork *hit) {
    CoffinWork *work;
    CoffinWork *coffin;

    coffinCongestion_PlayerLandProc(obj, hit);
    if (coffinCongestion_ModeGet() == MODE_CHOOSE && hit->no != 0) {
        work = hit->work;
        coffin = coffinCongestion_coffinState.slots[work->id - OBJ_LID];
        work->opened = 1;
        coffin->opened = 1;
        work->player = obj;
    }
    return 0;
}

// Holds the stick to the side while the player bounces off a coffin.
s32 coffinCongestion_PlayerPushProc(omObjData *obj) {
    if (coffinCongestion_playerHit.objNo > 0) {
        coffinCongestion_PadSet(PLAYER_DATA(obj)->padNo, coffinCongestion_playerHit.stickX, 0, 0, 0);
    }
    return 0;
}

// A punch opens the coffin that it touches.
s32 coffinCongestion_PlayerChooseProc(omObjData *obj) {
    MgPlayerData *data = obj->data;
    CoffinWork *work;
    CoffinWork *coffin;

    if (coffinCongestion_ModeGet() == MODE_CHOOSE && (s8)data->wallNo > 0) {
        work = COFFIN(coffinCongestion_stageObjs[0][(s8)data->wallNo]);
        coffin = coffinCongestion_coffinState.slots[work->id - OBJ_LID];
        work->opened = 1;
        coffin->opened = 1;
        work->player = obj;
    }
    return 0;
}

// Computer: waits.
void coffinCongestion_ComWait(omObjData *obj, MgPlayerData *data, ComWork *com) {
    if (com->wait-- < 0) {
        com->mode = 1;
    }
    coffinCongestion_PadSet(data->padNo, 0, 0, 0, 0);
}

// Computer: chooses a target.
void coffinCongestion_ComTargetSet(omObjData *obj, MgPlayerData *data, ComWork *com) {
    if (com->flags & 1) {
        com->mode = 3;
    } else {
        com->target = &coffinCongestion_comTargets[coffinCongestion_ComSlotChoose(data->playerNo)];
        com->mode = 2;
    }
    coffinCongestion_PadSet(data->padNo, 0, 0, 0, 0);
}

// Computer: walks to the target.
void coffinCongestion_ComWalk(omObjData *obj, MgPlayerData *data, ComWork *com) {
    Vec stick;
    Vec pos;
    Vec dir;
    f32 dist;
    f32 speed;

    HuVecCopyXYZ(&pos, obj->trans.x, com->target->pos.y, obj->trans.z);
    HuVecSubtract(&dir, &com->target->pos, &pos);
    dist = HuVecGetLength3F(&dir);
    if (dist < 55.0f) {
        if (com->wait-- < -com->target->wait) {
            com->flags |= 1;
            com->mode = 0;
            com->wait = coffinCongestion_comWaits[com->level][0];
        }
        HuVecCopyXYZ(&stick, 0.0f, 0.0f, com->target->stickY);
    } else {
        speed = (dist < 110.0f) ? 35.0f : 55.0f;
        dir.z = -dir.z;
        coffinCongestion_VecNormalize(&dir);
        HuVecMulScalar(&stick, speed, &dir);
    }
    coffinCongestion_PadSet(data->padNo, stick.x, stick.z, 0, 0);
}

// Computer: punches.
void coffinCongestion_ComPunch(omObjData *obj, MgPlayerData *data, ComWork *com) {
    com->mode = 0;
    com->wait = coffinCongestion_comWaits[com->level][0];
    coffinCongestion_PadSet(data->padNo, 0, 0, B_BUTTON, 0);
}

// Steers a computer player.
void coffinCongestion_ComMain(omObjData *obj, MgPlayerData *data, ComWork *com) {
    if (gPlayers[data->playerNo].flags & PLAYER_IS_CPU) {
        coffinCongestion_comFuncs[com->mode](obj, data, com);
    }
}

// The player walks to the middle after the choice; without an item only the end is waited for.
void coffinCongestion_PlayerWalkBack(omObjData *obj, MgPlayerData *data, ComWork *com) {
    switch (com->walkStep) {
        case 0:
            if (data->floorNo == 0) {
                com->walkStep++;
            }
            break;
        case 1:
            if (coffinCongestion_ItemGet() >= 0) {
                if (obj->trans.z > -70.0f && obj->trans.z < 70.0f) {
                    com->walkStep = 12;
                } else {
                    com->walkStep = 10;
                }
            } else {
                com->walkStep++;
            }
            break;
        case 2:
            if (com->walkTimer++ >= 6) {
                coffinCongestion_ModeSet(MODE_RESULT);
            }
            coffinCongestion_PadSet(data->padNo, 0, -50, 0, 0);
            break;
        case 10:
            com->mode = 2;
            com->wait = 0;
            com->target = &coffinCongestion_comAisleTarget;
            if (obj->trans.z < 0.0f) {
                HuVecCopyXYZ(&com->target->pos, obj->trans.x, 0.0f, -70.0f);
            } else {
                HuVecCopyXYZ(&com->target->pos, obj->trans.x, 0.0f, 70.0f);
            }
            com->walkStep++;
            break;
        case 11:
            coffinCongestion_ComWalk(obj, data, com);
            if (com->mode == 0) {
                com->walkStep++;
            }
            break;
        case 12:
            com->mode = 2;
            com->wait = 0;
            com->target = &coffinCongestion_comMiddleTarget;
            com->walkStep++;
            break;
        case 13:
            coffinCongestion_ComWalk(obj, data, com);
            if (com->mode == 0) {
                coffinCongestion_ModeSet(MODE_RESULT);
            }
            break;
    }
}

// Motion and voice of the player for the result.
void coffinCongestion_PlayerResult(omObjData *obj, MgPlayerData *data, ComWork *com) {
    switch (com->endStep) {
        case 0:
            if (com->endTimer++ >= 121) {
                com->endStep++;
            }
            break;
        case 1:
            if (coffinCongestion_ItemGet() == ITEM_BOWSER_BOMB) {
                MgPlayerMotionSet(obj, 15);
                CharVoicePlay(CharFileNoTbl[com->character].motionDir | 0x57);
            } else if (coffinCongestion_ItemGet() < 0 || coffinCongestion_ItemGet() == ITEM_KOOPA_KID) {
                MgPlayerMotionSet(obj, 14);
                CharVoicePlay(CharFileNoTbl[com->character].motionDir | 0x55);
            } else {
                MgPlayerMotionSet(obj, 13);
                CharVoicePlay(CharFileNoTbl[com->character].motionDir | 0x54);
            }
            com->endStep++;
            break;
    }
}

// Runs the player each frame.
void coffinCongestion_PlayerMain(omObjData *obj) {
    MgPlayerData *data = obj->data;

    if (coffinCongestion_playerFuncs[coffinCongestion_ModeGet()] != NULL) {
        coffinCongestion_playerFuncs[coffinCongestion_ModeGet()](obj, data, (ComWork *)data->gameWork);
    }
    MgPlayerMain(obj);
}

// Sets the start values of a player.
void coffinCongestion_PlayerInit(omObjData *obj, s32 player) {
    MgPlayerData *data;
    ComWork *com;
    s32 dir;
    s32 file;
    s32 i;
    s8 character;

    character = gPlayers[player].character;
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[0];
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, dir, file, player, 0x299, 0x299);
    for (i = 2; i < 9; i++) {
        if (coffinCongestion_playerModels[i].file != 0) {
            obj->model[i] = ModelRead3(coffinCongestion_playerModels[i].file, coffinCongestion_playerModels[i].attr);
        }
    }
    for (i = 0; i < 15; i++) {
        MgPlayerMotionRegisterData(obj, coffinCongestion_playerMotions[i].no, dir | coffinCongestion_playerMotions[i].file, coffinCongestion_playerMotions[i].attr, coffinCongestion_playerMotions[i].loopStart);
    }
    coffinCongestion_PlayerHitFlagInit(obj);
    omSetTra(obj, coffinCongestion_playerStartPos.x, coffinCongestion_playerStartPos.y, coffinCongestion_playerStartPos.z);
    data = obj->data;
    MgPlayerMotionParamSet(data, MG_CB_STOMPED, coffinCongestion_PlayerPoundProc);
    MgPlayerMotionParamSet(data, MG_CB_POST_MAIN, coffinCongestion_PlayerChooseProc);
    MgPlayerMotionParamSet(data, MG_CB_STICK_ACTION, coffinCongestion_PlayerLandProc);
    MgPlayerMotionParamSet(data, MG_CB_PRE_MAIN, coffinCongestion_PlayerPushProc);
    com = HuMemAllocTag(sizeof(ComWork), OM_OBJ_TAG);
    HANG_IF(com == NULL);
    memset(com, 0, sizeof(ComWork));
    data->gameWork = (s32)com;
    switch (gPlayers[player].cpu_difficulty) {
        case 0:
            com->level = 0;
            break;
        case 1:
            com->level = 1;
            break;
        case 2:
            com->level = 2;
            break;
        case 3:
            com->level = 3;
            break;
    }
    com->character = character;
}

// Loads the players.
void coffinCongestion_PlayerCreate(void) {
    s32 i;

    MgPhysicsInit();
    omMakeGroup(0, 1);
    coffinCongestion_playerObjs[0] = omGetGroupMemberList(0);
    MgPlayerNum = 0;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    coffinCongestion_playerObjs[0][0] = omAddObj(2, 9, 38, 0, NULL);
    MgPlayerObjs[MgPlayerNum++] = coffinCongestion_playerObjs[0][0];
    coffinCongestion_PlayerInit(coffinCongestion_playerObjs[0][0], i);
    coffinCongestion_playerObjs[0][0]->func = coffinCongestion_PlayerMain;
}

// Removes the players.
void coffinCongestion_PlayerKill(void) {
    omDelObj(omGetGroupMember(0, 0));
}

// X position of a player.
f32 coffinCongestion_PlayerPosXGet(void) {
    return coffinCongestion_playerObjs[0][0]->trans.x;
}

// Clears the work of the game.
void coffinCongestion_GameWorkInit(void) {
    coffinCongestion_game.mode = 0;
    coffinCongestion_game.nextMode = 0;
    coffinCongestion_game.step = 0;
    coffinCongestion_game.timer = 0;
    MgPlayStatGameSet();
    MgPlayStatUpdate();
}

// Creates the sprites.
u16 coffinCongestion_SpriteCreate(s32 file, u32 no) {
    s16 id;

    HANG_IF(no >= 2);
    id = InitEspriteSlot(espFileLoad(file), 0, 0);
    coffinCongestion_cameraSetup[no].espId = id;
    HANG_IF(id == -1);
    espDispOff(coffinCongestion_cameraSetup[no].espId);
    return espData[coffinCongestion_cameraSetup[no].espId].sprGrp;
}

// Stores the state of the controllers.
void coffinCongestion_PadSave(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        coffinCongestion_padSaves[i].stickX = HuPadStkX[i];
        coffinCongestion_padSaves[i].stickY = HuPadStkY[i];
        coffinCongestion_padSaves[i].hold = HuPadBtn[i];
        coffinCongestion_padSaves[i].press = HuPadBtnDown[i];
    }
}

// Puts the stored state of the controllers back.
void coffinCongestion_PadRestore(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HuPadStkX[i] = coffinCongestion_padSaves[i].stickX;
        HuPadStkY[i] = coffinCongestion_padSaves[i].stickY;
        HuPadBtn[i] = coffinCongestion_padSaves[i].hold;
        HuPadBtnDown[i] = coffinCongestion_padSaves[i].press;
    }
}

// Clears the state of the controllers.
void coffinCongestion_PadClear(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HuPadStkX[i] = HuPadStkY[i] = 0;
        HuPadBtnDown[i] = HuPadBtn[i] = 0;
    }
}

// Step: clears the result and fades in.
void coffinCongestion_ModeStart(omObjData *obj) {
    switch (coffinCongestion_game.step) {
        case 0:
            coffinCongestion_game.unk08 = 0;
            coffinCongestion_game.time = 300;
            coffinCongestion_game.frame = 0;
            coffinCongestion_game.step = 1;
            coffinCongestion_game.item = -1;
            coffinCongestion_game.winner = -1;
            gPlayers[0].coins_mg_bonus = -1;
            gPlayers[1].coins_mg_bonus = -1;
            gPlayers[2].coins_mg_bonus = -1;
            gPlayers[3].coins_mg_bonus = -1;
            InitFadeIn(0, 16);
            PlayMusic(0x28);
            break;
        case 1:
            if (WipeStatGet() == 0) {
                coffinCongestion_game.timer = 76;
                coffinCongestion_game.step++;
            }
            break;
        case 2:
            if (coffinCongestion_game.timer-- < 0) {
                coffinCongestion_game.step++;
            }
            break;
        case 3:
            MgPlayStatInitSet();
            coffinCongestion_ModeSet(MODE_INTRO);
            coffinCongestion_game.timer = 0;
            break;
    }
}

// Step: the items and Koopa Kid come, the lids close.
void coffinCongestion_ModeIntro(omObjData *obj) {
    switch (coffinCongestion_game.step) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            coffinCongestion_PhaseSet(coffinCongestion_introPhases[coffinCongestion_game.step]);
            if (coffinCongestion_game.step == 2) {
                coffinCongestion_ItemStart();
            } else if (coffinCongestion_game.step == 3) {
                coffinCongestion_KoopaKidStart();
            }
            if (coffinCongestion_game.timer++ > coffinCongestion_introTimes[coffinCongestion_game.step]) {
                coffinCongestion_game.timer = 0;
                coffinCongestion_game.step++;
            }
            break;
        case 7:
            coffinCongestion_ModeSet(MODE_SHUFFLE_START);
            break;
    }
}

// Step: goes on to the shuffle.
void coffinCongestion_ModeShuffleStart(void) {
    coffinCongestion_ModeSet(MODE_SHUFFLE);
}

// Step: the five shuffles, then "START".
void coffinCongestion_ModeShuffle(omObjData *obj) {
    switch (coffinCongestion_game.step) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            coffinCongestion_PhaseSet(coffinCongestion_shufflePhases[coffinCongestion_game.step]);
            if (coffinCongestion_game.timer++ > coffinCongestion_shuffleTimes[coffinCongestion_shuffleNo][coffinCongestion_game.step]) {
                coffinCongestion_game.timer = 0;
                coffinCongestion_game.step++;
            }
            break;
        case 5:
            coffinCongestion_PhaseSet(coffinCongestion_shufflePhases[coffinCongestion_game.step]);
            if (coffinCongestion_game.timer++ > coffinCongestion_shuffleTimes[coffinCongestion_shuffleNo][coffinCongestion_game.step]) {
                coffinCongestion_game.timer = 0;
                coffinCongestion_shuffleNo++;
                if (coffinCongestion_shuffleNo < 5) {
                    coffinCongestion_game.step = 0;
                } else {
                    HuAudFXStopAll();
                    coffinCongestion_game.step++;
                }
            }
            break;
        case 6:
            GMesCreate(GMES_MES_START_A);
            coffinCongestion_game.step++;
            break;
        case 7:
            if (GMesStatGet() == 0) {
                coffinCongestion_game.step++;
            }
            break;
        case 8:
            GMesCreate(GMES_MES_TIMER, 10, 160, 32);
            coffinCongestion_ModeSet(MODE_CHOOSE);
            break;
    }
}

// Counts the time down.
void coffinCongestion_TimeUpdate(omObjData *obj) {
    coffinCongestion_game.time--;
    GMesTimerValueSet(coffinCongestion_game.time / 30 + 1);
    if (coffinCongestion_game.time < 0) {
        GMesTimerValueSet(0);
        coffinCongestion_ModeSet(MODE_FINISH);
    }
}

// Step: the time is over.
void coffinCongestion_ModeFinish(omObjData *obj) {
    if (coffinCongestion_game.step == 0) {
        GMesCreate(GMES_MES_FINISH_A);
        GMesTimerEnd();
        coffinCongestion_game.step++;
        HuAudSeqFadeOut(60);
    }
}

// Step: shows the result.
void coffinCongestion_ModeResult(omObjData *obj) {
    switch (coffinCongestion_game.step) {
        case 0:
            coffinCongestion_game.timer = 120;
            coffinCongestion_game.step++;
            break;
        case 2:
            if (coffinCongestion_game.item < 0 || coffinCongestion_game.item == ITEM_KOOPA_KID) {
                PlayMusic(0x56);
                GMesCreate(GMES_MES_GAME_OVER);
                coffinCongestion_game.timer = 132;
            } else if (coffinCongestion_game.item != ITEM_BOWSER_BOMB) {
                PlayMusic(0x53);
                GMesCreate(GMES_MES_GOT_ITEM_A, coffinCongestion_game.item);
                coffinCongestion_game.timer = 135;
            } else {
                PlayMusic(0x54);
                GMesCreate(GMES_MES_GOT_ITEM_B, coffinCongestion_game.item);
                coffinCongestion_game.timer = 144;
            }
            coffinCongestion_game.step++;
            break;
        case 1:
        case 3:
            if (--coffinCongestion_game.timer == -1) {
                coffinCongestion_game.step++;
            }
            break;
        case 4:
            if (coffinCongestion_game.item >= 0) {
                if (coffinCongestion_game.item == ITEM_KOOPA_KID) {
                    coffinCongestion_game.item = -1;
                }
                gPlayers[coffinCongestion_game.winner].coins_mg_bonus = coffinCongestion_game.item;
            }
            coffinCongestion_ModeSet(MODE_EXIT);
            coffinCongestion_game.step = 0;
            break;
    }
}

// Step: fades out and leaves.
void coffinCongestion_ModeExit(omObjData *obj) {
    switch (coffinCongestion_game.step) {
        case 0:
            HuAudSeqFadeOut(40);
            InitFadeOut(0, 20);
            coffinCongestion_game.step++;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                coffinCongestion_game.step++;
            }
            break;
        case 2:
            coffinCongestion_PlayerKill();
            coffinCongestion_StageKill();
            Hu3DModelAllKill();
            HmfSprClose();
            omOvlReturnEx(1);
            break;
    }
}

// Runs the step of the game each frame.
void coffinCongestion_Main(omObjData *obj) {
    if (omSysExitReq == 1 && coffinCongestion_game.mode != MODE_EXIT) {
        coffinCongestion_ModeSet(MODE_EXIT);
    }
    coffinCongestion_game.mode = coffinCongestion_game.nextMode;
    if (coffinCongestion_game.mode != MODE_CHOOSE) {
        coffinCongestion_PadSave();
        coffinCongestion_PadClear();
    }
    if ((u16)omPauseChk() + omAllPauseF == 0) {
        coffinCongestion_modeFuncs[coffinCongestion_game.mode](obj);
    }
    coffinCongestion_game.frame++;
}

// Puts the state of the controllers back at the end of a frame.
void coffinCongestion_PadRestoreMain(omObjData *obj) {
    if (coffinCongestion_game.mode != MODE_CHOOSE) {
        coffinCongestion_PadRestore();
    }
}

// Gives a vector the length 1.
void coffinCongestion_VecNormalize(Vec *vec) {
    if (!(HuVecGetLength3F(vec) < 0.1f)) {
        HuVecNormalize3F(vec);
    }
}

// Sets up the drawing of the minigame.
void coffinCongestion_SystemInit(void) {
    omInitObjMan(50, 0);
    omSysObjInit();
    coffinCongestion_GameWorkInit();
}

// NO-EFFECT-REVIEW: pad is never used. The stack frame of the original has 8 more bytes than the other variables need, and
// no variable was found that would need them.
void coffinCongestion_CameraInit(void) {
    s32 i;
    u8 camera;
    s32 pad[2];

    omCameraInit(1);
    for (i = 0; i < 1; i++) {
        camera = omCameraViewAdd();
        ScissorSet(camera, coffinCongestion_cameraSetup[i].scissor[0], coffinCongestion_cameraSetup[i].scissor[1], coffinCongestion_cameraSetup[i].scissor[2], coffinCongestion_cameraSetup[i].scissor[3]);
        ViewportSet(camera, coffinCongestion_cameraSetup[i].viewport[0], coffinCongestion_cameraSetup[i].viewport[1], 511.0f, coffinCongestion_cameraSetup[i].viewport[2], coffinCongestion_cameraSetup[i].viewport[3], 511.0f);
    }
    omOutViewDist = 6000.0f;
    omOutViewBack = 1500.0f;
    HuScrollBgCreate(0x7FDA, coffinCongestion_SpriteCreate(coffinCongestion_cameraSetup[0].file, 0), HuScrollBgDraw, coffinCongestion_cameraSetup[0].fov, &coffinCongestion_cameraSetup[0].pos, &coffinCongestion_cameraSetup[0].at);
    Hu3DCamSetPerspective(0, coffinCongestion_cameraSetup[0].fov, 3500.0f, 5000.0f);
}

// Sets up the lights.
void coffinCongestion_LightInit(void) {
    s32 i;

    HmfLightMaxSet(2);
    for (i = 0; i < 2; i++) {
        HmfLightDirSet(i, coffinCongestion_lightSetup[i].dir[0], coffinCongestion_lightSetup[i].dir[1], coffinCongestion_lightSetup[i].dir[2]);
        HmfLightColorSet(i, coffinCongestion_lightSetup[i].color[0], coffinCongestion_lightSetup[i].color[1], coffinCongestion_lightSetup[i].color[2]);
    }
}

// Creates the objects that run the game.
void coffinCongestion_MainCreate(void) {
    omSetStatBit(omAddObj(0, 0, 0, -1, coffinCongestion_Main), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omSetStatBit(omAddObj(5, 0, 0, -1, coffinCongestion_PadRestoreMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Sets the stick and buttons of a player.
void coffinCongestion_PadSet(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold) {
    HuPadStkX[port] = stickX;
    HuPadStkY[port] = stickY;
    HuPadBtn[port] = hold;
    HuPadBtnDown[port] = press;
}

// Step of the game.
u16 coffinCongestion_ModeGet(void) {
    return coffinCongestion_game.mode;
}

// Sets the step of the game.
void coffinCongestion_ModeSet(u16 mode) {
    HANG_IF(mode >= 8);
    coffinCongestion_game.nextMode = mode;
    coffinCongestion_game.step = 0;
}

// Process of the game, unused in the game.
Process *coffinCongestion_MainProcessGet() {
    return coffinCongestion_mainProcess;
}

// A value of the game work that is always 0, unused in the game.
s16 coffinCongestion_ModeStateGet(void) {
    return coffinCongestion_game.unk08;
}

// Stores the result.
void coffinCongestion_ResultSet(s16 player, s16 item) {
    coffinCongestion_game.item = item;
    coffinCongestion_game.winner = player;
    coffinCongestion_ModeSet(MODE_FINISH);
}

// What was in the chosen coffin, -1 before the choice.
s16 coffinCongestion_ItemGet(void) {
    return coffinCongestion_game.item;
}
