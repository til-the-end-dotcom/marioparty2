/*
 * Destruction Duet, 2 vs 2. Each pair breaks a statue: a punch takes 1 of its strength, a kick 2, a ground pound 3.
 * The first statue to fall wins the game for its pair, after 60 seconds the weaker one.
 *
 * destructionDuet_Main holds the rules and the phases, destructionDuet_EffectMain moves camera, statues and hit
 * effects, destructionDuet_PlayerMain runs the players and decides for computer players.
 *
 * Mario Party 3 has no such minigame.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/mgplayer_defs.h"
#include "game/gamework_data.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

/* destructionDuet_WinTeam: number of the winning team, or one of these */
#define TEAM_DRAW 4
#define TEAM_UNKNOWN 5
#define SQ(x) ((x) * (x))
#define CLAMP(x, min, max) ((x) < (min) ? (min) : (x) > (max) ? (max) : (x))
#define TEAM(player) ((player)->place / 2)
/* frames of the game: 60 seconds */
#define PLAY_TIME 1800
/* full strength of a statue */
#define STATUE_HP (destructionDuet_StatueLevel * 30.0 + 30.0)
/* what is left of the strength of a statue: 0 to 1 */
#define STATUE_RATIO(team) ((destructionDuet_StatueHp[team] < 0.0 ? 0.0 : destructionDuet_StatueHp[team]) / STATUE_HP)
/* how broken a statue is: 0 to 6 */
#define STATUE_DAMAGE(team) ((u8)((1.0 - STATUE_RATIO(team)) * 6.0))
#define STATUE_X(isLeft) ((isLeft) ? -282.5 : 282.5)
#define STATUE_Z (destructionDuet_StatueLevel == 0 ? -377.5 : destructionDuet_StatueLevel == 1 ? -295.0 : -320.0)
/* number of the statue that a work belongs to */
#define STATUE_NO(work) (destructionDuet_statueObjs[1]->data == (work) || destructionDuet_statueObjs[3]->data == (work) ? 1 : 0)
#define SECONDS_LEFT ((PLAY_TIME - destructionDuet_timer) / 30 + 1)
/* the next hit effect */
#define HIT_MODEL destructionDuet_StageObj->model[destructionDuet_HitEffectNo + 3]
#define SHOW_HIT(x, y, z, frame)                                 \
    Hu3DModelPosSet(HIT_MODEL, x, y, z);                           \
    Hu3DModelAttrChange(HIT_MODEL, HU3D_ATTR_DISPOFF, 0);                              \
    Hu3DMotionTimeSet(HIT_MODEL, frame);                             \
    destructionDuet_ModelColorTimeSet(HIT_MODEL, frame);                             \
    destructionDuet_HitEffectTimer[destructionDuet_HitEffectNo] = 0;                                  \
    destructionDuet_HitEffectNo = destructionDuet_HitEffectNo == 7 ? 0 : destructionDuet_HitEffectNo + 1
/* shakes the camera up and down */
#define SHAKE_CAMERA()                                                   \
    destructionDuet_CameraPos.y = destructionDuet_ShakeDir * destructionDuet_ShakePower * 3.6875 / 2.0 + 1500.0;      \
    destructionDuet_CameraAt.y = destructionDuet_ShakeDir * destructionDuet_ShakePower * 3.6875 / 2.0 + 377.0
/* 0 to 1 while frame goes from 0 to 50, slower at the end */
#define EASE(frame) ((1.0 - sindf((frame) / 50.0f * 5.0 + 85.0)) / (1.0 - sindf(85.0f)))
#define PRESS(button)                       \
    HuPadBtn[player->port] |= button;   \
    HuPadBtnDown[player->port] |= (button)
#define TARGET_DIST() kmc_sqrtf(SQ(player->targetX - obj->trans.x) + SQ(player->targetZ - obj->trans.z))
/* the computer goes to the statue of its team; the best ones prefer the jump kick */
#define GO_TO_STATUE_STATE() \
    ((player->difficulty == 2 && !(rand8() & 1)) || player->difficulty == 3 ? CPU_KICK : CPU_PUNCH)
#define GO_TO_STATUE()                                      \
    player->targetX = TEAM(player) != 0 ? 282.5f : -282.5f;   \
    player->targetZ = -250.0f;                              \
    player->targetRadius = 150.0f
/* the computer goes to where the player started */
#define GO_HOME()                                           \
    player->targetX = destructionDuet_PlaceX[player->place];            \
    player->targetZ = 15.0f;                                \
    player->targetRadius = 25.0f

/* steps of the minigame */
enum { PHASE_OPENING, PHASE_PLAY, PHASE_BREAK, PHASE_FINISH, PHASE_WIN, PHASE_DRAW, PHASE_UNUSED, PHASE_COASTER_END };

/* what a computer player does */
enum {
    CPU_NONE,
    CPU_PUNCH,
    CPU_KICK,
    CPU_GO_AROUND,
    CPU_LEAVE_TOP,
    CPU_WALK_FRONT = 6,
    CPU_WALK_HOME = 8,
    CPU_HOME
};

typedef struct TeamPlayer {
    /* 0x00 */ s8 character;
    /* 0x01 */ s8 no;
    /* 0x02 */ s8 place; // 0 and 1: left team, 2 and 3: right team
    /* 0x03 */ s8 port;
    /* 0x04 */ s8 difficulty; // -1: not a computer
    /* 0x06 */ u16 wait;
    /* 0x08 */ s16 state;
    /* 0x0A */ u16 timer;
    /* 0x0C */ f32 targetRadius;
    /* 0x10 */ f32 targetX;
    /* 0x14 */ f32 targetZ;
    /* 0x18 */ f32 stickX;
    /* 0x1C */ f32 stickY;
} TeamPlayer; // sizeof 0x20

extern omObjData *destructionDuet_WallObj; // invisible box over the field
extern omObjData *destructionDuet_StageObj; // the field; its models 3 to 10 are the hit effects
extern f32 destructionDuet_PlaceX[]; // x of the four places of the players
extern TeamPlayer destructionDuet_TeamPlayerBuf[4]; // memory of the four players
extern TeamPlayer *destructionDuet_teamPlayers[4];
extern u8 destructionDuet_BufA0[4]; // cleared at the start
extern s8 destructionDuet_WinTeam; // winner
extern s8 destructionDuet_ShakeDir; // direction of the shaking
extern f32 destructionDuet_PlayerSpeedRate; // factor for the speed of a kick that hits, always 1
extern u8 destructionDuet_Unused8AEC; // cleared at the start
extern u8 destructionDuet_HitEffectNo; // the next hit effect
extern f32 destructionDuet_CameraFov; // field of view
extern f32 destructionDuet_StatueHp[2]; // strength of the statues
extern u8 destructionDuet_StatueLevel; // level of the statues
extern u8 destructionDuet_TeamPlayerNo[4]; // player numbers by team
extern u32 destructionDuet_timer; // frames of this phase
extern u16 destructionDuet_EndF; // the minigame ends
extern s16 destructionDuet_PlayerHitWait[4]; // frames until a player can hit again
extern Vec destructionDuet_StatueOfs[2]; // how far the statues were pushed
extern u8 destructionDuet_WinPoseNo[4]; // which of two victory poses each player takes
extern omObjData *destructionDuet_PlayerObjs[4]; // players
extern u8 destructionDuet_PlayerJumpTimer[4]; // frames that a computer player holds A for a jump; at the end: did the final pose start
extern omObjData *destructionDuet_statueObjs[4]; // statues and what stands before them
extern Vec destructionDuet_CameraPos; // position of the camera
extern u8 destructionDuet_ExitTimer; // frames of the fade after the game was stopped
extern u16 destructionDuet_HitEffectTimer[8]; // frames of the hit effects
extern u8 destructionDuet_StatueDamageLast[2]; // damage of the statues in the last frame, 6 at the start
extern s16 destructionDuet_phase; // phase
extern Vec destructionDuet_CameraAt; // what the camera looks at
extern s8 destructionDuet_ShakePower; // strength of the shaking
extern Vec destructionDuet_PlayerPosLast[4]; // position of the players in the last frame

void destructionDuet_PlayerCreate(omObjData *, s32, s32, u16, f32, f32, f32);
void destructionDuet_PlayerMain(omObjData *);
void destructionDuet_Init(omObjData *);
void destructionDuet_StageInit(omObjData *);
void destructionDuet_WallInit(omObjData *);
void destructionDuet_CameraSet(omObjData *);
void destructionDuet_Statue1Init(omObjData *obj);
void destructionDuet_Player1Init(omObjData *obj);
void destructionDuet_Player2Init(omObjData *obj);
void destructionDuet_Player3Init(omObjData *obj);
void destructionDuet_Player4Init(omObjData *obj);
void destructionDuet_Main(omObjData *obj);
void destructionDuet_StatueInit(omObjData *obj, s32 no);
s32 destructionDuet_PlayerOnStatue(omObjData *obj, MgObjWork *work);
s32 destructionDuet_StatueBounceSet1(void);
s32 destructionDuet_StatueBounceSet2(omObjData *obj);
void destructionDuet_ModelColorTimeSet(s16 model, s16 value);


void destructionDuet_Statue2Init(omObjData *obj);
void destructionDuet_StatueTop1Init(omObjData *obj);
void destructionDuet_StatueTop2Init(omObjData *obj);
void destructionDuet_EffectInit(omObjData *);
void destructionDuet_EffectMain(omObjData *object);

// Overlay entry: creates the objects of the minigame.
void destructionDuet_OvlEntry(void) {
    s32 camIndex;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(100, 0);
    omSysObjInit();
    Hu3DBackClearSet(1);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgSpeedMax = 15.0f;
    MgSpeedRun = 11.25f;
    MgSpeedWalk = 7.5f;
    MgSpeedSlow = 3.75f;
    MgStickSpeedDiv = 4.0f;
    MgShadowTypeSet(1);
    HmfLightMaxSet(2);
    HmfLightDirSet(0, 0.0f, 80.0f, 130.0f);
    HmfLightColorSet(0, 95, 66, 106);
    HmfLightDirSet(1, 0.0f, 80.0f, 110.0f);
    HmfLightColorSet(1, 0, 0, 0);
    omAddObj(0, 0, 0, -1, destructionDuet_Init);
    omSetStatBit(omAddObj(8, 0, 0, -1, destructionDuet_EffectInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = destructionDuet_StageObj = omAddObj(2, 14, 14, -1, destructionDuet_StageInit);
    MgFloorObjs[MgFloorObjNum++] = destructionDuet_WallObj = omAddObj(2, 1, 1, -1, destructionDuet_WallInit);
    MgFloorObjs[MgFloorObjNum++] = destructionDuet_statueObjs[0] = omAddObj(2, 3, 3, -1, destructionDuet_Statue1Init);
    MgFloorObjs[MgFloorObjNum++] = destructionDuet_statueObjs[1] = omAddObj(2, 3, 3, -1, destructionDuet_Statue2Init);
    MgFloorObjs[MgFloorObjNum++] = destructionDuet_statueObjs[2] = omAddObj(2, 3, 3, -1, destructionDuet_StatueTop1Init);
    MgFloorObjs[MgFloorObjNum++] = destructionDuet_statueObjs[3] = omAddObj(2, 3, 3, -1, destructionDuet_StatueTop2Init);
    MgPlayerObjs[MgPlayerNum++] = destructionDuet_PlayerObjs[0] = omAddObj(3, 12, 60, -1, destructionDuet_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = destructionDuet_PlayerObjs[1] = omAddObj(3, 12, 60, -1, destructionDuet_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = destructionDuet_PlayerObjs[2] = omAddObj(3, 12, 60, -1, destructionDuet_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = destructionDuet_PlayerObjs[3] = omAddObj(3, 12, 60, -1, destructionDuet_Player4Init);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, destructionDuet_CameraSet), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    InitFadeIn(0, 30);
    GMesPreload((const s16 *)"\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82\x67\x82\x68\x82\x69\x82\x6A\x82\x6B\x82\x6C\x82\x6D\x82\x6E\x82\x6F\x82\x70\x82\x71\x82\x72\x82\x73\x82\x74\x82\x75\x82\x76\x82\x77\x82\x78\x82\x79", 1); // ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ
}

/* prepares the players and the values of the minigame */
void destructionDuet_Init(omObjData *obj) {
    s32 i;
    s32 leftNo = 0;
    s32 rightNo = 2;

    destructionDuet_EndF = 0;
    destructionDuet_phase = PHASE_OPENING;
    destructionDuet_timer = 0;
    destructionDuet_WinTeam = TEAM_UNKNOWN;
    destructionDuet_ShakePower = 0;
    destructionDuet_ShakeDir = 1;
    destructionDuet_StatueLevel = mgVariantNo;
    destructionDuet_StatueHp[0] = destructionDuet_StatueHp[1] = STATUE_HP;
    destructionDuet_PlayerHitWait[0] = destructionDuet_PlayerHitWait[1] = destructionDuet_PlayerHitWait[2] = destructionDuet_PlayerHitWait[3] = 0;
    destructionDuet_PlayerJumpTimer[0] = destructionDuet_PlayerJumpTimer[1] = destructionDuet_PlayerJumpTimer[2] = destructionDuet_PlayerJumpTimer[3] = 0;
    destructionDuet_BufA0[0] = destructionDuet_BufA0[1] = destructionDuet_BufA0[2] = destructionDuet_BufA0[3] = 0;
    destructionDuet_HitEffectNo = 0;
    destructionDuet_ExitTimer = 0;
    destructionDuet_StatueOfs[0].x = destructionDuet_StatueOfs[0].y = destructionDuet_StatueOfs[0].z = 0.0f;
    destructionDuet_StatueOfs[1].x = destructionDuet_StatueOfs[1].y = destructionDuet_StatueOfs[1].z = 0.0f;
    destructionDuet_PlayerSpeedRate = 1.0f;
    destructionDuet_StatueDamageLast[0] = 6;
    destructionDuet_StatueDamageLast[1] = 6;
    destructionDuet_WinPoseNo[0] = rand8() & 1;
    destructionDuet_WinPoseNo[1] = rand8() & 1;
    destructionDuet_WinPoseNo[2] = rand8() & 1;
    destructionDuet_WinPoseNo[3] = rand8() & 1;
    for (i = 0; i < 4; i++) {
        destructionDuet_teamPlayers[i] = &destructionDuet_TeamPlayerBuf[i];
        bzero(destructionDuet_teamPlayers[i], sizeof(TeamPlayer));
        destructionDuet_HitEffectTimer[i * 2] = destructionDuet_HitEffectTimer[i * 2 + 1] = 60;
    }
    for (i = 0; i < 4; i++) {
        destructionDuet_teamPlayers[i]->no = i;
        destructionDuet_teamPlayers[i]->port = gPlayers[i].port;
        destructionDuet_teamPlayers[i]->character = gPlayers[i].character;
        destructionDuet_teamPlayers[i]->place = gPlayers[i].group == 0 ? leftNo++ : rightNo++;
        destructionDuet_TeamPlayerNo[destructionDuet_teamPlayers[i]->place] = i;
        destructionDuet_teamPlayers[i]->difficulty =
            gPlayers[destructionDuet_teamPlayers[i]->no].flags & PLAYER_IS_CPU ? gPlayers[destructionDuet_teamPlayers[i]->no].cpu_difficulty : -1;
    }
    destructionDuet_Unused8AEC = 0;
    destructionDuet_CameraPos.x = 0.0f;
    destructionDuet_CameraPos.y = 1500.0f;
    destructionDuet_CameraPos.z = 3500.0f;
    destructionDuet_CameraAt.x = 0.0f;
    destructionDuet_CameraAt.y = 377.0f;
    destructionDuet_CameraAt.z = 92.5f;
    destructionDuet_CameraFov = 16.0f;
    obj->func = destructionDuet_Main;
}

/* the rules */
void destructionDuet_Main(omObjData *obj) {
    s16 i;

    switch (destructionDuet_phase) {
        case PHASE_OPENING:
            if (destructionDuet_timer == 1) {
                MgPlayStatGameSet();
                MgPlayStatUpdate();
            }
            if (destructionDuet_timer == 40) {
                for (i = 0; i < 4; i++) {
                    omVibrate(destructionDuet_teamPlayers[i]->no, 1, 4, 120);
                }
            }
            if (destructionDuet_timer == 40) {
                HuAudFXPlay(0x30C);
            }
            if (destructionDuet_timer == 50) {
                for (i = 0; i < 4; i++) {
                    MgPlayerMotionSet(destructionDuet_PlayerObjs[i], 12);
                }
            }
            if (destructionDuet_timer == 100) {
                for (i = 0; i < 4; i++) {
                    MgPlayerMotionSet(destructionDuet_PlayerObjs[i], 31);
                }
            }
            if (destructionDuet_timer == 100) {
                HuAudFXPlay(0x30D);
            }
            if (destructionDuet_timer == 100 && destructionDuet_EndF == 0 && omSysExitReq == 0) {
                PlayMusic(41);
            }
            if (destructionDuet_timer == 100) {
                for (i = 0; i < 4; i++) {
                    omVibrate(destructionDuet_teamPlayers[i]->no, 2, 2, 20);
                }
            }
            if (destructionDuet_timer == 172) {
                GMesCreate(GMES_MES_START_A);
            }
            if (destructionDuet_timer != 217) {
                break;
            }
            destructionDuet_phase = PHASE_PLAY;
            destructionDuet_timer = 0;
            // fallthrough
        case PHASE_PLAY:
            if (destructionDuet_StatueHp[0] <= 0.0f || destructionDuet_StatueHp[1] <= 0.0f) {
                destructionDuet_phase = PHASE_BREAK;
                destructionDuet_timer = 0;
                if (destructionDuet_StatueHp[0] == destructionDuet_StatueHp[1]) {
                    destructionDuet_WinTeam = rand8() & 1;
                } else {
                    destructionDuet_WinTeam = destructionDuet_StatueHp[0] > destructionDuet_StatueHp[1];
                }
            } else if (destructionDuet_timer >= PLAY_TIME) {
                destructionDuet_phase = PHASE_FINISH;
                destructionDuet_timer = 0;
                GMesTimerValueSet(0);
            }
            if (destructionDuet_timer == 1) {
                GMesCreate(GMES_MES_TIMER, 60, 160, 32);
            }
            if (destructionDuet_phase != PHASE_FINISH) {
                if (SECONDS_LEFT == 0) {
                    if (destructionDuet_phase == PHASE_PLAY) {
                        GMesTimerValueSet(0);
                    }
                } else if (destructionDuet_phase == PHASE_PLAY) {
                    GMesTimerValueSet(SECONDS_LEFT);
                }
            }
            break;
        case PHASE_BREAK:
            if (destructionDuet_timer == 1) {
                Hu3DModelPosSet(destructionDuet_StageObj->model[11], destructionDuet_WinTeam == 0 ? -282.5f : 282.5f, 125.0f, -345.0f);
                Hu3DModelScaleSet(destructionDuet_StageObj->model[11], 5.0f, 5.0f, 5.0f);
                Hu3DModelAttrChange(destructionDuet_StageObj->model[11], HU3D_ATTR_DISPOFF, 0);
                Hu3DMotionAttrChange(destructionDuet_StageObj->model[11], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, 0);
                HuAudFXPanSet(HuAudFXPlay(0x30E), destructionDuet_WinTeam == 0 ? 48 : 80);
                HuAudSeqFadeOut(45);
                // Bug in the original: WinTeam * 2 was meant, as below, so the wrong pads can rumble
                omVibrate(destructionDuet_teamPlayers[destructionDuet_TeamPlayerNo[destructionDuet_WinTeam]]->no, 20, 0, 20);
                omVibrate(destructionDuet_teamPlayers[destructionDuet_TeamPlayerNo[destructionDuet_WinTeam + 1]]->no, 20, 0, 20);
            }
            if (destructionDuet_timer == 15) {
                ((MgObjWork *)destructionDuet_statueObjs[destructionDuet_WinTeam]->data)->topY = 27.5f;
                ((MgObjWork *)destructionDuet_statueObjs[destructionDuet_WinTeam + 2]->data)->topY = 27.5f;
                Hu3DModelAttrChange(destructionDuet_statueObjs[destructionDuet_WinTeam]->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(destructionDuet_StageObj->model[2], destructionDuet_WinTeam == 0 ? -282.5f : 282.5f, 0.0f, -345.0f);
                Hu3DModelAttrChange(destructionDuet_StageObj->model[2], HU3D_ATTR_DISPOFF, 0);
            }
            if (destructionDuet_timer == 50) {
                destructionDuet_phase = PHASE_FINISH;
                destructionDuet_timer = 0;
            }
            break;
        case PHASE_FINISH:
            if (destructionDuet_timer == 1) {
                if (destructionDuet_WinTeam >= 2) {
                    HuAudSeqFadeOut(45);
                }
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerEnd();
            }
            if (_CheckFlag(FLAG_COASTER) && destructionDuet_timer >= 60) {
                destructionDuet_phase = PHASE_COASTER_END;
                destructionDuet_timer = 0;
            }
            if (destructionDuet_timer > 240) {
                if (destructionDuet_WinTeam == TEAM_UNKNOWN) {
                    u8 leftDamage = STATUE_DAMAGE(0);
                    u8 rightDamage = STATUE_DAMAGE(1);

                    if (leftDamage == rightDamage) {
                        destructionDuet_WinTeam = TEAM_DRAW;
                        destructionDuet_phase = PHASE_DRAW;
                        destructionDuet_timer = 0;
                        for (i = 0; i < 4; i++) {
                            MgPlayerMotionRegisterData(destructionDuet_PlayerObjs[i], 14, CharFileNoTbl[destructionDuet_teamPlayers[i]->character].motionDir | 0x55, 1, 120);
                        }
                    } else {
                        destructionDuet_WinTeam = leftDamage < rightDamage;
                        destructionDuet_phase = PHASE_WIN;
                        destructionDuet_timer = 0;
                    }
                } else {
                    destructionDuet_phase = PHASE_WIN;
                    destructionDuet_timer = 0;
                }
                if (destructionDuet_phase == PHASE_WIN && destructionDuet_timer == 0) {
                    for (i = 0; i < 4; i++) {
                        if (destructionDuet_WinTeam != TEAM(destructionDuet_teamPlayers[i])) {
                            MgPlayerMotionRegisterData(destructionDuet_PlayerObjs[i], 14, CharFileNoTbl[destructionDuet_teamPlayers[i]->character].motionDir | 0x55, 1, 120);
                        } else {
                            MgPlayerMotionRegisterChrData(destructionDuet_PlayerObjs[i], 13,
                                          CharFileNoTbl[destructionDuet_teamPlayers[i]->character].motionDir | (destructionDuet_WinPoseNo[i] ? 0x4E : 0x4F), 1, 120,
                                          1);
                            MgPlayerSubModelCreate(destructionDuet_PlayerObjs[i], 9,
                                          CharFileNoTbl[destructionDuet_teamPlayers[i]->character].motionDir | CharFileNoTbl[destructionDuet_teamPlayers[i]->character].model[1],
                                          0x4A9, 2750.0f);
                            MgPlayerTexAnimLoad(destructionDuet_PlayerObjs[i], destructionDuet_PlayerObjs[i]->model[9], 1);
                            Hu3DModelDynamicFree(destructionDuet_PlayerObjs[i]->model[9]);
                        }
                    }
                }
            }
            break;
        case PHASE_COASTER_END:
            if (destructionDuet_timer == 1) {
                if (destructionDuet_WinTeam == TEAM_UNKNOWN) {
                    u8 leftDamage = STATUE_DAMAGE(0);
                    u8 rightDamage = STATUE_DAMAGE(1);

                    if (leftDamage == rightDamage) {
                        destructionDuet_WinTeam = TEAM_DRAW;
                    } else {
                        destructionDuet_WinTeam = leftDamage < rightDamage;
                    }
                }
                InitFadeOut(0, 20);
                if (destructionDuet_WinTeam != TEAM_DRAW) {
                    gPlayers[destructionDuet_TeamPlayerNo[destructionDuet_WinTeam * 2]].coins_mg_bonus += 10;
                    gPlayers[destructionDuet_TeamPlayerNo[destructionDuet_WinTeam * 2 + 1]].coins_mg_bonus += 10;
                }
            } else if (destructionDuet_timer > 24) {
                destructionDuet_EndF = 1;
            }
            break;
        case PHASE_WIN:
            if (destructionDuet_timer == 1) {
                if (destructionDuet_EndF == 0 && omSysExitReq == 0) {
                    PlayMusic(82);
                }
                GMesCreate(GMES_MES_WINNERS_2, destructionDuet_teamPlayers[destructionDuet_TeamPlayerNo[destructionDuet_WinTeam * 2]]->character,
                              destructionDuet_teamPlayers[destructionDuet_TeamPlayerNo[destructionDuet_WinTeam * 2 + 1]]->character);
                HuAudSeqMasterVolSet(127);
                gPlayers[destructionDuet_TeamPlayerNo[destructionDuet_WinTeam * 2]].coins_mg_bonus += 10;
                gPlayers[destructionDuet_TeamPlayerNo[destructionDuet_WinTeam * 2 + 1]].coins_mg_bonus += 10;
            } else if (destructionDuet_timer == 168) {
                InitFadeOut(0, 20);
            } else if (destructionDuet_timer > 192) {
                destructionDuet_EndF = 1;
            }
            break;
        case PHASE_DRAW:
            if (destructionDuet_timer == 1) {
                for (i = 0; i < 4; i++) {
                }
                if (destructionDuet_EndF == 0 && omSysExitReq == 0) {
                    PlayMusic(87);
                }
                GMesCreate(GMES_MES_DRAW);
                HuAudSeqMasterVolSet(127);
            } else if (destructionDuet_timer == 120) {
                InitFadeOut(0, 20);
            } else if (destructionDuet_timer > 144) {
                destructionDuet_EndF = 1;
            }
            break;
        case PHASE_UNUSED:
            break;
    }
    destructionDuet_timer++;
    if (destructionDuet_EndF != 0 || omSysExitReq != 0) {
        if (omSysExitReq != 0) {
            if (destructionDuet_ExitTimer == 0) {
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(20);
                HuAudFXFadeOutAll(20);
            }
            destructionDuet_ExitTimer++;
            if (destructionDuet_ExitTimer < 25) {
                return;
            }
        } else {
            HuAudSeqFadeOut(40);
        }
        omOvlReturnEx(1);
    }
}

/* loads the field and the effects */
void destructionDuet_StageInit(omObjData *obj) {
    MgObjWork *work;
    s16 i;

    obj->model[0] = ModelRead(0x4B0006, 0x499);
    HmfModelObjAttrSet(obj->model[0], 0x600, 0x400);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    i = 0;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    MgObjBoxSet(obj, 0.0f, -670.0f, -380.0f, 670.0f, 250.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    MgObjNoBounceSet(obj);
    work->no = 0;
    obj->model[1] = ModelRead(0x4B0005, 0x4B9);
    HmfModelObjAttrSet(obj->model[1], 0x600, 0x400);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelLightCreate(obj->model[1], 1);
    Hu3DModelLightColorSet(obj->model[1], 255, 255, 255);
    Hu3DModelLightDirSet(obj->model[1], 0.0f, 0.0f, 127.0f);
    for (; i < 8; i++) {
        obj->model[i + 3] = ModelRead(0x4B0000, 0x83D);
        HmfModelObjAttrSet(obj->model[i + 3], 0x600, 0x200);
        Hu3DMotionAttrChange(obj->model[i + 3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, 0);
    }
    obj->model[11] = ModelRead(0x4B0001, 0x83D);
    HmfModelObjAttrSet(obj->model[11], 0x600, 0x200);
    obj->model[2] = ModelRead(0x4B0007, 0x4BD);
    HmfModelObjAttrSet(obj->model[2], 0x600, 0x400);
    obj->model[12] = ModelRead(0x4B0008, 0x4B9);
    HmfModelObjAttrSet(obj->model[12], 0x600, 0x400);
    Hu3DModelPosSet(destructionDuet_StageObj->model[12], -283.5f, 0.0f, -300.0f);
    Hu3DModelScaleSet(destructionDuet_StageObj->model[12], 0.8f, 1.0f, 0.8f);
    obj->model[13] = ModelRead(0x4B0008, 0x4B9);
    HmfModelObjAttrSet(obj->model[13], 0x600, 0x400);
    Hu3DModelPosSet(destructionDuet_StageObj->model[13], 283.5f, 0.0f, -300.0f);
    Hu3DModelScaleSet(destructionDuet_StageObj->model[13], 0.8f, 1.0f, 0.8f);
    obj->func = NULL;
}

/* prepares the invisible box over the field; the values for any other object are never used */
void destructionDuet_WallInit(omObjData *obj) {
    MgObjWork *work;

    obj->model[0] = -1;
    omSetTra(obj, 0.0f, 600.0f, 0.0f);
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->type = 1;
    if (obj == destructionDuet_WallObj) {
        MgObjBoxWallSet(obj, 300.0f, 300.0f, -1000.0f, -1000.0f, 1000.0f, 1000.0f);
    } else {
        MgObjBoxWallSet(obj, 300.0f, 400.0f, -1000.0f, -1000.0f, -100.0f, -250.0f);
    }
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    MgObjNoBounceSet(obj);
    work->no = 0;
}

// Prepares the left statue.
void destructionDuet_Statue1Init(omObjData *obj) {
    destructionDuet_StatueInit(obj, 0);
}

// Prepares the right statue.
void destructionDuet_Statue2Init(omObjData *obj) {
    destructionDuet_StatueInit(obj, 1);
}

// Prepares the space above the left statue.
void destructionDuet_StatueTop1Init(omObjData *obj) {
    destructionDuet_StatueInit(obj, 2);
}

// Prepares the space above the right statue.
void destructionDuet_StatueTop2Init(omObjData *obj) {
    destructionDuet_StatueInit(obj, 3);
}

/* prepares a statue (0 and 1) or the space above it (2 and 3) */
void destructionDuet_StatueInit(omObjData *obj, s32 no) {
    MgObjWork *work;

    obj->model[0] = -1;
    omSetTra(obj, !(no & 1) ? -282.5f : 282.5f, 0.0f, -270.0f);
    if (no / 2 == 0) {
        obj->model[1] = ModelRead((4 - destructionDuet_StatueLevel) | 0x4B0000, 0x104B9);
        Hu3DModelColorSet(obj->model[1], 0, 0, 0, 0);
        Hu3DModelPosSet(obj->model[1], !(no & 1) ? -282.5f : 282.5f, 1000.0f, STATUE_Z);
        HmfModelObjAttrSet(obj->model[1], 0x600, 0x400);
        if (no / 2 == 0) {
            Hu3DModelLightCreate(obj->model[1], 1);
            Hu3DModelLightColorSet(obj->model[1], 255, 162, 0);
            Hu3DModelLightDirSet(obj->model[1], no == 0 ? 64.0f : -64.0f, 64.0f, 0.0f);
        }
    }
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->type = 1;
    if (no / 2 == 0) {
        MgObjBoxWallSet(obj, destructionDuet_StatueLevel * 40.0 + 250.0, (destructionDuet_StatueLevel * 40.0 + 250.0) * 1.25, -85.0f, -300.0f, 85.0f, 85.0f);
    } else {
        MgObjBoxWallSet(obj, (destructionDuet_StatueLevel * 40.0 + 250.0) * 0.5, (destructionDuet_StatueLevel * 40.0 + 250.0) * 0.75, -85.0f, -900.0f, 85.0f,
                      -800.0f);
    }
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    work->no = no % 2 + 1;
}

// Starts EffectMain.
void destructionDuet_EffectInit(omObjData *obj) {
    obj->func = destructionDuet_EffectMain;
}

/* the camera, the statues and the hit effects */
// NO-EFFECT-REVIEW: the first value given to scale is replaced by the next line. The ROM keeps 48.0 in a register, which takes
// a third use of it in that loop. The formula itself is a guess.
void destructionDuet_EffectMain(omObjData *obj) {
    f32 angle;
    f32 damage;
    f32 scale;
    f64 size;
    s16 i;

    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    if (destructionDuet_phase == PHASE_OPENING && destructionDuet_timer < 40) {
        f32 rate = EASE(destructionDuet_timer);

        rate /= 2.0;
        destructionDuet_CameraPos.y = 1500.0 - rate * 100.0;
        destructionDuet_CameraAt.y = rate * 100.0 + 377.0;
        destructionDuet_CameraFov = 16.0 - rate * 10.0;
    } else if (destructionDuet_phase == PHASE_OPENING && destructionDuet_timer >= 40 && destructionDuet_timer < 70) {
        SHAKE_CAMERA();
        destructionDuet_ShakeDir = -destructionDuet_ShakeDir;
        destructionDuet_ShakePower = 1;
    } else if (destructionDuet_phase == PHASE_OPENING && destructionDuet_timer >= 70 && destructionDuet_timer < 100) {
        SHAKE_CAMERA();
        destructionDuet_ShakeDir = -destructionDuet_ShakeDir;
        destructionDuet_ShakePower = 2;
        if (destructionDuet_timer >= 96) {
            Hu3DModelPosSet(destructionDuet_statueObjs[0]->model[1], -282.5f, (100 - destructionDuet_timer) * 200.0 + 25.0, STATUE_Z);
            Hu3DModelPosSet(destructionDuet_statueObjs[1]->model[1], 282.5f, (100 - destructionDuet_timer) * 200.0 + 25.0, STATUE_Z);
        }
    } else if (destructionDuet_phase == PHASE_OPENING && destructionDuet_timer >= 100 && destructionDuet_timer < 130) {
        angle = rand8() % 360;
        if (destructionDuet_timer == 100) {
            Hu3DModelPosSet(destructionDuet_statueObjs[0]->model[1], -282.5f, 25.0f, STATUE_Z);
            Hu3DModelPosSet(destructionDuet_statueObjs[1]->model[1], 282.5f, 25.0f, STATUE_Z);
            destructionDuet_ShakePower = 20;
            angle = 0.0f;
            for (i = 0; i < 4; i++) {
                SHOW_HIT(i % 2 * 150.0 + STATUE_X(i / 2 == 1) - 50.0, 10.0f, -345.0f, 14);
            }
        }
        destructionDuet_CameraPos.x = sindf(angle) * 3.6875 / 3.0 * destructionDuet_ShakePower;
        destructionDuet_CameraPos.y = cosdf(angle) * 3.6875 / 3.0 * destructionDuet_ShakePower + 1500.0;
        destructionDuet_CameraAt.x = sindf(angle) * 3.6875 / 3.0 * destructionDuet_ShakePower;
        destructionDuet_CameraAt.y = cosdf(angle) * 3.6875 / 3.0 * destructionDuet_ShakePower + 377.0;
        destructionDuet_ShakePower -= destructionDuet_ShakePower > 0 ? 1 : 0;
    } else if (destructionDuet_phase == PHASE_BREAK && destructionDuet_timer <= 30) {
        destructionDuet_ShakeDir = -destructionDuet_ShakeDir;
        destructionDuet_ShakePower = destructionDuet_timer < 15 ? 8 : (30 - destructionDuet_timer) * 7 / 15;
        SHAKE_CAMERA();
        Hu3DModelRotSet(destructionDuet_statueObjs[destructionDuet_WinTeam]->model[1], -destructionDuet_timer / 15.0f * 45.0, 0.0f, 0.0f);
    } else if (destructionDuet_phase == PHASE_WIN && destructionDuet_timer < 50) {
        f32 rate = EASE(destructionDuet_timer);

        rate = 1.0 - rate;
        destructionDuet_CameraPos.x = rate * (destructionDuet_WinTeam == 1 ? -320.0 : 320.0);
        destructionDuet_CameraPos.y = 1500.0 - rate * 1150.0;
        destructionDuet_CameraPos.z = 3500.0 - rate * 2150.0;
        destructionDuet_CameraAt.x = (destructionDuet_PlaceX[destructionDuet_WinTeam * 2] + destructionDuet_PlaceX[destructionDuet_WinTeam * 2 + 1]) / 2.0 * rate;
        destructionDuet_CameraAt.y = (1.0 - rate) * 377.0 + rate * 150.0;
        destructionDuet_CameraAt.z = (1.0 - rate) * 92.5 + rate * 15.0;
        destructionDuet_CameraFov = rate * 2.0 + 16.0;
    } else if (destructionDuet_phase < PHASE_WIN) {
        destructionDuet_CameraPos.y = 1500.0f;
        destructionDuet_CameraAt.y = 377.0f;
        destructionDuet_ShakeDir = -destructionDuet_ShakeDir;
        destructionDuet_ShakePower -= destructionDuet_ShakeDir == 1 && destructionDuet_ShakePower > 0;
    }
    for (i = 0; i < 8; i++) {
        destructionDuet_HitEffectTimer[i] += destructionDuet_HitEffectTimer[i] < 45 ? 1 : 0;
        if (destructionDuet_HitEffectTimer[i] < 30) {
            Hu3DMotionTimeSet(destructionDuet_StageObj->model[i + 3], destructionDuet_HitEffectTimer[i] / 30.0 * 70.0 + 14.0);
            destructionDuet_ModelColorTimeSet(destructionDuet_StageObj->model[i + 3], (s32)(destructionDuet_HitEffectTimer[i] / 30.0 * 80.0) + 10);
        }
        if (destructionDuet_HitEffectTimer[i] == 30) {
            Hu3DModelAttrChange(destructionDuet_StageObj->model[i + 3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    for (i = 0; i < 2; i++) {
        damage = STATUE_DAMAGE(i);
        if (damage != destructionDuet_StatueDamageLast[i] && damage > 0.0f) {
            destructionDuet_ShakePower = 5;
        }
        scale = 1.0 - damage / 48.0; // replaced by the next line; the ROM keeps 48.0 in a register, which takes a third use of it in this loop
        scale = 1.0 - (1.0 - STATUE_RATIO(i)) * 6.0 / 48.0;
        destructionDuet_StatueDamageLast[i] = damage;
        Hu3DMotionTimeSet(destructionDuet_statueObjs[i]->model[1], damage > 5.0 ? 75.0 : damage * 15.0);
        Hu3DModelScaleSet(destructionDuet_statueObjs[i]->model[1], scale * (destructionDuet_StatueLevel == 1 ? 0.9 : destructionDuet_StatueLevel == 2 ? 0.86 : 1.0),
                      scale * (destructionDuet_StatueLevel == 1 ? 0.975 : destructionDuet_StatueLevel == 2 ? 0.95 : 1.0),
                      scale * (destructionDuet_StatueLevel == 1 ? 0.9 : destructionDuet_StatueLevel == 2 ? 0.86 : 0.9));
        if (damage >= 4.0f) {
            Hu3DModelPrimColorSet(destructionDuet_statueObjs[i]->model[1], damage == 4.0f ? 27 : 50, 0, 0, 0);
        }
        if (destructionDuet_phase == PHASE_PLAY) {
            MgObjWork *work = destructionDuet_statueObjs[i]->data;

            size = (destructionDuet_StatueLevel * 40.0 + 250.0) * scale;
            work->topY = size;
            work->height = size * 1.25;
            work = destructionDuet_statueObjs[i + 2]->data;
            work->topY = size * 0.5;
            work->height = size * 0.75;
        }
    }
}

/* loads a player */
void destructionDuet_PlayerCreate(omObjData *obj, s32 dir, s32 model, u16 no, f32 x, f32 y, f32 z) {
    s32 attr = 0x4B9;
    s32 loadAttr = 0x49D;

    MgPlayerCreate(obj, dir, model, no, attr, loadAttr);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 255, 162, 0);
    Hu3DModelLightDirSet(obj->model[0], 0.0f, 127.0f, 0.0f);
    MgPlayerMotionParamSet(obj->data, MG_CB_STOMPED, destructionDuet_PlayerOnStatue);
    MgPlayerMotionParamSet(obj->data, MG_CB_ACTION_UPDATE, destructionDuet_StatueBounceSet1);
    MgPlayerMotionParamSet(obj->data, MG_CB_PUNCH_HIT, destructionDuet_StatueBounceSet2);
    obj->model[3] = ModelRead3(7, 0x88D);
    obj->model[4] = ModelRead3(8, 0x88D);
    obj->model[6] = ModelRead3(9, 0x88D);
    obj->model[5] = ModelRead3(10, 0x88D);
    obj->model[7] = ModelRead3(12, 0x88D);
    obj->model[8] = ModelRead3(11, 0x88D);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, dir | 3, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 7, dir | 5, 1, 34);
    MgPlayerMotionRegisterData(obj, 8, dir | 6, 1, 27);
    MgPlayerMotionRegisterData(obj, 17, dir | 0xF, 1, 15);
    MgPlayerMotionRegisterData(obj, 18, dir | 0x10, 2, 0);
    MgPlayerMotionRegister(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x2C, 1, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x2D, 1, 0);
    MgPlayerMotionRegister(obj, 30, dir | 0x2F, 2, 0);
    MgPlayerMotionRegister(obj, 31, dir | 0x30, 2, 0);
    MgPlayerMotionRegister(obj, 32, dir | 0x31, 0, 0);
    MgPlayerMotionRegisterData(obj, 12, dir | 0x41, 1, 120);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
}

// Loads the first player.
void destructionDuet_Player1Init(omObjData *obj) {
    TeamPlayer *player = destructionDuet_teamPlayers[0];
    s32 model = CharFileNoTbl[player->character].model[0];
    s32 dir = CharFileNoTbl[player->character].motionDir;

    destructionDuet_PlayerCreate(obj, dir, model, 0, destructionDuet_PlaceX[player->place], 0.0f, -350.0f);
    ((MgPlayerData *)obj->data)->playerNo = 0;
    obj->func = destructionDuet_PlayerMain;
}

// Loads the second player.
void destructionDuet_Player2Init(omObjData *obj) {
    TeamPlayer *player = destructionDuet_teamPlayers[1];
    s32 model = CharFileNoTbl[player->character].model[0];
    s32 dir = CharFileNoTbl[player->character].motionDir;

    destructionDuet_PlayerCreate(obj, dir, model, 1, destructionDuet_PlaceX[player->place], 0.0f, -350.0f);
    ((MgPlayerData *)obj->data)->playerNo = 1;
    obj->func = destructionDuet_PlayerMain;
}

// Loads the third player.
void destructionDuet_Player3Init(omObjData *obj) {
    TeamPlayer *player = destructionDuet_teamPlayers[2];
    s32 model = CharFileNoTbl[player->character].model[0];
    s32 dir = CharFileNoTbl[player->character].motionDir;

    destructionDuet_PlayerCreate(obj, dir, model, 2, destructionDuet_PlaceX[player->place], 0.0f, -350.0f);
    ((MgPlayerData *)obj->data)->playerNo = 2;
    obj->func = destructionDuet_PlayerMain;
}

// Loads the fourth player.
void destructionDuet_Player4Init(omObjData *obj) {
    TeamPlayer *player = destructionDuet_teamPlayers[3];
    s32 model = CharFileNoTbl[player->character].model[0];
    s32 dir = CharFileNoTbl[player->character].motionDir;

    destructionDuet_PlayerCreate(obj, dir, model, 3, destructionDuet_PlaceX[player->place], 0.0f, -350.0f);
    ((MgPlayerData *)obj->data)->playerNo = 3;
    obj->func = destructionDuet_PlayerMain;
}

/* loads a player at fixed places near the middle; nothing calls it */
void destructionDuet_PlayerTestInit(omObjData *obj, s32 no) {
    s32 model = CharFileNoTbl[destructionDuet_teamPlayers[no]->character].model[0];
    s32 dir = CharFileNoTbl[destructionDuet_teamPlayers[no]->character].motionDir;
    f32 x[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    f32 y[4] = {10.0f, 30.0f, 0.0f, 20.0f};
    f32 z[4] = {10.0f, -20.0f, 30.0f, 40.0f};

    f32 startX = x[no];
    f32 startY = y[no];
    f32 startZ = z[no];

    destructionDuet_PlayerCreate(obj, dir, model, no, startX, startY, startZ);
    obj->func = destructionDuet_PlayerMain;
}

/* moves a player and, for a computer, also decides what it does */
void destructionDuet_PlayerMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    s16 no = data->playerNo;
    TeamPlayer *player;
    u16 btn;
    u16 btnDown;
    u16 btnRep;
    s8 stickX;
    s8 stickY;
    u16 stickXAccum;
    u16 stickYAccum;
    f32 dist;
    f32 moveX;
    f32 moveY;
    s32 r;

    player = destructionDuet_teamPlayers[no];
    if (destructionDuet_phase == PHASE_OPENING && destructionDuet_timer < 2) {
        return;
    }
    btn = HuPadBtn[player->port];
    btnDown = HuPadBtnDown[player->port];
    btnRep = HuPadBtnRep[player->port];
    stickX = HuPadStkX[player->port];
    stickY = HuPadStkY[player->port];
    stickXAccum = HuPadStkXAccum[player->port];
    stickYAccum = HuPadStkYAccum[player->port];
    obj->trans.x = CLAMP(obj->trans.x, -550.0, 550.0);
    obj->trans.z = CLAMP(obj->trans.z, -320.0, 190.0);
    if (player->difficulty != -1 || destructionDuet_phase != PHASE_PLAY) {
        HuPadBtn[player->port] = 0;
        HuPadBtnDown[player->port] = 0;
        HuPadBtnRep[player->port] = 0;
        HuPadStkX[player->port] = 0;
        HuPadStkY[player->port] = 0;
        HuPadStkXAccum[player->port] = 0;
        HuPadStkYAccum[player->port] = 0;
    }
    if (destructionDuet_PlayerJumpTimer[no] == 0 && (destructionDuet_phase == PHASE_WIN || destructionDuet_phase == PHASE_DRAW) && data->velY == 1000.0) {
        s32 voices[6] = { 2, 3, 7, 4, 5, 6 };
        destructionDuet_PlayerJumpTimer[no] = 1;
        data->angle = 0.0f;
        player->state = CPU_NONE;
        MgPlayerMotionSet(obj, destructionDuet_WinTeam == TEAM(destructionDuet_teamPlayers[no]) ? 13 : 14);
        if (destructionDuet_WinTeam == TEAM(destructionDuet_teamPlayers[no]))
            CharVoicePlay(voices[destructionDuet_teamPlayers[no]->character] << 16 |
                                (destructionDuet_WinPoseNo[no] ? 0x4E : 0x4F));
    }
    if (destructionDuet_phase == PHASE_OPENING && destructionDuet_timer < 40) {
        HuPadStkY[player->port] = -30;
    }
    if (destructionDuet_phase == PHASE_OPENING && destructionDuet_timer >= 120 && destructionDuet_timer <= 130) {
        data->angle = (0.5 - cosdf((destructionDuet_timer - 120) / 15.0f * 180.0) * 0.5) * 180.0 * (player->place & 1 ? -1.0 : 1.0);
    }
    if (destructionDuet_phase == PHASE_OPENING && destructionDuet_timer >= 150 && destructionDuet_timer < 170) {
        HuPadStkY[player->port] = 50;
    }
    if (destructionDuet_phase == PHASE_OPENING && destructionDuet_timer >= 170 && destructionDuet_timer <= 180) {
        data->angle = (180.0 - (destructionDuet_timer - 170) * 90.0 / 10.0) * (player->place & 1 ? -1.0 : 1.0);
    }
    if ((player->difficulty != -1 && destructionDuet_phase == PHASE_PLAY) || (destructionDuet_phase == PHASE_FINISH && destructionDuet_timer >= 15)) {
        dist = TARGET_DIST();
        if (player->state == CPU_NONE && destructionDuet_phase == PHASE_PLAY) {
            player->state = GO_TO_STATUE_STATE();
            player->wait = rand8() & 3;
            GO_TO_STATUE();
        }
        if (destructionDuet_phase == PHASE_FINISH && destructionDuet_timer == 15) {
            if (_CheckFlag(FLAG_COASTER)) {
                player->state = CPU_NONE;
            } else if (((TEAM(player) == 0 && obj->trans.x > 282.5) || (TEAM(player) == 1 && obj->trans.x < -282.5)) &&
                       obj->trans.z < -260.0) {
                player->state = CPU_WALK_FRONT;
                player->targetX = TEAM(player) != 0 ? -300.0f : 300.0f;
                player->targetZ = 300.0f;
                player->targetRadius = 125.0f;
            } else {
                player->state = CPU_WALK_HOME;
                GO_HOME();
            }
        } else if (((TEAM(player) == 0 && obj->trans.x > 282.5) || (TEAM(player) == 1 && obj->trans.x < -282.5)) &&
                   obj->trans.z < -260.0 && destructionDuet_phase == PHASE_PLAY) {
            player->state = CPU_GO_AROUND;
            player->targetX = TEAM(player) != 0 ? -350.0f : 350.0f;
            player->targetZ = -40.0f;
            player->targetRadius = 125.0f;
        }
        if (data->velY == 1000.0 && obj->trans.y > 100.0 && destructionDuet_phase == PHASE_PLAY &&
            (player->state == CPU_PUNCH || player->state == CPU_KICK)) {
            player->state = CPU_LEAVE_TOP;
            GO_HOME();
        }
        if (data->velY != 1000.0 && destructionDuet_phase == PHASE_PLAY && player->state == CPU_LEAVE_TOP) {
            player->state = GO_TO_STATUE_STATE();
            GO_TO_STATUE();
        }
        if (destructionDuet_phase == PHASE_FINISH && player->state == CPU_HOME && TARGET_DIST() > 40.0) {
            player->state = CPU_WALK_HOME;
            GO_HOME();
        }
        dist = TARGET_DIST();
        if (dist < player->targetRadius && player->wait == 0 && (destructionDuet_phase != PHASE_PLAY || destructionDuet_timer >= 4)) {
            switch (player->state) {
                case CPU_PUNCH:
                    if (rand8() % 3 != 0) {
                        break;
                    }
                    /* fall through */
                case CPU_KICK:
                    PRESS(B_BUTTON);
                    break;
                case CPU_GO_AROUND:
                    player->state = GO_TO_STATUE_STATE();
                    GO_TO_STATUE();
                    break;
                case CPU_WALK_FRONT:
                    player->state = CPU_WALK_HOME;
                    GO_HOME();
                    break;
                case CPU_WALK_HOME:
                    player->state = CPU_HOME;
                    player->targetX = obj->trans.x;
                    player->targetZ = obj->trans.z;
                    player->targetRadius = 10000.0f;
                    player->wait = 10;
                    break;
                case CPU_HOME:
                    player->state = CPU_NONE;
                    data->angle = 0.0f;
                    break;
            }
        }
        if (destructionDuet_phase == PHASE_FINISH && destructionDuet_timer < 225 && !_CheckFlag(FLAG_COASTER) && destructionDuet_teamPlayers[0]->state == CPU_NONE &&
            destructionDuet_teamPlayers[1]->state == CPU_NONE && destructionDuet_teamPlayers[2]->state == CPU_NONE && destructionDuet_teamPlayers[3]->state == CPU_NONE) {
            destructionDuet_timer = 225;
        }
        if (player->state == CPU_KICK && dist < player->targetRadius + 12.5 && player->wait == 0 && rand8() % 3 == 0) {
            PRESS(A_BUTTON);
        }
        if (player->timer % (player->state == CPU_WALK_FRONT || player->state == CPU_WALK_HOME ? 20 : 30) ==
            (player->state == CPU_WALK_FRONT || player->state == CPU_WALK_HOME ? 19 : 29)) {
            destructionDuet_PlayerJumpTimer[no] = 10;
        }
        if (destructionDuet_PlayerJumpTimer[no] != 0) {
            PRESS(A_BUTTON);
        }
        destructionDuet_PlayerJumpTimer[no] -= destructionDuet_PlayerJumpTimer[no] != 0 ? 1 : 0;
        if (player->state != CPU_NONE && player->wait == 0) {
            f32 power[4] = { 35.0f, 47.0f, 57.0f, 68.0f };
            moveX = (player->targetX - obj->trans.x) / dist *
                    (player->state < CPU_WALK_FRONT ? (player->difficulty == -1 ? 0.0 : power[player->difficulty]) : 45.0);
            moveY = (player->targetZ - obj->trans.z) / dist *
                    -(player->state < CPU_WALK_FRONT ? (player->difficulty == -1 ? 0.0 : power[player->difficulty]) : 45.0);
            if (data->speed > 10.0 && player->state == CPU_KICK && dist < player->targetRadius + 20.0 &&
                player->wait == 0) {
                moveX = moveX * 0.5;
                moveY = moveY * 0.5;
            }
            HuPadStkX[player->port] = moveX * 0.5 + player->stickX * 0.5;
            HuPadStkY[player->port] = moveY * 0.5 + player->stickY * 0.5;
        }
        player->wait -= player->wait != 0 ? 1 : 0;
    }
    MgObjNoBounceSet(destructionDuet_statueObjs[0]);
    MgObjNoBounceSet(destructionDuet_statueObjs[1]);
    MgObjNoBounceSet(destructionDuet_statueObjs[2]);
    MgObjNoBounceSet(destructionDuet_statueObjs[3]);
    if (!(MgPlayerStateGet(obj) & MG_STATE_PUNCH)) {
        destructionDuet_PlayerPosLast[no].x = destructionDuet_PlayerObjs[no]->trans.x;
        destructionDuet_PlayerPosLast[no].y = destructionDuet_PlayerObjs[no]->trans.y;
        destructionDuet_PlayerPosLast[no].z = destructionDuet_PlayerObjs[no]->trans.z;
    }
    MgPlayerMain(obj);
    if (MgPlayerStateGet(obj) & MG_STATE_PUNCH) {
        destructionDuet_PlayerObjs[no]->trans.x = destructionDuet_PlayerPosLast[no].x;
        destructionDuet_PlayerObjs[no]->trans.y = destructionDuet_PlayerPosLast[no].y;
        destructionDuet_PlayerObjs[no]->trans.z = destructionDuet_PlayerPosLast[no].z;
    }
    player->stickX = HuPadStkX[player->port];
    player->stickY = HuPadStkY[player->port];
    player->timer = data->hitObjNo == -1 ? 0 : player->timer + 1;
    Hu3DModelLightDirSet(obj->model[0], 0.0f - obj->trans.x, 300.0f - obj->trans.y, -380.0f - obj->trans.z);
    if (HmfModelData[obj->model[1]].pos.y > 100.0) {
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    }
    destructionDuet_PlayerHitWait[no] -= destructionDuet_PlayerHitWait[no] > 0 ? 1 : 0;
    if (data->wallNo > 0) {
        if (MgPlayerStateGet(obj) & MG_STATE_AIR_ATTACK) {
            data->speed = data->speed * destructionDuet_PlayerSpeedRate;
        } else {
            data->speed = 0.0f;
        }
        if (MgPlayerStateGet(obj) & MG_STATE_PUNCH) {
            Hu3DModelPosSet(obj->model[6], HmfModelData[obj->model[6]].pos.x, HmfModelData[obj->model[6]].pos.y,
                          HmfModelData[obj->model[6]].pos.z + 50.0);
        }
        if (destructionDuet_PlayerHitWait[no] == 0) {
            u8 waitRange[4] = { 15, 11, 7, 7 };
            u8 waitMin[4] = { 13, 8, 8, 3 };

            r = rand8();
            r &= 3;
            if (destructionDuet_phase == PHASE_PLAY) {
                destructionDuet_StatueHp[data->wallNo - 1] -= MgPlayerStateGet(obj) & MG_STATE_AIR_ATTACK ? 2.0f : 1.0f;
            }
            destructionDuet_PlayerHitWait[no] = 10;
            HuAudFXStop(data->soundNo);
            HuAudFXPanSet(HuAudFXPlay(r == 0 ? 0x30F : r == 1 ? 0x310 : r == 2 ? 0x311 : 0x312), data->wallNo == 1 ? 48 : 80);
            destructionDuet_StatueOfs[data->wallNo - 1].x += (obj->trans.x - STATUE_X(data->wallNo == 1)) / 150.0;
            destructionDuet_StatueOfs[data->wallNo - 1].z += (obj->trans.z - -345.0) / 150.0;
            if (player->difficulty != -1 && player->state != CPU_WALK_FRONT && player->state != CPU_WALK_HOME &&
                player->state != CPU_HOME) {
                player->state = GO_TO_STATUE_STATE();
                player->wait = rand8() % waitRange[player->difficulty] + waitMin[player->difficulty];
            }
            SHOW_HIT((obj->trans.x + STATUE_X(data->wallNo == 1)) / 2.0,
                     (obj->trans.y + 115.0 + destructionDuet_StatueLevel * 25.0) / 2.0, (obj->trans.z + -345.0) / 2.0, 9);
        }
    }
    HuPadBtn[player->port] = btn;
    HuPadBtnDown[player->port] = btnDown;
    HuPadBtnRep[player->port] = btnRep;
    HuPadStkX[player->port] = stickX;
    HuPadStkY[player->port] = stickY;
    HuPadStkXAccum[player->port] = stickXAccum;
    HuPadStkYAccum[player->port] = stickYAccum;
    if (no == 3 && destructionDuet_phase == PHASE_PLAY) {
        Hu3DModelPosSet(destructionDuet_statueObjs[0]->model[1], destructionDuet_StatueOfs[0].x + -282.5, destructionDuet_StatueOfs[0].y + 25.0, destructionDuet_StatueOfs[0].z + STATUE_Z);
        Hu3DModelPosSet(destructionDuet_statueObjs[1]->model[1], destructionDuet_StatueOfs[1].x + 282.5, destructionDuet_StatueOfs[1].y + 25.0, destructionDuet_StatueOfs[1].z + STATUE_Z);
        destructionDuet_StatueOfs[0].x = destructionDuet_StatueOfs[0].y = destructionDuet_StatueOfs[0].z = 0.0f;
        destructionDuet_StatueOfs[1].x = destructionDuet_StatueOfs[1].y = destructionDuet_StatueOfs[1].z = 0.0f;
    }
}

/* a player did a ground pound on a statue (callback stomped) */
s32 destructionDuet_PlayerOnStatue(omObjData *obj, MgObjWork *work) {
    MgPlayerData *data = obj->data;

    if (destructionDuet_statueObjs[0]->data == work || destructionDuet_statueObjs[1]->data == work || destructionDuet_statueObjs[2]->data == work ||
        destructionDuet_statueObjs[3]->data == work) {
        if (destructionDuet_phase == PHASE_PLAY) {
            destructionDuet_StatueHp[STATUE_NO(work)] = destructionDuet_StatueHp[STATUE_NO(work)] - 3.0f;
        }
        destructionDuet_PlayerHitWait[data->playerNo] = 10;
        destructionDuet_StatueOfs[STATUE_NO(work)].y = destructionDuet_StatueOfs[STATUE_NO(work)].y - 2.0;
        SHOW_HIT(obj->trans.x, obj->trans.y, obj->trans.z, 4);
    }
    return 0;
}

// Lets the statues make players bounce off; called while a player moves (callback actionUpdate).
s32 destructionDuet_StatueBounceSet1(void) {
    ((MgObjWork *)destructionDuet_statueObjs[0]->data)->flags &= ~MG_OBJ_NO_BOUNCE;
    ((MgObjWork *)destructionDuet_statueObjs[1]->data)->flags &= ~MG_OBJ_NO_BOUNCE;
    ((MgObjWork *)destructionDuet_statueObjs[2]->data)->flags &= ~MG_OBJ_NO_BOUNCE;
    ((MgObjWork *)destructionDuet_statueObjs[3]->data)->flags &= ~MG_OBJ_NO_BOUNCE;
    return 0;
}

// Checks a punch while the statues make players bounce off (callback punchHit).
s32 destructionDuet_StatueBounceSet2(omObjData *obj) {
    MgObjWork *work;

    work = destructionDuet_statueObjs[0]->data;
    work->flags &= ~MG_OBJ_NO_BOUNCE;
    work = destructionDuet_statueObjs[1]->data;
    work->flags &= ~MG_OBJ_NO_BOUNCE;
    work = destructionDuet_statueObjs[2]->data;
    work->flags &= ~MG_OBJ_NO_BOUNCE;
    work = destructionDuet_statueObjs[3]->data;
    work->flags &= ~MG_OBJ_NO_BOUNCE;
    MgPlayerPunchHitCheck(obj, obj->trans.x, obj->trans.y, obj->trans.z);
    MgObjNoBounceSet(destructionDuet_statueObjs[0]);
    MgObjNoBounceSet(destructionDuet_statueObjs[1]);
    MgObjNoBounceSet(destructionDuet_statueObjs[2]);
    MgObjNoBounceSet(destructionDuet_statueObjs[3]);
    return 1;
}

// Sets the time of the color motion of a model.
void destructionDuet_ModelColorTimeSet(s16 model, s16 value) {
    HmfModel *m = &HmfModelData[model];

    m->hmf->colorMotion->time = value;
}

/* sets the camera */
void destructionDuet_CameraSet(omObjData *obj) {
    Vec up;

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    omOutViewDataSingle.x = destructionDuet_CameraPos.x;
    omOutViewDataSingle.z = destructionDuet_CameraPos.z;
    omOutViewDataSingle.rot = 0.0f;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = omOutViewDist;
    omOutViewDataSingle.dist = omOutViewBack;
    Hu3DCamSetPerspective(0, destructionDuet_CameraFov, 1000.0f, 6000.0f);
    Hu3DCamSetPositionOrientation(0, &destructionDuet_CameraPos, &destructionDuet_CameraAt, &up);
    Hu3DCamUpdateMtx(0);
}

