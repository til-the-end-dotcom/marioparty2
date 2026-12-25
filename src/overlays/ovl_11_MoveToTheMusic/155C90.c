/*
 * Move to the Music, one against three: the whole minigame.
 * The leader shows moves to the beat with the buttons and the stick, then the three others repeat them from memory.
 * moveToTheMusic_Phase: opening, two rounds of leader, wait and repeat, then the result and closing. A player who
 * makes a mistake stumbles; the times are counted in beats of the song.
 * Main parts: moveToTheMusic_GameMain (phases), moveToTheMusic_PlayerMain (moves, computer players), and the pictures
 * of the moves in the bar.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/sprite.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define ROUND_NUM 2
#define BEAT_NUM 6
/* frames from one beat to the next */
#define BEAT_LENGTH 30

/* the last move of a player was a mistake */
#define SOUND_MISS 7

#define LEADER (moveToTheMusic_PlayerAt[0])

/* the frame when the counter gets to a time, also when it skips a frame */
#define IS_TIME(time) (moveToTheMusic_PhaseTimer >= (time) && moveToTheMusic_PhasePrevTimer < (time))
/* first frame of a phase */
#define IS_PHASE_START() (moveToTheMusic_PhaseTimer < moveToTheMusic_PhasePrevTimer)

/* a player of the team made a mistake, index: 1 to 3 */
#define IS_OUT(index) (moveToTheMusic_IsOut[(index) - 1] != 0)

/* gives the player another face */
#define SET_FACE(face, model, player, no)                                                                              \
    (face = HuCharTexAnimLoad(model, 1, (player)->chara,                                                             \
                                HuCharFaceDataNo2Get((player)->chara, 1, no) | CharFileNoTbl[(player)->chara].motionDir),   \
     HuCharTexAnimStart(model, 1, (player)->chara, face))

#define SIGN(value) ((value) < 0 ? -1 : (value) > 0)

/* what a computer player does in this round */
#define COM_MOVE(phase) (player->moves[moveToTheMusic_Phase < (phase) ? 0 : 1][beat])
#define COM_DELAY(phase) (player->delay[moveToTheMusic_Phase < (phase) ? 0 : 1][beat])

/* the player stumbles */
#define MISS()                                                                                                         \
    Hu3DMotionCopy(obj->model[moveToTheMusic_Motion[no]], obj->motion[4]);                             \
    if (player->index != 0) {                                                                                          \
        Hu3DModelAttrChange(moveToTheMusic_StageObj->model[player->index + 8], HU3D_ATTR_DISPOFF, 0);                         \
    }                                                                                                                  \
    if (player->level == -1) {                                                                                         \
        omVibrate(player->no, 10, 0, 10);                                                                    \
    }                                                                                                                  \
    moveToTheMusic_MoveTime[no] = moveToTheMusic_MoveStart[no] =                                      \
        Hu3DModelMotionMaxTimeGet(obj->motion[4]) / 30.0 * 30.0;                                                             \
    moveToTheMusic_TimingScore -= moveToTheMusic_TimingScore > 0 ? 1 : 0;                                  \
    moveToTheMusic_LastSound[player->index] = SOUND_MISS;                                                      \
    moveToTheMusic_VoiceWait[player->index] = moveToTheMusic_VoiceDelay[player->chara][SOUND_MISS]

/* goes from 0 to 1 between start and start + length */
#define CURVE(start, length)                                                                                           \
    ((1.0 - cosdf(((u32)moveToTheMusic_PhaseTimer - (start)) * 180.0 / (f32)(length))) / 2.0)

/* alpha of a picture that appears at the end of a camera move */
#define FADE_RATE(rate) ((u16)(((rate) - 0.25) * 256.0 / 0.375))
#define FADE_ALPHA(rate) ((u16)((rate) <= 0.25 ? 0.0 : (rate) >= 0.625 ? 256.0 : FADE_RATE(rate)))
#define OUT_ALPHA(rate, no)                                                                                            \
    ((u16)((rate) <= 0.25                                                 ? 0.0                                        \
           : (rate) >= 0.625 && moveToTheMusic_IsOut[no] != 0 ? 256.0                                      \
                                                                          : FADE_RATE(rate)))

/* a value between the two views */
#define BLEND(list) (list[from] * (1.0 - rate) + rate * list[to])

#define FILE_NO(player, no) (CharFileNoTbl[(player)->chara].motionDir | (no))
#define VOICE(voice, no) ((voice) << 16 | (no))

/* position in quarters of a pixel; one more when it is outside of the screen */
#define RECT_POS(pos) ((s32)((pos) * 4.0) + ((pos) < 0.0f ? 1 : 0))

/* size of a step in the picture, so that a tile fills the space between two positions */
#define RECT_STEP(start, end)                                                                                          \
    ((s32)((f64)TILE_LAST /                                                                                            \
           ((f32)((s32)((end) * 4.0) + ((end) < 0.0f ? 1 : 0) - (s32)((start) * 4.0) - ((start) < 0.0f ? 1 : 0)) /     \
            4.0) *                                                                                                     \
           1024.0))

/* the leader shows moves in this phase */
#define IS_LEADER_PHASE()                                                                                              \
    ((moveToTheMusic_Phase == PHASE_OPENING || moveToTheMusic_Phase == PHASE_LEADER_1) ||      \
     (moveToTheMusic_Phase == PHASE_CHANGE || moveToTheMusic_Phase == PHASE_LEADER_2))

/* ends of the bar with the moves */
#define BAR_LEFT 42
#define BAR_RIGHT 294

#define LOAD_SPRITE(no)                                                                                                \
    sprites[no] = HuSprGet(espData[moveToTheMusic_StepSprites[no]].sprGrp, 0);                \
    frames[no] = &sprites[no]->res->images[sprites[no]->imageNo]

/* picture of a move, 12 * 14 pixels */
#define LOAD_MOVE(no)                                                                                                  \
    LOAD_SPRITE(no);                                                                                                   \
    gDPLoadTextureBlock(gMainGfxPos++, frames[no]->pixels, G_IM_FMT_RGBA, G_IM_SIZ_16b, 12, 14, 0, G_TX_CLAMP,     \
                        G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD)

/* x, y: middle of the picture */
#define DRAW_MOVE(x, y, scale)                                                                                         \
    gSPScisTextureRectangle(gMainGfxPos++, (s32)(((x) - (scale) * 6.0) * 4.0 + 0.0),                              \
                            (s32)(((y) - (scale) * 7.0) * 4.0 - (scale) * 0.0 + 0.0),                                  \
                            (s32)(((x) + (scale) * 6.0) * 4.0 + 0.0), (s32)(((y) + (scale) * 7.0) * 4.0 + 0.0),        \
                            G_TX_RENDERTILE, (s32)((1.0 / (scale) - 1.0) * 48.0), (s32)((1.0 / (scale) - 1.0) * 48.0), \
                            (s32)(1.0 / (scale) * 1024.0 + 0.5), (s32)(1.0 / (scale) * 1024.0 + 0.5))

/* the picture of the current move jumps up on the beat */
#define BEAT_SCALE()                                                                                                   \
    (i == (time + 7) / BEAT_LENGTH && time >= 0 &&                                                                     \
             moveToTheMusic_Moves[(time + 7) / BEAT_LENGTH] != MOVE_NONE && time % BEAT_LENGTH < 7         \
         ? sindf((time + 7) % BEAT_LENGTH / 15.0f * 180.0) * 0.75 + 1.0                                  \
         : 1.0)

#define TILE_SIZE 40
#define TILE_LAST (TILE_SIZE + 1)

/* moveToTheMusic_Phase: steps of the minigame */
enum {
    PHASE_OPENING,
    PHASE_LEADER_1,
    PHASE_WAIT_1,
    PHASE_REPEAT_1,
    PHASE_CHANGE,
    PHASE_LEADER_2,
    PHASE_WAIT_2,
    PHASE_REPEAT_2,
    PHASE_ANNOUNCE,
    PHASE_LEADER_WINS,
    PHASE_TEAM_WINS,
    PHASE_CLOSING
};

/* moves of the dance */
enum { MOVE_NONE, MOVE_FREE, MOVE_A, MOVE_B, MOVE_Z, MOVE_UP, MOVE_DOWN, MOVE_LEFT, MOVE_RIGHT };

typedef struct Player {
    /* 0x00 */ s8 no;
    /* 0x01 */ s8 index; /* 0: the leader, 1 to 3: the team */
    /* 0x02 */ s8 port;
    /* 0x03 */ s8 chara;
    /* 0x04 */ s8 level;                      /* -1: not a computer player */
    /* 0x05 */ s8 moves[ROUND_NUM][BEAT_NUM]; /* what a computer player does */
    /* 0x11 */ s8 delay[ROUND_NUM][BEAT_NUM];
} Player; // sizeof 0x1D

extern u32 moveToTheMusic_PhaseTime[]; // length of each phase
extern u8 moveToTheMusic_HitBeats[ROUND_NUM][BEAT_NUM]; // beats of each round that have a move
extern s32 moveToTheMusic_MoveVoice[][7];
extern s32 moveToTheMusic_VoiceDelay[][8];
extern Gfx moveToTheMusic_BarDl[];
extern Gfx moveToTheMusic_PictureDl[];
extern Player moveToTheMusic_PlayerData[4];
extern Player *moveToTheMusic_Players[4];
extern s16 moveToTheMusic_ChannelVolume;
extern u8 moveToTheMusic_BeatPlayers[BEAT_NUM]; // for each beat, the players that did the move, one bit each
extern s32 moveToTheMusic_LastBeat[4];
extern s16 moveToTheMusic_MoveStart[4];
extern u8 moveToTheMusic_ExitFade; // frames of the fade at the end, 0 before it
extern u8 moveToTheMusic_IsOut[3]; // whether each of the three followers is out
extern s16 moveToTheMusic_BarSprites[8];
extern u8 moveToTheMusic_Winner; // for the camera: 1 the leader has won, 2 the three others
extern s16 moveToTheMusic_TimingScore; // up to 100: moves on the beat minus mistakes. Nothing reads it
extern s32 moveToTheMusic_PhasePrevTimer;
extern s32 moveToTheMusic_PrevTimer;
extern omObjData *moveToTheMusic_StageObj;
extern s16 moveToTheMusic_MoveTime[4];
extern u32 moveToTheMusic_MarkTime[4];
extern omObjData *moveToTheMusic_PlayerObjs[4];
extern s16 moveToTheMusic_SyncStep;
extern s32 moveToTheMusic_PhaseTimer;
extern s16 moveToTheMusic_LastStickX[4];
extern s16 moveToTheMusic_LastStickY[4];
extern s16 moveToTheMusic_LastSound[4];
extern s32 moveToTheMusic_FaceAnim[4];
extern u8 moveToTheMusic_PlayerAt[4]; // player number of each place
extern s16 moveToTheMusic_Phase;
extern u8 moveToTheMusic_IsHard; // the harder song, with more moves
extern s16 moveToTheMusic_SyncShift; // frames that the song is off the beat; the game makes up for them step by step
extern s16 moveToTheMusic_BackSprite;
extern s32 moveToTheMusic_Motion[4]; // motion of each player
extern s32 moveToTheMusic_Timer;
extern s16 moveToTheMusic_StepSprites[11];
extern u8 moveToTheMusic_Moves[BEAT_NUM]; // moves of the leader, one for each beat
extern u16 moveToTheMusic_ExitTimer;
extern s16 moveToTheMusic_VoiceWait[4];

const s16 moveToTheMusic_StartText[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0 };

s32 CharVoiceDecode(u32, void *);
void moveToTheMusic_Player1Main(omObjData *obj);
void moveToTheMusic_Player2Main(omObjData *obj);
void moveToTheMusic_Player3Main(omObjData *obj);
void moveToTheMusic_Player4Main(omObjData *obj);
void moveToTheMusic_PlayerMain(omObjData *obj, s8 no);
void moveToTheMusic_GameInit(omObjData *obj);
void moveToTheMusic_GameMain(omObjData *obj);
void moveToTheMusic_StageInit(omObjData *obj);
void moveToTheMusic_BackgroundMain(omObjData *obj);
void moveToTheMusic_Player1Init(omObjData *obj);
void moveToTheMusic_Player2Init(omObjData *obj);
void moveToTheMusic_Player3Init(omObjData *obj);
void moveToTheMusic_Player4Init(omObjData *obj);
void moveToTheMusic_PlayerInit(omObjData *obj, s8 no);
void moveToTheMusic_MoveBarDraw(Gfx **gfxp, s32, s32);
void moveToTheMusic_PictureDraw(s16 sprite, f32 x, f32 y, f32 scale);
void moveToTheMusic_CameraMain(omObjData *obj);

// Starts the minigame.
void moveToTheMusic_OvlEntry(void) {
    u8 camera;

    HmfSprInit(32);
    omInitObjMan(128, 0);
    omSysObjInit();
    Hu3DBackClearSet(0);
    omCameraInit(1);
    camera = omCameraViewAdd();
    ScissorSet(camera, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 50.0f, 200.0f, 5000.0f);
    HmfLightMaxSet(2);
    HmfLightDirSet(0, 0.0f, 0.0f, 90.0f);
    HmfLightColorSet(0, 32, 32, 32);
    HmfLightDirSet(1, -92.0f, -57.0f, 49.0f);
    HmfLightColorSet(1, 0, 0, 0);
    omAddObj(0, 0, 0, -1, moveToTheMusic_GameInit);
    moveToTheMusic_StageObj = omAddObj(8, 12, 12, -1, moveToTheMusic_StageInit);
    omSetStatBit(moveToTheMusic_StageObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    moveToTheMusic_PlayerObjs[0] = omAddObj(2, 14, 14, -1, moveToTheMusic_Player1Init);
    moveToTheMusic_PlayerObjs[1] = omAddObj(2, 14, 14, -1, moveToTheMusic_Player2Init);
    moveToTheMusic_PlayerObjs[2] = omAddObj(2, 14, 14, -1, moveToTheMusic_Player3Init);
    moveToTheMusic_PlayerObjs[3] = omAddObj(2, 14, 14, -1, moveToTheMusic_Player4Init);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, moveToTheMusic_CameraMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    GMesPreload(moveToTheMusic_StartText, 1);
    InitFadeIn(0, 16);
}

// Makes a model that shows a picture.
s16 moveToTheMusic_SpriteModelMake(s32 file) {
    void *data = DataRead(file);
    s16 anim = HuAnimDataRead(data);
    u16 sprite;

    HuMemMemoryFreePerm(data);
    sprite = HmfSprModelCreate((void *)-1, 0x6B9, 8);
    HmfSprData[sprite].texture = anim;
    HmfSprAttrChange(anim, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    HmfModelObjAttrSet(HmfSprData[sprite].model, 0x70000000, 0x70000000);
    return HmfSprData[sprite].model;
}

// Sets the moves and the tasks of the players.
void moveToTheMusic_GameInit(omObjData *obj) {
    s32 i;
    s32 no;

    moveToTheMusic_ExitTimer = 0;
    moveToTheMusic_Phase = PHASE_OPENING;
    moveToTheMusic_PhaseTimer = 0;
    moveToTheMusic_Timer = 0;
    moveToTheMusic_SyncShift = 0;
    moveToTheMusic_SyncStep = 0;
    moveToTheMusic_LastStickX[0] = moveToTheMusic_LastStickX[1] = moveToTheMusic_LastStickX[2] =
        moveToTheMusic_LastStickX[3] = 0;
    moveToTheMusic_LastStickY[0] = moveToTheMusic_LastStickY[1] = moveToTheMusic_LastStickY[2] =
        moveToTheMusic_LastStickY[3] = 0;
    moveToTheMusic_MoveTime[0] = moveToTheMusic_MoveTime[1] = moveToTheMusic_MoveTime[2] =
        moveToTheMusic_MoveTime[3] = 0;
    moveToTheMusic_MoveStart[0] = moveToTheMusic_MoveStart[1] = moveToTheMusic_MoveStart[2] =
        moveToTheMusic_MoveStart[3] = 0;
    moveToTheMusic_IsOut[0] = moveToTheMusic_IsOut[1] = moveToTheMusic_IsOut[2] =
        moveToTheMusic_MoveStart[3] = 0;
    moveToTheMusic_TimingScore = 100;
    moveToTheMusic_Winner = 0;
    moveToTheMusic_ChannelVolume = -1;
    moveToTheMusic_IsHard = mgVariantNo;
    moveToTheMusic_ExitFade = 0;
    if (moveToTheMusic_IsHard != 0) {
        moveToTheMusic_HitBeats[0][5] = 1;
    }
    for (i = 0; i < 4; i++) {
        moveToTheMusic_Players[i] = &moveToTheMusic_PlayerData[i];
        bzero(moveToTheMusic_Players[i], sizeof(Player));
    }
    for (i = 0, no = 1; i < 4; i++) {
        moveToTheMusic_Players[i]->no = i;
        moveToTheMusic_Players[i]->port = gPlayers[i].port;
        moveToTheMusic_Players[i]->chara = gPlayers[i].character;
        moveToTheMusic_Players[i]->index = gPlayers[i].group != 0 ? no : 0;
        moveToTheMusic_PlayerAt[moveToTheMusic_Players[i]->index] = i;
        no += gPlayers[i].group != 0;
        moveToTheMusic_Players[i]->level =
            (gPlayers[moveToTheMusic_Players[i]->no].flags & PLAYER_IS_CPU)
                ? gPlayers[moveToTheMusic_Players[i]->no].cpu_difficulty
                : -1;
    }
    for (i = 0; i < 4; i++) {
        s16 round = 0;
        s16 beat = 0;
        s8 kinds[4][10] = {
            { 0, 1, 1, 1, 1, 2, 2, 3, 4, 4 },
            { 1, 1, 1, 1, 1, 2, 2, 2, 3, 4 },
            { 1, 1, 1, 1, 1, 2, 2, 2, 2, 4 },
            { 1, 1, 1, 1, 2, 2, 2, 2, 2, 4 },
        };

        if (moveToTheMusic_Players[i]->level < 4) {
            if (moveToTheMusic_Players[i]->level >= 0) {
                s16 j;

                // beat runs over both rounds here (0 to 11), so round stays 0.
                for (j = 0; j < ROUND_NUM * BEAT_NUM; j++) {
                    if (moveToTheMusic_HitBeats[round][beat] == 0) {
                        j--;
                        moveToTheMusic_Players[i]->moves[round][beat] = 0;
                        moveToTheMusic_Players[i]->delay[round][beat] = 0;
                    } else {
                        s16 kind = kinds[moveToTheMusic_Players[i]->level][rand8() % 10];

                        if (moveToTheMusic_Players[i]->index == 0) {
                            moveToTheMusic_Players[i]->moves[round][beat] = kind != 0 ? rand8() % 7 + 2 : 0;
                            moveToTheMusic_Players[i]->delay[round][beat] = rand8() % 5 - 2;
                        } else {
                            moveToTheMusic_Players[i]->moves[round][beat] = (kind + 1) / 2;
                            moveToTheMusic_Players[i]->delay[round][beat] =
                                (kind & 1) ? (rand8() & 1) * 5 - 2 : 0;
                        }
                    }
                    beat++;
                    round += beat >= 12 ? 1 : 0;
                    beat %= 12;
                }
            }
        }
    }
    moveToTheMusic_MarkTime[0] = moveToTheMusic_MarkTime[1] = moveToTheMusic_MarkTime[2] =
        moveToTheMusic_MarkTime[3] = 0;
    moveToTheMusic_LastBeat[0] = moveToTheMusic_LastBeat[1] = moveToTheMusic_LastBeat[2] =
        moveToTheMusic_LastBeat[3] = -1;
    moveToTheMusic_VoiceWait[0] = moveToTheMusic_VoiceWait[1] = moveToTheMusic_VoiceWait[2] =
        moveToTheMusic_VoiceWait[3] = -1;
    moveToTheMusic_LastSound[0] = moveToTheMusic_LastSound[1] = moveToTheMusic_LastSound[2] =
        moveToTheMusic_LastSound[3] = 0;
    for (i = 0; i < BEAT_NUM; i++) {
        moveToTheMusic_Moves[i] = moveToTheMusic_HitBeats[0][i];
    }
    {
        u8 team[3];
        u8 teams[6][3] = { { 1, 2, 4 }, { 1, 4, 2 }, { 2, 1, 4 }, { 2, 4, 1 }, { 4, 1, 2 }, { 4, 2, 1 } };
        u8 orders[5][6] = {
            { 1, 2, 3, 1, 2, 3 }, { 1, 2, 3, 1, 3, 2 }, { 1, 2, 3, 2, 1, 3 },
            { 1, 2, 3, 2, 3, 1 }, { 1, 2, 1, 3, 2, 3 },
        };
        u8 no = rand8() % 6;

        team[0] = teams[no][0];
        team[1] = teams[no][1];
        team[2] = teams[no][2];
        no = rand8() % (moveToTheMusic_IsHard != 0 ? 5 : 4);
        for (i = 0; i < BEAT_NUM; i++) {
            moveToTheMusic_BeatPlayers[i] = team[orders[no][i] - 1];
        }
    }
    if (moveToTheMusic_IsHard == 0) {
        moveToTheMusic_BeatPlayers[4] = 7;
        moveToTheMusic_BeatPlayers[5] = 0;
    } else {
        moveToTheMusic_BeatPlayers[5] = 7;
    }
    moveToTheMusic_BeatPlayers[3] = 0;
    Hu3DHookFuncCreate(0, moveToTheMusic_MoveBarDraw, 2);
    obj->func = moveToTheMusic_GameMain;
}

// Phases of the game in time with the music.
void moveToTheMusic_GameMain(omObjData *obj) {
    SfxChlInfo info;

    moveToTheMusic_PhasePrevTimer = moveToTheMusic_PhaseTimer;
    moveToTheMusic_PrevTimer = moveToTheMusic_Timer;
    moveToTheMusic_PhaseTimer++;
    moveToTheMusic_Timer++;
    moveToTheMusic_SyncStep += moveToTheMusic_SyncStep < 128 ? 1 : 0;
    if (moveToTheMusic_SyncStep < 14 && moveToTheMusic_SyncShift > 0 &&
        (moveToTheMusic_SyncStep - 1) * moveToTheMusic_SyncShift / 15 !=
            moveToTheMusic_SyncStep * moveToTheMusic_SyncShift / 15) {
        moveToTheMusic_PhaseTimer++;
        moveToTheMusic_Timer++;
    }
    HuSndMusChanInfoGet(HuAudSeqId, moveToTheMusic_IsHard + 14, &info);
    if (moveToTheMusic_ChannelVolume != info.vol && info.vol < 127) {
        if (((moveToTheMusic_PhaseTimer + 5) % 30 < 15 && (moveToTheMusic_PhaseTimer - 2) % 15 != 0) ||
            (moveToTheMusic_PhaseTimer - 2) % 15 < -1 || (moveToTheMusic_PhaseTimer - 2) % 15 > 1) {
            moveToTheMusic_SyncShift = 7 - (moveToTheMusic_PhaseTimer + 3) % 15;
            moveToTheMusic_SyncStep = 0;
        }
        moveToTheMusic_ChannelVolume = info.vol;
    }
    if (moveToTheMusic_PhaseTimer >= moveToTheMusic_PhaseTime[moveToTheMusic_Phase]) {
        moveToTheMusic_PhaseTimer -= moveToTheMusic_PhaseTime[moveToTheMusic_Phase];
        if (moveToTheMusic_Phase == PHASE_REPEAT_1 &&
            ((moveToTheMusic_IsOut[0] != 0 && moveToTheMusic_IsOut[1] != 0 &&
              moveToTheMusic_IsOut[2] != 0) ||
             (_CheckFlag(FLAG_COASTER) && moveToTheMusic_IsOut[0] != 0 &&
              moveToTheMusic_Players[moveToTheMusic_PlayerAt[1]]->level == -1))) {
            moveToTheMusic_Phase = PHASE_ANNOUNCE;
            HuAudSeqFadeOut(30);
        } else if (_CheckFlag(FLAG_COASTER) && moveToTheMusic_Phase == PHASE_ANNOUNCE) {
            moveToTheMusic_Phase = PHASE_CLOSING;
            if (moveToTheMusic_IsOut[0] != 0) {
                gPlayers[moveToTheMusic_PlayerAt[0]].coins_mg_bonus += 10;
            } else {
                gPlayers[moveToTheMusic_PlayerAt[1]].coins_mg_bonus += 10;
                gPlayers[moveToTheMusic_PlayerAt[2]].coins_mg_bonus += 10;
                gPlayers[moveToTheMusic_PlayerAt[3]].coins_mg_bonus += 10;
            }
        } else {
            moveToTheMusic_Phase++;
        }
    }
    switch (moveToTheMusic_Phase) {
        case PHASE_OPENING:
            if (moveToTheMusic_PhaseTimer == 3) {
                HuAudFXPlay(0x4A3);
            }
            if (IS_TIME(25)) {
                GMesCreate(GMES_MES_START_A);
            }
            if (IS_TIME(25) && moveToTheMusic_ExitTimer == 0 && omSysExitReq == 0) {
                PlayMusic(moveToTheMusic_IsHard != 0 ? 0x2F : 0x2E);
            }
            omPauseDisableF = 1;
            break;
        case PHASE_CHANGE:
            if (IS_PHASE_START()) {
                u8 i;
                u8 value; /* case 1: number of the next beat, case 2: the last player */

                for (i = 0; i < BEAT_NUM; i++) {
                    moveToTheMusic_Moves[i] = moveToTheMusic_HitBeats[1][i];
                }
                switch ((moveToTheMusic_IsOut[0] != 0) + (moveToTheMusic_IsOut[1] != 0) +
                        (moveToTheMusic_IsOut[2] != 0)) {
                    case 0: {
                        u8 team[3];
                        u8 teams[6][3] = {
                            { 1, 2, 4 }, { 1, 4, 2 }, { 2, 1, 4 }, { 2, 4, 1 }, { 4, 1, 2 }, { 4, 2, 1 }
                        };
                        u8 orders[5][6] = {
                            { 1, 2, 3, 1, 2, 3 }, { 1, 2, 3, 1, 3, 2 }, { 1, 2, 3, 2, 1, 3 },
                            { 1, 2, 3, 2, 3, 1 }, { 1, 2, 1, 3, 2, 3 },
                        };
                        u8 no = rand8() % 6;

                        team[0] = teams[no][0];
                        team[1] = teams[no][1];
                        team[2] = teams[no][2];
                        no = rand8() % 5;
                        for (i = 0; i < BEAT_NUM; i++) {
                            moveToTheMusic_BeatPlayers[i] = team[orders[no][i] - 1];
                        }
                        moveToTheMusic_BeatPlayers[5] = 7;
                        if (moveToTheMusic_IsHard == 1) {
                            moveToTheMusic_BeatPlayers[2] = 7;
                        }
                        break;
                    }
                    case 1: {
                        u8 team[2];
                        u8 orders[4][6] = {
                            { 0, 0, 0, 1, 1, 1 },
                            { 0, 0, 1, 0, 1, 1 },
                            { 0, 0, 1, 1, 0, 1 },
                            { 0, 1, 0, 1, 0, 1 },
                        };
                        u8 no = rand8() % 10 / 3;

                        team[0] = moveToTheMusic_IsOut[0] == 0 ? 1 : 2;
                        team[1] = moveToTheMusic_IsOut[2] == 0 ? 4 : 2;
                        for (i = 0, value = rand8() % 6; i < BEAT_NUM; i++) {
                            value %= 6;
                            moveToTheMusic_BeatPlayers[i] = team[orders[no][value]];
                            value++;
                        }
                        moveToTheMusic_BeatPlayers[5] = team[0] + team[1];
                        if (moveToTheMusic_IsHard == 1) {
                            moveToTheMusic_BeatPlayers[2] = team[0] + team[1];
                        }
                        break;
                    }
                    case 2:
                        value = moveToTheMusic_IsOut[0] == 0   ? 1
                                : moveToTheMusic_IsOut[1] == 0 ? 2
                                                                           : 4;

                        for (i = 0; i < BEAT_NUM; i++) {
                            moveToTheMusic_BeatPlayers[i] = value;
                        }
                        break;
                }
            }
            break;
        case PHASE_ANNOUNCE:
            if (IS_PHASE_START()) {
                s16 i;

                for (i = 0; i < 4; i++) {
                    Hu3DMotionShiftSet(moveToTheMusic_PlayerObjs[i]->model[moveToTheMusic_Motion[i]],
                                        Hu3DModelMotionGet(moveToTheMusic_PlayerObjs[i]->model[2]), 0, 30, 2);
                }
            }
            if (IS_TIME(6)) {
                GMesCreate(GMES_MES_FINISH_A);
            }
            break;
        case PHASE_LEADER_WINS:
            if (IS_PHASE_START()) {
                Hu3DModelKill(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[0]]->model[3]);
                Hu3DModelKill(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[1]]->model[3]);
                Hu3DModelKill(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[2]]->model[3]);
                Hu3DModelKill(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[3]]->model[3]);
                if ((moveToTheMusic_IsOut[0] != 0) + (moveToTheMusic_IsOut[1] != 0) +
                        (moveToTheMusic_IsOut[2] != 0) ==
                    3) {
                    moveToTheMusic_Winner = 1;
                    gPlayers[LEADER].coins_mg_bonus += 10;
                    GMesCreate(GMES_MES_WINNER, moveToTheMusic_Players[LEADER]->chara);
                    if (moveToTheMusic_ExitTimer == 0 && omSysExitReq == 0) {
                        PlayMusic(0x51);
                    }
                    Hu3DModelAttrChange(moveToTheMusic_StageObj->model[5], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelScaleSet(moveToTheMusic_StageObj->model[5], 0.0f, 5.6875f, 0.0f);
                    SET_FACE(moveToTheMusic_FaceAnim[0], moveToTheMusic_PlayerObjs[LEADER]->model[1],
                             moveToTheMusic_Players[LEADER], 1);
                } else {
                    s16 i;

                    moveToTheMusic_Phase = PHASE_TEAM_WINS;
                    moveToTheMusic_Winner = 2;
                    gPlayers[moveToTheMusic_PlayerAt[1]].coins_mg_bonus += 10;
                    gPlayers[moveToTheMusic_PlayerAt[2]].coins_mg_bonus += 10;
                    gPlayers[moveToTheMusic_PlayerAt[3]].coins_mg_bonus += 10;
                    GMesCreate(GMES_MES_WINNERS_3,
                                        moveToTheMusic_Players[moveToTheMusic_PlayerAt[3]]->chara,
                                        moveToTheMusic_Players[moveToTheMusic_PlayerAt[1]]->chara,
                                        moveToTheMusic_Players[moveToTheMusic_PlayerAt[2]]->chara);
                    Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[LEADER]->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[LEADER]->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    moveToTheMusic_Motion[LEADER] = 0;
                    Hu3DMotionCopy(moveToTheMusic_PlayerObjs[LEADER]->model[0],
                                        moveToTheMusic_PlayerObjs[LEADER]->model[2]);
                    Hu3DMotionAttrChange(moveToTheMusic_PlayerObjs[LEADER]->model[0], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP,
                                         HU3D_MOTATTR_LOOP);
                    Hu3DModelDynamicFree(moveToTheMusic_PlayerObjs[LEADER]->model[1]);
                    for (i = 1; i < 4; i++) {
                        Hu3DModelAttrChange(moveToTheMusic_StageObj->model[i + 5], HU3D_ATTR_DISPOFF, 0);
                        Hu3DModelScaleSet(moveToTheMusic_StageObj->model[i + 5], 0.0f, 5.6875f, 0.0f);
                    }
                }
            }
            if (moveToTheMusic_Phase == PHASE_LEADER_WINS) {
                // Unused in the game: never read, but the ROM fills it in.
                s16 unused1[6] = { 20, 20, 10, 0, 0, 0 };
                // Unused in the game: never read, but the ROM fills it in.
                s16 unused2[6] = { 20, 20, 10, 86, 0, 75 };
            }
            if (IS_TIME(2)) {
                s32 voices[6] = { 2, 3, 7, 4, 5, 6 };

                Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[LEADER]->model[1], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[LEADER]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                moveToTheMusic_Motion[LEADER] = 1;
                MotionRead(moveToTheMusic_PlayerObjs[LEADER], 12,
                                    FILE_NO(moveToTheMusic_Players[LEADER], 0x4E));
                Hu3DMotionCopy(
                    moveToTheMusic_PlayerObjs[LEADER]->model[moveToTheMusic_Motion[LEADER]],
                    moveToTheMusic_PlayerObjs[LEADER]->motion[12]);
                Hu3DMotionAttrChange(
                    moveToTheMusic_PlayerObjs[LEADER]->model[moveToTheMusic_Motion[LEADER]], HU3D_MOTATTR_LOOP, 0);
                CharVoicePlay(VOICE(voices[moveToTheMusic_Players[LEADER]->chara], 0x4E));
            }
            break;
        case PHASE_TEAM_WINS:
            if (moveToTheMusic_PhaseTimer > 0 &&
                (moveToTheMusic_PhasePrevTimer <= 0 ||
                 moveToTheMusic_PhaseTimer < moveToTheMusic_PhasePrevTimer)) {
                s16 i;

                for (i = 1; i < 4; i++) {
                    moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[1] =
                        ModelRead3(
                            FILE_NO(moveToTheMusic_Players[moveToTheMusic_PlayerAt[i]], 0xD2),
                            0x6AD);
                    HmfModelObjAttrSet(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[1],
                                       0x600, 0x400);
                    Hu3DMotionAttrChange(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[1],
                                        HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    Hu3DModelPosSet(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[1],
                                        moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->trans.x,
                                        moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->trans.y,
                                        moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->trans.z);
                    Hu3DModelLightCreate(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[1],
                                        1);
                    Hu3DModelLightColorSet(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[1],
                                        255, 244, 233);
                    Hu3DModelLightDirSet(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[1],
                                        0.0f, -90.0f, 90.0f);
                    SET_FACE(moveToTheMusic_FaceAnim[i],
                             moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[1],
                             moveToTheMusic_Players[moveToTheMusic_PlayerAt[i]], 1);
                }
                if (moveToTheMusic_ExitTimer == 0 && omSysExitReq == 0) {
                    PlayMusic(0x52);
                }
            }
            if (IS_TIME(15)) {
                s16 i;

                for (i = 1; i < 4; i++) {
                    s32 voices[6] = { 2, 3, 7, 4, 5, 6 };

                    Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[1],
                                        HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->model[0],
                                        HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    moveToTheMusic_Motion[moveToTheMusic_PlayerAt[i]] = 1;
                    MotionRead(
                        moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]], 12,
                        FILE_NO(moveToTheMusic_Players[moveToTheMusic_PlayerAt[i]], 0x4F));
                    Hu3DMotionCopy(
                        moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]
                            ->model[moveToTheMusic_Motion[moveToTheMusic_PlayerAt[i]]],
                        moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]->motion[12]);
                    Hu3DMotionAttrChange(
                        moveToTheMusic_PlayerObjs[moveToTheMusic_PlayerAt[i]]
                            ->model[moveToTheMusic_Motion[moveToTheMusic_PlayerAt[i]]],
                        HU3D_MOTATTR_LOOP, 0);
                    CharVoicePlay(VOICE(
                        voices[moveToTheMusic_Players[moveToTheMusic_PlayerAt[i]]->chara], 0x4F));
                }
            }
            if (!IS_PHASE_START()) {
                break;
            }
            moveToTheMusic_Phase = PHASE_CLOSING;
            /* fallthrough */
        case PHASE_CLOSING:
            if (IS_PHASE_START()) {
                InitFadeOut(0, 20);
            } else if (moveToTheMusic_PhaseTimer >= 32) {
                moveToTheMusic_ExitTimer = 1;
            }
            break;
    }
    if ((moveToTheMusic_Phase == PHASE_LEADER_WINS ||
         moveToTheMusic_Phase == PHASE_TEAM_WINS) &&
        moveToTheMusic_PhaseTimer <= 60) {
        f32 rate = 1.0 - moveToTheMusic_PhaseTimer / 60.0f;
        s16 i;

        rate = 1.0 - rate * rate;
        for (i = 0; i < 4; i++) {
            Hu3DModelScaleSet(moveToTheMusic_StageObj->model[i + 5], rate, i == 0 ? 5.6875f : 2.5625f, 0.0f);
        }
    }
    if (_CheckFlag(FLAG_PRACTICE) && omSysExitReq == 0 && moveToTheMusic_ExitFade == 0 &&
        (moveToTheMusic_Phase > PHASE_OPENING || moveToTheMusic_PhaseTimer > 90) &&
        moveToTheMusic_Phase < PHASE_ANNOUNCE) {
        u8 i;

        for (i = 0; i < 4; i++) {
            if (moveToTheMusic_Players[i]->level == -1 &&
                (HuPadBtnDown[moveToTheMusic_Players[i]->port] & R_TRIG)) {
                moveToTheMusic_ExitFade = 1;
            }
        }
    }
    if (moveToTheMusic_ExitTimer != 0 || omSysExitReq != 0 || moveToTheMusic_ExitFade != 0) {
        if (omSysExitReq != 0 && moveToTheMusic_ExitFade == 0) {
            moveToTheMusic_ExitFade = 1;
        }
        if (moveToTheMusic_ExitFade != 0) {
            if (moveToTheMusic_ExitFade == 1) {
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(20);
                HuAudFXFadeOutAll(20);
            }
            moveToTheMusic_ExitFade++;
            if (moveToTheMusic_ExitFade < 25) {
                return;
            }
        }
        HuAudSeqFadeOut(40);
        omOvlReturnEx(1);
    }
}

// Makes the stage, the lights and the pictures.
void moveToTheMusic_StageInit(omObjData *obj) {
    s16 i;
    s16 anims[8];
    s16 stepAnims[16];
    s32 charaFiles[] = { 0x2A000B, 0x2A000C, 0x2A000D, 0x2A000E, 0x2A000F, 0x2A0010, 0x210010, 0x210010, 0x210010 };
    s32 stepFiles[] = { 0x210007, 0x210006, 0x210009, 0x21000A, 0x21000B, 0x21000E,
                        0x21000F, 0x21000D, 0x21000C, 0x210010, 0x210008 };

    moveToTheMusic_BackSprite = InitEspriteSlot(espFileLoad(0x210003), 0, 0);
    espDispOff(moveToTheMusic_BackSprite);
    for (i = 1; i < 8; i++) {
        anims[i] = espFileLoad(
            i == 0  ? 0x210004
            : i < 5 ? charaFiles[moveToTheMusic_Players[moveToTheMusic_PlayerAt[i - 1]]->chara]
                    : 0x210010);
        moveToTheMusic_BarSprites[i] = SprCreate(1, 0);
        SprAnimSet(moveToTheMusic_BarSprites[i], 0, anims[i], 0);
        SprAttrReset(moveToTheMusic_BarSprites[i], 0, 0xFFFF);
        SprAttrSet(moveToTheMusic_BarSprites[i], 0, (i == 0 ? 0x4001008 : 0) | 0x1008);
        SprPrioSet(moveToTheMusic_BarSprites[i], 0, 0x1000 - i);
    }
    SprPosSet(moveToTheMusic_BarSprites[1], 0, 33, 200);
    SprPosSet(moveToTheMusic_BarSprites[2], 0, 33, 184);
    SprPosSet(moveToTheMusic_BarSprites[3], 0, 33, 200);
    SprPosSet(moveToTheMusic_BarSprites[4], 0, 33, 216);
    SprPosSet(moveToTheMusic_BarSprites[5], 0, 33, 184);
    SprPosSet(moveToTheMusic_BarSprites[6], 0, 33, 200);
    SprPosSet(moveToTheMusic_BarSprites[7], 0, 33, 216);
    HuSprAlphaSet(moveToTheMusic_BarSprites[2], 0, 0);
    HuSprAlphaSet(moveToTheMusic_BarSprites[3], 0, 0);
    HuSprAlphaSet(moveToTheMusic_BarSprites[4], 0, 0);
    HuSprAlphaSet(moveToTheMusic_BarSprites[5], 0, 0);
    HuSprAlphaSet(moveToTheMusic_BarSprites[6], 0, 0);
    HuSprAlphaSet(moveToTheMusic_BarSprites[7], 0, 0);
    for (i = 0; i < 11; i++) {
        stepAnims[i] = espFileLoad(stepFiles[i]);
        moveToTheMusic_StepSprites[i] = InitEspriteSlot(stepAnims[i], 0, 0);
        espDispOff(moveToTheMusic_StepSprites[i]);
    }
    anims[0] = espFileLoad(0x210004);
    moveToTheMusic_BarSprites[0] = InitEspriteSlot(anims[0], 0, 0);
    espDispOff(moveToTheMusic_BarSprites[0]);
    for (i = 0; i < 3; i++) {
        f32 x[] = { 0.0f, -200.0f, 0.0f, 200.0f };
        f32 y[] = { 52.0f, 6.0f, 6.0f, 6.0f };
        f32 z[] = { -315.0f, 265.0f, 305.0f, 265.0f };
        f32 scale;

        obj->model[i + 9] = moveToTheMusic_SpriteModelMake(0x210011);
        Hu3DModelAttrChange(obj->model[i + 9], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        HmfModelObjAttrSet(obj->model[i + 9], 0x70000000, 0x70000000);
        Hu3DModelPosSet(obj->model[i + 9], x[i + 1] + 50.0, y[i + 1] + 150.0, z[i + 1]);
        scale = 3.5f;
        Hu3DModelScaleSet(obj->model[i + 9], scale, scale, scale);
    }
    obj->model[0] = ModelRead3(0x210000, 0x204D9);
    HmfModelObjAttrSet(obj->model[0], 0x600, 0x400);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 255, 255, 255);
    Hu3DModelLightDirSet(obj->model[0], 10.0f, 90.0f, 30.0f);
    for (i = 0; i < 4; i++) {
        f32 x[] = { 0.0f, -200.0f, 0.0f, 200.0f };
        f32 y[] = { 46.0f, 0.0f, 0.0f, 0.0f };
        f32 z[] = { -320.0f, 260.0f, 300.0f, 260.0f };

        if (i == 0) {
            obj->model[5] = ModelRead3(0x440006, 0x49D);
        } else {
            obj->model[i + 5] = Hu3DModelLink(obj->model[5]);
        }
        HmfModelObjAttrSet(obj->model[i + 5], 0x600, 0x400);
        Hu3DModelPosSet(obj->model[i + 5], x[i], y[i] - (i == 0 ? 2745.0 : 1095.0),
                            z[i] - (i == 0   ? 200.0
                                    : i == 2 ? 170.0
                                             : 110.0));
        Hu3DModelScaleSet(obj->model[i + 5], 1.0f, i == 0 ? 5.6875f : 2.5625f, 1.0f);
    }
    obj->func = moveToTheMusic_BackgroundMain;
}

// Draws the background.
void moveToTheMusic_BackgroundMain(omObjData *obj) {
    moveToTheMusic_PictureDraw(moveToTheMusic_BackSprite, 0.0f, 0.0f, 1.0f);
}

// Makes the first player.
void moveToTheMusic_Player1Init(omObjData *obj) {
    moveToTheMusic_PlayerInit(obj, 0);
    obj->func = moveToTheMusic_Player1Main;
}

// Makes the second player.
void moveToTheMusic_Player2Init(omObjData *obj) {
    moveToTheMusic_PlayerInit(obj, 1);
    obj->func = moveToTheMusic_Player2Main;
}

// Makes the third player.
void moveToTheMusic_Player3Init(omObjData *obj) {
    moveToTheMusic_PlayerInit(obj, 2);
    obj->func = moveToTheMusic_Player3Main;
}

// Makes the fourth player.
void moveToTheMusic_Player4Init(omObjData *obj) {
    moveToTheMusic_PlayerInit(obj, 3);
    obj->func = moveToTheMusic_Player4Main;
}

// Makes a player.
void moveToTheMusic_PlayerInit(omObjData *obj, s8 no) {
    s32 file = CharFileNoTbl[gPlayers[no].character].motionDir;
    s32 attr = 0x4A9;

    obj->model[0] = ModelRead3(file | 0xD3, attr | 0x200);
    HmfModelObjAttrSet(obj->model[0], 0x600, 0x400);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    moveToTheMusic_Motion[no] = 0;
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 255, 212, 70);
    Hu3DModelLightDirSet(obj->model[0], 0.0f, -90.0f, 90.0f);
    {
        f32 x[] = { 0.0f, -200.0f, 0.0f, 200.0f };
        f32 y[] = { 52.0f, 6.0f, 6.0f, 6.0f };
        f32 z[] = { -315.0f, 265.0f, 305.0f, 265.0f };

        omSetTra(obj, x[moveToTheMusic_Players[no]->index], y[moveToTheMusic_Players[no]->index],
                 z[moveToTheMusic_Players[no]->index]);
    }
    if (moveToTheMusic_Players[no]->index == 0) {
        // The test is always true here, so the file of the other case is not known.
        obj->model[1] =
            ModelRead3(file | (moveToTheMusic_Players[no]->index == 0 ? 0xD1 : 0xD2), attr | 0x204);
        HmfModelObjAttrSet(obj->model[1], 0x600, 0x400);
        Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelLightCreate(obj->model[1], 1);
        Hu3DModelLightColorSet(obj->model[1], 255, 244, 233);
        Hu3DModelLightDirSet(obj->model[1], 0.0f, -90.0f, 90.0f);
    }
    obj->model[2] = ModelRead3(file, 0x49D);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->model[3] = ModelRead3(file | 0x74, 0x49D);
    Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    if (moveToTheMusic_Players[no]->index != 0) {
        MotionRead(obj, 4, file | 0x75);
    }
    MotionRead(obj, 5, file | 0x7A);
    MotionRead(obj, 6, file | 0x7B);
    MotionRead(obj, 7, file | 0x7C);
    MotionRead(obj, 8, file | 0x76);
    MotionRead(obj, 9, file | 0x77);
    MotionRead(obj, 10, file | 0x79);
    MotionRead(obj, 11, file | 0x78);
    if (moveToTheMusic_Players[no]->index != 0) {
        MotionRead(obj, 13, file | (moveToTheMusic_Players[no]->chara % 3 == 1 ? 0x58 : 0x59));
    }
}

// Moves the first player.
void moveToTheMusic_Player1Main(omObjData *obj) {
    moveToTheMusic_PlayerMain(obj, 0);
}

// Moves the second player.
void moveToTheMusic_Player2Main(omObjData *obj) {
    moveToTheMusic_PlayerMain(obj, 1);
}

// Moves the third player.
void moveToTheMusic_Player3Main(omObjData *obj) {
    moveToTheMusic_PlayerMain(obj, 2);
}

// Moves the fourth player.
void moveToTheMusic_Player4Main(omObjData *obj) {
    moveToTheMusic_PlayerMain(obj, 3);
}

// Reads the move of a player and compares it with the leader.
void moveToTheMusic_PlayerMain(omObjData *obj, s8 no) {
    Player *player = moveToTheMusic_Players[no];
    s32 time = moveToTheMusic_PhaseTimer;
    s32 oldTime = moveToTheMusic_PhasePrevTimer;
    s32 move = MOVE_NONE;
    s32 beat;

    if ((moveToTheMusic_Phase == PHASE_OPENING || moveToTheMusic_Phase == PHASE_WAIT_1) ||
        (moveToTheMusic_Phase == PHASE_CHANGE || moveToTheMusic_Phase == PHASE_WAIT_2)) {
        time = moveToTheMusic_PhaseTimer - moveToTheMusic_PhaseTime[moveToTheMusic_Phase];
    }
    beat = (time + 15) / BEAT_LENGTH;
    if ((moveToTheMusic_Phase == PHASE_ANNOUNCE || moveToTheMusic_Phase == PHASE_LEADER_WINS) ||
        (moveToTheMusic_Phase == PHASE_TEAM_WINS || moveToTheMusic_Phase == PHASE_CLOSING)) {
        return;
    }
    switch (moveToTheMusic_Phase) {
        case PHASE_OPENING:
            if (IS_TIME(30)) {
                Hu3DMotionShiftSet(obj->model[moveToTheMusic_Motion[no]],
                                    Hu3DModelMotionGet(obj->model[3]), 15, 15, 2);
                Hu3DMotionCopy(obj->model[moveToTheMusic_Motion[no] == 0], obj->model[3]);
                Hu3DMotionAttrChange(obj->model[moveToTheMusic_Motion[no]], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            if (moveToTheMusic_PhaseTimer < 30) {
                break;
            }
        /* fallthrough */
        default:
            if (moveToTheMusic_MoveTime[no] > 0 &&
                moveToTheMusic_MoveTime[no] -
                        (s16)(moveToTheMusic_Timer - moveToTheMusic_PrevTimer) * 2 <=
                    0) {
                moveToTheMusic_MoveTime[no] = 0;
                if (moveToTheMusic_Players[no]->index > 0 &&
                    IS_OUT(moveToTheMusic_Players[no]->index)) {
                    Hu3DMotionCopy(obj->model[moveToTheMusic_Motion[no]], obj->motion[13]);
                    Hu3DMotionAttrChange(obj->model[moveToTheMusic_Motion[no]], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, 0);
                } else {
                    Hu3DMotionCopy(obj->model[moveToTheMusic_Motion[no]], obj->model[3]);
                    Hu3DMotionAttrChange(obj->model[moveToTheMusic_Motion[no]], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                }
                if (player->index != 0) {
                    Hu3DModelAttrChange(moveToTheMusic_StageObj->model[player->index + 8], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
            }
            moveToTheMusic_MoveTime[no] -=
                moveToTheMusic_MoveTime[no] > 0
                    ? (moveToTheMusic_Timer - moveToTheMusic_PrevTimer) * 2
                    : 0;
            if (moveToTheMusic_Players[no]->index == 0 ||
                !IS_OUT(moveToTheMusic_Players[no]->index)) {
                Hu3DMotionTimeSet(
                    obj->model[moveToTheMusic_Motion[no]],
                    moveToTheMusic_MoveTime[no] > 0
                        ? (moveToTheMusic_MoveStart[no] - moveToTheMusic_MoveTime[no]) / 30.0f * 30.0
                        : (moveToTheMusic_PhaseTimer + 7) % 15 / 15.0f * 30.0);
            }
            break;
    }
    if (player->index == 0 && IS_PHASE_START() && moveToTheMusic_Phase == PHASE_CHANGE) {
        moveToTheMusic_LastBeat[0] = -1;
    }
    if (player->index != 0 && IS_PHASE_START() &&
        (moveToTheMusic_Phase == PHASE_WAIT_1 || moveToTheMusic_Phase == PHASE_WAIT_2)) {
        moveToTheMusic_LastBeat[player->index] = -1;
    }
    switch (player->level) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (moveToTheMusic_Phase == PHASE_LEADER_1 ||
                moveToTheMusic_Phase == PHASE_LEADER_2) {
                if (moveToTheMusic_LastBeat[player->index] < beat && COM_MOVE(5) != 0 && beat >= 0 &&
                    beat < BEAT_NUM && moveToTheMusic_Moves[beat] != 0 &&
                    (time + 110) % BEAT_LENGTH - 20 >= COM_DELAY(4)) {
                    move = COM_MOVE(5);
                }
            } else if (moveToTheMusic_Phase == PHASE_REPEAT_1 ||
                       moveToTheMusic_Phase == PHASE_REPEAT_2) {
                if (moveToTheMusic_LastBeat[player->index] < beat && COM_MOVE(5) != 0 && beat >= 0 &&
                    beat < BEAT_NUM && moveToTheMusic_Moves[beat] != 0 &&
                    (time + 95) % BEAT_LENGTH - 5 >= COM_DELAY(4)) {
                    if (COM_MOVE(5) == 1) {
                        move = moveToTheMusic_Moves[beat] == MOVE_FREE
                                   ? rand8() % 7 + 2
                                   : moveToTheMusic_Moves[beat];
                    } else {
                        move = moveToTheMusic_Moves[beat] == MOVE_A ? MOVE_B : MOVE_A;
                    }
                }
            }
            break;
        case -1: {
            s16 x;
            s16 y;
            s16 button;

            x = HuPadStkX[player->port];
            x = SIGN(x);

            if (fabs(HuPadStkX[player->port]) <= fabs(HuPadStkY[player->port])) {
                x = 0;
            }
            y = HuPadStkY[player->port];
            y = SIGN(y);
            if (fabs(HuPadStkX[player->port]) > fabs(HuPadStkY[player->port])) {
                y = 0;
            }
            x = x < 0 && HuPadStkX[player->port] < moveToTheMusic_LastStickX[no]
                    ? -1
                    : x > 0 && HuPadStkX[player->port] > moveToTheMusic_LastStickX[no];
            y = y < 0 && HuPadStkY[player->port] < moveToTheMusic_LastStickY[no]
                    ? -1
                    : y > 0 && HuPadStkY[player->port] > moveToTheMusic_LastStickY[no];
            moveToTheMusic_LastStickX[no] = HuPadStkX[player->port];
            moveToTheMusic_LastStickY[no] = HuPadStkY[player->port];
            button = (HuPadBtnDown[player->port] & A_BUTTON)   ? 1
                     : (HuPadBtnDown[player->port] & B_BUTTON) ? 2
                     : (HuPadBtnDown[player->port] & Z_TRIG) ? 3
                                                                  : 0;
            move = y == 1       ? MOVE_UP
                   : y == -1    ? MOVE_DOWN
                   : x == 1     ? MOVE_RIGHT
                   : x == -1    ? MOVE_LEFT
                   : button > 0 ? button + 1
                                : MOVE_NONE;
            break;
        }
    }
    switch (moveToTheMusic_Phase) {
        case PHASE_OPENING:
        case PHASE_LEADER_1:
        case PHASE_CHANGE:
        case PHASE_LEADER_2:
            if (player->index == 0 && (time + 7) % BEAT_LENGTH < 15 && time >= -14 && beat >= 0 && beat < BEAT_NUM &&
                moveToTheMusic_Moves[beat] == MOVE_FREE && move != MOVE_NONE) {
                moveToTheMusic_Moves[beat] = move;
                moveToTheMusic_MarkTime[0] = 7;
                moveToTheMusic_LastBeat[0] = beat;
                Hu3DMotionCopy(obj->model[moveToTheMusic_Motion[no]], obj->motion[move + 3]);
                Hu3DMotionAttrChange(obj->model[moveToTheMusic_Motion[no]], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                moveToTheMusic_MoveTime[no] = moveToTheMusic_MoveStart[no] =
                    Hu3DModelMotionMaxTimeGet(obj->motion[move + 3]);
                moveToTheMusic_LastSound[0] = move - 2;
                moveToTheMusic_VoiceWait[0] = moveToTheMusic_VoiceDelay[player->chara][move - 2];
            }
            break;
        case PHASE_WAIT_1:
        case PHASE_REPEAT_1:
        case PHASE_WAIT_2:
        case PHASE_REPEAT_2:
            if (player->index != 0 && moveToTheMusic_MoveTime[no] <= 20 && !IS_OUT(player->index) &&
                (moveToTheMusic_BeatPlayers[beat] >> (player->index - 1)) & 1) {
                s16 pan[4] = { 64, 32, 64, 96 };

                if ((time + 95) % BEAT_LENGTH < 10 && time >= -14 && beat >= 0 && beat < BEAT_NUM &&
                    moveToTheMusic_Moves[beat] != MOVE_NONE &&
                    moveToTheMusic_LastBeat[player->index] != beat &&
                    (move == moveToTheMusic_Moves[beat] ||
                     (moveToTheMusic_Moves[beat] == MOVE_FREE && move != MOVE_NONE))) {
                    moveToTheMusic_MarkTime[player->index] = 7;
                    moveToTheMusic_LastBeat[player->index] = beat;
                    Hu3DMotionCopy(obj->model[moveToTheMusic_Motion[no]], obj->motion[move + 3]);
                    Hu3DMotionAttrChange(obj->model[moveToTheMusic_Motion[no]], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    moveToTheMusic_MoveTime[no] = moveToTheMusic_MoveStart[no] =
                        Hu3DModelMotionMaxTimeGet(obj->motion[move + 3]) / 30.0 * 30.0;
                    if ((time + 2) % BEAT_LENGTH < 5) {
                        moveToTheMusic_TimingScore += moveToTheMusic_TimingScore < 100 ? 1 : 0;
                    }
                    moveToTheMusic_LastSound[player->index] = move - 2;
                    moveToTheMusic_VoiceWait[player->index] =
                        moveToTheMusic_VoiceDelay[player->chara][move - 2];
                } else if (time >= -14 && moveToTheMusic_LastBeat[player->index] != beat && beat >= 0 &&
                           beat < BEAT_NUM && move != moveToTheMusic_Moves[beat] &&
                           (moveToTheMusic_Moves[beat] != MOVE_FREE || move == MOVE_NONE) &&
                           move != MOVE_NONE) {
                    if ((moveToTheMusic_BeatPlayers[beat] >> (player->index - 1)) & 1) {
                        moveToTheMusic_IsOut[player->index - 1] = 1;
                    }
                    moveToTheMusic_MarkTime[player->index] = 7;
                    moveToTheMusic_LastBeat[player->index] = beat;
                    MISS();
                }
                if ((time + 95) % BEAT_LENGTH >= 10 && (oldTime + 95) % BEAT_LENGTH < 10 && time >= -14 && beat >= 0 &&
                    beat < BEAT_NUM && moveToTheMusic_Moves[beat] != MOVE_NONE &&
                    moveToTheMusic_LastBeat[player->index] != beat) {
                    if ((moveToTheMusic_BeatPlayers[beat] >> (player->index - 1)) & 1) {
                        moveToTheMusic_IsOut[player->index - 1] = 1;
                    }
                    MISS();
                }
            }
            break;
    }
    if (moveToTheMusic_VoiceWait[player->index] == 0) {
        s16 pan[4] = { 64, 32, 64, 96 };
        s16 sound;

        if (moveToTheMusic_LastSound[player->index] == SOUND_MISS) {
            sound = CharFXPlayPlayer(0xFC, no);
        } else {
            sound = HuAudFXPlayPlayerChecked(
                moveToTheMusic_MoveVoice[player->chara][moveToTheMusic_LastSound[player->index]],
                player->index);
        }
        HuAudFXPanSet(sound, pan[player->index]);
        if (player->index != 0) {
            HuAudFXVolSet(sound, 122);
        }
    }
    moveToTheMusic_VoiceWait[player->index] -= moveToTheMusic_VoiceWait[player->index] >= 0 ? 1 : 0;
}

// Sets the time of the texture motion of a model.
void moveToTheMusic_ModelTimeSet(s16 model, s32 value) {
    HmfModel *m = &HmfModelData[model];

    m->hmf->colorMotion->time = (s16)value;
}

/* draws the moves above the players */
// NO-EFFECT-REVIEW: rate is calculated under a test of scale and never used. The ROM keeps 1.0 and an address in other registers
// than without it. What the original calculated there is not known. Tried without it: 1440 forms of the scale, the position and
// the drawing call, none match.
void moveToTheMusic_MoveBarDraw(Gfx **gfxp, s32 camera, s32 layer) {
    HuSprite *sprites[11];
    HuSprBitmap *frames[11];
    HuSprite *spr;
    HuSprBitmap *frame;
    s32 i;
    s32 j;
    s32 time = moveToTheMusic_PhaseTimer;
    s32 y = 0;

    if ((moveToTheMusic_Phase == PHASE_OPENING || moveToTheMusic_Phase == PHASE_WAIT_1) ||
        (moveToTheMusic_Phase == PHASE_CHANGE || moveToTheMusic_Phase == PHASE_WAIT_2)) {
        time = moveToTheMusic_PhaseTimer - moveToTheMusic_PhaseTime[moveToTheMusic_Phase];
    }
    if (moveToTheMusic_Phase == PHASE_ANNOUNCE && moveToTheMusic_PhaseTimer >= moveToTheMusic_PhaseTime[PHASE_ANNOUNCE] / 9 &&
        moveToTheMusic_PhaseTimer <= moveToTheMusic_PhaseTime[PHASE_ANNOUNCE] * 5 / 9) {
        y = (1.0 - cosdf((moveToTheMusic_PhaseTimer - moveToTheMusic_PhaseTime[PHASE_ANNOUNCE] / 9) /
                                 (f32)(moveToTheMusic_PhaseTime[moveToTheMusic_Phase] * 4 / 9) * 180.0)) /
            2.0 * 70.0;
    }
    gSPDisplayList(gMainGfxPos++, moveToTheMusic_BarDl);
    spr = HuSprGet(espData[moveToTheMusic_BarSprites[0]].sprGrp, 0);
    frame = &spr->res->images[spr->imageNo];
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->res->palette);
    gDPSetCombineLERP(gMainGfxPos++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(gMainGfxPos++, 0, 0, 255, 255, 255, 166);
    if (moveToTheMusic_Phase <= PHASE_ANNOUNCE &&
        (moveToTheMusic_Phase != PHASE_ANNOUNCE || moveToTheMusic_PhaseTimer <= moveToTheMusic_PhaseTime[PHASE_ANNOUNCE] * 5 / 9)) {
        for (i = 0; i < BEAT_NUM; i++) {
            gDPLoadTextureTile_4b(gMainGfxPos++, frame->pixels, G_IM_FMT_CI, 272, 0, i * 50, 0,
                                  i == 5 ? 272 : i * 50 + 50, 16, 0, G_TX_MIRROR | G_TX_CLAMP, G_TX_MIRROR | G_TX_CLAMP,
                                  G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            for (j = IS_LEADER_PHASE() ? 1 : 0; j < 3 - (IS_LEADER_PHASE() ? 1 : 0); j++) {
                gSPScisTextureRectangle(gMainGfxPos++, (s32)((i * 50 + 24) * 4.0), (s32)((j * 16 + 176 + y) * 4.0),
                                        (s32)((i == 5 ? 296 : i * 50 + 74) * 4.0), (s32)((j * 16 + 192 + y) * 4.0),
                                        G_TX_RENDERTILE, i * 50 << 5, 0, 1024, 1024);
            }
        }
    }
    gDPPipeSync(gMainGfxPos++);
    gDPSetCombineMode(gMainGfxPos++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
    if (IS_LEADER_PHASE()) {
        for (i = 0; i < BEAT_NUM; i++) {
            s32 beat = (time + 7) / BEAT_LENGTH;

            if (moveToTheMusic_Moves[i] != MOVE_NONE) {
                u8 move = moveToTheMusic_Moves[i];
                s32 x;
                f32 scale;

                LOAD_MOVE(move);
                x = i * 40 + 68;
                scale = i == beat && time + 7 >= 0 && moveToTheMusic_Moves[beat] == MOVE_FREE &&
                                (time + 7) % BEAT_LENGTH < 15
                            ? 1.25f
                        : moveToTheMusic_LastBeat[0] == i && moveToTheMusic_MarkTime[0] != 0
                            ? 1.0 - (1.0 - moveToTheMusic_MarkTime[0] / 7.0f) * (1.0 - moveToTheMusic_MarkTime[0] / 7.0f) + 1.0
                            : 1.0f;
                if (scale != 1.0) {
                    // The result is never used. The ROM keeps the constant 1.0 and an address in other registers than
                    // it would without this test and its calculation. What the original calculated here is not known.
                    s32 frameNo = (time + 7) % BEAT_LENGTH;
                    f32 rate = frameNo / 30.0;

                    rate = 1.0 - (1.0 - rate) * (1.0 - rate);
                    rate = x + 8 - rate * 6.0;
                }
                DRAW_MOVE(x + 8, 200.0, scale);
            }
        }
    } else if ((moveToTheMusic_Phase == PHASE_WAIT_1 || moveToTheMusic_Phase == PHASE_REPEAT_1) ||
               (moveToTheMusic_Phase == PHASE_WAIT_2 || moveToTheMusic_Phase == PHASE_REPEAT_2)) {
        for (i = 0; i < BEAT_NUM; i++) {
            if (moveToTheMusic_Moves[i] != MOVE_NONE) {
                for (j = 0; j < 3; j++) {
                    if ((moveToTheMusic_BeatPlayers[i] >> j) & 1) {
                        u8 move = moveToTheMusic_Moves[i];

                        if (i > (time + 90) / BEAT_LENGTH - 3) {
                            move = MOVE_FREE;
                        }
                        if (moveToTheMusic_IsOut[j] != 0) {
                            move = 9;
                        }
                        LOAD_MOVE(move);
                        DRAW_MOVE(i * 40 + 76, j * 16 + 184, BEAT_SCALE());
                    }
                }
            }
        }
    }
    if (moveToTheMusic_Phase < PHASE_ANNOUNCE) {
        if ((moveToTheMusic_Phase == PHASE_WAIT_1 || moveToTheMusic_Phase == PHASE_REPEAT_1) ||
            (moveToTheMusic_Phase == PHASE_WAIT_2 || moveToTheMusic_Phase == PHASE_REPEAT_2)) {
            LOAD_SPRITE(10);
            gDPLoadTextureBlock(gMainGfxPos++, frames[10]->pixels, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 54, 0, G_TX_CLAMP,
                                G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            LOAD_SPRITE(0);
            gDPLoadTextureBlock(gMainGfxPos++, frames[0]->pixels, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 20, 0, G_TX_CLAMP,
                                G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
        if (MAX(time * 40 / BEAT_LENGTH + 70, BAR_LEFT) <= (time * 40 / BEAT_LENGTH + 81 > BAR_RIGHT ? BAR_RIGHT : time * 40 / BEAT_LENGTH + 81)) {
            s32 x = time * 40 / BEAT_LENGTH + 68;
            s32 top = (moveToTheMusic_Phase == PHASE_WAIT_1 || moveToTheMusic_Phase == PHASE_REPEAT_1) ||
                              (moveToTheMusic_Phase == PHASE_WAIT_2 || moveToTheMusic_Phase == PHASE_REPEAT_2)
                          ? 173
                          : 190;
            s32 height = (moveToTheMusic_Phase == PHASE_WAIT_1 || moveToTheMusic_Phase == PHASE_REPEAT_1) ||
                                 (moveToTheMusic_Phase == PHASE_WAIT_2 || moveToTheMusic_Phase == PHASE_REPEAT_2)
                             ? 54
                             : 20;

            gSPScisTextureRectangle(gMainGfxPos++, (s32)((x < BAR_LEFT ? BAR_LEFT : x) * 4.0), (s32)(top * 4.0),
                                    (s32)((x + 16 > BAR_RIGHT ? BAR_RIGHT : x + 16) * 4.0),
                                    (s32)((top + height) * 4.0), G_TX_RENDERTILE,
                                    x < BAR_LEFT ? (BAR_LEFT - x) << 5 : 0, 0, 1024, 1024);
        }
        gDPSetCombineMode(gMainGfxPos++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    }
    moveToTheMusic_MarkTime[0] -= moveToTheMusic_MarkTime[0] != 0 ? 1 : 0;
    moveToTheMusic_MarkTime[1] -= moveToTheMusic_MarkTime[1] != 0 ? 1 : 0;
    moveToTheMusic_MarkTime[2] -= moveToTheMusic_MarkTime[2] != 0 ? 1 : 0;
    moveToTheMusic_MarkTime[3] -= moveToTheMusic_MarkTime[3] != 0 ? 1 : 0;
    gDPPipeSync(gMainGfxPos++);
    gDPSetRenderMode(gMainGfxPos++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
    gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 0);
    gDPSetPrimColor(gMainGfxPos++, 0, 0, 255, 255, 255, 255);
}

// Draws a picture without a shift.
void moveToTheMusic_BackgroundDraw(s16 sprite) {
    moveToTheMusic_PictureDraw(sprite, 0.0f, 0.0f, 1.0f);
}

/* draws a picture of the size of the screen */
void moveToTheMusic_PictureDraw(s16 sprite, f32 x, f32 y, f32 scale) {
    HuSprite *spr;
    HuSprBitmap *frame;
    s16 row;
    s16 col;

    if (scale < 1.0f) {
        scale = 1.0f;
    }
    spr = HuSprGet(espData[sprite].sprGrp, 0);
    frame = &spr->res->images[spr->imageNo];
    gSPDisplayList(gMainGfxPos++, moveToTheMusic_PictureDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
    for (row = 0; row < 240; row += TILE_SIZE) {
        for (col = 0; col < 320; col += TILE_SIZE) {
            f32 left = (col - 160) * scale + 160.0f + x;
            f32 right = (col + TILE_LAST - 160) * scale + 160.0f + x;
            f32 top = (row - 120) * scale + 120.0f + y;
            f32 bottom = (row + TILE_LAST - 120) * scale + 120.0f + y;

            gDPLoadTextureTile(gMainGfxPos++, frame->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, col, row,
                               col + TILE_LAST, row + TILE_LAST, 0, G_TX_MIRROR | G_TX_CLAMP, G_TX_MIRROR | G_TX_CLAMP,
                               G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(gMainGfxPos++, RECT_POS(left), RECT_POS(top), RECT_POS(right),
                                    RECT_POS(bottom), G_TX_RENDERTILE, col << 5, row << 5, RECT_STEP(left, right),
                                    RECT_STEP(top, bottom));
        }
    }
}

// Moves the camera from one view to the next.
void moveToTheMusic_CameraMain(omObjData *obj) {
    Vec pos;
    Vec at;
    Vec up;
    f32 posY[] = { 450.0f, 275.0f, 300.0f, 275.0f, 465.0f };
    f32 posZ[] = { 1000.0f, 325.0f, 1070.0f, 325.0f, 1000.0f };
    f32 atY[] = { 85.0f, 90.0f, 15.0f, 90.0f, -100.0f };
    f32 atZ[] = { 130.0f, -510.0f, 130.0f, -510.0f, 130.0f };
    f32 fov[] = { 50.0f, 37.0f, 43.0f, 37.0f, 31.0f };
    f32 rate = -1.0f;
    /* views at the start and at the end of a phase */
    u8 views[][2] = { { 0, 1 }, { 1, 1 }, { 1, 2 }, { 2, 2 }, { 2, 1 }, { 1, 1 },
                      { 1, 2 }, { 2, 2 }, { 2, 0 }, { 0, 3 }, { 0, 4 } };
    s32 from;
    s32 to;

    pos.x = 0.0f;
    pos.y = 445.0f;
    pos.z = 988.5f;
    at.x = 0.0f;
    at.y = 84.0f;
    at.z = 128.5f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DCamSetPerspective(0, 50.0f, 200.0f, 5000.0f);
    switch (moveToTheMusic_Phase) {
        case PHASE_OPENING:
            if (moveToTheMusic_PhaseTimer >
                moveToTheMusic_PhaseTime[moveToTheMusic_Phase] * 4 / 6) {
                rate = moveToTheMusic_PhaseTimer <
                               moveToTheMusic_PhaseTime[moveToTheMusic_Phase]
                           ? CURVE(moveToTheMusic_PhaseTime[moveToTheMusic_Phase] * 4 / 6,
                                   moveToTheMusic_PhaseTime[moveToTheMusic_Phase] / 3)
                           : 1.0;
            } else {
                rate = 0.0f;
            }
            if (IS_TIME(135)) {
                Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[LEADER]->model[1], HU3D_ATTR_DISPOFF, 0);
                Hu3DMotionTimeSet(moveToTheMusic_PlayerObjs[LEADER]->model[1],
                                    Hu3DMotionTimeGet(moveToTheMusic_PlayerObjs[LEADER]->model[0]));
                Hu3DMotionTimeSet(moveToTheMusic_PlayerObjs[LEADER]->model[0],
                                    Hu3DMotionTimeGet(moveToTheMusic_PlayerObjs[LEADER]->model[0]));
                Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[LEADER]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                moveToTheMusic_Motion[LEADER] = 1;
            }
            break;
        case PHASE_REPEAT_1:
        case PHASE_REPEAT_2:
            HuSprAlphaSet(moveToTheMusic_BarSprites[5], 0,
                                moveToTheMusic_IsOut[0] != 0 ? 0x100 : 0);
            HuSprAlphaSet(moveToTheMusic_BarSprites[6], 0,
                                moveToTheMusic_IsOut[1] != 0 ? 0x100 : 0);
            HuSprAlphaSet(moveToTheMusic_BarSprites[7], 0,
                                moveToTheMusic_IsOut[2] != 0 ? 0x100 : 0);
            /* fallthrough */
        case PHASE_LEADER_1:
        case PHASE_LEADER_2:
            rate = 0.0f;
            break;
        case PHASE_WAIT_1:
        case PHASE_CHANGE:
        case PHASE_WAIT_2:
        case PHASE_ANNOUNCE:
        case PHASE_LEADER_WINS:
        case PHASE_TEAM_WINS:
            if (moveToTheMusic_PhaseTimer >=
                moveToTheMusic_PhaseTime[moveToTheMusic_Phase] / 9) {
                rate = moveToTheMusic_PhaseTimer <
                               moveToTheMusic_PhaseTime[moveToTheMusic_Phase] * 5 / 9
                           ? CURVE(moveToTheMusic_PhaseTime[moveToTheMusic_Phase] / 9,
                                   moveToTheMusic_PhaseTime[moveToTheMusic_Phase] * 4 / 9)
                           : 1.0;
            } else {
                rate = 0.0f;
            }
            if (moveToTheMusic_Phase == PHASE_LEADER_WINS ||
                moveToTheMusic_Phase == PHASE_TEAM_WINS) {
                rate = moveToTheMusic_PhaseTimer <
                               moveToTheMusic_PhaseTime[moveToTheMusic_Phase] / 3
                           ? CURVE(0, moveToTheMusic_PhaseTime[moveToTheMusic_Phase] / 3)
                           : 1.0;
            }
            if (moveToTheMusic_PhaseTimer >=
                    moveToTheMusic_PhaseTime[moveToTheMusic_Phase] - 5 &&
                moveToTheMusic_PhasePrevTimer <
                    moveToTheMusic_PhaseTime[moveToTheMusic_Phase] - 5 &&
                (views[moveToTheMusic_Phase][0] != 1 ||
                 views[moveToTheMusic_Phase][0] != 3) && /* always true */
                (views[moveToTheMusic_Phase][1] == 1 || views[moveToTheMusic_Phase][1] == 3)) {
                Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[LEADER]->model[1], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(moveToTheMusic_PlayerObjs[LEADER]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                moveToTheMusic_Motion[LEADER] = 1;
            }
            {
                f32 rate = views[moveToTheMusic_Phase][1] == 1 ? 1.0f : 0.0f;

                HuSprAlphaSet(moveToTheMusic_BarSprites[1], 0, FADE_ALPHA(rate));
            }
            {
                /* [2]: the first view of the next phase */
                f32 rate = (views[moveToTheMusic_Phase][2] == 2 ||
                            moveToTheMusic_Phase == PHASE_ANNOUNCE) *
                           1.0;

                HuSprAlphaSet(moveToTheMusic_BarSprites[2], 0, FADE_ALPHA(rate));
                HuSprAlphaSet(moveToTheMusic_BarSprites[3], 0, FADE_ALPHA(rate));
                HuSprAlphaSet(moveToTheMusic_BarSprites[4], 0, FADE_ALPHA(rate));
                HuSprAlphaSet(moveToTheMusic_BarSprites[5], 0, OUT_ALPHA(rate, 0));
                HuSprAlphaSet(moveToTheMusic_BarSprites[6], 0, OUT_ALPHA(rate, 1));
                HuSprAlphaSet(moveToTheMusic_BarSprites[7], 0, OUT_ALPHA(rate, 2));
            }
            if (moveToTheMusic_Phase == PHASE_ANNOUNCE &&
                moveToTheMusic_PhaseTimer >= moveToTheMusic_PhaseTime[PHASE_ANNOUNCE] / 9 &&
                moveToTheMusic_PhaseTimer <= moveToTheMusic_PhaseTime[PHASE_ANNOUNCE] * 5 / 9) {
                s32 y = (1.0 - cosdf(
                                   (moveToTheMusic_PhaseTimer -
                                         moveToTheMusic_PhaseTime[PHASE_ANNOUNCE] / 9) /
                                   (f32)(moveToTheMusic_PhaseTime[moveToTheMusic_Phase] * 4 / 9) *
                                   180.0)) /
                        2.0 * 70.0;

                SprPosSet(moveToTheMusic_BarSprites[1], 0, 33, y + 200);
                SprPosSet(moveToTheMusic_BarSprites[2], 0, 33, y + 184);
                SprPosSet(moveToTheMusic_BarSprites[3], 0, 33, y + 200);
                SprPosSet(moveToTheMusic_BarSprites[4], 0, 33, y + 216);
                SprPosSet(moveToTheMusic_BarSprites[5], 0, 33, y + 184);
                SprPosSet(moveToTheMusic_BarSprites[6], 0, 33, y + 200);
                SprPosSet(moveToTheMusic_BarSprites[7], 0, 33, y + 216);
            }
            break;
    }
    from = moveToTheMusic_Phase != PHASE_CLOSING ? views[moveToTheMusic_Phase][0]
           : moveToTheMusic_Winner == 1           ? views[9][1]
           : moveToTheMusic_Winner == 2           ? views[10][1]
                                                             : views[8][1];
    to = moveToTheMusic_Phase != PHASE_CLOSING ? views[moveToTheMusic_Phase][1]
         : moveToTheMusic_Winner == 1           ? views[9][1]
         : moveToTheMusic_Winner == 2           ? views[10][1]
                                                           : views[8][1];
    pos.y = BLEND(posY);
    pos.z = BLEND(posZ);
    at.y = BLEND(atY);
    at.z = BLEND(atZ);
    Hu3DCamSetPerspective(0, BLEND(fov), 100.0f, 7500.0f);
    omOutViewDataSingle.x = 0.0f;
    omOutViewDataSingle.z = 0.0f;
    omOutViewDataSingle.rot = 0.0f;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = omOutViewDist;
    omOutViewDataSingle.dist = omOutViewBack;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}
