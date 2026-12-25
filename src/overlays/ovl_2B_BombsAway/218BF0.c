/*
 * Bombs Away, everyone for themselves: the rules, the island and the players.
 * An airship shoots at a small island, which tilts under the hits and the players. Who falls off or is blown away is
 * out; everyone left after 30 seconds wins.
 * bombsAway_Game.state: phases of the game. The shots follow plans that are shuffled at the start. Objects: island,
 * players, rescuers, stars. The airship, the shells and the water are in 21F330.c.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "types.h"
#include "game/mgobj.h"
#include "game/mgitem.h"
#include "game/careffect.h"
#include "overlays/ovl_2B.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

typedef struct ShellTiming {
    s16 unk00;
    s16 time;
} ShellTiming;

extern s16 bombsAway_WinnerNos[4];
extern s32 bombsAway_ExitFadeTime;
extern s32 bombsAway_ExitStep; // step of the result, then the frames until the minigame ends
extern ShotPlan bombsAway_MiddlePlan; // shots in the middle of the game
extern ShotPlan bombsAway_LastPlan; // shots at the end of the game
extern ShotPlan *bombsAway_ShotPlans[];
extern f32 bombsAway_ShellSpeeds[4];
extern ShellTiming bombsAway_ShellTimings[4];
extern f32 bombsAway_ComSpots[][2]; // places on the island a computer player runs to, x and z
extern u8 bombsAway_RescuerModelNos[][2]; // the two models of each rescuer
extern s32 bombsAway_PlayerNum;
extern s32 bombsAway_PlayersLeft;
extern s32 bombsAway_PlanTime;
extern s32 bombsAway_PlanNo;
extern s32 bombsAway_UnusedB20; // only cleared
extern u16 bombsAway_BlastModel;
extern s16 bombsAway_HitRumbleTime; // the pad shakes when it reaches 1
extern s16 bombsAway_SpotFlags[6]; // bit 0 a player stands on the spot, bit 1 a computer player has looked at it
extern s16 bombsAway_RescuerModels[];
extern omObjData *bombsAway_RescueObjs[2][4]; // row 0 the players in the water, row 1 the rescuers
extern Blast bombsAway_Blasts[8]; // the blasts
extern SpinStar bombsAway_SpinStars[12]; // stars over the head of a dizzy player
extern s16 bombsAway_StarSound;
extern s16 bombsAway_StarSoundPlayer; // the last player with stars, -1 if none
extern s16 bombsAway_BlownSoundWait;
extern ShellTarget bombsAway_Targets[8]; // places where the shells are about to land
extern s16 bombsAway_NextTarget; // index of the shell that lands next, or -1
extern s16 bombsAway_StarAnim;
extern s16 bombsAway_StarSprite;
extern s16 bombsAway_PlayerEffectModels[9]; // effects of the first player, which the others link to
extern BomberVoice bombsAway_Voices[4];

void bombsAway_CameraInit(void);
void bombsAway_GameInit(omObjData *obj);
void bombsAway_GameMain(omObjData *obj);
void bombsAway_ShellFire(void);
void bombsAway_PlanTimesSet(void);
void bombsAway_PlanShuffle(ShotPlan **plans, s32 start, s32 end);
void bombsAway_BlastHitCheck(void);
f32 bombsAway_DomeHeightGet(f32 radius, f32 height, f32 distance);
Bomber *bombsAway_BomberFind(omObjData *obj);
void bombsAway_PlayerCreate(void);
void bombsAway_PlayerMain(omObjData *obj);
void bombsAway_ComMain(omObjData *obj);
void bombsAway_PlayerStateMain(omObjData *obj);
void bombsAway_IslandInit(omObjData *obj);
void bombsAway_IslandMain(omObjData *obj);
f32 bombsAway_IslandAngleGet(Vec *pos);
s32 bombsAway_IslandPushUp(Vec *pos, Vec *out);
s32 bombsAway_IslandInsideCheck(Vec *pos);
s32 bombsAway_IslandGroundCheck(Vec *pos);
s32 bombsAway_IslandGroundGet(Vec *pos, Vec *out);
s32 bombsAway_IslandMoveHit(Vec *pos, Vec *move, Vec *out, s16 onIsland);
void bombsAway_IslandLoadAdd(f32 x, f32 z, f32 weight);
void bombsAway_RescuerModelsLoad(void);
void bombsAway_RescueAdd(omObjData *obj);
s16 bombsAway_RescueGet(void);
void bombsAway_RescueEnd(s16 no);
void bombsAway_RescuerMain(omObjData *obj);
void bombsAway_StarMain(void);
f32 bombsAway_IslandDistGet(Vec *pos);

void bombsAway_GameExit(void);
void bombsAway_ExitAfterFade(omObjData *);
void bombsAway_Player1Init(omObjData *obj);
void bombsAway_PlayerInit(omObjData *obj, s16 player);
void bombsAway_Player2Init(omObjData *obj);
void bombsAway_Player3Init(omObjData *obj);
void bombsAway_Player4Init(omObjData *obj);
void bombsAway_Rescuer1Init(omObjData *obj);
void bombsAway_RescuerInit(omObjData *obj, s32 side);
void bombsAway_Rescuer2Init(omObjData *obj);

// Starts the minigame.
void bombsAway_OvlEntry(void) {
    s16 i;
    s32 camera;
    Bomber *bomber;
    Island *island;
    void *data;

    Hu3DAnimInit(10);
    Hu3DGridHitListInit(&MgHitList, 10);
    HmfSprInit(0x30);
    omInitObjMan(32, 0);
    omSysObjInit();
    bombsAway_IsCoaster = _CheckFlag(FLAG_COASTER) != 0;
    bombsAway_IsHumanOut = 0;
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    camera = omCameraViewAdd();
    ScissorSet(camera, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 4000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    mgPlayStat = 0;
    bombsAway_Game.state = BOMBS_GAME_INTRO;
    bombsAway_Game.frame = 0;
    bombsAway_Game.unk02 = 0;
    bombsAway_Game.time = 900;
    bombsAway_PlanTime = bombsAway_PlanNo = bombsAway_UnusedB20 = 0;
    bombsAway_IsSoundOn = 1;
    bombsAway_PlayerNum = bombsAway_PlayersLeft = 0;
    for (i = 0, bomber = bombsAway_Bombers; i < 4; i++, bomber++) {
        memset(bomber, 0, sizeof(Bomber));
    }
    island = &bombsAway_Island;
    memset(island, 0, sizeof(Island));
    HuMtxIdentF(island->mtx);
    HuMtxIdentF(island->inverse);
    HuMtxIdentF(island->oldInverse);
    island->loadCount = 0;
    for (i = 0; i < 8; i++) {
        // The game clears the matrices here (the first four rows are mtx, the next four are inverse), not the other fields of a load.
        island->loads[i].x = island->mtx[i][1] = island->mtx[i][2] = 0.0f;
    }
    bombsAway_HitRumbleTime = 0;
    for (i = 0; i < 6; i++) {
        bombsAway_SpotFlags[i] = 0;
    }
    memset(bombsAway_Blasts, 0, sizeof(Blast) * 8);
    bombsAway_NextTarget = -1;
    memset(bombsAway_Targets, 0, sizeof(ShellTarget) * 8);
    bombsAway_RescuerModelsLoad();
    bombsAway_CameraInit();
    bombsAway_BlastModel = ModelRead(0x3B0005, 0x9D);
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, bombsAway_IslandInit);
    omAddObj(20, 0, 0, -1, bombsAway_GameInit);
    omAddObj(8, 1, 0, -1, bombsAway_Rescuer1Init);
    omAddObj(8, 1, 0, -1, bombsAway_Rescuer2Init);
    for (i = 0; i < 9; i++) {
        bombsAway_PlayerEffectModels[i] = -1;
    }
    bombsAway_PlayerCreate();
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "START" in full width letters (Shift-JIS)
    data = DataRead(0x1001A);
    bombsAway_StarAnim = SprAnimRead(data);
    DataClose(data);
    bombsAway_StarSound = -1;
    bombsAway_StarSoundPlayer = 0;
    bombsAway_BlownSoundWait = 0;
    bombsAway_StarSprite = SprCreate(12, 0);
    for (i = 0; i < 12; i++) {
        SprAnimSet(bombsAway_StarSprite, i, bombsAway_StarAnim, 0);
        SprScaleSet(bombsAway_StarSprite, i, 0.5f, 0.5f);
        HuSprAlphaSet(bombsAway_StarSprite, i, 0x100);
        SprAttrSet(bombsAway_StarSprite, i, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        HuSprAnmModeSet(bombsAway_StarSprite, i, HUSPR_ANM_STOP);
        bombsAway_SpinStars[i].unk00 = bombsAway_SpinStars[i].angle = 0;
        bombsAway_SpinStars[i].unk04 = bombsAway_SpinStars[i].unk08.x = bombsAway_SpinStars[i].unk08.y = bombsAway_SpinStars[i].unk08.z = 0.0f;
    }
    bombsAway_SeaInit();
}

// Sets the camera.
void bombsAway_CameraInit(void) {
    Center.x = Center.y = Center.z = 0.0f;
    Center.y = 180.0f;
    CRot.y = CRot.z = 0.0f;
    CRot.x = -21.0f;
    CZoom = 1400.0f;
}

// Starts the control of the game.
void bombsAway_GameInit(omObjData *obj) {
    obj->func = bombsAway_GameMain;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Opening, game and end.
void bombsAway_GameMain(omObjData *obj) {
    s32 characters[4];
    s32 i;
    s32 winners;
    s32 fallen;
    Bomber *bomber;

    if (bombsAway_ExitFadeTime != 0) {
        if (bombsAway_ExitFadeTime == 1) {
            bombsAway_SeaExit();
            omOvlReturnEx(1);
        }
        bombsAway_ExitFadeTime--;
    } else if (omSysExitReq != 0 && bombsAway_Game.state != BOMBS_GAME_RESULT && WipeStatGet() == 0) {
        bombsAway_ExitFadeTime = 20;
        InitFadeOut(0, bombsAway_ExitFadeTime);
        HuAudSeqFadeOut(bombsAway_ExitFadeTime);
        HuAudFXFadeOutAll(bombsAway_ExitFadeTime);
    }
    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    switch (bombsAway_Game.state) {
        case BOMBS_GAME_INTRO:
            bombsAway_ViewMtxSet(0);
            if (bombsAway_Game.frame == 1) {
                HuAudFXPlay(0x4A2);
                InitFadeIn(0, 16);
            } else if (bombsAway_Game.frame == 128) {
                GMesCreate(GMES_MES_START_A);
            } else if (bombsAway_Game.frame == 70) {
                PlayMusic(30);
            } else if (bombsAway_Game.frame >= 180) {
                GMesCreate(GMES_MES_TIMER, bombsAway_Game.time / 30, 160, 32);
                bombsAway_Game.state = BOMBS_GAME_PLAY;
                bombsAway_Game.frame = -1;
                mgPlayStat = 1;
            }
            break;
        case BOMBS_GAME_PLAY:
            if (--bombsAway_Game.time > 60) {
                bombsAway_ShellFire();
            }
            bombsAway_BlastHitCheck();
            if ((bombsAway_PlayersLeft < 2 && bombsAway_IsCoaster == 0) || bombsAway_Game.time <= 0 || bombsAway_IsHumanOut != 0) {
                bombsAway_Game.state = BOMBS_GAME_RESULT;
                bombsAway_Game.frame = -1;
                bombsAway_ExitStep = 0;
                bombsAway_IsSoundOn = 0;
                GMesTimerEnd();
            }
            break;
        case BOMBS_GAME_RESULT:
            switch (bombsAway_ExitStep) {
                case 0:
                    fallen = 0;
                    winners = 0;
                    for (i = 0, bomber = bombsAway_Bombers; i < bombsAway_PlayerNum; i++, bomber++) {
                        if (bomber->state == BOMBER_STATE_WIN) {
                            bombsAway_WinnerNos[winners] = i;
                            winners++;
                        } else {
                            if (bomber->flags & 0x10) {
                                fallen++;
                            }
                        }
                    }
                    if (winners + fallen >= bombsAway_PlayerNum) {
                        bombsAway_PlayersLeft = winners;
                        if (bombsAway_IsHumanOut == 0) {
                            for (i = 0; i < bombsAway_PlayersLeft; i++) {
                                gPlayers[bombsAway_WinnerNos[i]].coins_mg_bonus += 10;
                            }
                        }
                        GMesCreate(GMES_MES_FINISH_A);
                        HuAudSeqFadeOut(90);
                        if (bombsAway_IsCoaster == 0) {
                            bombsAway_ExitStep++;
                        } else {
                            HuAudFXFadeOutAll(90);
                            bombsAway_Game.state = BOMBS_GAME_EXIT;
                            bombsAway_ExitStep = 60;
                        }
                        bombsAway_Game.frame = -1;
                    }
                    break;
                case 1:
                    if (GMesStatGet() == 2) {
                        for (i = 0; i < bombsAway_PlayersLeft; i++) {
                            CharVoicePlay(bombsAway_Voices[bombsAway_WinnerNos[i]].win);
                            characters[i] = gPlayers[bombsAway_WinnerNos[i]].character;
                        }
                        switch (bombsAway_PlayersLeft) {
                            case 1:
                                GMesCreate(GMES_MES_WINNER, characters[0]);
                                bombsAway_ExitStep = 120;
                                PlayMusic(81);
                                break;
                            case 2:
                                GMesCreate(GMES_MES_WINNERS_2, characters[0], characters[1]);
                                bombsAway_ExitStep = 168;
                                PlayMusic(82);
                                break;
                            case 3:
                                GMesCreate(GMES_MES_WINNERS_3, characters[0], characters[1], characters[2]);
                                bombsAway_ExitStep = 168;
                                PlayMusic(82);
                                break;
                            case 4:
                                GMesCreate(GMES_MES_WINNERS_4, characters[0], characters[1], characters[2], characters[3]);
                                bombsAway_ExitStep = 168;
                                PlayMusic(82);
                                break;
                            default:
                                GMesCreate(GMES_MES_DRAW);
                                bombsAway_ExitStep = 120;
                                PlayMusic(87);
                                break;
                        }
                        bombsAway_Game.state = BOMBS_GAME_EXIT;
                        bombsAway_Game.frame = -1;
                    }
                    break;
            }
            break;
        case BOMBS_GAME_EXIT:
            mgPlayStat = 2;
            if (bombsAway_ExitStep <= 0) {
                InitFadeOut(0, 20);
                obj->func = bombsAway_ExitAfterFade;
            } else {
                bombsAway_ExitStep--;
            }
            break;
    }
    if (++bombsAway_Game.frame >= 0x7800) {
        bombsAway_Game.frame -= 0x800;
    }
    if (bombsAway_Game.time >= 0) {
        GMesTimerValueSet((bombsAway_Game.time + 29) / 30);
    }
    bombsAway_StarMain();
    if (bombsAway_HitRumbleTime != 0) {
        bombsAway_HitRumbleTime--;
    }
}

// Leaves the game when the picture is dark.
void bombsAway_ExitAfterFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        bombsAway_GameExit();
        omOvlReturnEx(1);
    }
}

// Stops the sounds and hides the water.
void bombsAway_GameExit(void) {
    HuAudSeqStop();
    bombsAway_SeaExit();
}

/* fire the next shells */
void bombsAway_ShellFire(void) {
    s32 type = 0;
    s16 oldest = -1;
    s16 target = -1;
    ShotPlan *plan;
    s32 i;
    f32 distance;
    f32 angle;
    f32 x;
    f32 z;

    for (i = 0; i < 8; i++) {
        if (bombsAway_Targets[i].age != 0) {
            bombsAway_Targets[i].age++;
            bombsAway_Targets[i].time--;
            if (oldest < bombsAway_Targets[i].age) {
                oldest = bombsAway_Targets[i].age;
                target = i;
            }
        }
    }
    bombsAway_NextTarget = target;
    plan = bombsAway_ShotPlans[bombsAway_PlanNo];
    if (bombsAway_PlanNo == 0) {
        bombsAway_PlanTimesSet();
        bombsAway_PlanShuffle(bombsAway_ShotPlans, 1, 7);
        bombsAway_PlanNo++;
    } else if (bombsAway_PlanTime < plan->length) {
        if (plan->index < plan->count && bombsAway_PlanTime >= plan->times[plan->index]) {
            type = plan->type;
            plan->index++;
        }
        bombsAway_PlanTime++;
    } else {
        bombsAway_PlanNo++;
        bombsAway_PlanTime = 0;
    }
    if (type != 0) {
        switch (type) {
            case 1:
                if (!(rand8() & 7)) {
                    distance = RANDOM(200);
                } else {
                    distance = RANDOM(100) + 550.0;
                }
                break;
            case 2:
                distance = RANDOM(200);
                break;
            default:
                distance = RANDOM(180);
                break;
        }
        angle = RANDOM(360);
        x = bombsAway_Island.pos.x + cosdf(angle) * distance;
        z = bombsAway_Island.pos.z + sindf(angle) * distance;
        bombsAway_AirshipFire(x, z, bombsAway_ShellSpeeds[type], type);
        for (i = 0; i < 8; i++) {
            if (bombsAway_Targets[i].age == 0) {
                bombsAway_Targets[i].age = 1;
                bombsAway_Targets[i].time = (bombsAway_ShellTimings + type)->time;
                bombsAway_Targets[i].x = x;
                bombsAway_Targets[i].z = z;
                if (oldest < bombsAway_Targets[i].age) {
                    oldest = bombsAway_Targets[i].age;
                    target = i;
                }
                break;
            }
        }
    }
    bombsAway_NextTarget = target;
}

/* choose the times of the shots in the first two plans */
void bombsAway_PlanTimesSet(void) {
    ShotPlan *plan;
    s32 i;

    plan = &bombsAway_MiddlePlan;
    plan->times[0] = 0;
    for (i = 1; i < 20; i++) {
        plan->times[i] = (rand8() % 30) + 30.0 + plan->times[i - 1];
        if (plan->times[i] >= 105.0) {
            break;
        }
        plan->count = i;
    }
    plan = &bombsAway_LastPlan;
    plan->times[0] = 0;
    for (i = 1; i < 20; i++) {
        plan->times[i] = (rand8() % 30) + 30.0 + plan->times[i - 1];
        if (plan->times[i] >= 105.0) {
            break;
        }
        plan->count = i;
    }
}

/* shuffle the plans from start to end - 1 */
void bombsAway_PlanShuffle(ShotPlan **plans, s32 start, s32 end) {
    s32 count;
    s32 a;
    s32 b;
    ShotPlan *temp;

    for (count = rand8() + 50; count > 0; count--) {
        a = rand8() % (end - start) + start;
        if (rand8() & 1) {
            b = a + 1;
        } else {
            b = a - 1;
        }
        if (b < start) {
            b = end - 1;
        } else if (b > end - 1) {
            b = start;
        }
        temp = plans[a];
        plans[a] = plans[b];
        plans[b] = temp;
    }
}

/* check which players are hit by a blast */
void bombsAway_BlastHitCheck(void) {
    s16 active[8];
    Vec pos;
    s16 count = 0;
    s32 i;
    s32 j;
    Bomber *bomber;
    omObjData *obj;
    Blast *blast;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 radius;
    f32 range;
    f32 height;
    f32 distance;
    f32 edge;

    for (i = 0; i < 8; i++) {
        if (bombsAway_Blasts[i].timer != 0) {
            bombsAway_Blasts[i].timer--;
            if (bombsAway_Blasts[i].timer != 0) {
                pos.x = bombsAway_Blasts[i].pos.x;
                pos.y = bombsAway_Blasts[i].pos.y;
                pos.z = bombsAway_Blasts[i].pos.z;
                bombsAway_IslandGroundGet(&pos, &pos);
                bombsAway_Blasts[i].pos.y = pos.y;
            }
            active[count] = i;
            count++;
        }
    }
    if (count == 0) {
        return;
    }
    for (i = 0; i < bombsAway_PlayerNum; i++) {
        bomber = &bombsAway_Bombers[i];
        if (bomber->flags & 2) {
            continue;
        }
        obj = bomber->obj;
        x = obj->trans.x;
        y = obj->trans.y + bomber->radius;
        z = obj->trans.z;
        for (j = 0; j < count; j++) {
            blast = &bombsAway_Blasts[active[j]];
            dx = x - blast->pos.x;
            dy = y - blast->pos.y;
            dz = z - blast->pos.z;
            radius = bomber->radius;
            height = blast->radius;
            range = radius + height;
            range = range * range;
            if (blast->isDome) {
                distance = dx * dx + dz * dz;
                if (height > 150.0) {
                    height = 150.0f;
                }
                if (distance < range && obj->trans.y < height + blast->pos.y) {
                    edge = distance - bomber->radius;
                    if (edge < 0.0) {
                        edge = 0.0f;
                    }
                    if (obj->trans.y < bombsAway_DomeHeightGet(blast->radius, height, edge) + blast->pos.y) {
                        break;
                    }
                }
            } else {
                distance = dx * dx + dy * dy + dz * dz;
                if (distance < range) {
                    break;
                }
            }
        }
        if (j < count) {
            bomber->flags |= 2;
            bomber->isBusy = 1;
            bomber->state = BOMBER_STATE_BLOWN;
            bomber->phase = 0;
        }
    }
}

/* height of an ellipse at a distance from its middle */
f32 bombsAway_DomeHeightGet(f32 radius, f32 height, f32 distance) {
    if (distance < 0.0) {
        distance = -distance;
    }
    if (radius < distance) {
        return 0.0f;
    }
    distance /= radius;
    distance = 1.0 - distance * distance;
    return sqrtf(distance) * height;
}

// Adds a blast; the loop has no break, so the blast takes every free place and not only the first one.
void bombsAway_BlastAdd(s16 timer, f32 x, f32 y, f32 z, f32 radius, s16 isDome) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (bombsAway_Blasts[i].timer == 0) {
            bombsAway_Blasts[i].timer = timer;
            bombsAway_Blasts[i].pos.x = x;
            bombsAway_Blasts[i].pos.y = y;
            bombsAway_Blasts[i].pos.z = z;
            bombsAway_Blasts[i].radius = radius;
            bombsAway_Blasts[i].isDome = isDome;
        }
    }
}

/* find the player that belongs to an object */
Bomber *bombsAway_BomberFind(omObjData *obj) {
    Bomber *bomber = bombsAway_Bombers;
    s32 i = 0;

    while (i < bombsAway_PlayerNum) {
        if (bomber->obj == obj) {
            break;
        }
        i++;
        bomber++;
    }
    return bomber;
}

// Starts a motion of a player.
void bombsAway_MotionSet(omObjData *obj, s32 motion) {
    s16 id = MgPlayerMotionGet(obj);
    Bomber *bomber = bombsAway_BomberFind(obj);
    u8 model;

    if (bomber->motionId[0] != id && bomber->motionId[1] != id) {
        if (bomber->motionSlot != 0) {
            bomber->motionId[1] = id;
        } else {
            bomber->motionId[0] = id;
        }
        bomber->motionSlot = 1 - bomber->motionSlot;
    }
    model = obj->model[0];
    if (MgPlayerMotionCheck(obj, (u8)motion) != 0) {
        HmfModelData[model].motionAttr |= 2;
    } else {
        HmfModelData[model].motionAttr &= ~2;
    }
    MgPlayerMotionSet(obj, (u8)motion);
}

/* free one motion that is not in use any more */
void bombsAway_MotionFree(omObjData *obj, u8 motionA, u8 motionB) {
    Bomber *bomber;
    s32 i;

    if (MgPlayerMotionCheck(obj, motionA) != 0 || MgPlayerMotionCheck(obj, motionB) != 0) {
        bomber = bombsAway_BomberFind(obj);
        for (i = 0; i < obj->mtncnt; i++) {
            if (obj->motion[i] == -1 || i == motionA || i == motionB || i == bomber->motionId[0] || i == bomber->motionId[1]) {
                continue;
            }
            Hu3DModelKill(obj->motion[i]);
            obj->motion[i] = -1;
            break;
        }
    }
}

// Makes the objects of the players.
void bombsAway_PlayerCreate(void) {
    MgPlayerObjs[MgPlayerNum++] = omAddObj(4, 9, 60, -1, bombsAway_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 9, 60, -1, bombsAway_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(6, 9, 60, -1, bombsAway_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(7, 9, 60, -1, bombsAway_Player4Init);
}

// Makes the first player.
void bombsAway_Player1Init(omObjData *obj) {
    bombsAway_PlayerInit(obj, 0);
}

// Makes the second player.
void bombsAway_Player2Init(omObjData *obj) {
    bombsAway_PlayerInit(obj, 1);
}

// Makes the third player.
void bombsAway_Player3Init(omObjData *obj) {
    bombsAway_PlayerInit(obj, 2);
}

// Makes the fourth player.
void bombsAway_Player4Init(omObjData *obj) {
    bombsAway_PlayerInit(obj, 3);
}

// Moves a player on the island.
void bombsAway_PlayerMain(omObjData *obj) {
    Vec pos;
    Vec move;
    Bomber *bomber = bombsAway_BomberFind(obj);
    MgPlayerData *data;
    s32 i;
    s32 spot;
    f32 shadowY;
    s16 shadow;

    if (!(bomber->flags & 0x80)) {
        bomber->flags |= 0x80;
        return;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    {
        MgObjWork *floor = MgFloorObjs[0]->data;

        if (bombsAway_IslandGroundGet(&pos, &move) != 0) {
            shadowY = move.y;
            floor->topY = shadowY;
            if (move.y > obj->trans.y) {
                obj->trans.y = move.y;
            }
        } else {
            shadowY = -200.0f;
            floor->topY = -200.0f;
        }
    }
    if (bomber->isBusy == 0) {
        data = obj->data;
        if ((gPlayers[data->playerNo].flags & PLAYER_IS_CPU) || bombsAway_Game.state != BOMBS_GAME_PLAY) {
            bombsAway_ComMain(obj);
        }
        MgPlayerMain(obj);
        move.x = bomber->move.x = obj->trans.x - pos.x;
        move.y = bomber->move.y = obj->trans.y - pos.y;
        move.z = bomber->move.z = obj->trans.z - pos.z;
        if (bombsAway_Game.state == BOMBS_GAME_PLAY) {
            move.y -= 30.0;
        }
    } else {
        bombsAway_PlayerStateMain(obj);
        move.x = bomber->move.x;
        move.y = bomber->move.y;
        move.z = bomber->move.z;
    }
    bomber->cpuUseSpot = 0;
    if (!(bomber->flags & 2)) {
        data = obj->data;
        if (!(data->actionFlags & 0x220) || (data->stateFlags & 0x80)) {
            bombsAway_IslandMoveHit(&pos, &move, &pos, 1);
            if (bombsAway_IslandGroundCheck(&pos) != 0) {
                obj->trans.x = pos.x;
                obj->trans.y = pos.y;
                obj->trans.z = pos.z;
                bombsAway_IslandLoadAdd(pos.x, pos.z, -1.0f);
                if (bomber->isBusy == 0 && bombsAway_Game.state == BOMBS_GAME_RESULT) {
                    bomber->isBusy = 1;
                    bomber->state = BOMBER_STATE_WIN;
                    spot = 0;
                    if (pos.z < bombsAway_Island.pos.z) {
                        spot = 1;
                    }
                    if (pos.x < bombsAway_Island.pos.x) {
                        spot |= 2;
                    }
                    spot++;
                    bombsAway_SpotFlags[spot] |= 1;
                } else if (bombsAway_Island.hitTime != 0 && bombsAway_Game.state == BOMBS_GAME_PLAY) {
                    bomber->isBusy = 1;
                    bomber->state = BOMBER_STATE_BURNED;
                    bomber->phase = 0;
                }
                if (bombsAway_HitRumbleTime == 1) {
                    omVibrate(bomber->player, 2, 3, 10);
                }
            } else {
                bomber->flags |= 2;
                bomber->isBusy = 1;
                bomber->state = BOMBER_STATE_FALL;
                bomber->phase = 0;
            }
        } else {
            bombsAway_IslandMoveHit(&pos, &move, &pos, 0);
            if (bombsAway_IslandGroundCheck(&pos) <= 0 && pos.y < 0.0) {
                bomber->flags |= 2;
                bomber->isBusy = 1;
                bomber->state = BOMBER_STATE_FALL;
                bomber->phase = 0;
            } else if (bombsAway_Game.state == BOMBS_GAME_RESULT && bombsAway_Game.frame >= 8) {
                if (!(bombsAway_Game.frame & 7)) {
                    for (i = 1; i < 5; i++) {
                        if (!(bombsAway_SpotFlags[i] & 1)) {
                            break;
                        }
                    }
                    bomber->cpuSpot = i;
                    bombsAway_SpotFlags[i] |= 2;
                }
                bomber->cpuUseSpot = 1;
            }
        }
    }
    shadow = obj->model[1];
    Hu3DModelPosSet(shadow, obj->trans.x, shadowY, obj->trans.z);
    Hu3DModelRotSet(shadow, bombsAway_Island.rot.x, bombsAway_Island.rot.y, bombsAway_Island.rot.z);
    if (bomber->flags & 2) {
        Hu3DModelAttrChange(shadow, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Makes a player.
void bombsAway_PlayerInit(omObjData *obj, s16 player) {
    f32 startX[4] = { -3.0f, -1.0f, 1.0f, 3.0f };
    s32 winMotions[2] = { 0x4E, 0x4F };
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; without it, 6 plain rewrites do not match either.
    // Mark accepted this one for the review.
    s32 unused[2];
    s32 dir;
    s32 file;
    s32 random;
    Bomber *bomber;
    MgPlayerData *data;

    bombsAway_PlayersLeft = ++bombsAway_PlayerNum;
    dir = CharFileNoTbl[gPlayers[player].character].motionDir;
    file = CharFileNoTbl[gPlayers[player].character].model[0];
    MgPhysicsInit();
    MgPlayerCreate(obj, dir, file, player, 0x2B9, 0x289);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 15.0f, 0.0f);
    MgObjSpriteModelAdd(obj, 2, 0x10, 0x289, 0);
    if (bombsAway_PlayerEffectModels[3] < 0) {
        obj->model[3] = bombsAway_PlayerEffectModels[3] = ModelRead3(7, 0x68D);
        obj->model[4] = bombsAway_PlayerEffectModels[4] = ModelRead3(8, 0x68D);
        obj->model[5] = bombsAway_PlayerEffectModels[5] = ModelRead3(10, 0x68D);
    } else {
        obj->model[3] = Hu3DModelLink(bombsAway_PlayerEffectModels[3]);
        obj->model[4] = Hu3DModelLink(bombsAway_PlayerEffectModels[4]);
        obj->model[5] = Hu3DModelLink(bombsAway_PlayerEffectModels[5]);
    }
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 2, 1, 0);
    MgPlayerMotionRegister(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegister(obj, 15, dir | 0xA, 1, 0);
    MgPlayerMotionRegister(obj, 16, dir | 0xE, 1, 0);
    MgPlayerMotionRegister(obj, 17, dir | 0xF, 0, 0);
    MgPlayerMotionRegister(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, 11, dir | 8, 1, 0);
    random = rand16() >> 15;
    MgPlayerMotionRegister(obj, 13, dir | winMotions[random], 1, 999);
    bombsAway_Voices[player].win = dir | winMotions[random];
    obj->func = bombsAway_PlayerMain;
    omSetTra(obj, startX[player] * 100.0, 160.0f, 700.0f);
    MgPlayerHitFlagSet(obj, 0, 2);
    data = obj->data;
    data->stateFlags = 0;
    data->padNo = gPlayers[player].port;
    Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    bomber = &bombsAway_Bombers[player];
    bomber->obj = obj;
    bomber->flags = 1;
    bomber->isBusy = 0;
    bomber->player = player;
    bomber->radius = 50.0f;
    bomber->unk44 = 12;
    bomber->seNo = -1;
}

/* computer player */
void bombsAway_ComMain(omObjData *obj) {
    Bomber *bomber = bombsAway_BomberFind(obj);
    s16 port = gPlayers[bomber->player].port;
    s16 difficulty = gPlayers[bomber->player].cpu_difficulty;
    s16 isEscaping = 0;
    f32 dx;
    f32 dz;
    f32 angle;
    f32 distance;

    if (bombsAway_Island.hitPower != 0.0) {
        isEscaping = 1;
    }
    if (bombsAway_Island.hitPower > 0.75) {
        if (!(bombsAway_Game.frame & 7)) {
            bomber->cpuTarget.x = RANDOM(200) + bombsAway_Island.pos.x;
            bomber->cpuTarget.z = RANDOM(200) + bombsAway_Island.pos.z;
        }
    } else if (bombsAway_NextTarget >= 0) {
        isEscaping = 1;
        dx = bombsAway_Island.pos.x - bombsAway_Targets[bombsAway_NextTarget].x;
        dz = bombsAway_Island.pos.z - bombsAway_Targets[bombsAway_NextTarget].z;
        if (bombsAway_Targets[bombsAway_NextTarget].time < 2) {
            if (RANDOM(100) < 18 - difficulty * 5) {
                bomber->cpuJump = 1;
            } else if (dx * dx + dz * dz < 160000.0) {
                if (RANDOM(100) < difficulty * 20 + 20) {
                    bomber->cpuJump = 1;
                }
            }
        }
        if (!((bombsAway_Targets[bombsAway_NextTarget].age + bomber->counter) & 0xF)) {
            angle = bombsAway_Atan2Deg(dx, dz);
            angle += RANDOM(120) - 60;
            if (angle >= 360.0f) {
                angle -= 360.0f;
            } else if (angle < 0.0f) {
                angle += 360.0f;
            }
            dx = bombsAway_Island.pos.x + 2.0 * cosdf(angle) * 100.0;
            dz = bombsAway_Island.pos.z + sindf(angle) * 1.5 * 100.0;
            angle = RANDOM(360);
            distance = RANDOM((s32)((2.5 - difficulty * 0.5) * 100.0)) + 30.0;
            bomber->cpuTarget.x = dx + cosdf(angle) * distance;
            bomber->cpuTarget.z = dz + sindf(angle) * distance * 0.8;
        }
    }
    if (bombsAway_Island.hitTime != 0) {
        if (RANDOM(100) < difficulty * 10 + 60) {
            bomber->cpuJump = 1;
        }
    }
    if (bomber->cpuUseSpot != 0) {
        isEscaping = 1;
        bomber->cpuTarget.x = bombsAway_Island.pos.x + bombsAway_ComSpots[bomber->cpuSpot][0];
        bomber->cpuTarget.z = bombsAway_Island.pos.z + bombsAway_ComSpots[bomber->cpuSpot][1];
    }
    if (isEscaping != 0) {
        dx = bombsAway_Island.pos.x - obj->trans.x;
        dz = bombsAway_Island.pos.z - obj->trans.z;
        if (sqrtf(dx * dx + dz * dz) >= 400.0) {
            bomber->cpuDirection = bombsAway_Atan2Deg(dx, -dz) + 90.0;
            bomber->cpuSpeed = 1.0f;
        } else {
            dx = bomber->cpuTarget.x - obj->trans.x;
            dz = bomber->cpuTarget.z - obj->trans.z;
            bomber->cpuDirection = bombsAway_Atan2Deg(dx, -dz) + 90.0;
            if (bomber->cpuDirection >= 360.0) {
                bomber->cpuDirection -= 360.0;
            }
            bomber->cpuSpeed = sqrtf(dx * dx + dz * dz) / 150.0;
            if (bomber->cpuSpeed < 0.2) {
                bomber->cpuSpeed = 0.0f;
            }
            if (bomber->cpuSpeed > 1.0) {
                bomber->cpuSpeed = 1.0f;
            }
        }
    } else {
        dx = bombsAway_Island.pos.x - obj->trans.x;
        dz = bombsAway_Island.pos.z - obj->trans.z;
        if (sqrtf(dx * dx + dz * dz) >= 400.0) {
            bomber->cpuDirection = bombsAway_Atan2Deg(dx, -dz) + 90.0;
            bomber->cpuSpeed = 1.0f;
        } else {
            bomber->cpuSpeed = 0.0f;
        }
    }
    HuPadBtn[port] &= START_BUTTON | L_TRIG | R_TRIG;
    HuPadBtnDown[port] &= START_BUTTON | L_TRIG | R_TRIG;
    if (bombsAway_Game.state == BOMBS_GAME_PLAY || bomber->cpuUseSpot != 0) {
        if (bomber->cpuJump != 0) {
            HuPadBtnDown[port] |= A_BUTTON;
        }
        HuPadBtn[port] = HuPadBtnDown[port];
        HuPadStkX[port] = HuPadStkXAccum[port] = sindf(bomber->cpuDirection) * bomber->cpuSpeed * 64.0f;
        HuPadStkY[port] = HuPadStkYAccum[port] = -cosdf(bomber->cpuDirection) * bomber->cpuSpeed * 64.0f;
    } else {
        HuPadStkX[port] = HuPadStkXAccum[port] = 0;
        HuPadStkY[port] = HuPadStkYAccum[port] = 0;
    }
    bomber->cpuJump = 0;
}

// A player who is burned, blown away, falls, is rescued or wins.
void bombsAway_PlayerStateMain(omObjData *obj) {
    Bomber *bomber = bombsAway_BomberFind(obj);
    f32 dir[3];
    Vec pos;
    Vec move;
    f32 spin[4][4];
    f32 turn[4][4];
    f32 angle;
    f32 speed;

    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    move.x = bomber->move.x;
    move.y = bomber->move.y;
    move.z = bomber->move.z;
    switch (bomber->state) {
        case BOMBER_STATE_NORMAL:
            bombsAway_MotionSet(obj, 0);
            if (bomber->seNo >= 0) {
                HuAudFXStop(bomber->seNo);
            }
            bomber->seNo = -1;
            break;
        case BOMBER_STATE_BURNED:
            if (bomber->phase == 0) {
                bomber->timer = 0;
                bomber->phase++;
                omVibrate(bomber->player, 20, 0, 20);
            }
            bombsAway_MotionSet(obj, 11);
            move.x = move.z = 0.0f;
            move.y = -20.0f;
            if (bomber->timer >= 16) {
                bomber->isBusy = 0;
                bomber->state = BOMBER_STATE_NORMAL;
                if (bomber->seNo >= 0) {
                    HuAudFXStop(bomber->seNo);
                }
                bomber->seNo = -1;
            }
            break;
        case BOMBER_STATE_FALL:
            angle = bombsAway_IslandAngleGet(&pos);
            dir[0] = cosdf(angle) * 5.5 * 100.0 + bombsAway_Island.pos.x - pos.x;
            dir[2] = sindf(angle) * 4.5 * 100.0 + bombsAway_Island.pos.z - pos.z;
            // the angle and the distance to the edge of the island; the game uses neither
            bombsAway_Atan2Deg(dir[0], dir[2]);
            sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);
            switch (bomber->phase) {
                case 0:
                    bomber->flags |= 8;
                    move.y = bomber->gravity = -5.0f;
                    move.x = move.z = 0.0f;
                    bombsAway_PlayersLeft--;
                    bomber->flags |= 2;
                    if (bomber->seNo >= 0) {
                        HuAudFXStop(bomber->seNo);
                    }
                    bomber->seNo = -1;
                    bomber->counter = 0;
                    bomber->timer = 0;
                    bomber->phase++;
                    break;
                case 1:
                    bombsAway_MotionSet(obj, 16);
                    if (bomber->counter == 0 && pos.y < 0.0) {
                        if (bomber->hasSplashed == 0) {
                            bombsAway_SoundPan(CharFXPlayPlayer(0x111, bomber->player), &pos);
                            bomber->hasSplashed = 1;
                        }
                        bombsAway_SplashAdd(pos.x, pos.y, pos.z, 0.75f);
                        bomber->flags |= 0x10;
                        if (bombsAway_IsCoaster != 0 && gPlayers[bomber->player].group == 0) {
                            bombsAway_IsHumanOut = 1;
                        }
                        bomber->counter++;
                    }
                    if (move.y > -50.0) {
                        move.y += bomber->gravity;
                    }
                    angle = (f32)bomber->timer / 15.0;
                    if (angle > 1.0) {
                        angle = 1.0f;
                    }
                    move.x = dir[0] * 0.1 * angle;
                    move.z = dir[2] * 0.1 * angle;
                    if (pos.y < -100.0) {
                        bomber->phase++;
                    }
                    break;
                case 2:
                    bombsAway_MotionSet(obj, 16);
                    if (pos.y + move.y > -50.0) {
                        pos.y = -50.0f;
                        move.y = 0.0f;
                        bomber->phase++;
                        bombsAway_RescueAdd(obj);
                    } else {
                        move.y -= bomber->gravity;
                    }
                    angle = (f32)bomber->timer / 15.0;
                    if (angle > 1.0) {
                        angle = 1.0f;
                    }
                    move.x = dir[0] * 0.1 * angle;
                    move.z = dir[2] * 0.1 * angle;
                    break;
                case 3:
                case 4:
                    move.x = dir[0] * 0.1;
                    move.z = dir[2] * 0.1;
                    move.y = 0.0f;
                    pos.y = -50.0f;
                    if (bomber->phase == 4) {
                        move.x = move.z = move.y;
                        bomber->state = BOMBER_STATE_RESCUED;
                        bombsAway_MotionSet(obj, 15);
                        guMtxIdentF(HmfModelData[obj->model[0]].mtx);
                        bomber->phase = 0;
                    }
                    break;
            }
            pos.x += move.x;
            pos.y += move.y;
            pos.z += move.z;
            if (bomber->phase >= 3) {
                bombsAway_MotionFree(obj, 15, 16);
            }
            break;
        case BOMBER_STATE_RESCUED:
            if (bomber->phase != 0) {
                HmfModelData[obj->model[0]].motionAttr |= 1;
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            bombsAway_MotionFree(obj, 15, 16);
            break;
        case BOMBER_STATE_WIN:
            if (bomber->seNo >= 0) {
                HuAudFXStop(bomber->seNo);
            }
            bomber->seNo = -1;
            bombsAway_IslandGroundGet(&obj->trans, &obj->trans);
            obj->rot.y = 0.0f;
            guMtxIdentF(HmfModelData[obj->model[0]].mtx);
            move.x = move.y = move.z = 0.0f;
            HmfModelData[obj->model[1]].pos.y = obj->trans.y;
            if (bombsAway_Game.state != BOMBS_GAME_EXIT) {
                bombsAway_MotionSet(obj, 0);
            } else {
                if (bombsAway_IsCoaster == 0) {
                    bombsAway_MotionSet(obj, 13);
                } else {
                    bombsAway_MotionSet(obj, 0);
                }
                bomber->unk44 = 0;
            }
            break;
        case BOMBER_STATE_BLOWN:
            if (bomber->phase == 0) {
                bomber->flags |= 2;
                bombsAway_MotionSet(obj, 11);
                if (bomber->seNo >= 0) {
                    HuAudFXStop(bomber->seNo);
                }
                bomber->seNo = -1;
                angle = bombsAway_IslandAngleGet(&pos);
                speed = (600.0 - bombsAway_IslandDistGet(&pos)) / 30.0;
                move.x = cosdf(angle) * speed;
                move.y = 60.0f;
                move.z = sindf(angle) * speed;
                bomber->gravity = -4.0f;
                bomber->counter = angle;
                bomber->phase++;
                bomber->timer = 0;
                bombsAway_SoundPan(CharFXPlayPlayer(0x111, bomber->player), &pos);
                bomber->hasSplashed = 1;
                omVibrate(bomber->player, 30, 0, 30);
                if (bombsAway_BlownSoundWait == 0) {
                    HuAudFXPlayPlayerChecked(0x290, bomber->player);
                    bombsAway_BlownSoundWait = 10;
                }
            }
            move.y += bomber->gravity;
            pos.x += move.x;
            pos.y += move.y;
            pos.z += move.z;
            if (bomber->timer >= 7) {
                bomber->timer -= 6;
            }
            HuMtxIdentF(spin);
            HuMtxRotAxisF(spin, bomber->timer * 60.0f, 0.0f, 1.0f, 0.0f);
            spin[3][3] = 1.0f;
            bombsAway_DirToAngles(&move.x, dir);
            HuMtxIdentF(turn);
            HuMtxRotXYZF(turn, dir[0] + 90.0f, dir[1], dir[2]);
            turn[3][3] = 1.0f;
            HuMtxCatF(spin, turn, turn);
            bombsAway_MtxToRot(turn, dir);
            obj->rot.x = dir[0];
            obj->rot.y = dir[1];
            obj->rot.z = dir[2];
            if (move.y < 0.0 && pos.y < -50.0) {
                bomber->state = BOMBER_STATE_FALL;
                bomber->phase = 0;
                obj->rot.x = obj->rot.z = 0.0f;
            }
            break;
    }
    bomber->step.x = pos.x - obj->trans.x;
    bomber->step.y = pos.y - obj->trans.y;
    bomber->step.z = pos.z - obj->trans.z;
    bomber->move.x = move.x;
    bomber->move.y = move.y;
    bomber->move.z = move.z;
    obj->trans.x = pos.x;
    obj->trans.y = pos.y;
    obj->trans.z = pos.z;
    bomber->timer++;
    MgPlayerMotionUpdate(obj);
    MgPlayerSquashUpdate(obj);
}

// Makes the island.
void bombsAway_IslandInit(omObjData *obj) {
    Island *island = &bombsAway_Island;
    MgObjWork *work;

    obj->func = bombsAway_IslandMain;
    obj->model[0] = ModelRead(0x3B0002, 0x99);
    island->pos.x = obj->trans.x = 0.0f;
    island->pos.y = obj->trans.y = -20.0f;
    island->pos.z = obj->trans.z = 670.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    island->height = 160.0f;
    island->slide = 0.8f;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    MgObjBoxSet(obj, 0.0f, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
}

// Lets the island float and tilt.
void bombsAway_IslandMain(omObjData *obj) {
    Island *island = &bombsAway_Island;
    f32 mtx[4][4];
    f32 a[3];
    f32 b[3];
    f32 c[3];
    f32 local[3];
    f32 x;
    f32 z;
    f32 value;
    f32 angle;
    s32 i;
    s32 j;

    if (bombsAway_Game.state == BOMBS_GAME_INTRO && bombsAway_Game.frame > 60) {
        if (island->pos.z > 70.0) {
            island->pos.z = obj->trans.z = island->pos.z - 10.0;
        }
    }
    if (island->loadCount != 0) {
        x = z = 0.0f;
        for (i = 0; i < island->loadCount; i++) {
            // height of the island below the load; the game adds plane.z here, where a product is needed
            bombsAway_MtxVecApply(island->inverse, island->loads[i].x, -(island->plane.x * island->loads[i].x + island->plane.z + island->loads[i].z - island->plane.distance) / island->plane.y, island->loads[i].z, local);
            value = island->loads[i].weight / 4.0;
            x += value * local[0];
            z += value * local[2];
        }
        value = bombsAway_Atan2Deg(x, z) + 90.0;
        WRAP_ANGLE(value);
        value -= island->loadDirection;
        if (value >= 0.0f) {
            if (value > 180.0) {
                value -= 360.0;
            }
        } else if (value < -180.0) {
            value += 360.0;
        }
        value = island->loadDirection + value * 0.2;
        if (value >= 360.0) {
            value -= 360.0;
        } else if (value < 0.0) {
            value += 360.0;
        }
        island->loadDirection = value;
        value = sqrtf(x * x + z * z) / 300.0;
        if (value > 1.0) {
            value = 1.0f;
        } else if (value < -1.0) {
            value = -1.0f;
        }
        island->loadPower += (value - island->loadPower) * 0.2;
        island->loadCount = 0;
    } else {
        island->loadPower -= island->loadPower * 0.1;
    }
    if (island->hitSign > 0.0f) {
        island->hitDirection += 6.0;
        WRAP_ANGLE(island->hitDirection);
    }
    island->hitAngle += 5.0;
    WRAP_ANGLE(island->hitAngle);
    if (island->hitPower > 1.0) {
        island->hitPower -= 0.02;
        if (island->hitPower < 0.0) {
            island->hitPower = 0.0f;
        }
    } else if (island->hitPower > 0.0) {
        island->hitPower -= 0.01;
        if (island->hitPower < 0.0) {
            island->hitPower = 0.0f;
        }
    }
    island->shake -= 0.02;
    if (island->shake < 0.0) {
        island->shake = 0.0f;
    }
    if (island->hitTime != 0) {
        island->hitTime--;
    }
    island->floatAngle += 2.0;
    WRAP_ANGLE(island->floatAngle);
    island->pos.y = sindf(island->floatAngle) * 20.0 + -20.0;
    obj->trans.y = island->pos.y + ((f32)(bombsAway_Game.frame & 1) - 0.5) * 0.2 * 100.0 * island->shake;
    island->swayDirection += 2.0;
    if (island->swayDirection >= 360.0) {
        island->swayDirection -= 360.0;
    }
    island->swayAngle += 1.0;
    if (island->swayAngle >= 360.0) {
        island->swayAngle -= 360.0;
    }
    angle = sindf(island->swayAngle) * 2.0;
    HuMtxRotAxisF(island->mtx, angle, cosdf(island->swayDirection), 0.0f, sindf(island->swayDirection));
    island->mtx[3][3] = 1.0f;
    angle = island->loadPower * 8.0;
    HuMtxRotAxisF(mtx, angle, cosdf(island->loadDirection), 0.0f, sindf(island->loadDirection));
    mtx[3][3] = 1.0f;
    HuMtxCatF(mtx, island->mtx, island->mtx);
    angle = sindf(island->hitAngle) * 20.0;
    HuMtxRotAxisF(mtx, angle * island->hitPower, cosdf(island->hitDirection), 0.0f, sindf(island->hitDirection));
    mtx[3][3] = 1.0f;
    HuMtxCatF(mtx, island->mtx, mtx);
    HuMtxTransF(island->mtx, obj->trans.x, obj->trans.y, obj->trans.z);
    HuMtxCatF(mtx, island->mtx, island->mtx);
    bombsAway_MtxToRot(island->mtx, a);
    obj->rot.x = island->rot.x = a[0];
    obj->rot.y = island->rot.y = a[1];
    obj->rot.z = island->rot.z = a[2];
    for (j = 0; j < 4; j++) {
        island->oldInverse[j][0] = island->inverse[j][0];
        island->oldInverse[j][1] = island->inverse[j][1];
        island->oldInverse[j][2] = island->inverse[j][2];
        island->oldInverse[j][3] = island->inverse[j][3];
    }
    HuMtxTransF(mtx, -obj->trans.x, -obj->trans.y, -obj->trans.z);
    Hu3DMtxInverse33(island->mtx, island->inverse);
    HuMtxCatF(mtx, island->inverse, island->inverse);
    bombsAway_MtxVecApply(island->mtx, 0.0f, island->height, 0.0f, a);
    bombsAway_MtxVecApply(island->mtx, 1.0f, island->height, 0.0f, b);
    bombsAway_MtxVecApply(island->mtx, 0.0f, island->height, 1.0f, c);
    for (j = 0; j < 3; j++) {
        b[j] -= a[j];
        c[j] = a[j] - c[j];
    }
    island->plane.x = b[1] * c[2] - b[2] * c[1];
    island->plane.y = b[2] * c[0] - b[0] * c[2];
    island->plane.z = b[0] * c[1] - b[1] * c[0];
    island->plane.distance = a[0] * island->plane.x + a[1] * island->plane.y + a[2] * island->plane.z;
    value = sqrtf(island->plane.x * island->plane.x + island->plane.y * island->plane.y + island->plane.z * island->plane.z);
    island->normalScale = 1.0 / value;
    island->unitNormal.x = island->plane.x * island->normalScale;
    island->unitNormal.y = island->plane.y * island->normalScale;
    island->unitNormal.z = island->plane.z * island->normalScale;
}

// Direction of a place seen from the island.
f32 bombsAway_IslandAngleGet(Vec *pos) {
    return bombsAway_Atan2Deg(pos->x - bombsAway_Island.pos.x, pos->z - bombsAway_Island.pos.z);
}

// Distance of a place from the island.
f32 bombsAway_IslandDistGet(Vec *pos) {
    f32 dx = pos->x - bombsAway_Island.pos.x;
    f32 dz = pos->z - bombsAway_Island.pos.z;

    return sqrtf(dx * dx + dz * dz);
}

// Moves a point that is below the ground up to the ground.
s32 bombsAway_IslandPushUp(Vec *pos, Vec *out) {
    s32 result;
    Island *island = &bombsAway_Island;
    f32 distance = pos->x * island->plane.x + pos->y * island->plane.y + pos->z * island->plane.z - island->plane.distance;

    if (!(distance <= 0.0)) {
        result = 0;
    } else {
        distance *= island->normalScale;
        out->x = pos->x - distance * island->unitNormal.x;
        out->y = pos->y - distance * island->unitNormal.y;
        out->z = pos->z - distance * island->unitNormal.z;
        result = 1;
    }
    return result;
}

// Whether a point is within the edge of the island.
s32 bombsAway_IslandInsideCheck(Vec *pos) {
    f32 local[3];

    bombsAway_MtxVecApply(bombsAway_Island.inverse, pos->x, pos->y, pos->z, local);
    return local[0] * local[0] + local[2] * 1.35 * local[2] * 1.35 <= 230400.0;
}

// Place and tilt of the ground below a point.
s32 bombsAway_IslandPointGet(Vec *pos, IslandPoint *point) {
    s32 result;

    if (bombsAway_IslandGroundGet(pos, &point->pos) == 0) {
        point->rot.x = point->rot.y = point->rot.z = 0.0f;
        result = 0;
    } else {
        point->rot.x = bombsAway_Island.rot.x;
        point->rot.y = bombsAway_Island.rot.y;
        point->rot.z = bombsAway_Island.rot.z;
        result = 1;
    }
    return result;
}

// Whether a point is not far below the ground of the island.
s32 bombsAway_IslandGroundCheck(Vec *pos) {
    Vec point;
    f32 height;

    height = (pos->x * bombsAway_Island.plane.x + pos->y * bombsAway_Island.plane.y + pos->z * bombsAway_Island.plane.z - bombsAway_Island.plane.distance) / -bombsAway_Island.plane.y;
    point.x = pos->x;
    point.y = height + pos->y;
    point.z = pos->z;
    if (height >= 50.0) {
        return 0;
    }
    return bombsAway_IslandInsideCheck(&point);
}

// Point on the island below or above a point.
s32 bombsAway_IslandGroundGet(Vec *pos, Vec *out) {
    Vec point;
    f32 height;

    height = (pos->x * bombsAway_Island.plane.x + pos->y * bombsAway_Island.plane.y + pos->z * bombsAway_Island.plane.z - bombsAway_Island.plane.distance) / -bombsAway_Island.plane.y;

    point.x = pos->x;
    point.y = height + pos->y;
    point.z = pos->z;
    if (bombsAway_IslandInsideCheck(&point) != 0 && height < 50.0) {
        out->x = point.x;
        out->y = point.y;
        out->z = point.z;
        return height >= 0.0f ? 1 : -1;
    }
    return 0;
}

// Moves a point and stops it at the ground of the island.
s32 bombsAway_IslandMoveHit(Vec *pos, Vec *move, Vec *out, s16 onIsland) {
    Island *island = &bombsAway_Island;
    Vec point;
    Vec local;
    Vec start;
    f32 speed;
    f32 time;
    s32 result = 0;

    if (onIsland != 0) {
        bombsAway_MtxVecApply(island->oldInverse, pos->x, pos->y, pos->z, &local.x);
        bombsAway_MtxVecApply(island->mtx, local.x, local.y, local.z, &start.x);
        if (move->x == 0.0f && move->y == 0.0f && move->z == 0.0f) {
            out->x = start.x;
            out->y = start.y;
            out->z = start.z;
            return 1;
        }
        result = 1;
    } else {
        if (move->x == 0.0f && move->y == 0.0f && move->z == 0.0f) {
            return 0;
        }
        start.x = pos->x;
        start.y = pos->y;
        start.z = pos->z;
    }
    time = -(start.x * island->plane.x + start.y * island->plane.y + start.z * island->plane.z - island->plane.distance);
    speed = move->x * island->plane.x + move->y * island->plane.y + move->z * island->plane.z;
    time /= speed;
    if (speed < 0.0 && !(time > 1.0)) {
        result = 1;
    } else {
        time = 1.0f;
    }
    point.x = time * move->x + start.x;
    point.y = time * move->y + start.y;
    point.z = time * move->z + start.z;
    if (bombsAway_IslandGroundCheck(&point) == 0) {
        out->x = start.x + move->x;
        out->y = start.y + move->y;
        out->z = start.z + move->z;
        result = 0;
        if (onIsland == 0) {
            if (out->y < -50.0) {
                out->y = -50.0f;
                result = -1;
            }
        } else {
            result = -1;
        }
    } else {
        if (result != 0) {
            start.x += move->x;
            start.y += move->y;
            start.z += move->z;
            if (bombsAway_IslandPushUp(&start, &local) != 0) {
                point.x = (local.x - point.x) * island->slide + point.x;
                point.y = (local.y - point.y) * island->slide + point.y;
                point.z = (local.z - point.z) * island->slide + point.z;
            }
        }
        out->x = point.x;
        out->y = point.y;
        out->z = point.z;
    }
    return result;
}

// Finds where a shell meets the island or the water.
s32 bombsAway_ShellMoveHit(Vec *pos, Vec *move, Vec *out) {
    Island *island = &bombsAway_Island;
    Vec point;
    Vec start;
    f32 speed;
    f32 time;
    s32 isHit;
    s32 result;

    if (move->y >= 0.0) {
        result = 0;
    } else {
        start.x = pos->x - move->x;
        start.y = pos->y - move->y;
        start.z = pos->z - move->z;
        time = -(start.x * island->plane.x + start.y * island->plane.y + start.z * island->plane.z - island->plane.distance);
        speed = move->x * island->plane.x + move->y * island->plane.y + move->z * island->plane.z;
        time /= speed;
        if (speed < 0.0) {
            isHit = 1;
            if (time > 1.0) {
                isHit = 0;
            }
        } else {
            isHit = 0;
        }
        if (isHit) {
            point.x = time * move->x + start.x;
            point.y = time * move->y + start.y;
            point.z = time * move->z + start.z;
            if (bombsAway_IslandInsideCheck(&point) != 0) {
                out->x = point.x;
                out->y = point.y;
                out->z = point.z;
                return 1;
            }
        }
        if (!(pos->y <= 0.0)) {
            result = 0;
        } else {
            time = -(start.y - 0.0) / move->y;
            out->x = time * move->x + start.x;
            out->y = time * move->y + start.y;
            out->z = time * move->z + start.z;
            result = -1;
        }
    }
    return result;
}

// Adds the weight of a player to the island.
void bombsAway_IslandLoadAdd(f32 x, f32 z, f32 weight) {
    Island *island = &bombsAway_Island;
    s32 no;

    if (island->loadCount < 8) {
        no = island->loadCount++;
        island->loads[no].x = x;
        island->loads[no].weight = weight;
        island->loads[no].z = z;
    }
}

// A shell makes the island shake.
void bombsAway_IslandHit(f32 x, f32 z, f32 power) {
    Island *island;

    if (bombsAway_Game.state == BOMBS_GAME_PLAY) {
        island = &bombsAway_Island;
        if (bombsAway_NextTarget >= 0) {
            bombsAway_Targets[bombsAway_NextTarget].age = 0;
        }
        island->hitDirection = bombsAway_Atan2Deg(x, z) + 90.0;
        WRAP_ANGLE(island->hitDirection);
        if (power >= 0.0) {
            island->floatAngle = 270.0f;
            island->hitAngle = 180.0f;
            island->shake = island->hitSign = 1.0f;
            island->hitTime = 5;
        } else {
            island->floatAngle = 0.0f;
            island->hitAngle = 0.0f;
            power = -power;
            island->hitSign = -1.0f;
            island->shake = 0.0f;
            island->hitTime = 0;
            bombsAway_HitRumbleTime = 2;
        }
        if (power > 2.0) {
            power = 2.0f;
        }
        island->hitPower = power;
    }
}

// Loads the shapes of the ones who rescue the players.
void bombsAway_RescuerModelsLoad(void) {
    u16 files[7] = { 6, 7, 8, 9, 10, 11, 0xFFFF };
    s32 dir = 0x3B0000;
    s32 i;

    for (i = 0; files[i] != 0xFFFF; i++) {
        bombsAway_RescuerModels[i] = ModelRead(dir | files[i], 0x9D);
    }
    for (i = 0; i < 4; i++) {
        bombsAway_RescueObjs[0][i] = NULL;
        bombsAway_RescueObjs[1][i] = NULL;
    }
}

// A player waits for the rescue.
void bombsAway_RescueAdd(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (bombsAway_RescueObjs[0][i] == NULL) {
            break;
        }
    }
    if (i < 4) {
        bombsAway_RescueObjs[0][i] = obj;
    }
}

// Gives the next player who waits.
s16 bombsAway_RescueGet(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if ((u32)bombsAway_RescueObjs[0][i] >= 2) {
            break;
        }
    }
    if (i < 4) {
        bombsAway_RescueObjs[1][i] = bombsAway_RescueObjs[0][i];
        bombsAway_RescueObjs[0][i] = (omObjData *)1;
        return i;
    }
    return -1;
}

// A player has been rescued.
void bombsAway_RescueEnd(s16 no) {
    bombsAway_RescueObjs[0][no] = bombsAway_RescueObjs[1][no] = NULL;
}

// Makes the first rescuer.
void bombsAway_Rescuer1Init(omObjData *obj) {
    bombsAway_RescuerInit(obj, 0);
}

// Makes the second rescuer.
void bombsAway_Rescuer2Init(omObjData *obj) {
    bombsAway_RescuerInit(obj, 1);
}

// Makes a rescuer.
void bombsAway_RescuerInit(omObjData *obj, s32 side) {
    obj->func = bombsAway_RescuerMain;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->model[0] = ModelRead(0x3B0006, 0x99);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->trans.x = obj->trans.z = 0.0f;
    obj->trans.y = -80.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.8f;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->work[0] = 0;
    obj->work[3] = side;
}

// A rescuer swims to a player and takes it away.
void bombsAway_RescuerMain(omObjData *obj) {
    f32 hold[2][4] = { { -50.0f, -20.0f, 1000.0f, -90.0f }, { 50.0f, -50.0f, -1000.0f, 90.0f } };
    f32 start[8] = { -800.0f, 300.0f, 800.0f, 300.0f, -200.0f, 400.0f, 200.0f, 400.0f };
    s16 isActive = 1;
    omObjData *person;
    Bomber *bomber;
    f32 dx;
    f32 dz;
    f32 angle;
    f32 rate;
    f32 distance;
    s16 no;
    s32 side;
    s32 place;
    s16 modelA;
    s16 modelB;

    if (omPauseChk() + omAllPauseF != 0) {
        isActive = obj->work[0] != 0;
    } else {
        switch (obj->work[0]) {
            case 0:
                no = bombsAway_RescueGet();
                if (no >= 0) {
                    obj->work[0]++;
                    obj->work[1] = no;
                    person = bombsAway_RescueObjs[1][no];
                    obj->work[3] = person->trans.x >= 0.0;
                } else {
                    isActive = 0;
                }
                place = obj->work[3];
                obj->trans.x = start[place * 2];
                obj->trans.z = start[place * 2 + 1];
                break;
            case 1:
                person = bombsAway_RescueObjs[1][obj->work[1]];
                bomber = bombsAway_BomberFind(person);
                dx = person->trans.x - obj->trans.x;
                dz = person->trans.z - obj->trans.z;
                angle = bombsAway_Atan2Deg(dx, dz);
                rate = sindf((f32)obj->work[2] / 256.0 * 360.0) * 0.5 + 0.5;
                obj->trans.x += cosdf(angle) * (rate * 0.1 + 0.05) * 100.0;
                obj->trans.z += sindf(angle) * (rate * 0.1 + 0.05) * 100.0;
                distance = sqrtf(dx * dx + dz * dz);
                if (distance < 50.0) {
                    bomber->phase = 4;
                    if (person->trans.x > 0.0) {
                        obj->work[0] = 2;
                    } else {
                        obj->work[0] = 3;
                    }
                }
                break;
            case 2:
            case 3:
                person = bombsAway_RescueObjs[1][obj->work[1]];
                bomber = bombsAway_BomberFind(person);
                side = obj->work[0] - 2;
                no = side * 4;
                rate = sindf((f32)obj->work[2] / 256.0 * 360.0) * 0.5 + 0.5;
                dx = hold[side][2] - obj->trans.x;
                dz = 200.0 - obj->trans.z;
                angle = bombsAway_Atan2Deg(dx, dz);
                obj->trans.x += cosdf(angle) * (rate * 0.1 + 0.05) * 100.0;
                obj->trans.z += sindf(angle) * (rate * 0.1 + 0.05) * 100.0;
                distance = sqrtf(dx * dx + dz * dz);
                if (distance < 50.0) {
                    obj->work[0] = 0;
                    bomber->phase++;
                    bombsAway_RescueEnd(obj->work[1]);
                }
                person->trans.x += (obj->trans.x + hold[0][no] - person->trans.x) * 0.2;
                person->trans.y += (obj->trans.y + hold[0][no + 1] - person->trans.y) * 0.2;
                person->trans.z += (obj->trans.z - person->trans.z) * 0.2;
                person->rot.y = hold[0][no + 3];
                break;
        }
        obj->work[2] += 8;
    }
    if (isActive != 0) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        modelA = bombsAway_RescuerModels[bombsAway_RescuerModelNos[obj->work[0]][0]];
        modelB = bombsAway_RescuerModels[bombsAway_RescuerModelNos[obj->work[0]][1]];
        bombsAway_ModelMorph(obj->model[0], modelA, modelB, sindf((f32)obj->work[2] / 256.0 * 360.0) * 0.5 + 0.5);
    } else {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Stars that turn around the head of a burned player.
void bombsAway_StarMain(void) {
    Vec pos;
    SpinStar *star;
    omObjData *obj;
    s32 no;
    s32 angle;
    s32 i;
    s32 j;

    bombsAway_StarSoundPlayer = -1;
    for (i = 0; i < 4; i++) {
        no = i * 3;
        star = &bombsAway_SpinStars[no];
        if (bombsAway_Bombers[i].state == BOMBER_STATE_BURNED) {
            obj = bombsAway_Bombers[i].obj;
            for (j = 0; j < 3; j++, no++, star++) {
                SprAttrReset(bombsAway_StarSprite, no, HUSPR_ATTR_DISPOFF);
                angle = (star->angle + j * 10) & 0x1F;
                pos.x = obj->trans.x + cosdf(angle * 360 / 32) * 100.0 * 0.5;
                pos.z = obj->trans.z + sindf(angle * 360 / 32) * 100.0 * 0.5;
                pos.y = obj->trans.y + 160.0 + sindf((angle & 0xF) * 24) * 100.0 * 0.2;
                SprPos3DSet(bombsAway_StarSprite, no, 0, pos.x, pos.y, pos.z);
                SprBankSet(bombsAway_StarSprite, no, 0);
                star->angle++;
            }
            bombsAway_StarSoundPlayer = i;
        } else {
            for (; no < (i + 1) * 3; no++) {
                SprAttrSet(bombsAway_StarSprite, no, HUSPR_ATTR_DISPOFF);
            }
        }
    }
    if (bombsAway_StarSound < 0) {
        if (bombsAway_StarSoundPlayer >= 0) {
            bombsAway_StarSound = HuAudFXPlayPlayerChecked(0xA7, bombsAway_StarSoundPlayer);
        }
    } else if (bombsAway_StarSoundPlayer < 0) {
        HuAudFXStop(bombsAway_StarSound);
        bombsAway_StarSound = -1;
    }
    if (bombsAway_BlownSoundWait != 0) {
        bombsAway_BlownSoundWait--;
    }
}
