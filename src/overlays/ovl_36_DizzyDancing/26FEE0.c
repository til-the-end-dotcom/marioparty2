/*
 * Dizzy Dancing, 4 players. Everybody runs on a turning record and gets dizzy, so the stick no longer points where it
 * should. After a while a music note comes down to the middle; the first player who touches it wins 10 coins.
 * Without a winner the game ends after 30 seconds.
 *
 * Objects: the record, which carries the players, the note, four players and four round bodies in the corners.
 * dizzyDancing_events collects what has happened, dizzyDancing_Main turns that into the next phase.
 *
 * Mario Party 3 has no such minigame.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgactor.h"
#include "game/mgobj.h"
#include "game/audio.h"
#include "game/gamemes.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

// bits of dizzyDancing_events
enum DIZZY_DANCING_EVENT {
    EVENT_LANDED = 1,
    EVENT_NOTE_SHOWN = 2,
    EVENT_READY = 4,
    EVENT_NOTE_TOUCHED = 8,
    EVENT_TIME_UP = 0x10,
    EVENT_ALL_TURNED = 0x20
};

// dizzyDancing_phase
enum DIZZY_DANCING_PHASE {
    PHASE_INTRO, // the players jump onto the record
    PHASE_START,
    PHASE_PLAY,
    PHASE_FINISH, // the note is touched or the time is up
    PHASE_RESULT,
    PHASE_FADE_OUT
};

// actor->unk20 of a player
enum DIZZY_PLAYER_STATE {
    PLAYER_JUMP_START = 1,
    PLAYER_JUMP,
    PLAYER_LANDED, // waits for the note
    PLAYER_READY, // motion before the start
    PLAYER_PLAY,
    PLAYER_STOP, // comes to a stand
    PLAYER_TURN,
    PLAYER_WAIT, // until all have turned
    PLAYER_RESULT
};

// actor->unk20 of the note above the record
enum DIZZY_NOTE_STATE {
    NOTE_WAIT,
    NOTE_COME_DOWN,
    NOTE_SLOW_DOWN,
    NOTE_HANG, // can be touched
    NOTE_RISE, // nobody got it
    NOTE_GONE,
    NOTE_GROW, // somebody got it
    NOTE_VANISH,
    NOTE_TAKEN
};

// actor->unk20 of the record
enum DIZZY_RECORD_STATE {
    RECORD_WAIT,
    RECORD_SPEED_UP,
    RECORD_SLOW_DOWN,
    RECORD_SLOW,
    RECORD_STOP
};

// actor->unk2A of a player: what a computer player does
enum DIZZY_COM_STATE {
    COM_CHOOSE,
    COM_RUN_CIRCLE,
    COM_WAIT,
    COM_JUMP,
    COM_PUNCH, // goes for the nearest player
    COM_POUND_JUMP, // goes for the nearest player and jumps
    COM_POUND,
    COM_RUN_CENTER
};

// results of dizzyDancing_ComChooseAction
enum DIZZY_COM_ACTION {
    ACTION_WAIT,
    ACTION_RUN_CIRCLE,
    ACTION_JUMP,
    ACTION_PUNCH,
    ACTION_POUND,
    ACTION_RUN_CENTER
};

/* what a computer player sees of the others */
typedef struct DizzyCom {
    /* 0x00 */ f32 centerDist;
    /* 0x04 */ f32 centerAngle;
    /* 0x08 */ u16 flags;
    /* 0x0C */ f32 dist[4];
    /* 0x1C */ f32 angle[4];
    /* 0x2C */ f32 height[4];
    /* 0x3C */ s16 stickX;
    /* 0x3E */ s16 stickY;
} DizzyCom; // sizeof 0x40

typedef struct DizzyPose {
    /* 0x00 */ u8 win;
    /* 0x01 */ u8 lose;
} DizzyPose;

extern HuSprRes *dizzyDancing_BackgroundAnim; // picture of the background
extern const s16 dizzyDancing_StartText[]; // text at the start and at the end
extern s32 dizzyDancing_CharDirTbl[]; // folder of the motions of each character
extern u16 dizzyDancing_EndMotionTbl[]; // winning and losing motions
extern s32 dizzyDancing_CameraSetF; // was the camera set
extern f32 dizzyDancing_RecordLastX; // x of the player in the last frame
extern f32 dizzyDancing_RecordLastZ; // z of the player in the last frame
extern f32 dizzyDancing_RecordRadiusX; // size of the area of the record
extern f32 dizzyDancing_RecordRadiusZ; // size of the area of the record
extern f32 dizzyDancing_NoteAngle; // angle at which the note floats
extern f32 dizzyDancing_NoteRot; // rotation of the note
extern Vec dizzyDancing_PlayerPos[]; // where the players start
extern s16 dizzyDancing_EndWait; // frames until the text at the end
extern u8 dizzyDancing_MainF; // did the main part start
extern s16 dizzyDancing_TimeLeft; // frames until the minigame is over
extern u16 dizzyDancing_phase;
extern u16 dizzyDancing_events;
extern s16 dizzyDancing_timer;
extern s16 dizzyDancing_TimerFrame; // frames of the current second
extern u16 dizzyDancing_FloorCount; // number of floor pieces
extern u8 dizzyDancing_winner;
extern u8 dizzyDancing_spinDir;
extern u8 dizzyDancing_stickMode;
extern DizzyPose dizzyDancing_pose[];
extern MgActor dizzyDancing_actors[];
extern s16 dizzyDancing_Anims[]; // pictures of the sprites
extern DizzyCom dizzyDancing_com[4];

void dizzyDancing_Init(void);
void dizzyDancing_Exit(omObjData *obj);
void dizzyDancing_ExitWait(omObjData *obj);
void dizzyDancing_BackgroundInit(omObjData *obj);
void dizzyDancing_RecordInit(omObjData *obj);
void dizzyDancing_NoteInit(omObjData *obj);
void dizzyDancing_CornerInit(omObjData *obj);
void dizzyDancing_TimerMain(omObjData *obj);
void dizzyDancing_BackgroundDraw(Gfx **gfxp, s32 camMtxs, s32 camNo);
void dizzyDancing_Setup(omObjData *obj);
void dizzyDancing_QuitCheck(omObjData *obj);
void dizzyDancing_NoteMain(omObjData *obj);
int abs(int);
void dizzyDancing_ActorClear(void);
void dizzyDancing_AnimClear(void);
void dizzyDancing_ComMain(omObjData *obj);
void dizzyDancing_OvlEntry(void);
u8 dizzyDancing_RandUnused(u8 num, u64 *used);
f32 dizzyDancing_Atan(f32 x);
f32 dizzyDancing_AngleAdd(f32 angle, f32 add);
void dizzyDancing_BackgroundNop(omObjData *obj);
void dizzyDancing_FloorNop(omObjData *obj);
void dizzyDancing_FloorInit(omObjData *obj);
void dizzyDancing_RecordMain(omObjData *obj);
void dizzyDancing_CornerNop(omObjData *obj);
s16 dizzyDancing_HitNote(omObjData *obj, Vec *hit);
u8 dizzyDancing_ComPickAction(u16 *rate);
u8 dizzyDancing_ComChooseAction(omObjData *obj, s16 nearest);
s32 dizzyDancing_OnRecord(omObjData *obj);
s32 dizzyDancing_LandRecord(omObjData *obj);
s32 dizzyDancing_LeaveRecord(omObjData *obj);
void dizzyDancing_PlayerMain(omObjData *obj);
void dizzyDancing_PlayerInit(omObjData *obj);
void dizzyDancing_TimerEnd(omObjData *obj);
void dizzyDancing_TimerStart(omObjData *obj);
void dizzyDancing_TimerWait(omObjData *obj);
void dizzyDancing_Main(omObjData *obj);

// Overlay entry: calls dizzyDancing_Init.
void dizzyDancing_OvlEntry(void) {
    dizzyDancing_Init();
}

// Clears the pad input of a player.
void dizzyDancing_PadClear(u8 player) {
    HuPadBtn[gPlayers[player].port] = 0;
    HuPadBtnDown[gPlayers[player].port] = 0;
    HuPadStkX[gPlayers[player].port] = 0;
    HuPadStkY[gPlayers[player].port] = 0;
}

// Picks a random number below num that is not yet marked in the bit mask, and marks it.
u8 dizzyDancing_RandUnused(u8 num, u64 *used) {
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

// Arc tangent by a continued fraction.
f32 dizzyDancing_Atan(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

// Distance, pitch and yaw from one point to another.
void dizzyDancing_VecToPolar(Vec *from, Vec *to, Vec *out) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = kmc_sqrt(d.x * d.x + d.z * d.z);
    if (ST_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f || d.z != 0.0f) {
            yaw = dizzyDancing_Atan(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f || d.y != 0.0f) {
            pitch = dizzyDancing_Atan(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = ST_WRAP360(yaw);
        pitch = ST_WRAP360(pitch + 90.0f);
    }
    if (ST_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = kmc_sqrt(d.y * d.y + len * len);
    out->x = len;
    out->y = pitch;
    out->z = yaw;
}

// Adds to an angle and wraps it to 0..360.
f32 dizzyDancing_AngleAdd(f32 angle, f32 add) {
    angle += add;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Turns a player toward a point.
void dizzyDancing_FacePoint(omObjData *obj, MgPlayerData *data, f32 x, f32 y, f32 z) {
    Vec from;
    Vec to;
    Vec polar;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    to.x = x;
    to.y = y;
    to.z = z;
    dizzyDancing_VecToPolar(&from, &to, &polar);
    data->angle = (polar.z > 180.0f) ? polar.z - 360.0f : polar.z;
}

// Sets both cameras once from a fixed eye and target.
void dizzyDancing_CameraSet(void) {
    Vec from;
    Vec to;
    Vec polar;
    s32 i;

    if (dizzyDancing_CameraSetF == 0) {
        from.x = 20.765f;
        from.y = 0.0f;
        from.z = -32.945f;
        to.x = 1991.675f;
        to.y = 0.0f;
        to.z = 1802.175f;
        dizzyDancing_VecToPolar(&from, &to, &polar);
        for (i = 0; i < 2; i++) {
            Hu3DCamSetPerspective(i, 25.2f, 80.0f, 8000.0f);
            CZoomM[i] = polar.x;
            CRotM[i].x = 360.0f - polar.z;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 20.765f;
            CenterM[i].z = -32.945f;
        }
        dizzyDancing_CameraSetF = 1;
    }
}

// Display list that draws the lower part of the background picture in strips.
void dizzyDancing_BackgroundDraw(Gfx **gfxp, s32 camMtxs, s32 camNo) {
    Gfx *gfx = *gfxp;
    s32 i;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, 0x200404);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, dizzyDancing_BackgroundAnim->palette);
    for (i = 0; i < 80; i += 4) {
        gDPLoadTextureTile(gfx++, dizzyDancing_BackgroundAnim->firstPixels, G_IM_FMT_RGBA, G_IM_SIZ_8b, 320, 0, 0, i, 319, i + 4, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, 0, (i + 160) << 2, 320 << 2, (i + 164) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// Empty function of the background object.
void dizzyDancing_BackgroundNop(omObjData *obj) {
}

// Loads the background picture and hooks its draw function.
void dizzyDancing_BackgroundInit(omObjData *obj) {
    dizzyDancing_Anims[1] = espFileLoad(0x460001);
    dizzyDancing_BackgroundAnim = SprAnimGet(dizzyDancing_Anims[1]);
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, dizzyDancing_BackgroundDraw, 2), 1);
    obj->func = dizzyDancing_BackgroundNop;
}

// Creates the background object.
void dizzyDancing_BackgroundCreate(void) {
    dizzyDancing_actors[5].obj = omAddObj(10, 0, 0, -1, dizzyDancing_BackgroundInit);
}

// Empty function of the floor object.
void dizzyDancing_FloorNop(omObjData *obj) {
}

// Background sprite, spin direction, stick scramble mode and the floor area for collision.
void dizzyDancing_FloorInit(omObjData *obj) {
    u8 mode[16] = { 0, 1, 0, 1, 0, 2, 3, 4, 2, 1, 2, 1, 2, 0, 3, 4 };
    MgActor *actor = &dizzyDancing_actors[4];
    MgObjWork *work;

    dizzyDancing_spinDir = rand8() & 1;
    dizzyDancing_stickMode = mode[dizzyDancing_spinDir * 8 + (rand8() & 7)];
    dizzyDancing_Anims[0] = espFileLoad(0x460000);
    actor->sprite = SprCreate(1, 0);
    SprAttrReset(actor->sprite, 0, -1);
    SprScaleSet(actor->sprite, 0, 1.0f, 1.0f);
    SprAnimSet(actor->sprite, 0, dizzyDancing_Anims[0], 0);
    SprBankSet(actor->sprite, 0, 0);
    SprAttrSet(actor->sprite, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_BACK);
    SprPosSet(actor->sprite, 0, 160, 120);
    HuSprAnmModeSet(actor->sprite, 0, HUSPR_ANM_STOP);
    SprPrioSet(actor->sprite, 0, 0xFFF0);
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = dizzyDancing_FloorCount++;
    MgFloorTiltScaleSet(obj, 0.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, MgAccelDiv);
    MgObjBoxSet(MgFloorObjs[0], 0.0f, -532.0f, -523.0f, 532.0f, 523.0f);
    obj->func = dizzyDancing_FloorNop;
}

// Creates that object.
void dizzyDancing_FloorCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    dizzyDancing_actors[4].obj = omAddObj(10, 0, 0, -1, dizzyDancing_FloorInit);
}

// Spins the record and carries or throws off the players on it.
void dizzyDancing_RecordMain(omObjData *obj) {
    MgActor *actor = &dizzyDancing_actors[6];
    MgActor *player;
    omObjData *playerObj;
    MgPlayerData *data;
    u16 model;
    f32 step;
    Vec from;
    Vec to;
    Vec polar;
    f32 dist;
    s16 end = FALSE;
    s16 i;

    switch ((u16)actor->unk20) {
        case RECORD_WAIT:
            if (actor->unk22++ > 30) {
                actor->unk20 = RECORD_SPEED_UP;
                actor->unk22 = 0;
            }
            break;
        case RECORD_SPEED_UP:
            actor->workF[1] += 0.025f;
            if (actor->workF[1] > 0.25f) {
                actor->workF[1] = 0.25f;
            }
            if (dizzyDancing_spinDir != 0) {
                actor->workF[0] += actor->workF[1];
                if (actor->workF[0] > 20.0f) {
                    actor->workF[0] = 20.0f;
                }
            } else {
                actor->workF[0] -= actor->workF[1];
                if (actor->workF[0] < -20.0f) {
                    actor->workF[0] = -20.0f;
                }
            }
            actor->workF[2] = abs(actor->workF[0]) - 15.0f;
            if (actor->workF[2] < 0.0f) {
                actor->workF[2] = 0.0f;
            } else {
                actor->workF[2] /= 2.0f;
            }
            break;
        case RECORD_SLOW_DOWN:
            if (dizzyDancing_spinDir != 0) {
                actor->workF[0] -= 0.25f;
                if (actor->workF[0] <= 1.0f) {
                    actor->workF[0] = 1.0f;
                    actor->unk20 = RECORD_SLOW;
                }
            } else {
                actor->workF[0] += 0.25f;
                if (actor->workF[0] >= -1.0f) {
                    actor->workF[0] = -1.0f;
                    actor->unk20 = RECORD_SLOW;
                }
            }
            break;
        case RECORD_SLOW:
            if (dizzyDancing_events & (EVENT_NOTE_TOUCHED | EVENT_TIME_UP)) {
                actor->workF[0] = 0.0f;
                actor->unk20 = RECORD_STOP;
            }
            break;
        case RECORD_STOP:
            break;
    }
    if (actor->workF[0] != 0.0f) {
        model = obj->model[1];
        HmfModelData[model].rot.y = dizzyDancing_AngleAdd(HmfModelData[model].rot.y, actor->workF[0]);
        from.x = obj->trans.x;
        from.y = obj->trans.y + 62.5;
        from.z = obj->trans.z;
        for (i = 0; i < 4; i++) {
            player = &dizzyDancing_actors[i];
            if (player->workS[0] == 0) {
                continue;
            }
            playerObj = player->obj;
            to.x = playerObj->trans.x;
            to.y = playerObj->trans.y;
            to.z = playerObj->trans.z;
            dizzyDancing_VecToPolar(&from, &to, &polar);
            if (polar.x > 395.0f) {
                player->workS[0] = 0;
                continue;
            }
            polar.z = dizzyDancing_AngleAdd(polar.z, actor->workF[0]);
            if ((u16)actor->unk20 == RECORD_SPEED_UP) {
                dist = polar.x + actor->workF[2];
                if (dist > 345.0f) {
                    dist = 345.0f;
                    if (playerObj->work[1] == 0) {
                        end = TRUE;
                    }
                }
            } else {
                dist = polar.x;
            }
            playerObj->trans.x = dist * sind(polar.z);
            playerObj->trans.z = dist * cosd(polar.z);
            data = playerObj->data;
            data->angle += actor->workF[0];
            if (data->angle > 180.0f) {
                data->angle -= 360.0f;
            }
            if ((u16)actor->unk20 == RECORD_SPEED_UP && playerObj->work[1] == 0) {
                if (end) {
                    if (dizzyDancing_spinDir != 0) {
                        if (!(dizzyDancing_RecordLastX > 0.0f) || !(playerObj->trans.x < 0.0f)) {
                            end = FALSE;
                        }
                    } else {
                        if (!(dizzyDancing_RecordLastZ > 0.0f) || !(playerObj->trans.z < 0.0f)) {
                            end = FALSE;
                        }
                    }
                }
                dizzyDancing_RecordLastX = playerObj->trans.x;
                dizzyDancing_RecordLastZ = playerObj->trans.z;
            }
        }
        if (end) {
            for (i = 0; i < 4; i++) {
                player = &dizzyDancing_actors[i];
                player->unk20 = 1;
                player->workS[0] = 0;
                CharFXPlayPlayer(0x111, i);
            }
            actor->unk20 = RECORD_SLOW_DOWN;
        }
        step = ((rand8() % 3) - 1) * 0.5;
        dizzyDancing_RecordRadiusX += step;
        if (dizzyDancing_RecordRadiusX > 75.0f) {
            dizzyDancing_RecordRadiusX = 75.0f;
        }
        if (dizzyDancing_RecordRadiusX < 65.0f) {
            dizzyDancing_RecordRadiusX = 65.0f;
        }
        step = ((rand8() % 3) - 1) * 0.5;
        dizzyDancing_RecordRadiusZ += step;
        if (dizzyDancing_RecordRadiusZ > 75.0f) {
            dizzyDancing_RecordRadiusZ = 75.0f;
        }
        if (dizzyDancing_RecordRadiusZ < 65.0f) {
            dizzyDancing_RecordRadiusZ = 65.0f;
        }
        HmfModelData[obj->model[3]].rot.y = dizzyDancing_RecordRadiusX;
        HmfModelData[obj->model[4]].rot.y = dizzyDancing_RecordRadiusZ;
    }
}

// Loads the record player models.
void dizzyDancing_RecordInit(omObjData *obj) {
    MgObjWork *work;
    s16 i;

    obj->model[1] = ModelRead3(0x460002, 0x2B9);
    obj->model[2] = ModelRead3(0x460004, 0x2B9);
    obj->model[3] = ModelRead3(0x460003, 0x2B9);
    obj->model[4] = ModelRead3(0x460003, 0x2B9);
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = dizzyDancing_FloorCount++;
    MgFloorTiltScaleSet(obj, 0.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, MgAccelDiv);
    MgObjCylinderSet(obj, 62.5f, 62.5f, 395.0f);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    HmfModelData[obj->model[3]].rot.y = 70.0f;
    HmfModelData[obj->model[4]].rot.y = 70.0f;
    for (i = 1; i < 5; i++) {
        Hu3DModelCameraSet(obj->model[i], 1);
    }
    obj->func = dizzyDancing_RecordMain;
}

// Creates the record object.
void dizzyDancing_RecordCreate(void) {
    dizzyDancing_actors[6].obj = omAddObj(20, 4, 0, -1, dizzyDancing_RecordInit);
}

// Empty function of the corner objects.
void dizzyDancing_CornerNop(omObjData *obj) {
}

// One of four round collision objects in the corners.
void dizzyDancing_CornerInit(omObjData *obj) {
    Vec pos[4] = {
        { -650.0f, 0.0f, -650.0f },
        { 650.0f, 0.0f, -650.0f },
        { -650.0f, 0.0f, 650.0f },
        { 650.0f, 0.0f, 650.0f },
    };
    Vec *start = &pos[obj->work[0]];
    MgObjWork *work;

    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = dizzyDancing_FloorCount++;
    MgFloorTiltScaleSet(obj, 0.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, MgAccelDiv);
    MgObjCylinderSet(obj, 6000.0f, 6000.0f, 190.0f);
    obj->trans.x = start->x * 0.82f;
    obj->trans.y = start->y * 0.82f;
    obj->trans.z = start->z * 0.82f;
    obj->func = dizzyDancing_CornerNop;
}

// Creates the four corner objects.
void dizzyDancing_CornerCreate(void) {
    MgActor *actor;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        actor = &dizzyDancing_actors[8 + i];
        obj = omAddObj(30, 1, 0, -1, dizzyDancing_CornerInit);
        obj->work[0] = i;
        actor->obj = obj;
    }
}

// Tests whether a player touches the note.
s16 dizzyDancing_HitNote(omObjData *obj, Vec *hit) {
    omObjData *target = dizzyDancing_actors[7].obj;
    MgPlayerData *data = obj->data;
    Vec tri[3];
    Vec pos;
    s16 result;

    HuVecCopyXYZ(&pos, target->trans.x, target->trans.y, target->trans.z);
    HuVecCopyXYZ(&tri[0], obj->trans.x, obj->trans.y, obj->trans.z);
    HuVecCopyXYZ(&tri[1], obj->trans.x + data->radius, obj->trans.y + data->height, obj->trans.z);
    HuVecCopyXYZ(&tri[2], obj->trans.x - data->radius, obj->trans.y + data->height, obj->trans.z);
    if (ColTriangleNearest(tri, &pos, 50.0f, hit)) {
        return TRUE;
    }
    HuVecCopyXYZ(&tri[1], obj->trans.x, obj->trans.y + data->height, obj->trans.z + data->radius);
    HuVecCopyXYZ(&tri[2], obj->trans.x, obj->trans.y + data->height, obj->trans.z - data->radius);
    result = ColTriangleNearest(tri, &pos, 50.0f, hit);
    return result;
}

// The note comes down, waits for a player, then flies away or is taken.
void dizzyDancing_NoteMain(omObjData *obj) {
    MgActor *actor = &dizzyDancing_actors[7];
    MgActor *player;

    Vec hit;
    u64 used;
    f32 scaleX;
    f32 scaleZ;
    s16 i;

    switch ((u16)actor->unk20) {
        case NOTE_WAIT:
            if (dizzyDancing_events & EVENT_LANDED) {
                actor->unk20 = NOTE_COME_DOWN;
                actor->unk22 = 1;
                actor->unk24 = 1;
                actor->workF[0] = 10.0f;
            }
            break;
        case NOTE_COME_DOWN:
            obj->trans.y -= actor->workF[0];
            if (obj->trans.y < 625.0f) {
                actor->unk20 = NOTE_SLOW_DOWN;
                dizzyDancing_events |= EVENT_NOTE_SHOWN;
            }
            break;
        case NOTE_SLOW_DOWN:
            actor->workF[0] -= 0.5f;
            if (actor->workF[0] < 0.0f) {
                actor->workF[0] = 0.0f;
                actor->unk20 = NOTE_HANG;
            }
            obj->trans.y -= actor->workF[0];
            break;
        case NOTE_HANG:
            used = 0;
            for (i = 0; i < 4; i++) {
                player = &dizzyDancing_actors[i];
                if (!dizzyDancing_HitNote(player->obj, &hit)) {
                    used |= 1 << i;
                } else {
                    HuAudFXPlay(0x2F2);
                    dizzyDancing_events |= EVENT_NOTE_TOUCHED;
                }
            }
            if (dizzyDancing_events & EVENT_NOTE_TOUCHED) {
                player = &dizzyDancing_actors[dizzyDancing_RandUnused(4, &used)];
                dizzyDancing_winner = player->obj->work[0];
                if (player->comF == 0) {
                    omVibrate(dizzyDancing_winner, 10, 0, 10);
                }
                actor->unk20 = NOTE_GROW;
                actor->unk22 = 0;
                actor->workF[0] = 1.0f;
                actor->workF[1] = 0.0f;
            } else if (dizzyDancing_events & EVENT_TIME_UP) {
                actor->unk20 = NOTE_RISE;
                HuAudFXPlay(0x2F4);
            }
            break;
        case NOTE_RISE:
            if (actor->workF[0] != 10.0f) {
                actor->workF[0] += 0.5f;
                if (actor->workF[0] > 10.0f) {
                    actor->workF[0] = 10.0f;
                }
            }
            obj->trans.y += actor->workF[0];
            if (obj->trans.y > 1000.0f) {
                actor->unk20 = NOTE_GONE;
                actor->unk22 = 0;
                actor->unk24 = 0;
                omSetSca(obj, 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 0.0f);
            }
            break;
        case NOTE_GONE:
            break;
        case NOTE_GROW:
            actor->workF[0] += 0.1f;
            if (actor->workF[0] > 2.0f) {
                actor->unk20 = NOTE_VANISH;
            }
            omSetSca(obj, actor->workF[0], actor->workF[0], actor->workF[0]);
            break;
        case NOTE_VANISH:
            actor->workF[1] += 12.0f;
            obj->rot.y += actor->workF[1];
            if (obj->rot.y > 360.0f) {
                obj->rot.y -= 360.0f;
            }
            actor->workF[0] *= 0.8f;
            if (actor->workF[0] < 0.2f) {
                actor->workF[0] = 0.0f;
                actor->unk20 = NOTE_TAKEN;
                actor->unk24 = 0;
                Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 0.0f);
            }
            omSetSca(obj, actor->workF[0], actor->workF[0], actor->workF[0]);
            break;
        case NOTE_TAKEN:
            break;
        case 9:
            break;
    }
    if (actor->unk22 != 0) {
        dizzyDancing_NoteAngle += 2.0f;
        if (dizzyDancing_NoteAngle > 360.0f) {
            dizzyDancing_NoteAngle -= 360.0f;
        }
        dizzyDancing_NoteRot += 5.0f;
        if (dizzyDancing_NoteRot > 360.0f) {
            dizzyDancing_NoteRot -= 360.0f;
        }
        scaleX = sindf(dizzyDancing_NoteRot) * 0.2f + 1.0f;
        scaleZ = sindf(2.0f * dizzyDancing_NoteRot + dizzyDancing_NoteAngle) * 0.2f + 1.0f;
        omSetSca(obj, scaleX, 1.0f, scaleZ);
    }
    if (actor->unk24 != 0) {
        f32 sink = obj->trans.y * 0.001f;
        f32 x = obj->scale.x + 0.7 - sink;
        f32 y = obj->scale.y + 0.7 - sink;
        f32 z = obj->scale.z + 0.7 - sink;

        Hu3DModelScaleSet(obj->model[1], x, y, z);
    }
}

// Loads the note and its shadow.
void dizzyDancing_NoteInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x46000B, 0x6B9);
    obj->model[1] = ModelRead(1, 0xA9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    obj->trans.y = 1000.0f;
    Hu3DModelPosSet(obj->model[1], 0.0f, 64.5f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = dizzyDancing_NoteMain;
}

// Creates the note.
void dizzyDancing_NoteCreate(void) {
    dizzyDancing_actors[7].obj = omAddObj(50, 2, 0, -1, dizzyDancing_NoteInit);
}

// Picks an action from a table of cumulative chances.
u8 dizzyDancing_ComPickAction(u16 *rate) {
    u8 value = rand8();
    u8 i;

    for (i = 0; i < 5; i++, rate++) {
        if (value < *rate) {
            break;
        }
    }
    return i;
}

// Next action of a computer player by difficulty.
u8 dizzyDancing_ComChooseAction(omObjData *obj, s16 nearest) {
    DizzyCom *com = &dizzyDancing_com[obj->work[0]];
    u16 easyStart[6] = { 0x33, 0x66, 0x99, 0xCC, 0x100, 0 };
    u16 easy[6] = { 0x2A, 0x54, 0x7E, 0xA8, 0xD2, 0x100 };
    u16 normalStart[6] = { 0x33, 0x66, 0x99, 0xCC, 0x100, 0 };
    u16 normal[6] = { 0x19, 0x33, 0x66, 0x99, 0xCC, 0x100 };
    u16 hardStart[6] = { 0, 0, 0x32, 0x7D, 0x100, 0 };
    u16 hard[6] = { 0, 0, 0xA, 0x64, 0x9C, 0x100 };
    u16 superStart[6] = { 0, 0, 0x32, 0x89, 0xE0, 0x100 };
    u16 superHard[6] = { 0, 0, 0xA, 0x64, 0x9C, 0x100 };
    u8 action;
    u16 *rate;

    switch (gPlayers[obj->work[0]].cpu_difficulty) {
        case 1:
            if (com->flags & 2) {
                rate = (dizzyDancing_timer > 600) ? normalStart : normal;
                if (rand8() < 100 && com->centerDist > 395.0f) {
                    action = ACTION_RUN_CENTER;
                } else {
                    action = dizzyDancing_ComPickAction(rate);
                }
            } else {
                action = ACTION_RUN_CIRCLE;
                com->flags |= 2;
            }
            break;
        case 2:
            if (com->flags & 2) {
                rate = (dizzyDancing_timer > 750) ? hardStart : hard;
                if (rand8() < 200 && com->centerDist > 395.0f) {
                    action = ACTION_RUN_CENTER;
                } else {
                    action = dizzyDancing_ComPickAction(rate);
                }
            } else {
                action = ACTION_RUN_CIRCLE;
                com->flags |= 2;
            }
            break;
        case 3:
            if (com->flags & 2) {
                rate = (dizzyDancing_timer > 810) ? superStart : superHard;
                if (rand8() < 225 && com->centerDist > 395.0f) {
                    action = ACTION_RUN_CENTER;
                } else {
                    action = dizzyDancing_ComPickAction(rate);
                }
            } else {
                action = ACTION_RUN_CIRCLE;
                com->flags |= 2;
            }
            break;
        default:
            if (com->flags & 2) {
                rate = (dizzyDancing_timer > 450) ? easyStart : easy;
                if (rand8() < 50 && com->centerDist > 395.0f) {
                    action = ACTION_RUN_CENTER;
                } else {
                    action = dizzyDancing_ComPickAction(rate);
                }
            } else {
                action = rand8() % 3;
                if (action == ACTION_RUN_CIRCLE) {
                    com->flags |= 2;
                }
            }
            break;
    }
    return action;
}

// Steers a computer player.
void dizzyDancing_ComMain(omObjData *obj) {
    MgActor *actor = &dizzyDancing_actors[obj->work[0]];
    MgPlayerData *data = obj->data;
    DizzyCom *com = &dizzyDancing_com[obj->work[0]];
    MgActor *player;
    omObjData *other;
    Vec polar;
    Vec from;
    Vec to;
    f32 speed;
    f32 angle;
    f32 nearestDist;
    s16 nearest;
    s16 i;

    from.x = obj->trans.x;
    from.y = 0.0f;
    from.z = obj->trans.z;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = 0.0f;
    dizzyDancing_VecToPolar(&from, &to, &polar);
    com->centerDist = polar.x;
    com->centerAngle = (polar.z > 180.0f) ? polar.z - 360.0f : polar.z;
    nearestDist = 65535.0f;
    nearest = -1;
    for (i = 0; i < 4; i++) {
        com->dist[i] = 0.0f;
        com->angle[i] = 0.0f;
        if (i == obj->work[0]) {
            continue;
        }
        player = &dizzyDancing_actors[i];
        other = player->obj;
        to.x = other->trans.x;
        to.y = 0.0f;
        to.z = other->trans.z;
        dizzyDancing_VecToPolar(&from, &to, &polar);
        com->dist[i] = polar.x;
        com->angle[i] = (polar.z > 180.0f) ? polar.z - 360.0f : polar.z;
        com->height[i] = other->trans.y;
        if (com->dist[i] < nearestDist) {
            nearestDist = com->dist[i];
            nearest = i;
        }
    }
    speed = 0.0f;
    angle = data->angle;
    switch (actor->unk2A) {
        case COM_CHOOSE:
            switch (dizzyDancing_ComChooseAction(obj, nearest)) {
                case ACTION_RUN_CIRCLE:
                    actor->workF[0] = data->angle;
                    actor->workF[1] = (rand8() & 3) + 6;
                    if (rand8() & 1) {
                        actor->workF[1] = -actor->workF[1];
                    }
                    actor->unk28 = (rand8() % 30) + 30;
                    actor->unk2A = COM_RUN_CIRCLE;
                    com->flags |= 1;
                    speed = 50.0f;
                    break;
                case ACTION_JUMP:
                    angle = rand8() % 180;
                    if (rand8() & 1) {
                        angle = -angle;
                    }
                    actor->unk28 = 10;
                    actor->unk2A = COM_JUMP;
                    HuPadBtnDown[data->padNo] |= A_BUTTON;
                    com->flags |= 1;
                    speed = 50.0f;
                    break;
                case ACTION_PUNCH:
                    actor->unk28 = (rand8() & 0x1F) + 15;
                    actor->unk2A = COM_PUNCH;
                    break;
                case ACTION_POUND:
                    actor->unk28 = (rand8() & 0x1F) + 15;
                    actor->unk2A = COM_POUND_JUMP;
                    break;
                case ACTION_RUN_CENTER:
                    actor->unk2A = COM_RUN_CENTER;
                    actor->unk28 = (rand8() & 0xF) + 15;
                    break;
                default:
                    actor->unk28 = (rand8() & 0xF) + 10;
                    actor->unk2A = COM_WAIT;
                    break;
            }
            break;
        case COM_RUN_CIRCLE:
            actor->workF[0] += actor->workF[1];
            if (actor->workF[0] > 180.0f) {
                actor->workF[0] -= 360.0f;
            }
            angle = actor->workF[0];
            if (--actor->unk28 == 0) {
                actor->unk2A = COM_CHOOSE;
            }
            speed = 50.0f;
            break;
        case COM_WAIT:
            if (actor->unk28 != 0) {
                actor->unk28--;
            } else if (data->velY == 1000.0f) {
                actor->unk2A = COM_CHOOSE;
            }
            break;
        case COM_JUMP:
            if (actor->unk28 != 0) {
                actor->unk28--;
                speed = 50.0f;
            } else if (data->velY == 1000.0f) {
                actor->unk2A = COM_CHOOSE;
            } else {
                speed = 50.0f;
            }
            if (speed != 0.0f) {
                HuPadBtn[data->padNo] |= A_BUTTON;
            }
            break;
        case COM_PUNCH:
            if (--actor->unk28 == 0) {
                actor->unk2A = COM_CHOOSE;
            }
            if (com->centerDist < 470.0f && com->height[nearest] == 62.5 && obj->trans.y != 62.5) {
                HuPadBtnDown[data->padNo] |= A_BUTTON;
                HuPadBtn[data->padNo] |= A_BUTTON;
            }
            if (com->dist[nearest] < 155.0f && data->velY == 1000.0f) {
                HuPadBtnDown[data->padNo] |= B_BUTTON;
                actor->unk28 = 15;
                actor->unk2A = COM_WAIT;
            }
            angle = com->angle[nearest];
            com->flags |= 1;
            speed = 50.0f;
            break;
        case COM_POUND_JUMP:
            if (--actor->unk28 == 0) {
                actor->unk2A = COM_CHOOSE;
            }
            if (data->velY != 1000.0f) {
                actor->unk2A = COM_POUND;
            }
            if ((com->centerDist < 470.0f && com->height[nearest] == 62.5 && obj->trans.y != 62.5) || com->dist[nearest] < 170.0f) {
                HuPadBtnDown[data->padNo] |= A_BUTTON;
                HuPadBtn[data->padNo] |= A_BUTTON;
            }
            angle = com->angle[nearest];
            com->flags |= 1;
            speed = 50.0f;
            break;
        case COM_POUND:
            if (data->velY == 1000.0f) {
                actor->unk28 = 20;
                actor->unk2A = COM_WAIT;
            } else if (com->dist[nearest] < 60.0f) {
                HuPadBtnDown[data->padNo] |= Z_TRIG;
                actor->unk28 = 20;
                actor->unk2A = COM_WAIT;
            } else {
                HuPadBtn[data->padNo] |= A_BUTTON;
            }
            angle = com->angle[nearest];
            com->flags |= 1;
            speed = 50.0f;
            break;
        case COM_RUN_CENTER:
            if ((com->centerDist < 470.0f && obj->trans.y != 62.5) || com->centerDist < 125.0f) {
                HuPadBtnDown[data->padNo] |= A_BUTTON;
                HuPadBtn[data->padNo] |= A_BUTTON;
            }
            angle = com->centerAngle;
            com->flags |= 1;
            speed = 50.0f;
            if (--actor->unk28 == 0) {
                actor->unk2A = COM_CHOOSE;
            }
            break;
        case 8:
            break;
    }
    if (data->velY == 1000.0f) {
        data->angle = angle;
        com->stickX = HuPadStkX[data->padNo] = speed * sindf(angle);
        com->stickY = HuPadStkY[data->padNo] = -speed * cosdf(data->angle);
    } else {
        HuPadStkX[data->padNo] = com->stickX;
        HuPadStkY[data->padNo] = com->stickY;
    }
}

// Callback: the player is carried by the record.
s32 dizzyDancing_OnRecord(omObjData *obj) {
    dizzyDancing_actors[obj->work[0]].workS[0] = 1;
    return 0;
}

// Callback: landing motion or start of being carried.
s32 dizzyDancing_LandRecord(omObjData *obj) {
    MgActor *actor = &dizzyDancing_actors[obj->work[0]];

    if (actor->unk20 == PLAYER_JUMP || actor->unk20 == PLAYER_LANDED) {
        MgPlayerMotionSet(obj, 0x27);
        return 1;
    }
    actor->workS[0] = 1;
    return 0;
}

// Callback: the player is no longer carried.
s32 dizzyDancing_LeaveRecord(omObjData *obj) {
    dizzyDancing_actors[obj->work[0]].workS[0] = 0;
    return 0;
}

// Limits the speed on the record and swaps or mirrors the stick.
void dizzyDancing_ScrambleStick(omObjData *obj, u8 no) {
    MgPlayerData *data = obj->data;
    DizzyCom *com = &dizzyDancing_com[obj->work[0]];
    s16 port = gPlayers[obj->work[0]].port;
    s8 stick;

    if (HuPadStkX[port] >= 30) {
        HuPadStkX[port] = 30;
    }
    if (HuPadStkY[port] >= 30) {
        HuPadStkY[port] = 30;
    }
    if (HuPadStkX[port] <= -30) {
        HuPadStkX[port] = -30;
    }
    if (HuPadStkY[port] <= -30) {
        HuPadStkY[port] = -30;
    }
    if (data->speed >= 7.5) {
        data->speed = 7.5f;
    }
    if (data->speed <= -7.5) {
        data->speed = -7.5f;
    }
    if (!(com->flags & 1)) {
        switch (dizzyDancing_stickMode) {
            case 1:
                HuPadStkX[port] *= -1;
                HuPadStkY[port] *= -1;
                break;
            case 2:
                stick = HuPadStkX[port];
                HuPadStkX[port] = HuPadStkY[port];
                HuPadStkY[port] = stick * -1;
                break;
            case 3:
                HuPadStkY[port] *= -1;
                break;
            case 4:
                HuPadStkX[port] *= -1;
                break;
            default:
                stick = HuPadStkX[port];
                HuPadStkX[port] = HuPadStkY[port] * -1;
                HuPadStkY[port] = stick;
                break;
        }
    }
}

// Exchanges two motions of a player.
void dizzyDancing_SwapMotion(omObjData *obj, u16 no1, u16 no2) {
    MgPlayerData *data = obj->data;
    MgPlayerMotion *motion1 = &data->motions[no1];
    MgPlayerMotion *motion2 = &data->motions[no2];
    u16 motion = obj->motion[no1];
    u16 unk00 = motion1->attr;
    u16 unk02 = motion1->loopStart;

    obj->motion[no1] = obj->motion[no2];
    motion1->attr = motion2->attr;
    motion1->loopStart = motion2->loopStart;
    obj->motion[no2] = motion;
    motion2->attr = unk00;
    motion2->loopStart = unk02;
}

// Runs a player.
void dizzyDancing_PlayerMain(omObjData *obj) {
    MgActor *actor = &dizzyDancing_actors[obj->work[0]];
    MgActor *player;
    Vec goal[4] = {
        { -470.0f, 0.0f, -290.0f },
        { 470.0f, 0.0f, -290.0f },
        { -470.0f, 0.0f, 290.0f },
        { 470.0f, 0.0f, 290.0f },
    };
    MgPlayerData *data = obj->data;
    DizzyCom *com = &dizzyDancing_com[obj->work[0]];
    Vec from;
    Vec to;
    Vec polar;
    f32 angle;
    f32 diff2;
    s16 busy;
    s16 i;

    if (dizzyDancing_phase != PHASE_PLAY || actor->comF != 0) {
        dizzyDancing_PadClear(obj->work[0]);
    }
    busy = FALSE;
    switch ((u16)actor->unk20) {
        case PLAYER_JUMP_START:
            from.x = goal[obj->work[1]].x;
            from.y = goal[obj->work[1]].y;
            from.z = goal[obj->work[1]].z;
            to.x = obj->trans.x;
            to.y = obj->trans.y;
            to.z = obj->trans.z;
            dizzyDancing_VecToPolar(&from, &to, &polar);
            actor->workF[0] = polar.z;
            actor->workF[1] = polar.x;
            actor->unk20 = PLAYER_JUMP;
            /* fall through */
        case PLAYER_JUMP:
            actor->workF[1] -= 80.0f;
            if (actor->workF[1] < 0.0f) {
                actor->workF[1] = 0.0f;
            }
            obj->trans.x = actor->workF[1] * sind(actor->workF[0]) + goal[obj->work[1]].x;
            obj->trans.z = actor->workF[1] * cosd(actor->workF[0]) + goal[obj->work[1]].z;
            if (actor->workF[1] == 0.0f) {
                actor->unk20 = PLAYER_LANDED;
                MgPlayerEffectPlay(obj, 7, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                dizzyDancing_FacePoint(obj, data, 0.0f, 0.0f, 0.0f);
                dizzyDancing_SwapMotion(obj, 0, 38);
                dizzyDancing_events |= EVENT_LANDED;
                if (actor->comF == 0) {
                    omVibrate(obj->work[0], 10, 0, 10);
                }
                HuAudFXPlayPlayerChecked(0x2F3, obj->work[0]);
            }
            break;
        case PLAYER_LANDED:
            if (dizzyDancing_events & EVENT_NOTE_SHOWN) {
                MgPlayerMotionSet(obj, 18);
                actor->unk20 = PLAYER_READY;
            }
            break;
        case PLAYER_READY:
            if (MgPlayerStateGet(obj) == 1 && (u16)MgPlayerMotionGet(obj) == 18) {
                dizzyDancing_events |= EVENT_READY;
                actor->unk20 = PLAYER_PLAY;
            }
            break;
        case PLAYER_PLAY:
            if (dizzyDancing_events & (EVENT_NOTE_TOUCHED | EVENT_TIME_UP)) {
                dizzyDancing_SwapMotion(obj, 0, 38);
                if ((u16)MgPlayerMotionGet(obj) == 0) {
                    MgPlayerMotionForce(obj, 0);
                }
                actor->unk20 = PLAYER_STOP;
                actor->unk28 = 1;
            } else if (actor->comF != 0 && dizzyDancing_phase == PHASE_PLAY) {
                dizzyDancing_ComMain(obj);
            }
            break;
        case PLAYER_STOP:
            if ((u16)MgPlayerMotionGet(obj) == 0) {
                if (dizzyDancing_events & EVENT_TIME_UP) {
                    angle = data->angle;
                    dizzyDancing_FacePoint(obj, data, 0.0f, 0.0f, 0.0f);
                    actor->workF[3] = data->angle;
                    data->angle = angle;
                } else {
                    actor->workF[3] = 0.0f;
                }
                angle = actor->workF[3] - data->angle;
                if (angle < 0.0f) {
                    angle += 360.0f;
                }
                diff2 = data->angle - actor->workF[3];
                if (diff2 < 0.0f) {
                    diff2 += 360.0f;
                }
                if (angle < diff2) {
                    actor->workF[1] = angle;
                    actor->workF[2] = 20.0f;
                } else {
                    actor->workF[1] = diff2;
                    actor->workF[2] = -20.0f;
                }
                actor->workF[0] = data->angle;
                actor->unk20 = PLAYER_TURN;
                com->flags |= 1;
            } else {
                if (actor->unk28 != 0) {
                    if (--actor->unk28 == 0) {
                        from.x = obj->trans.x;
                        from.y = 0.0f;
                        from.z = obj->trans.z;
                        to.x = 0.0f;
                        to.y = 0.0f;
                        to.z = 0.0f;
                        dizzyDancing_VecToPolar(&from, &to, &polar);
                        data->angle = (polar.z > 180.0f) ? polar.z - 360.0f : polar.z;
                        com->stickX = sindf(data->angle) * 50.0f;
                        com->stickY = cosdf(data->angle) * -50.0f;
                        com->flags |= 1;
                    }
                }
                if (data->velY == 1000.0f) {
                    com->stickX = 0;
                    com->stickY = 0;
                } else {
                    HuPadStkX[data->padNo] = com->stickX;
                    HuPadStkY[data->padNo] = com->stickY;
                }
            }
            break;
        case PLAYER_TURN:
            actor->workF[0] += actor->workF[2];
            if (actor->workF[0] > 180.0f) {
                actor->workF[0] -= 360.0f;
            }
            data->angle = actor->workF[0];
            actor->workF[1] -= 20.0f;
            if (actor->workF[1] <= 0.0f) {
                data->angle = actor->workF[3];
                actor->unk20 = PLAYER_WAIT;
            }
            break;
        case PLAYER_WAIT:
            data->angle = actor->workF[3];
            if (dizzyDancing_phase == PHASE_RESULT) {
                if (!_CheckFlag(FLAG_COASTER)) {
                    actor->unk20 = PLAYER_RESULT;
                    if ((dizzyDancing_events & EVENT_TIME_UP) || obj->work[0] != dizzyDancing_winner) {
                        MgPlayerMotionSet(obj, 14);
                    } else {
                        MgPlayerMotionSet(obj, 13);
                        CharVoicePlay(dizzyDancing_CharDirTbl[gPlayers[obj->work[0]].character] | dizzyDancing_EndMotionTbl[dizzyDancing_pose[obj->work[0]].win]);
                    }
                }
            } else if (!(dizzyDancing_events & EVENT_ALL_TURNED) && obj->work[0] == 0) {
                for (i = 0; i < 4; i++) {
                    player = &dizzyDancing_actors[i];
                    if ((u16)player->unk20 != 8) {
                        busy = TRUE;
                    }
                }
                if (!busy) {
                    dizzyDancing_events |= EVENT_ALL_TURNED;
                }
            }
            break;
        case PLAYER_RESULT:
            break;
    }
    if ((u16)actor->unk20 < PLAYER_TURN) {
        dizzyDancing_ScrambleStick(obj, obj->work[0]);
    }
    MgPlayerMain(obj);
}

// Loads a player.
void dizzyDancing_PlayerInit(omObjData *obj) {
    MgActor *actor = &dizzyDancing_actors[obj->work[0]];
    s32 faceFile[6] = { 5, 6, 7, 8, 9, 10 };
    u8 character = gPlayers[obj->work[0]].character;
    s32 faceDir = 0x460000;
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 file = CharFileNoTbl[character].model[0];
    MgPlayerData *data;
    s16 i;

    MgPhysicsInit();
    MgPlayerCreate(obj, dir, file, obj->work[0], 0x6B9, 0x2A9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF((f32 (*)[4]) HmfModelData[obj->model[1]].mtx, 0.0f, 15.0f, 0.0f);
    data = obj->data;
    data->hitFunc = NULL;
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_AA_MASK, HU3D_ATTR_AA_FULL);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_ZBUF_MASK, 0x80);
    obj->model[6] = ModelRead3(9, 0x2BD);
    obj->model[7] = ModelRead3(12, 0x2BD);
    obj->model[8] = ModelRead3(11, 0x2BD);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, faceFile[character] | faceDir, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, dir | 3, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 8, dir | 6, 1, 29);
    MgPlayerMotionRegisterData(obj, 18, dir | 0x10, 2, 0);
    MgPlayerMotionRegisterData(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegisterData(obj, 30, dir | 0x2F, 0, 0);
    MgPlayerMotionRegisterData(obj, 31, dir | 0x30, 0, 0);
    if (rand8() & 1) {
        MgPlayerMotionRegister(obj, 13, dir | 0x4E, 1, 140);
        MgPlayerMotionRegister(obj, 14, dir | 0x55, 1, 140);
        dizzyDancing_pose[obj->work[0]].win = 0;
        dizzyDancing_pose[obj->work[0]].lose = 2;
    } else {
        MgPlayerMotionRegister(obj, 13, dir | 0x4F, 1, 140);
        MgPlayerMotionRegister(obj, 14, dir | 0x56, 1, 140);
        dizzyDancing_pose[obj->work[0]].win = 1;
        dizzyDancing_pose[obj->work[0]].lose = 3;
    }
    MgPlayerMotionRegisterData(obj, 38, dir | 8, 1, 0);
    MgPlayerMotionRegisterData(obj, 39, dir | 0x16, 1, 0);
    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        actor->comF = 1;
    }
    obj->trans.x = dizzyDancing_PlayerPos[obj->work[1]].x;
    obj->trans.y = dizzyDancing_PlayerPos[obj->work[1]].y;
    obj->trans.z = dizzyDancing_PlayerPos[obj->work[1]].z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    dizzyDancing_FacePoint(obj, data, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < dizzyDancing_FloorCount; i++) {
        MgPlayerHitFlagSet(obj, i, 2);
    }
    MgPlayerMotionSet(obj, 0);
    dizzyDancing_PadClear(obj->work[0]);
    mgPlayStat = 1;
    data->speed = 0.0f;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[6], 1);
    Hu3DModelCameraSet(obj->model[7], 1);
    Hu3DModelCameraSet(obj->model[8], 1);
    MgPlayerMotionParamSet(obj->data, MG_CB_STICK_ACTION, dizzyDancing_LandRecord);
    MgPlayerMotionParamSet(obj->data, MG_CB_JUMP, dizzyDancing_LeaveRecord);
    MgPlayerMotionParamSet(obj->data, MG_CB_LAND, dizzyDancing_OnRecord);
    obj->func = dizzyDancing_PlayerMain;
    actor->workS[0] = 1;
}

static inline u8 GetDizzyPlayerNo(s16 no) {
    u8 playerNo;

    switch (no) {
        case 1:
            playerNo = 1;
            break;
        case 2:
            playerNo = 2;
            break;
        case 3:
            playerNo = 3;
            break;
        default:
        case 0:
            playerNo = 0;
            break;
    }
    return playerNo;
}

// Creates the four players.
void dizzyDancing_PlayerCreate(void) {
    MgActor *actor;
    omObjData *obj;
    u64 used;
    s16 i;

    memset(dizzyDancing_com, 0, sizeof(DizzyCom) * 4);
    used = 0;
    for (i = 0; i < 4; i++) {
        s32 no = i;

        actor = &dizzyDancing_actors[no];
        obj = omAddObj(100, 9, 60, -1, dizzyDancing_PlayerInit);
        obj->work[0] = GetDizzyPlayerNo(no);
        obj->work[1] = dizzyDancing_RandUnused(4, &used);
        actor->obj = obj;
        MgPlayerObjs[MgPlayerNum] = obj;
        MgPlayerNum++;
    }
}

// Hides the timer after the finish.
void dizzyDancing_TimerEnd(omObjData *obj) {
    if (dizzyDancing_EndWait != 0) {
        dizzyDancing_EndWait--;
        if (dizzyDancing_EndWait == 0) {
            GMesTimerEnd();
        }
    }
    if (dizzyDancing_TimerFrame != 0) {
        dizzyDancing_TimerFrame--;
    }
}

// Counts the time down.
void dizzyDancing_TimerMain(omObjData *obj) {
    if (dizzyDancing_timer != 0) {
        dizzyDancing_timer--;
    }
    GMesTimerValueSet((dizzyDancing_timer + 29) / 30);
    if (dizzyDancing_phase == PHASE_FINISH) {
        dizzyDancing_TimerFrame = 60;
        GMesCreate(GMES_MES_FINISH_A);
        HuAudSeqFadeOut(40);
        obj->func = dizzyDancing_TimerEnd;
        dizzyDancing_timer = 0;
    }
}

// Shows the timer.
void dizzyDancing_TimerStart(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, 30, 160, 28);
    obj->func = dizzyDancing_TimerMain;
}

// Waits for the start message.
void dizzyDancing_TimerWait(omObjData *obj) {
    switch (dizzyDancing_phase) {
        case PHASE_START:
            if (dizzyDancing_timer == 0) {
                GMesCreate(GMES_MES_START_A);
                dizzyDancing_timer++;
            }
            break;
        case PHASE_PLAY:
            obj->func = dizzyDancing_TimerStart;
            break;
    }
}

// Leaves the overlay.
void dizzyDancing_Exit(omObjData *obj) {
    osViBlack(0);
    omOvlReturnEx(1);
}

// Waits for the fade, then leaves.
void dizzyDancing_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = dizzyDancing_Exit;
    }
}

// Leaves when the minigame is stopped.
void dizzyDancing_QuitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = dizzyDancing_ExitWait;
    }
}

// Phases of the minigame and the reward.
void dizzyDancing_Main(omObjData *obj) {
    if (dizzyDancing_MainF == 0) {
        PlayMusic(0x2B);
        dizzyDancing_MainF = 1;
    }
    switch (dizzyDancing_phase) {
        case PHASE_INTRO:
            if (dizzyDancing_events & EVENT_READY) {
                dizzyDancing_phase = PHASE_START;
            }
            break;
        case PHASE_START:
            if (GMesStatGet() == 0) {
                dizzyDancing_phase = PHASE_PLAY;
                dizzyDancing_timer = 901;
            }
            break;
        case PHASE_PLAY:
            if (dizzyDancing_events & EVENT_NOTE_TOUCHED) {
                dizzyDancing_phase = PHASE_FINISH;
            } else if (dizzyDancing_timer == 0) {
                dizzyDancing_events |= EVENT_TIME_UP;
                dizzyDancing_phase = PHASE_FINISH;
            }
            break;
        case PHASE_FINISH:
            if (GMesStatGet() == 0) {
                if ((dizzyDancing_events & EVENT_ALL_TURNED) || --dizzyDancing_TimeLeft == 0) {
                    dizzyDancing_phase = PHASE_RESULT;
                    if (!_CheckFlag(FLAG_COASTER)) {
                        if (dizzyDancing_events & EVENT_TIME_UP) {
                            GMesCreate(GMES_MES_DRAW);
                            PlayMusic(0x57);
                            dizzyDancing_timer = 135;
                        } else {
                            GMesCreate(GMES_MES_WINNER, gPlayers[dizzyDancing_winner].character);
                            PlayMusic(0x51);
                            dizzyDancing_timer = 120;
                        }
                    }
                    if (!(dizzyDancing_events & EVENT_TIME_UP)) {
                        gPlayers[dizzyDancing_winner].coins_mg_bonus = 10;
                    }
                }
            }
            break;
        case PHASE_RESULT:
            if (_CheckFlag(FLAG_COASTER)) {
                if (dizzyDancing_TimerFrame == 0) {
                    dizzyDancing_phase = PHASE_FADE_OUT;
                }
            } else {
                dizzyDancing_timer--;
                if (dizzyDancing_timer == 0) {
                    dizzyDancing_phase = PHASE_FADE_OUT;
                }
            }
            break;
        case PHASE_FADE_OUT:
            InitFadeOut(0, 20);
            obj->func = dizzyDancing_ExitWait;
            break;
    }
    dizzyDancing_CameraSet();
}

// Creates everything and fades in.
void dizzyDancing_Setup(omObjData *obj) {
    dizzyDancing_ActorClear();
    dizzyDancing_AnimClear();
    dizzyDancing_phase = dizzyDancing_events = 0;
    dizzyDancing_winner = 0;
    dizzyDancing_FloorCount = 0;
    dizzyDancing_timer = 0;
    dizzyDancing_TimerFrame = 0;
    dizzyDancing_FloorCreate();
    dizzyDancing_BackgroundCreate();
    dizzyDancing_RecordCreate();
    dizzyDancing_CornerCreate();
    dizzyDancing_NoteCreate();
    dizzyDancing_PlayerCreate();
    omAddObj(900, 0, 0, -1, dizzyDancing_TimerWait);
    InitFadeIn(0, 16);
    obj->func = dizzyDancing_Main;
}

const s16 dizzyDancing_StartText[] = {0x8260, 0x8261, 0x8262, 0};

// Sets up objects, lights and cameras.
void dizzyDancing_Init(void) {
    omObjData *obj;

    Hu3DAnimInit(30);
    HmfSprInit(20);
    omInitObjMan(30, 0);
    omSysObjInit();
    HmfLightColorSet(0, 0, 0, 0);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 0.0f, 20.0f, 100.0f);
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
    omAddObj(1000, 0, 0, -1, dizzyDancing_Setup);
    omAddObj(1000, 0, 0, -1, dizzyDancing_QuitCheck);
    GMesPreload(dizzyDancing_StartText, 0);
    GMesPreload(dizzyDancing_StartText, 1);
}
