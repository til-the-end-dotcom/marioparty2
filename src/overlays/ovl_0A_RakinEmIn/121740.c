/*
 * Rakin' 'em In, a battle minigame for four players.
 *
 * Each player stands in a corner with a crane and rakes mushrooms from the spinning stump into the
 * basket in the corner. A mushroom that falls into a basket counts for that corner, whoever raked it.
 * Most mushrooms give one point, three golden ones give three points, and two poisonous ones take
 * three points away. The game ends after 30 seconds or when all good mushrooms are gone.
 *
 * rakinEmIn_state holds the state (GAME_...). rakinEmIn_actors has the players, the stage, the rakes,
 * the mushrooms and the points (ACTOR_...). In these actors unk2A is the step of a player or a rake, or
 * the corner whose basket a mushroom has reached. comF is the step of a mushroom or, for a rake,
 * whether the computer plays, and unk28 the type of a mushroom or the level of the computer. unk24 of
 * a rake is the motion of the player at the end, unk26 how many mushrooms the computer lets pass.
 */
#include "common.h"
#include "game/mgactor.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgobj.h"
#include "game/audio.h"
#include "game/gamemes.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define ACTOR_STAGE 4
#define ACTOR_RAKE 5
#define ACTOR_MUSHROOM 10
#define ACTOR_SCORE 30
#define MUSHROOM_NUM 20

#define IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

#define MODEL(id) HmfModelData[id]

#define SET_VEC(dst, src) \
    (dst).x = (src).x; \
    (dst).y = (src).y; \
    (dst).z = (src).z

/* state of the game */
enum {
    GAME_INTRO = 0,
    GAME_START_MESSAGE = 1,
    GAME_PLAY = 2,
    GAME_FINISH_MESSAGE = 3,
    GAME_RESULT = 4,
    GAME_LEAVE = 5
};

/* flags of a mushroom */
enum {
    MUSHROOM_PUSHED = 0x01, /* another mushroom pushes it */
    MUSHROOM_MOVED = 0x02, /* was moved in this frame */
    MUSHROOM_OFF = 0x04, /* has left the stump */
    MUSHROOM_IN = 0x10, /* bounces off the edge into the basket */
    MUSHROOM_OUT = 0x20 /* bounces off the edge away from the basket */
};

typedef struct RakeStand {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec center; /* of the basket */
    /* 0x18 */ Vec side[2]; /* edges of the basket */
    /* 0x30 */ Vec rakePos; /* the end of the rake */
    /* 0x3C */ f32 rotY;
    /* 0x40 */ s16 skipped[4]; /* mushrooms that the computer lets pass */
} RakeStand; // sizeof 0x48

typedef struct RakeMushroom {
    /* 0x00 */ u8 flags; /* MUSHROOM_... */
    /* 0x01 */ u8 hitNo; /* mushroom that pushes it */
    /* 0x04 */ f32 dist;
    /* 0x08 */ f32 angle;
} RakeMushroom; // sizeof 0xC

typedef struct RakeScore {
    /* 0x00 */ u16 score;
    /* 0x02 */ u16 shown;
    /* 0x04 */ u16 anim; /* 1 while the icon grows */
    /* 0x08 */ f32 angle;
} RakeScore; // sizeof 0xC

typedef struct RakeSpritePos {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} RakeSpritePos;

typedef struct RakeComRate {
    u16 value[4];
} RakeComRate;

extern omObjData *rakinEmIn_scoreObj; // object of the points
extern omObjData *rakinEmIn_stageObj; // object of the stage
extern MgActor rakinEmIn_rakeActors[]; // actors of the rakes
extern MgActor rakinEmIn_mushroomActors[]; // actors of the mushrooms

extern RakeStand rakinEmIn_stands[]; // the corners of the players and their baskets
extern Vec rakinEmIn_mushroomPos[]; // places of the mushrooms on the stump
extern u16 rakinEmIn_mushroomFiles[]; // texture of each type of mushroom
extern RakeSpritePos rakinEmIn_scoreSpritePos[]; // places of the sprites for the points
extern s32 rakinEmIn_faceFiles[]; // picture of the face of each character
extern s32 rakinEmIn_isCameraReady; // the camera has been set up
extern s16 rakinEmIn_clockTimer; // frames until the clock is removed; never set, so it stays
extern u16 rakinEmIn_state; // state of the game
extern s16 rakinEmIn_stateTimer; // frames in the current state, or frames left
extern s16 rakinEmIn_coasterTimer; // frames until the end in Mini-Game Coaster
extern u64 rakinEmIn_usedPlaces; // places that are taken, one bit each
extern RakeMushroom rakinEmIn_mushrooms[]; // the mushrooms
extern u8 rakinEmIn_goldNum; // golden mushrooms, worth 3 points, that are still to be created
extern u8 rakinEmIn_poisonNum; // poisonous mushrooms, worth -3 points, that are still to be created
extern u8 rakinEmIn_mushroomNum; // number of good mushrooms that are left
extern u8 rakinEmIn_winnerNum; // number of players with the highest number of points
extern u8 rakinEmIn_bestScore; // highest number of points
extern RakeScore rakinEmIn_scores[]; // points of the players
extern s16 rakinEmIn_anims[]; // pictures of the overlay
extern MgActor rakinEmIn_actors[]; // players, stage, rakes, mushrooms and points

extern u16 rakinEmIn_rakeFiles[]; // texture of the rake of each character
extern u16 rakinEmIn_playerFiles[][2]; // the two motions of each character: raking and winning
extern f32 rakinEmIn_rakeExtraDist; // distance added to the rakes, always 0
extern f32 rakinEmIn_rakeAngle; // half of the angle that a rake covers

extern u16 rakinEmIn_mushroomPoints[]; // points for each type of mushroom (1, -3 and 3)

void rakinEmIn_Init(void);
void rakinEmIn_ExitOverlay(omObjData *obj);
void rakinEmIn_ExitWait(omObjData *obj);
void rakinEmIn_ScoreInit(omObjData *obj);
void rakinEmIn_TimerMain(omObjData *obj);
void rakinEmIn_StageInit(omObjData *obj);
void rakinEmIn_RakeInit(omObjData *obj);
void rakinEmIn_MushroomInit(omObjData *obj);
void rakinEmIn_MainInit(omObjData *obj);
void rakinEmIn_ActorInit(void);
void rakinEmIn_AnimInit(void);
void rakinEmIn_AngleInit(void);
void rakinEmIn_StageMain(omObjData *obj);
void rakinEmIn_PlayerInit(omObjData *obj);
void rakinEmIn_MushroomMain(omObjData *obj);
int abs(int);
void rakinEmIn_RakeMain(omObjData *obj);

void rakinEmIn_ScoreMain(omObjData *obj);

// Starts the minigame.
void rakinEmIn_OvlEntry(void) {
    rakinEmIn_Init();
}

// Clears the controller data of a player.
void rakinEmIn_ComPadClear(u8 player) {
    HuPadBtn[gPlayers[player].port] = 0;
    HuPadBtnDown[gPlayers[player].port] = 0;
    HuPadStkX[gPlayers[player].port] = 0;
    HuPadStkY[gPlayers[player].port] = 0;
}

// Picks a random number that was not picked before and marks it.
u8 rakinEmIn_RandomPick(u8 num, u64 *used) {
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

// Arc tangent.
f32 rakinEmIn_Atan(f32 x) {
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

// Distance (x), pitch (y) and direction (z) from one point to another.
void rakinEmIn_VecToPolar(Vec *from, Vec *to, Vec *out) {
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
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f || d.z != 0.0f) {
            yaw = rakinEmIn_Atan(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f || d.y != 0.0f) {
            pitch = rakinEmIn_Atan(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = kmc_sqrt(d.y * d.y + len * len);
    out->x = len;
    out->y = pitch;
    out->z = yaw;
}

// Adds two angles.
f32 rakinEmIn_AngleAdd(f32 angle, f32 delta) {
    angle += delta;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Sets the cameras once.
void rakinEmIn_CameraInit(void) {
    s32 i;

    if (rakinEmIn_isCameraReady == 0) {
        rakinEmIn_isCameraReady = 1;
        for (i = 0; i < 2; i++) {
            Hu3DCamSetPerspective(i, 24.287f, 80.0f, 8000.0f);
            CZoomM[i] = 2560.929f;
            CRotM[i].x = 324.783f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 83.450005f;
            CenterM[i].z = 61.75f;
        }
    }
}

// Sets up one sprite of the points.
void rakinEmIn_ScoreSpriteSet(MgActor *actor, s16 no, u16 anim, u16 x, u16 y) {
    rakinEmIn_anims[(u16)(no + 10)] = anim;
    SprAnimSet(actor->sprite, no, anim, 0);
    SprAttrSet(actor->sprite, no, HUSPR_ATTR_XLU);
    SprPosSet(actor->sprite, no, x, y);
    SprPrioSet(actor->sprite, no, 0xFFF4);
}

// Runs the score display.
void rakinEmIn_ScoreMain(omObjData *obj) {
    MgActor *actor = &rakinEmIn_actors[ACTOR_SCORE];
    RakeScore *score;
    u16 value;
    u16 digit;
    s16 drawn;
    s16 no;
    s16 i;
    f32 scale;

    for (i = 0; i < 4; i++) {
        score = &rakinEmIn_scores[i];
        switch (score->anim) {
            case 0:
                if (score->shown != score->score) {
                    if (score->shown < score->score) {
                        value = score->shown + 1;
                    } else {
                        value = score->shown - 1;
                    }
                    drawn = 0;
                    no = i * 3 + 12;
                    if ((digit = value / 100) != 0) {
                        SprBankSet(actor->sprite, no++, (s16)digit);
                        drawn = 1;
                    } else {
                        SprAttrSet(actor->sprite, no + 2, HUSPR_ATTR_DISPOFF);
                    }
                    if ((digit = (u16)(value % 100) / 10) != 0 || drawn != 0) {
                        SprBankSet(actor->sprite, no++, (s16)digit);
                    } else {
                        SprAttrSet(actor->sprite, no + 1, HUSPR_ATTR_DISPOFF);
                    }
                    digit = value % 10;
                    SprBankSet(actor->sprite, no, (s16)digit);
                    SprAttrReset(actor->sprite, no, HUSPR_ATTR_DISPOFF);
                    score->shown = value;
                    score->anim = 1;
                }
                break;
            case 1:
                no = i + 4;
                score->angle += 40.0f;
                if (score->angle > 180.0f) {
                    score->angle = 0.0f;
                    score->anim = 0;
                }
                scale = sind(score->angle) + 1.0;
                SprScaleSet(actor->sprite, no, scale, scale);
                break;
        }
    }
}

// Creates the sprites of the score.
void rakinEmIn_ScoreInit(omObjData *obj) {
    MgActor *actor = &rakinEmIn_actors[ACTOR_SCORE];
    s16 anim;
    s16 no;
    s16 i;

    memset(rakinEmIn_scores, 0, sizeof(RakeScore) * 4);
    actor->sprite = SprCreate(24, 0);
    for (i = 0; i < 4; i++) {
        anim = espFileLoad(rakinEmIn_faceFiles[gPlayers[i].character]);
        rakinEmIn_ScoreSpriteSet(actor, i, anim, rakinEmIn_scoreSpritePos[i].x, rakinEmIn_scoreSpritePos[i].y);
    }
    anim = espFileLoad(0x17000F);
    for (; i < 8; i++) {
        rakinEmIn_ScoreSpriteSet(actor, i, anim, rakinEmIn_scoreSpritePos[i].x, rakinEmIn_scoreSpritePos[i].y);
    }
    anim = espFileLoad(0x170010);
    for (; i < 12; i++) {
        rakinEmIn_ScoreSpriteSet(actor, i, anim, rakinEmIn_scoreSpritePos[i].x, rakinEmIn_scoreSpritePos[i].y);
    }
    anim = espFileLoad(0x43);
    for (no = i; no < 16; no++) {
        rakinEmIn_ScoreSpriteSet(actor, i++, anim, rakinEmIn_scoreSpritePos[no].x, rakinEmIn_scoreSpritePos[no].y);
        rakinEmIn_ScoreSpriteSet(actor, i, anim, rakinEmIn_scoreSpritePos[no].x + 12, rakinEmIn_scoreSpritePos[no].y);
        SprAttrSet(actor->sprite, i++, HUSPR_ATTR_DISPOFF);
        rakinEmIn_ScoreSpriteSet(actor, i, anim, rakinEmIn_scoreSpritePos[no].x + 24, rakinEmIn_scoreSpritePos[no].y);
        SprAttrSet(actor->sprite, i++, HUSPR_ATTR_DISPOFF);
    }
    obj->func = rakinEmIn_ScoreMain;
}

// Adds the score display.
void rakinEmIn_ScoreCreate(void) {
    rakinEmIn_scoreObj = omAddObj(600, 0, 0, -1, rakinEmIn_ScoreInit);
}

// Sets the reach of the rakes. The values that are worked out first are replaced by constants.
void rakinEmIn_AngleInit(void) {
    Vec from;
    Vec to;
    Vec polar;

    rakinEmIn_rakeExtraDist = 0.0f;
    rakinEmIn_rakeExtraDist = kmc_sqrt(rakinEmIn_rakeExtraDist);
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = 62.5f;
    to.y = 0.0f;
    to.z = rakinEmIn_rakeExtraDist;
    rakinEmIn_VecToPolar(&from, &to, &polar);
    rakinEmIn_rakeAngle = polar.z;
    rakinEmIn_rakeExtraDist = 0.0f;
    rakinEmIn_rakeAngle = 90.0f;
}

// Turns the stump and the mushrooms on it. A mushroom beyond the edge starts to fall.
void rakinEmIn_StageMain(omObjData *obj) {
    RakeMushroom *mushroom;
    MgActor *actor;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    u16 alpha;
    s16 i;

    mushroom = rakinEmIn_mushrooms;
    for (i = 0; i < MUSHROOM_NUM; i++, mushroom++) {
        mushroom->flags ^= MUSHROOM_MOVED;
    }
    obj->rot.y = rakinEmIn_AngleAdd(obj->rot.y, 0.75f);
    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    for (i = 0; i < MUSHROOM_NUM; i++) {
        mushroom = &rakinEmIn_mushrooms[i];
        if (mushroom->flags & MUSHROOM_OFF) {
            continue;
        }
        actor = &rakinEmIn_mushroomActors[i];
        other = actor->obj;
        to.x = other->trans.x;
        to.y = other->trans.y;
        to.z = other->trans.z;
        rakinEmIn_VecToPolar(&from, &to, &polar);
        mushroom->dist = polar.x;
        polar.z = rakinEmIn_AngleAdd(polar.z, 0.75f);
        other->trans.x = mushroom->dist * sind(polar.z);
        other->trans.z = mushroom->dist * cosd(polar.z);
        if (polar.z < 90.0f) {
            mushroom->angle = polar.z;
        } else if (polar.z < 180.0f) {
            mushroom->angle = polar.z - 90.0f;
        } else if (polar.z < 270.0f) {
            mushroom->angle = polar.z - 180.0f;
        } else {
            mushroom->angle = polar.z - 270.0f;
        }
        other->rot.y = rakinEmIn_AngleAdd(other->rot.y, 0.75f);
        if (other->rot.y >= 240.0f) {
            alpha = other->rot.y - 240.0f;
        } else if (other->rot.y >= 120.0f) {
            alpha = other->rot.y - 120.0f;
        } else {
            alpha = other->rot.y;
        }
        actor->unk22 = alpha / 3.75;
        HmfAnimFrameSet(actor->unk20, actor->unk22);
        if (polar.x >= 450.0f) {
            actor->workF[2] = (other->trans.x > 0.0f) ? 6.5f : -6.5f;
            actor->workF[3] = (other->trans.z > 0.0f) ? 6.5f : -6.5f;
            actor->workF[0] = -1.0f;
            actor->workF[1] = 0.0f;
            actor->comF = 1;
            mushroom->flags |= MUSHROOM_OFF;
        } else {
            actor->workF[2] = other->trans.x;
            actor->workF[3] = other->trans.z;
        }
    }
}

// Loads the picture of the stage, the stump and the baskets.
void rakinEmIn_StageInit(omObjData *obj) {
    MgActor *actor = &rakinEmIn_actors[ACTOR_STAGE];
    MgObjWork *work;

    memset(rakinEmIn_mushrooms, 0, sizeof(RakeMushroom) * MUSHROOM_NUM);
    rakinEmIn_AngleInit();
    rakinEmIn_goldNum = 3;
    rakinEmIn_poisonNum = 2;
    rakinEmIn_mushroomNum = 18;
    rakinEmIn_bestScore = 0;
    rakinEmIn_winnerNum = 0;
    rakinEmIn_anims[0] = espFileLoad(0x1A0000);
    actor->sprite = SprCreate(1, 0);
    SprAttrReset(actor->sprite, 0, -1);
    SprScaleSet(actor->sprite, 0, 1.0f, 1.0f);
    SprAnimSet(actor->sprite, 0, rakinEmIn_anims[0], 0);
    SprBankSet(actor->sprite, 0, 0);
    SprAttrSet(actor->sprite, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_BACK);
    SprPosSet(actor->sprite, 0, 160, 120);
    HuSprAnmModeSet(actor->sprite, 0, HUSPR_ANM_STOP);
    SprPrioSet(actor->sprite, 0, 0xFFF0);
    obj->model[0] = ModelRead3(0x1A0001, 0x6B9);
    obj->model[1] = ModelRead3(0x1A0002, 0x6B9);
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgObjBoxSet(MgFloorObjs[0], 0.0f, -550.0f, -500.0f, 550.0f, 500.0f);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = rakinEmIn_StageMain;
}

// Adds the stage object.
void rakinEmIn_StageCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    rakinEmIn_stageObj = omAddObj(10, 2, 0, -1, rakinEmIn_StageInit);
}

// Plays the raking motion when the rake moves, and the motion of the winner.
void rakinEmIn_PlayerMain(omObjData *obj) {
    MgActor *actor = &rakinEmIn_actors[obj->work[0]];
    MgActor *rake = &rakinEmIn_actors[obj->work[0] + ACTOR_RAKE];
    f32 time;

    switch (actor->unk2A) {
        case 0:
            if (rake->unk2A != 0 && rake->unk2A < 3) {
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                actor->unk2A = 1;
            } else if (rake->unk24 != 0) {
                Hu3DMotionCopy(obj->model[0], obj->motion[rake->unk24]);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                actor->unk2A = 2;
            }
            break;
        case 1:
            time = Hu3DMotionTimeGet(obj->model[0]);
            if (time >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
                Hu3DMotionAttrChange(obj->model[0], 0, HU3D_MOTATTR_PAUSE);
                actor->unk2A = 0;
            }
            break;
        case 2:
            break;
    }
}

// Loads the model and motions of a player.
void rakinEmIn_PlayerInit(omObjData *obj) {
    MgActor *actor = &rakinEmIn_actors[obj->work[0]];
    s8 character = gPlayers[obj->work[0]].character;
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 rakeDir = 0x1A0000;
    s32 file = CharFileNoTbl[character].model[0];
    MgPlayerData *data;
    RakeStand *stand;

    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    data->padNo = gPlayers[obj->work[0]].port;
    obj->model[0] = ModelRead3(dir | file, 0x6B9);
    MotionRead(obj, 0, rakinEmIn_playerFiles[character][0] | rakeDir);
    MotionRead(obj, 1, rakinEmIn_playerFiles[character][1] | rakeDir);
    data->motionLockF = 0;
    data->speedScale = 1.0f;
    data->loopCount = 0xFFFF;
    data->velY = VEL_Y_GROUNDED;
    data->stateFlags = 0;
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    MgPlayerHitFlagSet(obj, 0, 2);
    stand = &rakinEmIn_stands[obj->work[0]];
    obj->rot.y = stand->rotY;
    obj->trans.x = stand->pos.x + sind(obj->rot.y) * -3.0 * 5.0;
    obj->trans.y = stand->pos.y + 37.5;
    obj->trans.z = stand->pos.z + cosd(obj->rot.y) * -3.0 * 5.0;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.1f;
    rakinEmIn_ComPadClear(obj->work[0]);
    actor->comF = gPlayers[obj->work[0]].flags & PLAYER_IS_CPU;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = rakinEmIn_PlayerMain;
}

// Adds the players.
void rakinEmIn_PlayerCreate(void) {
    MgActor *actor = rakinEmIn_actors;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(200, 1, 3, -1, rakinEmIn_PlayerInit);
        obj->work[0] = actor->no = i;
        actor->obj = obj;
        MgPlayerObjs[i] = obj;
        MgPlayerNum++;
    }
}

// Checks if a computer player has already let a mushroom pass.
s16 rakinEmIn_ComSkipCheck(s16 no, s16 mushroom) {
    RakeStand *stand = &rakinEmIn_stands[no];
    s16 result = FALSE;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (stand->skipped[i] == mushroom) {
            result = TRUE;
            break;
        }
    }
    return result;
}

// Notes a mushroom that a computer player lets pass.
void rakinEmIn_ComSkipAdd(s16 no, s16 mushroom) {
    RakeStand *stand = &rakinEmIn_stands[no];
    s16 i;

    for (i = 0; i < 4; i++) {
        if (stand->skipped[i] == -1) {
            stand->skipped[i] = mushroom;
            break;
        }
    }
}

// Clears the list of mushrooms that a computer player lets pass.
void rakinEmIn_ComSkipClear(s16 no) {
    RakeStand *stand = &rakinEmIn_stands[no];
    s16 i;

    for (i = 0; i < 4; i++) {
        stand->skipped[i] = -1;
    }
}

// Sets how badly a computer player aims next time, and how many mushrooms it lets pass.
void rakinEmIn_ComAimSet(MgActor *actor) {
    RakeComRate exactRate = { { 15, 30, 50, 70 } };
    RakeComRate skipRate = { { 60, 40, 20, 10 } };
    RakeComRate skipNum = { { 2, 1, 1, 1 } };
    f32 offset = 0.0f;
    s16 num;

    actor->unk26 = 0;
    if (rand8() % 100 > exactRate.value[actor->unk28]) {
        offset = rand8() % 10 + 10;
        if (rand8() & 1) {
            offset = -offset;
        }
    }
    if (rand8() % 100 < skipRate.value[actor->unk28]) {
        num = skipNum.value[actor->unk28];
        actor->unk26 = (num != 0) ? rand8() % num + 1 : num;
    }
    actor->workF[2] = offset;
}

// Checks if a mushroom is where the rake of a computer player will come down.
s16 rakinEmIn_ComPressCheck(MgActor *actor, s16 no) {
    RakeMushroom *mushroom;
    MgActor *other;
    omObjData *obj;
    f32 angle;
    f32 endAngle;
    s16 result = FALSE;
    s16 i;

    for (i = 0; i < MUSHROOM_NUM; i++) {
        mushroom = &rakinEmIn_mushrooms[i];
        if (mushroom->flags & MUSHROOM_OFF) {
            continue;
        }
        if (rakinEmIn_mushroomNum >= 5 && rakinEmIn_ComSkipCheck(no, i)) {
            continue;
        }
        other = &rakinEmIn_mushroomActors[i];
        if (other->unk28 == 1) {
            continue;
        }
        obj = other->obj;
        result = FALSE;
        switch (no) {
            case 0:
                if (obj->trans.x < 0.0f && obj->trans.z < 0.0f) {
                    result = TRUE;
                }
                break;
            case 1:
                if (obj->trans.x > 0.0f && obj->trans.z < 0.0f) {
                    result = TRUE;
                }
                break;
            case 2:
                if (obj->trans.x < 0.0f && obj->trans.z > 0.0f) {
                    result = TRUE;
                }
                break;
            default:
                if (obj->trans.x > 0.0f && obj->trans.z > 0.0f) {
                    result = TRUE;
                }
                break;
        }
        if (!result) {
            continue;
        }
        angle = (450.0f - mushroom->dist) / 18.75f + actor->workF[2];
        if (angle < 0.0f) {
            angle = 0.0f;
        }
        endAngle = angle + 0.75f;
        if (angle <= mushroom->angle && mushroom->angle <= endAngle) {
            break;
        }
        result = FALSE;
    }
    if (rakinEmIn_mushroomNum >= 5) {
        if (result) {
            if (actor->unk26 != 0) {
                rakinEmIn_ComSkipAdd(no, i);
                actor->unk26--;
                result = FALSE;
            } else {
                rakinEmIn_ComSkipClear(no);
            }
        }
    }
    return result;
}

// Marks the mushrooms that a moved mushroom touches, so that they are pushed on.
void rakinEmIn_MushroomPush(omObjData *obj, s16 no) {
    RakeMushroom *mushroom;
    MgActor *actor;
    omObjData *other;
    f32 range = 5625.0f;
    f32 x;
    f32 z;
    s16 i;

    for (i = 0; i < MUSHROOM_NUM; i++) {
        if (i != no) {
            mushroom = &rakinEmIn_mushrooms[i];
            if (!(mushroom->flags & MUSHROOM_OFF)) {
                actor = &rakinEmIn_mushroomActors[i];
                other = actor->obj;
                if (mushroom->flags == 0) {
                    x = abs((s32)(other->trans.x - obj->trans.x));
                    z = abs((s32)(other->trans.z - obj->trans.z));
                    if (x * x + z * z <= range) {
                        mushroom->flags |= MUSHROOM_PUSHED;
                        mushroom->hitNo = no;
                    }
                }
            }
        }
    }
}

// Checks if an angle lies in a range.
u8 rakinEmIn_AngleRangeCheck(f32 center, f32 angle, f32 range) {
    f32 start = center - range;
    f32 end = center + range;
    u8 result = FALSE;

    if (start < 0.0f) {
        if (angle >= 0.0f && angle <= end) {
            result = TRUE;
        } else if (angle >= start + 360.0f) {
            result = TRUE;
        }
    } else if (end > 360.0f) {
        if (angle >= start && angle <= 360.0f) {
            result = TRUE;
        } else if (angle <= end - 360.0f) {
            result = TRUE;
        }
    } else if (angle >= start && angle <= end) {
        result = TRUE;
    }
    return result;
}

// Runs a rake each frame: it is thrown out and pulls the mushrooms back with it.
void rakinEmIn_RakeMain(omObjData *obj) {
    MgActor *actor = &rakinEmIn_actors[obj->work[0]];
    RakeMushroom *mushroom;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    RakeComRate pan = { { 32, 96, 48, 80 } };
    s16 player = obj->work[0] - ACTOR_RAKE;
    Vec *rakePos = &rakinEmIn_stands[player].rakePos;
    f32 x;
    f32 z;
    f32 hitRange;
    f32 pushDist;
    s16 press = 0;
    s16 i;

    switch (actor->unk2A) {
        case 0:
            if (rakinEmIn_state == GAME_PLAY) {
                if (actor->comF != 0) {
                    press = rakinEmIn_ComPressCheck(actor, player);
                } else if (HuPadBtnDown[gPlayers[player].port] & A_BUTTON) {
                    press = 1;
                }
                if (press) {
                    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
                    Hu3DMotionTimeSet(obj->model[0], 0.0f);
                    actor->workF[1] = (Hu3DModelMotionMaxTimeGet(obj->model[0]) - 10.0f) / 2.0f;
                    actor->unk2A = 1;
                    HuAudFXPlayPlayerChecked(0x159, player);
                }
            } else if (rakinEmIn_state == GAME_RESULT) {
                actor->unk2A = _CheckFlag(FLAG_COASTER) ? 4 : 3;
            }
            break;
        case 1:
            if (Hu3DMotionTimeGet(obj->model[0]) >= actor->workF[1]) {
                actor->workF[1] = Hu3DModelMotionMaxTimeGet(obj->model[0]);
                actor->unk2A = 2;
                actor->workF[0] = rakinEmIn_rakeExtraDist + 600.0f;
            }
            break;
        case 2:
            if (Hu3DMotionTimeGet(obj->model[0]) >= actor->workF[1]) {
                Hu3DMotionAttrChange(obj->model[0], 0, HU3D_MOTATTR_PAUSE);
                actor->unk2A = 0;
                rakinEmIn_ComAimSet(actor);
            }
            break;
        case 3:
            if (rakinEmIn_scores[player].score == rakinEmIn_bestScore) {
                Hu3DMotionCopy(obj->model[0], obj->motion[1]);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                actor->unk24 = 1;
                if (rakinEmIn_winnerNum >= 2) {
                    HuAudFXPanSet(CharFXPlayPlayer(0x103, player), (s16)pan.value[player]);
                } else if (rakinEmIn_winnerNum == 1) {
                    CharFXPlayPlayer(0x103, player);
                }
            } else {
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
            }
            actor->unk2A = 4;
            break;
        case 4:
            break;
    }
    if (actor->unk2A == 2) {
        rakePos->x = obj->trans.x + sind(obj->rot.y) * actor->workF[0];
        rakePos->z = obj->trans.z + cosd(obj->rot.y) * actor->workF[0];
        actor->workF[0] -= 12.5f;
        pushDist = 100.0f;
        hitRange = 10000.0f;
        for (i = 0; i < MUSHROOM_NUM; i++) {
            mushroom = &rakinEmIn_mushrooms[i];
            if (mushroom->flags & MUSHROOM_OFF) {
                continue;
            }
            other = rakinEmIn_mushroomActors[i].obj;
            x = abs((s32)(other->trans.x - rakePos->x));
            z = abs((s32)(other->trans.z - rakePos->z));
            if (x * x + z * z <= hitRange) {
                from.x = rakePos->x;
                from.y = rakePos->y;
                from.z = rakePos->z;
                to.x = other->trans.x;
                to.y = other->trans.y;
                to.z = other->trans.z;
                rakinEmIn_VecToPolar(&from, &to, &polar);
                if (rakinEmIn_AngleRangeCheck(rakinEmIn_AngleAdd(obj->rot.y, 180.0f), polar.z, rakinEmIn_rakeAngle)) {
                    other->trans.x = rakePos->x + pushDist * sind(polar.z);
                    other->trans.z = rakePos->z + pushDist * cosd(polar.z);
                    mushroom->flags |= MUSHROOM_MOVED;
                    rakinEmIn_MushroomPush(other, i);
                }
            }
        }
    }
}

// Loads a rake.
void rakinEmIn_RakeInit(omObjData *obj) {
    MgActor *actor = &rakinEmIn_actors[obj->work[0]];
    s16 player = obj->work[0] - ACTOR_RAKE;
    RakeStand *stand;
    void *data;
    s8 character;
    s32 dir = 0x1A0000;
    f64 angle;
    f64 angle2;

    actor->comF = gPlayers[player].flags & PLAYER_IS_CPU;
    if (actor->comF != 0) {
        actor->unk28 = gPlayers[player].cpu_difficulty;
        rakinEmIn_ComAimSet(actor);
    }
    character = gPlayers[player].character;
    obj->model[0] = ModelRead3(dir | 3, 0x6A9);
    data = DataRead(dir | rakinEmIn_rakeFiles[character]);
    HmfAnimCreate(MODEL(obj->model[0]).hmf, data, 0, "arm_tex_00_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    stand = &rakinEmIn_stands[player];
    obj->trans.x = stand->pos.x;
    obj->trans.y = stand->pos.y;
    obj->trans.z = stand->pos.z;
    obj->rot.y = stand->rotY;
    MotionRead(obj, 1, dir | 4);
    MotionRead(obj, 2, dir | 5);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    stand->center.x = obj->trans.x + sind(obj->rot.y) * 30.0 * 5.0;
    stand->center.y = obj->trans.y;
    stand->center.z = obj->trans.z + cosd(obj->rot.y) * 30.0 * 5.0;
    angle = rakinEmIn_AngleAdd(obj->rot.y, 90.0f);
    stand->side[0].x = stand->center.x + sind(angle) * 15.0 * 5.0;
    stand->side[0].y = stand->center.y;
    stand->side[0].z = stand->center.z + cosd(angle) * 15.0 * 5.0;
    angle2 = rakinEmIn_AngleAdd(obj->rot.y, -90.0f);
    stand->side[1].x = stand->center.x + sind(angle2) * 15.0 * 5.0;
    stand->side[1].y = stand->center.y;
    stand->side[1].z = stand->center.z + cosd(angle2) * 15.0 * 5.0;
    actor->workF[0] = rakinEmIn_rakeExtraDist + 225.0f;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = rakinEmIn_RakeMain;
}

// Adds the rakes.
void rakinEmIn_RakeCreate(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        MgActor *actor = &rakinEmIn_rakeActors[i];
        omObjData *obj = omAddObj(100, 1, 3, -1, rakinEmIn_RakeInit);

        obj->work[0] = actor->no = i + ACTOR_RAKE;
        actor->obj = obj;
    }
}

// Runs a mushroom each frame: on the stump, falling, and counted.
void rakinEmIn_MushroomMain(omObjData *obj) {
    MgActor *actor = &rakinEmIn_actors[obj->work[0]];
    s16 i = obj->work[0] - ACTOR_MUSHROOM; /* number of the mushroom, later loop counter */
    RakeMushroom *mushroom = &rakinEmIn_mushrooms[i];
    RakeStand *stand;
    RakeScore *score;
    omObjData *other;
    Vec *side;
    Vec from;
    Vec to;
    Vec polar;
    f32 dist;
    f32 range;
    f32 x;
    f32 z;
    f32 angle;
    f32 nearDist;
    f32 farDist;
    s16 standNo;
    s16 value;
    s16 se;

    switch (actor->comF) {
        case 0:
            if (mushroom->flags & MUSHROOM_PUSHED) {
                mushroom->flags ^= MUSHROOM_PUSHED;
                dist = 75.0f;
                range = 5625.0f;
                other = rakinEmIn_mushroomActors[mushroom->hitNo].obj;
                x = abs((s32)(obj->trans.x - other->trans.x));
                z = abs((s32)(obj->trans.z - other->trans.z));
                if (x * x + z * z <= range) {
                    SET_VEC(from, other->trans);
                    SET_VEC(to, obj->trans);
                    rakinEmIn_VecToPolar(&from, &to, &polar);
                    obj->trans.x = other->trans.x + sind(polar.z) * dist;
                    obj->trans.z = other->trans.z + cosd(polar.z) * dist;
                    mushroom->flags |= MUSHROOM_MOVED;
                    rakinEmIn_MushroomPush(obj, i);
                }
            }
            break;
        case 1:
            obj->trans.x += actor->workF[2];
            obj->trans.z += actor->workF[3];
            obj->trans.y += actor->workF[0];
            actor->workF[0] -= actor->workF[1];
            if (actor->workF[1] < 6.0f) {
                actor->workF[1] += 2.0f;
            }
            if (obj->trans.y < -5.0f) {
                if (obj->trans.x < 0.0f && obj->trans.z < 0.0f) {
                    standNo = 0;
                } else if (obj->trans.x > 0.0f && obj->trans.z < 0.0f) {
                    standNo = 1;
                } else if (obj->trans.x < 0.0f && obj->trans.z > 0.0f) {
                    standNo = 2;
                } else {
                    standNo = 3;
                }
                stand = &rakinEmIn_stands[standNo];
                for (i = 0; i < 2; i++) {
                    if (mushroom->flags & (MUSHROOM_IN | MUSHROOM_OUT)) {
                        break;
                    }
                    side = &stand->side[1];
                    if (i == 0) {
                        side = &stand->side[0];
                    }
                    angle = (i != 0) ? -90.0f : 90.0f;
                    SET_VEC(from, *side);
                    SET_VEC(to, obj->trans);
                    rakinEmIn_VecToPolar(&from, &to, &polar);
                    angle = rakinEmIn_AngleAdd(stand->rotY, angle);
                    farDist = 100.0f;
                    nearDist = 62.5f;
                    if (rakinEmIn_AngleRangeCheck(angle, polar.z, 90.0f)) {
                        if (polar.x > nearDist && polar.x < farDist) {
                            SET_VEC(from, obj->trans);
                            SET_VEC(to, stand->center);
                            rakinEmIn_VecToPolar(&from, &to, &polar);
                            actor->workF[0] = 14.0f;
                            actor->workF[1] = 0.0f;
                            actor->workF[2] = sind(polar.z) * 7.0;
                            actor->workF[3] = cosd(polar.z) * 7.0;
                            actor->unk2A = standNo;
                            mushroom->flags |= MUSHROOM_IN;
                        } else if (polar.x >= farDist && polar.x < farDist + 37.5f) {
                            SET_VEC(from, stand->center);
                            SET_VEC(to, obj->trans);
                            rakinEmIn_VecToPolar(&from, &to, &polar);
                            actor->workF[1] = 0.0f;
                            actor->workF[2] = sind(polar.z) * 2.0;
                            actor->workF[3] = cosd(polar.z) * 2.0;
                            mushroom->flags |= MUSHROOM_OUT;
                        }
                    }
                }
            }
            if (obj->trans.y < -175.0f) {
                obj->trans.y = -175.0f;
                actor->comF = 2;
            }
            break;
        case 2:
            if (mushroom->flags & MUSHROOM_IN) {
                actor->workS[0] = rakinEmIn_mushroomPoints[actor->unk28];
            } else if (!(mushroom->flags & MUSHROOM_OUT)) {
                if (obj->trans.x < 0.0f && obj->trans.z < 0.0f) {
                    standNo = 0;
                } else if (obj->trans.x > 0.0f && obj->trans.z < 0.0f) {
                    standNo = 1;
                } else if (obj->trans.x < 0.0f && obj->trans.z > 0.0f) {
                    standNo = 2;
                } else {
                    standNo = 3;
                }
                stand = &rakinEmIn_stands[standNo];
                range = 22500.0f;
                x = abs((s32)(obj->trans.x - stand->center.x));
                z = abs((s32)(obj->trans.z - stand->center.z));
                if (x * x + z * z <= range) {
                    actor->workS[0] = rakinEmIn_mushroomPoints[actor->unk28];
                    actor->unk2A = standNo;
                }
            } else {
                actor->workS[0] = 0;
            }
            actor->comF = 3;
            break;
        case 3:
            if (actor->workS[0] != 0) {
                score = &rakinEmIn_scores[actor->unk2A];
                value = score->score + actor->workS[0];
                if (value < 0) {
                    value = 0;
                } else if (value >= 1000) {
                    value = 999;
                }
                score->score = value;
                if (actor->workS[0] >= 2) {
                    se = 0x15B;
                } else if (actor->workS[0] < 0) {
                    se = 0x15C;
                } else {
                    se = 0x15A;
                }
                HuAudFXPlay(se);
                if (rakinEmIn_rakeActors[actor->unk2A].comF == 0) {
                    omVibrate(actor->unk2A, 10, 0, 10);
                }
            }
            actor->comF = 4;
            if (actor->unk28 != 1) {
                rakinEmIn_mushroomNum--;
            }
            break;
        case 4:
            break;
    }
}

// Loads a mushroom.
void rakinEmIn_MushroomInit(omObjData *obj) {
    MgActor *actor = &rakinEmIn_actors[obj->work[0]];
    Vec *pos;
    void *data;
    s32 dir;
    u8 type;

    if (rakinEmIn_goldNum != 0) {
        type = 2;
        rakinEmIn_goldNum--;
    } else if (rakinEmIn_poisonNum != 0) {
        type = 1;
        rakinEmIn_poisonNum--;
    } else {
        type = 0;
    }
    dir = 0x1A0000;
    obj->model[0] = ModelRead(0x1A000C, 0x6A9);
    data = DataRead(rakinEmIn_mushroomFiles[type] | dir);
    actor->unk20 = HmfAnimCreate(MODEL(obj->model[0]).hmf, data, 0, "kin0_001_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HmfAnimFlagSet(actor->unk20, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    HmfAnimFrameSet(actor->unk20, actor->unk22);
    pos = rakinEmIn_mushroomPos;
    pos += rakinEmIn_RandomPick(24, &rakinEmIn_usedPlaces);
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    actor->unk28 = type;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = rakinEmIn_MushroomMain;
}

// Adds the mushrooms.
void rakinEmIn_MushroomCreate(void) {
    s16 i;

    for (i = 0; i < MUSHROOM_NUM; i++) {
        MgActor *actor = &rakinEmIn_mushroomActors[i];
        omObjData *obj = omAddObj(300, 1, 0, -1, rakinEmIn_MushroomInit);

        obj->work[0] = actor->no = i + ACTOR_MUSHROOM;
        actor->obj = obj;
    }
}

// Step: removes the clock.
void rakinEmIn_TimerEnd(omObjData *obj) {
    if (rakinEmIn_clockTimer != 0) {
        rakinEmIn_clockTimer--;
        if (rakinEmIn_clockTimer == 0) {
            GMesTimerEnd();
        }
    }
    if (rakinEmIn_coasterTimer != 0) {
        rakinEmIn_coasterTimer--;
    }
}

// Step: counts the time down.
void rakinEmIn_TimerMain(omObjData *obj) {
    if (rakinEmIn_stateTimer != 0) {
        rakinEmIn_stateTimer--;
    }
    GMesTimerValueSet((rakinEmIn_stateTimer + 29) / 30);
    if (rakinEmIn_state == GAME_FINISH_MESSAGE) {
        rakinEmIn_coasterTimer = 60;
        GMesCreate(GMES_MES_FINISH_A);
        HuAudSeqFadeOut(40);
        obj->func = rakinEmIn_TimerEnd;
        rakinEmIn_stateTimer = 0;
    }
}

// Step: starts the clock.
void rakinEmIn_TimerStart(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, 30, 160, 28);
    obj->func = rakinEmIn_TimerMain;
}

// Step: waits for the start message.
void rakinEmIn_TimerStartWait(omObjData *obj) {
    switch (rakinEmIn_state) {
        case GAME_START_MESSAGE:
            if (rakinEmIn_stateTimer == 0) {
                GMesCreate(GMES_MES_START_A);
                rakinEmIn_stateTimer++;
            }
            break;
        case GAME_PLAY:
            obj->func = rakinEmIn_TimerStart;
            break;
    }
}

// Stores the place of each player, 0 for the best.
void rakinEmIn_ResultSet(void) {
    u16 rank[4];
    u16 done;
    u16 temp;
    RakeScore *score;
    s16 i;
    s16 j;

    score = rakinEmIn_scores;
    for (i = 0; i < 4; i++, score++) {
        rank[i] = score->score;
    }
    for (j = 0; j < 3; j++) {
        for (i = j + 1; i < 4; i++) {
            if (rank[j] == rank[i]) {
                rank[i] = 0;
            }
        }
    }
    for (j = 0; j < 3; j++) {
        for (i = 3; i > j; i--) {
            if (rank[i] > rank[i - 1]) {
                temp = rank[i];
                rank[i] = rank[i - 1];
                rank[i - 1] = temp;
            }
        }
    }
    for (j = 0, done = 0; j < 4; j++) {
        score = rakinEmIn_scores;
        for (i = 0; i < 4; i++, score++) {
            if (!((done >> i) & 1) && score->score == rank[j]) {
                gPlayers[i].coins_mg_bonus = j;
                done |= 1 << i;
            }
        }
    }
}

// Checks that nothing moves any more.
u8 rakinEmIn_BusyCheck(void) {
    u8 busy = FALSE;
    u8 i;
    MgActor *actor;
    RakeScore *score;

    for (i = 0; i < 4; i++) {
        actor = &rakinEmIn_rakeActors[i];
        if (actor->unk2A != 0) {
            busy = TRUE;
            break;
        }
    }
    if (!busy) {
        for (i = 0; i < MUSHROOM_NUM; i++) {
            actor = &rakinEmIn_mushroomActors[i];
            if (actor->comF & 3) {
                busy = TRUE;
                break;
            }
        }
    }
    if (!busy) {
        for (i = 0; i < 4; i++) {
            score = &rakinEmIn_scores[i];
            if (score->anim != 0) {
                busy = TRUE;
                break;
            }
        }
    }
    return busy ^ 1;
}

// Leaves the minigame.
void rakinEmIn_ExitOverlay(omObjData *obj) {
    osViBlack(0);
    omOvlReturnEx(1);
}

// Waits for the end of the fade.
void rakinEmIn_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = rakinEmIn_ExitOverlay;
    }
}

// Waits for the end and starts the fade.
void rakinEmIn_ExitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = rakinEmIn_ExitWait;
    }
}

// Runs the game each frame.
void rakinEmIn_Main(omObjData *obj) {
    RakeScore *score;
    s16 i;

    switch (rakinEmIn_state) {
        case GAME_INTRO:
            if (rakinEmIn_stateTimer == 0) {
                HuAudFXPlay(0x4A1);
            }
            if (rakinEmIn_stateTimer++ > 30) {
                rakinEmIn_state = GAME_START_MESSAGE;
                PlayMusic(0x2B);
                rakinEmIn_stateTimer = 0;
            }
            break;
        case GAME_START_MESSAGE:
            if (GMesStatGet() == 0) {
                rakinEmIn_state = GAME_PLAY;
                rakinEmIn_stateTimer = 901;
            }
            break;
        case GAME_PLAY:
            if (rakinEmIn_stateTimer == 0 || rakinEmIn_mushroomNum == 0) {
                rakinEmIn_state = GAME_FINISH_MESSAGE;
            }
            break;
        case GAME_FINISH_MESSAGE:
            if (GMesStatGet() == 0 && rakinEmIn_BusyCheck()) {
                if (rakinEmIn_stateTimer < 20) {
                    rakinEmIn_stateTimer++;
                    if (rakinEmIn_stateTimer < 20) {
                        break;
                    }
                }
                for (i = 0; i < 4; i++) {
                    score = &rakinEmIn_scores[i];
                    if (score->score == rakinEmIn_bestScore) {
                        rakinEmIn_winnerNum++;
                    } else if (score->score > rakinEmIn_bestScore) {
                        rakinEmIn_bestScore = score->score;
                        rakinEmIn_winnerNum = 1;
                    }
                }
                rakinEmIn_state = GAME_RESULT;
                if (!_CheckFlag(FLAG_COASTER)) {
                    rakinEmIn_stateTimer = (rakinEmIn_winnerNum == 1) ? 120 : 168;
                    PlayMusic((rakinEmIn_winnerNum >= 2) ? 0x52 : 0x51);
                }
                rakinEmIn_ResultSet();
            }
            break;
        case GAME_RESULT:
            if (_CheckFlag(FLAG_COASTER)) {
                if (rakinEmIn_coasterTimer == 0) {
                    rakinEmIn_state = GAME_LEAVE;
                }
            } else {
                rakinEmIn_stateTimer--;
                if (rakinEmIn_stateTimer == 0) {
                    rakinEmIn_state = GAME_LEAVE;
                }
            }
            break;
        case GAME_LEAVE:
            InitFadeOut(0, 20);
            obj->func = rakinEmIn_ExitWait;
            break;
    }
    rakinEmIn_CameraInit();
}

// Sets the start values of the game.
void rakinEmIn_MainInit(omObjData *obj) {
    rakinEmIn_ActorInit();
    rakinEmIn_AnimInit();
    rakinEmIn_usedPlaces = 0;
    rakinEmIn_StageCreate();
    rakinEmIn_PlayerCreate();
    rakinEmIn_RakeCreate();
    rakinEmIn_MushroomCreate();
    rakinEmIn_ScoreCreate();
    InitFadeIn(0, 16);
    obj->func = rakinEmIn_Main;
    rakinEmIn_state = GAME_INTRO;
    rakinEmIn_stateTimer = 0;
    rakinEmIn_coasterTimer = 0;
    omAddObj(900, 0, 0, -1, rakinEmIn_TimerStartWait);
}

const s16 rakinEmIn_abcText[] = { 0x8260, 0x8261, 0x8262, 0 }; // "ABC"

// Creates all objects.
void rakinEmIn_Init(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfLightColorSet(0, 0, 0, 0);
    HmfLightColorSet(1, 64, 64, 96);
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
    omAddObj(1000, 0, 0, -1, rakinEmIn_MainInit);
    omAddObj(1000, 0, 0, -1, rakinEmIn_ExitCheck);
    GMesPreload(rakinEmIn_abcText, 0);
    GMesPreload(rakinEmIn_abcText, 1);
}
