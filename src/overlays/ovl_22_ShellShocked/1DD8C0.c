/*
 * Shell Shocked: the tanks, the shells and the stage.
 * A tank drives, slides sideways while Z is held, shoots straight or in a high curve, and explodes when its life is
 * used up. Shells explode at walls, tanks and other shells. The sound of the engines is here too.
 */
#include "common.h"
#include "overlays/ovl_22.h"
#include "engine/input.h"
#include "game/sprite.h"
#include "game/esprite.h"
#include "game/audio.h"
#include "math.h"
#include "libfuncs.h"

/* names of the parts of a tank model */
typedef struct TankParts {
    /* 0x00 */ char *head;
    /* 0x04 */ char *driver;
    /* 0x08 */ char *body;
    /* 0x0C */ char *unk0C[2];
    /* 0x14 */ char *barrel;
    /* 0x18 */ char *shadow;
    /* 0x1C */ char *shellShadow;
    /* 0x20 */ char *unk20;
} TankParts; // sizeof 0x24

extern s32 shellShocked_TankFiles[];
extern TankParts shellShocked_TankNodes[];
extern s32 shellShocked_ShellFiles[];
extern TankStart shellShocked_Starts[];
extern TankStart shellShocked_StartTeam;
extern TankStage shellShocked_Stages[];
extern TankStage shellShocked_StageTeam;
extern Vec shellShocked_LifePos[];
extern TankStart *shellShocked_Start;

void shellShocked_MainWait(omObjData *object);
void shellShocked_EngineSoundStop(s32 no);
void shellShocked_TankUpdate(s32 no);
void shellShocked_TankPlace(omObjData *obj);
void shellShocked_TankMain(omObjData *obj);
void shellShocked_TankPlayerMain(s32 no, Tank *tank);
s32 shellShocked_TankDriveMain(s32 no, s16 x, s16 y);
s32 shellShocked_TankSlideMain(s32 no, s16 x, s16 y);
s32 shellShocked_TankDrive(s32 no, s16 x, s16 y);
s32 shellShocked_TankSlide(s32 no, s16 x, s16 y);
void shellShocked_TankUnused(s32 no, Tank *tank);
void shellShocked_TankExplode(s32 no);
void shellShocked_TankExplodeEnd(s32 no);
void shellShocked_ShellShoot(s32 no, s32 type);
void shellShocked_ShellMain(s32 no);
s32 shellShocked_ShellHitCheck(s32 no, TankShell *shell);
s32 shellShocked_ShellCrossCheck(void);
f32 shellShocked_ShellHighRangeGet(void);
void shellShocked_TankLifeSet(s32 no, s32 life);
s32 shellShocked_TankDamage(s32 no, s32 attacker);
void shellShocked_EngineSoundOff(s32 no);
void shellShocked_EngineSoundPlay(s32 no, s32 pitch);
void shellShocked_SoundTankExplode(s32 no);
void shellShocked_SoundPlayerCry(s32 no);
void shellShocked_SoundFire(s32 no);
void shellShocked_SoundAim(s32 no);
void shellShocked_SoundShellBurst(void);
s32 shellShocked_MtxTurnTo(Vec *a, Vec *b, f32 (*mtx)[4]);
f32 shellShocked_VecProject(Vec *a, Vec *b, Vec *out);
f32 shellShocked_DistSquareGet(Vec *a, Vec *b);

// Lets the object that loaded the tanks wait.
void shellShocked_TankLoadEnd(omObjData *obj) {
    obj->func = shellShocked_MainWait;
}

/* loads the field, the tanks and the shells */
void shellShocked_StageLoad(omObjData *obj) {
    s32 stage;
    s32 character;
    s32 i;
    s32 j;
    s32 modelNo;

    obj->func = shellShocked_MainWait;
    stage = mgVariantNo;
    if (stage >= 3) {
        stage = 2;
    }
    if (shellShocked_TeamGameCheck()) {
        stage = 2;
        shellShocked_StageNo = stage;
        shellShocked_Stage = &shellShocked_StageTeam;
        shellShocked_Start = &shellShocked_StartTeam;
    } else {
        shellShocked_StageNo = stage;
        shellShocked_Stage = &shellShocked_Stages[stage];
        shellShocked_Start = &shellShocked_Starts[stage];
    }
    obj->model[0] = ModelRead3(0x320000, 0x209);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 2.0f, 1.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[0], 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelCameraSet(obj->model[0], 15);
    for (i = 0; i < TANK_MAX; i++) {
        modelNo = i + 1;
        character = shellShocked_CharacterGet(i);
        obj->model[modelNo] = ModelRead3(shellShocked_TankFiles[character], 0x299);
        Hu3DModelPosSet(obj->model[modelNo], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(obj->model[modelNo], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[modelNo], 1.0f, 1.0f, 1.0f);
        Hu3DModelTaskModeSet(obj->model[modelNo], 0x800);
        Hu3DModelAttrChange(obj->model[modelNo], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelCameraSet(obj->model[modelNo], 15);
        Hu3DMotionSpeedSet(obj->model[modelNo], 0.0f);
        shellShocked_Tanks[i].head = Hu3DModelObjGroupGet(obj->model[modelNo], shellShocked_TankNodes[character].head);
        shellShocked_Tanks[i].body = Hu3DModelObjGroupGet(obj->model[modelNo], shellShocked_TankNodes[character].body);
        shellShocked_Tanks[i].barrel = Hu3DModelObjGroupGet(obj->model[modelNo], shellShocked_TankNodes[character].barrel);
        shellShocked_Tanks[i].driver = Hu3DModelObjGroupGet(obj->model[modelNo], shellShocked_TankNodes[character].driver);
        shellShocked_Tanks[i].shadow = Hu3DModelObjGroupGet(obj->model[modelNo], shellShocked_TankNodes[character].shadow);
        shellShocked_Tanks[i].barrel->rot.x = 0.0f;
        shellShocked_Tanks[i].barrel->rot.y = 0.0f;
        shellShocked_Tanks[i].barrel->rot.z = 0.0f;
        shellShocked_Tanks[i].barrelAngle = 0.0f;
        for (j = 0; j < 1; j++) {
            TankShell *shell = &shellShocked_Tanks[i].shell[j];

            HuVecCopyXYZ(&shell->pos, 0.0f, 0.0f, 0.0f);
            HuVecCopyXYZ(&shell->speed, 0.0f, 0.0f, 0.0f);
            shell->state = SHELL_RESET;
            shell->isActive = FALSE;
            shell->model = ModelRead3(shellShocked_ShellFiles[character], 0x299);
            shell->shadow = Hu3DModelObjGroupGet(shell->model, shellShocked_TankNodes[character].shellShadow);
            Hu3DModelPosSet(shell->model, 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(shell->model, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(shell->model, 1.0f, 1.0f, 1.0f);
            Hu3DModelTaskModeSet(shell->model, 0x800);
            Hu3DModelAttrChange(shell->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelCameraSet(shell->model, 15);
            shell->hitModel = ModelRead3(0x32000B, 0x299);
            Hu3DModelPosSet(shell->hitModel, 0.0f, 100.0f, 0.0f);
            Hu3DModelRotSet(shell->hitModel, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(shell->hitModel, 10.0f, 10.0f, 10.0f);
            Hu3DModelTaskModeSet(shell->hitModel, 0x800);
            Hu3DModelAttrChange(shell->hitModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelCameraSet(shell->hitModel, 15);
        }
        shellShocked_Tanks[i].lifeFile = espFileLoad(0x320014);
        shellShocked_Tanks[i].lifeSpr = InitEspriteSlot(shellShocked_Tanks[i].lifeFile, 0, 1);
        shellShocked_Tanks[i].lifeTimer = 0;
        espPosSet(shellShocked_Tanks[i].lifeSpr, shellShocked_LifePos[i].x, shellShocked_LifePos[i].y);
        espDispOn(shellShocked_Tanks[i].lifeSpr);
        espAnimFrameSet(shellShocked_Tanks[i].lifeSpr, shellShocked_CharacterGet(i) * 4 + 1, 0);
    }
    obj->model[5] = ModelRead3(shellShocked_Stage->file, 0x299);
    Hu3DModelPosSet(obj->model[5], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[5], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[5], 1.0f, 1.0f, 1.0f);
    Hu3DModelTaskModeSet(obj->model[5], 0x400);
    Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelCameraSet(obj->model[5], 15);
}

const char shellShocked_KoopaTurretNode[] = "143-grid2_1_1_17";
const char shellShocked_KoopaShadowNode[] = "143tank_kuppa-shadow";
const char shellShocked_KoopaPipeNode[] = "143tank_kuppa-pipe";
const char shellShocked_KoopaBackTireNode[] = "143tank_kuppa-b_tire";
const char shellShocked_KoopaFrontTireNode[] = "143tank_kuppa-f_tire";
const char shellShocked_KoopaTrackNode[] = "143tank_kuppa-kat";
const char shellShocked_KoopaBodyNode[] = "143tank_kuppa-body";
const char shellShocked_KoopaHornNode[] = "143tank_kuppa-horn";
const char shellShocked_DkHeadNode[] = "c005_000-bmerge1";
const char shellShocked_DkGridNode[] = "143-grid2_1_1_1_3";
const char shellShocked_DkFlagNode[] = "143tank-d_head";
const char shellShocked_LuigiHeadNode[] = "Luigi1-atama_1";
const char shellShocked_WarioGridNode[] = "143-grid2_1_1_3_3";
const char shellShocked_WarioFlagNode[] = "143tank-w_head";
const char shellShocked_YoshiHeadNode[] = "c003_000-head_1";
const char shellShocked_YoshiGridNode[] = "143-grid2_1_1_2_3";
const char shellShocked_YoshiFlagNode[] = "143tank-y_head";
const char shellShocked_PeachHeadNode[] = "p_head";
const char shellShocked_PeachGridNode[] = "143-grid2_1_1_4_3";
const char shellShocked_PeachFlagNode[] = "143tank-p_head";
const char shellShocked_WarioHeadNode[] = "c001_000-atama_2";
const char shellShocked_LuigiGridNode[] = "143-grid2_1_1_23";
const char shellShocked_LuigiFlagNode[] = "143tank-l_head";
const char shellShocked_MarioHeadNode[] = "atama_2";
const char shellShocked_MarioGridNode[] = "143-grid2_1_1_5_3";
const char shellShocked_ShadowNode[] = "143tank-shadow";
const char shellShocked_TrackNode[] = "143tank-bmerge2";
const char shellShocked_BackTireNode[] = "143tank-obj3_1";
const char shellShocked_FrontTireNode[] = "143tank-obj2_1";
const char shellShocked_PipeNode[] = "143tank-cube8";
const char shellShocked_BodyNode[] = "143tank-bmerge1_3_1";
const char shellShocked_MarioFlagNode[] = "143tank-m_head";

/* one step of a tank */
void shellShocked_TankUpdate(s32 no) {
    Tank *tank = &shellShocked_Tanks[no];
    omObjData *obj = shellShocked_TankObjGet(2);
    s32 mask;
    s32 character;
    s32 life;
    f32 scale;

    switch (shellShocked_Tanks[no].state) {
        case TANK_DRIVE:
            if (shellShocked_PhaseGet() == MAIN_PLAY) {
                if (tank->stopTimer == 0) {
                    if (gPlayers[no].flags & PLAYER_IS_CPU) {
                        shellShocked_ComMain(no);
                    } else {
                        shellShocked_TankPlayerMain(no, tank);
                    }
                } else {
                    Hu3DMotionSpeedSet(obj->model[no + 1], 0.0f);
                    shellShocked_EngineSoundStop(no);
                }
            }
            break;
        case TANK_STOP:
            shellShocked_TankUnused(no, tank);
            Hu3DMotionSpeedSet(obj->model[no + 1], 0.0f);
            shellShocked_EngineSoundStop(no);
            break;
        case TANK_EXPLODE:
            shellShocked_TankExplode(no);
            shellShocked_EngineSoundStop(no);
            break;
        case TANK_EXPLODE_END:
            shellShocked_TankExplodeEnd(no);
            shellShocked_EngineSoundStop(no);
            break;
    }
    shellShocked_ShellMain(no);
    if (tank->stopTimer > 0) {
        tank->stopTimer--;
    } else {
        tank->stopTimer = 0;
    }
    if (tank->hitTimer > 0) {
        tank->hitTimer--;
    } else {
        tank->hitTimer = 0;
    }
    if (tank->hitTimer != 0 && shellShocked_TankOutCheck(no) == 0) {
        mask = (tank->hitTimer < 20) ? 2 : 4;
        if ((mask & tank->hitTimer) || tank->hitTimer < 8) {
            Hu3DModelAttrChange(obj->model[no + 1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[no + 1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (tank->hitTimer > 30) {
            if (tank->hitTimer & 1) {
                shellShocked_CameraShake(no, -4, 8);
            } else {
                shellShocked_CameraShake(no, 4, -8);
            }
        } else {
            shellShocked_CameraShake(no, 0, 0);
        }
    }
    if (tank->hitTimer >= 30) {
        scale = (tank->hitTimer - 30) * 0.1 - 0.5;
        scale = (-scale * scale + 0.25) * 6.0 + 1.0;
        espScaleSet(shellShocked_Tanks[no].lifeSpr, scale, scale);
        if (tank->hitTimer == 30 && shellShocked_TankOutCheck(no) != 0) {
            espDispOff(shellShocked_Tanks[no].lifeSpr);
        }
    }
    if (shellShocked_Tanks[no].lifeTimer != 0) {
        shellShocked_Tanks[no].lifeTimer--;
        return;
    }
    character = shellShocked_CharacterGet(no);
    life = shellShocked_TankLifeGet(no);
    if (life > 0) {
        espAnimFrameSet(shellShocked_Tanks[no].lifeSpr, character * 4 + life - 1, 0);
        HuSprAnmModeSet(shellShocked_Tanks[no].lifeSpr, 0, HUSPR_ANM_FRAMES);
    }
}

/* puts the tanks on their start places */
void shellShocked_TankPlace(omObjData *obj) {
    s32 *order;
    s32 start;
    s32 i;
    s16 model;

    order = shellShocked_StartPlaceShuffle();
    for (i = 0; i < TANK_MAX; i++) {
        Tank *tank = &shellShocked_Tanks[i];

        start = order[i];
        HuVecCopy3F(&tank->pos, &shellShocked_Start->pos[start]);
        HuVecCopyXYZ(&tank->rot, 0.0f, shellShocked_Start->rotY[start], 0.0f);
        HuVecCopyXYZ(&tank->scale, 1.0f, 1.0f, 1.0f);
        tank->character = shellShocked_CharacterGet(i);
        tank->unk44 = 1.0f;
        tank->unk48 = 40.0f;
        tank->state = TANK_DRIVE;
        tank->unk50 = 0;
        tank->explodeTimer = 0;
        tank->stopTimer = 0;
        shellShocked_TankLifeSet(i, 2);
        model = ModelRead3(0x32000B, 0x299);
        tank->explode.model = model;
        Hu3DModelPosSet(model, 0.0f, 200.0f, i * 100.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        Hu3DModelTaskModeSet(model, 0x800);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(model, 15);
        switch (shellShocked_ComLevelGet(i)) {
            case 0:
                tank->level = 0;
                break;
            case 1:
                tank->level = 1;
                break;
            case 2:
                tank->level = 2;
                break;
            default:
                tank->level = 3;
                break;
        }
        tank->isMoveSe = FALSE;
        tank->moveSeOn = FALSE;
    }
}

/* one step of all tanks */
void shellShocked_TankMain(omObjData *obj) {
    omObjData *model = shellShocked_TankObjGet(2);
    s32 i;
    s32 modelNo;
    TankExplode *explode;

    shellShocked_ComSeenClear();
    shellShocked_ShellCrossCheck();
    for (i = 0; i < TANK_MAX; i++) {
        shellShocked_ComNow = i;
        shellShocked_TankUpdate(i);
        modelNo = i + 1;
        Hu3DModelPosSet(model->model[modelNo], shellShocked_Tanks[i].pos.x, shellShocked_Tanks[i].pos.y, shellShocked_Tanks[i].pos.z);
        Hu3DModelRotSet(model->model[modelNo], shellShocked_Tanks[i].rot.x, shellShocked_Tanks[i].rot.y, shellShocked_Tanks[i].rot.z);
        Hu3DMotionAttrChange(model->model[modelNo], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        switch (shellShocked_PhaseGet()) {
            case MAIN_PLAY:
            case MAIN_WIN_WAIT:
            case MAIN_FINISH_MES:
            case MAIN_TIME_UP:
                if (shellShocked_Tanks[i].isAlive) {
                    if (shellShocked_TankLifeGet(i) <= 0) {
                        shellShocked_Tanks[i].isAlive = FALSE;
                        shellShocked_Tanks[i].state = TANK_EXPLODE;
                        shellShocked_Tanks[i].explodeTimer = 30;
                        Hu3DModelAttrChange(shellShocked_Tanks[i].explode.model, HU3D_ATTR_DISPOFF, 0);
                        explode = &shellShocked_Tanks[i].explode;
                        HuVecCopy3F(&explode->pos, &shellShocked_Tanks[i].pos);
                        shellShocked_EngineSoundStop(i);
                        shellShocked_EngineSoundOff(i);
                        shellShocked_SoundTankExplode(i);
                        shellShocked_SoundPlayerCry(i);
                    }
                } else {
                    shellShocked_EngineSoundStop(i);
                }
                if (shellShocked_PhaseGet() == MAIN_WIN_WAIT) {
                    Hu3DMotionSpeedSet(model->model[i + 1], 0.0f);
                    shellShocked_EngineSoundStop(i);
                }
                if (shellShocked_PhaseGet() == MAIN_FINISH_MES) {
                    Hu3DMotionSpeedSet(model->model[i + 1], 0.0f);
                    shellShocked_EngineSoundStop(i);
                }
                break;
        }
    }
}

// Puts the tanks on their places, sets up the computer players and starts all tanks.
void shellShocked_TankInit(omObjData *obj) {
    shellShocked_TankPlace(obj);
    shellShocked_ComInit();
    shellShocked_HighRange = shellShocked_ShellHighRangeGet();
    obj->func = shellShocked_TankMain;
}

/* a person drives a tank */
void shellShocked_TankPlayerMain(s32 no, Tank *tank) {
    s32 port = gPlayers[no].port;
    f32 x;
    f32 y;

    shellShocked_ComWarn(no);
    if (HuPadBtnDown[port] & A_BUTTON) {
        if (shellShocked_Tanks[no].shell[0].isActive == FALSE) {
            shellShocked_ShellShoot(no, 0);
            omVibrate(no, 10, 0, 10);
        }
    } else if (HuPadBtnDown[port] & B_BUTTON) {
        shellShocked_ShellShoot(no, 1);
    }
    x = HuPadStkX[port];
    y = HuPadStkY[port];
    if (HuPadBtn[port] & Z_TRIG) {
        shellShocked_TankSlideMain(no, x, y);
    } else {
        shellShocked_TankDriveMain(no, x, y);
    }
}

/* drives forwards, backwards and in curves */
s32 shellShocked_TankDriveMain(s32 no, s16 x, s16 y) {
    Vec pos;
    // Unused in the game: written but never read. The ROM still has the stores.
    Vec front;
    Tank *tank = &shellShocked_Tanks[no];
    omObjData *obj;
    f32 rotY;
    f32 sinA;
    f32 cosA;
    f32 dist;
    f32 moveX;
    f32 moveZ;
    s16 pitch;
    s32 i;

    HuVecCopy3F(&pos, &tank->pos);
    rotY = tank->rot.y - x * 0.05f;
    if (rotY < 0.0f) {
        rotY += 360.0f;
    } else if (rotY > 360.0f) {
        rotY -= 360.0f;
    }
    sinA = sindf(rotY);
    cosA = cosdf(rotY);
    dist = y * 0.3f;
    moveX = sinA * dist;
    moveZ = cosA * dist;
    pos.x += moveX * 0.25f;
    pos.z += moveZ * 0.25f;
    front.x = sinA * 100.0f + pos.x;
    front.z = cosA * 100.0f + pos.z;
    dist = kmc_sqrtf(x * x + y * y);
    obj = shellShocked_TankObjGet(2);
    pitch = dist * 500.0f * 0.01f;
    if (shellShocked_PhaseGet() != MAIN_PLAY) {
        Hu3DMotionSpeedSet(obj->model[no + 1], 0.0f);
        shellShocked_EngineSoundStop(no);
    } else {
        Hu3DMotionSpeedSet(obj->model[no + 1], dist * 0.03);
        if (pitch != 0) {
            shellShocked_EngineSoundPlay(no, pitch);
        } else {
            shellShocked_EngineSoundStop(no);
        }
    }
    if (y < 0) {
        tank->body->rot.y = 180.0f;
    } else {
        tank->body->rot.y = 0.0f;
    }
    if (shellShocked_TankHitCheck(no, &pos, rotY) == 0) {
        HuVecCopy3F(&tank->pos, &pos);
        tank->rot.y = rotY;
        return TANK_MOVED;
    }
    HuVecCopy3F(&pos, &tank->pos);
    for (i = 1; i < 4; i++) {
        rotY = tank->rot.y - x * 0.05f + i * 30.0f;
        if (rotY < 0.0f) {
            rotY += 360.0f;
        } else if (rotY > 360.0f) {
            rotY -= 360.0f;
        }
        sinA = sindf(rotY);
        cosA = cosdf(rotY);
        moveZ = y * 0.2f;
        moveX = sinA * moveZ;
        moveZ *= cosA;
        pos.x += moveX * 0.25f;
        pos.z += moveZ * 0.25f;
        front.x = sindf(tank->rot.y) * 100.0f + pos.x;
        front.z = cosdf(tank->rot.y) * 100.0f + pos.z;
        if (shellShocked_TankHitCheck(no, &pos, tank->rot.y) == 0) {
            HuVecCopy3F(&tank->pos, &pos);
            return TANK_SLID;
        }
        HuVecCopy3F(&pos, &tank->pos);
        rotY = tank->rot.y - x * 0.05f - i * 30.0f;
        if (rotY < 0.0f) {
            rotY += 360.0f;
        } else if (rotY > 360.0f) {
            rotY -= 360.0f;
        }
        sinA = sindf(rotY);
        cosA = cosdf(rotY);
        moveZ = y * 0.2f;
        moveX = sinA * moveZ;
        moveZ *= cosA;
        pos.x += moveX * 0.25f;
        pos.z += moveZ * 0.25f;
        front.x = sindf(tank->rot.y) * 100.0f + pos.x;
        front.z = cosdf(tank->rot.y) * 100.0f + pos.z;
        if (shellShocked_TankHitCheck(no, &pos, tank->rot.y) == 0) {
            HuVecCopy3F(&tank->pos, &pos);
            return TANK_SLID;
        }
        HuVecCopy3F(&pos, &tank->pos);
    }
    return 0;
}

/* drives sideways while Z is held */
s32 shellShocked_TankSlideMain(s32 no, s16 x, s16 y) {
    Vec pos;
    // Unused in the game: written but never read. The ROM still has the stores.
    Vec front;
    Tank *tank = &shellShocked_Tanks[no];
    omObjData *obj;
    f32 sinA;
    f32 cosA;
    f32 moveX;
    f32 moveZ;
    f32 dist;
    f32 angle;
    s16 pitch;
    s32 result;

    HuVecCopy3F(&pos, &tank->pos);
    angle = tank->rot.y;
    sinA = sindf(angle);
    cosA = cosdf(angle);
    moveX = (-x * cosA + y * sinA) * 0.3f;
    moveZ = (x * sinA + y * cosA) * 0.3f;
    pos.x += moveX * 0.25f;
    pos.z += moveZ * 0.25f;
    front.x = sindf(angle) * 100.0f + pos.x;
    front.z = cosdf(angle) * 100.0f + pos.z;
    dist = kmc_sqrtf(x * x + y * y);
    obj = shellShocked_TankObjGet(2);
    pitch = dist * 500.0f * 0.01f;
    if (shellShocked_PhaseGet() != MAIN_PLAY) {
        Hu3DMotionSpeedSet(obj->model[no + 1], 0.0f);
        shellShocked_EngineSoundStop(no);
    } else {
        Hu3DMotionSpeedSet(obj->model[no + 1], dist * 0.03);
        if (pitch != 0) {
            shellShocked_EngineSoundPlay(no, pitch);
        } else {
            shellShocked_EngineSoundStop(no);
        }
    }
    if (dist < 1.0f) {
        angle = 0.0f;
    } else if (y != 0.0f && x != 0.0f) {
        angle = atan2df(y, x) + 270.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
    } else if (y == 0.0f) {
        angle = (x < 0.0f) ? 90.0f : 270.0f;
    } else {
        if (y < 0.0f) {
            angle = 180.0f;
        } else {
            angle = 0.0f;
        }
    }
    tank->body->rot.y = angle;
    if (shellShocked_TankHitCheck(no, &pos, tank->rot.y) == 0) {
        HuVecCopy3F(&tank->pos, &pos);
        result = TANK_MOVED;
    } else {
        HuVecCopy3F(&pos, &tank->pos);
        dist = kmc_sqrtf(x * x + y * y);
        angle = (tank->rot.y + 60.0f > 360.0f) ? tank->rot.y - 300.0f : tank->rot.y + 60.0f;
        sinA = sindf(angle);
        cosA = cosdf(angle);
        moveX = (-x * cosA + y * sinA) * 0.2f;
        moveZ = (x * sinA + y * cosA) * 0.2f;
        pos.x += moveX * 0.25f;
        pos.z += moveZ * 0.25f;
        front.x = sindf(tank->rot.y) * 100.0f + pos.x;
        front.y = 50.0f;
        front.z = cosdf(tank->rot.y) * 100.0f + pos.z;
        if (shellShocked_TankHitCheck(no, &pos, tank->rot.y) == 0) {
            HuVecCopy3F(&tank->pos, &pos);
            result = TANK_SLID;
        } else {
            HuVecCopy3F(&pos, &tank->pos);
            // Always true; the original should have asked for less than 0.
            angle = (tank->rot.y - 60.0f < 360.0f) ? tank->rot.y + 300.0f : tank->rot.y - 60.0f;
            sinA = sindf(angle);
            cosA = cosdf(angle);
            moveX = (-x * cosA + y * sinA) * 0.2f;
            moveZ = (x * sinA + y * cosA) * 0.2f;
            pos.x += moveX * 0.25f;
            pos.z += moveZ * 0.25f;
            front.x = sindf(tank->rot.y) * 100.0f + pos.x;
            front.y = 50.0f;
            front.z = cosdf(tank->rot.y) * 100.0f + pos.z;
            if (shellShocked_TankHitCheck(no, &pos, tank->rot.y) == 0) {
                HuVecCopy3F(&tank->pos, &pos);
                result = TANK_SLID;
            } else {
                HuVecCopy3F(&pos, &tank->pos);
                result = TANK_BLOCKED;
            }
        }
    }
    return result;
}

// nothing in the overlay reads these
const f32 shellShocked_Unused518[9] = { 70.0f, 30.0f, 32.0f, 4.8f, 0.98f, 100.0f, 50.0f, 90.0f, 80.0f };

// Drives forwards, backwards and in curves.
s32 shellShocked_TankDrive(s32 no, s16 x, s16 y) {
    return shellShocked_TankDriveMain(no, x, y);
}

// Drives sideways.
s32 shellShocked_TankSlide(s32 no, s16 x, s16 y) {
    return shellShocked_TankSlideMain(no, x, y);
}

// Empty in the game.
void shellShocked_TankUnused(s32 no, Tank *tank) {
}

/* a tank explodes */
void shellShocked_TankExplode(s32 no) {
    Tank *tank = &shellShocked_Tanks[no];
    s16 model = shellShocked_TankObjGet(2)->model[no + 1];
    s16 explode = tank->explode.model;
    f32 rate;
    f32 scale;

    if (tank->explodeTimer != 0) {
        tank->explodeTimer--;
        scale = (10.0f - tank->explodeTimer) * 0.1f;
        scale = ABS(scale);
        scale = sqrtf(scale);
        Hu3DModelPosSet(explode, tank->explode.pos.x, tank->explode.pos.y, tank->explode.pos.z);
        Hu3DModelRotSet(explode, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(explode, 1.0f, 1.0f, 1.0f);
        tank->driver->rot.x += 40.0f;
        if (tank->driver->rot.x > 360.0f) {
            tank->driver->rot.x -= 360.0f;
        }
        tank->driver->rot.y += 70.0f;
        if (tank->driver->rot.y > 360.0f) {
            tank->driver->rot.y -= 360.0f;
        }
        tank->driver->rot.z += 11.0f;
        if (tank->driver->rot.z > 360.0f) {
            tank->driver->rot.z -= 360.0f;
        }
        scale = tank->explodeTimer * (0.3f * 0.1f) + 0.1f;
        HuVecCopyXYZ(&tank->shadow->scale, scale, scale, scale);
        rate = (900.0f - (f32)tank->explodeTimer * tank->explodeTimer) * 0.9f;
        tank->driver->pos.y = rate;
    } else {
        tank->explodeTimer = 0;
        tank->state = TANK_EXPLODE_END;
        Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    if (Hu3DMotionTimeGet(explode) >= Hu3DModelMotionMaxTimeGet(explode)) {
        Hu3DModelAttrChange(explode, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

/* the end of the explosion */
void shellShocked_TankExplodeEnd(s32 no) {
    s16 model = shellShocked_Tanks[no].explode.model;

    if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    shellShocked_Tanks[no].state = TANK_STOP;
}

/* fires a shell (type 0: straight, 1: in a high curve) */
void shellShocked_ShellShoot(s32 no, s32 type) {
    Tank *tank = &shellShocked_Tanks[no];
    TankShell *shell = &tank->shell[0];
    f32 sinA;
    f32 cosA;

    if (tank->shell[0].isActive == FALSE || (tank->shell[0].state == SHELL_AIM && type == 0)) {
        sinA = sindf(tank->rot.y);
        cosA = cosdf(tank->rot.y);
        shell->isActive = TRUE;
        if (type == 0) {
            shell->state = SHELL_SHOT;
            shell->speed.x = sinA * 70.0f;
            shell->speed.y = 0.0f;
            shell->speed.z = cosA * 70.0f;
            tank->barrel->rot.x = tank->barrelAngle = 0.0f;
            shell->pos.x = sinA * 100.0f + tank->pos.x;
            shell->pos.y = tank->pos.y + 50.0f;
            shell->pos.z = cosA * 100.0f + tank->pos.z;
            Hu3DModelAttrChange(shell->model, HU3D_ATTR_DISPOFF, 0);
            tank->stopTimer = 10;
            shellShocked_SoundFire(no);
        } else if (type == 1) {
            tank->barrel->rot.x = tank->barrelAngle = 0.0f;
            shell->state = SHELL_AIM;
            shellShocked_SoundAim(no);
        }
    }
}

/* one step of a shell */
void shellShocked_ShellMain(s32 no) {
    Tank *tank = &shellShocked_Tanks[no];
    TankShell *shell = &tank->shell[0];
    f32 sinA;
    f32 cosA;
    f32 errorX;
    f32 errorZ;

    if (tank->shell[0].state != SHELL_AIM) {
        if (tank->barrelAngle < 0.0f) {
            tank->barrelAngle += 5.0f;
        } else {
            tank->barrelAngle = 0.0f;
        }
        tank->barrel->rot.x = tank->barrelAngle;
    }
    switch (shell->state) {
        case SHELL_LOB:
            shell->pos.x += shell->speed.x;
            shell->pos.y += shell->speed.y;
            shell->pos.z += shell->speed.z;
            shell->speed.x *= 0.98f;
            shell->speed.y -= 4.8f;
            shell->speed.z *= 0.98f;
            if (shellShocked_ShellHitCheck(no, shell) != 0) {
                shell->state = SHELL_HIT;
            }
            if (shellShocked_DistSquareGet(&shell->pos, &tank->pos) > 16900.0f) {
                Hu3DModelAttrChange(shell->model, HU3D_ATTR_DISPOFF, 0);
            }
            break;
        case SHELL_SHOT:
            shell->pos.x += shell->speed.x;
            shell->pos.z += shell->speed.z;
            shell->speed.x *= 0.98f;
            shell->speed.z *= 0.98f;
            if (shellShocked_ShellHitCheck(no, shell) != 0) {
                shell->state = SHELL_HIT;
            }
            if (shellShocked_DistSquareGet(&shell->pos, &tank->pos) > 25600.0f) {
                Hu3DModelAttrChange(shell->model, HU3D_ATTR_DISPOFF, 0);
            }
            break;
        case SHELL_HIT:
            shell->state = SHELL_EXPLODE;
            Hu3DModelAttrChange(shell->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(shell->model, 1.0f, 1.0f, 1.0f);
            shell->timer = 20;
            Hu3DModelAttrChange(shell->hitModel, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(shell->hitModel, shell->pos.x, 0.0f, shell->pos.z);
            Hu3DModelRotSet(shell->hitModel, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(shell->hitModel, 1.0f, 1.0f, 1.0f);
            shellShocked_SoundShellBurst();
            Hu3DMotionSpeedSet(shell->hitModel, 2.5f);
            Hu3DMotionTimeSet(shell->hitModel, 0.0f);
            break;
        case SHELL_EXPLODE:
            if (Hu3DMotionTimeGet(shell->hitModel) >= Hu3DModelMotionMaxTimeGet(shell->hitModel)) {
                Hu3DModelAttrChange(shell->hitModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                if (shell->timer <= 0) {
                    shell->state = SHELL_RESET;
                }
            }
            if (shell->timer > 0) {
                shell->timer--;
            }
            break;
        case SHELL_RESET:
            Hu3DModelAttrChange(shell->hitModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(shell->hitModel, 1.0f, 1.0f, 1.0f);
            shell->state = SHELL_READY;
            shell->timer = 0;
            shell->isActive = FALSE;
            break;
        case SHELL_AIM:
            if (tank->barrelAngle > -45.0f) {
                tank->barrelAngle -= 8.0f;
            } else {
                shell->state = SHELL_LOB;
                sinA = sindf(tank->rot.y);
                cosA = cosdf(tank->rot.y);
                errorX = (0.5f - shellShocked_ShellRandom()) * 0.3f;
                errorZ = (0.5f - shellShocked_ShellRandom()) * 2.9999998f;
                shell->pos.x = sinA * 90.0f + tank->pos.x;
                shell->pos.y = tank->pos.y + 80.0f;
                shell->pos.z = cosA * 90.0f + tank->pos.z;
                shell->speed.x = (errorX + 30.0f) * sinA;
                shell->speed.y = 32.0f;
                shell->speed.z = (errorZ + 30.0f) * cosA;
                tank->stopTimer = 10;
                shellShocked_SoundFire(no);
                omVibrate(no, 10, 0, 10);
            }
            break;
    }
    tank->barrel->rot.x = tank->barrelAngle;
    Hu3DModelPosSet(shell->model, shell->pos.x, -80.0f, shell->pos.z);
    Hu3DModelPosSet(shell->hitModel, shell->pos.x, shell->pos.y, shell->pos.z);
    shell->shadow->mtx[3][1] = shell->pos.y + 80.0f;
}

/* returns whether a shell hits something */
s32 shellShocked_ShellHitCheck(s32 no, TankShell *shell) {
    Vec diff;
    s32 isHit = FALSE;
    s32 i;

    for (i = 0; i < TANK_MAX; i++) {
        if (i != no && shellShocked_TankOutCheck(i) == 0) {
            Tank *tank = &shellShocked_Tanks[i];

            diff.x = tank->pos.x - shell->pos.x;
            diff.z = tank->pos.z - shell->pos.z;
            if (diff.x * diff.x + diff.z * diff.z < 3600.0 && shell->pos.y < 150.0f) {
                isHit = TRUE;
                if (shellShocked_TankDamage(i, no) != 0) {
                    omVibrate(i, 20, 0, 20);
                    shellShocked_Tanks[i].lifeTimer = 10;
                }
            }
        }
    }
    if (isHit == TRUE) {
        return 1;
    }
    for (i = 0; i < shellShocked_Stage->wallNum; i++) {
        Vec *wallPos = &shellShocked_Stage->wallPos[i];

        diff.x = wallPos->x - shell->pos.x;
        diff.z = wallPos->z - shell->pos.z;
        if (diff.x * diff.x + diff.z * diff.z < 10000.0f && shell->pos.y < 150.0f) {
            return 1;
        }
    }
    if (shell->pos.x < -780.0f || shell->pos.x > 780.0f || shell->pos.z < -780.0f || shell->pos.z > 780.0f) {
        // The four tests with || are always true.
        if ((shell->pos.x > -820.0f || shell->pos.x < 820.0f || shell->pos.z > -820.0f || shell->pos.z < 820.0f) && shell->pos.y < 100.0f) {
            return 1;
        }
        if (shell->pos.x < -1000.0f || shell->pos.x > 1000.0f || shell->pos.z < -1000.0f || shell->pos.z > 1000.0f) {
            return 1;
        }
    }
    if (shell->pos.y < 16.0f || shell->pos.y > 1000.0f) {
        return 1;
    }
    return 0;
}

/* shells that touch each other explode */
s32 shellShocked_ShellCrossCheck(void) {
    Vec diff;
    s32 isHit = FALSE;
    s32 i;
    s32 j;

    for (i = 0; i < TANK_MAX; i++) {
        TankShell *shell = &shellShocked_Tanks[i].shell[0];

        switch (shell->state) {
            case SHELL_LOB:
            case SHELL_SHOT:
            case SHELL_HIT:
                for (j = 0; j < TANK_MAX; j++) {
                    if (i != j) {
                        TankShell *other = &shellShocked_Tanks[j].shell[0];

                        switch (other->state) {
                            case SHELL_LOB:
                            case SHELL_SHOT:
                            case SHELL_HIT:
                                HuVecSubtract(&diff, &shell->pos, &other->pos);
                                if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < 1600.0f) {
                                    other->state = SHELL_HIT;
                                    shell->state = SHELL_HIT;
                                    isHit = TRUE;
                                }
                                break;
                        }
                    }
                }
                break;
        }
    }
    return isHit;
}

/* how far a high shot flies */
f32 shellShocked_ShellHighRangeGet(void) {
    Vec pos;
    Vec speed;

    HuVecCopyXYZ(&speed, 30.0f, 32.0f, 0.0f);
    HuVecCopyXYZ(&pos, 90.0f, 80.0f, 0.0f);
    while (TRUE) {
        if (pos.y < 0.0f) {
            break;
        }
        pos.x += speed.x;
        pos.y += speed.y;
        speed.x *= 0.98f;
        speed.y -= 4.8f;
    }
    return pos.x;
}

// Sets how many hits a tank can take.
void shellShocked_TankLifeSet(s32 no, s32 life) {
    shellShocked_Tanks[no].life = life;
    if (life < 0) {
        shellShocked_Tanks[no].isAlive = FALSE;
    } else {
        shellShocked_Tanks[no].isAlive = TRUE;
    }
}

// How many hits a tank can still take.
s32 shellShocked_TankLifeGet(s32 no) {
    return shellShocked_Tanks[no].life;
}

/* a tank is hit */
s32 shellShocked_TankDamage(s32 no, s32 attacker) {
    TankAi order;

    shellShocked_ComLevelGet(no);
    if (shellShocked_Tanks[no].hitTimer == 0) {
        if (shellShocked_Tanks[no].state == TANK_DRIVE) {
            shellShocked_Tanks[no].life--;
            shellShocked_Tanks[no].hitTimer = 40;
            order.mode = AI_DODGE;
            order.target = attacker;
            order.timer = (rand8() & 7) + 10;
            shellShocked_ComOrderSet(no, 0, &order);
        }
        return 1;
    }
    return 0;
}

/* returns whether a tank is out of the game */
s32 shellShocked_TankOutCheck(s32 no) {
    return shellShocked_Tanks[no].life <= 0;
}

/* returns whether a tank would touch something at a place */
s32 shellShocked_TankHitCheck(s32 no, Vec *pos, f32 rotY) {
    f32 x = pos->x;
    f32 z = pos->z;
    f32 frontX = x + sindf(rotY) * 100.0f;
    f32 frontZ = z + cosdf(rotY) * 100.0f;
    f32 tankX;
    f32 tankZ;
    f32 dx;
    f32 dz;
    s32 i;

    for (i = 0; i < shellShocked_Stage->wallNum; i++) {
        Vec *wallPos = &shellShocked_Stage->wallPos[i];

        dx = x - wallPos->x;
        dz = z - wallPos->z;
        if (dx * dx + dz * dz < 14400.0f) {
            return 1;
        }
        dx = frontX - wallPos->x;
        dz = frontZ - wallPos->z;
        if (dx * dx + dz * dz < 10000.0f) {
            return 1;
        }
    }
    if ((x < -760.0f) | (x > 760.0f)) {
        return 1;
    }
    if ((z < -760.0f) | (z > 760.0f)) {
        return 1;
    }
    for (i = 0; i < TANK_MAX; i++) {
        if (no != i && shellShocked_TankOutCheck(i) == 0) {
            Tank *tank = &shellShocked_Tanks[i];

            dx = tank->pos.x - x;
            dz = tank->pos.z - z;
            if (dx * dx + dz * dz < 10000.0f) {
                return 1;
            }
            dx = frontX - tank->pos.x;
            dz = frontZ - tank->pos.z;
            if (dx * dx + dz * dz < 2500.0f) {
                return 1;
            }
            tankX = sindf(tank->rot.y) * 100.0f + tank->pos.x;
            tankZ = cosdf(tank->rot.y) * 100.0f + tank->pos.z;
            dx = tankX - x;
            dz = tankZ - z;
            if (dx * dx + dz * dz < 2500.0f) {
                return 1;
            }
            dx = tankX - frontX;
            dz = tankZ - frontZ;
            if (dx * dx + dz * dz < 2500.0f) {
                return 1;
            }
        }
    }
    return 0;
}

// Lets all engines be heard.
void shellShocked_EngineSoundOnAll(void) {
    s32 i;

    for (i = 0; i < TANK_MAX; i++) {
        Tank *tank = &shellShocked_Tanks[i];

        tank->moveSeOn = TRUE;
    }
}

// Stops the engine of one tank until it is allowed again.
void shellShocked_EngineSoundOff(s32 no) {
    Tank *tank = &shellShocked_Tanks[no];

    shellShocked_EngineSoundStop(no);
    tank->moveSeOn = FALSE;
}

// Stops all engines until they are allowed again.
void shellShocked_EngineSoundOffAll(void) {
    s32 i;

    for (i = 0; i < TANK_MAX; i++) {
        Tank *tank = &shellShocked_Tanks[i];

        shellShocked_EngineSoundStop(i);
        tank->moveSeOn = FALSE;
    }
}

/* stops the sound of the engine */
void shellShocked_EngineSoundStop(s32 no) {
    Tank *tank = &shellShocked_Tanks[no];

    if (tank->isMoveSe && tank->moveSeOn) {
        tank->isMoveSe = FALSE;
        HuAudFXStop((s16)tank->moveSe);
    }
}

/* plays the sound of the engine */
void shellShocked_EngineSoundPlay(s32 no, s32 pitch) {
    Tank *tank = &shellShocked_Tanks[no];

    if (shellShocked_PhaseGet() != MAIN_PLAY) {
        shellShocked_EngineSoundStop(no);
        return;
    }
    if (tank->isMoveSe && tank->moveSeOn) {
        if (pitch > 500) {
            pitch = 500;
        } else if (pitch < 0) {
            pitch = 0;
        }
        HuAudFXPitchSet((s16)tank->moveSe, (s16)pitch);
    } else {
        tank->isMoveSe = TRUE;
        tank->moveSe = HuAudFXPlayPlayerChecked(0x257, no);
        HuAudFXPitchSet((s16)tank->moveSe, 0);
    }
}

// Stops the sound of all engines.
void shellShocked_EngineSoundStopAll(void) {
    s32 i;

    for (i = 0; i < TANK_MAX; i++) {
        shellShocked_EngineSoundStop(i);
    }
}

// The explosion of a tank.
void shellShocked_SoundTankExplode(s32 no) {
    HuAudFXPlayPlayerChecked(0x258, no);
}

// The cry of a player whose tank is destroyed; the three Bowser tanks have none.
void shellShocked_SoundPlayerCry(s32 no) {
    if (!shellShocked_TeamGameCheck() || no == 0) {
        CharFXPlayPlayer(0x111, no);
    }
}

// The shot of a tank.
void shellShocked_SoundFire(s32 no) {
    HuAudFXPlayPlayerChecked(0x255, no);
}

// The barrel goes up for a high shot.
void shellShocked_SoundAim(s32 no) {
    HuAudFXPlayPlayerChecked(0x259, no);
}

// A shell bursts.
void shellShocked_SoundShellBurst(void) {
    HuAudFXPlay(0x256);
}

// Matrix that turns by the angle between two vectors on the ground.
s32 shellShocked_MtxTurnTo(Vec *a, Vec *b, f32 (*mtx)[4]) {
    Vec diff;
    Vec near;
    f32 dot = a->x * b->x + a->z * b->z;
    f32 len = b->x * b->x + b->z * b->z;
    f32 rate;
    f32 dist;

    if (len == 0.0f) {
        rate = (b->z * a->x - b->x * a->z < 0.0f) ? -1.0f : 1.0f;
        mtx[0][0] = mtx[2][2] = rate;
        mtx[0][2] = mtx[2][0] = 0.0f;
        return 1;
    }
    rate = dot / len;
    near.x = rate * b->x;
    near.z = rate * b->z;
    diff.x = a->x - near.x;
    diff.z = a->z - near.z;
    dist = kmc_sqrtf(diff.x * diff.x + diff.z * diff.z);
    if (b->z * a->x - b->x * a->z < 0.0f) {
        dist = -dist;
    }
    mtx[0][0] = mtx[2][2] = dot;
    mtx[2][0] = dist;
    mtx[0][2] = -dist;
    return 0;
}

// Projection of one vector on another, on the ground.
f32 shellShocked_VecProject(Vec *a, Vec *b, Vec *out) {
    f32 rate = (a->x * b->x + a->z * b->z) / (a->x * a->x + a->z * a->z);

    out->x = rate * b->x;
    out->z = rate * b->z;
    return rate;
}

/* the square of the distance between two places */
f32 shellShocked_DistSquareGet(Vec *a, Vec *b) {
    Vec diff;

    diff.x = b->x - a->x;
    diff.z = b->z - a->z;
    return diff.x * diff.x + diff.z * diff.z;
}

/* a random number from 0 to 1 */
f32 shellShocked_ShellRandom(void) {
    return (rand8() & 0xFF) * (1.0f / 256.0f);
}
