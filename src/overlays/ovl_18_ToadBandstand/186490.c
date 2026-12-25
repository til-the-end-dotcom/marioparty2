/*
 * Toad Bandstand, two against two: the whole minigame.
 * The notes of a song move along the bottom of the screen, and each player presses A when the own note comes; four
 * frames early or late still count. A mistake costs the team a point. There is an easy and a hard song.
 * toadBandstand_Phase: opening, three parts of the song, result, closing. Objects: the stage with curtain and toad,
 * the players, the notes and the backgrounds.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define RECT_POS(pos) ((s32)((pos) * 4.0) + ((pos) < 0.0f ? 1 : 0))
#define RECT_STEP(start, end)                                                                                      \
    ((s32)((f64)TILE_LAST / ((f32)((s32)((end) * 4.0) + ((end) < 0.0f ? 1 : 0) - (s32)((start) * 4.0) -             \
                                   ((start) < 0.0f ? 1 : 0)) / 4.0) * 1024.0))
#define TILE_SIZE 40
#define TILE_LAST (TILE_SIZE + 1)
#define NOTE_NUM 36     /* length of the song in beats */
#define TIME_NUM 27     /* most notes that a team plays */
#define TEAM_NUM 2
#define PART_NUM 6      /* three times: the conductor shows it, the players play it */
#define SWEAT_NUM 2
#define RAND(num) ((u8)(rand8() % (num)))
#define PLAYER(no) toadBandstand_Players[toadBandstand_PlayerAt[no]]
#define PLAYER_OBJ(no) toadBandstand_PlayerObjs[toadBandstand_PlayerAt[no]]
#define IS_PHASE_START() (toadBandstand_PhaseTimer < toadBandstand_LastPhaseTimer)
#define BANDSTAND toadBandstand_StageObj
#define SLIDE(rate) ((rate) * (rate) * 0.5 + (rate) * 0.5)
#define SHADOW_Y(no) (PLAYER(no)->chara == 2 ? 5.0 : 0.0)
#define SHADOW_Z(no) (PLAYER(no)->chara == 5 ? 122.5f : 140.0f)
#define ADD_BONUS(no) gPlayers[toadBandstand_PlayerAt[no]].coins_mg_bonus += 10
#define SET_LOSE_MOTION(no) Hu3DMotionCopy(PLAYER_OBJ(no)->model[0], PLAYER_OBJ(no)->model[6])
#define SET_WIN_MOTION(no) Hu3DMotionCopy(PLAYER_OBJ(no)->model[0], PLAYER_OBJ(no)->model[5])
#define PLAY_WIN_VOICE(no)                                         \
    dir = files[PLAYER(no)->chara] << 16;                          \
    CharVoicePlay(!(toadBandstand_RandomSeed & 1) ? dir | 0x4E : dir | 0x4F)
#define IS_PLAY_PHASE() (toadBandstand_Phase == PHASE_PLAY1 || toadBandstand_Phase == PHASE_PLAY2 || toadBandstand_Phase == PHASE_PLAY3)
#define NOTE_TIME(team, no) toadBandstand_NoteTime[team][toadBandstand_Notes[team][no] - 1]
#define PRESS_AGE(no) (toadBandstand_Timer - toadBandstand_PressTime[no])
#define SET_MOTION(obj, modelNo, motionNo, start)                                                                  \
    Hu3DMotionAttrChange((obj)->model[modelNo], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE); \
    Hu3DMotionShiftSet((obj)->model[modelNo], Hu3DModelMotionGet((obj)->model[motionNo]), 0,                     \
                        toadBandstand_BeatTime[toadBandstand_Song] - (start), 2)
#define START_SWEAT(no) toadBandstand_SweatTimer[no][toadBandstand_SweatTimer[no][0] < toadBandstand_SweatTimer[no][1] ? 1 : 0] = 0
#define DIR(chara) CharFileNoTbl[chara].motionDir

/* the color of the texture, only its alpha changes */
#define G_CC_DECALRGB_MODULATEA_PRIM 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0
#define BAR_WIDTH 135
#define NOTE_WIDTH 12
#define NOTE_HEIGHT 16
#define NOTES_PER_LINE 12 /* half of them for each of the two players of a team */
#define NOTE_X(col) ((col) * 16 + 52 + ((col) < NOTES_PER_LINE / 2 ? 0 : 42))
#define NOTE_Y(line) ((line) * 23 + 180)
#define MARK_X(line) ((line) * 138 + 43)
/* player that has to play the note */
#define NOTE_GROUP(line, col) ((line) + ((col) < NOTES_PER_LINE / 2 ? 0 : 2))
#define NOTE_SPRITE(line, col) ((line) == 0 ? ((col) < NOTES_PER_LINE / 2 ? 6 : 8) : ((col) < NOTES_PER_LINE / 2 ? 5 : 7))
#define FADE_IN(end) ((toadBandstand_PhaseTimer - (end) + 35) / 30.0f)
#define IS_FADE(end) (toadBandstand_PhaseTimer >= (end) - 35 && toadBandstand_PhaseTimer < (end) - 5)
#define IS_PART(team, no) (toadBandstand_SongTimer >= toadBandstand_PartTime[team][(no) * 2] && toadBandstand_SongTimer <= toadBandstand_PartTime[team][(no) * 2 + 1])
#define GET_FRAME(no)                                                               \
    sprite[no] = HuSprGet(espData[toadBandstand_Sprites[no]].sprGrp, 0); \
    frame[no] = &sprite[no]->res->images[sprite[no]->imageNo]
/* draws a note that is scaled around its center */
#define DRAW_NOTE(x, y, scale)                                                                                    \
    gSPScisTextureRectangle(gMainGfxPos++, (s32)(((x) + 8 - (scale) * 6.0) * 4.0 + 0.0),                      \
                            (s32)(((y) + 8 - (scale) * 8.0) * 4.0 - (scale) * 0.0 + 0.0),                          \
                            (s32)(((x) + 8 + (scale) * 6.0) * 4.0 + 0.0), (s32)(((y) + 8 + (scale) * 8.0) * 4.0 + 0.0), \
                            G_TX_RENDERTILE, (s32)((1.0 / (scale) - 1.0) * 48.0), (s32)((1.0 / (scale) - 1.0) * 48.0), \
                            (s32)(1.0 / (scale) * 1024.0 + 0.5), (s32)(1.0 / (scale) * 1024.0 + 0.5))

/* toadBandstand_Phase: steps of the minigame */
enum {
    PHASE_OPENING,
    PHASE_START,
    PHASE_INTRO,
    PHASE_SHOW1,
    PHASE_PLAY1,
    PHASE_SHOW2,
    PHASE_PLAY2,
    PHASE_SHOW3,
    PHASE_PLAY3,
    PHASE_OUTRO,
    PHASE_FINISH,
    PHASE_RESULT,
    PHASE_RIGHT_WINS,
    PHASE_DRAW,
    PHASE_CLOSING
};

/* toadBandstand_Winner */
enum {
    WINNER_NONE,
    WINNER_LEFT,
    WINNER_RIGHT,
    WINNER_DRAW
};

typedef struct Musician {
    /* 0x00 */ s8 no;
    /* 0x01 */ s8 group; /* 0, 1: left team, 2, 3: right team */
    /* 0x02 */ s8 port;
    /* 0x03 */ s8 chara;
    /* 0x04 */ s8 level; /* -1: not a computer player */
    /* 0x05 */ s8 isPressed[NOTE_NUM]; /* what a computer player is going to do */
    /* 0x29 */ s8 delay[NOTE_NUM];
} Musician; // sizeof 0x4D

extern s16 toadBandstand_SweatTimer[4][SWEAT_NUM];
extern s32 toadBandstand_NoteSounds[TEAM_NUM][NOTE_NUM];
extern u16 toadBandstand_NoteShowTime[2]; // how long before its time a note comes in, for each song
extern f32 toadBandstand_BeatOffset[2];
extern f32 toadBandstand_BeatTime[2]; // frames of a beat, for each song
extern u32 toadBandstand_PhaseTime[15];
extern u32 toadBandstand_PhaseTimeDefault[15];
extern f32 toadBandstand_CurtainX[];
extern f32 toadBandstand_CurtainY[];
extern f32 toadBandstand_CurtainZ[];
extern f32 toadBandstand_CurtainScale[];
extern Gfx toadBandstand_NotesDl[];
extern Gfx toadBandstand_BackDl[];
extern Musician toadBandstand_PlayerData[4];
extern Musician *toadBandstand_Players[4];
extern u16 toadBandstand_Unused860[4]; // only cleared
extern u32 toadBandstand_MissTime[4]; // when a player made the last mistake
extern u32 toadBandstand_PressTime[4]; // when a player played the last note
extern f32 toadBandstand_MotionSpeed;
extern u16 toadBandstand_NoteTime[TEAM_NUM][TIME_NUM];
extern s16 toadBandstand_Phase;
extern f32 toadBandstand_OpeningRate; // 0 to 1: the curtain opens, 1 to 2: the camera moves to the stage
extern u8 toadBandstand_RandomSeed;
extern s32 toadBandstand_NoteAge[4]; // frames since the last note of each group
extern s16 toadBandstand_TuneTimer[4];
extern u16 toadBandstand_TurnTime[13];
extern s16 toadBandstand_Anims[15];
extern f32 toadBandstand_SweatY[4][SWEAT_NUM];
extern s32 toadBandstand_PhaseTimer;
extern u8 toadBandstand_Unused984; // only cleared
extern s32 toadBandstand_SongTimer;
extern s16 toadBandstand_Sprites[15];
extern s32 toadBandstand_LastSongTimer;
extern u16 toadBandstand_Unused9B4[4]; // only cleared
extern u32 toadBandstand_Timer;
extern u8 toadBandstand_Notes[TEAM_NUM][NOTE_NUM];
extern f32 toadBandstand_SweatX[4][SWEAT_NUM];
extern u16 toadBandstand_PartTime[TEAM_NUM][PART_NUM];
extern u8 toadBandstand_Song; // 0: easy, 1: hard
extern s16 toadBandstand_HitNum[TEAM_NUM];
extern omObjData *toadBandstand_StageObj;
extern s32 toadBandstand_LastPhaseTimer;
extern u32 toadBandstand_LastTimer;
extern u16 toadBandstand_SweatAngle[4][SWEAT_NUM];
extern omObjData *toadBandstand_PlayerObjs[4];
extern s16 toadBandstand_NoteNow[4];
extern u16 toadBandstand_IsExiting;
extern u8 toadBandstand_PlayerAt[4];
extern s8 toadBandstand_Winner;
extern s16 toadBandstand_Score[TEAM_NUM];
extern u8 toadBandstand_IsClosing;
extern s8 toadBandstand_NoteState[4];
extern f32 toadBandstand_SweatSpeed[4][SWEAT_NUM];

const s16 toadBandstand_StartText[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0 };

void toadBandstand_NotesDraw(Gfx **, s32, s32);
void toadBandstand_GameMain(omObjData *);
void toadBandstand_StageMain(omObjData *);
void toadBandstand_OvlEntry(void);
void toadBandstand_MotionTimeSet(s16 model, f32 time);
void toadBandstand_GameInit(omObjData *obj);
void toadBandstand_EasySongInit(void);
void toadBandstand_HardSongInit(void);
void toadBandstand_StageInit(omObjData *obj);
void toadBandstand_Player2Init(omObjData *obj);
void toadBandstand_Player4Init(omObjData *obj);
void toadBandstand_Player4Main(omObjData *obj);
void toadBandstand_TexAnimFrameSet(s16 model, s32 value);
void toadBandstand_BackgroundDraw(s16 sprite);
void toadBandstand_BackgroundScrollDraw(s16 sprite, f32 x, f32 y, f32 scale);
void toadBandstand_CameraMain(omObjData *obj);

void toadBandstand_Player1Init(omObjData *obj);
void toadBandstand_PlayerInit(omObjData *obj, s8 no);
void toadBandstand_Player1Main(omObjData *obj);
void toadBandstand_Player3Init(omObjData *obj);
void toadBandstand_Player3Main(omObjData *obj);
void toadBandstand_Player2Main(omObjData *obj);
void toadBandstand_PlayerMain(omObjData *obj, s8 no);

// Sets up the light and the camera and adds the objects of the minigame.
void toadBandstand_OvlEntry(void) {
    u8 camera;

    HmfSprInit(32);
    omInitObjMan(128, 0);
    omSysObjInit();
    Hu3DBackClearSet(1);
    omCameraInit(1);
    camera = omCameraViewAdd();
    ScissorSet(camera, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 50.0f, 200.0f, 5000.0f);
    HmfLightMaxSet(1);
    HmfLightDirSet(0, 0.0f, 0.0f, 90.0f);
    HmfLightColorSet(0, 128, 128, 128);
    HmfLightDirSet(1, 0.0f, 30.0f, 60.0f);
    HmfLightColorSet(1, 255, 255, 255);
    omAddObj(0, 0, 0, -1, toadBandstand_GameInit);
    toadBandstand_StageObj = omAddObj(8, 20, 20, -1, toadBandstand_StageInit);
    omSetStatBit(toadBandstand_StageObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    toadBandstand_PlayerObjs[0] = omAddObj(2, 15, 15, -1, toadBandstand_Player1Init);
    toadBandstand_PlayerObjs[1] = omAddObj(2, 15, 15, -1, toadBandstand_Player2Init);
    toadBandstand_PlayerObjs[2] = omAddObj(2, 15, 15, -1, toadBandstand_Player3Init);
    toadBandstand_PlayerObjs[3] = omAddObj(2, 15, 15, -1, toadBandstand_Player4Init);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, toadBandstand_CameraMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    GMesPreload(toadBandstand_StartText, 1);
    InitFadeIn(0, 16);
}

// Sets the time of a motion.
void toadBandstand_MotionTimeSet(s16 model, f32 time) {
    if (HmfModelData[model].nextMotionNo != 0xFF) {
        HmfModelData[model].nextMotionTime = time;
    }
}

// Clears the state of the game and picks the song.
void toadBandstand_GameInit(omObjData *obj) {
    s32 i;
    s32 j;

    toadBandstand_IsExiting = 0;
    toadBandstand_Phase = PHASE_OPENING;
    toadBandstand_PhaseTimer = 0;
    toadBandstand_Timer = 0;
    toadBandstand_SongTimer = 0;
    toadBandstand_Unused860[0] = toadBandstand_Unused860[1] = toadBandstand_Unused860[2] = toadBandstand_Unused860[3] = 0;
    toadBandstand_Unused9B4[0] = toadBandstand_Unused9B4[1] = toadBandstand_Unused9B4[2] = toadBandstand_Unused9B4[3] = 0;
    toadBandstand_Score[0] = 0;
    toadBandstand_Score[1] = 0;
    toadBandstand_Winner = WINNER_NONE;
    toadBandstand_HitNum[0] = 0;
    toadBandstand_HitNum[1] = 0;
    toadBandstand_RandomSeed = rand8();
    toadBandstand_OpeningRate = 0.0f;
    toadBandstand_Unused984 = 0;
    toadBandstand_TuneTimer[0] = RAND(30) * 2;
    toadBandstand_TuneTimer[1] = RAND(30) * 2;
    toadBandstand_TuneTimer[2] = RAND(30) * 2;
    toadBandstand_TuneTimer[3] = RAND(30) * 2;
    toadBandstand_IsClosing = 0;
    toadBandstand_Song = mgVariantNo;
    toadBandstand_MotionSpeed = 2.0f;
    if (toadBandstand_Song == 0) {
        toadBandstand_EasySongInit();
    } else {
        toadBandstand_HardSongInit();
    }
    for (i = 0; i < PART_NUM / 2; i++) {
        for (j = 0; j < 2; j++) {
            toadBandstand_TurnTime[i * 4 + j] = toadBandstand_PartTime[j][i * 2] - toadBandstand_NoteShowTime[toadBandstand_Song] + toadBandstand_BeatTime[toadBandstand_Song];
            toadBandstand_TurnTime[i * 4 + j + 2] = toadBandstand_PartTime[j][i * 2];
        }
    }
    toadBandstand_TurnTime[12] = toadBandstand_PartTime[0][4] + toadBandstand_NoteShowTime[toadBandstand_Song] + toadBandstand_BeatTime[toadBandstand_Song];
    if (toadBandstand_Song != 0) {
        for (i = 0; i < 15; i++) {
            toadBandstand_PhaseTime[i] = toadBandstand_PhaseTimeDefault[i];
        }
    }
    for (i = 0; i < 4; i++) {
        toadBandstand_Players[i] = &toadBandstand_PlayerData[i];
        bzero(toadBandstand_Players[i], sizeof(Musician));
    }
    for (i = 0; i < 4; i++) {
        toadBandstand_Players[i]->no = i;
        toadBandstand_Players[i]->port = gPlayers[i].port;
        toadBandstand_Players[i]->chara = gPlayers[i].character;
        toadBandstand_Players[i]->group = gPlayers[i].group;
        toadBandstand_PlayerAt[toadBandstand_Players[i]->group] = i;
        toadBandstand_Players[i]->level = (gPlayers[toadBandstand_Players[i]->no].flags & PLAYER_IS_CPU) ? gPlayers[toadBandstand_Players[i]->no].cpu_difficulty : -1;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < NOTE_NUM; j++) {
            toadBandstand_Players[i]->isPressed[j] = toadBandstand_Players[i]->delay[j] = 0;
        }
    }
    {
        s8 missRate[4] = { 7, 10, 20, 30 };
        s8 maxDelay[4] = { 2, 1, 0, 0 };

        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < NOTE_NUM; j++) {
                Musician *player = PLAYER(j % 12 < 6 ? i : i + 2);

                if (player->level != -1) {
                    if (toadBandstand_Notes[i][j] == 0) {
                        player->isPressed[j] = rand8() % missRate[player->level] == 0;
                        player->delay[j] = rand8() % (maxDelay[player->level] * 2 + 1) - maxDelay[player->level] - 1;
                    } else {
                        player->isPressed[j] = rand8() % missRate[player->level] != 0;
                        player->delay[j] = rand8() % (maxDelay[player->level] * 2 + 1) - maxDelay[player->level] - 1;
                    }
                }
            }
        }
    }
    toadBandstand_NoteAge[0] = toadBandstand_NoteAge[1] = toadBandstand_NoteAge[2] = toadBandstand_NoteAge[3] = 0;
    toadBandstand_NoteNow[0] = toadBandstand_NoteNow[1] = toadBandstand_NoteNow[2] = toadBandstand_NoteNow[3] = -1;
    toadBandstand_NoteState[0] = toadBandstand_NoteState[1] = toadBandstand_NoteState[2] = toadBandstand_NoteState[3] = 0;
    toadBandstand_PressTime[0] = toadBandstand_PressTime[1] = toadBandstand_PressTime[2] = toadBandstand_PressTime[3] = 0;
    toadBandstand_MissTime[0] = toadBandstand_MissTime[1] = toadBandstand_MissTime[2] = toadBandstand_MissTime[3] = 0;
    Hu3DHookFuncCreate(0, toadBandstand_NotesDraw, 2);
    obj->func = toadBandstand_GameMain;
}

/* the easy song */
void toadBandstand_EasySongInit(void) {
    s16 i;
    s16 j;

    {
        u8 sound[TEAM_NUM][NOTE_NUM] = {
            {
                    0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 1, 1,
                    0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 1,
                    0, 1, 1, 0, 0, 1, 0, 1, 1, 1, 0, 1,
            },
            {
                    0, 1, 2, 3, 0, 0, 0, 4, 1, 5, 0, 0,
                    0, 6, 7, 8, 0, 6, 9, 0, 1, 8, 0, 0,
                    0, 4, 1, 10, 4, 7, 8, 0, 1, 8, 0, 0,
            }
        };

        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < NOTE_NUM; j++) {
                toadBandstand_NoteSounds[i][j] = sound[i][j] != 0 ? (i == 0 ? 0x4A0 : sound[i][j] + 0x48C) : 0;
            }
        }
    }
    {
        u8 note[TEAM_NUM][NOTE_NUM] = {
            {
                    0, 1, 2, 0, 3, 0, 0, 4, 5, 0, 6, 7,
                    0, 0, 8, 0, 0, 9, 0, 0, 10, 0, 11, 12,
                    0, 13, 14, 0, 0, 15, 0, 16, 17, 18, 0, 19,
            },
            {
                    0, 1, 2, 3, 0, 0, 0, 4, 5, 6, 0, 0,
                    0, 7, 8, 9, 0, 10, 11, 0, 12, 13, 0, 0,
                    0, 14, 15, 16, 17, 18, 19, 0, 20, 21, 0, 0,
            }
        };

        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < NOTE_NUM; j++) {
                toadBandstand_Notes[i][j] = note[i][j];
            }
        }
    }
    {
        u16 time[TEAM_NUM][TIME_NUM] = {
            {
                    284, 295, 317, 351, 362, 385, 396, 564, 598, 631, 654, 665,
                    822, 833, 867, 889, 901, 912, 934, 65535,
            },
            {
                    284, 295, 306, 351, 362, 373, 553, 564, 575, 598, 609, 631,
                    643, 822, 833, 844, 856, 867, 878, 901, 912, 65535,
            }
        };

        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < TIME_NUM; j++) {
                toadBandstand_NoteTime[i][j] = time[i][j];
            }
        }
    }
    {
        u16 part[TEAM_NUM][PART_NUM] = {
            { 251, 351, 520, 620, 789, 889 },
            { 317, 418, 587, 687, 856, 956 }
        };

        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < PART_NUM; j++) {
                toadBandstand_PartTime[i][j] = part[i][j];
            }
        }
    }
}

/* the hard song */
void toadBandstand_HardSongInit(void) {
    s16 i;
    s16 j;

    {
        u8 sound[TEAM_NUM][NOTE_NUM] = {
            {
                    0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1,
                    0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 1, 1,
                    0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1,
            },
            {
                    0, 11, 12, 6, 13, 2, 14, 6, 13, 9, 0, 0,
                    0, 13, 2, 4, 2, 13, 15, 0, 2, 9, 0, 0,
                    0, 4, 4, 16, 2, 4, 17, 18, 19, 8, 0, 0,
            }
        };

        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < NOTE_NUM; j++) {
                toadBandstand_NoteSounds[i][j] = sound[i][j] != 0 ? (i == 0 ? 0x4A0 : sound[i][j] + 0x48C) : 0;
            }
        }
    }
    {
        u8 note[TEAM_NUM][NOTE_NUM] = {
            {
                    0, 1, 0, 2, 0, 0, 0, 3, 0, 4, 0, 5,
                    0, 6, 0, 7, 0, 0, 0, 8, 0, 9, 10, 11,
                    0, 12, 0, 13, 0, 14, 0, 15, 0, 16, 17, 18,
            },
            {
                    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0,
                    0, 10, 11, 12, 13, 14, 15, 0, 16, 17, 0, 0,
                    0, 18, 19, 20, 21, 22, 23, 24, 25, 26, 0, 0,
            }
        };

        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < NOTE_NUM; j++) {
                toadBandstand_Notes[i][j] = note[i][j];
            }
        }
    }
    {
        u16 time[TEAM_NUM][TIME_NUM] = {
            {
                    252, 272, 312, 332, 352, 491, 511, 551, 571, 581, 591, 731,
                    751, 770, 790, 810, 820, 830, 65535,
            },
            {
                    252, 262, 272, 282, 292, 302, 312, 322, 332, 491, 501, 511,
                    521, 531, 541, 561, 571, 731, 741, 751, 760, 770, 780, 790,
                    800, 810, 65535,
            }
        };

        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < TIME_NUM; j++) {
                toadBandstand_NoteTime[i][j] = time[i][j];
            }
        }
    }
    {
        u16 part[TEAM_NUM][PART_NUM] = {
            { 222, 312, 461, 551, 701, 790 },
            { 282, 372, 521, 611, 760, 850 }
        };

        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < PART_NUM; j++) {
                toadBandstand_PartTime[i][j] = part[i][j];
            }
        }
    }
}

// Phases of the game: opening, playing, result and closing; coins and exit.
void toadBandstand_GameMain(omObjData *obj) {
    toadBandstand_LastPhaseTimer = toadBandstand_PhaseTimer;
    toadBandstand_LastTimer = toadBandstand_Timer;
    toadBandstand_LastSongTimer = toadBandstand_SongTimer;
    toadBandstand_PhaseTimer++;
    toadBandstand_Timer++;
    toadBandstand_SongTimer++;
    if (toadBandstand_PhaseTimer >= toadBandstand_PhaseTime[toadBandstand_Phase]) {
        toadBandstand_PhaseTimer -= toadBandstand_PhaseTime[toadBandstand_Phase];
        toadBandstand_Phase++;
        if (_CheckFlag(FLAG_COASTER) && toadBandstand_Phase == PHASE_RESULT) {
            toadBandstand_Phase = PHASE_CLOSING;
            toadBandstand_Winner = WINNER_DRAW;
            if (toadBandstand_Score[0] != toadBandstand_Score[1] || toadBandstand_HitNum[0] != 0 || toadBandstand_HitNum[1] != 0) {
                if (toadBandstand_Score[0] > toadBandstand_Score[1] || (toadBandstand_Score[0] == toadBandstand_Score[1] && (rand8() & 1))) {
                    ADD_BONUS(0);
                    ADD_BONUS(1);
                } else {
                    ADD_BONUS(2);
                    ADD_BONUS(3);
                }
            }
        }
    }
    switch (toadBandstand_Phase) {
        case PHASE_OPENING:
            if (toadBandstand_PhaseTimer == 3) {
                HuAudFXPlay(0x4A1);
            }
            if (toadBandstand_PhaseTimer < -135) {
                s16 pan[4] = { 48, 48, 80, 80 };
                s16 i;

                for (i = 0; i < 4; i++) {
                    if (--toadBandstand_TuneTimer[i] <= 0) {
                        s16 se = HuAudFXPlayPlayerChecked(i == 0 ? 0x4A0 : RAND(20) + 0x48D, i);

                        HuAudFXPanSet(se, pan[i]);
                        HuAudFXVolSet(se, 80 - i % 2 * 20);
                        toadBandstand_TuneTimer[i] = RAND(30) + 10;
                    }
                }
            }
            break;
        case PHASE_START:
            if (IS_PHASE_START()) {
                GMesCreate(GMES_MES_START_A);
            }
            if (omPauseDisableF == 0) {
                omPauseDisableF = 1;
            }
            break;
        case PHASE_INTRO:
            if (IS_PHASE_START()) {
                if (toadBandstand_IsExiting == 0 && omSysExitReq == 0) {
                    PlayMusic(toadBandstand_Song != 0 ? 0x2D : 0x2C);
                }
                toadBandstand_SongTimer = 0;
            }
            break;
        case PHASE_FINISH:
            if (IS_PHASE_START()) {
                u8 i;

                GMesCreate(GMES_MES_FINISH_A);
                for (i = 0; i < 4; i++) {
                    Hu3DModelColorChangeInit(toadBandstand_PlayerObjs[i]->model[11]);
                    if (!(toadBandstand_Players[i]->group & 1)) {
                        Hu3DModelColorChangeInit(toadBandstand_PlayerObjs[i]->model[7]);
                    }
                    Hu3DMotionShiftSet(toadBandstand_PlayerObjs[i]->model[0], Hu3DModelMotionGet(toadBandstand_PlayerObjs[i]->model[1]), 0, 45, 2);
                }
            }
            if (toadBandstand_PhaseTimer < 15) {
                u8 i;

                for (i = 0; i < 4; i++) {
                    if (i % 2 == 0) {
                        Hu3DModelTPLvlSet(PLAYER_OBJ(i)->model[7], 255 - (u8)(toadBandstand_PhaseTimer / 15.0f * 255.0));
                    }
                    Hu3DModelTPLvlSet(PLAYER_OBJ(i)->model[11], 255 - (u8)(toadBandstand_PhaseTimer / 15.0f * 255.0));
                }
            }
            if (toadBandstand_PhaseTimer == 15) {
                u8 i;

                for (i = 0; i < 4; i++) {
                    if (i % 2 == 0) {
                        Hu3DModelAttrChange(PLAYER_OBJ(i)->model[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    }
                    Hu3DModelAttrChange(PLAYER_OBJ(i)->model[11], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
            }
            break;
        case PHASE_RESULT:
            if (IS_PHASE_START()) {
                if (toadBandstand_Score[0] == toadBandstand_Score[1] && toadBandstand_HitNum[0] == 0 && toadBandstand_HitNum[1] == 0) {
                    toadBandstand_Phase = PHASE_DRAW;
                    toadBandstand_Winner = WINNER_DRAW;
                    GMesCreate(GMES_MES_DRAW);
                    if (toadBandstand_IsExiting == 0 && omSysExitReq == 0) {
                        PlayMusic(0x57);
                    }
                } else {
                    if (toadBandstand_Score[0] > toadBandstand_Score[1] || (toadBandstand_Score[0] == toadBandstand_Score[1] && (rand8() & 1))) {
                        toadBandstand_Winner = WINNER_LEFT;
                        ADD_BONUS(0);
                        ADD_BONUS(1);
                        Hu3DMotionAttrChange(BANDSTAND->model[2], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                        Hu3DMotionAttrChange(BANDSTAND->model[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        Hu3DMotionAttrChange(BANDSTAND->model[4], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrChange(BANDSTAND->model[6], HU3D_ATTR_DISPOFF, 0);
                        GMesCreate(GMES_MES_WINNERS_2, PLAYER(1)->chara, PLAYER(0)->chara);
                    } else {
                        toadBandstand_Phase = PHASE_RIGHT_WINS;
                        toadBandstand_Winner = WINNER_RIGHT;
                        ADD_BONUS(2);
                        ADD_BONUS(3);
                        Hu3DMotionAttrChange(BANDSTAND->model[3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                        Hu3DMotionAttrChange(BANDSTAND->model[2], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        Hu3DMotionAttrChange(BANDSTAND->model[5], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
                        Hu3DModelPosSet(BANDSTAND->model[6], 162.5f, 282.5f, 190.0f);
                        Hu3DModelAttrChange(BANDSTAND->model[6], HU3D_ATTR_DISPOFF, 0);
                        GMesCreate(GMES_MES_WINNERS_2, PLAYER(2)->chara, PLAYER(3)->chara);
                    }
                    if (toadBandstand_IsExiting == 0 && omSysExitReq == 0) {
                        PlayMusic(0x52);
                    }
                }
            }
            if (toadBandstand_PhaseTimer < 16) {
                f32 rate = toadBandstand_PhaseTimer / 15.0;
                f32 width = -13.0f;
                f32 height = 22.0f;
                f32 posX[4] = { -100.0f, -200.0f, 100.0f, 200.0f };

                Hu3DMotionTimeSet(BANDSTAND->model[4], rate * 30.0);
                omSetTra(PLAYER_OBJ(0), posX[0] + width * SLIDE(rate), rate * height + 255.0, 140.0f);
                omSetTra(PLAYER_OBJ(1), posX[1] + width * SLIDE(rate), rate * height + 255.0, 140.0f);
                Hu3DModelPosSet(PLAYER_OBJ(0)->model[12], posX[0] + width * SLIDE(rate), height * rate + 255.0 - SHADOW_Y(0), 140.0f);
                Hu3DModelPosSet(PLAYER_OBJ(1)->model[12], posX[1] + 7.5 + width * SLIDE(rate), height * rate + 255.0 - SHADOW_Y(1), SHADOW_Z(1));
                Hu3DModelPosSet(BANDSTAND->model[7], width * SLIDE(rate) + -100.0, height * rate + 230.0, 145.0f);
            }
            if (toadBandstand_PhaseTimer == 15) {
                s32 files[6] = { 2, 3, 7, 4, 5, 6 };
                    s32 dir;

                SET_WIN_MOTION(0);
                SET_WIN_MOTION(1);
                PLAY_WIN_VOICE(0);
                PLAY_WIN_VOICE(1);
                SET_LOSE_MOTION(2);
                SET_LOSE_MOTION(3);
            }
            if (toadBandstand_PhaseTimer >= 15 && toadBandstand_PhaseTimer < 31) {
                f32 rate = 1.0 - (toadBandstand_PhaseTimer - 15.0) / 15.0;

                Hu3DModelTPLvlSet(BANDSTAND->model[6], (1.0 - rate * rate) * 255.0);
            }
            break;
        case PHASE_RIGHT_WINS:
            if (IS_PHASE_START()) {
                toadBandstand_Phase = PHASE_CLOSING;
            } else {
                if (toadBandstand_PhaseTimer < 16) {
                    f32 rate = toadBandstand_PhaseTimer / 15.0;
                    f32 width = 13.0f;
                    f32 height = 22.0f;
                    f32 posX[4] = { -100.0f, -200.0f, 100.0f, 200.0f };

                    Hu3DMotionTimeSet(BANDSTAND->model[5], rate * 30.0);
                    omSetTra(PLAYER_OBJ(2), posX[2] + width * SLIDE(rate), rate * height + 255.0, 140.0f);
                    omSetTra(PLAYER_OBJ(3), posX[3] + width * SLIDE(rate), rate * height + 255.0, 140.0f);
                    // The original takes the height of the shadow from x here instead of y.
                    Hu3DModelPosSet(PLAYER_OBJ(2)->model[12], posX[2] + width * SLIDE(rate) - SHADOW_Y(2), height * rate + 255.0, 140.0f);
                    Hu3DModelPosSet(PLAYER_OBJ(3)->model[12], posX[3] + 7.5 + width * SLIDE(rate), height * rate + 255.0 - SHADOW_Y(3), SHADOW_Z(3));
                    Hu3DModelPosSet(BANDSTAND->model[8], width * SLIDE(rate) + 100.0, height * rate + 230.0, 145.0f);
                }
                if (toadBandstand_PhaseTimer == 15) {
                    s32 files[6] = { 2, 3, 7, 4, 5, 6 };
                    s32 dir;

                    SET_WIN_MOTION(2);
                    SET_WIN_MOTION(3);
                    PLAY_WIN_VOICE(2);
                    PLAY_WIN_VOICE(3);
                    SET_LOSE_MOTION(0);
                    SET_LOSE_MOTION(1);
                }
                if (toadBandstand_PhaseTimer >= 15 && toadBandstand_PhaseTimer < 31) {
                    f32 rate = 1.0 - (toadBandstand_PhaseTimer - 15.0) / 15.0;

                    Hu3DModelTPLvlSet(BANDSTAND->model[6], (1.0 - rate * rate) * 255.0);
                }
                break;
            }
            /* fallthrough */
        case PHASE_DRAW:
            if (!IS_PHASE_START()) {
                if (toadBandstand_Phase == PHASE_DRAW) {
                    if (toadBandstand_PhaseTimer == 15) {
                        SET_LOSE_MOTION(0);
                        SET_LOSE_MOTION(1);
                        SET_LOSE_MOTION(2);
                        SET_LOSE_MOTION(3);
                    }
                    break;
                }
            } else {
                toadBandstand_Phase = PHASE_CLOSING;
            }
            /* fallthrough */
        case PHASE_CLOSING:
            if (IS_PHASE_START()) {
                InitFadeOut(0, 20);
            } else if (toadBandstand_PhaseTimer >= 32) {
                toadBandstand_IsExiting = 1;
            }
            break;
    }
    if (_CheckFlag(FLAG_PRACTICE) && omSysExitReq == 0 && toadBandstand_IsClosing == 0 && toadBandstand_Phase >= PHASE_INTRO && toadBandstand_Phase <= PHASE_OUTRO) {
        u8 i;

        for (i = 0; i < 4; i++) {
            if (toadBandstand_Players[i]->level == -1 && (HuPadBtnDown[toadBandstand_Players[i]->port] & CONT_R)) {
                toadBandstand_IsClosing = 1;
            }
        }
    }
    if (toadBandstand_IsExiting != 0 || omSysExitReq != 0 || toadBandstand_IsClosing != 0) {
        if (omSysExitReq != 0 && toadBandstand_IsClosing == 0) {
            toadBandstand_IsClosing = 1;
        }
        if (toadBandstand_IsClosing != 0) {
            if (toadBandstand_IsClosing == 1) {
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(20);
                HuAudFXFadeOutAll(20);
            }
            toadBandstand_IsClosing++;
            if (toadBandstand_IsClosing < 25) {
                return;
            }
        }
        HuAudSeqFadeOut(40);
        omOvlReturnEx(1);
    }
}

// Loads the stage, the pictures of the notes and the toad.
void toadBandstand_StageInit(omObjData *obj) {
    s32 files[15] = {
        0x280012, 0x280013, 0x280014, 0x280015, 0x280016, 0x280017, 0x280018, 0x280019, 0x28001A,
        0x2A000B, 0x2A000C, 0x2A000D, 0x2A000E, 0x2A000F, 0x2A0010,
    };
    s16 i;

    for (i = 0; i < 15; i++) {
        toadBandstand_Anims[i] = espFileLoad(files[i]);
        if (i < 9) {
            toadBandstand_Sprites[i] = InitEspriteSlot(toadBandstand_Anims[i], 0, 0);
            espDispOff(toadBandstand_Sprites[i]);
        } else {
            toadBandstand_Sprites[i] = SprCreate(1, 0);
            SprAnimSet(toadBandstand_Sprites[i], 0, toadBandstand_Anims[i], 0);
            SprAttrReset(toadBandstand_Sprites[i], 0, 0xFFFF);
            // The condition is always true; the original probably meant &&.
            SprAttrSet(toadBandstand_Sprites[i], 0, (i != 1 || i != 2) ? 0x9008 : 0x1008);
            SprPrioSet(toadBandstand_Sprites[i], 0, 0x1000 - i);
        }
    }
    SprPosSet(toadBandstand_Sprites[1], 0, 91, 200);
    SprPosSet(toadBandstand_Sprites[2], 0, 229, 200);
    HuSprAlphaSet(toadBandstand_Sprites[1], 0, 224);
    HuSprAlphaSet(toadBandstand_Sprites[2], 0, 224);
    for (i = 0; i < 4; i++) {
        SprAttrReset(toadBandstand_Sprites[PLAYER(i)->chara + 9], 0, 0xFFFF);
        SprAttrSet(toadBandstand_Sprites[PLAYER(i)->chara + 9], 0, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU);
        SprPosSet(toadBandstand_Sprites[PLAYER(i)->chara + 9], 0, i >= 2 ? 172 : 34, i % 2 * 23 + 188);
        HuSprAlphaSet(toadBandstand_Sprites[PLAYER(i)->chara + 9], 0, 0);
    }
    obj->model[1] = ModelRead3(0x80031, 0x4B9);
    HmfModelObjAttrSet(obj->model[1], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[1], 0.0f, 120.0f, 135.0f);
    Hu3DModelScaleSet(obj->model[1], 0.85f, 0.85f, 0.85f);
    Hu3DModelRotSet(obj->model[1], 2.5f, 180.0f, 0.0f);
    obj->model[16] = ModelRead3(0x80032, 0x4BD);
    obj->model[17] = ModelRead3(0x80033, 0x4BD);
    obj->model[18] = ModelRead3(0x80034, 0x4BD);
    obj->model[9] = ModelRead3(0x280010, 0x4A9);
    HmfModelObjAttrSet(obj->model[9], 0x600, 0x400);
    Hu3DModelAttrChange(obj->model[9], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DModelHookSet(obj->model[9], obj->model[1], "item_hook");
    Hu3DMotionCopy(toadBandstand_StageObj->model[1], toadBandstand_StageObj->model[16]);
    Hu3DMotionAttrChange(toadBandstand_StageObj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(toadBandstand_StageObj->model[1], 80.0f);
    obj->model[19] = ModelRead3(0xD, 0x889);
    Hu3DModelPosSet(obj->model[19], 2.5f, 110.0f, 100.0f);
    Hu3DModelScaleSet(obj->model[19], 0.75f, 0.75f, 0.75f);
    obj->model[0] = ModelRead3(0x280002, 0x4B9);
    HmfModelObjAttrSet(obj->model[0], 0x600, 0x400);
    obj->model[2] = ModelRead3(0x280000, 0x4D9);
    HmfModelObjAttrSet(obj->model[2], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[2], -300.0f, 170.0f, 0.0f);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    obj->model[3] = ModelRead3(0x280001, 0x4D9);
    HmfModelObjAttrSet(obj->model[3], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[3], 300.0f, 170.0f, 0.0f);
    Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    obj->model[4] = ModelRead3(0x280003, 0x4D9);
    HmfModelObjAttrSet(obj->model[4], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[4], -320.0f, 210.0f, 50.0f);
    Hu3DMotionAttrChange(obj->model[4], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    obj->model[5] = ModelRead3(0x280004, 0x4D9);
    HmfModelObjAttrSet(obj->model[5], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[5], 320.0f, 210.0f, 50.0f);
    Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    obj->model[10] = ModelRead3(0x28000F, 0x4D9);
    obj->model[11] = ModelRead3(0x28000E, 0x4D9);
    obj->model[12] = Hu3DModelLink(obj->model[11]);
    obj->model[13] = Hu3DModelLink(obj->model[10]);
    obj->model[14] = Hu3DModelLink(obj->model[11]);
    obj->model[15] = Hu3DModelLink(obj->model[11]);
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrChange(obj->model[i + 10], HU3D_ATTR_DISPOFF, 0);
    }
    obj->model[6] = ModelRead3(0x280005, 0x4AD);
    HmfModelObjAttrSet(obj->model[6], 0x600, 0);
    Hu3DModelPosSet(obj->model[6], -162.5f, 282.5f, 190.0f);
    Hu3DModelColorChangeInit(obj->model[6]);
    obj->model[7] = ModelRead3(0x280006, 0x4BD);
    HmfModelObjAttrSet(obj->model[7], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[7], -100.0f, 230.0f, 145.0f);
    obj->model[8] = ModelRead3(0x280007, 0x4BD);
    HmfModelObjAttrSet(obj->model[8], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[8], 100.0f, 230.0f, 145.0f);
    obj->func = toadBandstand_StageMain;
}

// Moves the curtain and the stage, and the toad in time with the song.
void toadBandstand_StageMain(omObjData *obj) {
    switch (toadBandstand_Phase) {
        case PHASE_OPENING:
            if (toadBandstand_PhaseTimer == 1) {
                u8 i;

                for (i = 0; i < 4; i++) {
                    Hu3DModelAttrChange(toadBandstand_PlayerObjs[i]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(toadBandstand_PlayerObjs[i]->model[11], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
            }
            toadBandstand_OpeningRate = toadBandstand_PhaseTimer < 91                             ? toadBandstand_PhaseTimer / 90.0f
                         : toadBandstand_PhaseTimer >= 91 && toadBandstand_PhaseTimer < 121   ? 1.0f
                         : toadBandstand_PhaseTimer >= 121 && toadBandstand_PhaseTimer < 151 ? (toadBandstand_PhaseTimer - 120) / 30.0f + 1.0
                                                                     : 2.0f;
            if (toadBandstand_OpeningRate < 1.0) {
                u8 i;

                for (i = 0; i < 6; i++) {
                    f32 rate = toadBandstand_OpeningRate >= (i == 5 ? 0.5 : i / 9.0) ? (toadBandstand_OpeningRate - (i == 5 ? 0.5 : i / 9.0)) / (1.0 / 9.0) : 0.0f;

                    rate = rate * 0.25 + rate * rate * 0.75;
                    if (rate > 35.0) {
                        Hu3DModelAttrChange(obj->model[i + 10], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    } else {
                        f32 scale;

                        rate = rate > 40.0 ? 40.0f : rate;
                        scale = rate * 0.0625 + 0.875;
                        scale *= 1.0 - i * 0.0625;
                        Hu3DModelPosSet(obj->model[i + 10], toadBandstand_CurtainX[i] * (rate * 0.5 + 1.0),
                                            toadBandstand_CurtainY[i] + (80.0 - i * 7.5) * (rate * 0.0), toadBandstand_CurtainZ[i]);
                        Hu3DModelScaleSet(obj->model[i + 10], toadBandstand_CurtainScale[i] * 1.125 * scale, scale * toadBandstand_CurtainScale[i], scale * toadBandstand_CurtainScale[i]);
                    }
                }
            }
            if (toadBandstand_OpeningRate > 1.0 && toadBandstand_OpeningRate <= 1.5) {
                Hu3DModelRotSet(obj->model[1], 5.0 - (toadBandstand_OpeningRate - 1.0) * 10.0, 180.0f, 0.0f);
            }
            if (toadBandstand_PhaseTimer >= toadBandstand_PhaseTime[0] - 20 && toadBandstand_LastPhaseTimer < toadBandstand_PhaseTime[0] - 20) {
                u8 i;

                for (i = 0; i < 6; i++) {
                    Hu3DModelAttrChange(obj->model[i + 10], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrChange(obj->model[i + 7], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionTimeSet(PLAYER_OBJ(i * 2)->model[7], 20.0f);
                }
                for (i = 0; i < 4; i++) {
                    Hu3DModelAttrChange(toadBandstand_PlayerObjs[i]->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(toadBandstand_PlayerObjs[i]->model[11], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(toadBandstand_PlayerObjs[i]->model[12], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionTimeSet(toadBandstand_PlayerObjs[i]->model[0], 20.0f);
                }
            }
            if (toadBandstand_PhaseTimer >= toadBandstand_PhaseTime[0] - 20) {
                Hu3DModelRotSet(obj->model[1], toadBandstand_OpeningRate <= 1.5 ? 10.0 - (toadBandstand_OpeningRate - 1.0) * 20.0 : 0.0f,
                                    180.0 - (toadBandstand_PhaseTimer - (toadBandstand_PhaseTime[0] - 20)) * 9.0, 0.0f);
            }
            break;
        case PHASE_START:
            toadBandstand_OpeningRate = 2.0f;
            if (IS_PHASE_START()) {
                Hu3DMotionCopy(BANDSTAND->model[1], BANDSTAND->model[17]);
                Hu3DMotionAttrChange(BANDSTAND->model[1], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, 0);
                Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
            }
            if (toadBandstand_PhaseTimer == 0) {
                Hu3DMotionTimeSet(BANDSTAND->model[1], 0.0f);
            }
            break;
        case PHASE_INTRO:
            if (IS_PHASE_START()) {
                Hu3DMotionCopy(BANDSTAND->model[1], BANDSTAND->model[18]);
            }
            /* fallthrough */
        case PHASE_SHOW1:
        case PHASE_PLAY1:
        case PHASE_SHOW2:
        case PHASE_PLAY2:
        case PHASE_SHOW3:
        case PHASE_PLAY3:
        case PHASE_OUTRO: {
            s8 i;

            for (i = 0; i < 13; i++) {
                if (toadBandstand_SongTimer >= toadBandstand_TurnTime[i] && toadBandstand_SongTimer <= toadBandstand_TurnTime[i] + toadBandstand_BeatTime[toadBandstand_Song]) {
                    f32 start = i == 0 ? 0.0f : ((i & 1) ? 35.0f : -20.0f);
                    f32 end = i == 12 ? 0.0f : ((i & 1) ? -20.0f : 35.0f);
                    f32 rate = cosdf((toadBandstand_SongTimer - toadBandstand_TurnTime[i]) / toadBandstand_BeatTime[toadBandstand_Song] * 180.0) * -0.5 + 0.5;

                    Hu3DModelRotSet(obj->model[1], 0.0f, start * (1.0 - rate) + end * rate, 0.0f);
                }
                if (toadBandstand_SongTimer == toadBandstand_TurnTime[i]) {
                    if (i % 2 == 1 || i == 12) {
                        Hu3DMotionAttrChange(BANDSTAND->model[2], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
                    } else {
                        Hu3DMotionAttrChange(BANDSTAND->model[2], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    }
                    if (i % 2 == 0 || i == 12) {
                        Hu3DMotionAttrChange(BANDSTAND->model[3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
                    } else {
                        Hu3DMotionAttrChange(BANDSTAND->model[3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    }
                }
                if (toadBandstand_SongTimer >= toadBandstand_TurnTime[i] && toadBandstand_SongTimer <= toadBandstand_TurnTime[i] + 15.0) {
                    f32 left = 0.0f;
                    f32 right = 0.0f;
                    f32 posX[4] = { -100.0f, -200.0f, 100.0f, 200.0f };

                    if (i == 2) {
                        left = (toadBandstand_SongTimer - toadBandstand_TurnTime[2]) / 15.0;
                    } else if (i == 12) {
                        right = 1.0 - (toadBandstand_SongTimer - toadBandstand_TurnTime[i]) / 15.0;
                    } else if (i % 4 == 0 && i > 0) {
                        right = 1.0 - (toadBandstand_SongTimer - toadBandstand_TurnTime[i]) / 15.0;
                    } else if (i % 4 == 2) {
                        left = (toadBandstand_SongTimer - toadBandstand_TurnTime[i]) / 15.0;
                    } else if (i % 4 == 3) {
                        left = 1.0 - (toadBandstand_SongTimer - toadBandstand_TurnTime[i]) / 15.0;
                        right = (toadBandstand_SongTimer - toadBandstand_TurnTime[i]) / 15.0;
                    }
                    Hu3DMotionTimeSet(BANDSTAND->model[4], left * 30.0);
                    omSetTra(PLAYER_OBJ(0), posX[0] - SLIDE(left) * 13.0, left * 22.0 + 255.0, 140.0f);
                    Hu3DModelPosSet(PLAYER_OBJ(0)->model[7], posX[0] - SLIDE(left) * 13.0, left * 22.0 + 255.0, 140.0f);
                    Hu3DModelPosSet(PLAYER_OBJ(0)->model[12], posX[0] - SLIDE(left) * 13.0, left * 22.0 + 255.0 - SHADOW_Y(0), 140.0f);
                    omSetTra(PLAYER_OBJ(1), posX[1] - SLIDE(left) * 13.0, left * 22.0 + 255.0, 140.0f);
                    Hu3DModelPosSet(PLAYER_OBJ(1)->model[12], posX[1] + 7.5 - SLIDE(left) * 13.0, left * 22.0 + 255.0 - SHADOW_Y(1), SHADOW_Z(1));
                    Hu3DModelPosSet(BANDSTAND->model[7], -100.0 - SLIDE(left) * 13.0, left * 22.0 + 230.0, 145.0f);
                    Hu3DMotionTimeSet(BANDSTAND->model[5], right * 30.0);
                    omSetTra(PLAYER_OBJ(2), posX[2] + SLIDE(right) * 13.0, right * 22.0 + 255.0, 140.0f);
                    Hu3DModelPosSet(PLAYER_OBJ(2)->model[7], posX[2] + SLIDE(right) * 13.0, right * 22.0 + 255.0, 140.0f);
                    Hu3DModelPosSet(PLAYER_OBJ(2)->model[12], posX[2] + SLIDE(right) * 13.0, right * 22.0 + 255.0 - SHADOW_Y(2), 140.0f);
                    omSetTra(PLAYER_OBJ(3), posX[3] + SLIDE(right) * 13.0, right * 22.0 + 255.0, 140.0f);
                    Hu3DModelPosSet(PLAYER_OBJ(3)->model[12], posX[3] + 7.5 + SLIDE(right) * 13.0, right * 22.0 + 255.0 - SHADOW_Y(3), SHADOW_Z(3));
                    Hu3DModelPosSet(BANDSTAND->model[8], SLIDE(right) * 13.0 + 100.0, right * 22.0 + 230.0, 145.0f);
                }
            }
            break;
        }
        case PHASE_FINISH:
            if (IS_PHASE_START()) {
                Hu3DMotionCopy(BANDSTAND->model[1], BANDSTAND->model[17]);
            }
            if (toadBandstand_PhaseTimer < 20) {
                Hu3DMotionTimeSet(BANDSTAND->model[1], 78 - toadBandstand_PhaseTimer * 2);
            }
            if (toadBandstand_PhaseTimer == 20) {
                Hu3DMotionTimeSet(BANDSTAND->model[1], 0.0f);
            }
            if (toadBandstand_PhaseTimer == 40) {
                Hu3DMotionCopy(BANDSTAND->model[1], BANDSTAND->model[16]);
                Hu3DMotionAttrChange(BANDSTAND->model[1], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            break;
    }
    toadBandstand_BackgroundScrollDraw(toadBandstand_Sprites[0], 0.0f, 0.0f, 1.0f);
}

// Sets up the first player.
void toadBandstand_Player1Init(omObjData *obj) {
    toadBandstand_PlayerInit(obj, 0);
    obj->func = toadBandstand_Player1Main;
}

// Sets up the second player.
void toadBandstand_Player2Init(omObjData *obj) {
    toadBandstand_PlayerInit(obj, 1);
    obj->func = toadBandstand_Player2Main;
}

// Sets up the third player.
void toadBandstand_Player3Init(omObjData *obj) {
    toadBandstand_PlayerInit(obj, 2);
    obj->func = toadBandstand_Player3Main;
}

// Sets up the fourth player.
void toadBandstand_Player4Init(omObjData *obj) {
    toadBandstand_PlayerInit(obj, 3);
    obj->func = toadBandstand_Player4Main;
}

// Loads one player and their instrument.
void toadBandstand_PlayerInit(omObjData *obj, s8 no) {
    f32 posX[4] = { -100.0f, -200.0f, 100.0f, 200.0f };
    u16 chara = toadBandstand_Players[no]->chara;
    s32 dir = DIR(chara);

    obj->model[0] = ModelRead3(dir | 0xD2, 0x4A9);
    HmfModelObjAttrSet(obj->model[0], 0x600, 0x400);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    omSetTra(obj, posX[toadBandstand_Players[no]->group], 255.0f, 140.0f);
    omSetSca(obj, 0.75f, 0.75f, 0.75f);
    obj->model[1] = ModelRead3(dir, 0x49D);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->model[2] = ModelRead3((toadBandstand_Players[no]->group & 1) ? dir | 0xA9 : dir | 0xA6, 0x49D);
    Hu3DMotionCopy(obj->model[0], obj->model[2]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->model[3] = ModelRead3((toadBandstand_Players[no]->group & 1) ? dir | 0xAA : dir | 0xA7, 0x49D);
    obj->model[4] = ModelRead3((toadBandstand_Players[no]->group & 1) ? dir | 0xAB : dir | 0xA8, 0x49D);
    obj->model[5] = ModelRead3((toadBandstand_RandomSeed & 1) ? dir | 0x4F : dir | 0x4E, 0x49D);
    obj->model[6] = ModelRead3(dir | 0x59, 0x49D);
    obj->model[12] = ModelRead3(0xD, 0x88D);
    Hu3DModelPosSet(obj->model[12], posX[toadBandstand_Players[no]->group] + (toadBandstand_Players[no]->group % 2 == 1 ? 7.5 : 0.0),
                        PLAYER(no)->chara == 2 ? 250.0f : 255.0f,
                        140.0 - (toadBandstand_Players[no]->group % 2 == 1 && toadBandstand_Players[no]->chara == 5) * 17.5);
    Hu3DModelScaleSet(obj->model[12], 0.75f, 0.75f, 0.75f);
    obj->model[11] = ModelRead3(toadBandstand_Players[no]->group % 2 ? (toadBandstand_Players[no]->group < 2 ? 0x28000C : 0x28000D) : 0x28000B, 0x4A9);
    HmfModelObjAttrSet(obj->model[11], 0x600, 0x400);
    Hu3DModelAttrChange(obj->model[11], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DModelHookSet(obj->model[11], obj->model[0], "item_hook");
    if (!(toadBandstand_Players[no]->group & 1)) {
        obj->model[7] = ModelRead3(0x280008, 0x4A9);
        HmfModelObjAttrSet(obj->model[7], 0x600, 0x400);
        Hu3DMotionAttrChange(obj->model[7], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DModelPosSet(obj->model[7], posX[toadBandstand_Players[no]->group], 255.0f, 140.0f);
        Hu3DModelScaleSet(obj->model[7], 0.75f, 0.75f, 0.75f);
        obj->model[8] = ModelRead3(0x280008, 0x4BD);
        obj->model[9] = ModelRead3(0x280009, 0x4BD);
        obj->model[10] = ModelRead3(0x28000A, 0x4BD);
        Hu3DMotionCopy(obj->model[7], obj->model[8]);
        Hu3DMotionAttrChange(obj->model[7], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    }
    obj->model[13] = ModelRead3(0x280011, 0x4AD);
    Hu3DModelColorChangeInit(obj->model[13]);
    Hu3DModelScaleSet(obj->model[13], 0.75f, 0.75f, 0.75f);
    obj->model[14] = ModelRead3(0x280011, 0x4AD);
    Hu3DModelColorChangeInit(obj->model[14]);
    Hu3DModelScaleSet(obj->model[14], 0.75f, 0.75f, 0.75f);
}

// One step of the first player.
void toadBandstand_Player1Main(omObjData *obj) {
    toadBandstand_PlayerMain(obj, 0);
}

// One step of the second player.
void toadBandstand_Player2Main(omObjData *obj) {
    toadBandstand_PlayerMain(obj, 1);
}

// One step of the third player.
void toadBandstand_Player3Main(omObjData *obj) {
    toadBandstand_PlayerMain(obj, 2);
}

// One step of the fourth player.
void toadBandstand_Player4Main(omObjData *obj) {
    toadBandstand_PlayerMain(obj, 3);
}

// Plays when the button is pressed, compares it with the song, and reacts.
void toadBandstand_PlayerMain(omObjData *obj, s8 no) {
    s16 beat[4] = { -2, -2, -2, -2 };
    s16 isPressed[4] = { 0, 0, 0, 0 };
    s16 i;
    s16 j;
    Musician *player;

    for (i = 0; i < 4; i++) {
        if (toadBandstand_Players[i]->level == -1) {
            isPressed[i] = (HuPadBtnDown[toadBandstand_Players[i]->port] & CONT_A) != 0;
        } else {
            f32 time = toadBandstand_PhaseTimer / toadBandstand_BeatTime[toadBandstand_Song] + 0.5;

            if (IS_PLAY_PHASE()) {
                j = toadBandstand_Phase == PHASE_PLAY1 ? 0 : toadBandstand_Phase == PHASE_PLAY2 ? 12 : toadBandstand_Phase == PHASE_PLAY3 ? 24 : 0;

                if ((s16)time < 12) {
                    if (toadBandstand_Players[i]->isPressed[(s16)time + j] != 0
                        && toadBandstand_Players[i]->delay[(s16)time + j] <= (time - (s16)time) * toadBandstand_BeatTime[toadBandstand_Song] - toadBandstand_BeatTime[toadBandstand_Song] / 2.0) {
                        time = (toadBandstand_PhaseTimer - 1) / toadBandstand_BeatTime[toadBandstand_Song] + 0.5;
                        if (toadBandstand_Players[i]->delay[(s16)time + j] > (time - (s16)time) * toadBandstand_BeatTime[toadBandstand_Song] - toadBandstand_BeatTime[toadBandstand_Song] / 2.0) {
                            isPressed[i] = 1;
                        }
                    }
                }
            }
        }
    }
    if (no == 0 && IS_PLAY_PHASE()) {
        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < NOTE_NUM; j++) {
                if (toadBandstand_Notes[i][j] != 0 && NOTE_TIME(i, j) - toadBandstand_BeatTime[toadBandstand_Song] / 2.0 < toadBandstand_SongTimer) {
                    beat[0] = j;
                    beat[1] = j;
                    beat[2] = j;
                    beat[3] = j;
                }
            }
        }
        for (i = 0; i < TEAM_NUM; i++) {
            for (j = 0; j < NOTE_NUM; j++) {
                player = PLAYER(j % 12 >= 6 ? i + 2 : i);
                if (toadBandstand_Notes[i][j] != 0) {
                    if (toadBandstand_SongTimer >= NOTE_TIME(i, j) - 4 && toadBandstand_SongTimer <= NOTE_TIME(i, j) + 4) {
                        beat[player->no] = -1;
                        if (j != toadBandstand_NoteNow[player->group]) {
                            if (isPressed[player->no] != 0) {
                                beat[player->no] = -1;
                                toadBandstand_HitNum[player->group / 2]++;
                                toadBandstand_NoteNow[player->group] = j;
                                toadBandstand_NoteAge[player->group] = 0;
                                toadBandstand_NoteState[player->group] = 1;
                                toadBandstand_PressTime[player->no] = toadBandstand_Timer;
                                SET_MOTION(toadBandstand_PlayerObjs[player->no], 0, 3, 2.0);
                                if (toadBandstand_NoteSounds[i][j] != 0) {
                                    s16 pan[4] = { 48, 48, 80, 80 };
                                    s16 se = HuAudFXPlayPlayerChecked(toadBandstand_NoteSounds[i][j], player->group);

                                    HuAudFXPanSet(se, pan[player->group]);
                                    if (toadBandstand_Song == 1 && i == 1 && j == 21) {
                                        HuAudFXPitchSet(se, -205);
                                    }
                                }
                                if (!(player->group & 1)) {
                                    SET_MOTION(toadBandstand_PlayerObjs[player->no], 7, 9, 2.0);
                                }
                            }
                        } else if (isPressed[player->no] != 0) {
                            beat[player->no] = -1;
                        }
                    } else if (toadBandstand_LastSongTimer >= NOTE_TIME(i, j) - 4 && toadBandstand_LastSongTimer <= NOTE_TIME(i, j) + 4) {
                        if (j != toadBandstand_NoteNow[player->group]) {
                            toadBandstand_Score[player->group / 2]--;
                            if (player->level == -1) {
                                omVibrate(player->no, 10, 0, 10);
                            }
                            START_SWEAT(player->no);
                            toadBandstand_MissTime[player->no] = toadBandstand_Timer;
                        }
                    }
                }
            }
        }
    }
    if (no == 0) {
        if ((toadBandstand_SongTimer >= toadBandstand_PartTime[0][0] && toadBandstand_SongTimer <= toadBandstand_PartTime[1][1]) || (toadBandstand_SongTimer >= toadBandstand_PartTime[0][2] && toadBandstand_SongTimer <= toadBandstand_PartTime[1][3])
            || (toadBandstand_SongTimer >= toadBandstand_PartTime[0][4] && toadBandstand_SongTimer <= toadBandstand_PartTime[1][5])) {
            for (i = 0; i < 4; i++) {
                if (PRESS_AGE(i) > 2.0f * toadBandstand_BeatTime[toadBandstand_Song] / 3.0f + 1.0f && toadBandstand_Timer - toadBandstand_MissTime[i] > toadBandstand_BeatTime[toadBandstand_Song] / 2.0f + 1.0f
                    && beat[i] != -1 && isPressed[i] != 0) {
                    SET_MOTION(toadBandstand_PlayerObjs[i], 0, 4, 4.0);
                    if (toadBandstand_Players[i]->level == -1) {
                        omVibrate(i, 10, 0, 10);
                    }
                    START_SWEAT(i);
                    if (!(toadBandstand_Players[i]->group & 1)) {
                        SET_MOTION(toadBandstand_PlayerObjs[i], 7, 10, 2.0);
                    }
                    toadBandstand_NoteNow[toadBandstand_Players[i]->group] = beat[i];
                    toadBandstand_NoteAge[toadBandstand_Players[i]->group] = 0;
                    toadBandstand_NoteState[toadBandstand_Players[i]->group] = 2;
                    toadBandstand_PressTime[i] = toadBandstand_Timer;
                    toadBandstand_Score[toadBandstand_Players[i]->group / 2] -= 1;
                }
            }
        }
    }
    if (toadBandstand_Phase >= PHASE_INTRO && toadBandstand_Phase <= PHASE_OUTRO) {
        f32 offset;
        f32 length;
        f32 beatRate;

        player = toadBandstand_Players[no];
        offset = toadBandstand_BeatOffset[toadBandstand_Song];
        length = toadBandstand_BeatTime[toadBandstand_Song];
        beatRate = (toadBandstand_SongTimer / toadBandstand_MotionSpeed + offset) / length - (s16)((toadBandstand_SongTimer / toadBandstand_MotionSpeed + offset) / length);

        // The original tests this once too often: the result is overwritten before it is read.
        if (PRESS_AGE(no) / length >= 0.5) {
            i = 0;
        }
        if (PRESS_AGE(no) >= length / 2.0 && toadBandstand_LastTimer - toadBandstand_PressTime[no] < length / 2.0) {
            toadBandstand_NoteState[toadBandstand_Players[no]->group] = 0;
            SET_MOTION(obj, 0, 2, 2.0);
            if (!(player->group & 1)) {
                SET_MOTION(obj, 7, 8, 2.0);
            }
        }
        if (PRESS_AGE(no) >= length / 2.0) {
            if (HmfModelData[obj->model[0]].nextMotionNo == 0xFF) {
                Hu3DMotionTimeSet(obj->model[0], beatRate * 30.0);
                if (!(player->group & 1)) {
                    Hu3DMotionTimeSet(obj->model[7], beatRate * 30.0);
                }
            } else {
                toadBandstand_MotionTimeSet(obj->model[0], beatRate * 30.0);
                if (!(player->group & 1)) {
                    toadBandstand_MotionTimeSet(obj->model[7], beatRate * 30.0);
                }
                Hu3DMotionTimeSet(obj->model[0], PRESS_AGE(no) / length * 30.0);
                if (!(player->group & 1)) {
                    Hu3DMotionTimeSet(obj->model[7], PRESS_AGE(no) / length * 30.0);
                }
            }
        } else {
            if (HmfModelData[obj->model[0]].nextMotionNo == 0xFF) {
                Hu3DMotionTimeSet(obj->model[0], PRESS_AGE(no) / length * 30.0);
                if (!(player->group & 1)) {
                    Hu3DMotionTimeSet(obj->model[7], PRESS_AGE(no) / length * 30.0);
                }
            } else {
                toadBandstand_MotionTimeSet(obj->model[0], PRESS_AGE(no) / length * 30.0);
                if (!(player->group & 1)) {
                    toadBandstand_MotionTimeSet(obj->model[7], PRESS_AGE(no) / length * 30.0);
                }
                Hu3DMotionTimeSet(obj->model[0], beatRate * 30.0);
                if (!(player->group & 1)) {
                    Hu3DMotionTimeSet(obj->model[7], beatRate * 30.0);
                }
            }
        }
        if (no == 0 && toadBandstand_Phase >= PHASE_INTRO && toadBandstand_Phase <= PHASE_OUTRO) {
            Hu3DMotionTimeSet(BANDSTAND->model[1], beatRate * 60.0);
        }
        for (i = 0; i < SWEAT_NUM; i++) {
            if (toadBandstand_SweatTimer[no][i] < 18) {
                f32 headY[6] = { -10.0f, 0.0f, 2.5f, -2.5f, -2.5f, 5.0f };
                f32 angle;
                f32 radius;

                if (toadBandstand_SweatTimer[no][i] == 0) {
                    Hu3DModelAttrChange(obj->model[i + 13], HU3D_ATTR_DISPOFF, 0);
                    toadBandstand_SweatX[no][i] = HmfModelData[obj->model[0]].pos.x;
                    toadBandstand_SweatSpeed[no][i] = 0.0f;
                    toadBandstand_SweatY[no][i] = HmfModelData[obj->model[0]].pos.y + 25.0 + headY[player->chara] * 1.25;
                    toadBandstand_SweatAngle[no][i] = rand8();
                }
                toadBandstand_SweatY[no][i] += toadBandstand_SweatSpeed[no][i];
                toadBandstand_SweatSpeed[no][i] = toadBandstand_SweatSpeed[no][i] - (toadBandstand_SweatTimer[no][i] >= 7 ? 5.625 : 7.5);
                if (toadBandstand_SweatTimer[no][i] == 6) {
                    s16 pan[4] = { 56, 40, 72, 88 };

                    HuAudFXPanSet(HuAudFXPlay(0x1E5), pan[player->group]);
                    toadBandstand_SweatSpeed[no][i] = toadBandstand_SweatSpeed[no][i] * -0.375;
                }
                angle = toadBandstand_SweatAngle[no][i] % 360;
                radius = (toadBandstand_SweatAngle[no][i] % 100 / 100.0 * 50.0 + 20.0) * ((toadBandstand_SweatTimer[no][i] - 6) / 6.0);
                Hu3DModelPosSet(obj->model[i + 13], toadBandstand_SweatX[no][i] + sindf(angle) * radius, toadBandstand_SweatY[no][i] + 255.0,
                                    cosdf(angle) * radius * 0.0 + 140.0 - (toadBandstand_SweatTimer[no][i] >= 7 ? (toadBandstand_SweatTimer[no][i] - 6) / 12.0 * 50.0 : 0.0));
                Hu3DModelTPLvlSet(obj->model[i + 13], toadBandstand_SweatTimer[no][i] >= 12 ? (255.0 - (toadBandstand_SweatTimer[no][i] - 11) / 6.0 * 255.0) : 255);
                toadBandstand_SweatTimer[no][i]++;
            } else if (toadBandstand_SweatTimer[no][i] == 18) {
                Hu3DModelAttrChange(obj->model[i + 13], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                toadBandstand_SweatTimer[no][i]++;
            }
        }
    }
}

// Sets the frame of the texture animation of a model.
void toadBandstand_TexAnimFrameSet(s16 model, s32 value) {
    HmfModel *m = &HmfModelData[model];

    m->hmf->colorMotion->time = (s16)value;
}

/* draws the notes of the song at the bottom of the screen */
void toadBandstand_NotesDraw(Gfx **gfx, s32 camera, s32 layer) {
    HuSprite *sprite[16];
    HuSprBitmap *frame[16];
    f32 fade;
    s32 i;
    s32 j;

    if (!(toadBandstand_Phase == PHASE_START && toadBandstand_PhaseTimer <= toadBandstand_PhaseTime[PHASE_START] - 35) && toadBandstand_Phase != PHASE_OPENING
        && !(toadBandstand_Phase == PHASE_OUTRO && toadBandstand_PhaseTimer >= toadBandstand_PhaseTime[PHASE_OUTRO] - 5) && toadBandstand_Phase < PHASE_FINISH) {
        if (toadBandstand_Phase == PHASE_START && IS_FADE(toadBandstand_PhaseTime[PHASE_START])) {
            fade = FADE_IN(toadBandstand_PhaseTime[PHASE_START]);
        } else if (toadBandstand_Phase == PHASE_OUTRO && IS_FADE(toadBandstand_PhaseTime[PHASE_OUTRO])) {
            fade = 1.0 - FADE_IN(toadBandstand_PhaseTime[PHASE_OUTRO]);
        } else {
            fade = 1.0f;
        }
    } else {
        fade = 0.0f;
    }
    gSPDisplayList(gMainGfxPos++, toadBandstand_NotesDl);
    gDPSetCombineMode(gMainGfxPos++, G_CC_DECALRGB_MODULATEA_PRIM, G_CC_DECALRGB_MODULATEA_PRIM);
    gDPSetPrimColor(gMainGfxPos++, 0, 0, 255, 255, 255, fade * 224.0f);
    if (fade > 0.0) {
        for (j = 0; j < 4; j++) {
            HuSprAlphaSet(toadBandstand_Sprites[PLAYER(j)->chara + 9], 0, fade * 256.0);
        }
    }
    if (fade > 0.0 && fade < 1.0) {
        gDPSetColorDither(gMainGfxPos++, G_CD_NOISE);
    }
    gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 0);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
    for (i = 1; i < 3; i++) {
        GET_FRAME(i);
        for (j = 0; j < 8; j++) {
            gDPLoadTextureTile(gMainGfxPos++, frame[i]->pixels, G_IM_FMT_RGBA, G_IM_SIZ_16b, BAR_WIDTH, 0, 0, j * 6,
                               BAR_WIDTH, j * 6 + 6, 0, G_TX_MIRROR | G_TX_CLAMP, G_TX_MIRROR | G_TX_CLAMP, G_TX_NOMASK,
                               G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            if (fade > 0.0) {
                gSPScisTextureRectangle(gMainGfxPos++, (s32)((i == 2 ? 162 : 24) * 4.0), (s32)((j * 6 + 176) * 4.0),
                                        (s32)(((i == 2 ? 162 : 24) + BAR_WIDTH) * 4.0), (s32)((j * 6 + 176 + 6) * 4.0),
                                        G_TX_RENDERTILE, 0, j * 6 * 32, 1 << 10, 1 << 10);
            }
        }
    }
    gDPPipeSync(gMainGfxPos++);
    gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 128);
    gDPSetCombineMode(gMainGfxPos++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
    if (fade > 0.0) {
        gDPSetColorDither(gMainGfxPos++, G_CD_DISABLE);
    }
    if (toadBandstand_Phase >= PHASE_SHOW1 && toadBandstand_Phase <= PHASE_PLAY3) {
        if (toadBandstand_Phase == PHASE_SHOW1 || toadBandstand_Phase == PHASE_SHOW2 || toadBandstand_Phase == PHASE_SHOW3) {
            u8 line;
            u8 col;
            u8 note;
            u8 no;

            for (line = 0; line < TEAM_NUM; line++) {
                for (col = 0; col < NOTES_PER_LINE; col++) {
                    note = col + (toadBandstand_Phase == PHASE_SHOW2 ? 12 : toadBandstand_Phase == PHASE_SHOW3 ? 24 : 0);
                    if (col % 6 == 0) {
                        no = NOTE_SPRITE(line, col);
                        GET_FRAME(no);
                        gDPLoadTextureBlock(gMainGfxPos++, frame[no]->pixels, G_IM_FMT_RGBA, G_IM_SIZ_16b, NOTE_WIDTH,
                                            NOTE_HEIGHT, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK,
                                            G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    }
                    if (toadBandstand_Notes[line][note] != 0) {
                        u8 time;

                        if (toadBandstand_SongTimer < NOTE_TIME(line, note) - toadBandstand_NoteShowTime[toadBandstand_Song]) {
                            break;
                        }
                        time = toadBandstand_SongTimer - (NOTE_TIME(line, note) - toadBandstand_NoteShowTime[toadBandstand_Song]);
                        DRAW_NOTE(NOTE_X(col), NOTE_Y(line), (time == 0 ? 1.75 : time == 1 ? 1.5 : 1.0));
                    }
                }
            }
        } else {
            u8 line;
            u8 col;
            u8 note;
            u8 no;

            for (line = 0; line < TEAM_NUM; line++) {
                for (col = 0; col < NOTES_PER_LINE; col++) {
                    note = col + (toadBandstand_Phase == PHASE_PLAY2 ? 12 : toadBandstand_Phase == PHASE_PLAY3 ? 24 : 0);
                    if (col % 6 == 0) {
                        no = NOTE_SPRITE(line, col);
                        GET_FRAME(no);
                        gDPLoadTextureBlock(gMainGfxPos++, frame[no]->pixels, G_IM_FMT_RGBA, G_IM_SIZ_16b, NOTE_WIDTH,
                                            NOTE_HEIGHT, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK,
                                            G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    }
                    if (toadBandstand_Notes[line][note] != 0) {
                        s32 x = NOTE_X(col);
                        s32 y = NOTE_Y(line);
                        f32 scale = 1.0f;

                        if (toadBandstand_NoteNow[NOTE_GROUP(line, col)] == note && toadBandstand_NoteState[NOTE_GROUP(line, col)] == 1) {
                            if (toadBandstand_NoteAge[NOTE_GROUP(line, col)] != 0) {
                                scale = toadBandstand_NoteAge[NOTE_GROUP(line, col)] == 1 ? 1.5f : 1.0f;
                            } else {
                                scale = 1.75f;
                            }
                        }
                        DRAW_NOTE(x, y, scale);
                    }
                }
            }
        }
    }
    if (toadBandstand_Phase >= PHASE_SHOW1 && toadBandstand_Phase <= PHASE_OUTRO) {
        u8 line;

        /* the marks that show the beat of the song */
        for (line = 0; line < TEAM_NUM; line++) {
            u8 part = IS_PART(line, 0) ? 1 : IS_PART(line, 1) ? 2 : IS_PART(line, 2) ? 3 : 0;

            if (part != 0) {
                u8 no = line + 3;
                s32 x;
                s32 left;
                s32 right;

                GET_FRAME(no);
                gDPLoadTextureBlock(gMainGfxPos++, frame[no]->pixels, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 48, 0,
                                    G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                                    G_TX_NOLOD);
                x = 22 + line * 138
                    + (toadBandstand_SongTimer - toadBandstand_PartTime[line][part * 2 - 2]) * 144
                          / (toadBandstand_PartTime[line][part * 2 - 1] - toadBandstand_PartTime[line][part * 2 - 2]);
                left = line * 138 + 43;
                right = line * 138 + 156;
                gSPScisTextureRectangle(gMainGfxPos++, (s32)(x < left ? left * 4.0 : x * 4.0), (s32)(176 * 4.0),
                                        (s32)(right < x + 16 ? right * 4.0 : (x + 16) * 4.0), (s32)(223 * 4.0), G_TX_RENDERTILE,
                                        x < left ? (left - x) << 5 : 0, 0, 1 << 10, 1 << 10);
            }
        }
    }
    gDPSetRenderMode(gMainGfxPos++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
    gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 0);
    gDPSetPrimColor(gMainGfxPos++, 0, 0, 255, 255, 255, 255);
    toadBandstand_NoteAge[0]++;
    toadBandstand_NoteAge[1]++;
    toadBandstand_NoteAge[2]++;
    toadBandstand_NoteAge[3]++;
}

// Draws a background without moving it.
void toadBandstand_BackgroundDraw(s16 sprite) {
    toadBandstand_BackgroundScrollDraw(sprite, 0.0f, 0.0f, 1.0f);
}

/* draws the picture behind the models, which moves with the camera */
void toadBandstand_BackgroundScrollDraw(s16 sprite, f32 x, f32 y, f32 scale) {
    HuSprite *spr;
    HuSprBitmap *frame;
    s16 row;
    s16 col;

    if (toadBandstand_OpeningRate < 1.0) {
        scale = 6.196 / (2.0 * (1.0 - toadBandstand_OpeningRate) + 1.5020606060606061);
        y = sindf(220.0f) * 14.0 + -187.5 + scale / 4.125 * (1.0 - toadBandstand_OpeningRate) * 262.0;
    } else {
        scale = (2.0 - toadBandstand_OpeningRate) * 100.0 / 32.0 + 1.0;
        y = (2.0 - toadBandstand_OpeningRate) * 100.0;
        y = sindf((2.0 - toadBandstand_OpeningRate) * 220.0) * 14.0 + y * -1.875;
    }
    spr = HuSprGet(espData[sprite].sprGrp, 0);
    frame = &spr->res->images[spr->imageNo];
    gSPDisplayList(gMainGfxPos++, toadBandstand_BackDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
    for (row = 0; row < 240; row += TILE_SIZE) {
        for (col = 0; col < 320; col += TILE_SIZE) {
            f32 left = (col - 160) * scale + 160.0f + x;
            f32 right = (col + TILE_LAST - 160) * scale + 160.0f + x;
            f32 top = (row - 120) * scale + 120.0f + y;
            f32 bottom = (row + TILE_LAST - 120) * scale + 120.0f + y;

            gDPLoadTextureTile(gMainGfxPos++, &((u8 *)frame->pixels)[col + row * 320], G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, 0, 0,
                               TILE_LAST, TILE_LAST, 0, G_TX_MIRROR | G_TX_CLAMP, G_TX_MIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                               G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(gMainGfxPos++, RECT_POS(left), RECT_POS(top), RECT_POS(right), RECT_POS(bottom),
                                    G_TX_RENDERTILE, 0, 0,
                                    RECT_STEP(left, right),
                                    RECT_STEP(top, bottom));
        }
    }
}

// Moves the camera, also from the opening to the stage.
void toadBandstand_CameraMain(omObjData *obj) {
    Vec pos;
    Vec at;
    Vec up;
    f32 fov = 0.0f;
    f32 z = 0.0f;
    f32 y;
    f32 zoom;

    if (toadBandstand_OpeningRate < 1.0) {
        zoom = 4.125f;
        fov = 2.0 * (1.0 - toadBandstand_OpeningRate);
        y = -114.86f;
    } else {
        f32 rate = sindf((toadBandstand_OpeningRate - 1.0) * 180.0) * -0.125 + (2.0 - toadBandstand_OpeningRate);

        zoom = rate * 100.0 / 32.0 + 1.0;
        y = rate * 100.0;
        y = ((1.0 - (1.0 - y) * (1.0 - y)) * 0.0043 + y * 0.9957) * -2.0;
    }
    pos.x = 0.0f;
    pos.y = y + 1778.465;
    pos.z = z + 4823.96;
    at.x = 0.0f;
    at.y = y + 228.595;
    at.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DCamSetPerspective(0, 6.196 / zoom + fov, 4000.0f, 8000.0f);
    omOutViewDataSingle.x = 0.0f;
    omOutViewDataSingle.z = 0.0f;
    omOutViewDataSingle.rot = 0.0f;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = omOutViewDist;
    omOutViewDataSingle.dist = omOutViewBack;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}
