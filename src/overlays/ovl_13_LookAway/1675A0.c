/*
 * Look Away, one against three: the game itself.
 * After a countdown all players turn their heads up, down, left or right. A player of the team who looks the same way
 * as the lone player is caught. Five lamps count the rounds; the lone player wins when all three are caught.
 * lookAway_gamePhase: wait, start, play, finish, result. Objects: band between the pictures, countdown, mark sprites,
 * lamps, the four heads.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "types.h"
#include "game/mgactor.h"
#include "game/mgobj.h"
#include "game/audio.h"
#include "game/gamemes.h"
#include "game/data.h"
#include "overlays/ovl_13.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

typedef struct LookAxis {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 accel;
    /* 0x08 */ f32 jerk;
} LookAxis;

/* direction a head looks in: 0 front, 1 up, 2 right, 3 down, 4 left */
typedef struct LookHead {
    /* 0x00 */ u8 dir;
    /* 0x01 */ u8 lastDir;
    /* 0x02 */ u8 prevDir;
    /* 0x03 */ u8 done;
    /* 0x04 */ LookAxis axis[2];
} LookHead; // sizeof 0x1C

typedef struct LookAngle {
    /* 0x00 */ f32 y;
    /* 0x04 */ f32 x;
} LookAngle;

/* bits in lookAway_flags */
enum {
    LOOK_COUNT_3 = 1,      // the countdown sprites that have been started
    LOOK_COUNT_2 = 2,
    LOOK_COUNT_1 = 4,
    LOOK_LIGHTS_ON = 0x10,
    LOOK_LIGHTS_OFF = 0x20,
    LOOK_SOLO_WINS = 0x40,
    LOOK_TEAM_WINS = 0x80,
    LOOK_CAUGHT = 0x100    // somebody has been caught in this round
};

/* phase of the game, in lookAway_gamePhase */
enum { LOOK_WAIT, LOOK_START, LOOK_PLAY, LOOK_FINISH, LOOK_RESULT, LOOK_EXIT };

/* what a player does (unk20 of the actor) */
enum {
    PLAYER_WAIT,
    PLAYER_SHAKE,    // shakes the head until the end of the countdown
    PLAYER_CHOOSE,   // can turn the head
    PLAYER_LOOK,     // the choice is fixed
    PLAYER_COMPARE,
    PLAYER_NEXT,
    PLAYER_CAUGHT,   // looked in the same direction, becomes smaller
    PLAYER_REST,
    PLAYER_END,
    PLAYER_WIN,
    PLAYER_LOSE,     // spins and becomes smaller
    PLAYER_GONE
};

/* the sprites of the countdown; the last three show which players of the team have been caught (flags 1) */
/* LookMark.state: a sprite of the countdown or the call */
enum {
    MARK_HIDDEN,
    MARK_POP,
    MARK_WAIT,
    MARK_SHOWN,
};

typedef struct LookMark {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 flags;
    /* 0x02 */ u8 size;
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 angle;
} LookMark; // sizeof 0xC

/* LookLamp.state */
enum {
    LAMP_OFF,
    LAMP_ON,
    LAMP_GO_OUT,
    LAMP_OUT,
};

typedef struct LookLamp {
    /* 0x00 */ s16 model;
    /* 0x02 */ u8 state;
    /* 0x04 */ f32 alpha;
    /* 0x08 */ f32 scale;
} LookLamp; // sizeof 0xC

typedef struct LookSpritePos {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} LookSpritePos;

extern u16 lookAway_gamePhase; // phase of the game
extern s16 lookAway_exitTimer; // time after the last message in the Mini-Game Coaster
extern HuSprRes *lookAway_BandPicture;
extern const s16 lookAway_StartText[]; // a word in the characters of the game font
extern s16 lookAway_FaceAnim[];
extern void *lookAway_FaceData[][16];
extern char *lookAway_FaceNames[];
extern s16 lookAway_gameTimer; // timer of the phase
extern u16 lookAway_roundNum; // rounds that are left
extern u16 lookAway_missNum; // rounds in a row in which nobody was caught
extern u16 lookAway_caughtNum; // players that have been caught
extern u16 lookAway_countTimer; // time that is left in a round
extern u16 lookAway_flags; // bits of the game
extern LookMark lookAway_Marks[15];
extern LookLamp lookAway_Lamps[10];
extern LookHead lookAway_headData[4]; // the four heads
extern Vec lookAway_StartPos[];
extern LookSpritePos lookAway_MarkPos[];
extern s32 lookAway_IsCameraSet;
extern u16 lookAway_HeadFiles[];
extern s16 lookAway_MotionDirs[];
extern u16 lookAway_FaceFiles[];
extern LookMark lookAway_PlayerMarks[4];
extern LookHead lookAway_Heads[3];

int abs(int);
void lookAway_SystemInit(void);
void lookAway_BandInit(omObjData *obj);
void lookAway_CountInit(omObjData *obj);
void lookAway_LampInit(omObjData *obj);
void lookAway_StageInit(omObjData *obj);
void lookAway_BandDraw(Gfx **gfxp, s32, s32);
void lookAway_MesWait(omObjData *obj);
void lookAway_GameKill(omObjData *obj);
void lookAway_GameLeave(omObjData *obj);
void lookAway_GameInit(omObjData *obj);
void lookAway_ExitRequestCheck(omObjData *obj);
void lookAway_PlayerMain(omObjData *obj);
void lookAway_OvlEntry(void);
u8 lookAway_RandomUnused(u8 num, u64 *used);
void lookAway_StageMain(omObjData *obj);
void lookAway_BandMain(omObjData *);
void lookAway_CountMain(omObjData *obj);
void lookAway_MarkMain(omObjData *obj);
void lookAway_MarkInit(omObjData *obj);
void lookAway_LampMain(omObjData *obj);
u8 lookAway_StickDirGet(s8 stickX, s8 stickY);
void lookAway_HeadMain(omObjData *obj, LookHead *head);
u8 lookAway_HeadStop(omObjData *obj);
u8 lookAway_HeadMoveCheck(void);
void lookAway_FaceSet(omObjData *obj, u8 anim);
u16 lookAway_ComWaitGet(omObjData *obj);
void lookAway_PlayerInit(omObjData *obj);
void lookAway_MesFinish(omObjData *obj);
void lookAway_MesStart(omObjData *obj);
void lookAway_GameMain(omObjData *obj);

// Starts the minigame.
void lookAway_OvlEntry(void) {
    lookAway_SystemInit();
}

// Clears the input of a player.
void lookAway_PadClear(u8 player) {
    HuPadBtn[gPlayers[player].port] = 0;
    HuPadBtnDown[gPlayers[player].port] = 0;
    HuPadStkX[gPlayers[player].port] = 0;
    HuPadStkY[gPlayers[player].port] = 0;
}

/* chooses one of the numbers that are not used yet */
u8 lookAway_RandomUnused(u8 num, u64 *used) {
    u8 count = num;
    u8 i = count;
    u8 no;
    u64 bits;

    for (bits = *used; bits != 0; bits >>= 1) {
        if (bits & 1) {
            i--;
        }
    }
    no = rand8() % i;
    bits = *used;
    for (i = 0; i < count; bits >>= 1, i++) {
        if (bits & 1) {
            continue;
        }
        if (no-- == 0) {
            break;
        }
    }
    i = (i < count) ? i : 0;
    *used |= 1 << i;
    return i;
}

// Sets both cameras once.
void lookAway_CameraInit(void) {
    s32 i;

    if (lookAway_IsCameraSet == 0) {
        lookAway_IsCameraSet = 1;
        for (i = 0; i < 2; i++) {
            Hu3DCamSetPerspective(i, 20.0f, 80.0f, 8000.0f);
            CZoomM[i] = 1000.0f;
            CRotM[i].x = 360.0f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 0.0f;
            CenterM[i].z = 0.0f;
        }
    }
}

// The light behind the players.
void lookAway_StageMain(omObjData *obj) {
    MgActor *actor = &lookAway_actorData[4];
    f32 scale;

    if (lookAway_gamePhase >= LOOK_FINISH) {
        if (actor->workF[0] <= 4.2f) {
            if (actor->workF[1] <= 0.14f) {
                actor->workF[1] += 0.02f;
            }
            actor->workF[0] += actor->workF[1];
            scale = actor->workF[0] + 0.8f;
            Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
        }
    } else if (lookAway_flags & LOOK_LIGHTS_ON) {
        Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, 0);
        HmfModelData[obj->model[1]].rot.z += 1.0f;
        if ((u16)actor->unk20 != 0) {
            actor->workF[0] -= 0.01f;
            if (actor->workF[0] <= 0.0f) {
                actor->workF[0] = 0.0f;
                actor->unk20 ^= 1;
            }
        } else {
            actor->workF[0] += 0.01f;
            if (actor->workF[0] >= 0.4f) {
                actor->workF[0] = 0.4f;
                actor->unk20 ^= 1;
            }
        }
        scale = actor->workF[0] + 0.8f;
        Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    } else if (lookAway_flags & LOOK_LIGHTS_OFF) {
        Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    }
}

// Loads the stage.
void lookAway_StageInit(omObjData *obj) {
    MgActor *actor = &lookAway_actorData[4];
    MgObjWork *work;

    lookAway_Anims[0] = espFileLoad(0x230000);
    actor->sprite = SprCreate(1, 0);
    SprAttrReset(actor->sprite, 0, -1);
    SprScaleSet(actor->sprite, 0, 1.0f, 1.0f);
    SprAnimSet(actor->sprite, 0, lookAway_Anims[0], 0);
    SprBankSet(actor->sprite, 0, 0);
    SprAttrSet(actor->sprite, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_BACK);
    SprPosSet(actor->sprite, 0, 160, 120);
    HuSprAnmModeSet(actor->sprite, 0, HUSPR_ANM_STOP);
    SprPrioSet(actor->sprite, 0, 0xFFF0);
    obj->model[0] = ModelRead3(0x230002, 0x2B9);
    obj->model[1] = ModelRead3(0x230003, 0x2B9);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    obj->trans.y = -10.0f;
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgObjBoxSet(MgFloorObjs[0], 0.0f, -550.0f, -500.0f, 550.0f, 500.0f);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 1);
    actor->workF[0] = 0.2f;
    actor->workF[1] = -0.1f;
    obj->func = lookAway_StageMain;
}

// Adds the stage.
void lookAway_StageCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    lookAway_actorData[4].obj = omAddObj(10, 2, 2, -1, lookAway_StageInit);
}

// Draws the band between the two pictures.
void lookAway_BandDraw(Gfx **gfxp, s32 camera, s32 layer) {
    Gfx *gfx = *gfxp;
    s32 i;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
    gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, lookAway_BandPicture->palette);
    for (i = 0; i < 48; i += 4) {
        gDPLoadTextureTile(gfx++, lookAway_BandPicture->firstPixels, G_IM_FMT_RGBA, G_IM_SIZ_8b, 320, 0, 0, i, 319, i + 4, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, 0, (i + 96) << 2, 320 << 2, (i + 100) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// Does nothing.
void lookAway_BandMain(omObjData *obj) {
}

// Loads the band between the two pictures.
void lookAway_BandInit(omObjData *obj) {
    lookAway_Anims[1] = espFileLoad(0x230001);
    lookAway_BandPicture = SprAnimGet(lookAway_Anims[1]);
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, lookAway_BandDraw, 2), 1);
    obj->func = lookAway_BandMain;
}

// Adds the band.
void lookAway_BandCreate(void) {
    lookAway_actorData[5].obj = omAddObj(10, 0, 0, -1, lookAway_BandInit);
}

// Counts down the time of a round.
void lookAway_CountMain(omObjData *obj) {
    if (lookAway_gamePhase == LOOK_PLAY) {
        if (lookAway_countTimer != 0) {
            lookAway_countTimer--;
        }
    }
}

// Sets the time of a round.
void lookAway_CountInit(omObjData *obj) {
    lookAway_countTimer = 150;
    obj->func = lookAway_CountMain;
}

// Adds the countdown.
void lookAway_CountCreate(void) {
    lookAway_actorData[6].obj = omAddObj(100, 0, 0, -1, lookAway_CountInit);
}

// Sets one sprite of the countdown.
void lookAway_MarkSet(MgActor *actor, s16 no, u16 anim, u16 x, u16 y) {
    lookAway_Anims[(u16)(no + 5)] = anim;
    SprAnimSet(actor->sprite, no, anim, 0);
    SprAttrSet(actor->sprite, no, 0x100C);
    SprPosSet(actor->sprite, no, x, y);
    SprPrioSet(actor->sprite, no, 0xFFF4);
}

// Moves the sprites of the countdown.
void lookAway_MarkMain(omObjData *obj) {
    MgActor *actor = &lookAway_actorData[7];
    LookMark *mark;
    f32 scale;
    s16 start;
    s16 i;

    for (i = 0; i < 15; i++) {
        mark = &lookAway_Marks[i];
        start = FALSE;
        switch (mark->state) {
            case MARK_HIDDEN:
                if (lookAway_countTimer < 41 && !(lookAway_flags & LOOK_COUNT_3)) {
                    if (i == 8 || i == 9) {
                        start = TRUE;
                        if (i == 9) {
                            lookAway_flags |= LOOK_COUNT_3;
                        }
                    }
                } else if (lookAway_countTimer < 26 && !(lookAway_flags & LOOK_COUNT_2)) {
                    if (i == 7 || i == 10) {
                        start = TRUE;
                        if (i == 10) {
                            lookAway_flags |= LOOK_COUNT_2;
                        }
                    }
                } else if (lookAway_countTimer < 11 && !(lookAway_flags & LOOK_COUNT_1)) {
                    if (i == 6 || i == 11) {
                        start = TRUE;
                        if (i == 11) {
                            lookAway_flags |= LOOK_COUNT_1;
                        }
                    }
                }
                if (start) {
                    SprAttrReset(actor->sprite, i, HUSPR_ATTR_DISPOFF);
                    mark->state = MARK_POP;
                }
                break;
            case MARK_POP:
                mark->angle += 20.0f;
                if (mark->angle > 180.0f) {
                    mark->angle = 0.0f;
                    mark->state = MARK_HIDDEN;
                    SprAttrSet(actor->sprite, i, HUSPR_ATTR_DISPOFF);
                }
                scale = mark->scale + sind(mark->angle) / 2.0;
                SprScaleSet(actor->sprite, i, scale, scale);
                break;
            case MARK_WAIT:
                if (mark->flags & 1) {
                    SprAttrReset(actor->sprite, i, HUSPR_ATTR_DISPOFF);
                    mark->state = MARK_SHOWN;
                }
                break;
        }
    }
}

// Loads the sprites of the countdown.
void lookAway_MarkInit(omObjData *obj) {
    MgActor *actor = &lookAway_actorData[7];
    LookMark *mark = lookAway_Marks;
    u16 file[6] = { 4, 5, 6, 7, 8, 9 };
    u8 fileNo[12] = { 0, 2, 4, 4, 2, 0, 1, 3, 5, 5, 3, 1 };
    s16 anim;
    s16 i;

    actor->sprite = SprCreate(15, 0);
    for (i = 0; i < 12; i++, mark++) {
        anim = espFileLoad(file[fileNo[i]] | 0x230000);
        lookAway_MarkSet(actor, i, anim, lookAway_MarkPos[i % 6].x, lookAway_MarkPos[i % 6].y);
        mark->scale = 1.0f;
        SprScaleSet(actor->sprite, i, 1.0f, 1.0f);
        if (i >= 6) {
            SprAttrSet(actor->sprite, i, HUSPR_ATTR_DISPOFF);
        }
    }
    anim = espFileLoad(0x23000A);
    for (; i < 15; i++, mark++) {
        lookAway_MarkSet(actor, i, anim, lookAway_MarkPos[i - 6].x, lookAway_MarkPos[i - 6].y);
        mark->scale = 1.0f;
        SprScaleSet(actor->sprite, i, 1.0f, 1.0f);
        SprAttrSet(actor->sprite, i, HUSPR_ATTR_DISPOFF);
        mark->state = MARK_WAIT;
    }
    obj->func = lookAway_MarkMain;
}

// Adds the sprites of the countdown.
void lookAway_MarkCreate(void) {
    memset(lookAway_Marks, 0, sizeof(LookMark) * 15);
    lookAway_actorData[7].obj = omAddObj(150, 0, 0, -1, lookAway_MarkInit);
}

// The five lamps that count the rounds.
void lookAway_LampMain(omObjData *obj) {
    LookLamp *lamp = lookAway_Lamps;
    s16 i;

    for (i = 0; i < 10; i++, lamp++) {
        switch (lamp->state) {
            case LAMP_OFF:
                if (lookAway_flags & LOOK_LIGHTS_ON) {
                    HmfSprAttrChange(lamp->model, HMFSPR_ATTR_STOP, 0);
                    HmfSprAttrChange(lamp->model, HMFSPR_ATTR_HOLD, 0);
                    HmfSprRestart(lamp->model);
                    lamp->state = LAMP_ON;
                }
                if (lookAway_roundNum != 5) {
                    if (lookAway_roundNum == 0 || lookAway_roundNum == i || lookAway_roundNum + 5 == i) {
                        lamp->alpha = 250.0f;
                        lamp->state = LAMP_GO_OUT;
                        HuAudFXPlay(0x1B7);
                    }
                }
                break;
            case LAMP_ON:
                if (lookAway_flags & LOOK_LIGHTS_OFF) {
                    HmfSprAttrChange(lamp->model, HMFSPR_ATTR_HOLD, HMFSPR_ATTR_HOLD);
                    lamp->state = LAMP_OFF;
                }
                break;
            case LAMP_GO_OUT:
                lamp->alpha -= 25.0f;
                lamp->scale -= 0.1f;
                Hu3DModelScaleSet(HmfSprData[lamp->model].model, 1.0f, lamp->scale, 1.0f);
                HmfSprAlphaSet(lamp->model, lamp->alpha);
                if (lamp->scale <= 0.0f) {
                    lamp->state = LAMP_OUT;
                    Hu3DModelAttrChange(HmfSprData[lamp->model].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                break;
        }
    }
}

// Loads the lamps and their shadows.
void lookAway_LampInit(omObjData *obj) {
    Vec pos[10] = {
        { -70.0f, 10.0f, 300.0f },
        { -35.0f, 15.0f, 300.0f },
        { 0.0f, 16.0f, 300.0f },
        { 35.0f, 15.0f, 300.0f },
        { 70.0f, 10.0f, 300.0f },
        { -70.0f, 10.0f, 290.0f },
        { -35.0f, 15.0f, 290.0f },
        { 0.0f, 16.0f, 290.0f },
        { 35.0f, 15.0f, 290.0f },
        { 70.0f, 10.0f, 290.0f },
    };
    LookLamp *lamp = lookAway_Lamps;
    void *data;
    s16 lampAnim;
    s16 shadowAnim;
    u16 model;
    s16 i;

    memset(lookAway_Lamps, 0, sizeof(LookLamp) * 10);
    data = DataRead(0x23000B);
    shadowAnim = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0x23000C);
    lampAnim = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    for (i = 0; i < 10; i++, lamp++) {
        if (i < 5) {
            model = HmfSprModelCreate((void *)-1, 0x2A4, 0x10);
            HmfSprColorSet(model, 0xFF, 0xFF, 0xFF);
            HmfSprData[(s16)model].texture = lampAnim;
        } else {
            model = HmfSprModelCreate((void *)-1, 0x2A4, 0x10);
            HmfSprColorSet(model, 0, 0, 0);
            HmfSprData[(s16)model].texture = shadowAnim;
        }
        Hu3DModelAttrChange(HmfSprData[(s16)model].model, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(HmfSprData[(s16)model].model, pos[i].x, pos[i].y, pos[i].z);
        Hu3DModelCameraSet(HmfSprData[(s16)model].model, 2);
        lamp->scale = 1.0f;
        lamp->alpha = 1.0f;
        Hu3DModelScaleSet(HmfSprData[(s16)model].model, 1.0f, 1.0f, 1.0f);
        HmfSprAttrChange(model, HMFSPR_ATTR_STOP, HMFSPR_ATTR_STOP);
        lamp->model = model;
    }
    obj->func = lookAway_LampMain;
}

// Adds the lamps.
void lookAway_LampCreate(void) {
    lookAway_actorData[8].obj = omAddObj(110, 0, 0, -1, lookAway_LampInit);
}

// Direction of the stick.
u8 lookAway_StickDirGet(s8 stickX, s8 stickY) {
    s32 dir;

    if (stickX != 0 || stickY != 0) {
        if (abs(stickX) >= abs(stickY)) {
            dir = (stickX > 0) ? 2 : 4;
        } else {
            dir = (stickY > 0) ? 1 : 3;
        }
    } else {
        dir = 0;
    }
    return dir;
}

/* turns a head to an angle, faster and faster */
void lookAway_HeadTurn(LookHead *head, u8 axisNo, f32 *value, f32 target) {
    LookAxis *axis = &head->axis[axisNo];
    u8 done = FALSE;

    head->done = FALSE;
    if (*value != target) {
        if (head->dir == head->prevDir) {
            *value += axis->speed;
            axis->speed += axis->accel;
            if (axis->speed > 0.0f) {
                if (axis->speed > 25.0f) {
                    axis->speed = 25.0f;
                    axis->accel = axis->jerk = 0.0f;
                }
            } else if (axis->speed < -25.0f) {
                axis->speed = -25.0f;
                axis->accel = axis->jerk = 0.0f;
            }
            axis->accel += axis->jerk;
            if (axis->speed > 0.0f) {
                if (*value >= target) {
                    done = TRUE;
                }
            } else {
                if (*value <= target) {
                    done = TRUE;
                }
            }
        } else if (*value > target) {
            axis->speed = -6.0f;
            axis->accel = 0.0f;
            axis->jerk = -4.0f;
        } else {
            axis->speed = 6.0f;
            axis->accel = 0.0f;
            axis->jerk = 4.0f;
        }
    } else {
        done = TRUE;
    }
    if (done) {
        *value = target;
        axis->speed = axis->accel = axis->jerk = 0.0f;
        head->done = TRUE;
    }
}

const char lookAway_FaceName5[] = "c005l_0_DEF";
const char lookAway_FaceName4[] = "c004l_0_DEF";
const char lookAway_FaceName3[] = "c003l_0_DEF";
const char lookAway_FaceName2[] = "c002l_0_DEF";
const char lookAway_FaceName1[] = "c001l_0_DEF";
const char lookAway_FaceName0[] = "c000l_0_DEF";

// Turns a head to the direction that it looks in.
void lookAway_HeadMain(omObjData *obj, LookHead *head) {
    LookAngle angle[5] = { { 0.0f, 0.0f }, { 0.0f, -45.0f }, { 90.0f, 0.0f }, { 0.0f, 45.0f }, { -90.0f, 0.0f } };
    f32 rotY = (head->dir + angle)->y;
    f32 rotX = (head->dir + angle)->x;

    if (obj->work[1] == 0) {
        rotX += 10.0f;
    }
    lookAway_HeadTurn(head, 0, &obj->rot.y, rotY);
    lookAway_HeadTurn(head, 1, &obj->rot.x, rotX);
}

// Shakes a head.
void lookAway_HeadShake(omObjData *obj) {
    MgActor *actor = &lookAway_actorData[obj->work[1]];

    if (actor->unk22 != 0) {
        obj->rot.z += 3.5f;
        if (obj->rot.z >= 22.5) {
            obj->rot.z = 22.5f;
            actor->unk22 ^= 1;
        }
    } else {
        obj->rot.z -= 3.5f;
        if (obj->rot.z <= -22.5) {
            obj->rot.z = -22.5f;
            actor->unk22 ^= 1;
        }
    }
}

// Stops the shaking in the middle.
u8 lookAway_HeadStop(omObjData *obj) {
    u8 done = FALSE;
    f32 oldRot;
    f32 newRot;

    if (obj->rot.z != 0.0f) {
        oldRot = obj->rot.z;
        lookAway_HeadShake(obj);
        newRot = obj->rot.z;
        if (((oldRot > 0.0f) & (newRot < 0.0f)) || ((oldRot < 0.0f) & (newRot > 0.0f))) {
            obj->rot.z = 0.0f;
            done = TRUE;
        }
    } else {
        done = TRUE;
    }
    return done;
}

/* whether a head still moves. The loop looks at the first head four times, as in the game */
u8 lookAway_HeadMoveCheck(void) {
    u8 moving = FALSE;
    u8 i;

    for (i = 0; i < 4; i++) {
        if (lookAway_headData[0].done == 0) {
            moving = TRUE;
        }
    }
    return moving;
}

// Starts an animation of a head.
void lookAway_FaceSet(omObjData *obj, u8 anim) {
    s8 chr = gPlayers[obj->work[0]].character;

    HmfAnimKill(lookAway_FaceAnim[obj->work[1]]);
    lookAway_FaceAnim[obj->work[1]] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, lookAway_FaceData[obj->work[1]][anim], 0, lookAway_FaceNames[chr]);
}

// Time until a computer player turns the head again.
u16 lookAway_ComWaitGet(omObjData *obj) {
    u16 base[4] = { 20, 11, 7, 4 };
    u16 range[4] = { 10, 8, 5, 4 };
    u8 level = gPlayers[obj->work[0]].cpu_difficulty;

    return rand8() % range[level] + base[level];
}

// A player.
void lookAway_PlayerMain(omObjData *obj) {
    u16 pan[3] = { 0x20, 0x40, 0x60 };
    MgActor *actor = &lookAway_actorData[obj->work[1]];
    LookHead *head = &lookAway_headData[obj->work[1]];
    u8 idleAnim[3] = { 0, 14, 15 };
    u8 missAnim[5] = { 4, 4, 4, 4, 4 };
    u8 escapeAnim[5] = { 1, 1, 1, 1, 1 };
    f32 size[5] = { 0.8f, 0.6f, 0.4f, 0.2f, 0.1f };
    u8 rate[4] = { 0, 10, 20, 20 };
    MgActor *other;
    omObjData *otherObj;
    LookMark *mark;
    s8 num = 0;
    u64 used;
    f32 scale;
    s32 isLost;
    u8 anim;
    u8 dir;
    u8 i;

    switch ((u16)actor->unk20) {
        case PLAYER_WAIT:
            if (lookAway_gamePhase == LOOK_PLAY) {
                if (obj->work[1] == 0) {
                    lookAway_countTimer = 150;
                    lookAway_flags = 0;
                    PlayMusic(0x31);
                    HuAudSeqMasterVolSet(0x7F);
                    lookAway_flags |= LOOK_LIGHTS_ON;
                }
                actor->unk20 = PLAYER_SHAKE;
            }
            break;
        case PLAYER_SHAKE:
            lookAway_HeadShake(obj);
            if (lookAway_countTimer <= 45) {
                actor->unk20 = PLAYER_CHOOSE;
                actor->unk24 = 0;
                actor->unk26 = lookAway_ComWaitGet(obj);
                actor->unk28 = 10;
            }
            break;
        case PLAYER_CHOOSE:
            if (obj->work[1] == 0 && lookAway_countTimer == 0 && (lookAway_flags & LOOK_LIGHTS_ON)) {
                lookAway_flags ^= LOOK_LIGHTS_ON;
                lookAway_flags |= LOOK_LIGHTS_OFF;
            }
            if (lookAway_HeadStop(obj)) {
                head->prevDir = head->dir;
                if (actor->comF != 0) {
                    if (lookAway_caughtNum < 2 && lookAway_countTimer == 0 && actor->unk28 == 0) {
                        if (rand8() % 100 < rate[gPlayers[obj->work[0]].cpu_difficulty]) {
                            num = 1;
                            if (obj->work[1] != 0) {
                                if (lookAway_headData[0].dir == head->dir) {
                                    used = 1 << lookAway_headData[0].dir;
                                    head->dir = lookAway_RandomUnused(5, &used);
                                }
                            } else {
                                mark = &lookAway_PlayerMarks[1];
                                used = 0;
                                for (i = 0; i < 3; i++, mark++) {
                                    if (mark->flags & 1) {
                                        used |= 1 << i;
                                    }
                                }
                                if (used != 7) {
                                    head->dir = lookAway_Heads[lookAway_RandomUnused(3, &used)].dir;
                                }
                            }
                        }
                    }
                    if (num == 0) {
                        if (actor->unk26 != 0) {
                            actor->unk26--;
                        } else {
                            actor->unk26 = lookAway_ComWaitGet(obj);
                            head->dir = rand8() % 5;
                        }
                    }
                } else {
                    i = gPlayers[obj->work[0]].port;
                    head->dir = lookAway_StickDirGet(HuPadStkX[i], HuPadStkY[i]);
                }
                lookAway_HeadMain(obj, head);
                if (lookAway_countTimer == 0) {
                    if (actor->unk28 == 0) {
                        actor->unk20 = PLAYER_LOOK;
                        if (obj->work[1] == 0) {
                            HuAudSeqFadeOut(40);
                        }
                    } else {
                        actor->unk28--;
                    }
                }
            }
            break;
        case PLAYER_LOOK:
            head->prevDir = head->dir;
            lookAway_HeadMain(obj, head);
            if (!lookAway_HeadMoveCheck()) {
                if (++actor->unk28 > 20) {
                    head->lastDir = head->dir;
                    actor->unk20 = PLAYER_COMPARE;
                    actor->unk28 = 0;
                    head->dir = 0;
                }
            }
            break;
        case PLAYER_COMPARE:
            lookAway_HeadMain(obj, head);
            head->prevDir = head->dir;
            if (!lookAway_HeadMoveCheck() && obj->work[1] == 0) {
                if (++actor->unk28 > 10) {
                    dir = lookAway_headData[0].lastDir;
                    for (i = 1; i < 4; i++) {
                        other = &lookAway_actorData[i];
                        otherObj = other->obj;
                        mark = &lookAway_PlayerMarks[otherObj->work[1]];
                        if (dir == lookAway_headData[i].lastDir) {
                            other->unk20 = PLAYER_CAUGHT;
                            other->unk28 = 0;
                            if (mark->flags & 1) {
                                lookAway_FaceSet(otherObj, 5);
                            } else {
                                other->unk28 = (num != 0) ? num * 30 : 1;
                                lookAway_caughtNum++;
                                num++;
                            }
                        } else {
                            other->unk20 = PLAYER_NEXT;
                            other->unk28 = 0;
                        }
                    }
                    if (num != 0) {
                        lookAway_FaceSet(obj, 1);
                        lookAway_missNum = 0;
                    } else {
                        lookAway_FaceSet(obj, missAnim[lookAway_missNum]);
                        for (i = 1; i < 4; i++) {
                            other = &lookAway_actorData[i];
                            otherObj = other->obj;
                            mark = &lookAway_PlayerMarks[otherObj->work[1]];
                            if (mark->flags & 1) {
                                lookAway_FaceSet(otherObj, 2);
                            } else {
                                lookAway_FaceSet(otherObj, escapeAnim[lookAway_missNum]);
                                HuAudFXPanSet(CharFXPlayPlayer(0x103, otherObj->work[0]), (s16)pan[otherObj->work[1] - 1]);
                            }
                        }
                        lookAway_missNum++;
                        if (actor->comF == 0) {
                            omVibrate(obj->work[0], 10, 0, 10);
                        }
                    }
                    actor->unk20 = PLAYER_NEXT;
                    actor->unk28 = 30;
                }
            }
            break;
        case PLAYER_NEXT:
            if (obj->work[1] != 0) {
                actor->unk20 = lookAway_actorData[0].unk20;
                if (actor->unk24 == 0 && (lookAway_flags & LOOK_CAUGHT)) {
                    lookAway_FaceSet(obj, (lookAway_PlayerMarks[obj->work[1]].flags & 1) ? 5 : 2);
                    actor->unk24 = 1;
                }
            } else {
                for (i = 1; i < 4; i++) {
                    other = &lookAway_actorData[i];
                    if ((u16)other->unk20 == PLAYER_CAUGHT) {
                        num = 1;
                    }
                }
                if (num == 0) {
                    if (actor->unk28 == 0) {
                        lookAway_roundNum--;
                        if (lookAway_caughtNum >= 3 || lookAway_roundNum == 0) {
                            actor->unk20 = PLAYER_END;
                            lookAway_roundNum = 0;
                        } else {
                            actor->unk20 = PLAYER_REST;
                        }
                    } else {
                        actor->unk28--;
                    }
                }
            }
            break;
        case PLAYER_CAUGHT:
            if (actor->unk28 != 0) {
                if (--actor->unk28 == 0) {
                    lookAway_FaceSet(obj, 5);
                    HuAudFXPanSet(CharFXPlayPlayer(0x111, obj->work[0]), (s16)pan[obj->work[1] - 1]);
                    HuAudFXPlay(0x1B4);
                    lookAway_flags |= LOOK_CAUGHT;
                } else if (actor->unk24 == 0 && (lookAway_flags & LOOK_CAUGHT)) {
                    lookAway_FaceSet(obj, 2);
                    actor->unk24 = 1;
                }
            } else {
                mark = &lookAway_PlayerMarks[obj->work[1]];
                scale = size[mark->size];
                obj->scale.x -= 0.1f;
                obj->scale.y -= 0.1f;
                obj->scale.z -= 0.1f;
                if (obj->scale.x <= scale) {
                    mark->flags |= 1;
                    obj->scale.x = obj->scale.y = obj->scale.z = scale;
                    actor->unk20 = PLAYER_NEXT;
                    mark->size++;
                    if (actor->comF == 0) {
                        omVibrate(obj->work[0], 10, 0, 10);
                    }
                }
            }
            break;
        case PLAYER_REST:
            if (actor->unk28++ > 60) {
                actor->unk20 = PLAYER_WAIT;
                actor->unk22 = 0;
                actor->unk28 = 0;
                if (obj->work[1] != 0) {
                    if (lookAway_PlayerMarks[obj->work[1]].flags & 1) {
                        lookAway_FaceSet(obj, 13);
                    } else {
                        used = 0;
                        anim = 0;
                        for (i = 1; i < 4; i++) {
                            mark = &lookAway_PlayerMarks[i];
                            if (mark->flags & 1) {
                                used |= 1 << (i - 1);
                            }
                        }
                        if (used != 0) {
                            switch (obj->work[1]) {
                                case 1:
                                    if (used & 2) {
                                        anim = 14;
                                        num = 1;
                                    }
                                    break;
                                case 3:
                                    if (used & 2) {
                                        anim = 15;
                                        num = 1;
                                    }
                                    break;
                                case 2:
                                    num = 1;
                                    if (used == 1) {
                                        anim = 15;
                                    } else if (used == 4) {
                                        anim = 14;
                                    } else {
                                        anim = (rand8() & 1) ? 15 : 14;
                                    }
                                    break;
                            }
                        }
                        if (num == 0) {
                            anim = idleAnim[rand8() % 3];
                        }
                        lookAway_FaceSet(obj, anim);
                    }
                } else {
                    lookAway_FaceSet(obj, idleAnim[rand8() % 3]);
                }
            }
            break;
        case PLAYER_END:
            if (!_CheckFlag(FLAG_COASTER) && (lookAway_flags & (LOOK_SOLO_WINS | LOOK_TEAM_WINS))) {
                isLost = (obj->work[1] != 0) ? (lookAway_flags & LOOK_SOLO_WINS) : (lookAway_flags & LOOK_TEAM_WINS);
                anim = isLost ? 7 : 12;
                if (anim == 7) {
                    actor->unk20 = PLAYER_LOSE;
                    actor->workF[0] = (rand8() & 1) ? 15.0f : -15.0f;
                    actor->workF[1] = obj->scale.x;
                    if (actor->comF == 0) {
                        omVibrate(obj->work[0], 10, 0, 10);
                    }
                } else {
                    actor->unk20 = PLAYER_WIN;
                    actor->unk22 = 0;
                    actor->unk28 = 0;
                    actor->workF[0] = obj->trans.y;
                    actor->workF[1] = 0.0f;
                    actor->workF[2] = obj->trans.x;
                    actor->workF[3] = 0.0f;
                    if (obj->work[1] == 0) {
                        CharFXPlayPlayer(0x103, obj->work[0]);
                    } else {
                        HuAudFXPanSet(CharFXPlayPlayer(0x103, obj->work[0]), (s16)pan[obj->work[1] - 1]);
                    }
                }
                lookAway_FaceSet(obj, anim);
            }
            break;
        case PLAYER_WIN:
            if (actor->unk28 != 0) {
                actor->unk28--;
            } else {
                switch (actor->unk22) {
                    case 0:
                        obj->rot.z += 3.5f;
                        if (obj->rot.z >= 22.5f) {
                            obj->rot.z = 22.5f;
                        }
                        actor->workF[3] -= 10.0f;
                        if (actor->workF[3] <= -90.0f) {
                            actor->workF[3] = -90.0f;
                        }
                        break;
                    case 1:
                        obj->rot.z -= 3.5f;
                        if (obj->rot.z <= 0.0f) {
                            obj->rot.z = 0.0f;
                        }
                        actor->workF[3] += 10.0f;
                        if (actor->workF[3] >= 0.0f) {
                            actor->workF[3] = 0.0f;
                        }
                        break;
                    case 2:
                        obj->rot.z -= 3.5f;
                        if (obj->rot.z <= -22.5f) {
                            obj->rot.z = -22.5f;
                        }
                        actor->workF[3] += 10.0f;
                        if (actor->workF[3] >= 90.0f) {
                            actor->workF[3] = 90.0f;
                        }
                        break;
                    case 3:
                        obj->rot.z += 3.5f;
                        if (obj->rot.z >= 0.0f) {
                            obj->rot.z = 0.0f;
                        }
                        actor->workF[3] -= 10.0f;
                        if (actor->workF[3] <= 0.0f) {
                            actor->workF[3] = 0.0f;
                        }
                        break;
                }
                obj->trans.x = actor->workF[2] + sind(actor->workF[3]) * 5.0;
                actor->workF[1] += 20.0f;
                if (actor->workF[1] > 180.0f) {
                    actor->workF[1] = 0.0f;
                    actor->unk28 = 1;
                    actor->unk22 = (actor->unk22 + 1) & 3;
                }
                obj->trans.y = actor->workF[0] + sind(actor->workF[1]) * 5.0;
            }
            break;
        case PLAYER_LOSE:
            obj->rot.z += actor->workF[0];
            actor->workF[1] -= 0.0125f;
            if (actor->workF[1] < 0.0f) {
                actor->workF[1] = 0.0f;
                actor->unk20 = PLAYER_GONE;
            }
            obj->scale.x = obj->scale.y = obj->scale.z = actor->workF[1];
            obj->trans.y += 0.3f;
            break;
        case PLAYER_GONE:
            break;
    }
}

// Loads one player.
void lookAway_PlayerInit(omObjData *obj) {
    MgActor *actor = &lookAway_actorData[obj->work[1]];
    f32 height[6] = { 0.0f, 5.0f, 5.0f, 15.0f, 15.0f, 18.0f };
    Vec *pos;
    s32 dir;
    s8 character = gPlayers[obj->work[0]].character;
    s16 i;

    obj->model[0] = ModelRead3(lookAway_HeadFiles[character] | 0x230000, 0x2A9);
    for (i = 0; i < 16; i++) {
        if (i < 13) {
            dir = lookAway_MotionDirs[character] << 16;
            lookAway_FaceData[obj->work[1]][i] = DataRead(dir | lookAway_FaceFiles[i]);
        } else {
            dir = 0x230000;
            lookAway_FaceData[obj->work[1]][i] = DataRead(lookAway_FaceFiles[(i - 13) * 6 + character + 14] | dir);
        }
    }
    lookAway_FaceAnim[obj->work[1]] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, lookAway_FaceData[obj->work[1]][0], 0, lookAway_FaceNames[character]);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    pos = &lookAway_StartPos[obj->work[1]];
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    if (obj->work[1] == 0) {
        obj->trans.y += height[character];
    }
    obj->scale.x = obj->scale.y = obj->scale.z = 1.25f;
    if (obj->work[1] == 0) {
        obj->rot.x = 10.0f;
    }
    lookAway_PadClear(obj->work[0]);
    actor->comF = gPlayers[obj->work[0]].flags & PLAYER_IS_CPU;
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = lookAway_PlayerMain;
}

static inline MgActor *GetLookActor(s16 actorNo) {
    MgActor *actor = lookAway_actorData;

    return &actor[actorNo];
}

static inline s16 GetLookPlayerNo(s16 no) {
    switch (no) {
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        default:
        case 0:
            return 0;
    }
}

// Adds the four players.
void lookAway_PlayersCreate(void) {
    MgActor *actor = lookAway_actorData;
    MgActor *other;
    omObjData *first;
    omObjData *obj;
    u8 actorNo = 0;
    s16 playerNo;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    playerNo = GetLookPlayerNo(i);
    first = omAddObj(200, 1, 0, -1, lookAway_PlayerInit);
    actor->no = playerNo;
    first->work[0] = playerNo;
    first->work[1] = actorNo;
    actor->obj = first;
    actorNo++;
    for (i = 0; i < 4; i++) {
        if (actor->no != i) {
            s32 no = i;

            other = GetLookActor(actorNo);
            obj = omAddObj(300, 1, 0, -1, lookAway_PlayerInit);
            playerNo = GetLookPlayerNo(no);
            other->no = playerNo;
            obj->work[0] = playerNo;
            obj->work[1] = actorNo;
            other->obj = obj;
            actorNo++;
        }
    }
}

// Counts down after the last message.
void lookAway_MesWait(omObjData *obj) {
    if (lookAway_exitTimer != 0) {
        lookAway_exitTimer--;
    }
}

// Shows the message at the end.
void lookAway_MesFinish(omObjData *obj) {
    if (lookAway_gamePhase == LOOK_FINISH) {
        lookAway_exitTimer = 60;
        GMesCreate(GMES_MES_FINISH_A);
        obj->func = lookAway_MesWait;
        HuAudSeqFadeOut(40);
    }
}

// Shows the message at the start.
void lookAway_MesStart(omObjData *obj) {
    switch (lookAway_gamePhase) {
        case LOOK_START:
            if (lookAway_gameTimer == 0) {
                GMesCreate(GMES_MES_START_A);
                lookAway_gameTimer++;
            }
            break;
        case LOOK_PLAY:
            obj->func = lookAway_MesFinish;
            break;
    }
}

static inline s16 IsLookWinner(omObjData *obj) {
    s16 win = FALSE;

    if (lookAway_flags & LOOK_SOLO_WINS) {
        if (gPlayers[obj->work[0]].group == 0) {
            win = TRUE;
        }
    } else {
        if (gPlayers[obj->work[0]].group != 0) {
            win = TRUE;
        }
    }
    return win;
}

// Gives the winners their coins.
void lookAway_CoinsGive(void) {
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        obj = GetLookActor(i)->obj;
        if (obj != NULL) {
            if (IsLookWinner(obj)) {
                gPlayers[obj->work[0]].coins_mg_bonus = 10;
            }
        }
    }
}

// Leaves the minigame.
void lookAway_GameLeave(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Frees the data after the fade.
void lookAway_GameKill(omObjData *obj) {
    s16 i;
    s16 j;

    if (WipeStatGet() == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                DataClose(lookAway_FaceData[i][j]);
            }
        }
        obj->func = lookAway_GameLeave;
    }
}

// Leaves the minigame from the pause menu.
void lookAway_ExitRequestCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = lookAway_GameKill;
    }
}

// The phases of the game.
void lookAway_GameMain(omObjData *obj) {
    u8 character[4];
    omObjData *playerObj;
    s16 no;
    s16 i;

    switch (lookAway_gamePhase) {
        case LOOK_WAIT:
            if (lookAway_gameTimer++ > 30) {
                lookAway_gamePhase = LOOK_START;
                lookAway_gameTimer = 0;
            }
            break;
        case LOOK_START:
            if (GMesStatGet() == 0) {
                lookAway_gamePhase = LOOK_PLAY;
            }
            break;
        case LOOK_PLAY:
            if (lookAway_roundNum == 0) {
                lookAway_gamePhase = LOOK_FINISH;
                lookAway_gameTimer = 0;
            }
            break;
        case LOOK_FINISH:
            if (GMesStatGet() == 0) {
                if (lookAway_gameTimer < 20) {
                    lookAway_gameTimer++;
                }
                if (lookAway_gameTimer >= 20) {
                    lookAway_gamePhase = LOOK_RESULT;
                    lookAway_gameTimer = 0;
                    lookAway_flags |= (lookAway_caughtNum >= 3) ? LOOK_SOLO_WINS : LOOK_TEAM_WINS;
                    if (!_CheckFlag(FLAG_COASTER)) {
                        no = 0;
                        if (lookAway_flags & LOOK_SOLO_WINS) {
                            character[0] = gPlayers[lookAway_actorData[0].obj->work[0]].character;
                            GMesCreate(GMES_MES_WINNER, character[0]);
                            PlayMusic(0x51);
                            lookAway_gameTimer = 120;
                        } else {
                            for (i = 1; i < 4; i++) {
                                playerObj = GetLookActor(i)->obj;
                                character[no++] = gPlayers[playerObj->work[0]].character;
                            }
                            GMesCreate(GMES_MES_WINNERS_3, character[0], character[1], character[2]);
                            PlayMusic(0x52);
                            lookAway_gameTimer = 168;
                        }
                    }
                    lookAway_CoinsGive();
                }
            }
            break;
        case LOOK_RESULT:
            if (_CheckFlag(FLAG_COASTER)) {
                if (lookAway_exitTimer == 0) {
                    lookAway_gamePhase = LOOK_EXIT;
                }
            } else {
                lookAway_gameTimer--;
                if (lookAway_gameTimer == 0) {
                    lookAway_gamePhase = LOOK_EXIT;
                }
            }
            break;
        case LOOK_EXIT:
            InitFadeOut(0, 20);
            obj->func = lookAway_GameKill;
            break;
    }
    lookAway_CameraInit();
}

// Adds all objects.
void lookAway_GameInit(omObjData *obj) {
    lookAway_ActorInit();
    lookAway_AnimInit();
    lookAway_StageCreate();
    lookAway_BandCreate();
    lookAway_CountCreate();
    lookAway_LampCreate();
    lookAway_MarkCreate();
    lookAway_PlayersCreate();
    InitFadeIn(0, 16);
    obj->func = lookAway_GameMain;
    lookAway_gamePhase = LOOK_WAIT;
    lookAway_gameTimer = 0;
    lookAway_exitTimer = 0;
    lookAway_roundNum = 5;
    lookAway_missNum = 0;
    lookAway_caughtNum = 0;
    lookAway_flags = 0;
    memset(lookAway_headData, 0, sizeof(LookHead) * 4);
    omAddObj(900, 0, 0, -1, lookAway_MesStart);
}

const s16 lookAway_StartText[] = {0x8260, 0x8261, 0x8262, 0};

// Sets up the minigame.
void lookAway_SystemInit(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    HmfSprInit(0x20);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfLightColorSet(0, 0, 0, 0);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 0.0f, 10.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 26.2f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(1, 26.2f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(1000, 0, 0, -1, lookAway_GameInit);
    omAddObj(1000, 0, 0, -1, lookAway_ExitRequestCheck);
    GMesPreload(lookAway_StartText, 0);
    GMesPreload(lookAway_StartText, 1);
}
